#include "rpcpriv.h"
#include "eeintr.h"

enum { DMA_RETRY_DELAY = 0x100000 };

/* DI and EI use EE interrupt instructions around shared packet and list updates. */

static int _sceSifInitCheck;
static RpcPacket _packet_buffer[RPC_COUNT] __attribute__((aligned(64)));
static RpcPacket _free_buffer[RPC_COUNT] __attribute__((aligned(64)));
static RpcPacket _free_buffer2[RPC_COUNT] __attribute__((aligned(64)));
static RpcTable _data_table;

/* Mask EE interrupts for RPC setup, then complete the IOP handshake. */
void sceSifInitRpc(u_int mode)
{
    RpcTable *table;
    sceSifCmdHdr *init;
    DI();
    if (_sceSifInitCheck) {
        EI();
        return;
    }
    _sceSifInitCheck = 1;
    EI();
    sceSifInitCmd();
    DI();
    table = &_data_table;
    table->packet = UNCACHED(_packet_buffer);
    table->count = RPC_COUNT;
    table->index = 0;
    table->pending = 0;
    table->free = UNCACHED(_free_buffer);
    table->freeCount = RPC_COUNT;
    table->free2 = UNCACHED(_free_buffer2);
    table->freeCount2 = RPC_COUNT;
    table->freeIndex = 0;
    table->pid = 1;
    sceSifAddCmdHandler(RPC_END, _request_end, table);
    sceSifAddCmdHandler(RPC_BIND, _request_bind, table);
    sceSifAddCmdHandler(RPC_CALL, _request_call, table);
    sceSifAddCmdHandler(RPC_RDATA, _request_rdata, table);
    EI();
    if (sceSifGetReg(RPC_INIT))
        return;
    init = &_packet_buffer[1].header;
    init->opt = 1;
    sceSifSendCmd(RPC_INIT, init, sizeof(*init), NULL, NULL, 0);
    while (!sceSifGetSreg(0))
        ;
    sceSifSetReg(RPC_INIT, 1);
}

/* Claim an idle slot and assign its sequence number with interrupts masked. */
static RpcPacket *_sceRpcGetPacket(RpcTable *table)
{
    RpcPacket *packet;
    int i;
    u_int pid;
    DI();
    packet = table->packet;
    for (i = 0; i < table->count; i++, packet++) {
        if (!(packet->rid & RPC_BUSY)) {
            packet->rid = (i << RPC_INDEX_SHIFT) | RPC_BUSY | RPC_INDEXED;
            /* When issuing ID 1, advance the counter one extra step. */
            if (++table->pid == 1)
                pid = table->pid++;
            else
                pid = table->pid;
            packet->paddr = packet;
            packet->pid = pid;
            EI();
            return packet;
        }
    }
    EI();
    return NULL;
}

/* Complete a bind or call, wake a waiting client and release its packet. */
static void _request_end(RpcPacket *packet, RpcTable *table)
{
    sceSifClientData *client;
    switch (packet->u.end.command) {
    case RPC_RDATA:
        break;
    case RPC_CALL:
        client = packet->client;
        if (client->func)
            client->func(client->para);
        break;
    case RPC_BIND:
        client = packet->client;
        client->serve = packet->u.end.serve;
        client->buff = packet->u.end.buff;
        client->cbuff = packet->u.end.cbuff;
        break;
    }
    client = packet->client;
    if (client->rpcd.tid >= 0)
        iSignalSema(client->rpcd.tid);
    _sceRpcFreePacket(client->rpcd.paddr);
    client->rpcd.paddr = NULL;
}

/* Reply to a remote read with the requested DMA transfer. */
static void _request_rdata(RpcPacket *request, RpcTable *table)
{
    RpcPacket *reply = _sceRpcGetFPacket(table);
    reply->paddr = request->paddr;
    reply->client = request->client;
    reply->u.end.command = RPC_RDATA;
    isceSifSendCmd(RPC_END, reply, sizeof(*reply), request->u.data.src,
                   request->u.data.dest, request->u.data.size);
}

/* Look up the service and return its reception and callback buffers. */
static void _request_bind(RpcPacket *request, RpcTable *table)
{
    RpcPacket *reply = _sceRpcGetFPacket(table);
    sceSifServeData *server;
    reply->paddr = request->paddr;
    reply->client = request->client;
    reply->u.end.command = RPC_BIND;
    server = _search_svdata(request->u.command, table);
    if (!server) {
        reply->u.end.serve = NULL;
        reply->u.end.buff = NULL;
        reply->u.end.cbuff = NULL;
    } else {
        reply->u.end.serve = server;
        reply->u.end.buff = server->buff;
        reply->u.end.cbuff = server->cbuff;
    }
    isceSifSendCmd(RPC_END, reply, sizeof(*reply), NULL, NULL, 0);
}

/* Submit a remote procedure call and optionally block for completion. */
int sceSifCallRpc(sceSifClientData *client, u_int fno, u_int mode,
                  void *send, int ssize, void *recv, int rsize,
                  sceSifEndFunc end, void *arg)
{
    struct SemaParam sem;
    RpcPacket *packet = _sceRpcGetPacket(&_data_table);
    if (!packet)
        return -1;
    client->rpcd.paddr = packet;
    client->rpcd.pid = packet->pid;
    client->func = end;
    client->para = arg;
    packet->u.call.fno = fno;
    packet->u.call.size = ssize;
    packet->u.call.receive = recv;
    packet->u.call.rsize = rsize;
    packet->paddr = packet;
    packet->client = client;
    packet->u.call.serve = client->serve;
    if (!(mode & SIF_NOCACHE)) {
        if (send == recv)
            sceSifWriteBackDCache(send, ssize < rsize ? rsize : ssize);
        else {
            if (ssize > 0)
                sceSifWriteBackDCache(send, ssize);
            if (rsize > 0)
                sceSifWriteBackDCache(recv, rsize);
        }
    }
    if (mode & SIF_NOWAIT) {
        if (!end)
            packet->u.call.rmode = 0;
        else
            packet->u.call.rmode = 1;
        client->rpcd.tid = -1;
        if (!sceSifSendCmd(RPC_CALL, packet, sizeof(*packet), send, client->buff, ssize)) {
            _sceRpcFreePacket(packet);
            return -2;
        }
    } else {
        sem.initCount = 0;
        sem.maxCount = 1;
        client->rpcd.tid = CreateSema(&sem);
        if (client->rpcd.tid < 0) {
            _sceRpcFreePacket(packet);
            return -3;
        }
        packet->u.call.rmode = 1;
        if (!sceSifSendCmd(RPC_CALL, packet, sizeof(*packet), send, client->buff, ssize)) {
            DeleteSema(client->rpcd.tid);
            _sceRpcFreePacket(packet);
            return -2;
        }
        WaitSema(client->rpcd.tid);
        DeleteSema(client->rpcd.tid);
    }
    return 0;
}

/* Add a thread's request queue to the global list under DI/EI. */
void sceSifSetRpcQueue(sceSifQueueData *queue, int key)
{
    sceSifQueueData *tail;
    DI();
    queue->key = key;
    queue->active = 0;
    queue->link = NULL;
    queue->start = NULL;
    queue->end = NULL;
    queue->next = NULL;
    if (!_data_table.queue)
        _data_table.queue = queue;
    else {
        tail = _data_table.queue;
        while (tail->next)
            tail = tail->next;
        tail->next = queue;
    }
    EI();
}

/* Append a service to the queue's registry under DI/EI. */
void sceSifRegisterRpc(sceSifServeData *server, u_int command, sceSifRpcFunc func,
                       void *buff, sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *queue)
{
    sceSifServeData *tail;
    DI();
    server->next = NULL;
    server->link = NULL;
    server->command = command;
    server->func = func;
    server->buff = buff;
    server->cfunc = cfunc;
    server->cbuff = cbuff;
    server->base = queue;
    if (!queue->link)
        queue->link = server;
    else {
        tail = queue->link;
        while (tail->link)
            tail = tail->link;
        tail->link = server;
    }
    EI();
}

/* Unlink under DI/EI and return the predecessor or the removed head. */
sceSifServeData *sceSifRemoveRpc(sceSifServeData *server, sceSifQueueData *queue)
{
    sceSifServeData *p;
    DI();
    p = queue->link;
    if (p == server)
        queue->link = p->link;
    else {
        while (p) {
            if (p->link == server) {
                p->link = server->link;
                break;
            }
            p = p->link;
        }
    }
    EI();
    return p;
}

/* Detach a queue from the RPC registry under DI/EI. */
sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *queue)
{
    sceSifQueueData *p;
    DI();
    p = _data_table.queue;
    if (p == queue)
        _data_table.queue = p->next;
    else {
        while (p) {
            if (p->next == queue) {
                p->next = queue->next;
                break;
            }
            p = p->next;
        }
    }
    EI();
    return p;
}

/* Pop a request and update the active flag under DI/EI. */
sceSifServeData *sceSifGetNextRequest(sceSifQueueData *queue)
{
    sceSifServeData *server;
    DI();
    server = queue->start;
    if (!server)
        queue->active = 0;
    else {
        queue->active = 1;
        queue->start = server->next;
    }
    EI();
    return server;
}

/* Execute a call, claim a reply under DI/EI and send an END command or DMA. */
void sceSifExecRequest(sceSifServeData *server)
{
    sceSifDmaData dma[2];
    int size = 0, count, delay;
    u_int id;
    RpcPacket *reply;
    void *result = server->func(server->fno, server->buff, server->size);
    if (result)
        size = server->rsize;
    if (server->size > 0)
        sceSifWriteBackDCache(server->buff, server->size);
    if (size > 0)
        sceSifWriteBackDCache(result, size);
    DI();
    if (server->rid & RPC_INDEXED)
        reply = _sceRpcGetFPacket2(&_data_table, server->rid >> 16);
    else
        reply = _sceRpcGetFPacket(&_data_table);
    EI();
    reply->client = server->client;
    reply->u.end.command = RPC_CALL;
    if (server->rmode) {
        while (!sceSifSendCmd(RPC_END, reply, sizeof(*reply), result, server->receive, size))
            ;
    } else {
        reply->pid = 0;
        reply->rid = 0;
        count = 0;
        if (size > 0) {
            dma[count].data = (u_int)result;
            dma[count].addr = (u_int)server->receive;
            dma[count].size = size;
            dma[count].mode = 0;
            count++;
        }
        dma[count].data = (u_int)reply;
        dma[count].addr = (u_int)server->paddr;
        dma[count].size = sizeof(*reply);
        dma[count].mode = 0;
        count++;
        do {
            id = sceSifSetDma(dma, count);
            if (!id) {
                for (delay = DMA_RETRY_DELAY; delay--; )
                    ;
            }
        } while (!id);
    }
}
