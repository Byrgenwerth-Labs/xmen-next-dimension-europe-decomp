#ifndef LIBIPU_H
#define LIBIPU_H

#include "libdma.h"

/* Public IPU image formats and DMA context. */
typedef struct {
    u_char y[256];
    u_char cb[64];
    u_char cr[64];
} sceIpuRAW8;

typedef struct {
    short y[256];
    short cb[64];
    short cr[64];
} sceIpuRAW16;

typedef struct {
    u_int pix[256];
} sceIpuRGB32;

typedef struct {
    u_short pix[256];
} sceIpuRGB16;

typedef struct {
    u_int d4madr;
    u_int d4tadr;
    u_int d4qwc;
    u_int d4chcr;
    u_int d3madr;
    u_int d3qwc;
    u_int d3chcr;
    u_int ipubp;
    u_int ipuctrl;
} sceIpuDmaEnv;

/* IPU register and command names are ours. */
#define IPU_CMD     EE_REG32(0x10002000)
#define IPU_CMD64   (*(long *)0x10002000)
#define IPU_CTRL    EE_REG32(0x10002010)
#define IPU_BP      EE_REG32(0x10002020)
#define IPU_TOP     (*(long *)0x10002030)
#define IPU_BUSY    0x80000000
#define IPU_RESET   0x40000000
#define IPU_ECD     0x4000
#define IPU_BCLR    0
#define IPU_BDEC    0x20000000
#define IPU_VDEC    0x30000000
#define IPU_FDEC    0x40000000
#define IPU_SETIQ   0x50000000
#define IPU_SETNIQ  0x58000000
#define IPU_CSC     0x70000000
#define IPU_CMD_ID  28
#define IPU_PCT     24
#define IPU_QST     22
#define IPU_IVF     21
#define IPU_AS      20
#define IPU_IDP     16

void sceIpuInit(void);
int sceIpuSync(int mode, int timeout);

#endif
