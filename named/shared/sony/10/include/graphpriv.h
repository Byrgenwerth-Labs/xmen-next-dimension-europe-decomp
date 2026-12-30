#ifndef GRAPHPRIV_H
#define GRAPHPRIV_H
#include "libgraph.h"

#define GS_PMODE REG64(0x12000000)
#define GS_SMODE2 REG64(0x12000020)
#define GS_V1_DISPFB2 REG64(0x12000070)
#define GS_V1_DISPLAY2 REG64(0x12000080)
#define GS_DISPFB2 REG64(0x12000090)
#define GS_DISPLAY2 REG64(0x120000a0)
#define GS_V1_BGCOLOR REG64(0x120000c0)
#define GS_BGCOLOR REG64(0x120000e0)
#define GS_CSR REG64(0x12001000)
#define GS_BUSDIR REG64(0x12001040)
#define GS_FIELD 13
#define INTC_VBLANK_S 2
#define GS_CENTER 2048
#define GS_COORD(x) ((u_long)(x) << 4)
#define GS_BITS(field) (*(u_long *)&(field))
#define GIF_CLEAR(tag) (*(u_long128 *)&(tag) = 0)
#define GIF_AD 14
#define GS_INTERLACE 1
#define GS_FRAME 1
#define GS_NTSC 2
#define GS_PAL 3
#define GS_CSR_FINISH 0x002
#define GS_CSR_FLUSH 0x100
#define GS_CSR_RESET 0x200
#define GS_IMR_ALL 0xff00

#define GS_SET_XYOFFSET(ofx, ofy) \
    ((u_long)(ofx) | ((u_long)(ofy) << 32))
#define GS_SET_PMODE(en1, en2, mmod, amod, slbg, alp) \
    ((u_long)(en1) | ((u_long)(en2) << 1) | (1UL << 2) | \
     ((u_long)(mmod) << 5) | ((u_long)(amod) << 6) | \
     ((u_long)(slbg) << 7) | ((u_long)(alp) << 8))
#define GS_SET_SMODE2(inter, ffmd, dpms) \
    ((u_long)(inter) | ((u_long)(ffmd) << 1) | ((u_long)(dpms) << 2))
#define GS_SET_DISPFB2(fbp, fbw, psm, dbx, dby) \
    (((u_long)(fbp) & 0x1ff) | (((u_long)(psm) & 0x0f) << 15) | \
     (((u_long)(fbw) & 0x3f) << 9) | (((u_long)(dbx) & 0x7ff) << 32) | \
     (((u_long)(dby) & 0x7ff) << 43))
#define GS_SET_DISPLAY2(dx, dy, magh, magv, dw, dh) \
    (((u_long)(dx) & 0xfff) | (((u_long)(dy) & 0xfff) << 12) | \
     ((u_long)(magh) << 23) | ((u_long)(magv) << 27) | \
     ((u_long)(dw) << 32) | ((u_long)(dh) << 44))

#define D1_CHCR REG32(0x10009000)
#define D1_MADR REG32(0x10009010)
#define D1_QWC REG32(0x10009020)
#define D_CHCR_STR 0x100
#define D_CHCR_TO_VIF1 0x101
#define D_CHCR_FROM_VIF1 0x100

#define VIF1_STAT_FDR 0x00800000
#define VIF1_STAT_FQC_MASK 0x1f000000
#define VIF_MSKPATH3_OFF 0x06000000

/* Type names are ours: EE GIF and VIF1 register layouts. */
typedef struct {
    u_int ctrl;
    u_int pad0[3];
    u_int mode;
    u_int pad1[3];
    u_int stat;
} EeGifRegs;

typedef struct {
    u_int stat;
    u_int pad0[3];
    u_int fbrst;
    u_int pad1[3];
    u_int err;
} EeVif1Regs;

typedef struct {
    u_long128 data;
} EeVif1Fifo;

/* Type name is ours: 128-bit VIF1 FIFO packet quadword. */
typedef union {
    u_int word[4];
    u_long128 quad;
} GsVifPacket;

#define GIF_REGS ((EeGifRegs *)0x10003000)
#define VIF1_REGS ((EeVif1Regs *)0x10003c00)
#define VIF1_FIFO ((EeVif1Fifo *)0x10005000)

enum {
    GS_XYOFFSET_2 = 0x19, GS_PRMODECONT = 0x1a, GS_SCISSOR_2 = 0x41,
    GS_DTHE = 0x45, GS_COLCLAMP = 0x46, GS_TEST_2 = 0x48,
    GS_FRAME_2 = 0x4d, GS_ZBUF_2 = 0x4f
};

enum {
    GS_PSMCT32 = 0, GS_PSMCT24 = 1, GS_PSMCT16 = 2, GS_PSMCT16S = 10,
    GS_PSMT8 = 19, GS_PSMT4 = 20, GS_PSMT8H = 27, GS_PSMT4HL = 36,
    GS_PSMT4HH = 44, GS_PSMZ32 = 48, GS_PSMZ24 = 49, GS_PSMZ16 = 50,
    GS_PSMZ16S = 58
};

extern short sceGsInterMode, sceGsOutMode, sceGsFFMode, sceGsVersion;
extern int (*sceGsVSCfunc)(int);
extern int sceGsVSCid;

u_long GsGetIMR(void);
u_long GsPutIMR(u_long imr);
void SetGsCrt(int inter, int omode, int ffmode);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
void VSync(void);
long VSync2(void);

int sceGsPutDrawEnv(sceGifTag *tag);
void sceGsPutDispEnv(sceGsDispEnv *env);
short sceGszbufaddr(short psm, short w, short h);
void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefDrawEnv2(sceGsDrawEnv2 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefClear(sceGsClear *clear, int ztest, int x, int y, int w, int h,
                     int r, int g, int b, int a, int z);
void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
void sceGsSetDefDBuff(sceGsDBuff *dp, short psm, short w, short h,
                      short ztest, short zpsm, short clear);
void sceGsSetHalfOffset2(sceGsDrawEnv2 *draw, short centerx, short centery, short halfoff);
void sceGsSetDefDBuffDc(sceGsDBuffDc *dp, short psm, short w, short h,
                        short ztest, short zpsm, short clear);
void sceGsSwapDBuffDc(sceGsDBuffDc *dp, int id);
int sceGsSyncV(int mode);
int sceGsExecStoreImage(sceGsStoreImage *sp, u_long128 *dstaddr);
int (*sceGsSyncVCallback(int (*func)(int)))(int);
#endif
