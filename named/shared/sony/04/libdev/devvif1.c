/* devvif1.c. VIF1 control and state capture. */
#include "libdev.h"
#define BASE VIF1_BASE
static int sceDevVif1Sync(void);

/* Reset the interface and mask the two error interrupts.
 * The mask in v0 is the guessed return value. */
int sceDevVif1Reset(void)
{
    VIF_FBRST(BASE) = VIF_RESET;
    VIF_ERR(BASE) = VIF_ERR_MASK;
    return VIF_ERR_MASK;
}

/* Request a forced break or stop when the interface is active. */
int sceDevVif1Pause(int mode)
{
    int state = sceDevVif1Sync();
    if (!state) return 0;
    if (state == VIF_STOPPED) return 0;
    if (mode == 0) {
        VIF_FBRST(BASE) = VIF_BREAK;
    } else if (mode == 1) {
        VIF_FBRST(BASE) = VIF_STOP;
    }
    return 1;
}

/* Cancel a pending stop. */
int sceDevVif1Continue(void)
{
    if (sceDevVif1Sync() != VIF_STOPPED) {
        return 0;
    }
    VIF_FBRST(BASE) = VIF_RESUME;
    return 1;
}

/* Write the three error control bits. */
int sceDevVif1PutErr(int mii, int me0, int me1)
{
    int value = mii | (me0 << 1) | (me1 << 2);
    VIF_ERR(BASE) = value;
    return value;
}

/* Read the error control bits. */
int sceDevVif1GetErr(void)
{
    return VIF_ERR(BASE);
}

/* Classify the current interface status without waiting. */
static int sceDevVif1Sync(void)
{
    u_int stat = VIF_STAT(BASE);
    if (!(stat & VIF_VPS)) return VIF_IDLE;
    if (stat & VIF_STALL) return VIF_STOPPED;
    if (stat & VIF_WAIT_BITS) return VIF_WAIT;
    if (stat & VIF_ERR_BITS) return VIF_ERROR;
    return VIF_BUSY;
}

/* Save readable registers only while idle or stopped. */
int sceDevVif1GetCnd(sceDevVif1Cnd *cnd)
{
    u_int cycle = VIF_CYCLE(BASE);
    int state = sceDevVif1Sync();
    if (state != VIF_IDLE && state != VIF_STOPPED) {
        return 0;
    }
    cnd->row[0] = VIF_ROW(BASE, 0);
    cnd->row[1] = VIF_ROW(BASE, 1);
    cnd->row[2] = VIF_ROW(BASE, 2);
    cnd->row[3] = VIF_ROW(BASE, 3);
    cnd->col[0] = VIF_COL(BASE, 0);
    cnd->col[1] = VIF_COL(BASE, 1);
    cnd->col[2] = VIF_COL(BASE, 2);
    cnd->col[3] = VIF_COL(BASE, 3);
    cnd->mask = VIF_MASK(BASE);
    cnd->code = VIF_CODE(BASE);
    cnd->stat = VIF_STAT(BASE);
    cnd->itop = VIF_ITOP(BASE);
    cnd->itops = VIF_ITOPS(BASE);
    cnd->base = VIF_BASE(BASE);
    cnd->offset = VIF_OFST(BASE);
    cnd->top = VIF_TOP(BASE);
    cnd->tops = VIF_TOPS(BASE);
    cnd->mark = VIF_MARK(BASE);
    cnd->num = VIF_NUM(BASE);
    cnd->error = VIF_ERR_SAMPLE(BASE);
    cnd->cl = cycle;
    cnd->wl = cycle >> 8;
    cnd->cmod = VIF_MODE(BASE);
    return 1;
}

/* Send quadwords until the FIFO fills up. */
int sceDevVif1PutFifo(u_long128 *src, int qwc)
{
    int sent = 0;
    while (qwc--) {
        if (VIF_STAT(BASE) & VIF_FULL) return sent;
        VIF1_FIFO = *src++;
        ++sent;
    }
    return sent;
}

/* Drain at most qwc quadwords from the output FIFO. */
int sceDevVif1GetFifo(u_long128 *dst, int qwc)
{
    int received = 0;
    while (qwc--) {
        if (!(VIF_STAT(BASE) & VIF1_FQC)) return received;
        *dst++ = VIF1_FIFO_IO;
        ++received;
    }
    return received;
}
