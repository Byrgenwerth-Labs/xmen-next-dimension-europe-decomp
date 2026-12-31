/* Original libvifpk.c. File suffix ours to preserve object boundaries. */
#include "packet.h"

/* Pad to a quadword and add the payload length to the pending DMA tag. */
u_long128 *sceVif1PkTerminate(sceVif1Packet *packet)
{
    u_int *p = packet->pCurrent;
    u_long128 *tag = packet->pDmaTag;
    while ((u_int)p & QWORD_WORD_MASK)
        *p++ = 0;
    if (tag) {
        int count = (u_long128 *)p - tag - 1;
        *(u_int *)tag += count;
    }
    packet->pCurrent = p;
    packet->pDmaTag = 0;
    return (u_long128 *)p;
}
