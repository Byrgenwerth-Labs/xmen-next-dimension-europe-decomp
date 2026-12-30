/* Original libvifpk.c. File suffix ours to preserve object boundaries. */
#include "packet.h"

/* Align a DIRECT command so its payload starts on a quadword. */
void sceVif1PkOpenDirectCode(sceVif1Packet *packet, int flag)
{
    sceVif1PkAlign(packet, QWORD_LOG2_WORDS, QWORD_LAST_WORD);
    packet->pVifCode = packet->pCurrent;
    *packet->pCurrent++ = flag ? VIF_DIRECT | VIF_IRQ : VIF_DIRECT;
}
