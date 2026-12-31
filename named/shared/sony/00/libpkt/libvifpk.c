#include "libpkt.h"

/* Append quadwords to an open VIF1 UNPACK, in word order. */
void sceVif1PkAddUpkData128N(sceVif1Packet *packet, u_long128 *data, u_int n)
{
    u_long *src = (u_long *)data;
    while (n--) {
        u_long low = *src++;
        u_long high = *src++;
        *packet->pCurrent++ = (u_int)low;
        *packet->pCurrent++ = (u_int)(low >> 32);
        *packet->pCurrent++ = (u_int)high;
        *packet->pCurrent++ = (u_int)(high >> 32);
    }
}
