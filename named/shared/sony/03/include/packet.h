/* Header name ours. Public types from the game types.h. */
#ifndef PACKET_H
#define PACKET_H
#include "ee.h"
typedef struct {
    u_int *pCurrent;
    u_long128 *pBase;
    u_long128 *pDmaTag;
    u_long *pGifTag;
} sceGifPacket;
typedef struct {
    u_int *pCurrent;
    u_long128 *pBase;
    u_long128 *pDmaTag;
    u_int *pVifCode;
    u_int numlen;
    u_long *pGifTag;
    u_int pad12;
    u_int pad13;
} sceVif1Packet;

enum { DMA_CNT = 0x10000000, DMA_REF = 0x30000000, DMA_END = 0x70000000,
       DMA_ADDR = 0x9fffffff, VIF_DIRECT = 0x50000000, VIF_IRQ = 0x80000000 };
/* sceVif1PkAlign takes the log2 of the word count and a word index. */
#define QWORD_LOG2_WORDS 2
#define QWORD_LAST_WORD  3
#define QWORD_WORD_MASK (QWORD_LAST_WORD * sizeof(u_int))
u_long128 *sceVif1PkTerminate(sceVif1Packet *);
void sceVif1PkAlign(sceVif1Packet *, int log2Words, int wordIndex);
#endif
