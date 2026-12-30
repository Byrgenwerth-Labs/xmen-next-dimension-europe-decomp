/*
 * File name is ours: src/libkernl/filestub.c
 * PlayStation 2 libkernl FileIO SIF command handlers, power-off handler, and initialization.
 */

#include "ee.h"

/* FileIO command IDs and constants; FS_DEVCTL/FS_READLINK/FS_IOCTL2 numbering is a guess. */
enum {
    FS_READ = 2,
    FS_IOCTL = 5,
    FS_DREAD = 11,
    FS_GETSTAT = 12,
    FS_DEVCTL = 23,
    FS_READLINK = 25,
    FS_IOCTL2 = 26,
    FS_POWEROFF = 27,
    FS_INIT = 0xff,
    FS_MAX = 32,
    FS_Q_MAX = 32,
    FS_VERSION_SIZE = 4,
    FS_IOCTL_MAX = 0x400,
    FS_READ_RCV_SIZE = 0xa4,
    FS_NOWAIT = 0x8000,
    FS_NOWBDC = 0x20000000,
    FS_IOCTL_WAIT = 1,
    FS_IOCTL_GETRET = 2,
    FS_IOCTL_GETRET64 = 3,
    FS_EBADF = -9,
    FS_EAGAIN = -11,
    FS_ERPC = -0x10001
};

#define FS_SERVICE 0x80000001
#define FS_REPLY_CMD 0x80000011
#define FS_POWER_CMD 0x80000013

typedef void (*scePowerOffHandlerFunc)(void *);

/* Power-off callback registration record; type and field names from the project's headers. */
typedef struct {
    scePowerOffHandlerFunc sceFsPoffCbfunc;
    void *sceFsPoffCbdata;
} _sceFsPoffData;

/* FileIO open-file table entry; i_flag from the project's headers, other field names are ours (guess). */
typedef struct {
    int i_fd;
    int i_flag;
    int i_unit;
    void *i_priv;
} _sceFsIob;

/* FileIO SIF command reply payloads; type and field names are ours (guess). */
typedef struct {
    struct sce_dirent *dst;
    struct sce_dirent data;
} FsDreadReply;

typedef struct {
    struct sce_stat *dst;
    struct sce_stat data;
} FsGetstatReply;

typedef struct {
    void *dst;
    u_int len;
    u_char data[FS_IOCTL_MAX];
} FsIoctlReply;

typedef struct {
    int semid;
    int type;
    void *dst;
    int size;
    int result;
    union {
        SifReadEdges read;
        FsDreadReply dread;
        FsGetstatReply getstat;
        FsIoctlReply ioctl;
    } body;
} FsRcvCmd;

/* FileIO RPC request payloads; type and field names are ours (guess). */
typedef struct {
    int semid;
    void *dst;
    int rsize;
    int fd;
    void *buf;
    int size;
    void *intr_data;
    int iob_idx;
} FsReadReq;

typedef struct {
    int semid;
    void *dst;
    int rsize;
    int fd;
    int cmd;
    u_char arg[FS_IOCTL_MAX];
    void *rdata;
    int rlen;
    int arglen;
} FsIoctlReq;

extern int _sceFs_q[FS_Q_MAX];
extern int _fs_init;
extern int _fs_iob_semid;
extern int _fs_fsq_semid;
extern u_char _send_data[];
extern u_char _rcv_data_rpc[64];
extern FsRcvCmd _rcv_data_cmd;
extern _sceFsIob _iob[FS_MAX];
extern sceSifClientData _cd;
extern char _fsversion[FS_VERSION_SIZE];
extern u_char _sif_FsRcv_Data[64];
extern u_char _sif_FsPoff_Data[64];

extern _sceFsIob *get_iob(int fd);
extern void _sceFsIobSemaMK(void);
extern void _sceFsWaitS(int cmd);
extern void _sceFsSigSema(void);

int sceFsInit(void);

/* SIF reply handler for IOP FileIO requests: unpack command-specific output and signal completion. */
void _sceFs_Rcv_Intr(void *pkt, void *data)
{
    int semid;
    int type;
    void *dst;
    int size;
    void *outbuf;
    u_int outlen;
    int i;

    memcpy(&semid, UNCACHED(&_rcv_data_cmd.semid), sizeof(semid));
    memcpy(&type, UNCACHED(&_rcv_data_cmd.type), sizeof(type));
    memcpy(&dst, UNCACHED(&_rcv_data_cmd.dst), sizeof(dst));
    memcpy(&size, UNCACHED(&_rcv_data_cmd.size), sizeof(size));

    if (semid >= 0) {
        memcpy(dst, UNCACHED(&_rcv_data_cmd.result), size);
    }

    switch (type) {
    case FS_READ:
        {
            SifReadEdges *edges = (SifReadEdges *)UNCACHED(&_rcv_data_cmd.body.read);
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
        memcpy(&outbuf, UNCACHED(&_rcv_data_cmd.body.dread.dst), sizeof(outbuf));
        memcpy(outbuf, UNCACHED(&_rcv_data_cmd.body.dread.data), sizeof(struct sce_dirent));
        break;
    case FS_GETSTAT:
        memcpy(&outbuf, UNCACHED(&_rcv_data_cmd.body.getstat.dst), sizeof(outbuf));
        memcpy(outbuf, UNCACHED(&_rcv_data_cmd.body.getstat.data), sizeof(struct sce_stat));
        break;
    case FS_DEVCTL:
    case FS_READLINK:
    case FS_IOCTL2:
        memcpy(&outbuf, UNCACHED(&_rcv_data_cmd.body.ioctl.dst), sizeof(outbuf));
        memcpy(&outlen, UNCACHED(&_rcv_data_cmd.body.ioctl.len), sizeof(outlen));
        if (outlen > FS_IOCTL_MAX) {
            outlen = FS_IOCTL_MAX;
        }
        memcpy(outbuf, UNCACHED(&_rcv_data_cmd.body.ioctl.data), outlen);
        break;
    }

    if (semid < 0) {
        semid = -semid;
        for (i = 0; i < FS_Q_MAX; i++) {
            if (_sceFs_q[i] == semid) {
                _sceFs_q[i] = -1;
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

/* SIF interrupt handler for IOP power-off notification: invoke the registered user callback. */
void _sceFs_Poff_Intr(void *pkt, void *data)
{
    _sceFsPoffData *handler = (_sceFsPoffData *)data;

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
    FsReadReq *req = (FsReadReq *)_send_data;
    _sceFsIob *io;
    int flag;
    int semid;
    int rpc_res;
    int i;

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
    req->iob_idx = io - _iob;
    req->buf = buf;
    req->size = size;

    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = 0;
    semid = CreateSema(&sp);

    req->dst = &res;
    req->rsize = sizeof(res);
    req->semid = semid;

    if (flag & FS_NOWAIT) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < FS_Q_MAX; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = req->semid;
                req->semid = -req->semid;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }

    if (!(flag & FS_NOWBDC)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(&_rcv_data_cmd, FS_READ_RCV_SIZE);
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
    FsIoctlReq *req = (FsIoctlReq *)_send_data;
    _sceFsIob *io;
    int semid;
    int rpc_res;
    int i;

    io = get_iob(fd);
    _sceFsWaitS(FS_IOCTL);
    ip0 = (int *)arg;
    if (!_fs_init) {
        sceFsInit();
    }
    if (!io || !io->i_flag) {
        _sceFsSigSema();
        return FS_EBADF;
    }

    req->rdata = NULL;
    req->rlen = 0;

    switch (cmd) {
    case FS_IOCTL_WAIT:
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < FS_Q_MAX && _sceFs_q[i] == -1; i++) {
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
        *(int *)arg = *(int *)UNCACHED(&_rcv_data_cmd.result);
        _sceFsSigSema();
        return 0;
    case FS_IOCTL_GETRET64:
        *(long *)arg = *(long *)UNCACHED(&_rcv_data_cmd.result);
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

    req->semid = semid;
    req->dst = &res;
    req->rsize = sizeof(res);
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
