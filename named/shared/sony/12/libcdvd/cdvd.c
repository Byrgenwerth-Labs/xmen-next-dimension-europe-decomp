/* CD/DVD EE client library routines. File name is ours. */
#include "libcdvd.h"

extern int SCE_CD_debug;
extern int cb_thid;
extern int ncmd_sema_keep_cmd;
extern int cb_semid;
extern int Init_seq;
extern int _sceCd_ncmd_semid;
extern int _sceCd_scmd_semid;
extern int _sceCd_c_cb_sem;
extern int _icmd_bind;
extern int _sf_bind;
extern int _scmd_dr_bind;
extern int sceCdCbfunc_num;
extern int sceCdCbfunc_number;

extern CdlCB sceCdCbfunc;
extern CdlCB sceCdPoffCbfunc;
extern void *sceCdPoffCbdata;
extern int sceCdPoffCbfunc_num;
extern int my_thid;
extern struct ThreadParam my_th_info;
extern CdSearch _sf_data;
extern int sfrdata[16];
extern sceSifClientData cdrdsf;
extern sceSifClientData _sceCd_cd_ncmd;
extern sceSifClientData _sceCd_cd_scmd;
extern sceSifClientData cddr;
extern int _dr_mode;
extern int _sceCd_scmdsdata[16];
extern int _sceCd_scmdrdata[16];

/* Alarm callback for sceCdDelayThread: signals the waiting semaphore. */
void CB_DelayTh(int id, u_short time, void *arg)
{
    iSignalSema((int)arg);
    ExitHandler();
}

/* Suspends the calling thread for the given number of H-sync ticks via alarm. */
void sceCdDelayThread(u_short time)
{
    struct SemaParam param;
    int semid;

    param.maxCount = 1;
    param.initCount = 0;
    param.option = 0;
    semid = CreateSema(&param);
    SetAlarm(time, CB_DelayTh, (void *)semid);
    WaitSema(semid);
    DeleteSema(semid);
}

/* Installs a CD/DVD completion callback when idle and returns the previous one. */
CdlCB sceCdCallback(CdlCB func)
{
    CdlCB old_func;

    if (sceCdSync(CD_POLL)) {
        return NULL;
    }
    DIntr();
    old_func = sceCdCbfunc;
    sceCdCbfunc = func;
    EIntr();
    return old_func;
}

/* Callback thread loop: waits for CD completion events and invokes the user callback. */
void _Cdvd_cbLoop(void)
{
    while (1) {
        WaitSema(cb_semid);
        if (sceCdCbfunc_num == -1) {
            _sceCd_c_cb_sem = 0;
            sceCdCbfunc_num = 0;
            cb_thid = 0;
            sceCdPoffCbfunc_num = 0;
            ExitDeleteThread();
        }
        if (SCE_CD_debug > 0) {
            scePrintf("sceCdCbfunc= %d sceCdCbfunc_num= %d\n",
                      sceCdCbfunc, sceCdCbfunc_number);
        }
        if (sceCdCbfunc != NULL && sceCdCbfunc_number != 0) {
            sceCdCbfunc(sceCdCbfunc_number);
        }
        _sceCd_c_cb_sem = 0;
    }
}

/* SIF RPC end handler for CD reads: copies unaligned edge bytes and notifies callback. */
void _sceCd_cd_read_intr(SifReadEdges *edges)
{
    SifReadEdges *data = UNCACHED(edges);
    u_char *dst;
    int i;

    if (data->firstSize > 0) {
        dst = data->firstDst;
        for (i = 0; i < data->firstSize; i++) {
            dst[i] = data->first[i];
        }
    }
    if (data->lastSize > 0) {
        dst = data->lastDst;
        for (i = 0; i < data->lastSize; i++) {
            dst[i] = data->last[i];
        }
    }
    _sceCd_cd_callback(&sceCdCbfunc_num);
}

/* Tears down libcdvd callback thread, semaphores, and power-off command handler. */
void cdvd_exit(void)
{
    if (cb_thid != 0) {
        sceCdCbfunc_num = -1;
        SignalSema(cb_semid);
    }
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(cb_semid);
    DIntr();
    sceSifRemoveCmdHandler(CD_POFF_CMD);
    EIntr();
}

/* Registers a power-off callback and user data pointer, returning the previous callback. */
CdlCB sceCdPOffCallback(CdlCB func, void *data)
{
    CdlCB old_func;

    if (_icmd_bind < 0) {
        PowerOffCB();
    }
    DIntr();
    old_func = sceCdPoffCbfunc;
    sceCdPoffCbdata = data;
    sceCdPoffCbfunc = func;
    EIntr();
    return old_func;
}

/* SIF command interrupt handler that dispatches the registered power-off callback. */
void _sceCd_Poff_Intr(void *packet, void *arg)
{
    if (sceCdPoffCbfunc != NULL && Init_seq == 0) {
        sceCdPoffCbfunc(sceCdPoffCbdata);
    }
}

/* Registers the SIF command handler for power-off notifications; returns 1 (guess: status). */
int PowerOffCB(void)
{
    Init_seq = 1;
    DIntr();
    sceSifAddCmdHandler(CD_POFF_CMD, _sceCd_Poff_Intr, NULL);
    EIntr();
    Init_seq = 0;
    _icmd_bind = 1;
    return 1;
}

/* Searches the disc for a file path via SIF RPC and fills in its sceCdlFILE record. */
int sceCdSearchFile(sceCdlFILE *file, const char *name)
{
    int i;
    int result;
    int *reply;

    cmd_sem_init();
    result = PollSema(_sceCd_ncmd_semid);
    if (_sceCd_ncmd_semid != result) {
        return 0;
    }
    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(CD_POLL)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        int wait;
        while (1) {
            if (sceSifBindRpc(&cdrdsf, CD_SEARCH_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdSearchFile\n");
                }
                wait = SIF_BIND_DELAY;
                while (wait--) {
                }
                continue;
            }
            if (cdrdsf.serve != NULL) {
                _sf_bind = 0;
                break;
            }
            wait = SIF_BIND_DELAY;
            while (wait--) {
            }
        }
    }
    for (i = 0; i < CD_PATH; i++) {
        _sf_data.name[i] = name[i];
        if (_sf_data.name[i] == '\0') {
            break;
        }
    }
    if (i == CD_PATH) {
        _sf_data.name[CD_PATH - 1] = '\0';
    }
    _sf_data.dest = &_sf_data.file;
    if (SCE_CD_debug > 0) {
        scePrintf("ee call cmd search %s\n", _sf_data.name);
    }
    sceSifWriteBackDCache(&_sf_data, sizeof(_sf_data));
    if (sceSifCallRpc(&cdrdsf, 0, 0, &_sf_data, sizeof(_sf_data),
                      sfrdata, 4, NULL, NULL) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    memcpy(file, UNCACHED(&_sf_data.file), sizeof(sceCdlFILE));
    if (SCE_CD_debug > 0) {
        scePrintf("search name %s\n", file->name);
    }
    if (SCE_CD_debug > 0) {
        scePrintf("search size %d\n", file->size);
    }
    if (SCE_CD_debug > 0) {
        scePrintf("search loc lbn %d\n", file->lsn);
    }
    reply = UNCACHED(sfrdata);
    result = *reply;
    SignalSema(_sceCd_ncmd_semid);
    return result;
}

/* Waits for (mode == 0) or polls (mode != 0) completion of the current N-command. */
int sceCdSync(int mode)
{
    if (mode == 0) {
        if (SCE_CD_debug > 0) {
            scePrintf("N cmd wait\n");
        }
        while (_sceCd_c_cb_sem || sceSifCheckStatRpc(&_sceCd_cd_ncmd)) {
            sceCdDelayThread(CD_SYNC_WAIT);
        }
        return 0;
    }
    if (_sceCd_c_cb_sem || sceSifCheckStatRpc(&_sceCd_cd_ncmd)) {
        return 1;
    }
    return 0;
}

/* Waits for (mode == 0) or polls (mode != 0) completion of the current S-command. */
int sceCdSyncS(int mode)
{
    if (mode == 0) {
        if (SCE_CD_debug > 0) {
            scePrintf("S cmd wait\n");
        }
        while (sceSifCheckStatRpc(&_sceCd_cd_scmd)) {
            sceCdDelayThread(CD_SYNC_WAIT);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&_sceCd_cd_scmd);
}

/* Checks or waits for drive readiness via the disk-ready SIF RPC server. */
int sceCdDiskReady(int mode)
{
    int result;
    int *reply;

    if (SCE_CD_debug > 0) {
        scePrintf("DiskReady 0\n");
    }
    cmd_sem_init();
    result = PollSema(_sceCd_scmd_semid);
    if (_sceCd_scmd_semid != result) {
        return CD_NOT_READY;
    }
    if (sceCdSyncS(CD_POLL)) {
        SignalSema(_sceCd_scmd_semid);
        return (mode != CD_DISKREADY_RETRY) ? CD_NOT_READY : -1;
    }
    sceSifInitRpc(0);
    if (_scmd_dr_bind < 0) {
        int wait;
        while (1) {
            if (sceSifBindRpc(&cddr, CD_DISKREADY_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                }
                wait = SIF_BIND_DELAY;
                while (wait--) {
                }
                continue;
            }
            if (cddr.serve != NULL) {
                _scmd_dr_bind = 0;
                break;
            }
            wait = SIF_BIND_DELAY;
            while (wait--) {
            }
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, sizeof(_dr_mode));
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, sizeof(_dr_mode),
                      _sceCd_scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return (mode != CD_DISKREADY_RETRY) ? CD_NOT_READY : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("DiskReady ended\n");
    }
    reply = UNCACHED(_sceCd_scmdrdata);
    result = *reply;
    SignalSema(_sceCd_scmd_semid);
    return result;
}

/* Sets the CD/DVD media type via S-command RPC and returns the IOP status. */
int sceCdMmode(int media)
{
    int *send = _sceCd_scmdsdata;
    int result;
    int *reply;

    if (!_sceCd_scmd_prechk(CD_RPC_MMODE)) {
        return 0;
    }
    send[0] = media;
    sceSifWriteBackDCache(send, sizeof(int));
    if (sceSifCallRpc(&_sceCd_cd_scmd, CD_RPC_MMODE, 0, send, sizeof(int),
                      _sceCd_scmdrdata, 4, NULL, NULL) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    reply = UNCACHED(_sceCd_scmdrdata);
    result = *reply;
    SignalSema(_sceCd_scmd_semid);
    return result;
}
