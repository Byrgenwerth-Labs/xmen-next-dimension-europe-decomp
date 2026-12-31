#ifndef LIBSDR_H
#define LIBSDR_H
#include "sif.h"

#define SD_SERVICE 0x80000701
enum { SD_SET_EFFECT = 0x8130, SD_GET_EFFECT = 0x8140,
       SD_TRANS_INTR = 0x8160, SD_SPU2_INTR = 0x8170,
       SD_SET_CORE = 0x81a0, SD_SET_ATTR = 0x81b0,
       SD_BATCH = 0x81c0, SD_BATCH_EX = 0x81d0,
       SD_USER_FIRST = 0x9000, SD_USER_LAST = 0x90f0 };
enum { SD_WAIT = 1, SD_ARGS = 6, SD_RESULT_SIZE = 16, SD_BIND_DELAY = 10000 };
/* Private names ours. Command meanings inferred from the parameter shapes,
   especially for the effect and attribute operations (guess). */
typedef struct {
    unsigned short command, count;
    u_int value;
} SdBatchHeader;
typedef struct {
    int result, args[SD_ARGS], reserved[9];
} SdRemotePacket;
extern void *_sce_sdr_transIntr0Hdr, *_sce_sdr_transIntr1Hdr, *_sce_sdr_spu2IntrHdr;
extern void *_sce_sdr_transIntr0Arg, *_sce_sdr_transIntr1Arg, *_sce_sdr_spu2IntrArg;
extern void *_sce_sdr_transIntr0Gp, *_sce_sdr_transIntr1Gp, *_sce_sdr_spu2IntrGp;
int sceSdRemoteInit(void);
int sceSdTransToIOP(void *, void *, int, int);
sceSifEndFunc sceSdCallBack(sceSifEndFunc);
int sceSdRemote(int, ...);
#endif
