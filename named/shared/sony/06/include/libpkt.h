#ifndef LIBPKT_H
#define LIBPKT_H
#include "ee.h"

/* Layouts from the game project, include/types.h. */
typedef struct {
    unsigned int *pCurrent;
    u_long128 *pBase;
    u_long128 *pDmaTag;
    unsigned int *pVifCode;
    unsigned int numlen;
    unsigned long *pGifTag;
    unsigned int pad12;
    unsigned int pad13;
} sceVif1Packet;

#endif
