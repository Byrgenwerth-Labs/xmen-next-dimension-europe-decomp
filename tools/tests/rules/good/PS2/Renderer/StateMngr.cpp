// StateMngr.cpp -- sets one register of the graphics chip
// Example for tools/rules.c: nothing here breaks a rule. The bodies are made up, only names and types are the game's

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "../texts.h"

sceGifPacket CStateManager::m_packetGS;
CStateManager::SMGifTag CStateManager::m_giftag;

/*
================
CStateManager::SetState

guess: the two halves are the tag and the register
================
*/
void CStateManager::SetState(unsigned int nReg, unsigned long nData)
{
    u_long128 a;

    m_giftag.l[0] = nReg;
    CStateManager::m_giftag.l[1] = nData;
    a = m_giftag.l128;
    m_giftag.l128 = a;
}
