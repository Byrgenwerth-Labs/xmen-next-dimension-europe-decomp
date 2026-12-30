#ifndef PACKET_H
#define PACKET_H
#include "ee.h"

/* Packet cursors from types.h. */
typedef struct {
    u_int *pCurrent;
    u_long128 *pBase, *pDmaTag;
    u_long *pGifTag;
} sceGifPacket;

typedef struct {
    u_int *pCurrent;
    u_long128 *pBase, *pDmaTag;
    u_int *pVifCode;
    u_int numlen;
    u_long *pGifTag;
    u_int pad12, pad13;
} sceVif1Packet;

#define GIF_TAG_DOUBLEWORDS 2
#define GIF_WORD_ALIGNMENT_MASK 0xc
#define GIF_FLG_MASK 3
#define GIF_FLG_SHIFT 58
#define GIF_NREG_SHIFT 60
#define GIF_REGLIST 1
#define GIF_IMAGE 2
#define GIF_MAX_REGS 16
#define VIF_WORD_BITS 32
#define VIF_NUM_MASK 0xffff0000
#define VIF_LEN_MASK 0xffff

void sceGifPkCloseGifTag(sceGifPacket *packet);
void sceVif1PkCloseUpkCode(sceVif1Packet *packet);

#endif
