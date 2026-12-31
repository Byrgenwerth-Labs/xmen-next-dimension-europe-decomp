#ifndef LIBPKT_H
#define LIBPKT_H
#include "kernel.h"
/* Packet layouts from the game's types.h. */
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
void sceGifPkAddGsData(sceGifPacket *, u_long);
void sceVif1PkAddUpkData128N(sceVif1Packet *, u_long128 *, u_int);
#endif
