/* Original libvifpk.c. File suffix ours to preserve object boundaries. */
#include "packet.h"

static char __ps2_libinfo__[16] = "PsIIlibpkt  2800";

/* Start a VIF1 packet with no pending DMA tag. */
void sceVif1PkInit(sceVif1Packet *packet, u_long128 *base)
{
    packet->pBase = base;
    packet->pCurrent = (u_int *)base;
    packet->pDmaTag = 0;
}
