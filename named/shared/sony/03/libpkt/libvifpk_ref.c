/* Original libvifpk.c. File suffix ours to preserve object boundaries. */
#include "packet.h"

/* Emit a reference tag with its two VIF words. */
void sceVif1PkRef(sceVif1Packet *packet, void *data, u_int n, u_int code1, u_int code2, u_int flag)
{
    u_int *p;
    sceVif1PkTerminate(packet);
    p = packet->pCurrent;
    n |= DMA_REF;
    *p++ = flag | n;
    p[0] = (u_int)data & DMA_ADDR;
    p[1] = code1;
    p[2] = code2;
    packet->pCurrent = p + 3;
}
