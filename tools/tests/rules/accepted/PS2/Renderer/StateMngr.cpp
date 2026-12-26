// StateMngr.cpp -- examples for tools/rules.c: a header of ours that accepted.csv lists, and without which the function doesn't match. Each marked line must be
// reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../steer.h"    //! R17

sceGifPacket CStateManager::m_packetGS;
CStateManager::SMGifTag CStateManager::m_giftag;

/*
================
CStateManager::SetState
================
*/
void CStateManager::SetState(unsigned int nReg, unsigned long nData)
{
    u_long128 a;

    m_giftag.l[0] = 0x1000000000008000L;
    m_giftag.l[1] = 14;

    sceGifPkInit(&m_packetGS, (u_long128 *) 0x70000000);
    sceGifPkReset(&m_packetGS);

    sceGifPkEnd(&m_packetGS, 0, 0, 0);
    a = m_giftag.l128;
    sceGifPkOpenGifTag(&m_packetGS, a);
    sceGifPkAddGsAD(&m_packetGS, nReg, nData);
    sceGifPkCloseGifTag(&m_packetGS);
    sceGifPkEnd(&m_packetGS, 0, 0, 0);
    sceGifPkTerminate(&m_packetGS);

    sceDmaSend(g_pDMAGIF, (void *) (((int) m_packetGS.pBase & 0xFFFFFFF) | ~0x7FFFFFFF));

    sceGsSyncPath(0, 0);
}
