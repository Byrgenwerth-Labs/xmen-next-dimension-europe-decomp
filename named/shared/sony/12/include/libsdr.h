#ifndef LIBSDR_H
#define LIBSDR_H

#include "ee.h"

/* Sound RPC constants and payload layout: constant and type names are ours. */
#define SD_SERVICE    0x80000701
#define SD_BIND_DELAY 10000
#define SD_ARGS       6
#define SD_RESULT_SIZE 16

#define SD_SET_EFFECT 0x8130
#define SD_GET_EFFECT 0x8140
#define SD_TRANS_INTR 0x8160
#define SD_SPU2_INTR  0x8170
#define SD_USER_FIRST 0x9000
#define SD_USER_LAST  0x90f0

typedef int (*SdIntrHandler)(int channel, void *arg);

/* 64-byte SIF RPC argument/result buffer: type and field names are ours. */
typedef struct {
    int result;
    int args[15];
} SdRpcBuf;

extern SdIntrHandler _sce_sdr_transIntr0Hdr;
extern SdIntrHandler _sce_sdr_transIntr1Hdr;
extern SdIntrHandler _sce_sdr_spu2IntrHdr;
extern void *_sce_sdr_transIntr0Arg;
extern void *_sce_sdr_transIntr1Arg;
extern void *_sce_sdr_spu2IntrArg;

int sceSdRemoteInit(void);
sceSifEndFunc sceSdCallBack(sceSifEndFunc func);
int sceSdRemote(int mode, ...);

#endif
