// StateMngr.cpp -- example for compare.py and match: two static members as the original has them. Neither may be reported. The function's body is made up
#include "types.h"

sceGifPacket CStateManager::m_packetGS;
CStateManager::SMGifTag CStateManager::m_giftag;

void CStateManager::SetState(unsigned int nReg, unsigned long nData)
{
    m_giftag.l[0] = nReg;
    m_packetGS.pCurrent = 0;
}
