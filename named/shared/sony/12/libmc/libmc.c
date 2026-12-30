/* Memory card SIF RPC client (libmc). */
#include "libmc.h"

static int mcRunCmdNo = 0;
static int semaidRegFunc = -1;
static sceSifClientData mcClientID DMA_ALIGN;
static int *typeAddr;
static int *freeAddr;
static int *formAddr;
static sceMcTblGetDir buffFileInfo;
static McOrd sifParamOrd DMA_ALIGN;
static McFname sifParamFname;
static McNext sifParamNext DMA_ALIGN;
static char currentDir[MC_PATH] DMA_ALIGN;
static int retval[16] DMA_ALIGN;

/* Creates the registration semaphore, binds to mcserv on IOP, and checks mcserv/mcman versions. */
int sceMcInit(void)
{
    int delay, result;
    struct SemaParam sema;

    if (semaidRegFunc < 0) {
        sema.option = 0;
        sema.initCount = 1;
        sema.maxCount = 1;
        semaidRegFunc = CreateSema(&sema);
    }
    sceMcSync(0, NULL, NULL);
    WaitSema(semaidRegFunc);
    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&mcClientID, MC_SERVER, 0) < 0) {
            printf("bind error libmc \n");
            for (;;) {
            }
        }
        if (mcClientID.serve) {
            break;
        }
        for (delay = SIF_BIND_DELAY; delay; delay--) {
        }
    }
    result = sceSifCallRpc(&mcClientID, MC_INIT, 0, &sifParamOrd,
                           sizeof(sifParamOrd), retval, 3 * sizeof(int), NULL, NULL);
    SignalSema(semaidRegFunc);
    if (result < 0) {
        mcClientID.serve = NULL;
        return result + MC_UNBOUND;
    }
    if (retval[1] < MC_SERV_VERSION) {
        printf("libmc: too old release of mcserv.irx\n");
        mcClientID.serve = NULL;
        return MC_OLD_SERV;
    }
    if (retval[2] < MC_MAN_VERSION) {
        printf("libmc: too old release of mcman.irx\n");
        mcClientID.serve = NULL;
        return MC_OLD_MAN;
    }
    return retval[0];
}

/* Deletes the memory card registration semaphore if active; returns 1. */
int sceMcEnd(void)
{
    if (semaidRegFunc >= 0) {
        DeleteSema(semaidRegFunc);
        semaidRegFunc = -1;
    }
    return 1;
}

/* Requests a priority change for the IOP mcserv thread asynchronously. */
int sceMcChangeThreadPriority(int priority)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.mode = priority;
    result = sceSifCallRpc(&mcClientID, MC_PRIORITY, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_PRIORITY;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Queries the maximum number of memory card slots on the given port synchronously. */
int sceMcGetSlotMax(int port)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.port = port;
    result = sceSifCallRpc(&mcClientID, MC_SLOT_MAX, 0, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL);
    if (result) {
        SignalSema(semaidRegFunc);
        return result;
    }
    SignalSema(semaidRegFunc);
    return retval[0];
}

/* Opens a file on the specified memory card port and slot asynchronously. */
int sceMcOpen(int port, int slot, const char *name, int mode)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    if (!name || !*name) {
        SignalSema(semaidRegFunc);
        return MC_BAD_NAME;
    }
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.port = port;
    sifParamFname.mode = mode;
    sifParamFname.slot = slot;
    sifParamFname.name[MC_PATH - 1] = 0;
    result = sceSifCallRpc(&mcClientID, MC_OPEN, SIF_RPC_NOWAIT, &sifParamFname,
                           sizeof(sifParamFname), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_OPEN;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Closes an open memory card file descriptor asynchronously. */
int sceMcClose(int fd)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    result = sceSifCallRpc(&mcClientID, MC_CLOSE, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_CLOSE;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Seeks to a position in an open memory card file asynchronously. */
int sceMcSeek(int fd, int offset, int origin)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    sifParamOrd.offset = offset;
    sifParamOrd.mode = origin;
    result = sceSifCallRpc(&mcClientID, MC_SEEK, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_SEEK;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Reads bytes from an open memory card file asynchronously, fixing unaligned DMA edges on completion. */
int sceMcRead(int fd, void *buf, int size)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    sifParamOrd.next = &sifParamNext;
    sifParamOrd.buffer = buf;
    sifParamOrd.size = size;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    result = sceSifCallRpc(&mcClientID, MC_READ, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int),
                           mceIntrReadFixAlign, &sifParamNext);
    if (!result) {
        mcRunCmdNo = MC_READ;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Writes bytes to an open memory card file asynchronously, inlining up to 16 unaligned leading bytes. */
int sceMcWrite(int fd, const void *buf, int size)
{
    int result;
    u_int i;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    if (size <= MC_INLINE) {
        sifParamOrd.mode = size;
        sifParamOrd.size = 0;
        sifParamOrd.buffer = NULL;
    } else {
        sifParamOrd.mode = (((u_int)buf - 1) & ~(MC_INLINE - 1)) + MC_INLINE - (u_int)buf;
        sifParamOrd.size = size - sifParamOrd.mode;
        sifParamOrd.buffer = (const u_char *)buf + sifParamOrd.mode;
    }
    for (i = 0; i < sifParamOrd.mode; i++) {
        sifParamOrd.data[i] = ((const u_char *)buf)[i];
    }
    FlushCache(WRITEBACK_DCACHE);
    result = sceSifCallRpc(&mcClientID, MC_WRITE, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_WRITE;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Wake the sleeping thread and use the original sync and ei interrupt exit. */
static void mcHearAlarm(int id, u_short time, void *arg)
{
    iWakeupThread((int)arg);
    ExitHandler();
}

/* Sleeps the current thread for the given number of H-sync alarm ticks. */
static void mcDelayThread(u_short time)
{
    SetAlarm(time, mcHearAlarm, (void *)GetThreadId());
    SleepThread();
}

/* Waits for (mode == 0) or polls (mode != 0) the active memory card RPC and returns completion status. */
int sceMcSync(int mode, int *cmd, int *result)
{
    int status;

    if (!mcRunCmdNo) {
        return -1;
    }
    status = sceSifCheckStatRpc(&mcClientID);
    if (!mode && status) {
        while (sceSifCheckStatRpc(&mcClientID)) {
            mcDelayThread(MC_SYNC_DELAY);
        }
        status = 0;
    }
    status = !status;
    if (cmd) {
        *cmd = mcRunCmdNo;
    }
    if (status) {
        mcRunCmdNo = 0;
        if (result) {
            *result = retval[0];
        }
        SignalSema(semaidRegFunc);
    }
    return status;
}

/* Queries card type, free cluster count, and format status for a port/slot asynchronously. */
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    sifParamOrd.next = &sifParamNext;
    if (type) {
        sifParamOrd.mode = 1;
    } else {
        sifParamOrd.mode = 0;
    }
    if (free) {
        sifParamOrd.offset = 1;
    } else {
        sifParamOrd.offset = 0;
    }
    if (format) {
        sifParamOrd.size = 1;
    } else {
        sifParamOrd.size = 0;
    }
    typeAddr = type;
    freeAddr = free;
    formAddr = format;
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    result = sceSifCallRpc(&mcClientID, MC_GET_INFO, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int),
                           mceGetInfoApdx, &sifParamNext);
    if (!result) {
        mcRunCmdNo = MC_GET_INFO;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Synchronously checks whether a new memory card has been inserted (guess: undocumented RPC 0x35). */
int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(&mcClientID, MC_NEW_CARD, 0, &sifParamOrd,
                      sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL)) {
        printf("sceMcUdCheckNewCard RPC faild\n");
        return -1;
    }
    return retval[0];
}

/* Lists directory entries matching name on a memory card port/slot asynchronously. */
int sceMcGetDir(int port, int slot, const char *name, u_int mode,
                int maxent, sceMcTblGetDir *table)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    if (!name || !*name) {
        SignalSema(semaidRegFunc);
        return MC_BAD_NAME;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.mode = mode;
    sifParamFname.maxent = maxent;
    sifParamFname.table = table;
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    if (maxent >= 0) {
        sceSifWriteBackDCache(table, maxent * sizeof(*table));
    }
    result = sceSifCallRpc(&mcClientID, MC_GET_DIR, SIF_RPC_NOWAIT, &sifParamFname,
                           sizeof(sifParamFname), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_GET_DIR;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Changes the current directory on a memory card port/slot asynchronously and stores the resulting path in pwd. */
int sceMcChdir(int port, int slot, const char *name, char *pwd)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    if (!name || !*name) {
        SignalSema(semaidRegFunc);
        return MC_BAD_NAME;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.table = currentDir;
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    sceSifWriteBackDCache(currentDir, sizeof(currentDir));
    result = sceSifCallRpc(&mcClientID, MC_CHDIR, SIF_RPC_NOWAIT, &sifParamFname,
                           sizeof(sifParamFname), retval, sizeof(int), mceStorePwd, pwd);
    if (!result) {
        mcRunCmdNo = MC_CHDIR;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Formats the memory card in the given port and slot asynchronously. */
int sceMcFormat(int port, int slot)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    result = sceSifCallRpc(&mcClientID, MC_FORMAT, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_FORMAT;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Deletes a file or directory on the given memory card port and slot asynchronously. */
int sceMcDelete(int port, int slot, const char *name)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    if (!name || !*name) {
        SignalSema(semaidRegFunc);
        return MC_BAD_NAME;
    }
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.mode = 0;
    result = sceSifCallRpc(&mcClientID, MC_DELETE, SIF_RPC_NOWAIT, &sifParamFname,
                           sizeof(sifParamFname), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_DELETE;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Flushes buffered writes for an open memory card file descriptor asynchronously. */
int sceMcFlush(int fd)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    result = sceSifCallRpc(&mcClientID, MC_FLUSH, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_FLUSH;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Updates metadata (timestamps/attributes) for a memory card entry asynchronously. */
int sceMcSetFileInfo(int port, int slot, const char *name,
                     const void *info, int flags)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    if (!name || !*name) {
        SignalSema(semaidRegFunc);
        return MC_BAD_NAME;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    flags &= MC_INFO_MASK;
    sifParamFname.mode = flags;
    memcpy(&buffFileInfo, info, sizeof(buffFileInfo));
    sifParamFname.table = &buffFileInfo;
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    FlushCache(WRITEBACK_DCACHE);
    result = sceSifCallRpc(&mcClientID, MC_SET_INFO, SIF_RPC_NOWAIT, &sifParamFname,
                           sizeof(sifParamFname), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_SET_INFO;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Renames a file or directory on a memory card port/slot asynchronously. */
int sceMcRename(int port, int slot, const char *name, const char *newName)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    if (!name || !*name || !newName) {
        SignalSema(semaidRegFunc);
        return MC_BAD_NAME;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.mode = MC_NEW_NAME;
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    strncpy((char *)buffFileInfo.EntryName, newName, sizeof(buffFileInfo.EntryName));
    buffFileInfo.EntryName[sizeof(buffFileInfo.EntryName) - 1] = 0;
    sifParamFname.table = &buffFileInfo;
    FlushCache(WRITEBACK_DCACHE);
    result = sceSifCallRpc(&mcClientID, MC_SET_INFO, SIF_RPC_NOWAIT, &sifParamFname,
                           sizeof(sifParamFname), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_RENAME;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Unformats the memory card in the given port and slot asynchronously. */
int sceMcUnformat(int port, int slot)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    result = sceSifCallRpc(&mcClientID, MC_UNFORMAT, SIF_RPC_NOWAIT, &sifParamOrd,
                           sizeof(sifParamOrd), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_UNFORMAT;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}

/* Queries free directory entry space for a path on a memory card port/slot asynchronously. */
int sceMcGetEntSpace(int port, int slot, const char *name)
{
    int result;

    if (PollSema(semaidRegFunc) < 0) {
        return MC_BUSY;
    }
    if (!mcClientID.serve) {
        SignalSema(semaidRegFunc);
        return MC_UNBOUND;
    }
    if (!name || !*name) {
        SignalSema(semaidRegFunc);
        return MC_BAD_NAME;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    result = sceSifCallRpc(&mcClientID, MC_ENT_SPACE, SIF_RPC_NOWAIT, &sifParamFname,
                           sizeof(sifParamFname), retval, sizeof(int), NULL, NULL);
    if (!result) {
        mcRunCmdNo = MC_ENT_SPACE;
    } else {
        SignalSema(semaidRegFunc);
    }
    return result;
}
