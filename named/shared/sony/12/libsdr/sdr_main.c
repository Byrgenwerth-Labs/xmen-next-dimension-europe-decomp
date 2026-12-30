/* Sound driver remote RPC client (libsdr). */
#include "libsdr.h"

static SdRpcBuf sbuff DMA_ALIGN;
static sceSifClientData sceSd_gCd DMA_ALIGN;
static sceSifEndFunc sceSd_gEnd_func = NULL;

/* Initializes SIF RPC and binds to the IOP sound driver server; returns 0 on success or -1 on error. */
int sceSdRemoteInit(void)
{
    int delay;

    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&sceSd_gCd, SD_SERVICE, 0) < 0) {
            printf("sceSdRemoteInit() RPC bind error!\n");
            return -1;
        }
        for (delay = SD_BIND_DELAY; delay--; ) {
        }
    } while (!sceSd_gCd.serve);
    FlushCache(WRITEBACK_DCACHE);
    return 0;
}

/* Sets the asynchronous sound RPC completion callback and returns the previous callback. */
sceSifEndFunc sceSdCallBack(sceSifEndFunc func)
{
    sceSifEndFunc old = sceSd_gEnd_func;

    sceSd_gEnd_func = func;
    return old;
}

/* Sends a sound command to the IOP libsd RPC server (synchronously if mode != 0, asynchronously if 0). */
int sceSdRemote(int mode, ...)
{
    va_list ap;
    int i, command, result;
    int rpcMode;
    sceSifEndFunc end = NULL;

    sbuff.result = (int)&sbuff;
    va_start(ap, mode);
    command = va_arg(ap, int);
    for (i = 0; i < SD_ARGS; i++) {
        sbuff.args[i] = va_arg(ap, int);
    }
    va_end(ap);

    rpcMode = 0;
    if (!mode) {
        rpcMode = SIF_RPC_NOWAIT;
        end = sceSd_gEnd_func;
    }

    if (command == SD_TRANS_INTR) {
        if (!sbuff.args[0]) {
            _sce_sdr_transIntr0Hdr = (SdIntrHandler)sbuff.args[1];
            _sce_sdr_transIntr0Arg = (void *)sbuff.args[2];
        } else {
            _sce_sdr_transIntr1Hdr = (SdIntrHandler)sbuff.args[1];
            _sce_sdr_transIntr1Arg = (void *)sbuff.args[2];
        }
    } else if (command == SD_SPU2_INTR) {
        _sce_sdr_spu2IntrHdr = (SdIntrHandler)sbuff.args[0];
        _sce_sdr_spu2IntrArg = (void *)sbuff.args[1];
    }

    if (command == SD_SET_EFFECT) {
        sceSifCallRpc(&sceSd_gCd, SD_SET_EFFECT | sbuff.args[0], rpcMode,
                      (void *)sbuff.args[1], sizeof(sbuff), NULL, 0,
                      end, (void *)sbuff.result);
        result = sbuff.result;
    } else if (command == SD_GET_EFFECT) {
        /* The original leaves the return register source unset on this path. */
        sceSifCallRpc(&sceSd_gCd, SD_GET_EFFECT | sbuff.args[0], rpcMode,
                      &sbuff, sizeof(sbuff), (void *)sbuff.args[1], sizeof(sbuff),
                      end, (void *)sbuff.args[1]);
    } else if (command >= SD_USER_FIRST && command <= SD_USER_LAST) {
        sceSifCallRpc(&sceSd_gCd, command, rpcMode,
                      (void *)sbuff.args[0], sbuff.args[1],
                      &sbuff, SD_RESULT_SIZE, end, &sbuff);
        result = sbuff.result;
    } else {
        sceSifCallRpc(&sceSd_gCd, command, rpcMode,
                      &sbuff, sizeof(sbuff),
                      &sbuff, SD_RESULT_SIZE, end, &sbuff);
        result = sbuff.result;
    }

    return result;
}
