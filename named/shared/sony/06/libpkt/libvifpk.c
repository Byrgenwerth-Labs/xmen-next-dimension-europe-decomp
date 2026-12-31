/* libvifpk.c - VIF1 packet construction. */
#include "libpkt.h"

/* Pad to the requested word offset in a power-of-two block. */
void sceVif1PkAlign(sceVif1Packet *packet, unsigned int power, unsigned int offset)
{
    unsigned int mask = ~0U >> (32 - ((power + 2) & 31));
    unsigned int target = ((unsigned int)packet->pCurrent & ~mask) + (offset << 2);

    if (target < (unsigned int)packet->pCurrent)
        target += mask + 1;
    while ((unsigned int)packet->pCurrent < target)
        *packet->pCurrent++ = 0;  /* VIF NOP */
}
