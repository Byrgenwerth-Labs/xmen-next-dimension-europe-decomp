/*
 * filestub.c (original name from .mdebug)
 * PlayStation 2 libkernl FileIO SIF command handlers, power-off handler, and initialization.
 */

#include "fspriv.h"

/* Negative IDs in the replies identify entries in this asynchronous queue. */
int _sceFs_q[FS_Q_MAX] = {
    FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE,
    FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE,
    FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE,
    FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE, FS_FREE
};

static u_char _send_data[FS_SEND_SIZE] DMA_ALIGN;
static u_char _rcv_data_rpc[EE_CACHE_LINE] DMA_ALIGN;
static FsRcvCmd _rcv_data_cmd DMA_ALIGN;
static _sceFsIob _iob[FS_MAX];
static sceSifClientData _cd DMA_ALIGN;
static char _fsversion[FS_VERSION_SIZE];
static u_char _sif_FsRcv_Data[EE_CACHE_LINE] DMA_ALIGN;
static u_char _sif_FsPoff_Data[EE_CACHE_LINE] DMA_ALIGN;

/* SIF reply handler for IOP FileIO requests: unpack command-specific output and signal completion. */
static void _sceFs_Rcv_Intr(void *pkt, void *data)
{
    int semid;
    int type;
    void *dst;
    u_int size;
    void *outbuf;
    u_int outlen;
    int i;

    memcpy(&semid, UNCACHED(&_rcv_data_cmd.hdr.semid), sizeof(semid));
    memcpy(&type, UNCACHED(&_rcv_data_cmd.hdr.type), sizeof(type));
    memcpy(&dst, UNCACHED(&_rcv_data_cmd.hdr.dst), sizeof(dst));
    memcpy(&size, UNCACHED(&_rcv_data_cmd.hdr.size), sizeof(size));

    if (semid >= 0) {
        memcpy(dst, UNCACHED(&_rcv_data_cmd.status.result), size);
    }

    switch (type) {
    case FS_READ:
        {
            SifReadEdges *edges = UNCACHED(&_rcv_data_cmd.read.edges);
            u_char *p;

            if (edges->firstSize > 0) {
                p = edges->firstDst;
                for (i = 0; i < edges->firstSize; i++) {
                    p[i] = edges->first[i];
                }
            }
            if (edges->lastSize > 0) {
                p = edges->lastDst;
                for (i = 0; i < edges->lastSize; i++) {
                    p[i] = edges->last[i];
                }
            }
        }
        break;
    case FS_DREAD:
        memcpy(&outbuf, UNCACHED(&_rcv_data_cmd.dread.dst), sizeof(outbuf));
        memcpy(outbuf, UNCACHED(&_rcv_data_cmd.dread.data), sizeof(struct sce_dirent));
        break;
    case FS_GETSTAT:
        memcpy(&outbuf, UNCACHED(&_rcv_data_cmd.getstat.dst), sizeof(outbuf));
        memcpy(outbuf, UNCACHED(&_rcv_data_cmd.getstat.data), sizeof(struct sce_stat));
        break;
    case FS_DEVCTL:
    case FS_READLINK:
    case FS_IOCTL2:
        memcpy(&outbuf, UNCACHED(&_rcv_data_cmd.ioctl.dst), sizeof(outbuf));
        memcpy(&outlen, UNCACHED(&_rcv_data_cmd.ioctl.len), sizeof(outlen));
        if (outlen > FS_IOCTL_MAX) {
            outlen = FS_IOCTL_MAX;
        }
        memcpy(outbuf, UNCACHED(&_rcv_data_cmd.ioctl.data), outlen);
        break;
    }

    if (semid < 0) {
        semid = -semid;
        for (i = 0; i < FS_Q_MAX; i++) {
            if (_sceFs_q[i] == semid) {
                _sceFs_q[i] = FS_FREE;
                break;
            }
        }
    } else {
        iSignalSema(semid);
    }
}

/* Register a power-off callback and user argument, returning the previously registered callback. */
int *scePowerOffHandler(scePowerOffHandlerFunc func, void *arg)
{
    _sceFsPoffData *power = (_sceFsPoffData *)_sif_FsPoff_Data;
    int *old;

    _sceFsWaitS(FS_POWEROFF);
    if (!_fs_init) {
        sceFsInit();
    }
    DIntr();
    old = (int *)power->sceFsPoffCbfunc;
    power->sceFsPoffCbdata = arg;
    power->sceFsPoffCbfunc = func;
    EIntr();
    _sceFsSigSema();
    return old;
}

/* Invoke the power-off callback and exit with the EE SYNC/EI assembly sequence. */
static void _sceFs_Poff_Intr(void *pkt, void *data)
{
    _sceFsPoffData *handler = data;

    if (handler->sceFsPoffCbfunc) {
        handler->sceFsPoffCbfunc(handler->sceFsPoffCbdata);
    }
    ExitHandler();
}

/* Initialize the EE FileIO RPC client, SIF handlers, open-file table, and IOP receive address. */
int sceFsInit(void)
{
    static u_int rcv_adr;
    _sceFsPoffData *power = (_sceFsPoffData *)_sif_FsPoff_Data;
    _sceFsIob *io;
    int delay;

    sceSifInitRpc(0);
    power->sceFsPoffCbfunc = NULL;
    power->sceFsPoffCbdata = NULL;
    DIntr();
    sceSifAddCmdHandler(FS_REPLY_CMD, _sceFs_Rcv_Intr, _sif_FsRcv_Data);
    sceSifAddCmdHandler(FS_POWER_CMD, _sceFs_Poff_Intr, power);
    EIntr();

    for (;;) {
        if (sceSifBindRpc(&_cd, FS_SERVICE, 0) < 0) {
            return -1;
        }
        if (_cd.serve) {
            break;
        }
        for (delay = SIF_BIND_DELAY; delay--; ) {
        }
    }

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    for (io = _iob; io < &_iob[FS_MAX]; io++) {
        io->i_flag = 0;
    }
    SignalSema(_fs_iob_semid);

    rcv_adr = (u_int)&_rcv_data_cmd;
    if (sceSifCallRpc(&_cd, FS_INIT, 0, &rcv_adr, sizeof(rcv_adr),
                      _rcv_data_rpc, FS_VERSION_SIZE, NULL, NULL) < 0) {
        return FS_ERPC;
    }

    memcpy(_fsversion, UNCACHED(_rcv_data_rpc), FS_VERSION_SIZE);
    _fs_init = 1;
    return 0;
}

/* Read up to size bytes from an open FileIO descriptor into buf via IOP RPC. */
int sceRead(int fd, void *buf, int size)
{
    struct SemaParam sp;
    int res;
    _sceFsReadData *req = (_sceFsReadData *)_send_data;
    _sceFsIob *io;
    u_int flag;
    int semid;
    int rpc_res;

    io = get_iob(fd);
    _sceFsWaitS(FS_READ);
    if (!_fs_init) {
        _sceFsSigSema();
        return -1;
    }
    if (!io || !io->i_flag) {
        _sceFsSigSema();
        return FS_EBADF;
    }

    flag = io->i_flag;
    req->fd = io->i_fd;
    req->ee_fds = io - _iob;
    req->addr = (u_int)buf;
    req->size = size;

    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    semid = CreateSema(&sp);

    req->ee_retadr = (u_int)&res;
    req->ee_retsiz = sizeof(res);
    req->ee_semid = semid;

    if (flag & FS_NOWAIT) {
        int slot = 0;

        WaitSema(_fs_fsq_semid);
        while (slot < FS_Q_MAX) {
            if (_sceFs_q[slot] == FS_FREE) {
                _sceFs_q[slot] = req->ee_semid;
                req->ee_semid = -req->ee_semid;
                break;
            }
            slot++;
        }
        SignalSema(_fs_fsq_semid);
    }

    if (!(flag & FS_NOWBDC)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(&_rcv_data_cmd, sizeof(_rcv_data_cmd.read));
    sceSifWriteBackDCache(req, sizeof(*req));

    if (sceSifCallRpc(&_cd, FS_READ, 0, _send_data, sizeof(*req),
                      _rcv_data_rpc, sizeof(int), NULL, NULL) < 0) {
        DeleteSema(semid);
        _sceFsSigSema();
        return FS_EAGAIN;
    }

    rpc_res = *(int *)UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!rpc_res) {
        DeleteSema(semid);
        return FS_EAGAIN;
    }
    if (flag & FS_NOWAIT) {
        DeleteSema(semid);
        return 0;
    }

    WaitSema(semid);
    DeleteSema(semid);
    return res;
}

/* Perform a FileIO control command locally (async status/result) or via IOP RPC. */
int sceIoctl(int fd, int cmd, void *arg)
{
    static int *ip0;
    struct SemaParam sp;
    int res;
    _sceFsIoctlData *req = (_sceFsIoctlData *)_send_data;
    _sceFsIob *io;
    int semid;
    int rpc_res;
    int i;

    io = get_iob(fd);
    _sceFsWaitS(FS_IOCTL);
    ip0 = arg;
    if (!_fs_init) {
        sceFsInit();
    }
    if (!io || !io->i_flag) {
        _sceFsSigSema();
        return FS_EBADF;
    }

    req->ret_argadr = NULL;
    req->ret_argsiz = 0;

    switch (cmd) {
    case FS_QUEUE_STATUS:
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < FS_Q_MAX && _sceFs_q[i] == FS_FREE; i++) {
        }
        if (i == FS_Q_MAX) {
            *ip0 = 0;
        } else {
            *ip0 = 1;
        }
        SignalSema(_fs_fsq_semid);
        _sceFsSigSema();
        return 0;
    case FS_IOCTL_GETRET:
        *(int *)arg = *(int *)UNCACHED(&_rcv_data_cmd.status.result);
        _sceFsSigSema();
        return 0;
    case FS_IOCTL_GETRET64:
        *(long *)arg = *(long *)UNCACHED(&_rcv_data_cmd.seek.result);
        _sceFsSigSema();
        return 0;
    }

    req->fd = io->i_fd;
    req->cmd = cmd;
    if (!arg) {
        req->arglen = 0;
    } else {
        req->arglen = FS_IOCTL_MAX;
        memcpy(req->arg, arg, FS_IOCTL_MAX);
    }

    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    semid = CreateSema(&sp);

    req->ee_semid = semid;
    req->ee_retadr = (u_int)&res;
    req->ee_retsiz = sizeof(res);
    sceSifWriteBackDCache(_send_data, sizeof(*req));

    if (sceSifCallRpc(&_cd, FS_IOCTL, 0, _send_data, sizeof(*req),
                      _rcv_data_rpc, sizeof(int), NULL, NULL) < 0) {
        DeleteSema(semid);
        _sceFsSigSema();
        return FS_EAGAIN;
    }

    rpc_res = *(int *)UNCACHED(_rcv_data_rpc);
    _sceFsSigSema();
    if (!rpc_res) {
        DeleteSema(semid);
        return FS_EAGAIN;
    }

    WaitSema(semid);
    DeleteSema(semid);
    return res;
}
