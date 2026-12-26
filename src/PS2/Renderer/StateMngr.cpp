// StateMngr.cpp -- sets single registers of the GS

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "header_inline.h"

sceGifPacket CStateManager::m_packetGS;
CStateManager::SMGifTag CStateManager::m_giftag;

/*
================
CStateManager::SetState

Sends the value nData to the GS's register nReg at once, and waits until it has arrived. The packet is made in the scratchpad
================
*/
void CStateManager::SetState(unsigned int nReg, unsigned long nData)
{
    u_long128 a;

    m_giftag.l[0] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    m_giftag.l[1] = SCE_GIF_PACKED_AD;

    sceGifPkInit(&m_packetGS, (u_long128 *) 0x70000000);
    sceGifPkReset(&m_packetGS);

    sceGifPkEnd(&m_packetGS, 0, 0, 0);
    a = m_giftag.l128;
    sceGifPkOpenGifTag(&m_packetGS, a);
    sceGifPkAddGsAD(&m_packetGS, nReg, nData);
    sceGifPkCloseGifTag(&m_packetGS);
    sceGifPkEnd(&m_packetGS, 0, 0, 0);
    sceGifPkTerminate(&m_packetGS);

    sceDmaSend(g_pDMAGIF, (void *) (((int) m_packetGS.pBase & 0xFFFFFFF) | 0x80000000));       // bit 31: the scratchpad

    sceGsSyncPath(0, 0);
}
