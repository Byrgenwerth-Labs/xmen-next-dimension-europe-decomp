#ifndef LIBGRAPH_H
#define LIBGRAPH_H

/* Layouts from the game project, include/types.h. */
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
    unsigned long OFX : 16;
    unsigned long pad16 : 16;
    unsigned long OFY : 16;
    unsigned long pad48 : 16;
} sceGsXyoffset;

typedef struct {
    unsigned long ZBP : 9;
    unsigned long pad09 : 15;
    unsigned long PSM : 4;
    unsigned long pad28 : 4;
    unsigned long ZMSK : 1;
    unsigned long pad33 : 31;
} sceGsZbuf;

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
    unsigned int R : 8;
    unsigned int G : 8;
    unsigned int B : 8;
    unsigned int A : 8;
    float Q;
} sceGsRgbaq;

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
    unsigned long X : 16;
    unsigned long Y : 16;
    unsigned long Z : 32;
} sceGsXyz;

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
    unsigned long DTHE : 1;
    unsigned long pad01 : 63;
} sceGsDthe;

typedef struct {
    unsigned long CLAMP : 1;
    unsigned long pad01 : 63;
} sceGsColclamp;

typedef struct {
    short sceGsInterMode;
    short sceGsOutMode;
    short sceGsFFMode;
    short sceGsVersion;
    int (*sceGsVSCfunc)();
    int sceGsVSCid;
} sceGsGParam;

typedef struct {
    sceGsFrame frame1;
    unsigned long frame1addr;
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

sceGsGParam *sceGsGetGParam(void);
short sceGszbufaddr(short psm, short w, short h);

#endif
