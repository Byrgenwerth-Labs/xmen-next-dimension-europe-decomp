/* Original libvifpk.c. */
#include "packet.h"

/* Close the previous transfer and open an END tag. */
void sceVif1PkEnd(sceVif1Packet *packet, u_int flag)
{
    u_int *p;
    packet->pDmaTag = sceVif1PkTerminate(packet);
    p = packet->pCurrent;
    *p++ = DMA_END | flag;
    *p = 0;
    packet->pCurrent = p + 1;
    packet->pVifCode = 0;
}
