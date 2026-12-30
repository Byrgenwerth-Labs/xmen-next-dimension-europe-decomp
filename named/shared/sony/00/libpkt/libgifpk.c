#include "libpkt.h"

/* Append the low and high words of a GS datum. */
void sceGifPkAddGsData(sceGifPacket *packet, u_long data)
{
    *packet->pCurrent++ = (u_int)data;
    *packet->pCurrent++ = (u_int)(data >> 32);
}
