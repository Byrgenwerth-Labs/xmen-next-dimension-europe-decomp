#include "libmc.h"

static char __ps2_libinfo__[16] = "PsIIlibmc   2100";

static int mcRunCmdNo = 0;
static sceSifClientData mcClientID;
static int *typeAddr, *freeAddr, *formAddr;
static sceMcTblGetDir buffFileInfo;
static McOrd sifParamOrd;
static McFname sifParamFname;
static McNext sifParamNext DMA_ALIGN;
/* The ELF leaves four path lengths before retval. Only the first
   path is copied to the caller by mceStorePwd. */
static char currentDir[4 * MC_PATH] DMA_ALIGN;
static int retval[16] DMA_ALIGN;

/* Bind to the card service and check both IOP module versions. */
int sceMcInit(void)
{
    int ret, delay;

    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&mcClientID, MC_SERVER, 0) < 0) {
            printf("bind error libmc \n");
            for (;;) {
                /* Fatal bind failure. */
            }
        }
        if (mcClientID.serve) {
            break;
        }
        for (delay = SIF_BIND_DELAY; delay; delay--) {
            /* Wait for the IOP server. */
        }
    }
    ret = sceSifCallRpc(&mcClientID, MC_INIT, 0, &sifParamOrd,
                        sizeof(sifParamOrd), retval, 3 * sizeof(int), 0, 0);
    if (ret < 0) {
        mcClientID.serve = 0;
        return ret + MC_UNBOUND;
    }
    if (retval[1] < MC_SERV_VERSION) {
        printf("libmc: too old release of mcserv.irx\n");
        mcClientID.serve = 0;
        return MC_OLD_SERV;
    }
    if (retval[2] < MC_MAN_VERSION) {
        printf("libmc: too old release of mcman.irx\n");
        mcClientID.serve = 0;
        return MC_OLD_MAN;
    }
    return retval[0];
}

/* Expose the RPC client and the shared result and command slots. */
sceSifClientData *_lmcGetClientPtr(int **result, int **cmd)
{
    *result = retval;
    *cmd = &mcRunCmdNo;
    return &mcClientID;
}

/* Change the card server thread priority. */
int sceMcChangeThreadPriority(int priority)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.mode = priority;
    ret = sceSifCallRpc(&mcClientID, MC_PRIORITY, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_PRIORITY;
    }
    return ret;
}

/* Query the number of slots synchronously. */
int sceMcGetSlotMax(int port)
{
    int ret;

    if (mcRunCmdNo) {
        return MC_UNBOUND - mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.port = port;
    ret = sceSifCallRpc(&mcClientID, MC_SLOT_MAX, 0, &sifParamOrd,
                        sizeof(sifParamOrd), retval, sizeof(int), 0, 0);
    if (ret) {
        return ret;
    }
    return retval[0];
}

/* Open a card file by path. */
int sceMcOpen(int port, int slot, const char *name, int mode)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    sifParamFname.mode = mode;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    ret = sceSifCallRpc(&mcClientID, MC_OPEN, SIF_RPC_NOWAIT,
                        &sifParamFname, sizeof(sifParamFname), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_OPEN;
    }
    return ret;
}

/* Close a card descriptor. */
int sceMcClose(int fd)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    ret = sceSifCallRpc(&mcClientID, MC_CLOSE, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_CLOSE;
    }
    return ret;
}

/* Move the file position relative to the selected origin. */
int sceMcSeek(int fd, int offset, int origin)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    sifParamOrd.offset = offset;
    sifParamOrd.mode = origin;
    ret = sceSifCallRpc(&mcClientID, MC_SEEK, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_SEEK;
    }
    return ret;
}

/* Restore bytes outside the cache-line-aligned part of the read. */
static void mceIntrReadFixAlign(void *arg)
{
    SifReadEdges *edges = UNCACHED(arg);
    unsigned char *dest;
    int i;

    if (edges->firstSize) {
        dest = edges->firstDst;
        for (i = 0; i < edges->firstSize; i++) {
            *dest++ = edges->first[i];
        }
    }
    if (edges->lastSize) {
        dest = edges->lastDst;
        for (i = 0; i < edges->lastSize; i++) {
            *dest++ = edges->last[i];
        }
    }
}

/* Start a read with a callback for the two unaligned ends. */
int sceMcRead(int fd, void *buf, int size)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    sifParamOrd.buffer = buf;
    sifParamOrd.size = size;
    sifParamOrd.next = &sifParamNext;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(&sifParamNext, sizeof(sifParamNext));
    ret = sceSifCallRpc(&mcClientID, MC_READ, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), mceIntrReadFixAlign, &sifParamNext);
    if (!ret) {
        mcRunCmdNo = MC_READ;
    }
    return ret;
}

/* Send the unaligned prefix inline and the remainder by DMA. */
int sceMcWrite(int fd, const void *buf, int size)
{
    int ret;
    unsigned int i;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    if (size <= MC_INLINE) {
        sifParamOrd.mode = size;
        sifParamOrd.size = 0;
        sifParamOrd.buffer = 0;
    } else {
        sifParamOrd.mode = (((u_int)buf - 1) & ~(MC_INLINE - 1)) + MC_INLINE - (u_int)buf;
        sifParamOrd.size = size - sifParamOrd.mode;
        sifParamOrd.buffer = (const u_char *)buf + sifParamOrd.mode;
    }
    for (i = 0; i < sifParamOrd.mode; i++) {
        sifParamOrd.data[i] = ((const u_char *)buf)[i];
    }
    FlushCache(WRITEBACK_DCACHE);
    ret = sceSifCallRpc(&mcClientID, MC_WRITE, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_WRITE;
    }
    return ret;
}

/* Poll or wait for the current command, consuming the result once. */
int sceMcSync(int mode, int *cmd, int *result)
{
    int status, delay;

    if (!mcRunCmdNo) {
        return -1;
    }
    status = sceSifCheckStatRpc(&mcClientID);
    if (!mode && status) {
        while (sceSifCheckStatRpc(&mcClientID)) {
            for (delay = MC_POLL_DELAY; delay; delay--) {
                /* Polling delay. */
            }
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
    }
    return status;
}

/* Copy the requested fields from the uncached information reply. */
static void mceGetInfoApdx(void *arg)
{
    McNext *reply = UNCACHED(arg);

    if (typeAddr) {
        *typeAddr = reply->info.type;
    }
    if (freeAddr) {
        *freeAddr = reply->info.freeBlocks;
    }
    if (formAddr) {
        *formAddr = reply->info.format;
    }
}

/* Request card type, free space and format status independently. */
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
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
    ret = sceSifCallRpc(&mcClientID, MC_GET_INFO, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), mceGetInfoApdx, &sifParamNext);
    if (!ret) {
        mcRunCmdNo = MC_GET_INFO;
    }
    return ret;
}

/* Read matching directory entries into the DMA table. */
int sceMcGetDir(int port, int slot, const char *name, u_int mode,
                int maxent, sceMcTblGetDir *table)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.mode = mode;
    sifParamFname.maxent = maxent;
    sifParamFname.table = table;
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    sceSifWriteBackDCache(table, maxent * sizeof(*table));
    ret = sceSifCallRpc(&mcClientID, MC_GET_DIR, SIF_RPC_NOWAIT,
                        &sifParamFname, sizeof(sifParamFname), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_GET_DIR;
    }
    return ret;
}

/* Return a bounded copy of the IOP working directory. */
static void mceStorePwd(void *arg)
{
    char *pwd = arg;
    size_t length;

    if (pwd) {
        length = strlen(UNCACHED(currentDir)) < MC_PATH
               ? strlen(UNCACHED(currentDir)) : MC_PATH - 1;
        memcpy(pwd, UNCACHED(currentDir), length);
        pwd[length] = 0;
    }
}

/* Change directory and optionally return its path. */
int sceMcChdir(int port, int slot, const char *name, char *pwd)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.table = currentDir;
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    sceSifWriteBackDCache(currentDir, MC_PATH);
    ret = sceSifCallRpc(&mcClientID, MC_CHDIR, SIF_RPC_NOWAIT,
                        &sifParamFname, sizeof(sifParamFname), retval,
                        sizeof(int), mceStorePwd, pwd);
    if (!ret) {
        mcRunCmdNo = MC_CHDIR;
    }
    return ret;
}

/* Format the card in the selected slot. */
int sceMcFormat(int port, int slot)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    ret = sceSifCallRpc(&mcClientID, MC_FORMAT, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_FORMAT;
    }
    return ret;
}

/* Delete a named entry. */
int sceMcDelete(int port, int slot, const char *name)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.mode = 0;
    ret = sceSifCallRpc(&mcClientID, MC_DELETE, SIF_RPC_NOWAIT,
                        &sifParamFname, sizeof(sifParamFname), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_DELETE;
    }
    return ret;
}

/* Flush pending file data. */
int sceMcFlush(int fd)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.fd = fd;
    ret = sceSifCallRpc(&mcClientID, MC_FLUSH, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_FLUSH;
    }
    return ret;
}

/* Update the selected directory entry attributes. */
int sceMcSetFileInfo(int port, int slot, const char *name,
                     const void *info, int flags)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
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
    ret = sceSifCallRpc(&mcClientID, MC_SET_INFO, SIF_RPC_NOWAIT,
                        &sifParamFname, sizeof(sifParamFname), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_SET_INFO;
    }
    return ret;
}

/* Set the name field using the file information command. */
int sceMcRename(int port, int slot, const char *name, const char *newName)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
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
    ret = sceSifCallRpc(&mcClientID, MC_SET_INFO, SIF_RPC_NOWAIT,
                        &sifParamFname, sizeof(sifParamFname), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_RENAME;
    }
    return ret;
}

/* Remove the card format. */
int sceMcUnformat(int port, int slot)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    ret = sceSifCallRpc(&mcClientID, MC_UNFORMAT, SIF_RPC_NOWAIT,
                        &sifParamOrd, sizeof(sifParamOrd), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_UNFORMAT;
    }
    return ret;
}

/* Query space for new directory entries. */
int sceMcGetEntSpace(int port, int slot, const char *name)
{
    int ret;

    if (mcRunCmdNo) {
        return mcRunCmdNo;
    }
    if (!mcClientID.serve) {
        return MC_UNBOUND;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, MC_PATH - 1);
    sifParamFname.name[MC_PATH - 1] = 0;
    ret = sceSifCallRpc(&mcClientID, MC_ENT_SPACE, SIF_RPC_NOWAIT,
                        &sifParamFname, sizeof(sifParamFname), retval,
                        sizeof(int), 0, 0);
    if (!ret) {
        mcRunCmdNo = MC_ENT_SPACE;
    }
    return ret;
}
