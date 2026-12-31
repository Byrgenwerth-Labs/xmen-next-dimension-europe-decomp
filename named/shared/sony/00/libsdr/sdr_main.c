#include "libsdr.h"
#include "stdarg.h"

static sceSifEndFunc sceSdEndFunc = 0;
static void *sceSdEndGp = 0;
static char __ps2_libinfo__[LIB_INFO_SIZE] = "PsIIlibsdr  2800";
static SdRemotePacket sbuff ALIGNED;
static sceSifClientData sceSd_gCd ALIGNED;

/* Bind the IOP sound service and reset the completion callback. */
int sceSdRemoteInit(void)
{
    int delay;
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&sceSd_gCd, SD_SERVICE, 0) < 0) {
            scePrintf("sceSdRemoteInit() RPC bind error!\n");
            return -1;
        }
        for (delay = SD_BIND_DELAY; delay--; )
            ;
    } while (!sceSd_gCd.serve);
    sceSdEndFunc = 0;
    sceSdEndGp = 0;
    FlushCache(WRITEBACK_DCACHE);
    return 0;
}

/* Start one sound data DMA and optionally wait for completion. */
int sceSdTransToIOP(void *src, void *dest, int size, int mode)
{
    static sceSifDmaData transData ALIGNED;
    u_int id;
    if (!mode)
        return -1;
    transData.data = (u_int)src;
    transData.addr = (u_int)dest;
    transData.size = size;
    transData.mode = 0;
    id = sceSifSetDma(&transData, 1);
    if (!id)
        return -1;
    if (mode == SD_WAIT)
        while (sceSifDmaStat(id) >= 0)
            ;
    return 0;
}

/* Save a callback and its EE GP using assembly. Return the previous callback. */
sceSifEndFunc sceSdCallBack(sceSifEndFunc func)
{
    sceSifEndFunc old = sceSdEndFunc;
    sceSdEndFunc = func;
    sceSdEndGp = GetGp();
    return old;
}

/* Marshal a sound RPC. EE GP assembly preserves callback context across calls. */
int sceSdRemote(int mode, ...)
{
    va_list ap;
    int i, command, result, old;
    int rpcMode;
    sceSifEndFunc end = 0;
    void *gp = 0;
    int *reply, size;
    SdBatchHeader *batch;

    sbuff.result = (int)&sbuff;
    va_start(ap, mode);
    command = va_arg(ap, int);
    for (i = 0; i < SD_ARGS; i++)
        sbuff.args[i] = va_arg(ap, int);
    va_end(ap);
    rpcMode = 0;
    if (!mode) {
        rpcMode = SIF_RPC_M_NOWAIT;
        end = sceSdEndFunc;
    }

    old = 0;
    if (command == SD_TRANS_INTR) {
        if (!sbuff.args[0]) {
            old = (int)_sce_sdr_transIntr0Hdr;
            _sce_sdr_transIntr0Hdr = (void *)sbuff.args[1];
            _sce_sdr_transIntr0Arg = (void *)sbuff.args[2];
            _sce_sdr_transIntr0Gp = GetGp();
        } else {
            old = (int)_sce_sdr_transIntr1Hdr;
            _sce_sdr_transIntr1Hdr = (void *)sbuff.args[1];
            _sce_sdr_transIntr1Arg = (void *)sbuff.args[2];
            _sce_sdr_transIntr1Gp = GetGp();
        }
    } else if (command == SD_SPU2_INTR) {
        old = (int)_sce_sdr_spu2IntrHdr;
        _sce_sdr_spu2IntrHdr = (void *)sbuff.args[0];
        _sce_sdr_spu2IntrArg = (void *)sbuff.args[1];
        _sce_sdr_spu2IntrGp = GetGp();
    }

    result = 0;
    if (command == SD_SET_EFFECT || command == SD_SET_CORE || command == SD_SET_ATTR) {
        if (end)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command | sbuff.args[0], rpcMode,
                      (void *)sbuff.args[1], sizeof(sbuff), &sbuff, sizeof(sbuff),
                      end, (void *)sbuff.result);
        if (end)
            SetGp(gp);
        result = sbuff.result;
    } else if (command == SD_GET_EFFECT) {
        if (end)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command | sbuff.args[0], rpcMode, &sbuff, sizeof(sbuff),
                      (void *)sbuff.args[1], sizeof(sbuff), end, (void *)sbuff.args[1]);
        if (end)
            SetGp(gp);
    } else if (command == SD_BATCH || command == SD_BATCH_EX) {
        batch = (SdBatchHeader *)sbuff.args[0];
        batch->count = sbuff.args[1];
        if (command == SD_BATCH_EX)
            batch->value = sbuff.args[4];
        reply = (int *)sbuff.args[2];
        size = sbuff.args[3];
        if (!reply) {
            reply = &result;
            size = sizeof(result);
        }
        if (end)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, rpcMode, (void *)sbuff.args[0],
                      (sbuff.args[1] + 1) * sizeof(*batch), reply, size, end, &sbuff);
        if (end)
            SetGp(gp);
        if (sbuff.args[2])
            result = *(int *)sbuff.args[2];
    } else if (command >= SD_USER_FIRST && command <= SD_USER_LAST) {
        if (end)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, rpcMode, (void *)sbuff.args[0], sbuff.args[1],
                      &sbuff, SD_RESULT_SIZE, end, &sbuff);
        if (end)
            SetGp(gp);
        result = sbuff.result;
    } else {
        if (end)
            gp = SetGp(sceSdEndGp);
        sceSifCallRpc(&sceSd_gCd, command, rpcMode, &sbuff, sizeof(sbuff),
                      &sbuff, SD_RESULT_SIZE, end, &sbuff);
        if (end)
            SetGp(gp);
        result = sbuff.result;
    }
    if (command == SD_TRANS_INTR || command == SD_SPU2_INTR)
        result = old;
    return result;
}
