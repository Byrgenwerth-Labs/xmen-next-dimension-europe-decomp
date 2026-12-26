// StateMngr.cpp -- examples for compare.py and match: static members with mistakes. Each marked one must be reported, and no other. The class is a changed copy of the
// one in types.h, which would refuse such definitions; the function's body is made up
#define CStateManager CStateManager_of_types_h
#include "types.h"
#undef CStateManager

class CStateManager {
public:
    union SMGifTag {
        sceGifTag strct;
        unsigned long l[2];
        u_long128 l128;
    };
private:
    static sceGifPacket m_packetGS;
    static SMGifTag m_giftag[2];
    static int m_count;
public:
    static void SetState(unsigned int nReg, unsigned long nData);
};

sceGifPacket CStateManager::m_packetGS = {0, 0, (u_long128 *) 16, 0};    //! DECLARE _13CStateManager$m_packetGS: initial value: 0x00000010 at byte 8, original has 0x00000000
CStateManager::SMGifTag CStateManager::m_giftag[2];    //! DECLARE _13CStateManager$m_giftag: has 32 bytes, original has 16
int CStateManager::m_count;    //! DECLARE _13CStateManager$m_count: the original has no such name here

void CStateManager::SetState(unsigned int nReg, unsigned long nData)
{
    m_giftag[1].l[0] = nReg;
    m_packetGS.pCurrent = 0;
    m_count++;
}
