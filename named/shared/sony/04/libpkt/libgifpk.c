/* libgifpk.c. Build GIF packets in a DMA chain. */
#include "libpkt.h"

/* Open the final block of inline data. */
void sceGifPkEnd(sceGifPacket *packet, u_int word0, u_int word1, u_int flag)
{
    packet->pDmaTag = sceGifPkTerminate(packet);
    *packet->pCurrent++ = DMA_TAG_END | flag;
    *packet->pCurrent++ = 0;
    *packet->pCurrent++ = word0;
    *packet->pCurrent++ = word1;
}

/* Reference an external block of quadwords. */
void sceGifPkRef(sceGifPacket *packet, u_long128 *addr, u_int qwc,
                 u_int word0, u_int word1, u_int flag)
{
    sceGifPkTerminate(packet);
    *packet->pCurrent++ = flag | DMA_TAG_REF | qwc;
    *packet->pCurrent++ = (u_int)addr & DMA_ADDR_MASK;
    *packet->pCurrent++ = word0;
    *packet->pCurrent++ = word1;
}

/* Open a counted block of inline data. */
void sceGifPkCnt(sceGifPacket *packet, u_int word0, u_int word1, u_int flag)
{
    packet->pDmaTag = sceGifPkTerminate(packet);
    *packet->pCurrent++ = DMA_TAG_CNT | flag;
    *packet->pCurrent++ = 0;
    *packet->pCurrent++ = word0;
    *packet->pCurrent++ = word1;
}

/* Save the position of a GIF tag before emitting it. */
void sceGifPkOpenGifTag(sceGifPacket *packet, u_long128 giftag)
{
    packet->pGifTag = (u_long *)packet->pCurrent;
    *(u_long128 *)packet->pCurrent = giftag;
    packet->pCurrent += 4;
}

/* Return the number of complete quadwords emitted. */
u_int sceGifPkSize(sceGifPacket *packet)
{
    return ((u_int)packet->pCurrent - (u_int)packet->pBase) >> 4;
}

/* Append an A+D register write. */
void sceGifPkAddGsAD(sceGifPacket *packet, u_int address, u_long data)
{
    u_long *p = (u_long *)packet->pCurrent;
    *p++ = data;
    *p++ = address;
    packet->pCurrent = (u_int *)p;
}

/* Attach a packet to its backing store. */
void sceGifPkInit(sceGifPacket *packet, u_long128 *base)
{
    packet->pBase = base;
    packet->pCurrent = (u_int *)base;
    packet->pDmaTag = 0;
}

/* Reuse the packet buffer from the start. */
void sceGifPkReset(sceGifPacket *packet)
{
    packet->pCurrent = (u_int *)packet->pBase;
    packet->pDmaTag = 0;
}

/* Reserve n words and return a pointer to the first. */
u_int *sceGifPkReserve(sceGifPacket *packet, u_int n)
{
    u_int *p = packet->pCurrent;
    packet->pCurrent += n;
    return p;
}
