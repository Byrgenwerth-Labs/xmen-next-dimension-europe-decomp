/* Original libvifpk.c. File suffix ours to preserve object boundaries. */
#include "packet.h"

/* Close the previous transfer and open a CNT tag. */
void sceVif1PkCnt(sceVif1Packet *packet, u_int flag)
{
    u_int *p;
    packet->pDmaTag = sceVif1PkTerminate(packet);
    p = packet->pCurrent;
    *p++ = DMA_CNT | flag;
    *p = 0;
    packet->pCurrent = p + 1;
    packet->pVifCode = 0;
}
