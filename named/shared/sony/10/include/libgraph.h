#ifndef LIBGRAPH_H
#define LIBGRAPH_H
#include "ee.h"

/* SDK declarations from the game project's include/types.h. */
typedef struct {
    unsigned int EN1 : 1;
    unsigned int EN2 : 1;
    unsigned int CRTMD : 3;
    unsigned int MMOD : 1;
    unsigned int AMOD : 1;
    unsigned int SLBG : 1;
    unsigned int ALP : 8;
    unsigned int NFLD : 1;
    unsigned int p0 : 15;
    unsigned int EXVWINS : 10;
    unsigned int EXVWINE : 10;
    unsigned int EXSYNCMD : 1;
    unsigned int p1 : 11;
} tGS_PMODE;
typedef struct {
    unsigned int RC : 8;
    unsigned int LC : 13;
    unsigned int T1248 : 4;
    unsigned int SCLK : 2;
    unsigned int CMOD : 2;
    unsigned int INT : 1;
    unsigned int FFMD : 1;
    unsigned int EX : 1;
    unsigned int VHH : 1;
    unsigned int VHP : 1;
    unsigned int PRST : 1;
    unsigned int SINT : 1;
    unsigned int SHCL : 1;
    unsigned int PCK2 : 1;
    unsigned int SPML : 4;
    unsigned int p0 : 1;
    unsigned int DPMS : 2;
    unsigned int PHS : 1;
    unsigned int PVS : 1;
    unsigned int PEHS : 1;
    unsigned int PEVS : 1;
    unsigned int RFSH : 6;
    unsigned int p1 : 9;
} tGS_SMODE2;
typedef struct {
    unsigned int FBP : 9;
    unsigned int FBW : 6;
    unsigned int PSM : 5;
    unsigned int p0 : 12;
    unsigned int DBX : 11;
    unsigned int DBY : 11;
    unsigned int p1 : 10;
} tGS_DISPFB2;
typedef struct {
    unsigned int DX : 12;
    unsigned int DY : 11;
    unsigned int MAGH : 4;
    unsigned int MAGV : 2;
    unsigned int p0 : 3;
    unsigned int DW : 12;
    unsigned int DH : 11;
    unsigned int p1 : 9;
} tGS_DISPLAY2;
typedef struct {
    unsigned int R : 8;
    unsigned int G : 8;
    unsigned int B : 8;
    unsigned char p0;
    unsigned int p1;
} tGS_BGCOLOR;
typedef struct {
    unsigned long NLOOP : 15;
    unsigned long EOP : 1;
    unsigned long pad16 : 16;
    unsigned long id : 14;
    unsigned long PRE : 1;
    unsigned long PRIM : 11;
    unsigned long FLG : 2;
    unsigned long NREG : 4;
    unsigned long REGS0 : 4;
    unsigned long REGS1 : 4;
    unsigned long REGS2 : 4;
    unsigned long REGS3 : 4;
    unsigned long REGS4 : 4;
    unsigned long REGS5 : 4;
    unsigned long REGS6 : 4;
    unsigned long REGS7 : 4;
    unsigned long REGS8 : 4;
    unsigned long REGS9 : 4;
    unsigned long REGS10 : 4;
    unsigned long REGS11 : 4;
    unsigned long REGS12 : 4;
    unsigned long REGS13 : 4;
    unsigned long REGS14 : 4;
    unsigned long REGS15 : 4;
} sceGifTag;
typedef struct {
    unsigned long FBP : 9;
    unsigned long pad09 : 7;
    unsigned long FBW : 6;
    unsigned long pad22 : 2;
    unsigned long PSM : 6;
    unsigned long pad30 : 2;
    unsigned long FBMSK : 32;
} sceGsFrame;
typedef struct {
    unsigned long ZBP : 9;
    unsigned long pad09 : 15;
    unsigned long PSM : 4;
    unsigned long pad28 : 4;
    unsigned long ZMSK : 1;
    unsigned long pad33 : 31;
} sceGsZbuf;
typedef struct {
    unsigned long OFX : 16;
    unsigned long pad16 : 16;
    unsigned long OFY : 16;
    unsigned long pad48 : 16;
} sceGsXyoffset;
typedef struct {
    unsigned long SCAX0 : 11;
    unsigned long pad11 : 5;
    unsigned long SCAX1 : 11;
    unsigned long pad27 : 5;
    unsigned long SCAY0 : 11;
    unsigned long pad43 : 5;
    unsigned long SCAY1 : 11;
    unsigned long pad59 : 5;
} sceGsScissor;
typedef struct {
    unsigned long AC : 1;
    unsigned long pad01 : 63;
} sceGsPrmodecont;
typedef struct {
    unsigned long CLAMP : 1;
    unsigned long pad01 : 63;
} sceGsColclamp;
typedef struct {
    unsigned long DTHE : 1;
    unsigned long pad01 : 63;
} sceGsDthe;
typedef struct {
    unsigned long ATE : 1;
    unsigned long ATST : 3;
    unsigned long AREF : 8;
    unsigned long AFAIL : 2;
    unsigned long DATE : 1;
    unsigned long DATM : 1;
    unsigned long ZTE : 1;
    unsigned long ZTST : 2;
    unsigned long pad19 : 45;
} sceGsTest;
typedef struct {
    unsigned long PRIM : 3;
    unsigned long IIP : 1;
    unsigned long TME : 1;
    unsigned long FGE : 1;
    unsigned long ABE : 1;
    unsigned long AA1 : 1;
    unsigned long FST : 1;
    unsigned long CTXT : 1;
    unsigned long FIX : 1;
    unsigned long pad11 : 53;
} sceGsPrim;
typedef struct {
    u_int R : 8;
    u_int G : 8;
    u_int B : 8;
    u_int A : 8;
    float Q;
} sceGsRgbaq;
typedef struct {
    unsigned long X : 16;
    unsigned long Y : 16;
    unsigned long Z : 32;
} sceGsXyz;
typedef struct {
    unsigned long SBP : 14;
    unsigned long pad14 : 2;
    unsigned long SBW : 6;
    unsigned long pad22 : 2;
    unsigned long SPSM : 6;
    unsigned long pad30 : 2;
    unsigned long DBP : 14;
    unsigned long pad46 : 2;
    unsigned long DBW : 6;
    unsigned long pad54 : 2;
    unsigned long DPSM : 6;
    unsigned long pad62 : 2;
} sceGsBitbltbuf;
typedef struct {
    unsigned long SSAX : 11;
    unsigned long pad11 : 5;
    unsigned long SSAY : 11;
    unsigned long pad27 : 5;
    unsigned long DSAX : 11;
    unsigned long pad43 : 5;
    unsigned long DSAY : 11;
    unsigned long DIR : 2;
    unsigned long pad61 : 3;
} sceGsTrxpos;
typedef struct {
    unsigned long RRW : 12;
    unsigned long pad12 : 20;
    unsigned long RRH : 12;
    unsigned long pad44 : 20;
} sceGsTrxreg;
typedef struct {
    unsigned long pad00;
} sceGsFinish;
typedef struct {
    unsigned long XDR : 2;
    unsigned long pad02 : 62;
} sceGsTrxdir;
typedef struct {
    tGS_PMODE pmode;
    tGS_SMODE2 smode2;
    tGS_DISPFB2 dispfb;
    tGS_DISPLAY2 display;
    tGS_BGCOLOR bgcolor;
} sceGsDispEnv;
typedef struct {
    sceGsFrame frame1;
    u_long frame1addr;
    sceGsZbuf zbuf1;
    long zbuf1addr;
    sceGsXyoffset xyoffset1;
    long xyoffset1addr;
    sceGsScissor scissor1;
    long scissor1addr;
    sceGsPrmodecont prmodecont;
    long prmodecontaddr;
    sceGsColclamp colclamp;
    long colclampaddr;
    sceGsDthe dthe;
    long dtheaddr;
    sceGsTest test1;
    long test1addr;
} sceGsDrawEnv1;
typedef struct {
    sceGsFrame frame2;
    u_long frame2addr;
    sceGsZbuf zbuf2;
    long zbuf2addr;
    sceGsXyoffset xyoffset2;
    long xyoffset2addr;
    sceGsScissor scissor2;
    long scissor2addr;
    sceGsPrmodecont prmodecont;
    long prmodecontaddr;
    sceGsColclamp colclamp;
    long colclampaddr;
    sceGsDthe dthe;
    long dtheaddr;
    sceGsTest test2;
    long test2addr;
} sceGsDrawEnv2;
typedef struct {
    sceGsTest testa;
    long testaaddr;
    sceGsPrim prim;
    long primaddr;
    sceGsRgbaq rgbaq;
    long rgbaqaddr;
    sceGsXyz xyz2a;
    long xyz2aaddr;
    sceGsXyz xyz2b;
    long xyz2baddr;
    sceGsTest testb;
    long testbaddr;
} sceGsClear;
typedef struct {
    sceGsDispEnv disp[2];
    sceGifTag giftag0;
    sceGsDrawEnv1 draw0;
    sceGsClear clear0;
    sceGifTag giftag1;
    sceGsDrawEnv1 draw1;
    sceGsClear clear1;
} sceGsDBuff;
typedef struct {
    sceGsDispEnv disp[2];
    sceGifTag giftag0;
    sceGsDrawEnv1 draw01;
    sceGsDrawEnv2 draw02;
    sceGsClear clear0;
    sceGifTag giftag1;
    sceGsDrawEnv1 draw11;
    sceGsDrawEnv2 draw12;
    sceGsClear clear1;
} sceGsDBuffDc;
typedef struct {
    u_int vifcode[4];
    sceGifTag giftag;
    sceGsBitbltbuf bitbltbuf;
    long bitbltbufaddr;
    sceGsTrxpos trxpos;
    long trxposaddr;
    sceGsTrxreg trxreg;
    long trxregaddr;
    sceGsFinish finish;
    long finishaddr;
    sceGsTrxdir trxdir;
    long trxdiraddr;
} sceGsStoreImage;
#endif
