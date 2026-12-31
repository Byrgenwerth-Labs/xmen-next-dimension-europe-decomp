#ifndef RPCPRIV_H
#define RPCPRIV_H
#include "sifrpc.h"

/* Internal packet and table names are ours (guess). Each command occupies a cache line. */
enum {
    RPC_INIT = 0x80000002, RPC_END = 0x80000008, RPC_BIND, RPC_CALL,
    RPC_RDATA = 0x8000000c, RPC_COUNT = 32,
    RPC_BUSY = 1, RPC_INDEXED = 4, RPC_INDEX_SHIFT = 16
};

typedef struct {
    sceSifCmdHdr header;
    u_int rid;
    void *paddr;
    u_int pid;
    sceSifClientData *client;
    union {
        struct { u_int command; sceSifServeData *serve; void *buff, *cbuff; } end;
        struct { void *src, *dest; int size; } data;
        struct {
            u_int fno;
            int size;
            void *receive;
            int rsize, rmode;
            sceSifServeData *serve;
        } call;
        u_int command;
        u_int words[8];
    } u;
} RpcPacket;

typedef struct {
    u_int pid;
    RpcPacket *packet;
    int count, index, pending;
    RpcPacket *free;
    int freeCount;
    RpcPacket *free2;
    int freeCount2, freeIndex;
    sceSifQueueData *queue;
} RpcTable;

void _sceRpcFreePacket(RpcPacket *);
RpcPacket *_sceRpcGetFPacket(RpcTable *);
RpcPacket *_sceRpcGetFPacket2(RpcTable *, u_int);
sceSifServeData *_search_svdata(u_int, RpcTable *);
void _request_call(RpcPacket *, RpcTable *);
static void _request_end(RpcPacket *, RpcTable *);
static void _request_bind(RpcPacket *, RpcTable *);
static void _request_rdata(RpcPacket *, RpcTable *);
#endif
