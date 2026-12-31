#ifndef LIBDMA_H
#define LIBDMA_H

#include "ee.h"

/* Public libdma . */
typedef struct {
    unsigned int DIR : 1;
    unsigned int p0 : 1;
    unsigned int MOD : 2;
    unsigned int ASP : 2;
    unsigned int TTE : 1;
    unsigned int TIE : 1;
    unsigned int STR : 1;
    unsigned int p1 : 7;
    unsigned int TAG : 16;
} tD_CHCR;

struct _sceDmaTag {
    u_short qwc;
    u_char mark;
    u_char id;
    struct _sceDmaTag *next;
    u_int p[2];
};
typedef struct _sceDmaTag sceDmaTag;

typedef struct {
    u_char sts;
    u_char std;
    u_char mfd;
    u_char rcycle;
    u_short express;
    u_short notify;
    u_short sqwc;
    u_short tqwc;
    void *rbadr;
    u_int rbmsk;
} sceDmaEnv;

typedef struct {
    tD_CHCR chcr;
    u_int p0[3];
    void *madr;
    u_int p1[3];
    u_int qwc;
    u_int p2[3];
    sceDmaTag *tadr;
    u_int p3[3];
    void *as0;
    u_int p4[3];
    void *as1;
    u_int p5[3];
    u_int p6[4];
    u_int p7[4];
    void *sadr;
    u_int p8[3];
} sceDmaChan;

/* EE channel registers and DMAC controls. */
#define D3_CHCR     EE_REG32(0x1000b000)
#define D3_MADR     EE_REG32(0x1000b010)
#define D3_QWC      EE_REG32(0x1000b020)
#define D4_CHCR     EE_REG32(0x1000b400)
#define D4_MADR     EE_REG32(0x1000b410)
#define D4_QWC      EE_REG32(0x1000b420)
#define D4_TADR     EE_REG32(0x1000b430)
#define D8_CHCR     EE_REG32(0x1000d000)
#define D8_MADR     EE_REG32(0x1000d010)
#define D8_QWC      EE_REG32(0x1000d020)
#define D8_SADR     EE_REG32(0x1000d080)
#define D9_CHCR     EE_REG32(0x1000d400)
#define D9_MADR     EE_REG32(0x1000d410)
#define D9_QWC      EE_REG32(0x1000d420)
#define D9_TADR     EE_REG32(0x1000d430)
#define D9_SADR     EE_REG32(0x1000d480)
#define D_STAT      EE_REG32(0x1000e010)
#define D_ENABLER   EE_REG32(0x1000f520)
#define D_ENABLEW   EE_REG32(0x1000f590)
#define DMAC_VIF1   ((sceDmaChan *)0x10009000)
#define DMAC_GIF    ((sceDmaChan *)0x1000a000)
#define DMA_SUSPEND 0x10000
#define DMA_START_BIT 8
#define DMA_START   (1 << DMA_START_BIT)
#define DMA_ACTIVE(chcr) (((chcr) >> DMA_START_BIT) & 1)
#define DMA_TO_DEVICE 1
#define DMA_CHAIN   4
#define DMA_SPR     0x80000000
#define DMA_IPU_FROM 3
#define DMA_IPU_TO  4
#define DMA_REF     3
#define DMA_REFE    0
#define MAX_DMA_QWC 0xffff
#define DMA_HOLD    0x1000 /* guess: suspend bit written to D_ENABLEW */
#define D_CHCR(chan) (*(u_int *)&(chan)->chcr)

#define DMA_TAG(phys, id, qwc) (((u_long)(phys) << 32) | ((u_long)(id) << 28) | (u_int)(qwc))

/* 128-bit EE DMA tag written via lower 64 bits: type name is ours. */
typedef struct {
    u_long lo;
    u_long hi;
} DmaTag;

int sceDmaPause(sceDmaChan *chan);

#endif
