#include "ee.h"
/* EE thread parameters. The option field at offset 32 holds a user word. */
struct ThreadParam {
    int status;
    void *entry, *stack;
    int stackSize;
    void *gpReg;
    int initPriority, currentPriority;
    u_int attr, option;
    int waitType, waitId, wakeupCount;
};
extern char _gp[];
extern void _sdrCBThread(void *);
extern int CreateThread(struct ThreadParam *);
extern int StartThread(int, void *);
extern int sceSdRemote(int, int, ...);
extern void (*_sce_sdr_gDMA0CB)(), (*_sce_sdr_gDMA1CB)(), (*_sce_sdr_gIRQCB)();
extern int (*_sce_sdr_transIntr0Hdr)(), (*_sce_sdr_transIntr1Hdr)(), (*_sce_sdr_spu2IntrHdr)();
extern void *_sce_sdr_transIntr0Arg, *_sce_sdr_transIntr1Arg, *_sce_sdr_spu2IntrArg;
