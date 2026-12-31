/* graphdev.c. GS setup, transfer packets and path synchronization.
 * The executable links several objects built from this source name.
 * The CRT and callback state is in reset/graphdev.c (descriptor 185). */
#include "libgraph.h"
#include "libdev.h"
#include "libdma.h"

/* Build the host-to-local transfer and image tags. The EE sync barrier
 * orders the packet stores before the caller can submit it to DMA. */
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm,
                         short x, short y, short w, short h)
{
    int qwc = 0;
    switch (dpsm) {
    case GS_PSMCT32: case GS_PSMZ32:
        qwc = w * h >> 2;
        break;
    case GS_PSMCT24: case GS_PSMZ24:
        qwc = w * h * 3 >> 4;
        break;
    case GS_PSMCT16: case GS_PSMCT16S: case GS_PSMZ16: case GS_PSMZ16S:
        qwc = w * h >> 3;
        break;
    case GS_PSMT8: case GS_PSMT8H:
        qwc = w * h >> 4;
        break;
    case GS_PSMT4: case GS_PSMT4HL: case GS_PSMT4HH:
        qwc = w * h >> 5;
        break;
    }
    if (qwc > GS_MAX_LOOP) {
        scePrintf("sceGsSetDefLoadImage: too big size\r\n");
        return 0;
    }
    GIF_CLEAR(lp->giftag1);
    GIF_CLEAR(lp->giftag0);
    lp->giftag0.NLOOP = 4;
    lp->giftag0.NREG = 1;
    lp->giftag0.REGS0 = GIF_AD;
    GS_WRITE(lp->bitbltbuf, (u_long)dbp << 32 | (u_long)dbw << 48 | (u_long)dpsm << 56);
    lp->bitbltbufaddr = GS_REG_BITBLTBUF;
    GS_WRITE(lp->trxpos, (u_long)x << 32 | (u_long)y << 48);
    lp->trxposaddr = GS_REG_TRXPOS;
    GS_WRITE(lp->trxreg, (u_long)w | (u_long)h << 32);
    lp->trxregaddr = GS_REG_TRXREG;
    GS_WRITE(lp->trxdir, 0);
    lp->trxdiraddr = GS_REG_TRXDIR;
    lp->giftag1.NLOOP = qwc;
    lp->giftag1.EOP = 1;
    lp->giftag1.FLG = GIF_IMAGE;
    __asm__("sync");
    return 6;
}

/* Build a local-to-host transfer with FINISH, then issue the EE sync barrier. */
int sceGsSetDefStoreImage(sceGsStoreImage *sp, short sbp, short sbw, short spsm,
                          short x, short y, short w, short h)
{
    sp->vifcode[0] = 0;
    sp->vifcode[1] = VIF_MSKPATH3;
    sp->vifcode[2] = VIF_FLUSHA;
    sp->vifcode[3] = VIF_DIRECT | 6;
    GIF_CLEAR(sp->giftag);
    sp->giftag.NLOOP = 5;
    sp->giftag.EOP = 1;
    sp->giftag.NREG = 1;
    sp->giftag.REGS0 = GIF_AD;
    GS_WRITE(sp->bitbltbuf, (u_long)sbp | (u_long)sbw << 16 | (u_long)spsm << 24);
    sp->bitbltbufaddr = GS_REG_BITBLTBUF;
    GS_WRITE(sp->trxpos, (u_long)x | (u_long)y << 16);
    sp->trxposaddr = GS_REG_TRXPOS;
    GS_WRITE(sp->trxreg, (u_long)w | (u_long)h << 32);
    sp->trxregaddr = GS_REG_TRXREG;
    GS_WRITE(sp->finish, 0);
    sp->finishaddr = GS_REG_FINISH;
    GS_WRITE(sp->trxdir, 1);
    sp->trxdiraddr = GS_REG_TRXDIR;
    __asm__("sync");
    return 7;
}

/* Fill both environments, optional clear sprites and their packed GIF tags. */
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h,
                      short ztest, short zpsm, short clear)
{
    sceGsGParam *gp = sceGsGetGParam();
    int depth;
    sceGsSetDefDispEnv(&dp->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&dp->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&dp->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&dp->draw1, psm, w, h, ztest, zpsm);
    if (clear) {
        int x = GS_CENTER - (w >> 1), y = GS_CENTER - (h >> 1);
        sceGsSetDefClear(&dp->clear0, ztest, x, y, w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&dp->clear1, ztest, x, y, w, h, 0, 0, 0, 0, 0);
    }
    GIF_CLEAR(dp->giftag0);
    GIF_CLEAR(dp->giftag1);
    dp->giftag0.NLOOP = clear ? GS_DRAW_WRITES + GS_CLEAR_WRITES : GS_DRAW_WRITES;
    dp->giftag0.EOP = 1;
    dp->giftag0.NREG = 1;
    dp->giftag0.REGS0 = GIF_AD;
    dp->giftag1.NLOOP = clear ? GS_DRAW_WRITES + GS_CLEAR_WRITES : GS_DRAW_WRITES;
    dp->giftag1.EOP = 1;
    dp->giftag1.NREG = 1;
    dp->giftag1.REGS0 = GIF_AD;
    depth = sceGszbufaddr(psm, w, h);
    if ((gp->sceGsInterMode == GS_INTERLACE && gp->sceGsFFMode == GS_FRAME) ||
        !gp->sceGsInterMode) {
        int frameBase = depth >> 1;
        /* Guess from the sign extension and the short display parameters. */
        short displayBase = frameBase;
        dp->disp[1].dispfb.FBP = displayBase;
        dp->draw0.frame1.FBP = frameBase;
    }
}

/* Set up flush, filtering, texture and clamp registers, followed by EE sync.
 * The entry shifts suggest a short for flush (guess). */
int sceGsSetDefTexEnv(sceGsTexEnv *tex, short flush, short tbp0, short tbw,
                      short psm, short w, short h, short tfx, short cbp,
                      short cpsm, short cld, short filter)
{
    if (flush) {
        tex->texflushaddr = GS_REG_TEXFLUSH;
    } else {
        tex->texflushaddr = GS_REG_NOP;
    }
    GS_WRITE(tex->texflush, 0);
    tex->tex01addr = GS_REG_TEX0_1;
    GS_WRITE(tex->tex01, (u_long)tbp0 | (u_long)tbw << 14 | (u_long)psm << 20 |
             (u_long)w << 26 | (u_long)h << 30 | 1UL << 34 | (u_long)tfx << 35 |
             (u_long)cbp << 37 | (u_long)cpsm << 51 | (u_long)cld << 61);
    tex->tex11addr = GS_REG_TEX1_1;
    GS_WRITE(tex->tex11, (u_long)(filter & 1) << 5 | (u_long)filter << 6);
    tex->clamp1addr = GS_REG_CLAMP_1;
    GS_WRITE(tex->clamp1, GS_CLAMP_UV);
    __asm__("sync");
    return 4;
}

#define D1_CHCR EE_IO(u_int, 0x10009000)
#define D1_MADR EE_IO(u_int, 0x10009010)
#define D1_QWC EE_IO(u_int, 0x10009020)
#define D1_TADR EE_IO(u_int, 0x10009030)
#define D2_CHCR EE_IO(u_int, 0x1000a000)
#define D2_MADR EE_IO(u_int, 0x1000a010)
#define D2_QWC EE_IO(u_int, 0x1000a020)
#define D2_TADR EE_IO(u_int, 0x1000a030)
#define GIF_STAT EE_IO(u_int, 0x10003020)
#define GIF_PATH 0xc00
#define VU1_RUN 0x100
#define PATH_TIMEOUT 0x1000000
#define BUSY_DMA1 1
#define BUSY_DMA2 2
#define BUSY_VIF1 4
#define BUSY_VU1 8
#define BUSY_GIF 16

/* Poll VU1 through the COP2 VPU-STAT special register. */
static inline u_int vuStatus(void)
{
    u_int status;
    __asm__ volatile ("cfc2 %0,$29" : "=r"(status));
    return status;
}

/* Dump both DMA channels and the downstream stages on timeout. */
static inline int reportTimeout(const char *message)
{
    scePrintf(message);
    scePrintf("\t<D1_CHCR=%08x:", D1_CHCR);
    scePrintf("D1_TADR=%08x:", D1_TADR);
    scePrintf("D1_MADR=%08x:", D1_MADR);
    scePrintf("D1_QWC=%08x>\r\n", D1_QWC);
    scePrintf("\t<D2_CHCR=%08x:", D2_CHCR);
    scePrintf("D2_TADR=%08x:", D2_TADR);
    scePrintf("D2_MADR=%08x:", D2_MADR);
    scePrintf("D2_QWC=%08x>\r\n", D2_QWC);
    scePrintf("\t<VIF1_STAT=%08x:", VIF_STAT(VIF1_BASE));
    scePrintf("GIF_STAT=%08x>\r\n", GIF_STAT);
    return -1;
}

/* Wait for each stage, or report a bit for each busy stage in poll mode.
 * VU1 status reads use the COP2 instruction above. */
int sceGsSyncPath(int mode, u_short timeout)
{
    u_int count = 0;
    int busy = 0;
    u_int status;

    if (!mode) {
        while (D1_CHCR & DMA_START) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: DMA Ch.1 does not terminate\r\n");
            }
        }
        while (D2_CHCR & DMA_START) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: DMA Ch.2 does not terminate\r\n");
            }
        }
        while (VIF_STAT(VIF1_BASE) & (VIF1_FQC | VIF_VPS)) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: VIF1 does not terminate\r\n");
            }
        }
        status = vuStatus();
        while (status & VU1_RUN) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: VU1 does not terminate\r\n");
            }
            status = vuStatus();
        }
        while (GIF_STAT & GIF_PATH) {
            if (count++ > PATH_TIMEOUT) {
                return reportTimeout("sceGsSyncPath: GIF does not terminate\r\n");
            }
        }
        return 0;
    }
    if (D1_CHCR & DMA_START) busy |= BUSY_DMA1;
    if (D2_CHCR & DMA_START) busy |= BUSY_DMA2;
    if (VIF_STAT(VIF1_BASE) & (VIF1_FQC | VIF_VPS)) busy |= BUSY_VIF1;
    status = vuStatus();
    if (status & VU1_RUN) busy |= BUSY_VU1;
    if (GIF_STAT & GIF_PATH) busy |= BUSY_GIF;
    return busy;
}

/* Display one buffer and submit the paired drawing packet. */
int sceGsSwapDBuff(sceGsDBuff *dp, int id)
{
    int result;
    id &= 1;
    sceGsPutDispEnv(&dp->disp[id]);
    if (id) {
        result = sceGsPutDrawEnv(&dp->giftag1);
    } else {
        result = sceGsPutDrawEnv(&dp->giftag0);
    }
    return result;
}

/* Center the scissor rectangle and optionally offset by half a line.
 * The return type is a guess based on the full XYOFFSET in v0. */
u_long sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff)
{
    u_long y = ((u_long)centery - ((u_long)(draw->scissor1.SCAY1 + 1) >> 1)) << 4;
    u_long x = ((u_long)centerx - ((u_long)(draw->scissor1.SCAX1 + 1) >> 1)) << 4;
    return GS_WRITE(draw->xyoffset1, x | ((halfoff ? y + 8 : y) << 32));
}

#define GIF_CTRL EE_IO(u_int, 0x10003000)
#define GIF_RESET 1
#define VIF_STCYCL_4_4 0x01000404
#define VIF_STMASK 0x20000000
#define VIF_STMOD 0x05000000
#define VIF_ITOP_CODE 0x04000000
#define VIF_UNMASK_PATH3 0x06000000
#define VIF_MASK_ME0 2
#define VU1_RESET 0x200
#define VIF_BASE_CODE 0x03000000
#define VIF_OFFSET_CODE 0x02000000

/* Reset VIF1 and GIF. The VU1 reset bit lives in COP2 FBRST (vi28),
 * which requires explicit EE coprocessor transfers and sync instructions. */
void sceGsResetPath(void)
{
    static u_int init_vif_regs[8] __attribute__((aligned(16))) = {
        VIF_STCYCL_4_4, VIF_STMASK, 0, VIF_STMOD,
        VIF_UNMASK_PATH3, VIF_BASE_CODE, VIF_OFFSET_CODE, VIF_ITOP_CODE
    };
    u_long128 *commands;
    VIF_FBRST(VIF1_BASE) = VIF_RESET;
    VIF_ERR(VIF1_BASE) = VIF_MASK_ME0;
    __asm__("sync\n\t"
            "cfc2 $4,$28\n\t"
            "ori $4,$4,%0\n\t"
            "ctc2 $4,$28\n\t"
            "sync.p"
            : : "i"(VU1_RESET) : "$4", "memory");
    commands = (u_long128 *)init_vif_regs;
    VIF1_FIFO_IO = commands[0];
    VIF1_FIFO_IO = commands[1];
    GIF_CTRL = GIF_RESET;
}
