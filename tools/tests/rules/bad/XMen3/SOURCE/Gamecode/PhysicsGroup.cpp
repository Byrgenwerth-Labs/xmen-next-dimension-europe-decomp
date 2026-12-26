// PhysicsGroup.cpp -- examples for tools/rules.c: planted violations of C and C++. Each marked line must be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "helpers.h"
#include "nowhere.h"    //! R25
#include "Gamecode/nonmatchings.s"    //! R18 match

#define ITERATOR_AT 4    //! R11
#define AT(type, p, n) (*(type *) ((char *) (p) + (n)))    //! R31
#define FALSE_VALUE 0    // our name
#define NOTHING 0    // our name

class PhysicsGroupArray;    //! R1
struct VarLink;    //! R1 match

struct GROUP_HEAD {    //! R1 match
    PHYSIC_GROUP_NODE *pFirst;
};

struct PHYSIC_INFO {    //! R1 match
    int iSubObjectID;
};

class GroupReader {    //! R1 match
public:
    PHYSIC_GROUP_NODE *First() { return *(PHYSIC_GROUP_NODE **) this; }    //! R4 match, R7, R33, R17 match
    int pad_0;    //! R17 match
};

extern int gCurrentAllocType;    //! R2 match

void Press_Start_To_Join(int iFlag);    //! R25

volatile int group_flag;    //! R17 match, R7

/*
================
PhysicsGroupArray::GetGroupNode

Offset casts, of a pointer and of the object itself
================
*/
PHYSIC_GROUP_NODE *PhysicsGroupArray::GetGroupNode(int iGroupID, PHYSIC_GROUP_TYPE eType)
{
    PHYSIC_GROUP_NODE *pSearch = pPhysicsGroupList;

    pSearch = *(PHYSIC_GROUP_NODE **) ((char *) this + ITERATOR_AT);    //! R4 match
    pSearch = *(PHYSIC_GROUP_NODE **) this;    //! R4 match
    pSearch = ((PHYSIC_GROUP_NODE **) this)[1];    //! R4 match
    pSearch = ((PHYSIC_GROUP_NODE **) this)[iGroupID];    //! R4 match
    pSearch = *(PHYSIC_GROUP_NODE **) ((int) this + 4);    //! R4 match
    pSearch = *(PHYSIC_GROUP_NODE **) ((unsigned char *) this + iGroupID * 4);    //! R4 match
    pSearch = ((GamePhysic *) this)->m_BreakGroupArray.pPhysicsGroupList;    //! R4 match
    AT(PHYSIC_GROUP_NODE *, this, 4) = pSearch;    //! R4 match
    iGroupID = *(int *) ((char *) pSearch + 0x10);    //! R4 match
    iGroupID = *(int *) &((char *) pSearch)[16];    //! R4 match
    iGroupID = ((int *) pSearch)[4];    //! R4
    if (((int *) this)[0] == 0) {    //! R4 match
        return this->pIterator;    //! R35
    }
    return pSearch;
}

/*
================
PhysicsGroupArray::CreateNewGroup

Dummies, volatile and steering statements
================
*/
PHYSIC_GROUP_NODE *PhysicsGroupArray::CreateNewGroup(int iGroupID, PHYSIC_GROUP_TYPE eType)
{
    PHYSIC_GROUP_NODE *pGroup;
    PHYSIC_INFO *pPhysicInfo;
    volatile int cnt;    //! R17 match, R7
    float z;    //! R17 match
    int carried = 0;    //! R17 match
    int spill;    //! R17 match
    volatile int *alias = &cnt;    //! R17 match, R7
    const int limit = iGroupID;    //! R20, R7

    pGroup = pPhysicsGroupList;
    pPhysicInfo = &pGroup->physicsInfo;
    spill = pGroup->groupID;
    cnt = *alias;
    cnt = *(volatile int *) &pGroup->groupID;    //! R17 match, R4 match
    pGroup = pGroup;    //! R17 match
    pIterator = pIterator;    //! R17 match
    pGroup->groupID = pGroup->groupID;    //! R17 match
    if ((cnt = cnt) == 0) {    //! R17 match
        pGroup->groupID = limit + 0;    //! R17 match
    }
    pGroup->groupID = limit * 1;    //! R17 match
    pGroup->groupID = limit + NOTHING;
    pPhysicInfo->iSubObjectID = static_cast<int>(pPhysicInfo->fMass);    //! R19
    pPhysicInfo->iSubObjectID = (int) pPhysicInfo->iSubObjectID;    //! R19
    pGroup = (PHYSIC_GROUP_NODE *) pGroup;    //! R19
    struct PHYSIC_GROUP_NODE *pOther = pPhysicsGroupList;    //! R7, R35
    pGroup->pNext = pOther;
    return pGroup;
}

/*
================
PhysicsGroupArray::AssociateObjectToGroup

Empty blocks, bare semicolons, do ... while (0), probes, numbers for constants
================
*/
void PhysicsGroupArray::AssociateObjectToGroup(int iGroupID, PHYSIC_INFO *pObjectPhysicInfo, PHYSIC_GROUP_TYPE eType)
{
    PHYSIC_GROUP_NODE *pGroup;

    pGroup = pPhysicsGroupList;
    if (iGroupID) {
        iGroupID = 1;
    } else {    //! R17 match
        // nothing to do
    }
    if (iGroupID);    //! R17 match
    {    //! R17 match
    }
    ;    //! R17 match
    iGroupID = 2;;    //! R17 match
    do {    //! R17 match
        iGroupID = 3;
    } while (0);
    do iGroupID = 4; while (FALSE_VALUE);    //! R35, R17 match
    if (0) {    //! R17 match
        iGroupID = 5;
    }
    iGroupID;    //! R17 match
    pGroup->eType = eType;    // PROBE does this move the load?    //! R17 match
    PERM_RANDOMIZE(iGroupID = 6;);    //! R17 match
    __asm__("");    //! R18 match
    asm("addiu $2, $2, 1");    //! R18 match
    if (eType == 1) {    //! R5
        eType = (PHYSIC_GROUP_TYPE) 0;    //! R5
        iGroupID = (_PMEVAR_DEFINE) 0x80000000;    //! R5
    }
    if (pGroup->eType != 0 && iGroupID == 1) {    //! R5
        return;
        iGroupID = 7;    //! R17 match
    }
    switch (pGroup->eType) {
    case 0:    //! R5
        iGroupID = 8;
        break;
    case GROUP_WALL_TYPE:
        iGroupID = 9;
    }
}

/*
================
PhysicsGroupArray::operator=

The compiler makes it itself
================
*/
PhysicsGroupArray &PhysicsGroupArray::operator=(const PhysicsGroupArray &other)    //! R17 match
{
    pPhysicsGroupList = other.pPhysicsGroupList;
    return *this;
}

/*
================
FirstGroup

A function that only hides a cast
================
*/
static inline PHYSIC_GROUP_NODE *FirstGroup(void *pArray)    //! R7
{
    return (PHYSIC_GROUP_NODE *) pArray;    //! R17 match
}

INCLUDE_ASM("Gamecode/nonmatchings", DrawBoundingBoxes);    //! R18 match
