#include "libdma.h"
#include "eeio.h"

enum { DMA_NORMAL, DMA_CHAIN, DMA_INTERLEAVE };

/* CHCR and MADR polls use EE loads to read the live DMA registers. */
#define DMA_STR 0x100
#define CHCR_BUSY(d) (DGET_W(&(d)->chcr) & DMA_STR)
#define READ_MADR(d) ({ void *current; \
    __asm__ volatile("lw %0,%1" : "=r"(current) : "m"((d)->madr)); current; })

enum { DMA_POLL = 1, DMA_TIMEOUT = 0x1000000, STALL_QUERY = ~0U };

/* Set the diagnostic mode and return the former setting. */
int sceDmaDebug(int mode)
{
    int old = sceDmaDebugMode;
    sceDmaDebugMode = mode;
    return old;
}

/* Read STADR and optionally install a new stall address. */
u_int sceDmaPutStallAddr(u_int addr)
{
    u_int old = *(u_int *)D_STADR;
    if (addr == STALL_QUERY)
        return old;
    *(u_int *)D_STADR = addr;
    return old;
}

/* Cancel a transfer which has run past the polling limit. */
static __inline__ void timeout(sceDmaChan *d)
{
    printf("libdma: sync timeout\n");
    while (d->chcr.STR)
        d->chcr.STR = 0;
}

/* Wait for the previous operation on this channel. */
static __inline__ void waitChannel(sceDmaChan *d, int limit)
{
    if (CHCR_BUSY(d)) {
        do {
            if (--limit < 0)
                timeout(d);
        } while (CHCR_BUSY(d));
    }
}

/* Start a chain send transfer. */
void sceDmaSend(sceDmaChan *d, void *tag)
{
    waitChannel(d, DMA_TIMEOUT);
    if (d->tadr != (sceDmaTag *)-1)
        d->tadr = tag;
    d->qwc = 0;
    d->chcr.MOD = DMA_CHAIN;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

/* Start a normal send transfer. */
void sceDmaSendN(sceDmaChan *d, void *addr, int size)
{
    waitChannel(d, DMA_TIMEOUT);
    if (d->madr != (void *)-1)
        d->madr = addr;
    d->qwc = size;
    d->chcr.MOD = DMA_NORMAL;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

/* Start an interleaved send transfer. */
void sceDmaSendI(sceDmaChan *d, void *addr, int size)
{
    waitChannel(d, DMA_TIMEOUT);
    if (d->madr != (void *)-1)
        d->madr = addr;
    d->qwc = size;
    d->chcr.MOD = DMA_INTERLEAVE;
    d->chcr.DIR = 1;
    d->chcr.STR = 1;
}

/* Start a chain receive transfer. */
void sceDmaRecv(sceDmaChan *d)
{
    waitChannel(d, DMA_TIMEOUT);
    d->qwc = 0;
    d->chcr.MOD = DMA_CHAIN;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

/* Start a normal receive transfer. */
void sceDmaRecvN(sceDmaChan *d, void *addr, int size)
{
    waitChannel(d, DMA_TIMEOUT);
    if (d->madr != (void *)-1)
        d->madr = addr;
    d->qwc = size;
    d->chcr.MOD = DMA_NORMAL;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

/* Start an interleaved receive transfer. */
void sceDmaRecvI(sceDmaChan *d, void *addr, int size)
{
    waitChannel(d, DMA_TIMEOUT);
    if (d->madr != (void *)-1)
        d->madr = addr;
    d->qwc = size;
    d->chcr.MOD = DMA_INTERLEAVE;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}

/* Report the unavailable multi-send operation in this release. */
void sceDmaSendM(void)
{
    printf("DSendM: not installed yet. sorry\n");
}

/* Poll STR once, or use EE channel reads to wait for completion. */
int sceDmaSync(sceDmaChan *d, int mode, int timeoutCount)
{
    int busy;
    if (mode == DMA_POLL)
        return d->chcr.STR;
    busy = CHCR_BUSY(d);
    if (!timeoutCount)
        timeoutCount = DMA_TIMEOUT;
    if (busy) {
        do {
            if (--timeoutCount < 0)
                timeout(d);
        } while (CHCR_BUSY(d));
    }
    return 0;
}

/* Poll or wait until MADR reaches the requested address. */
int sceDmaWatch(sceDmaChan *d, void *addr, int mode, int limit)
{
    if (mode == DMA_POLL)
        return d->madr < addr;
    if (!limit)
        limit = DMA_TIMEOUT;
    if (d->madr < addr) {
        do {
            if (--limit < 0)
                timeout(d);
        } while (READ_MADR(d) < addr);
    }
    return 0;
}

/* Report the missing SyncN implementation in this release. */
int sceDmaSyncN(void)
{
    printf("DSyncN: not installed yet. sorry\n");
    return 0;
}

/* Report that synchronization timing is unavailable. */
void sceDmaLastSyncTime(void)
{
    printf("DLastSyncTime: not installed yet. sorry\n");
}

/* Stop the channel and return its previous start bit. */
int sceDmaPause(sceDmaChan *d)
{
    int running = d->chcr.STR;
    d->chcr.STR = 0;
    return running;
}

/* This release clears STR here too, just as in sceDmaPause. */
int sceDmaRestart(sceDmaChan *d)
{
    int running = d->chcr.STR;
    d->chcr.STR = 0;
    return running;
}

/* Report the unavailable DMA callback facility. */
int sceDmaCallback(void)
{
    printf("DCallback: not installed yet. sorry\n");
    return 0;
}
