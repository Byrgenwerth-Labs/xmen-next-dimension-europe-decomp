/* libipu.c (.mdebug 117). DMA channels 3 and 4 are the IPU output and input. */
#include "kernel.h"
#include "ipu.h"

/* Update channel 3 while DMA is suspended. Assembly accesses DMAC registers. */
static void setD3_CHCR(u_int value)
{
    int enabled = DIntr();
    WRITE32(D_ENABLEW, READ32(D_ENABLER) | DMA_SUSPEND);
    WRITE32(D3_CHCR, value);
    WRITE32(D_ENABLEW, READ32(D_ENABLER) & ~DMA_SUSPEND);
    if (enabled) {
        EIntr();
    }
}

/* Update channel 4 while DMA is suspended. Assembly accesses DMAC registers. */
static void setD4_CHCR(u_int value)
{
    int enabled = DIntr();
    WRITE32(D_ENABLEW, READ32(D_ENABLER) | DMA_SUSPEND);
    WRITE32(D4_CHCR, value);
    WRITE32(D_ENABLEW, READ32(D_ENABLER) & ~DMA_SUSPEND);
    if (enabled) {
        EIntr();
    }
}

/* Stop input, drain output and save the DMA and IPU registers via assembly. */
void sceIpuStopDMA(sceIpuDmaEnv *env)
{
    setD4_CHCR(DMA_TO_IPU);
    env->d4madr = READ32(D4_MADR);
    env->d4tadr = READ32(D4_TADR);
    env->d4qwc = READ32(D4_QWC);
    env->d4chcr = READ32(D4_CHCR);
    IPU_DRAIN_OUTPUT();
    setD3_CHCR(0);
    env->d3madr = READ32(D3_MADR);
    env->d3qwc = READ32(D3_QWC);
    env->d3chcr = READ32(D3_CHCR);
    env->ipubp = READ32(IPU_BP);
    env->ipuctrl = READ32(IPU_CTRL);
}

/* Rewind past buffered input and restore both channels using assembly register I/O. */
void sceIpuRestartDMA(sceIpuDmaEnv *env)
{
    u_int offset = env->ipubp & IPU_BIT_OFFSET;
    u_int buffered = IPU_FP(env->ipubp) + IPU_IFC(env->ipubp);
    u_int address = env->d4madr - buffered * sizeof(u_long128);
    u_int count = env->d4qwc + buffered;

    if (env->d3madr && env->d3qwc) {
        WRITE32(D3_MADR, env->d3madr);
        WRITE32(D3_QWC, env->d3qwc);
        setD3_CHCR(env->d3chcr | DMA_START);
    }
    IPU_WAIT_IDLE();
    WRITE32(IPU_CMD, offset);
    IPU_WAIT_IDLE();
    if (address && count) {
        WRITE32(D4_MADR, address);
        WRITE32(D4_TADR, env->d4tadr);
        WRITE32(D4_QWC, count);
        setD4_CHCR(env->d4chcr | DMA_START);
    }
}

/* Wait or poll using assembly reads of the IPU busy bit. */
int sceIpuSync(int mode, u_short timeout)
{
    int busy = 0;  /* Unrecognized modes also return zero. */
    switch (mode) {
    case IPU_SYNC_WAIT:
        IPU_WAIT_IDLE();
        busy = 0;
        break;
    case IPU_SYNC_POLL:
        busy = (READ32(IPU_CTRL) & IPU_BUSY) != 0;
        break;
    }
    return busy;
}
