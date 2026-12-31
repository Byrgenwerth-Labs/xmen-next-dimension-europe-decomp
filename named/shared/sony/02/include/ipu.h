#ifndef IPU_H
#define IPU_H
#include "mmio.h"

/* DMA state as in types.h. */
typedef struct {
    u_int d4madr, d4tadr, d4qwc, d4chcr;
    u_int d3madr, d3qwc, d3chcr;
    u_int ipubp, ipuctrl;
} sceIpuDmaEnv;

#define D3_CHCR 0x1000b000
#define D3_MADR 0x1000b010
#define D3_QWC  0x1000b020
#define D4_CHCR 0x1000b400
#define D4_MADR 0x1000b410
#define D4_QWC  0x1000b420
#define D4_TADR 0x1000b430
#define D_ENABLER 0x1000f520
#define D_ENABLEW 0x1000f590
#define DMA_SUSPEND 0x10000
#define DMA_START   0x100
#define DMA_TO_IPU  1
#define IPU_CMD  0x10002000
#define IPU_CTRL 0x10002010
#define IPU_BP   0x10002020
#define IPU_OFC  0xf0
#define IPU_BUSY 0x80000000
enum { IPU_SYNC_WAIT = 0, IPU_SYNC_POLL = 1 };
#define IPU_BIT_OFFSET 0x7f
#define IPU_IFC(bp) (((bp) >> 8) & 15)
#define IPU_FP(bp)  (((bp) >> 16) & 3)
/* Poll the IPU control register until the busy or output-count field clears. */
#define IPU_WAIT_IDLE() while ((int)READ32(IPU_CTRL) < 0) { }
#define IPU_DRAIN_OUTPUT() while (READ32(IPU_CTRL) & IPU_OFC) { }
void sceIpuStopDMA(sceIpuDmaEnv *env);
void sceIpuRestartDMA(sceIpuDmaEnv *env);
int sceIpuSync(int mode, u_short timeout);

#endif
