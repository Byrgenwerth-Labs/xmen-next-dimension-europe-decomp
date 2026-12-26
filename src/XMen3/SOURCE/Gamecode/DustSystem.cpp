// DustSystem.cpp -- dust, water, leaves or sand that the fighters stir up where their hands and feet touch the ground

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

int g_iCharacterPartsDustList[6] = { 2, 0, 7, 12, 3, 8 };
int g_iCharacterPartsDustDelay[6] = { 6, 6, 10, 10, 8, 8 };
DustParticleInfo ManhattanParticleInfo[6] = {
    { 1, ARENA_PARTICLE_16, 25.0f, 50.0f },
    { 1, ARENA_PARTICLE_15, 50.0f, -1.0f },
    { 2, ARENA_PARTICLE_16, 25.0f, 50.0f },
    { 2, ARENA_PARTICLE_15, 50.0f, -1.0f },
    { 4, ARENA_PARTICLE_16, 25.0f, 50.0f },
    { 4, ARENA_PARTICLE_15, 50.0f, -1.0f }
};
DustParticleInfo SavageParticleInfo[10] = {
    { 1, ARENA_PARTICLE_8, 25.0f, 50.0f },
    { 1, ARENA_PARTICLE_7, 50.0f, -1.0f },
    { 2, ARENA_PARTICLE_8, 25.0f, 50.0f },
    { 2, ARENA_PARTICLE_7, 50.0f, -1.0f },
    { 4, ARENA_PARTICLE_8, 25.0f, 50.0f },
    { 4, ARENA_PARTICLE_7, 50.0f, -1.0f },
    { 32, ARENA_PARTICLE_6, 25.0f, 50.0f },
    { 32, ARENA_PARTICLE_5, 50.0f, -1.0f },
    { 64, ARENA_PARTICLE_6, 25.0f, 50.0f },
    { 64, ARENA_PARTICLE_5, 50.0f, -1.0f }
};
DustParticleInfo XMansionParticleInfo[15] = {
    { 1, ARENA_PARTICLE_12, 25.0f, 50.0f },
    { 1, ARENA_PARTICLE_1, 50.0f, -1.0f },
    { 2, ARENA_PARTICLE_1, 25.0f, -1.0f },
    { 4, ARENA_PARTICLE_1, 1.0f, -1.0f },
    { 8, ARENA_PARTICLE_1, 1.0f, -1.0f },
    { 16, ARENA_PARTICLE_1, 1.0f, -1.0f },
    { 64, ARENA_PARTICLE_1, 1.0f, -1.0f },
    { 128, ARENA_PARTICLE_1, 1.0f, -1.0f },
    { 256, ARENA_PARTICLE_1, 1.0f, -1.0f },
    { 512, ARENA_PARTICLE_1, 1.0f, -1.0f },
    { 1024, ARENA_PARTICLE_10, 25.0f, -1.0f },
    { 2048, ARENA_PARTICLE_10, 25.0f, -1.0f },
    { 4096, ARENA_PARTICLE_6, 25.0f, -1.0f },
    { 8192, ARENA_PARTICLE_1, 1.0f, -1.0f },
    { 16384, ARENA_PARTICLE_1, 1.0f, -1.0f }
};
DustParticleInfo DangerParticleInfo[5] = {
    { 0, ARENA_PARTICLE_1, 0.0f, 0.0f },
    { 1, ARENA_PARTICLE_13, 25.0f, 50.0f },
    { 1, ARENA_PARTICLE_14, 50.0f, -1.0f },
    { 2, ARENA_PARTICLE_19, 50.0f, -1.0f },
    { 32, ARENA_PARTICLE_18, 40.0f, -1.0f }
};
DustParticleInfo SpaceParticleInfo[1] = { { 0, ARENA_PARTICLE_1, 0.0f, 0.0f } };
DustParticleInfo MorlockParticleInfo[15] = {
    { 1, ARENA_PARTICLE_5, 25.0f, 50.0f },
    { 1, ARENA_PARTICLE_6, 50.0f, -1.0f },
    { 2, ARENA_PARTICLE_6, 25.0f, -1.0f },
    { 4, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 8, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 16, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 32, ARENA_PARTICLE_7, 25.0f, 50.0f },
    { 32, ARENA_PARTICLE_8, 50.0f, -1.0f },
    { 64, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 128, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 256, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 512, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 32768, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 0x10000, ARENA_PARTICLE_6, 1.0f, -1.0f },
    { 0x20000, ARENA_PARTICLE_6, 1.0f, -1.0f }
};
DustParticleInfo CitadelParticleInfo[9] = {
    { 0, ARENA_PARTICLE_1, 0.0f, 0.0f },
    { 1, ARENA_PARTICLE_8, 25.0f, 50.0f },
    { 1, ARENA_PARTICLE_9, 50.0f, -1.0f },
    { 2, ARENA_PARTICLE_8, 25.0f, 50.0f },
    { 2, ARENA_PARTICLE_9, 50.0f, -1.0f },
    { 4, ARENA_PARTICLE_8, 25.0f, 50.0f },
    { 4, ARENA_PARTICLE_9, 50.0f, -1.0f },
    { 8, ARENA_PARTICLE_9, 1.0f, -1.0f },
    { 16, ARENA_PARTICLE_9, 1.0f, -1.0f }
};
DustParticleInfo EgyptParticleInfo[5] = {
    { 1, ARENA_PARTICLE_2, 25.0f, 50.0f },
    { 1, ARENA_PARTICLE_1, 50.0f, -1.0f },
    { 2, ARENA_PARTICLE_1, 25.0f, -1.0f },
    { 4, ARENA_PARTICLE_2, 25.0f, 50.0f },
    { 4, ARENA_PARTICLE_1, 50.0f, -1.0f }
};
DustParticleInfo BarParticleInfo[1] = { { 0, ARENA_PARTICLE_1, 0.0f, 0.0f } };
DustSystem *gpDustSystem;

/*
================
DustSystem::DustSystem
================
*/
DustSystem::DustSystem()
{
    gpDustSystem = this;
    m_pBoxList = NULL;
    m_iMemoryAllocated = 0;
}

/*
================
DustSystem::~DustSystem
================
*/
DustSystem::~DustSystem()
{
}

/*
================
DustSystem::InitDustSystem

Makes a box of each surface of the arena that has dust, and sorts the boxes into one list for each part of the arena, the smallest first
================
*/
bool DustSystem::InitDustSystem(VarList_SurfaceDust *pSurfaceDustList, int iSurfCount, VarList_Visible *pVisibilityList, int iVisCount)
{
    BoxList *pListHead;
    int iCounter;

    m_iMemoryAllocated = ((iSurfCount * sizeof(BoxList)) | 127) + 1;
    pListHead = (BoxList *) MEMORY_ALLOC(gCurrentAllocType, m_iMemoryAllocated, 382);
    memset(pListHead, 0, m_iMemoryAllocated);
    m_pBoxList = NULL;

    for (int i = 0; i < 10; i++)
    {
        m_iReleaseFrameDelay[0][i] = 5;
        m_iReleaseFrameDelay[1][i] = 5;
    }

    for (iCounter = 0; iCounter < iSurfCount; iCounter++)
    {
        GS_Object_Type tempObj;
        pxVec4f vecRot;
        GAME_CHUNK_CONTAINER *pChunk;

        pListHead[iCounter].box.iSubObject = pSurfaceDustList[iCounter].iRenderedObjectIndex;
        pListHead[iCounter].box.iSurfDust = pSurfaceDustList[iCounter].iSurfDust;

        tgtGet_Sub_Object_Position(&G_Objects[0], &tempObj, pListHead[iCounter].box.iSubObject, 0, 0, 0);
        pListHead[iCounter].box.centerPos[0] = tempObj.x;
        pListHead[iCounter].box.centerPos[1] = tempObj.y;
        pListHead[iCounter].box.centerPos[2] = tempObj.z;
        pListHead[iCounter].box.centerPos[3] = 1.0f;

        Get_Sub_Object_AnglesR((tgt_Object_Type *) &G_Objects[0], pListHead[iCounter].box.iSubObject, vecRot);
        pListHead[iCounter].box.rotation[0] = TO_PSX_ANGLE(vecRot[0]);
        pListHead[iCounter].box.rotation[1] = TO_PSX_ANGLE(vecRot[1]);
        pListHead[iCounter].box.rotation[2] = TO_PSX_ANGLE(vecRot[2]);
        pListHead[iCounter].box.rotation[3] = 1.0f;

        PxAnim_Get_Sub_Object_Local_Bound((tgt_Object_Type *) &G_Objects[0], (float *) pListHead[iCounter].box.m_Bounds,
                pListHead[iCounter].box.iSubObject);
        pListHead[iCounter].box.fVolume = ComputeVolume(pListHead[iCounter].box.m_Bounds);

        pListHead[iCounter].box.fRadius = 20.0f;    // for one without a mesh

        pChunk = gpChunkContainer->GetGameChunkPtrFromChunkID(pListHead[iCounter].box.iSubObject);
        if (pChunk)
        {
            if (pChunk->eChunkType == ME_CHUNK_TRI_MESH)
            {
                GAME_CHUNK_MESH *pMeshChunk;

                pMeshChunk = (GAME_CHUNK_MESH *) pChunk->pData;
                if (pMeshChunk)
                {
                    pListHead[iCounter].box.fRadius = pMeshChunk->fRadius;
                }
            }
        }
    }

    m_iMemoryAllocated = 128;
    m_pBoxList = (BoxList **) MEMORY_ALLOC(gCurrentAllocType, m_iMemoryAllocated, 464);
    memset(m_pBoxList, 0, m_iMemoryAllocated);

    for (iCounter = 0; iCounter < iSurfCount; iCounter++)
    {
        BoxList *pCompare = &pListHead[iCounter];

        for (int iInCount = 0; iInCount < iVisCount; iInCount++)
        {
            if (pCompare->box.iSubObject == pVisibilityList[iInCount].iRenderedObjectIndex)
            {
                int bit;

                bit = BitLocation(*(int *) &pVisibilityList[iInCount].iVisible);
                if (bit != -1 && bit < 6)
                {
                    if (m_pBoxList[bit] == NULL)
                    {
                        m_pBoxList[bit] = pCompare;
                        m_pBoxList[bit]->pNext = NULL;
                    }
                    else
                    {
                        InsertByVolume(&m_pBoxList[bit], pCompare);
                    }
                }
                break;
            }
        }
    }

    AddGameTask(UpdateCharacterDust);
    return true;
}

/*
================
DustSystem::TriggerDust

Starts the effect of the surface at vecPosition in a part of the arena, if it has one for something that moves with this velocity
================
*/
void DustSystem::TriggerDust(int iSubArena, float *vecPosition, float fRadius, float fCurrentVelocity)
{
    PMEVar_SurfaceDust dustBits;
    pxVec4f vecDirection = { 0.0f, 1.0f, 0.0f, 1.0f };

    dustBits = FindDustType(iSubArena, vecPosition, fRadius);
    if (dustBits.bitIgnore)
    {
        return;
    }

    if (*(int *) &dustBits != 0)
    {
        int iParticleInfo;
        DustParticleInfo *pParticleInfo;

        switch (Background_Number)
        {
        case 4:
            iParticleInfo = 6;
            pParticleInfo = ManhattanParticleInfo;
            break;
        case 5:
            iParticleInfo = 10;
            pParticleInfo = SavageParticleInfo;
            break;
        case 6:
            iParticleInfo = 15;
            pParticleInfo = XMansionParticleInfo;
            break;
        case 7:
            iParticleInfo = 5;
            pParticleInfo = DangerParticleInfo;
            break;
        case 8:
            iParticleInfo = 1;
            pParticleInfo = SpaceParticleInfo;
            break;
        case 9:
            iParticleInfo = 15;
            pParticleInfo = MorlockParticleInfo;
            break;
        case 10:
            iParticleInfo = 9;
            pParticleInfo = CitadelParticleInfo;
            break;
        case 11:
            iParticleInfo = 5;
            pParticleInfo = EgyptParticleInfo;
            break;
        case 12:
            iParticleInfo = 1;
            pParticleInfo = BarParticleInfo;
            break;
        default:
            iParticleInfo = 6;
            pParticleInfo = ManhattanParticleInfo;
            ASSERT_M(1==0, 608);
            break;
        }

        for (int iPI = 0; iPI < iParticleInfo; iPI++, pParticleInfo++)
        {
            if (*(int *) &dustBits != pParticleInfo->iVarFlag)
            {
                continue;
            }
            if (pParticleInfo->fLowEndVelocity != -1.0f && pParticleInfo->fLowEndVelocity > fCurrentVelocity)
            {
                continue;
            }
            if (pParticleInfo->fHighEndVelocity != -1.0f && pParticleInfo->fHighEndVelocity < fCurrentVelocity)
            {
                continue;
            }
            ArenaParticles_StartEffect(pParticleInfo->eArenaParticleEffect, vecPosition, vecDirection, 1 << Background_Sub_Number, NULL, NULL, NULL);
        }
    }
}

/*
================
DustSystem::FindDustType

Returns the bits of the smallest box that a sphere touches. When it touches none, bitIgnore is set
================
*/
PMEVar_SurfaceDust DustSystem::FindDustType(int subArena, float *position, float radius)
{
    BoxList *pList;
    PMEVar_SurfaceDust test;

    pList = m_pBoxList[subArena];
    while (pList)
    {
        if (gpGamePhysic->CheckSphereToBox(pList->box.centerPos, pList->box.rotation, pList->box.fRadius, pList->box.m_Bounds, position, radius))
        {
            return pList->box.iSurfDust;
        }
        pList = pList->pNext;
    }

    test.bitIgnore = 1;     // BUG: the other bits are never set
    return test;
}

/*
================
DustSystem::InsertByVolume

Puts a box into a list that has at least one, in the order of the boxes' volumes
================
*/
void DustSystem::InsertByVolume(BoxList **pList, BoxList *pInsert)
{
    if (pInsert->box.fVolume < (*pList)->box.fVolume)
    {
        pInsert->pNext = *pList;
        *pList = pInsert;
    }
    else
    {
        BoxList *pListIt = *pList;

        while (pListIt->pNext && pInsert->box.fVolume > pListIt->box.fVolume)
        {
            pListIt = pListIt->pNext;
        }
        pInsert->pNext = pListIt->pNext;
        pListIt->pNext = pInsert;
    }
}

/*
================
DustSystem::BitLocation

The number of the lowest bit that is set, or -1
================
*/
int DustSystem::BitLocation(int bits)
{
    for (int iLoop = 0; iLoop < 32; iLoop++)
    {
        if (bits & 1)
        {
            return iLoop;
        }
        bits >>= 1;
    }
    return -1;
}

/*
================
DustSystem::ComputeVolume

The volume of a box that is given by its eight corners
================
*/
float DustSystem::ComputeVolume(pxVec4f *boundingBox)
{
    float width;
    float height;
    float depth;

    width = boundingBox[2][0] - boundingBox[0][0];
    height = boundingBox[5][1] - boundingBox[1][1];
    depth = boundingBox[1][2] - boundingBox[0][2];
    return width * height * depth;
}

/*
================
UpdateCharacterDust

A task that runs in each frame: starts the dust under the hands and feet of both fighters. Each part has a delay of its own between two effects
================
*/
void UpdateCharacterDust(GameTask *pGameTask)
{
    G_Object_Type *pCharacter;
    pxVec4f vecPos;
    pxVec4f vecPrevPos;
    int iPartID;
    int iPartToFloorHeight;
    float fFloorY;

    for (int iCharacterID = 0; iCharacterID < 2; iCharacterID++)
    {
        pCharacter = &G_Objects[iCharacterID + 1];
        fFloorY = pCharacter->floor_height;

        for (int iParts = 0; iParts < 6; iParts++)
        {
            if (--gpDustSystem->m_iReleaseFrameDelay[iCharacterID][iParts] <= 0)
            {
                gpDustSystem->m_iReleaseFrameDelay[iCharacterID][iParts] = g_iCharacterPartsDustDelay[iParts];

                iPartID = g_iCharacterPartsDustList[iParts];
                vecPos[1] = pCharacter->fPartPos[iPartID][1];
                iPartToFloorHeight = abs((int) (vecPos[1] - fFloorY));

                if (iPartToFloorHeight < 100)
                {
                    vecPrevPos[0] = pCharacter->fPartPrevPos[iPartID][0];
                    vecPrevPos[1] = pCharacter->fPartPrevPos[iPartID][1];
                    vecPrevPos[2] = pCharacter->fPartPrevPos[iPartID][2];
                    vecPos[0] = pCharacter->fPartPos[iPartID][0];
                    vecPos[2] = pCharacter->fPartPos[iPartID][2];

                    gpDustSystem->TriggerDust(Background_Sub_Number, vecPos, 10.0f,
                            Distance_3D_Float(vecPos[0], vecPos[1], vecPos[2], vecPrevPos[0], vecPrevPos[1], vecPrevPos[2]));
                }
            }
        }
    }
}
