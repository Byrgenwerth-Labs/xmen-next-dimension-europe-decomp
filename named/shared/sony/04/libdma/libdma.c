/* libdma.c. EE DMA controller and individual channels. */
#include "ee_regs.h"
#include "libdma.h"

static sceDmaEnv sceDmaCurrentEnv;
sceDmaChan *dch[DMA_CHANNELS] = {
    (sceDmaChan *)0x10008000, (sceDmaChan *)0x10009000,
    (sceDmaChan *)0x1000a000, (sceDmaChan *)0x1000b000,
    (sceDmaChan *)0x1000b400, (sceDmaChan *)0x1000c000,
    (sceDmaChan *)0x1000c400, (sceDmaChan *)0x1000c800,
    (sceDmaChan *)0x1000d000, (sceDmaChan *)0x1000d400
};
static const int isclr[DMA_CHANNELS] = {1,1,1,1,1,0,0,0,1,1};
static const u_char ststbl[DMA_CHANNELS] = {0,0,0,3,0,1,0,0,2,0};
static const u_char stdtbl[DMA_CHANNELS] = {0,1,2,0,0,0,3,0,0,0};
static const u_char mfdtbl[DMA_CHANNELS] = {0,2,3,0,0,0,0,0,0,0};

/* Clear an environment byte by byte. */
static void memclr(void *dst, int bytes)
{
    u_char *p = dst;
    while (bytes--) {
        *p++ = 0;
    }
}

/* Look up the MMIO block for a DMA channel number. */
sceDmaChan *sceDmaGetChan(int id)
{
    if ((u_int)id < DMA_CHANNELS) {
        return dch[id];
    }
    return 0;
}

/* Reset non-SIF channels and interrupt status, returning the old enable bit. */
int sceDmaReset(int mode)
{
    sceDmaEnv env;
    int i, enabled = D_CTRL & D_ENABLE;
    for (i = 0; i < DMA_CHANNELS; ++i) {
        if (isclr[i]) {
            /* Each channel is a block of device registers. */
            volatile sceDmaChan *chan = dch[i];
            chan->sadr = 0;
            D_CHCR(chan) = 0;
            chan->tadr = 0;
            chan->madr = 0;
            chan->as1 = 0;
            chan->as0 = 0;
        }
    }
    D_STAT_ACK = D_RESET_FLAGS;
    D_STAT_ACK = D_STAT & D_RESET_MASK;
    memclr(&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (mode == D_ENABLE) {
        D_CTRL |= D_ENABLE;
    }
    return enabled;
}

/* Validate channel selectors and install stall, ring and priority settings. */
int sceDmaPutEnv(sceDmaEnv *env)
{
    u_int ctrl, pcr, sqwc, mask;
    void *base;

    /* The controller is sampled even on validation failure. Only CTRL
     * keeps bits from its old value when the settings are written back. */
    ctrl = D_CTRL;
    pcr = D_PCR;
    sqwc = D_SQWC;
    base = D_RBOR;
    mask = D_RBSR;

    if (env->sts >= DMA_CHANNELS) return -1;
    if (env->std >= DMA_CHANNELS) return -2;
    if (env->mfd >= DMA_CHANNELS) return -3;
    if (env->rcycle > D_MAX_RCYCLE) return -4;

    ctrl = (ctrl & ~D_STS) | (ststbl[env->sts] << 4);
    ctrl = (ctrl & ~D_STD) | (stdtbl[env->std] << 6);
    ctrl = (ctrl & ~D_MFD) | (mfdtbl[env->mfd] << 2);
    if (env->rcycle) {
        ctrl |= D_RELE;
        ctrl = (ctrl & ~D_RCYC) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= ~D_RELE;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    base = env->rbadr;
    mask = env->rbmsk;
    D_CTRL = ctrl;
    D_PCR = pcr;
    D_SQWC = sqwc;
    D_RBOR = base;
    D_RBSR = mask;
    sceDmaCurrentEnv = *env;
    return 0;
}

/* Copy out the most recently installed environment. */
sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env)
{
    *env = sceDmaCurrentEnv;
    return env;
}

/* Exchange the stall address. */
void *sceDmaPutStallAddr(void *addr)
{
    void *old = D_STADR;
    D_STADR = addr;
    return old;
}

/* Start a chain transfer from memory. */
void sceDmaSend(sceDmaChan *chan, void *tag)
{
    int control;
    void *address = CheckAddress(tag);
    WaitDma(chan);
    if (chan->tadr != DMA_UNIMPLEMENTED) {
        chan->tadr = address;
    }
    control = D_CHCR(chan);
    chan->qwc = 0;
    control &= ~DMA_CHCR_MOD;
    control |= DMA_CHAIN;
    control |= DMA_CHCR_DIR;
    D_CHCR(chan) = control | DMA_START;
}

/* Start a normal transfer from memory. */
void sceDmaSendN(sceDmaChan *chan, void *addr, int qwc)
{
    int control;
    void *address = CheckAddress(addr);
    WaitDma(chan);
    if (chan->madr != DMA_UNIMPLEMENTED) {
        chan->madr = address;
    }
    control = D_CHCR(chan);
    chan->qwc = qwc;
    control &= ~DMA_CHCR_MOD;
    control |= DMA_CHCR_DIR;
    D_CHCR(chan) = control | DMA_START;
}

/* Start an interleaved transfer from memory. */
void sceDmaSendI(sceDmaChan *chan, void *addr, int qwc)
{
    int control;
    void *address = CheckAddress(addr);
    WaitDma(chan);
    if (chan->madr != DMA_UNIMPLEMENTED) {
        chan->madr = address;
    }
    control = D_CHCR(chan);
    chan->qwc = qwc;
    control &= ~DMA_CHCR_MOD;
    control |= DMA_INTERLEAVE;
    control |= DMA_CHCR_DIR;
    D_CHCR(chan) = control | DMA_START;
}

/* Start a chain transfer into memory. */
void sceDmaRecv(sceDmaChan *chan)
{
    int control;
    WaitDma(chan);
    control = D_CHCR(chan);
    chan->qwc = 0;
    control &= ~DMA_CHCR_MOD;
    control |= DMA_CHAIN;
    control &= ~DMA_CHCR_DIR;
    D_CHCR(chan) = control | DMA_START;
}

/* Start a normal transfer into memory. */
void sceDmaRecvN(sceDmaChan *chan, void *addr, int qwc)
{
    int control;
    void *address = CheckAddress(addr);
    WaitDma(chan);
    if (chan->madr != DMA_UNIMPLEMENTED) {
        chan->madr = address;
    }
    control = D_CHCR(chan);
    chan->qwc = qwc;
    control &= ~DMA_CHCR_MOD;
    control &= ~DMA_CHCR_DIR;
    D_CHCR(chan) = control | DMA_START;
}

/* Start an interleaved transfer into memory. */
void sceDmaRecvI(sceDmaChan *chan, void *addr, int qwc)
{
    int control;
    void *address = CheckAddress(addr);
    WaitDma(chan);
    if (chan->madr != DMA_UNIMPLEMENTED) {
        chan->madr = address;
    }
    control = D_CHCR(chan);
    chan->qwc = qwc;
    control &= ~DMA_CHCR_MOD;
    control |= DMA_INTERLEAVE;
    control &= ~DMA_CHCR_DIR;
    D_CHCR(chan) = control | DMA_START;
}

/* Poll the start bit or wait for completion. */
int sceDmaSync(sceDmaChan *chan, int mode, int timeout)
{
    if (mode == DMA_POLL) {
        return (D_CHCR(chan) >> 8) & 1;
    }
    WaitDma(chan);
    return 0;
}

/* Check progress up to a memory address or wait for it. */
int sceDmaWatch(sceDmaChan *chan, void *addr, int mode, int timeout)
{
    if (mode == DMA_POLL) {
        return chan->madr < addr;
    }
    WatchDma(chan, addr, timeout);
    return 0;
}

/* Stop one channel while the controller is suspended. */
u_int sceDmaPause(sceDmaChan *chan)
{
    int intr = DIntr();
    u_int enable = D_ENABLER, control;
    if (!(enable & D_SUSPEND)) {
        D_ENABLEW = enable | D_SUSPEND;
    }
    (void)D_CTRL;
    control = D_CHCR(chan);
    D_CHCR(chan) = control & ~DMA_START;
    D_ENABLEW = enable;
    if (intr) {
        EIntr();
    }
    return control;
}

/* Restore CHCR and return the preceding start bit. */
int sceDmaRestart(sceDmaChan *chan, u_int control)
{
    u_int old = D_CHCR(chan);
    D_CHCR(chan) = control;
    return (old >> 8) & 1;
}
