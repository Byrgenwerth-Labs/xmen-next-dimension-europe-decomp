/* libgifpk.c (.mdebug 114). */
#include "packet.h"

/* Fill in NLOOP and pad the packet to a quadword boundary. */
void sceGifPkCloseGifTag(sceGifPacket *packet)
{
    u_long *tag = packet->pGifTag;
    u_int count = (u_long *)packet->pCurrent - tag - GIF_TAG_DOUBLEWORDS;
    u_long format = (*tag >> GIF_FLG_SHIFT) & GIF_FLG_MASK;
    u_int *current;

    if (format != GIF_REGLIST) {
        count >>= 1;
    }
    if (format != GIF_IMAGE) {
        u_int nreg = *tag >> GIF_NREG_SHIFT;
        if (!nreg) {
            nreg = GIF_MAX_REGS;
        }
        count = (count + nreg - 1) / nreg;
    }
    *tag += count;
    packet->pGifTag = NULL;
    current = packet->pCurrent;
    while ((u_int)current & GIF_WORD_ALIGNMENT_MASK) {
        *current++ = 0;
    }
    packet->pCurrent = current;
}
