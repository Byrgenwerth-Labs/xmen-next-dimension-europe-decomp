// PhysicsGroup.cpp -- groups of objects in the arena that break together

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
PhysicsGroupArray::InitializeSystem

Forgets every group. The memory of the nodes is given back elsewhere
================
*/
void PhysicsGroupArray::InitializeSystem()
{
    pPhysicsGroupList = pIterator = NULL;
}

/*
================
PhysicsGroupArray::GetGroupNode

Returns the group with this number and type, or NULL
================
*/
PHYSIC_GROUP_NODE *PhysicsGroupArray::GetGroupNode(int iGroupID, PHYSIC_GROUP_TYPE eType)
{
    PHYSIC_GROUP_NODE *pSearch = pPhysicsGroupList;

    while (pSearch)
    {
        if (iGroupID == pSearch->groupID && eType == pSearch->eType)
        {
            return pSearch;
        }
        pSearch = pSearch->pNext;
    }
    return NULL;
}

/*
================
PhysicsGroupArray::CreateNewGroup

Adds an empty group in front of the list. Its box starts inside out, so that the first object sets it. Returns NULL without memory
================
*/
PHYSIC_GROUP_NODE *PhysicsGroupArray::CreateNewGroup(int iGroupID, PHYSIC_GROUP_TYPE eType)
{
    PHYSIC_GROUP_NODE *pGroup;
    PHYSIC_INFO *pPhysicInfo;

    pGroup = (PHYSIC_GROUP_NODE *) MEMORY_ALLOC(gCurrentAllocType, sizeof(PHYSIC_GROUP_NODE), 83);

    if (!pGroup)
    {
        return NULL;
    }
    memset(pGroup, 0, sizeof(PHYSIC_GROUP_NODE));

    pPhysicInfo = &pGroup->physicsInfo;
    pPhysicInfo->iSubObjectID = -1;

    pPhysicInfo->Box[0][0] = FLT_MAX;
    pPhysicInfo->Box[0][1] = FLT_MAX;
    pPhysicInfo->Box[0][2] = FLT_MAX;
    pPhysicInfo->Box[7][0] = -FLT_MAX;
    pPhysicInfo->Box[7][1] = -FLT_MAX;
    pPhysicInfo->Box[7][2] = -FLT_MAX;

    pGroup->groupID = iGroupID;
    pGroup->eType = eType;
    pGroup->pNext = pPhysicsGroupList;
    pPhysicsGroupList = pGroup;

    gpGamePhysic->PhysicInfoAddMember(pPhysicInfo);
    return pGroup;
}

/*
================
PhysicsGroupArray::AssociateObjectToGroup

Puts an object into a group, which is made when it is new. An object that has a group keeps it
================
*/
void PhysicsGroupArray::AssociateObjectToGroup(int iGroupID, PHYSIC_INFO *pObjectPhysicInfo, PHYSIC_GROUP_TYPE eType)
{
    PHYSIC_GROUP_NODE *pGroup;

    if (pObjectPhysicInfo->pParent == NULL)
    {
        pGroup = GetGroupNode(iGroupID, eType);
        if (!pGroup)
        {
            pGroup = CreateNewGroup(iGroupID, eType);
        }
        if (pGroup)
        {
            pObjectPhysicInfo->pParent = &pGroup->physicsInfo;
        }
    }
}

/*
================
PhysicsGroupArray::DrawBoundingBoxes

Does nothing in this release
================
*/
void PhysicsGroupArray::DrawBoundingBoxes()
{
}
