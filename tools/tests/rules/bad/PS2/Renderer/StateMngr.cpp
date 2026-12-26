// StateMngr.cpp -- examples for tools/rules.c: planted violations with static members. Each marked line must be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "PS2/steer.h"    //! R17 match

int CStateManager::m_giftag = 0;    //! R2 match
int CStateManager::m_count = 0;    //! R7
CLOAK_LOAD gCloakLoad;    //! R2, R2 match

/*
================
SetState

A method without its class is another function
================
*/
void SetState(unsigned int nReg, unsigned long nData)    //! R7
{
    if (nReg) {
        nData = nReg;
    }
}

/*
================
CStateManager::SetState
================
*/
static void CStateManager::SetState(unsigned int nReg, unsigned int nData)    //! R25, R7
{
    CStateManager::m_giftag.l[0] = nReg;
    CStateManager::m_giftag.l[0] = CStateManager::m_giftag.l[0];    //! R17 match
    CStateManager::m_giftag.l[1] = (unsigned long) CStateManager::m_giftag.l[0];    //! R19
}
