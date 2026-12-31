/* graphdev.c - separate libgraph object for sceGszbufaddr. */
#include "libgraph.h"

#define GS_PSMCT16 2
/* sceGsInterMode and sceGsFFMode are the first and third halfwords. */
#define GS_MODE_MASK 0x0000ffff0000ffffUL
#define GS_INTERLACED_FIELD 1

/* Place Z after one interlaced field buffer or two normal buffers. */
short sceGszbufaddr(short psm, short w, short h)
{
    sceGsGParam *param = sceGsGetGParam();
    int columns = (w + 63) / 64;
    int rows;

    if (psm & GS_PSMCT16)
        rows = (h + 63) / 64;
    else
        rows = (h + 31) / 32;
    if ((*(unsigned long *)param & GS_MODE_MASK) == GS_INTERLACED_FIELD)
        return columns * rows;
    return columns * rows * 2;
}
