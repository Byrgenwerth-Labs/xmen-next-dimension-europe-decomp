// Physics.cpp -- the objects of an arena that move, fall or break when a fighter hits them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"
#include "PhysicsGroup.h"

GamePhysic *gpGamePhysic;

/*
================
IsFloatZero

Returns 1 when a is as good as zero
================
*/
int IsFloatZero(float a)
{
    if (a <= 0.001f && a >= -0.001f)
    {
        return 1;
    }
    return 0;
}

/*
================
SphereBoxCollide

Compares only the heights: false when the sphere is wholly above or below the box, else true
================
*/
bool SphereBoxCollide(float *boxPos, float (*box)[4], float *spherePos, float sphereRad)
{
    if (box[0][1] + boxPos[1] > spherePos[1] + sphereRad || box[4][1] + boxPos[1] < spherePos[1] - sphereRad)
    {
        return false;
    }
    return true;
}

int g_iPhysicPartList[13] = { 0, 7, 14, 10, 8, 5, 9, 6, 13, 11, 2, 12, 3 };

_PHYSIC_PARTICLE_INFO g_PhysicParticleInfo[26] = {
    { 0x20, ARENA_PARTICLE_1 },
    { 0x40, ARENA_PARTICLE_2 },
    { 0x80, ARENA_PARTICLE_3 },
    { 0x100, ARENA_PARTICLE_4 },
    { 0x200, ARENA_PARTICLE_5 },
    { 0x400, ARENA_PARTICLE_6 },
    { 0x800, ARENA_PARTICLE_7 },
    { 0x1000, ARENA_PARTICLE_8 },
    { 0x2000, ARENA_PARTICLE_9 },
    { 0x4000, ARENA_PARTICLE_10 },
    { 0x8000, ARENA_PARTICLE_11 },
    { 0x10000, ARENA_PARTICLE_12 },
    { 0x20000, ARENA_PARTICLE_13 },
    { 0x40000, ARENA_PARTICLE_14 },
    { 0x80000, ARENA_PARTICLE_15 },
    { 0x100000, ARENA_PARTICLE_16 },
    { 0x200000, ARENA_PARTICLE_17 },
    { 0x400000, ARENA_PARTICLE_18 },
    { 0x800000, ARENA_PARTICLE_19 },
    { 0x1000000, ARENA_PARTICLE_20 },
    { 0x2000000, ARENA_PARTICLE_21 },
    { 0x4000000, ARENA_PARTICLE_22 },
    { 0x8000000, ARENA_PARTICLE_23 },
    { 0x10000000, ARENA_PARTICLE_24 },
    { 0x20000000, ARENA_PARTICLE_25 },
    { 0x40000000, ARENA_PARTICLE_26 }
};

_PHYSIC_SOUND_INFO g_PhysicSoundInfo[20] = {
    { 0x20, 0, 20 },
    { 0x40, 0, 20 },
    { 0x80, 0, 20 },
    { 0x100, 0, 20 },
    { 0x200, 0, 20 },
    { 0x400, 0, 20 },
    { 0x800, 0, 20 },
    { 0x1000, 0, 20 },
    { 0x2000, 0, 20 },
    { 0x4000, 0, 20 },
    { 0x8000, 0, 20 },
    { 0x10000, 0, 20 },
    { 0x20000, 0, 20 },
    { 0x40000, 0, 20 },
    { 0x80000, 0, 20 },
    { 0x100000, 0, 20 },
    { 0x200000, 0, 20 },
    { 0x400000, 0, 20 },
    { 0x800000, 0, 20 },
    { 0x1000000, 0, 20 }
};

float g_fCollisionAngleVel[3] = { 32.0f, 0.0f, 32.0f };

float g_fCollisionAngleStart[3] = { 0.0f };

float g_fCollisionBounce = 0.3f;

float g_fCollisionAngleReduction = 1.1f;

float g_fCollisionReverseAngleReduction = -0.5f;

int g_debugPhysicSubID = -1;

PHYSICS_MENU_DEF g_Physics_Menu_Info = { 100, 0, 800, 80 };


float g_fCharCamOffset = 3500.0f;

/*
================
GamePhysic::GamePhysic

Makes itself known as gpGamePhysic
================
*/
GamePhysic::GamePhysic()
{
    gpGamePhysic = this;

    m_iPhysicsElements = 0;
    m_bCamCharacterRepos = false;
    m_MindControlSuccess = false;
    m_strictBreakGroupAllowed = -1;
}

/*
================
GamePhysic::~GamePhysic

Forgets gpGamePhysic
================
*/
GamePhysic::~GamePhysic()
{
    gpGamePhysic = NULL;
}

/*
================
GamePhysic::Init

Empties all lists, before an arena is loaded
================
*/
void GamePhysic::Init()
{
    m_BreakGroupArray.InitializeSystem();

    m_iPhysicsElements = 0;
    m_iActiveSoundEffects = 0;
    m_pPhysicsElements = NULL;
    m_pPhysicInfoList = NULL;
    m_bCamCharacterRepos = false;

    for (int i = 0; i < 200; i++)
    {
        m_FadeThese[i] = NULL;
    }
    m_NextFade = 0;

    m_pPhysicInfoWallCollision = NULL;
}

/*
================
GamePhysic::Physics_Extract_Arena_Physics_Bits

Allocates the arena's physics element array for all non-wall entries and initialises them. Returns false when no physics variable list is given
================
*/
bool GamePhysic::Physics_Extract_Arena_Physics_Bits(MEFile *pFile, VarList_Physics *pPhysicVarList, int iElements)
{
    ASSERT_M(pFile != NULL, 346);

    pMEFile = pFile;

    if (iElements == 0 || pPhysicVarList == NULL)
    {
        return false;
    }

    m_iPhysicsElements = GetNonWallElements(pPhysicVarList, iElements);
    m_pPhysicInfoList = NULL;
    m_pPhysicsElements = (PHYSIC_INFO *) MEMORY_ALLOC(gCurrentAllocType, m_iPhysicsElements * sizeof(PHYSIC_INFO), 370);

    return InitSubObjects(pPhysicVarList, iElements);
}

/*
================
GamePhysic::Physics_Extract_Arena_Material_Bits

Copies each arena object's material flags onto the matching physics element. Returns false when the list is empty
================
*/
bool GamePhysic::Physics_Extract_Arena_Material_Bits(MEFile *pFile, VarList_ObjectMat *pObjMatVarList, int iElements)
{
    int iSubObject;
    PHYSIC_INFO *pPhysicElement;

    ASSERT_M(m_pPhysicsElements != NULL, 392);

    if (iElements == 0)
    {
        return false;
    }

    for (int iMaterialElements = 0; iMaterialElements < iElements; iMaterialElements++, pObjMatVarList++)
    {
        pPhysicElement = m_pPhysicsElements;
        iSubObject = pObjMatVarList->iRenderedObjectIndex;

        for (int iPhysicElements = 0; iPhysicElements < m_iPhysicsElements; iPhysicElements++)
        {
            if (pPhysicElement->iSubObjectID == iSubObject)
            {
                pPhysicElement->iMaterialBits = pObjMatVarList->iMatFlags;
                break;
            }
            pPhysicElement++;
        }

        // BUG: pObjMatVarList is incremented both here and in the for header, skipping every second entry
        pObjMatVarList++;
    }

    return true;
}

/*
================
GamePhysic::Physics_Extract_Arena_Particle_Bits

Copies each arena object's physics particle flags onto the matching physics element. Returns false when the list is empty
================
*/
bool GamePhysic::Physics_Extract_Arena_Particle_Bits(MEFile *pFile, VarList_PhysicParticles *pPhysicParticlesVarList, int iElements)
{
    int iSubObject;
    PHYSIC_INFO *pPhysicElement;

    ASSERT_M(m_pPhysicsElements != NULL, 432);

    if (iElements == 0)
    {
        return false;
    }

    while (iElements--)
    {
        iSubObject = pPhysicParticlesVarList->iRenderedObjectIndex;
        pPhysicElement = m_pPhysicsElements;

        for (int iPhysicElements = 0; iPhysicElements < m_iPhysicsElements; iPhysicElements++)
        {
            if (pPhysicElement->iSubObjectID == iSubObject)
            {
                pPhysicElement->iParticleBits = pPhysicParticlesVarList->iPhysicParticles;
                break;
            }
            pPhysicElement++;
        }

        pPhysicParticlesVarList++;
    }

    return true;
}

/*
================
GamePhysic::Physics_Extract_Arena_Sound_Bits

Copies each arena object's physics sound flags onto the matching physics element. Returns false when the list is empty
================
*/
bool GamePhysic::Physics_Extract_Arena_Sound_Bits(MEFile *pFile, VarList_PhysicSounds *pPhysicSoundsVarList, int iElements)
{
    int iSubObject;
    PHYSIC_INFO *pPhysicElement;

    ASSERT_M(m_pPhysicsElements != NULL, 478);

    if (iElements == 0)
    {
        return false;
    }

    while (iElements--)
    {
        iSubObject = pPhysicSoundsVarList->iRenderedObjectIndex;
        pPhysicElement = m_pPhysicsElements;

        for (int iPhysicElements = 0; iPhysicElements < m_iPhysicsElements; iPhysicElements++)
        {
            if (pPhysicElement->iSubObjectID == iSubObject)
            {
                pPhysicElement->iSoundBits = pPhysicSoundsVarList->iPhysicSounds;
                break;
            }
            pPhysicElement++;
        }

        pPhysicSoundsVarList++;
    }

    return true;
}

/*
================
GamePhysic::Physics_Extract_Arena_Visible_Bits

Copies each arena object's visibility area flags onto the matching physics element. Returns false when the list is empty
================
*/
bool GamePhysic::Physics_Extract_Arena_Visible_Bits(MEFile *pFile, VarList_Visible *pPhysicVarList, int iElements)
{
    int iSubObject;
    PHYSIC_INFO *pPhysicElement;

    ASSERT_M(m_pPhysicsElements != NULL, 521);

    if (iElements == 0)
    {
        return false;
    }

    while (iElements--)
    {
        iSubObject = pPhysicVarList->iRenderedObjectIndex;
        pPhysicElement = m_pPhysicsElements;

        for (int iPhysicElements = 0; iPhysicElements < m_iPhysicsElements; iPhysicElements++)
        {
            if (pPhysicElement->iSubObjectID == iSubObject)
            {
                pPhysicElement->iVisibleBits = pPhysicVarList->iVisible;
                break;
            }
            pPhysicElement++;
        }

        pPhysicVarList++;
    }

    return true;
}

/*
================
GamePhysic::InitSubObjects

Prepares a physics element for each entry of the arena's list that isn't a wall's spline, and takes over where the two fighters stand
================
*/
bool GamePhysic::InitSubObjects(VarList_Physics *pPhysicVarList, int iTotalElements)
{
    PHYSIC_INFO *pPhysicElement;

    pPhysicElement = m_pPhysicsElements;
    if (!pPhysicElement || !pPhysicVarList)
    {
        return false;
    }

    for (int iElement = 0; iElement < iTotalElements; iElement++, pPhysicVarList++)
    {
        if (pPhysicVarList->iPhysics.bitWall)
        {
            if (gpChunkContainer->IsGameChunkPtrASpline(pPhysicVarList->iChunkIndex))
            {
                continue;
            }
        }

        memset(pPhysicElement, 0, sizeof(PHYSIC_INFO));
        pPhysicElement->iSubObjectID = pPhysicVarList->iRenderedObjectIndex;
        pPhysicElement->iBitFlgs = pPhysicVarList->iPhysics;
        *(int *) &pPhysicElement->iVisibleBits = -1;        // in all areas until Physics_Extract_Arena_Visible_Bits

        InitSubObject(pPhysicElement);
        PhysicInfoAddMember(pPhysicElement);
        pPhysicElement++;
    }

    m_fCharPos[0][0] = m_fCharPosPrev[0][0] = G_Objects[1].x;
    m_fCharPos[0][1] = m_fCharPosPrev[0][1] = G_Objects[1].y;
    m_fCharPos[0][2] = m_fCharPosPrev[0][2] = G_Objects[1].z;
    m_fCharPos[1][0] = m_fCharPosPrev[1][0] = G_Objects[2].x;
    m_fCharPos[1][1] = m_fCharPosPrev[1][1] = G_Objects[2].y;
    m_fCharPos[1][2] = m_fCharPosPrev[1][2] = G_Objects[2].z;

    return true;
}

/*
================
GamePhysic::InitSubObject

Reads where one of the arena's objects is, how it is turned and how big it is
================
*/
void GamePhysic::InitSubObject(PHYSIC_INFO *pPI)
{
    GS_Object_Type tempObj;
    GAME_CHUNK_CONTAINER *pChunk;
    pxVec4f vecRot;
    int iPartNumber;

    iPartNumber = pPI->iSubObjectID;

    if (iPartNumber >= 0 && iPartNumber < numOfArenaSubs)
    {
        tgtGet_Sub_Object_Position(&G_Objects[0], &tempObj, iPartNumber, 0, 0, 0);
        Get_Sub_Object_AnglesR((tgt_Object_Type *) &G_Objects[0], iPartNumber, vecRot);
    }
    else
    {
        ASSERT_M(0, 646);
    }

    pPI->position[0] = tempObj.x;
    pPI->position[1] = tempObj.y;
    pPI->position[2] = tempObj.z;
    pPI->vecInitialPosition[0] = tempObj.x;
    pPI->vecInitialPosition[1] = tempObj.y;
    pPI->vecInitialPosition[2] = tempObj.z;

    pPI->vecAnglesFP[0] = TO_PSX_ANGLE(vecRot[0]);
    pPI->vecAnglesFP[1] = TO_PSX_ANGLE(vecRot[1]);
    pPI->vecAnglesFP[2] = TO_PSX_ANGLE(vecRot[2]);

    pPI->vecInitialAnglesFP[0] = pPI->vecAnglesFP[0];
    pPI->vecInitialAnglesFP[1] = pPI->vecAnglesFP[1];
    pPI->vecInitialAnglesFP[2] = pPI->vecAnglesFP[2];

    tempObj.xr = pPI->vecAnglesFP[0];
    tempObj.yr = pPI->vecAnglesFP[1];
    tempObj.zr = pPI->vecAnglesFP[2];

    tgtSet_Sub_Object_Rotation_World(&G_Objects[0], &tempObj, pPI->iSubObjectID);
    tgtSet_Sub_Object_Position(&G_Objects[0], &tempObj, pPI->iSubObjectID);

    PxAnim_Get_Sub_Object_Local_Bound((tgt_Object_Type *) &G_Objects[0], pPI->Box[0], iPartNumber);

    // For an object without a model of its own
    pPI->fMass = 1.0f;
    pPI->fBounciness = 0.3f;
    pPI->fSphereRad = 20.0f;
    pPI->vecCenterPos[0] = 0.0f;
    pPI->vecCenterPos[1] = 0.0f;
    pPI->vecCenterPos[2] = 0.0f;

    pChunk = gpChunkContainer->GetGameChunkPtrFromChunkID(pPI->iSubObjectID);

    if (pChunk->eChunkType == ME_CHUNK_INSTANCE)
    {
        GAME_CHUNK_MESH_INSTANCE *pMIChunk;

        pMIChunk = (GAME_CHUNK_MESH_INSTANCE *) pChunk->pData;
        if (pMIChunk)
        {
            pChunk = gpChunkContainer->GetGameChunkPtrFromChunkID(pMIChunk->iIParentChunkID);
        }
    }

    if (pChunk)
    {
        if (pChunk->eChunkType == ME_CHUNK_TRI_MESH)
        {
            GAME_CHUNK_MESH *pMeshChunk;

            pMeshChunk = (GAME_CHUNK_MESH *) pChunk->pData;
            if (pMeshChunk)
            {
                int p1;
                int p2;
                float dist;
                float max_dist;
                pxVec4f point;
                pxVec4f line_start;
                pxVec4f line_end;
                pxVec4f intersection;

                pPI->fSphereRad = pMeshChunk->fRadius;

                // The radius in the plane: how far the farthest side of the box is from the middle
                max_dist = 0.0f;
                for (p1 = 0; p1 < 4; p1++)
                {
                    p2 = (p1 + 1) & 3;

                    line_start[0] = pPI->Box[p1][0];
                    line_start[1] = 0.0f;
                    line_start[2] = pPI->Box[p1][2];
                    line_start[3] = 0.0f;
                    line_end[0] = pPI->Box[p2][0];
                    line_end[1] = 0.0f;
                    line_end[2] = pPI->Box[p2][2];
                    line_end[3] = 0.0f;
                    point[0] = 0.0f;
                    point[1] = 0.0f;
                    point[2] = 0.0f;
                    point[3] = 0.0f;

                    dist = tgtPoint2LineSquared(point, line_start, line_end, intersection);
                    dist = sqrtf(dist);
                    if (dist > max_dist)
                    {
                        max_dist = dist;
                    }
                }
                pPI->fRadius = max_dist;

                pPI->vecCenterPos[0] = pMeshChunk->fCenterPos[0];
                pPI->vecCenterPos[1] = pMeshChunk->fCenterPos[1];
                pPI->vecCenterPos[2] = pMeshChunk->fCenterPos[2];
                pPI->vecCenterPos[3] = 1.0f;
            }
        }
    }
}

/*
================
GamePhysic::Physics_Extract_Arena_User_Data

Reads what the variables in the arena's model say about single objects: axes that don't turn or move (LOCKTOAXIS), a random turn when it breaks
(RANDOM_ROT), STRICT_BREAK, and the group that it belongs to (BREAK_GROUP or WALL_GROUP)
================
*/
bool GamePhysic::Physics_Extract_Arena_User_Data(MEFile *pFile)
{
    char *pStr;
    int iSubObject;
    int rotAmount;
    MEChunkDummyData *pChunk;
    int iGroupID;       // our name

    pChunk = (MEChunkDummyData *) pFile->ChunkSearchFirst(ME_CHUNK_ERR, NULL);

    while (pChunk)
    {
        pStr = pFile->GetUserDataFromChunk("LOCKTOAXIS", pChunk);
        if (pStr)
        {
            PHYSIC_INFO *pObjectPhysicInfo;

            iSubObject = pFile->GetChunkIDFromChunkPtr(pChunk);
            pObjectPhysicInfo = FindPhysicsObject(iSubObject);
            if (pObjectPhysicInfo)
            {
                if (strstr(pStr, "XAXIS"))
                {
                    pObjectPhysicInfo->iStateBits.iLockXAxis = 1;
                }
                if (strstr(pStr, "YAXIS"))
                {
                    pObjectPhysicInfo->iStateBits.iLockYAxis = 1;
                }
                if (strstr(pStr, "ZAXIS"))
                {
                    pObjectPhysicInfo->iStateBits.iLockZAxis = 1;
                }
            }
        }

        pStr = pFile->GetUserDataFromChunk("RANDOM_ROT", pChunk);
        if (pStr)
        {
            PHYSIC_INFO *pObjectPhysicInfo;

            iSubObject = pFile->GetChunkIDFromChunkPtr(pChunk);
            rotAmount = atoi(pStr);
            pObjectPhysicInfo = FindPhysicsObject(iSubObject);
            if (pObjectPhysicInfo)
            {
                if (rotAmount < 0)
                {
                    rotAmount = 0;
                }
                if (rotAmount > 15)
                {
                    rotAmount = 15;
                }
                pObjectPhysicInfo->iStateBits.iRandomRot = rotAmount;
            }
        }

        pStr = pFile->GetUserDataFromChunk("STRICT_BREAK", pChunk);
        if (pStr)
        {
            PHYSIC_INFO *pObjectPhysicInfo;

            iSubObject = pFile->GetChunkIDFromChunkPtr(pChunk);
            pObjectPhysicInfo = FindPhysicsObject(iSubObject);
            if (pObjectPhysicInfo)
            {
                pObjectPhysicInfo->iStateBits.iStrictBreak = 1;
            }
        }

        pStr = pFile->GetUserDataFromChunk("BREAK_GROUP", pChunk);
        if (pStr)
        {
            iSubObject = pFile->GetChunkIDFromChunkPtr(pChunk);
            iGroupID = atoi(pStr);
            SetObjectGroup(iSubObject, iGroupID, GROUP_BREAK_TYPE);
        }
        else
        {
            pStr = pFile->GetUserDataFromChunk("WALL_GROUP", pChunk);
            if (pStr)
            {
                iSubObject = pFile->GetChunkIDFromChunkPtr(pChunk);
                iGroupID = atoi(pStr);
                SetObjectGroup(iSubObject, iGroupID, GROUP_WALL_TYPE);
            }
        }

        pChunk = (MEChunkDummyData *) pChunk->pNext;
    }

    return true;
}

/*
================
GamePhysic::Physics_Final_Arena_Setup

Finishes the physics objects when the arena is loaded: their mass, and for a group the box and the circle around its parts, with its middle as its
position. A part that things may fall onto, and in a wall group a part that is no wall, doesn't count for the box
================
*/
void GamePhysic::Physics_Final_Arena_Setup()
{
    int iMaterial;
    PHYSIC_INFO *pPhysicInfo;
    PHYSIC_INFO *pChild;
    Box_3D box;

    pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo)
    {
        iMaterial = *(int *) &pPhysicInfo->iMaterialBits;

        if (iMaterial)
        {
            float fVolume;

            PxAnim_Get_Sub_Object_Local_Bound((tgt_Object_Type *) &G_Objects[0], (float *) &box, pPhysicInfo->iSubObjectID);

            fVolume = PxAnim_Get_Sub_Object_Volume((tgt_Object_Type *) &G_Objects[0], pPhysicInfo->iSubObjectID);
            fVolume *= 0.00204f * 0.00204f * 0.00204f;          // into cubic metres
            pPhysicInfo->fMass = GetMaterialDensity(iMaterial) * fVolume;
            pPhysicInfo->fBounciness = GetMaterialBounciness(iMaterial);
        }
        else
        {
            pPhysicInfo->fMass = 1.0f;
            pPhysicInfo->fBounciness = 0.3f;
        }

        pChild = pPhysicInfo->pFirstChild;
        if (pChild)
        {
            float fMin;
            float fMax;
            pxVec4f vecMin;
            pxVec4f vecMax;
            pxVec4f vecCenter;
            pxVec4f worldPos[8];
            float fRadiusSum;
            float fDistance;            // our name

            // The group has every flag that one of its parts has
            pChild = pPhysicInfo->pFirstChild;
            while (pChild)
            {
                pChild->iStateBits.iExcludedBox = 0;

                *(int *) &pPhysicInfo->iBitFlgs |= *(int *) &pChild->iBitFlgs;
                *(int *) &pPhysicInfo->iMaterialBits |= *(int *) &pChild->iMaterialBits;
                *(int *) &pPhysicInfo->iStateBits |= *(int *) &pChild->iStateBits;
                *(int *) &pPhysicInfo->iVisibleBits |= *(int *) &pChild->iVisibleBits;

                if (pChild->iBitFlgs.bitBreakCollide)
                {
                    pChild->iStateBits.iExcludedBox = 1;
                }
                if (pPhysicInfo->iStateBits.iWallGroup)
                {
                    if (!pChild->iBitFlgs.bitWall)
                    {
                        pChild->iStateBits.iExcludedBox = 1;
                    }
                }
                pChild = pChild->pNext;
            }

            pChild = pPhysicInfo->pFirstChild;
            pPhysicInfo->iGroupNumber = pChild->iGroupNumber;

            pPhysicInfo->vecAnglesFP[0] = pChild->vecAnglesFP[0];
            pPhysicInfo->vecAnglesFP[1] = pChild->vecAnglesFP[1];
            pPhysicInfo->vecAnglesFP[2] = pChild->vecAnglesFP[2];

            // The box around all parts; the group is turned only when all of them are turned alike
            vecMin[0] = vecMin[1] = vecMin[2] = 10000000000.0f;
            vecMax[0] = vecMax[1] = vecMax[2] = -10000000000.0f;

            while (pChild)
            {
                if (!pChild->iStateBits.iExcludedBox && (pChild->iBitFlgs.bitCollide || pChild->iBitFlgs.bitBoxCollide))
                {
                    GenerateObjectWorldBoundsXYZ(pChild, worldPos);

                    for (int iAxis = 0; iAxis < 3; iAxis++)
                    {
                        fMin = worldPos[0][iAxis];
                        fMax = worldPos[7][iAxis];

                        if (fMin < vecMin[iAxis])
                        {
                            vecMin[iAxis] = fMin;
                        }
                        if (fMax > vecMax[iAxis])
                        {
                            vecMax[iAxis] = fMax;
                        }
                    }

                    if (pChild->vecAnglesFP[0] != pPhysicInfo->vecAnglesFP[0])
                    {
                        pPhysicInfo->vecAnglesFP[0] = 0.0f;
                    }
                    if (pChild->vecAnglesFP[1] != pPhysicInfo->vecAnglesFP[1])
                    {
                        pPhysicInfo->vecAnglesFP[1] = 0.0f;
                    }
                    if (pChild->vecAnglesFP[2] != pPhysicInfo->vecAnglesFP[2])
                    {
                        pPhysicInfo->vecAnglesFP[2] = 0.0f;
                    }
                }

                pChild->iElementNumber = pPhysicInfo->iElementNumber++;
                pChild = pChild->pNext;
            }

            for (int iAxis = 0; iAxis < 3; iAxis++)
            {
                vecCenter[iAxis] = vecMin[iAxis] + (vecMax[iAxis] - vecMin[iAxis]) * 0.5f;
                pPhysicInfo->position[iAxis] = vecCenter[iAxis];
                pPhysicInfo->vecInitialPosition[iAxis] = pPhysicInfo->position[iAxis];
                pPhysicInfo->vecInitialAnglesFP[iAxis] = pPhysicInfo->vecAnglesFP[iAxis];
            }

            // The box of a group that is turned stands in the group's own space: its parts are turned back
            if (pPhysicInfo->vecAnglesFP[0] != 0.0f || pPhysicInfo->vecAnglesFP[1] != 0.0f || pPhysicInfo->vecAnglesFP[2] != 0.0f)
            {
                pxVec4f vecPos;
                pxVec4f vecRot;
                pxMatrix44 matrix;
                pxMatrix44 matrix_rot;

                pChild = pPhysicInfo->pFirstChild;

                vecMin[0] = vecMin[1] = vecMin[2] = 1000000.0f;
                vecMax[0] = vecMax[1] = vecMax[2] = -1000000.0f;

                vecRot[0] = -(pPhysicInfo->vecAnglesFP[0] * 6.2831855f / 4096.0f);
                vecRot[1] = -(pPhysicInfo->vecAnglesFP[1] * 6.2831855f / 4096.0f);
                vecRot[2] = -(pPhysicInfo->vecAnglesFP[2] * 6.2831855f / 4096.0f);
                vecRot[3] = 1.0f;

                pxMath_UnitMatrix(matrix);
                pxMath_RotMatrix(matrix_rot, matrix, vecRot);
                pxMath_TransMatrix(matrix, matrix_rot, vecCenter);

                while (pChild)
                {
                    vecPos[0] = pChild->position[0] - vecCenter[0];
                    vecPos[1] = pChild->position[1] - vecCenter[1];
                    vecPos[2] = pChild->position[2] - vecCenter[2];
                    vecPos[3] = 1.0f;
                    pxMath_ApplyMatrix(pChild->position, matrix, vecPos);

                    if (!pChild->iStateBits.iExcludedBox && (pChild->iBitFlgs.bitCollide || pChild->iBitFlgs.bitBoxCollide))
                    {
                        for (int iAxis = 0; iAxis < 3; iAxis++)
                        {
                            fMin = pChild->Box[0][iAxis] + pChild->position[iAxis];
                            fMax = pChild->Box[7][iAxis] + pChild->position[iAxis];

                            if (fMin < vecMin[iAxis])
                            {
                                vecMin[iAxis] = fMin;
                            }
                            if (fMax > vecMax[iAxis])
                            {
                                vecMax[iAxis] = fMax;
                            }
                        }
                    }
                    pChild = pChild->pNext;
                }
            }

            // From here on the box is measured from the middle; a middle that isn't the position moves the group and its parts
            for (int iAxis = 0; iAxis < 3; iAxis++)
            {
                vecCenter[iAxis] = vecMin[iAxis] + (vecMax[iAxis] - vecMin[iAxis]) * 0.5f;

                vecMin[iAxis] -= vecCenter[iAxis];
                vecMax[iAxis] -= vecCenter[iAxis];

                if (vecCenter[iAxis] != pPhysicInfo->position[iAxis])
                {
                    vecCenter[iAxis] -= pPhysicInfo->position[iAxis];
                    pPhysicInfo->position[iAxis] += vecCenter[iAxis];
                    pPhysicInfo->vecInitialPosition[iAxis] += vecCenter[iAxis];

                    pChild = pPhysicInfo->pFirstChild;
                    while (pChild)
                    {
                        if (!pChild->iStateBits.iExcludedBox && (pChild->iBitFlgs.bitCollide || pChild->iBitFlgs.bitBoxCollide))
                        {
                            pChild->position[iAxis] += vecCenter[iAxis];
                            pChild->vecInitialPosition[iAxis] += vecCenter[iAxis];
                        }
                        pChild = pChild->pNext;
                    }
                }
            }

            pChild = pPhysicInfo->pFirstChild;
            pPhysicInfo->fSphereRad = 0.0f;
            pPhysicInfo->fRadius = 0.0f;

            while (pChild)
            {
                if (!pChild->iStateBits.iExcludedBox && (pChild->iBitFlgs.bitCollide || pChild->iBitFlgs.bitBoxCollide))
                {
                    fDistance = Distance_3D_Float(pChild->position[0], pChild->position[1], pChild->position[2],
                            pPhysicInfo->position[0], pPhysicInfo->position[1], pPhysicInfo->position[2]);
                    fRadiusSum = pChild->fSphereRad + fDistance;
                    if (fRadiusSum > pPhysicInfo->fSphereRad)
                    {
                        pPhysicInfo->fSphereRad = fRadiusSum;
                    }

                    fDistance = Distance_3D_Float(pChild->position[0], 0.0f, pChild->position[2],
                            pPhysicInfo->position[0], 0.0f, pPhysicInfo->position[2]);
                    fRadiusSum = pChild->fRadius + fDistance;
                    if (fRadiusSum > pPhysicInfo->fRadius)
                    {
                        pPhysicInfo->fRadius = fRadiusSum;
                    }
                }

                // A part that stands for the whole group: its box and its circle are the group's
                if (pChild->iBitFlgs.bitBreakCollisionBX || pChild->iBitFlgs.bitBreakCollisionSP)
                {
                    pPhysicInfo->fRadius = fRadiusSum;

                    vecMin[0] = vecMin[1] = vecMin[2] = 1000000.0f;
                    vecMax[0] = vecMax[1] = vecMax[2] = -1000000.0f;

                    for (int iAxis = 0; iAxis < 3; iAxis++)
                    {
                        fMin = pChild->Box[0][iAxis] + pChild->position[iAxis];
                        fMax = pChild->Box[7][iAxis] + pChild->position[iAxis];

                        if (fMin < vecMin[iAxis])
                        {
                            vecMin[iAxis] = fMin;
                        }
                        if (fMax > vecMax[iAxis])
                        {
                            vecMax[iAxis] = fMax;
                        }

                        vecCenter[iAxis] = vecMin[iAxis] + (vecMax[iAxis] - vecMin[iAxis]) * 0.5f;

                        vecMin[iAxis] -= vecCenter[iAxis];
                        vecMax[iAxis] -= vecCenter[iAxis];
                    }
                    pChild = NULL;
                }
                else
                {
                    pChild = pChild->pNext;
                }
            }

            pPhysicInfo->Box[0][0] = pPhysicInfo->Box[1][0] = pPhysicInfo->Box[5][0] = pPhysicInfo->Box[6][0] = vecMin[0];
            pPhysicInfo->Box[2][0] = pPhysicInfo->Box[3][0] = pPhysicInfo->Box[4][0] = pPhysicInfo->Box[7][0] = vecMax[0];
            pPhysicInfo->Box[0][1] = pPhysicInfo->Box[1][1] = pPhysicInfo->Box[2][1] = pPhysicInfo->Box[3][1] = vecMin[1];
            pPhysicInfo->Box[4][1] = pPhysicInfo->Box[5][1] = pPhysicInfo->Box[6][1] = pPhysicInfo->Box[7][1] = vecMax[1];
            pPhysicInfo->Box[0][2] = pPhysicInfo->Box[3][2] = pPhysicInfo->Box[4][2] = pPhysicInfo->Box[5][2] = vecMin[2];
            pPhysicInfo->Box[1][2] = pPhysicInfo->Box[2][2] = pPhysicInfo->Box[6][2] = pPhysicInfo->Box[7][2] = vecMax[2];

            for (int i = 0; i < 8; i++)
            {
                pPhysicInfo->Box[i][3] = 1.0f;
            }
        }

        ResetObject(pPhysicInfo);
        pPhysicInfo = pPhysicInfo->pNext;
    }
}

/*
================
GamePhysic::GroupSetRotation

Turns an object and the parts that hang on it to vecAnglesFP, which has 4096 for a circle. The parts go round the object's middle; one that is locked
to an axis keeps its place there and its own angle
================
*/
void GamePhysic::GroupSetRotation(PHYSIC_INFO *pParent, float *vecAnglesFP)
{
    pxVec4f vecPos;
    pxVec4f vecAngles2PI;
    PHYSIC_INFO *pChild;
    GS_Object_Type tempObj;
    pxMatrix44 p2matrix;
    pxMatrix44 p2matrix_rot;

    pChild = pParent->pFirstChild;

    for (int i = 0; i < 3; i++)    // our name
    {
        if (vecAnglesFP[i] > 2048.0f)
        {
            vecAnglesFP[i] -= 4096.0f;
        }
        else if (vecAnglesFP[i] < -2048.0f)
        {
            vecAnglesFP[i] += 4096.0f;
        }
        pParent->vecAnglesFP[i] = vecAnglesFP[i];
        vecAngles2PI[i] = vecAnglesFP[i] * 6.2831855f / 4096.0f;
    }
    vecAngles2PI[3] = 1.0f;

    tempObj.xr = vecAnglesFP[0];
    tempObj.yr = vecAnglesFP[1];
    tempObj.zr = vecAnglesFP[2];

    if (pParent->vecInitialAnglesFP[1] != 0.0f)
    {
        float fAngle;       // our name

        pxMath_UnitMatrix(p2matrix_rot);
        fAngle = -pParent->vecInitialAnglesFP[1] * 6.2831855f / 4096.0f;
        pxMath_RotMatrixY(p2matrix, p2matrix_rot, fAngle);
    }
    else
    {
        pxMath_UnitMatrix(p2matrix);
    }
    pxMath_RotMatrix(p2matrix_rot, p2matrix, vecAngles2PI);
    pxMath_TransMatrix(p2matrix, p2matrix_rot, pParent->position);

    while (pChild)
    {
        pChild->vecAnglesFP[0] = vecAnglesFP[0];
        pChild->vecAnglesFP[1] = vecAnglesFP[1];
        pChild->vecAnglesFP[2] = vecAnglesFP[2];

        vecPos[0] = pChild->vecInitialPosition[0] - pParent->vecInitialPosition[0];
        vecPos[1] = pChild->vecInitialPosition[1] - pParent->vecInitialPosition[1];
        vecPos[2] = pChild->vecInitialPosition[2] - pParent->vecInitialPosition[2];
        vecPos[3] = 1.0f;
        pxMath_ApplyMatrix(pChild->position, p2matrix, vecPos);

        if (pChild->iStateBits.iLockXAxis)
        {
            pChild->position[0] = pChild->vecInitialPosition[0];
            pChild->vecAnglesFP[0] = pChild->vecInitialAnglesFP[0];
        }
        if (pChild->iStateBits.iLockYAxis)
        {
            pChild->position[1] = pChild->vecInitialPosition[1];
            pChild->vecAnglesFP[1] = pChild->vecInitialAnglesFP[1];
        }
        if (pChild->iStateBits.iLockZAxis)
        {
            pChild->position[2] = pChild->vecInitialPosition[2];
            pChild->vecAnglesFP[2] = pChild->vecInitialAnglesFP[2];
        }

        tempObj.xr = pChild->vecAnglesFP[0];
        tempObj.yr = pChild->vecAnglesFP[1];
        tempObj.zr = pChild->vecAnglesFP[2];

        if (pChild->iSubObjectID >= 0 && pChild->iSubObjectID < numOfArenaSubs)
        {
            tempObj.x = pChild->position[0];
            tempObj.y = pChild->position[1];
            tempObj.z = pChild->position[2];

            tgtSet_Sub_Object_Rotation_World(&G_Objects[0], &tempObj, pChild->iSubObjectID);
            tgtSet_Sub_Object_Position(&G_Objects[0], &tempObj, pChild->iSubObjectID);
        }

        pChild = pChild->pNext;
    }
}

/*
================
GamePhysic::CalcCharacterVelocity

Works out how far a fighter, 0 or 1, has moved since the last frame
================
*/
void GamePhysic::CalcCharacterVelocity(int iCharID)
{
    pxVec4f vec;

    m_vecCharVelocity[iCharID][0] = vec[0] = m_fCharPos[iCharID][0] - m_fCharPosPrev[iCharID][0];
    m_vecCharVelocity[iCharID][1] = vec[1] = m_fCharPos[iCharID][1] - m_fCharPosPrev[iCharID][1];
    m_vecCharVelocity[iCharID][2] = vec[2] = m_fCharPos[iCharID][2] - m_fCharPosPrev[iCharID][2];
    m_vecCharVelocity[iCharID][0] = vec[3] = 1.0f;      // BUG: [3] is meant, so the velocity's x is always 1

    m_fCharVelocity[iCharID] = Distance_2D_Float(vec[0], vec[2], 0.0f, 0.0f);
}

/*
================
GamePhysic::CameraReposCharacter

A tool for testing: while it is on, both fighters are held in front of the camera. R2 of the first pad switches it on and off
================
*/
void GamePhysic::CameraReposCharacter()
{
    if (m_bCamCharacterRepos == true)
    {
        float tmpx;
        float tmpz;

        m_fCharPos[0][0] = G_Camera.x + camera_info.vecFwd[0] * g_fCharCamOffset;
        m_fCharPos[0][2] = G_Camera.z + camera_info.vecFwd[2] * g_fCharCamOffset;
        G_Objects[1].x = m_fCharPos[0][0];
        G_Objects[1].z = m_fCharPos[0][2];
        G_Objects[2].x = m_fCharPos[0][0];
        G_Objects[2].z = m_fCharPos[0][2];

        CalcCharacterVelocity(0);
        CalcCharacterVelocity(1);

        // Keep the places of the frame before
        tmpx = m_fCharPosPrev[0][0];
        tmpz = m_fCharPosPrev[0][2];
        UpdateAllCharacterPositions(0);
        m_fCharPosPrev[0][0] = tmpx;
        m_fCharPosPrev[0][2] = tmpz;

        tmpx = m_fCharPosPrev[1][0];
        tmpz = m_fCharPosPrev[1][2];
        UpdateAllCharacterPositions(1);
        m_fCharPosPrev[1][0] = tmpx;
        m_fCharPosPrev[1][2] = tmpz;

        if (joypad_data.pad[0].debounced & SCE_PADR2)
        {
            m_bCamCharacterRepos = false;
        }
    }
    else
    {
        if (joypad_data.pad[0].debounced & SCE_PADR2)
        {
            m_bCamCharacterRepos = true;
        }
    }
}

/*
================
GamePhysic::GetNextVisiblePhysicInfo

Returns the next physics element in the list that is visible in the current sub-arena, or NULL
================
*/
inline PHYSIC_INFO *GamePhysic::GetNextVisiblePhysicInfo(PHYSIC_INFO *pPhysicInfo)
{
    int iVisibleBits;

    pPhysicInfo = pPhysicInfo->pNext;

    while (pPhysicInfo)
    {
        iVisibleBits = *(int *) &pPhysicInfo->iVisibleBits;

        if ((iVisibleBits >> Background_Sub_Number) & 1)
        {
            break;
        }

        pPhysicInfo = pPhysicInfo->pNext;
    }

    return pPhysicInfo;
}

/*
================
GamePhysic::UpdatePhysics

Moves everything on for one frame: fading parts, how fast the fighters are, fighters and moving objects against walls, fighters against objects and
groups, and objects against each other
================
*/
void GamePhysic::UpdatePhysics()
{
    int iCharID;
    PHYSIC_INFO *pPhysicInfo;
    GS_Object_Type tempObj;
    int iSubObjectID;

    if (!m_pPhysicInfoList)
    {
        return;
    }

    UpdateSoundEffects();

    for (int i = 0; i < 200; i++)
    {
        if (m_FadeThese[i])
        {
            if (m_FadeValue[i] == 1)
            {
                SetSubsHiddenFlag(m_FadeThese[i]->iSubObjectID, 16);
                m_FadeThese[i] = NULL;
            }
            else
            {
                arena_subs_transparency[m_FadeThese[i]->iSubObjectID] = m_FadeValue[i];
                m_FadeValue[i]--;
            }
        }
    }

    // A bit for every fighter who moves
    m_iPhysicBits = 0;
    for (iCharID = 0; iCharID < 2; iCharID++)
    {
        tgtGet_Sub_Object_Position(&G_Objects[iCharID + 1], &tempObj, body_part[iCharID][0], 0, 0, 0);

        m_fCharPos[iCharID][0] = tempObj.x;
        m_fCharPos[iCharID][1] = tempObj.y;
        m_fCharPos[iCharID][2] = tempObj.z;

        CalcCharacterVelocity(iCharID);

        if (m_vecCharVelocity[iCharID][0] != 0.0f || m_vecCharVelocity[iCharID][2] != 0.0f)
        {
            m_iPhysicBits |= 1 << iCharID;
        }
    }

    if (G_Free_Camera == 1)
    {
        CameraReposCharacter();
    }

    m_iGPBitFlgs.bitPlayerCollision = 0;

    if (g_Physics_Menu_Info.iResetObjects)
    {
        g_Physics_Menu_Info.iResetObjects = 0;
        ResetBrokenObjects();
    }

    for (int iPlayerID = 0; iPlayerID < 2; iPlayerID++)
    {
        G_Object_Type *pPlayer = &G_Objects[iPlayerID + 1];        // our name

        if (CheckObjectToWalls(pPlayer->fPartPos[PHYSIC_BODY_PART_PELVIS], m_fCharRadius[iPlayerID]))
        {
            float fXDif;        // our name
            float fZDif;        // our name

            m_iGPBitFlgs.bitPlayerCollision = iPlayerID + 1;

            fXDif = pPlayer->fPartPos[PHYSIC_BODY_PART_PELVIS][0] - pPlayer->fPartPrevPos[PHYSIC_BODY_PART_PELVIS][0];
            fZDif = pPlayer->fPartPos[PHYSIC_BODY_PART_PELVIS][2] - pPlayer->fPartPrevPos[PHYSIC_BODY_PART_PELVIS][2];
            m_fWallImpactVelocity = Distance_2D_Float(fXDif, fZDif, 0.0f, 0.0f);
            break;
        }
    }

    pPhysicInfo = m_pPhysicInfoList;
    while (pPhysicInfo)
    {
        pPhysicInfo->iStateBits.iMoving = 0;
        pPhysicInfo = pPhysicInfo->pNext;
    }

    if (m_pPhysicInfoWallCollision)
    {
        WallImpact();
    }

    pPhysicInfo = m_pPhysicInfoList;
    while (pPhysicInfo)
    {
        iSubObjectID = pPhysicInfo->iSubObjectID;

        if (iSubObjectID == -1 || !arena_subs_hidden_f[iSubObjectID] || pPhysicInfo->iBitFlgs.bitHiddenCollide)
        {
            if (iSubObjectID == -1)    // a group
            {
                if (pPhysicInfo->iStateBits.iBreaking == 1)
                {
                    PHYSIC_INFO *pChild;

                    pChild = pPhysicInfo->pFirstChild;
                    while (pChild)
                    {
                        if (!pChild->iStateBits.iBreaking && !pChild->iStateBits.iFalling)
                        {
                            BreakingObjectStart(pChild);
                        }
                        pChild = pChild->pNext;
                    }

                    CharactersToGroupCollision(pPhysicInfo);
                }
                else if (!pPhysicInfo->iStateBits.iIgnorePlayerCollision)
                {
                    CharactersToGroupCollision(pPhysicInfo);
                }
            }
            else if (!pPhysicInfo->iStateBits.iIgnorePlayerCollision && !pPhysicInfo->iStateBits.iMoving)
            {
                if (pPhysicInfo->iBitFlgs.bitCollide)
                {
                    for (int iPlayerID = 0; iPlayerID < 2; iPlayerID++)
                    {
                        if (CheckPlayersToObjectSphere(pPhysicInfo, iPlayerID) == true)
                        {
                            SeperateCharacterObject(pPhysicInfo);
                            pPhysicInfo->iStateBits.iPlayerCollided = 1;
                        }
                    }
                }
                else if (pPhysicInfo->iBitFlgs.bitBoxCollide)
                {
                    for (int iPlayerID = 0; iPlayerID < 2; iPlayerID++)
                    {
                        if (CheckPlayersToObjectBox(pPhysicInfo, iPlayerID) == true)
                        {
                            SeperateCharacterObject(pPhysicInfo);
                            pPhysicInfo->iStateBits.iPlayerCollided = 1;
                        }
                    }
                }
            }
        }

        pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
    }

    ObjectsToObjectsCollision();
}

/*
================
GamePhysic::IsGroupBroken

Returns true when the break group with this number is breaking or broken
================
*/
bool GamePhysic::IsGroupBroken(int group)
{
    PHYSIC_GROUP_NODE *group_ptr;
    PHYSIC_INFO *physics_ptr;

    group_ptr = m_BreakGroupArray.GetGroupNode(group, GROUP_BREAK_TYPE);

    if (group_ptr)
    {
        physics_ptr = &group_ptr->physicsInfo;

        if (!physics_ptr)
        {
            return false;
        }

        if (physics_ptr->iStateBits.iBreakGroup && physics_ptr->iStateBits.iBreaking)
        {
            return true;
        }
    }

    return false;
}

/*
================
GamePhysic::GroupMakeEasyBreak

Breaks everything in the break group with this number
================
*/
void GamePhysic::GroupMakeEasyBreak(int group)
{
    PHYSIC_GROUP_NODE *group_ptr;
    PHYSIC_INFO *physics_ptr;

    group_ptr = m_BreakGroupArray.GetGroupNode(group, GROUP_BREAK_TYPE);

    if (group_ptr)
    {
        physics_ptr = &group_ptr->physicsInfo;

        if (physics_ptr)
        {
            BreakingObjectGroupStart(physics_ptr);
        }
    }
}

/*
================
GamePhysic::CharacterAndObjectWithinGridSpace

Returns 1 when G_Objects[iCharacterNum] is in the middle square of the arena's grid. The object pPI isn't looked at
================
*/
int GamePhysic::CharacterAndObjectWithinGridSpace(int iCharacterNum, PHYSIC_INFO *pPI)
{
    int iGridX = 0;     // our name; where the object is, always the middle in the release
    int iGridZ = 0;     // our name

    if (G_Objects[iCharacterNum].obj_gridx >= iGridX && G_Objects[iCharacterNum].obj_gridx <= iGridX)
    {
        if (G_Objects[iCharacterNum].obj_gridz >= iGridZ && G_Objects[iCharacterNum].obj_gridz <= iGridZ)
        {
            return 1;
        }
    }
    return 0;
}

/*
================
GamePhysic::UpdateAllCharacterPositions

Reads where a fighter, 0 or 1, and the parts of the body are, and keeps the places of the frame before
================
*/
void GamePhysic::UpdateAllCharacterPositions(int iCharID)
{
    G_Object_Type *pCharacter;
    GS_Object_Type part_pos;
    int iLimbID;

    pCharacter = &G_Objects[iCharID + 1];

    m_fCharPosPrev[iCharID][0] = m_fCharPos[iCharID][0];
    m_fCharPosPrev[iCharID][1] = m_fCharPos[iCharID][1];
    m_fCharPosPrev[iCharID][2] = m_fCharPos[iCharID][2];

    m_fCharPos[iCharID][0] = pCharacter->x;
    m_fCharPos[iCharID][1] = pCharacter->y;
    m_fCharPos[iCharID][2] = pCharacter->z;

    pCharacter->obj_gridx = (int) (pCharacter->x / 1024.0f);
    pCharacter->obj_gridz = (int) (pCharacter->z / 1024.0f);

    for (int iPartID = 0; iPartID < PHYSIC_BODY_PARTS_MAX; iPartID++)
    {
        for (int i = 0; i < 4; i++)
        {
            pCharacter->fPartPrevPos[iPartID][i] = pCharacter->fPartPos[iPartID][i];
        }

        iLimbID = g_iPhysicPartList[iPartID];

        tgtGet_Sub_Object_Position(pCharacter, &part_pos, body_part[iCharID][iLimbID], 0, 0, 0);
        pCharacter->fPartPos[iPartID][0] = part_pos.x;
        pCharacter->fPartPos[iPartID][1] = part_pos.y;
        pCharacter->fPartPos[iPartID][2] = part_pos.z;
        pCharacter->fPartPos[iPartID][3] = 1.0f;
    }

    m_fCharRadius[iCharID] = GetCharacterRadius(pCharacter, iCharID);
}

/*
================
GamePhysic::GetMaterialDensity

Returns the density for an object material flag, or 1.0f when the flag is not recognised
================
*/
float GamePhysic::GetMaterialDensity(int iMaterialType)
{
    float fDensity;

    switch (iMaterialType)
    {
    case PMEVARD_OBJECTMAT_WOOD:
        fDensity = 498.0f;
        break;
    case PMEVARD_OBJECTMAT_STONE:
        fDensity = 2760.0f;
        break;
    case PMEVARD_OBJECTMAT_CONCRETE:
        fDensity = 2306.0f;
        break;
    case PMEVARD_OBJECTMAT_METAL:
        fDensity = 7833.0f;
        break;
    case PMEVARD_OBJECTMAT_GLASS:
        fDensity = 2713.0f;
        break;
    case PMEVARD_OBJECTMAT_FOLIAGE:
        fDensity = 331.0f;
        break;
    case PMEVARD_OBJECTMAT_PAPER:
        fDensity = 0.00095f;
        break;
    case PMEVARD_OBJECTMAT_GARBAGE:
        fDensity = 1218.0f;
        break;
    case PMEVARD_OBJECTMAT_CLOTH:
        fDensity = 300.0f;
        break;
    default:
        fDensity = 1.0f;
        break;
    }

    return fDensity;
}

/*
================
GamePhysic::GetMaterialBounciness

Returns the bounciness factor for an object material flag, or 1.0f when the flag is not recognised
================
*/
float GamePhysic::GetMaterialBounciness(int iMaterialType)
{
    float fBounce;

    switch (iMaterialType)
    {
    case PMEVARD_OBJECTMAT_WOOD:
        fBounce = 0.2f;
        break;
    case PMEVARD_OBJECTMAT_STONE:
        fBounce = 0.1f;
        break;
    case PMEVARD_OBJECTMAT_CONCRETE:
        fBounce = 0.05f;
        break;
    case PMEVARD_OBJECTMAT_METAL:
        fBounce = 0.1f;
        break;
    case PMEVARD_OBJECTMAT_GLASS:
        fBounce = 0.2f;
        break;
    case PMEVARD_OBJECTMAT_FOLIAGE:
        fBounce = 0.05f;
        break;
    case PMEVARD_OBJECTMAT_PAPER:
        fBounce = 0.05f;
        break;
    case PMEVARD_OBJECTMAT_GARBAGE:
        fBounce = 0.1f;
        break;
    case PMEVARD_OBJECTMAT_CLOTH:
        fBounce = 0.2f;
        break;
    default:
        fBounce = 1.0f;
        break;
    }

    return fBounce;
}

/*
================
GamePhysic::GetNonWallElements

Counts entries in a physics variable list that are not spline walls
================
*/
int GamePhysic::GetNonWallElements(VarList_Physics *pPhysicVarList, int iTotalElements)
{
    int iCounter;
    int iObjects = 0;

    // BUG: pPhysicVarList is never advanced, so element 0 is checked on every iteration
    for (iCounter = 0; iCounter < iTotalElements; iCounter++)
    {
        if (pPhysicVarList->iPhysics.bitWall)
        {
            if (!gpChunkContainer->IsGameChunkPtrASpline(pPhysicVarList->iChunkIndex))
            {
                iObjects++;
            }
        }
        else
        {
            iObjects++;
        }
    }

    return iObjects;
}

/*
================
DrawBox

Does nothing in this release
================
*/
void DrawBox(pxVec4f *pVerts)
{
}

/*
================
GamePhysic::ResetObject

Puts an object back to where it was at the start, whole again, with the parts that hang on it
================
*/
void GamePhysic::ResetObject(PHYSIC_INFO *pPhysicInfo)
{
    GS_Object_Type tempObj;

    pPhysicInfo->iStateBits.iBreaking = 0;
    pPhysicInfo->iStateBits.iFallen = 0;
    pPhysicInfo->iStateBits.iFalling = 0;
    pPhysicInfo->iStateBits.iMindControl = 0;
    pPhysicInfo->iStateBits.iMindControlTgt = 0;
    pPhysicInfo->iStateBits.iIgnoreObjectCollision = 0;
    pPhysicInfo->iStateBits.iIgnorePlayerCollision = 0;
    pPhysicInfo->iStateBits.iEasyBreak = 0;
    pPhysicInfo->pCollidedPlayer = NULL;

    if (pPhysicInfo->iSubObjectID >= 0)
    {
        if (pPhysicInfo->iBitFlgs.bitBreakCollide)
        {
            pPhysicInfo->iStateBits.iBreaking = 3;
        }

        // What shows only when it is broken is hidden, the rest is there again
        if (pPhysicInfo->iBitFlgs.bitHideOnBreak || pPhysicInfo->iBitFlgs.bitHideAfterBreak)
        {
            SetSubsHiddenFlag(pPhysicInfo->iSubObjectID, ~24);
            pPhysicInfo->iStateBits.iBreaking = 0;
        }
        else if (pPhysicInfo->iBitFlgs.bitFadeAfterBreak)
        {
            if (pPhysicInfo->iBitFlgs.bitShowOnBreak)
            {
                SetSubsHiddenFlag(pPhysicInfo->iSubObjectID, 16);
            }
            else
            {
                SetSubsHiddenFlag(pPhysicInfo->iSubObjectID, ~24);
                pPhysicInfo->iStateBits.iBreaking = 0;
            }
        }
        else if (pPhysicInfo->iBitFlgs.bitShowOnBreak || pPhysicInfo->iBitFlgs.bitShowAfterBreak)
        {
            SetSubsHiddenFlag(pPhysicInfo->iSubObjectID, 16);
        }
    }

    for (int iAxis = 0; iAxis < 3; iAxis++)
    {
        pPhysicInfo->position[iAxis] = pPhysicInfo->vecInitialPosition[iAxis];
        pPhysicInfo->vecAnglesFP[iAxis] = pPhysicInfo->vecInitialAnglesFP[iAxis];
    }

    if (pPhysicInfo->pFirstChild)
    {
        GroupSetRotation(pPhysicInfo, pPhysicInfo->vecInitialAnglesFP);
    }
    else if (pPhysicInfo->iSubObjectID >= 0 && pPhysicInfo->iSubObjectID < numOfArenaSubs)
    {
        tempObj.x = pPhysicInfo->position[0];
        tempObj.y = pPhysicInfo->position[1];
        tempObj.z = pPhysicInfo->position[2];
        tempObj.xr = pPhysicInfo->vecAnglesFP[0];
        tempObj.yr = pPhysicInfo->vecAnglesFP[1];
        tempObj.zr = pPhysicInfo->vecAnglesFP[2];

        tgtSet_Sub_Object_Rotation_World(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);
        tgtSet_Sub_Object_Position(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);
    }
    else
    {
        ASSERT_M(0, 2480);
    }
}

/*
================
GamePhysic::ResetBrokenObjects

Resets every top-level physics object in the active list and each of its children
================
*/
void GamePhysic::ResetBrokenObjects()
{
    PHYSIC_INFO *pPhysicInfo;
    PHYSIC_INFO *pChild;

    pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo)
    {
        ResetObject(pPhysicInfo);

        pChild = pPhysicInfo->pFirstChild;
        while (pChild)
        {
            ResetObject(pChild);
            pChild = pChild->pNext;
        }

        pPhysicInfo = pPhysicInfo->pNext;
    }
}

/*
================
GamePhysic::SetObjectGroup

Associates a sub-object with a break or wall group, re-inserts it in the active list, and sets the group bit on it and its parent. Returns false when
the sub-object is not found
================
*/
bool GamePhysic::SetObjectGroup(int iSubObject, int iGroupID, PHYSIC_GROUP_TYPE eType)
{
    PHYSIC_INFO *pObjectPhysicInfo;
    bool bRet = false;

    pObjectPhysicInfo = FindPhysicsObject(iSubObject);

    if (pObjectPhysicInfo)
    {
        PhysicInfoRemoveMember(pObjectPhysicInfo);

        pObjectPhysicInfo->iGroupNumber = iGroupID;
        m_BreakGroupArray.AssociateObjectToGroup(iGroupID, pObjectPhysicInfo, eType);

        PhysicInfoAddMember(pObjectPhysicInfo);

        switch (eType)
        {
        case GROUP_BREAK_TYPE:
            pObjectPhysicInfo->iStateBits.iBreakGroup = 1;
            if (pObjectPhysicInfo->pParent)
            {
                pObjectPhysicInfo->pParent->iStateBits.iBreakGroup = 1;
            }
            break;
        case GROUP_WALL_TYPE:
            pObjectPhysicInfo->iStateBits.iWallGroup = 1;
            if (pObjectPhysicInfo->pParent)
            {
                pObjectPhysicInfo->pParent->iStateBits.iWallGroup = 1;
            }
            break;
        }

        bRet = true;
    }

    return bRet;
}

/*
================
GamePhysic::FindPhysicsObject

Searches the top-level physics object list for the entry with this sub-object ID, or returns NULL
================
*/
PHYSIC_INFO *GamePhysic::FindPhysicsObject(int iSubObject)
{
    PHYSIC_INFO *pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo)
    {
        if (iSubObject == pPhysicInfo->iSubObjectID)
        {
            return pPhysicInfo;
        }
        pPhysicInfo = pPhysicInfo->pNext;
    }

    return NULL;
}

/*
================
GamePhysic::GetCharacterRadius

How far a fighter reaches from the middle: the same for every pose, from collision_range. iPlayerID is unused
================
*/
float GamePhysic::GetCharacterRadius(void *pVChar, int iPlayerID)
{
    return collision_range[((G_Object_Type *) pVChar)->character_type];
}

/*
================
GamePhysic::CheckPlayersToObjectSphere

Tests whether a fighter, 0 or 1, has run into an object, both taken as circles. When it is so, m_vecCollisionSeparation says how far and in which
direction the object has to move
================
*/
bool GamePhysic::CheckPlayersToObjectSphere(PHYSIC_INFO *pPhysicInfo, int iPlayerID)
{
    G_Object_Type *pCharacter;
    G_Object_Type *pOpponent;       // our name
    float fDistance;
    float fRadiusSum;
    pxVec4f vecPos;
    pxVec4f vecOPos;

    pCharacter = &G_Objects[iPlayerID + 1];
    pOpponent = &G_Objects[(iPlayerID + 1) ^ 3];

    if (!ShouldCollisionBeTested(pPhysicInfo, pCharacter))
    {
        return false;
    }
    pxMath_SetFVector(vecPos, pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][0], 0.0f, pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][2], 1.0f);
    pxMath_SetFVector(vecOPos, pPhysicInfo->position[0], 0.0f, pPhysicInfo->position[2], 1.0f);

    if ((pPhysicInfo->iBitFlgs.bitHideOnBreak || pPhysicInfo->iBitFlgs.bitFadeAfterBreak)
            && !(pPhysicInfo->iBitFlgs.bitShowOnBreak || pPhysicInfo->iBitFlgs.bitShowAfterBreak))
    {
        if (!SphereBoxCollide(pPhysicInfo->position, pPhysicInfo->Box, pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS], m_fCharRadius[iPlayerID]))
        {
            return false;
        }
    }

    fRadiusSum = pPhysicInfo->fRadius + m_fCharRadius[iPlayerID];
    fDistance = Distance_3D_Float(vecOPos[0], vecOPos[1], vecOPos[2], vecPos[0], vecOPos[1], vecPos[2]);

    if (fDistance <= fRadiusSum)
    {
        float dist1;
        float distToOverlap;
        pxVec4f prevvecPos;
        pxVec4f intersect1;
        pxVec4f intersect2;

        distToOverlap = 1.0f / fDistance * (fRadiusSum - fDistance);

        // Away from the point where the way into the circle first met it. The way begins where the other fighter was
        pxMath_SetFVector(prevvecPos, pOpponent->fPartPrevPos[PHYSIC_BODY_PART_PELVIS][0], 0.0f,
                pOpponent->fPartPrevPos[PHYSIC_BODY_PART_PELVIS][2], 1.0f);
        pxMath_SetFVector(intersect1, 0.0f, 0.0f, 0.0f, 1.0f);
        pxMath_SetFVector(intersect2, 0.0f, 0.0f, 0.0f, 1.0f);

        // A fighter in the air breaks it in any case, and doesn't push it when it belongs to a group
        switch (pxMath_LineToSphereIntersection(prevvecPos, vecPos, vecOPos, fRadiusSum, &intersect1, &intersect2))
        {
        case 0:
            break;

        case 1:
            pxMath_SubVector(m_vecCollisionSeparation, vecOPos, intersect1);
            pxMath_ScaleVector(m_vecCollisionSeparation, m_vecCollisionSeparation, distToOverlap);
            m_iGPBitFlgs.bitPlayerCollision = iPlayerID + 1;

            if (pCharacter->vy != 0.0f && !pPhysicInfo->iBitFlgs.bitShowOnBreak && !pPhysicInfo->iBitFlgs.bitShowAfterBreak)
            {
                m_fCharVelocity[iPlayerID] = g_Physics_Menu_Info.iImpactVel + 1;
                if (pPhysicInfo->iStateBits.iBreakGroup)
                {
                    pxMath_SetFVector(m_vecCollisionSeparation, 0.0f, 0.0f, 0.0f, 1.0f);
                }
            }
            return true;

        case 2:
            pxMath_SetFVector(prevvecPos, pCharacter->fPartPrevPos[PHYSIC_BODY_PART_PELVIS][0], 0.0f,
                    pCharacter->fPartPrevPos[PHYSIC_BODY_PART_PELVIS][2], 1.0f);
            dist1 = pxMath_DistanceSquared(prevvecPos, intersect1);
            if (dist1 < pxMath_DistanceSquared(prevvecPos, intersect2))
            {
                pxMath_SubVector(m_vecCollisionSeparation, vecOPos, intersect1);
            }
            else
            {
                pxMath_SubVector(m_vecCollisionSeparation, vecOPos, intersect2);
            }
            pxMath_ScaleVector(m_vecCollisionSeparation, m_vecCollisionSeparation, distToOverlap);
            m_iGPBitFlgs.bitPlayerCollision = iPlayerID + 1;

            if (pCharacter->vy != 0.0f && !pPhysicInfo->iBitFlgs.bitShowOnBreak && !pPhysicInfo->iBitFlgs.bitShowAfterBreak)
            {
                m_fCharVelocity[iPlayerID] = g_Physics_Menu_Info.iImpactVel + 1;
                if (pPhysicInfo->iStateBits.iBreakGroup)
                {
                    pxMath_SetFVector(m_vecCollisionSeparation, 0.0f, 0.0f, 0.0f, 1.0f);
                }
            }
            return true;
        }
    }
    return false;
}

/*
================
GamePhysic::CheckPlayersToObjectBox

The same as CheckPlayersToObjectSphere with the object as a box
================
*/
bool GamePhysic::CheckPlayersToObjectBox(PHYSIC_INFO *pPhysicInfo, int iPlayerID)
{
    G_Object_Type *pCharacter;

    pCharacter = &G_Objects[iPlayerID + 1];

    if (!ShouldCollisionBeTested(pPhysicInfo, pCharacter))
    {
        return false;
    }
    if (CheckSphereToObjectBox(pPhysicInfo, pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS], pCharacter->fPartPrevPos[PHYSIC_BODY_PART_PELVIS],
                m_fCharRadius[iPlayerID], iPlayerID))
    {
        m_iGPBitFlgs.bitPlayerCollision = iPlayerID + 1;
        return true;
    }
    return false;
}

/*
================
GamePhysic::SphereToLineIntersection

Tests whether a circle around pVecPos[0] touches the line from pVecPos[1] to pVecPos[2]. When it does, m_vecCollisionSeparation says how the circle
has to move
================
*/
bool GamePhysic::SphereToLineIntersection(pxVec4f *pVecPos, float fRadius)
{
    pxVec4f vecDiff;
    pxVec4f vecDir;
    float t;
    float sqrdLen;

    vecDiff[0] = pVecPos[0][0] - pVecPos[1][0];
    vecDiff[2] = pVecPos[0][2] - pVecPos[1][2];
    vecDir[0] = pVecPos[2][0] - pVecPos[1][0];
    vecDir[2] = pVecPos[2][2] - pVecPos[1][2];

    // To the point of the line that is nearest
    t = vecDiff[0] * vecDir[0] + vecDiff[2] * vecDir[2];
    if (t <= 0.0f)
    {
        // guess: that t is 0 here and 1 below. Nothing reads it any more, so the code is the same without either line. The usual way to find the nearest
        // point of a line has these assignments
        t = 0.0f;
    }
    else
    {
        sqrdLen = vecDir[0] * vecDir[0] + vecDir[2] * vecDir[2];
        if (t >= sqrdLen)
        {
            t = 1.0f;
            vecDiff[0] -= vecDir[0];
            vecDiff[2] -= vecDir[2];
        }
        else
        {
            t /= sqrdLen;
            vecDiff[0] -= t * vecDir[0];
            vecDiff[2] -= t * vecDir[2];
        }
    }

    sqrdLen = vecDiff[0] * vecDiff[0] + vecDiff[2] * vecDiff[2];
    if (sqrdLen < fRadius * fRadius)
    {
        float distToOverlap;

        distToOverlap = sqrtf(sqrdLen);
        distToOverlap = 1.0f / distToOverlap * (fRadius - distToOverlap);

        m_vecCollisionSeparation[0] = vecDiff[0] * distToOverlap;
        m_vecCollisionSeparation[1] = 0.0f;
        m_vecCollisionSeparation[2] = vecDiff[2] * distToOverlap;
        return true;
    }
    return false;
}

/*
================
GamePhysic::CheckObjectToWalls

Tests a circle against the objects that stand for walls. When it touches one, the object and how far it is in are kept for WallImpact
================
*/
bool GamePhysic::CheckObjectToWalls(float *vecPosition, float fRadius)
{
    bool bIntersection = false;
    PHYSIC_INFO *pChild;
    PHYSIC_INFO *pPhysicInfo;

    pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo && !bIntersection)
    {
        if (pPhysicInfo->iStateBits.iWallGroup)
        {
            pChild = pPhysicInfo->pFirstChild;

            while (pChild)
            {
                if (pChild->iBitFlgs.bitWall)
                {
                    bIntersection = CheckSphereToObjectBox(pChild, vecPosition, vecPosition, fRadius, -1);
                    if (bIntersection == true)
                    {
                        m_pPhysicInfoWallCollision = pChild;
                        m_fWallCollisionOverlap = Distance_3D_Float(m_vecCollisionSeparation[0], m_vecCollisionSeparation[1],
                                m_vecCollisionSeparation[2], 0.0f, 0.0f, 0.0f);
                    }
                    break;
                }
                pChild = pChild->pNext;
            }
        }

        pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
    }

    return bIntersection;
}

/*
================
GamePhysic::WallImpact

Lets the things that hang on a wall fall when somebody hit it hard enough
================
*/
void GamePhysic::WallImpact()
{
    float fVelocity;
    PHYSIC_INFO *pGroupParent;
    PHYSIC_INFO *pChild;
    PHYSICS_MODEL *pPM;

    fVelocity = m_fWallImpactVelocity;

    pGroupParent = m_pPhysicInfoWallCollision->pParent;
    if (pGroupParent)
    {
        pChild = pGroupParent->pFirstChild;

        while (pChild)
        {
            if (fVelocity > (float) g_Physics_Menu_Info.iWallImpactVel)
            {
                if (!pChild->iStateBits.iBreaking && pChild->iBitFlgs.bitHanging)
                {
                    pChild->pCollidedPlayer = NULL;

                    pPM = BreakingObjectStart(pChild);
                    if (pPM)
                    {
                        pPM->vecRotVel[0] = 0.0f;
                        pPM->vecRotVel[2] = 0.0f;
                        pPM->vecVel[0] = 0.0f;
                        pPM->vecVel[2] = 0.0f;
                    }

                    if (pChild->iParticleBits.bitOnMove)
                    {
                        TriggerParticleEffect(pChild, PHYSIC_PARTICLE_EVENT_MOVING_OBJECT);
                    }
                }

                if (pChild->iParticleBits.bitOnBreak)
                {
                    TriggerParticleEffect(pChild, PHYSIC_PARTICLE_EVENT_BREAKING_OBJECT);
                }
            }

            pChild = pChild->pNext;
        }
    }

    m_pPhysicInfoWallCollision = NULL;
}

/*
================
GamePhysic::CharactersToGroupCollision

Tests both fighters against an object, and moves apart what touches. Returns true when a fighter touched it
================
*/
bool GamePhysic::CharactersToGroupCollision(PHYSIC_INFO *pPhysicInfo)
{
    bool bReturn = false;

    if (!pPhysicInfo->iBitFlgs.bitTransitionBreak || G_Transition_f)
    {
        if (pPhysicInfo->iBitFlgs.bitCollide)
        {
            for (int iPlayerID = 0; iPlayerID < 2; iPlayerID++)
            {
                if (CheckPlayersToObjectSphere(pPhysicInfo, iPlayerID) == true)
                {
                    SeperateCharacterObject(pPhysicInfo);
                    bReturn = true;
                }
            }
        }
        else if (pPhysicInfo->iBitFlgs.bitBoxCollide)
        {
            for (int iPlayerID = 0; iPlayerID < 2; iPlayerID++)
            {
                if (CheckPlayersToObjectBox(pPhysicInfo, iPlayerID) == true)
                {
                    SeperateCharacterObject(pPhysicInfo);
                    bReturn = true;
                }
            }
        }
    }

    return bReturn;
}

/*
================
GamePhysic::ShouldCollisionBeTested

Says whether an object can stop or be broken by a fighter now. It has to be in this part of the arena. Some objects break only in a transition, some
don't while the other fighter throws, and one that a fighter moves by mind control doesn't hit this fighter
================
*/
bool GamePhysic::ShouldCollisionBeTested(PHYSIC_INFO *pPhysicInfo, G_Object_Type *pPlayer)
{
    int iPlayerID;

    if (pPhysicInfo->iStateBits.iIgnorePlayerCollision)
    {
        return false;
    }

    if (((*(int *) &pPhysicInfo->iVisibleBits >> Background_Sub_Number) & 1) == 0)
    {
        return false;
    }

    if (pPhysicInfo->iStateBits.iWallGroup && !pPhysicInfo->iBitFlgs.bitHiddenCollide)
    {
        return false;
    }

    iPlayerID = pPlayer->object_number - 1;
    if (pPhysicInfo->iBitFlgs.bitInteractionBreak && G_Objects[2 - iPlayerID].current_move == THROW_MOVE)
    {
        return false;
    }

    if (pPhysicInfo->iBitFlgs.bitTransitionBreak && !G_Transition_f)
    {
        return false;
    }

    if ((pPhysicInfo->iStateBits.iMindControl && pPhysicInfo->pCollidedPlayer == pPlayer)
            || (pPhysicInfo->iStateBits.iMindControlTgt && m_MindControlSuccess))
    {
        return false;
    }

    if (pPhysicInfo->iStateBits.iStrictBreak)
    {
        if (!pPhysicInfo->iBitFlgs.bitTransitionBreak || !G_Transition_f)
        {
            return false;
        }
        if (pPhysicInfo->iGroupNumber != m_strictBreakGroupAllowed)
        {
            return false;
        }
        return true;
    }

    return true;
}

/*
================
GamePhysic::ShouldObjectBreak

Says whether an object that pPlayer ran into with fVelocity breaks
================
*/
bool GamePhysic::ShouldObjectBreak(PHYSIC_INFO *pPhysicInfo, G_Object_Type *pPlayer, float fVelocity)
{
    if (pPhysicInfo->iBitFlgs.bitInteractionBreak)
    {
        return false;
    }
    if (pPhysicInfo->iStateBits.iWallGroup)
    {
        return false;
    }
    if (pPhysicInfo->iStateBits.iFalling)
    {
        return false;
    }

    if (pPhysicInfo->pFirstChild)
    {
        if (G_Transition_f)
        {
            if (pPhysicInfo->iStateBits.iEasyBreak)
            {
                return true;
            }
            if (pPhysicInfo->iBitFlgs.bitTransitionBreak)
            {
                return true;
            }
            return false;
        }

        if (fVelocity > (float) g_Physics_Menu_Info.iImpactVel
                || (pPhysicInfo->iStateBits.iEasyBreak && fVelocity > (float) g_Physics_Menu_Info.iImpactVel / 3.0f))
        {
            return true;
        }

        if ((pPhysicInfo->iStateBits.iMindControl && pPhysicInfo->pCollidedPlayer != pPlayer)
                || (pPhysicInfo->iStateBits.iMindControlTgt && m_MindControlSuccess))
        {
            if (pPhysicInfo->iStateBits.iMindControl == 3)
            {
                return true;
            }
            return false;
        }
    }
    return false;
}

/*
================
GamePhysic::SeperateCharacterObject

A fighter has run into an object: breaks it when the fighter was fast enough, then moves both apart. The heavier the object, the more the fighter
gives way
================
*/
void GamePhysic::SeperateCharacterObject(PHYSIC_INFO *pPhysicInfo)
{
    float fVelocity;
    float fCharacterMovementPercent;
    float fObjectMovementPercent;
    int iPlayerID;
    G_Object_Type *pPlayer;
    pxVec4f vecDir;

    iPlayerID = m_iGPBitFlgs.bitPlayerCollision;
    pPlayer = &G_Objects[iPlayerID];
    fVelocity = m_fCharVelocity[iPlayerID - 1];

    vecDir[0] = m_vecCollisionSeparation[0];
    vecDir[1] = 0.0f;
    vecDir[2] = m_vecCollisionSeparation[2];
    vecDir[3] = 1.0f;

    if (ShouldObjectBreak(pPhysicInfo, pPlayer, fVelocity) == true)
    {
        BreakingObjectGroupStart(pPhysicInfo);
        pPhysicInfo->pCollidedPlayer = pPlayer;
    }

    // How much of the way each of them goes
    if (!pPhysicInfo->iBitFlgs.bitMovable)
    {
        fCharacterMovementPercent = 1.0f;
        fObjectMovementPercent = 0.0f;
    }
    else if (pPhysicInfo->iBitFlgs.bitWeight1)
    {
        fCharacterMovementPercent = 0.2f;
        fObjectMovementPercent = 0.8f;
    }
    else if (pPhysicInfo->iBitFlgs.bitWeight2)
    {
        fCharacterMovementPercent = 0.4f;
        fObjectMovementPercent = 0.6f;
    }
    else if (pPhysicInfo->iBitFlgs.bitWeight3)
    {
        fCharacterMovementPercent = 0.6f;
        fObjectMovementPercent = 0.4f;
    }
    else if (pPhysicInfo->iBitFlgs.bitWeight4)
    {
        fCharacterMovementPercent = 0.8f;
        fObjectMovementPercent = 0.2f;
    }
    else
    {
        fCharacterMovementPercent = 0.0f;
        fObjectMovementPercent = 1.0f;
    }

    // An object that would go into a wall stays
    if (fObjectMovementPercent != 0.0f)
    {
        pxVec4f vecPos;

        vecPos[0] = pPhysicInfo->position[0] + vecDir[0] * fObjectMovementPercent;
        vecPos[1] = pPhysicInfo->position[1];
        vecPos[2] = pPhysicInfo->position[2] + vecDir[2] * fObjectMovementPercent;

        if (CheckObjectToWalls(vecPos, pPhysicInfo->fRadius) == true)
        {
            fObjectMovementPercent = 0.0f;
            fCharacterMovementPercent = 1.0f;
        }
    }

    if (fCharacterMovementPercent != 0.0f)
    {
        if (G_Transition_f)
        {
            if (pPhysicInfo->iBitFlgs.bitTransitionBreak && pPhysicInfo->iBitFlgs.bitMovable)
            {
                fObjectMovementPercent = 1.0f;
            }
        }
        else
        {
            if (pPlayer->transition_time)
            {
                pPlayer->transition_time = 1;
            }
            found_collision(pPlayer, -vecDir[0] * fCharacterMovementPercent, -vecDir[2] * fCharacterMovementPercent, 0);
        }
    }

    if (fObjectMovementPercent != 0.0f)
    {
        if (fObjectMovementPercent != 1.0f)
        {
            vecDir[0] *= fObjectMovementPercent;
            vecDir[2] *= fObjectMovementPercent;
        }
        pPhysicInfo->iStateBits.iObjectCollided = 1;
        MoveObject(pPhysicInfo, vecDir);
    }
}

/*
================
GamePhysic::SeperateObjectObject

Moves two objects apart that have run into each other: the second one, or the first one when the second can't move or would go into a wall
================
*/
void GamePhysic::SeperateObjectObject(PHYSIC_INFO *pPhysicInfo, PHYSIC_INFO *pCollidedPhysicInfo)
{
    pxVec4f vecDir;

    vecDir[0] = -m_vecCollisionSeparation[0];
    vecDir[1] = -m_vecCollisionSeparation[1];
    vecDir[2] = -m_vecCollisionSeparation[2];
    vecDir[3] = 1.0f;

    if (!pCollidedPhysicInfo->iBitFlgs.bitMovable)
    {
        if (pCollidedPhysicInfo->iStateBits.iWallGroup)
        {
            vecDir[0] = m_vecCollisionSeparation[0];
            vecDir[1] = m_vecCollisionSeparation[1];
            vecDir[2] = m_vecCollisionSeparation[2];
        }
        pCollidedPhysicInfo = pPhysicInfo;
    }
    else
    {
        pxVec4f vecPos;

        vecPos[0] = pCollidedPhysicInfo->position[0] + vecDir[0];
        vecPos[1] = pCollidedPhysicInfo->position[1];
        vecPos[2] = pCollidedPhysicInfo->position[2] + vecDir[2];

        if (CheckObjectToWalls(vecPos, pCollidedPhysicInfo->fRadius) == true)
        {
            vecDir[0] = -vecDir[0];
            vecDir[1] = -vecDir[1];
            vecDir[2] = -vecDir[2];
            pCollidedPhysicInfo = pPhysicInfo;
        }
    }

    vecDir[1] = 0.0f;
    pCollidedPhysicInfo->iStateBits.iObjectCollided = 1;
    MoveObject(pCollidedPhysicInfo, vecDir);
}

/*
================
GamePhysic::MoveObject

Moves an object, with the parts that hang on it or with the particles and the sound that belong to its moving. An object that is locked to an axis
stays where it was there
================
*/
void GamePhysic::MoveObject(PHYSIC_INFO *pPhysicInfo, float *vecMovement)
{
    GS_Object_Type tempObj;

    pPhysicInfo->position[0] += vecMovement[0];
    pPhysicInfo->position[1] += vecMovement[1];
    pPhysicInfo->position[2] += vecMovement[2];

    pPhysicInfo->vecMovement[0] = vecMovement[0];
    pPhysicInfo->vecMovement[1] = vecMovement[1];
    pPhysicInfo->vecMovement[2] = vecMovement[2];
    pPhysicInfo->fVelocity = Distance_3D_Float(vecMovement[0], vecMovement[1], vecMovement[2], 0.0f, 0.0f, 0.0f);

    pPhysicInfo->iStateBits.iMoving = 1;

    if (pPhysicInfo->pFirstChild)
    {
        PHYSIC_INFO *pChild;

        pChild = pPhysicInfo->pFirstChild;
        while (pChild)
        {
            MoveObject(pChild, pPhysicInfo->vecMovement);
            pChild = pChild->pNext;
        }
    }
    else
    {
        if (pPhysicInfo->iParticleBits.bitGroupMov)
        {
            TriggerParticleEffect(pPhysicInfo, PHYSIC_PARTICLE_EVENT_MOVING_GROUP);
        }
        else if (pPhysicInfo->iParticleBits.bitOnMove)
        {
            TriggerParticleEffect(pPhysicInfo, PHYSIC_PARTICLE_EVENT_MOVING_OBJECT);
        }

        if (pPhysicInfo->iSoundBits.bitOnMove)
        {
            TriggerSoundEffect(pPhysicInfo, PHYSIC_SOUND_EVENT_MOVING_OBJECT);
        }
        else if (pPhysicInfo->iSoundBits.bitGroupMov)
        {
            TriggerSoundEffect(pPhysicInfo, PHYSIC_SOUND_EVENT_MOVING_GROUP);
        }
    }

    if (pPhysicInfo->iSubObjectID >= 0 && pPhysicInfo->iSubObjectID < numOfArenaSubs)
    {
        if (pPhysicInfo->iStateBits.iLockXAxis)
        {
            pPhysicInfo->position[0] = pPhysicInfo->vecInitialPosition[0];
        }
        if (pPhysicInfo->iStateBits.iLockYAxis)
        {
            pPhysicInfo->position[1] = pPhysicInfo->vecInitialPosition[1];
        }
        if (pPhysicInfo->iStateBits.iLockZAxis)
        {
            pPhysicInfo->position[2] = pPhysicInfo->vecInitialPosition[2];
        }

        tempObj.x = pPhysicInfo->position[0];
        tempObj.y = pPhysicInfo->position[1];
        tempObj.z = pPhysicInfo->position[2];

        tgtSet_Sub_Object_Position(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);
    }
}

/*
================
GamePhysic::PhysicInfoAddMember

Links a physics element into its parent's child list or onto the head of the top-level list. Children flagged for break-collision are inserted at the
front of their parent's list; others go at the end
================
*/
void GamePhysic::PhysicInfoAddMember(PHYSIC_INFO *pPhysicInfo)
{
    if (pPhysicInfo->pParent)
    {
        PHYSIC_INFO *pParent = pPhysicInfo->pParent;    // our name
        PHYSIC_INFO *pChildPhysicInfo = pParent->pFirstChild;

        if (pPhysicInfo->iBitFlgs.bitBreakCollide || !pChildPhysicInfo)
        {
            if (pChildPhysicInfo)
            {
                pChildPhysicInfo->pPrev = pPhysicInfo;
            }

            pPhysicInfo->pPrev = NULL;
            pPhysicInfo->pNext = pChildPhysicInfo;
            pParent->pFirstChild = pPhysicInfo;
        }
        else
        {
            while (pChildPhysicInfo->pNext)
            {
                pChildPhysicInfo = pChildPhysicInfo->pNext;
            }

            pChildPhysicInfo->pNext = pPhysicInfo;
            pPhysicInfo->pPrev = pChildPhysicInfo;
            pPhysicInfo->pNext = NULL;
        }
    }
    else
    {
        PHYSIC_INFO *pFirstPhysicInfo = m_pPhysicInfoList;

        if (pFirstPhysicInfo)
        {
            pFirstPhysicInfo->pPrev = pPhysicInfo;
        }

        pPhysicInfo->pPrev = NULL;
        pPhysicInfo->pNext = pFirstPhysicInfo;
        pPhysicInfo->pFirstChild = NULL;
        m_pPhysicInfoList = pPhysicInfo;
    }
}

/*
================
GamePhysic::PhysicInfoRemoveMember

Unlinks a physics element from the top-level list
================
*/
void GamePhysic::PhysicInfoRemoveMember(PHYSIC_INFO *pPhysicInfo)
{
    PHYSIC_INFO *pPhysicElement;
    PHYSIC_INFO *pPhysicInfoPrev;

    pPhysicElement = m_pPhysicInfoList;
    pPhysicInfoPrev = pPhysicInfo->pPrev;

    while (pPhysicElement)
    {
        if (pPhysicElement == pPhysicInfo)
        {
            if (pPhysicInfoPrev)
            {
                pPhysicInfoPrev->pNext = pPhysicElement->pNext;
                if (pPhysicElement->pNext)
                {
                    pPhysicElement->pNext->pPrev = pPhysicInfoPrev;
                }
            }
            else
            {
                pPhysicElement->pNext->pPrev = NULL;
                pPhysicElement = pPhysicElement->pNext;
                // BUG: writes the array pointer m_pPhysicsElements instead of the list head m_pPhysicInfoList
                m_pPhysicsElements = pPhysicElement;
            }
            return;
        }

        pPhysicElement = pPhysicElement->pNext;
    }
}

/*
================
GamePhysic::TriggerFallingObject

Lets an object fall: a physics model carries it down
================
*/
void GamePhysic::TriggerFallingObject(PHYSIC_INFO *pPhysicInfo)
{
    PHYSICS_MODEL *pModel;

    pModel = PhysicsModelCreate(NULL, PB_MOVE, NULL);
    if (pModel)
    {
        pPhysicInfo->iStateBits.iFalling = 1;
        pPhysicInfo->iStateBits.iFallen = 0;

        pModel->vecPos[0] = pPhysicInfo->position[0];
        pModel->vecPos[1] = pPhysicInfo->position[1];
        pModel->vecPos[2] = pPhysicInfo->position[2];
        pModel->vecVel[0] = 0.0f;
        pModel->vecVel[1] = 0.2f;
        pModel->vecVel[2] = 0.0f;
        pModel->vecDir[0] = 0.0f;
        pModel->vecDir[1] = -1.0f;
        pModel->vecDir[2] = 0.0f;

        pModel->pUserData = pPhysicInfo;
        pModel->bitFlgs.iBitCollFloor = 1;
        pModel->bitFlgs.iBitDestroyOnCollision = 0;
        pModel->fnFrameHandler = FallingObjectFrameCallback;
        pModel->fnFloorCollisionHandler = FallingObjectCollisionCallback;
        pModel->fnDestroyHandler = FallingObjectFinishedCallback;
        pModel->iKillFrame = 180;
    }
}

/*
================
GamePhysic::FallingObjectCollisionCallback

A falling object has reached the floor: a group of things breaks, a wall topples over
================
*/
void GamePhysic::FallingObjectCollisionCallback(PHYSICS_MODEL *pPM)
{
    PHYSIC_INFO *pPhysicInfo;

    pPhysicInfo = (PHYSIC_INFO *) pPM->pUserData;

    if (pPhysicInfo->pFirstChild)
    {
        if (pPhysicInfo->iStateBits.iBreakGroup)
        {
            pPhysicInfo->iBitFlgs.bitIgnoreImpactPos = 1;
            gpGamePhysic->BreakingObjectGroupStart(pPhysicInfo);
            pPM->bitFlgs.iBitDestroy = 1;
            pPhysicInfo->iStateBits.iFalling = 0;

            PlayPositionalSound(XMANSION_MAN_CH01_SOUND, 37, 60, 0, 0, pPhysicInfo->position);
        }
    }

    if (pPhysicInfo->iStateBits.iWallGroup && pPhysicInfo->iSubObjectID >= 0 && pPhysicInfo->iSubObjectID < numOfArenaSubs)
    {
        pPM->vecRot[0] += pPM->vecRotVel[0];
        pPM->vecRotVel[0] += 8.0f;
        pPM->vecVel[1] = 0.0f;
        if (pPM->vecRot[0] >= 1024.0f)    // it lies on the floor
        {
            pPM->vecRot[0] = 1024.0f;
            pPM->bitFlgs.iBitDestroy = 1;
        }
    }

    pPM->bitFlgs.iBitHitFloor = 1;
}

/*
================
GamePhysic::FallingObjectFinishedCallback

Marks an object as fallen when its physics model goes
================
*/
void GamePhysic::FallingObjectFinishedCallback(PHYSICS_MODEL *pPM)
{
    PHYSIC_INFO *pPhysicInfo;

    pPhysicInfo = (PHYSIC_INFO *) pPM->pUserData;
    pPhysicInfo->iStateBits.iFallen = 1;
}

/*
================
GamePhysic::FallingObjectFrameCallback

Takes an object to where its physics model is, for every frame of its fall, with the parts that hang on it
================
*/
void GamePhysic::FallingObjectFrameCallback(PHYSICS_MODEL *pPM)
{
    PHYSIC_INFO *pPhysicInfo;
    GS_OBJECT_STRUCT tempObj;
    bool bGroup;
    pxVec4f vecDir;

    pPhysicInfo = (PHYSIC_INFO *) pPM->pUserData;

    bGroup = false;
    if (pPhysicInfo->pFirstChild)
    {
        vecDir[0] = pPM->vecPos[0] - pPhysicInfo->position[0];
        vecDir[1] = pPM->vecPos[1] - pPhysicInfo->position[1];
        vecDir[2] = pPM->vecPos[2] - pPhysicInfo->position[2];
        bGroup = true;
    }

    pPhysicInfo->position[0] = pPM->vecPos[0];
    pPhysicInfo->position[1] = pPM->vecPos[1];
    pPhysicInfo->position[2] = pPM->vecPos[2];

    if (pPhysicInfo->iSubObjectID >= 0 && pPhysicInfo->iSubObjectID < numOfArenaSubs)
    {
        if (!bGroup)
        {
            if (pPhysicInfo->iStateBits.iLockXAxis)
            {
                pPM->vecPos[0] = pPhysicInfo->vecInitialPosition[0];
                pPM->vecRot[0] = pPhysicInfo->vecInitialAnglesFP[0];
            }
            if (pPhysicInfo->iStateBits.iLockYAxis)
            {
                pPM->vecPos[1] = pPhysicInfo->vecInitialPosition[1];
                pPM->vecRot[1] = pPhysicInfo->vecInitialAnglesFP[1];
            }
            if (pPhysicInfo->iStateBits.iLockZAxis)
            {
                pPM->vecPos[2] = pPhysicInfo->vecInitialPosition[2];
                pPM->vecRot[2] = pPhysicInfo->vecInitialAnglesFP[2];
            }
        }

        tempObj.xr = pPM->vecRot[0];
        tempObj.yr = pPM->vecRot[1];
        tempObj.zr = pPM->vecRot[2];
        tgtSet_Sub_Object_Rotation_World(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);

        tempObj.x = pPM->vecPos[0];
        tempObj.y = pPM->vecPos[1];
        tempObj.z = pPM->vecPos[2];
        tgtSet_Sub_Object_Position(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);
    }

    if (bGroup)
    {
        PHYSIC_INFO *pChild;

        pChild = pPhysicInfo->pFirstChild;
        while (pChild)
        {
            gpGamePhysic->MoveObject(pChild, vecDir);
            pChild = pChild->pNext;
        }
    }
}

/*
================
GamePhysic::InitiateBreakGroup

Lets all objects of a break group that can be seen begin to break
================
*/
void GamePhysic::InitiateBreakGroup(int iBreakableGroupID)
{
    PHYSIC_INFO *pPhysicInfo;

    pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo)
    {
        if (pPhysicInfo->iStateBits.iBreakGroup && pPhysicInfo->iGroupNumber == iBreakableGroupID && !pPhysicInfo->iStateBits.iBreaking)
        {
            pPhysicInfo->iStateBits.iBreaking = 1;
        }
        pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
    }
}

/*
================
GamePhysic::GenerateObjectWorldBoundsXZ

Works out where the eight corners of an object's box are in the arena, for an object at vecPos that is turned around the X and Z axes by vecRot
================
*/
void GamePhysic::GenerateObjectWorldBoundsXZ(PHYSIC_INFO *pPhysicInfo, pxVec4f *pWorldPos, float *vecPos, float *vecRot)
{
    pxVec4f vecAngles2PI;
    pxVec4f vecPosLocal;
    pxMatrix44 matrix;
    pxMatrix44 matrix_rot;
    pxMatrix44 matrix_world;

    if (vecRot[0] == 0.0f && vecRot[2] == 0.0f)
    {
        memcpy(pWorldPos, pPhysicInfo->Box, sizeof(pPhysicInfo->Box));

        for (int iPnt = 0; iPnt < 8; iPnt++)
        {
            pWorldPos[iPnt][0] += vecPos[0];
            pWorldPos[iPnt][1] += vecPos[1];
            pWorldPos[iPnt][2] += vecPos[2];
        }
        return;
    }

    vecAngles2PI[0] = vecRot[0] * 6.2831855f / 4096.0f;
    vecAngles2PI[2] = vecRot[2] * 6.2831855f / 4096.0f;

    pxMath_UnitMatrix(matrix);
    pxMath_RotMatrixZ(matrix_rot, matrix, vecAngles2PI[2]);
    pxMath_RotMatrixX(matrix, matrix_rot, vecAngles2PI[0]);
    pxMath_TransMatrix(matrix_world, matrix, vecPos);

    for (int iPnt = 0; iPnt < 8; iPnt++)
    {
        vecPosLocal[0] = pPhysicInfo->Box[iPnt][0];
        vecPosLocal[1] = pPhysicInfo->Box[iPnt][1];
        vecPosLocal[2] = pPhysicInfo->Box[iPnt][2];
        vecPosLocal[3] = 1.0f;
        pxMath_ApplyMatrix(pWorldPos[iPnt], matrix_world, vecPosLocal);
    }

    DrawBox(pWorldPos);
    DebugGroup(pPhysicInfo);
}

/*
================
GamePhysic::GenerateObjectWorldBoundsXYZ

Works out where the eight corners of an object's box are in the arena, as it stands and is turned now
================
*/
void GamePhysic::GenerateObjectWorldBoundsXYZ(PHYSIC_INFO *pPhysicInfo, pxVec4f *pWorldPos)
{
    pxVec4f vecAngles2PI;
    pxVec4f vecPosLocal;
    pxMatrix44 matrix;
    pxMatrix44 matrix_rot;

    if (pPhysicInfo->vecAnglesFP[0] == 0.0f && pPhysicInfo->vecAnglesFP[1] == 0.0f && pPhysicInfo->vecAnglesFP[2] == 0.0f)
    {
        memcpy(pWorldPos, pPhysicInfo->Box, sizeof(pPhysicInfo->Box));

        for (int iPnt = 0; iPnt < 8; iPnt++)
        {
            pWorldPos[iPnt][0] += pPhysicInfo->position[0];
            pWorldPos[iPnt][1] += pPhysicInfo->position[1];
            pWorldPos[iPnt][2] += pPhysicInfo->position[2];
        }
        return;
    }

    vecAngles2PI[0] = pPhysicInfo->vecAnglesFP[0] * 6.2831855f / 4096.0f;
    vecAngles2PI[1] = pPhysicInfo->vecAnglesFP[1] * 6.2831855f / 4096.0f;
    vecAngles2PI[2] = pPhysicInfo->vecAnglesFP[2] * 6.2831855f / 4096.0f;

    pxMath_UnitMatrix(matrix);
    pxMath_RotMatrix(matrix_rot, matrix, vecAngles2PI);
    pxMath_TransMatrix(matrix, matrix_rot, pPhysicInfo->position);

    for (int iPnt = 0; iPnt < 8; iPnt++)
    {
        vecPosLocal[0] = pPhysicInfo->Box[iPnt][0];
        vecPosLocal[1] = pPhysicInfo->Box[iPnt][1];
        vecPosLocal[2] = pPhysicInfo->Box[iPnt][2];
        vecPosLocal[3] = 1.0f;
        pxMath_ApplyMatrix(pWorldPos[iPnt], matrix, vecPosLocal);
    }
}

/*
================
GamePhysic::TriggerParticleEffect

Starts the particle effects that belong to an object, at the place that fits the event: the object's own, its feet, or its group's. Of a group only
one member starts them
================
*/
void GamePhysic::TriggerParticleEffect(PHYSIC_INFO *pPhysicInfo, PHYSIC_PARTICLE_EVENT eEvent)
{
    pxVec4f vecPos;
    pxVec4f vecDir = { 0.0f, 0.0f, 0.0f, 0.0f };
    int iParticleBits;
    PHYSIC_PARTICLE_INFO *pParticleInfo;

    if (pPhysicInfo->iStateBits.iActiveParticles)
    {
        return;
    }

    switch (eEvent)
    {
    case PHYSIC_PARTICLE_EVENT_BREAKING_OBJECT:
        vecPos[0] = pPhysicInfo->position[0];
        vecPos[1] = pPhysicInfo->position[1];
        vecPos[2] = pPhysicInfo->position[2];
        break;

    case PHYSIC_PARTICLE_EVENT_MOVING_OBJECT:
        vecPos[0] = pPhysicInfo->position[0];
        vecPos[1] = pPhysicInfo->position[1] + pPhysicInfo->Box[7][1];
        vecPos[2] = pPhysicInfo->position[2];
        break;

    case PHYSIC_PARTICLE_EVENT_BREAKING_GROUP:
        // BUG: the wrong way round, compare the next case: a group is taken for a part. No event of this kind is sent
        if (!pPhysicInfo->pFirstChild)
        {
            if (!pPhysicInfo->iStateBits.iBreakGroup)
            {
                return;
            }
            vecPos[0] = pPhysicInfo->position[0];
            vecPos[1] = pPhysicInfo->position[1];
            vecPos[2] = pPhysicInfo->position[2];
        }
        else
        {
            if (!pPhysicInfo->pParent)
            {
                return;
            }
            vecPos[0] = pPhysicInfo->pParent->position[0];
            vecPos[1] = pPhysicInfo->pParent->position[1];
            vecPos[2] = pPhysicInfo->pParent->position[2];
        }
        break;

    case PHYSIC_PARTICLE_EVENT_MOVING_GROUP:
        if (pPhysicInfo->pFirstChild)
        {
            if (!pPhysicInfo->iStateBits.iBreakGroup)
            {
                return;
            }
            vecPos[0] = pPhysicInfo->position[0];
            vecPos[1] = pPhysicInfo->position[1] + pPhysicInfo->Box[7][1];
            vecPos[2] = pPhysicInfo->position[2];
        }
        else
        {
            if (!pPhysicInfo->pParent)
            {
                return;
            }
            vecPos[0] = pPhysicInfo->pParent->position[0];
            vecPos[1] = pPhysicInfo->pParent->position[1] + pPhysicInfo->pParent->Box[7][1];
            vecPos[2] = pPhysicInfo->pParent->position[2];
        }
        break;
    }

    iParticleBits = *(int *) &pPhysicInfo->iParticleBits;
    pParticleInfo = g_PhysicParticleInfo;

    for (int iPI = 0; iPI < 26; iPI++, pParticleInfo++)
    {
        if (iParticleBits & pParticleInfo->iVariableFlag)
        {
            ArenaParticles_StartEffect(pParticleInfo->eArenaParticleEffect, vecPos, vecDir, 1 << Background_Sub_Number, pPhysicInfo,
                    ParticleEmitterUpdateCallback, ParticleEmitterFinishedCallback);
            pPhysicInfo->iStateBits.iActiveParticles = 1;
        }
    }
}

/*
================
GamePhysic::ParticleEmitterUpdateCallback

Does nothing in this release
================
*/
void GamePhysic::ParticleEmitterUpdateCallback(ARENA_PARTICLE_GEN *pArenaPGen)
{
}

/*
================
GamePhysic::ParticleEmitterFinishedCallback

Lets an object start its particles again when they have gone
================
*/
void GamePhysic::ParticleEmitterFinishedCallback(ARENA_PARTICLE_GEN *pArenaPGen)
{
    PHYSIC_INFO *pPhysicInfo;

    pPhysicInfo = (PHYSIC_INFO *) pArenaPGen->pUserData;
    if (pPhysicInfo)
    {
        pPhysicInfo->iStateBits.iActiveParticles = 0;
    }
}

/*
================
GamePhysic::UpdateSoundEffects

Counts down active sound timers on visible physics objects and their children, clearing the active-sound flag when a timer expires
================
*/
void GamePhysic::UpdateSoundEffects()
{
    PHYSIC_INFO *pPhysicInfo;
    PHYSIC_INFO *pPhysicChildInfo;

    if (!m_iActiveSoundEffects)
    {
        return;
    }

    pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo)
    {
        if (pPhysicInfo->pFirstChild)
        {
            pPhysicChildInfo = pPhysicInfo->pFirstChild;

            while (pPhysicChildInfo)
            {
                if (pPhysicChildInfo->iActiveSoundTimer)
                {
                    pPhysicChildInfo->iActiveSoundTimer--;
                    if (!pPhysicChildInfo->iActiveSoundTimer)
                    {
                        pPhysicChildInfo->iStateBits.iActiveSound = 0;
                        m_iActiveSoundEffects--;
                    }
                }

                pPhysicChildInfo = pPhysicChildInfo->pNext;
            }
        }

        if (pPhysicInfo->iActiveSoundTimer)
        {
            pPhysicInfo->iActiveSoundTimer--;
            if (!pPhysicInfo->iActiveSoundTimer)
            {
                pPhysicInfo->iStateBits.iActiveSound = 0;
                m_iActiveSoundEffects--;
            }
        }

        pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
    }
}

/*
================
GamePhysic::TriggerSoundEffect

Plays the first matching sound effect for a physics object when none is already active on it, then marks it active. Group events require either a
break-group member or a valid parent/child link depending on the event
================
*/
void GamePhysic::TriggerSoundEffect(PHYSIC_INFO *pPhysicInfo, PHYSIC_SOUND_EVENT eEvent)
{
    int iSoundID;
    int iSoundBits;
    PHYSIC_SOUND_INFO *pSoundInfo;

    if (pPhysicInfo->iStateBits.iActiveSound)
    {
        return;
    }

    switch (eEvent)
    {
    case PHYSIC_SOUND_EVENT_BREAKING_OBJECT:
        break;
    case PHYSIC_SOUND_EVENT_MOVING_OBJECT:
        break;
    case PHYSIC_SOUND_EVENT_FALLING_OBJECT:
        break;
    case PHYSIC_SOUND_EVENT_BREAKING_GROUP:
        if (pPhysicInfo->pParent)
        {
            if (!pPhysicInfo->iStateBits.iBreakGroup)
            {
                return;
            }
        }
        else
        {
            if (!pPhysicInfo->pFirstChild)
            {
                return;
            }
        }
        break;
    case PHYSIC_SOUND_EVENT_MOVING_GROUP:
        if (pPhysicInfo->pFirstChild)
        {
            if (!pPhysicInfo->iStateBits.iBreakGroup)
            {
                return;
            }
        }
        else
        {
            if (!pPhysicInfo->pParent)
            {
                return;
            }
        }
        break;
    }

    iSoundID = -1;
    iSoundBits = *(int *) &pPhysicInfo->iSoundBits;
    pSoundInfo = g_PhysicSoundInfo;

    for (int i = 0; i < 20; i++)
    {
        if (iSoundBits & pSoundInfo->iVariableFlag)
        {
            iSoundID = pSoundInfo->iGlobalSoundID;
            break;
        }
        pSoundInfo++;
    }

    if (iSoundID == -1)
    {
        return;
    }

    PlayStandardSound(iSoundID, 64, 50);
    pPhysicInfo->iStateBits.iActiveSound = 1;
    m_iActiveSoundEffects++;
}

/*
================
GamePhysic::TimeBomb

Breaks all break groups in a circle around a fighter
================
*/
void GamePhysic::TimeBomb(G_Object_Type *pCharacter, int iRadius)
{
    PHYSIC_INFO *pPhysicInfo;
    PHYSIC_INFO *pChild;
    pxVec4f vecPos;
    pxVec4f vecOPos;
    float fRadiusSum;

    vecPos[0] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][0];
    vecPos[1] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][1];
    vecPos[2] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][2];

    pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo)
    {
        if (pPhysicInfo->iStateBits.iBreakGroup && !pPhysicInfo->iStateBits.iBreaking)
        {
            vecOPos[0] = pPhysicInfo->position[0];
            vecOPos[1] = pPhysicInfo->position[1];
            vecOPos[2] = pPhysicInfo->position[2];

            fRadiusSum = pPhysicInfo->fRadius + iRadius;
            if (Distance_3D_Float(vecOPos[0], 0.0f, vecOPos[2], vecPos[0], 0.0f, vecPos[2]) <= fRadiusSum)
            {
                pPhysicInfo->pCollidedPlayer = pCharacter;
                pPhysicInfo->iStateBits.iBreaking = 1;

                pChild = pPhysicInfo->pFirstChild;
                while (pChild)
                {
                    BreakingObjectStart(pChild);
                    pChild = pChild->pNext;
                }
            }
        }

        pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
    }
}

/*
================
GamePhysic::ObjectsToObjectsCollision

Tests every object that has moved against those that stand still, and moves apart what touches. When something was moved it begins again from the
start of the list
================
*/
void GamePhysic::ObjectsToObjectsCollision()
{
    bool bResetList = false;
    PHYSIC_INFO *pCheckingPhysicInfo;
    PHYSIC_INFO *pPhysicInfo;

    // iTmpFlg marks the objects that are done
    pPhysicInfo = m_pPhysicInfoList;
    while (pPhysicInfo)
    {
        pPhysicInfo->pCollidedObject = NULL;
        pPhysicInfo->iStateBits.iTmpFlg = 0;
        pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
    }

    pPhysicInfo = m_pPhysicInfoList;
    while (pPhysicInfo)
    {
        int iVisibleBits = *(int *) &pPhysicInfo->iVisibleBits;     // our name

        if (pPhysicInfo->iStateBits.iIgnoreObjectCollision || ((iVisibleBits >> Background_Sub_Number) & 1) == 0)
        {
            pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
            continue;
        }

        if (pPhysicInfo->iStateBits.iMoving && !pPhysicInfo->iStateBits.iTmpFlg)
        {
            pCheckingPhysicInfo = m_pPhysicInfoList;
            while (pCheckingPhysicInfo)
            {
                if (!pCheckingPhysicInfo->iStateBits.iMoving
                        && ((*(unsigned int *) &pCheckingPhysicInfo->iVisibleBits >> Background_Sub_Number) & 1))
                {
                    if (CheckObjectToObject(pPhysicInfo, pCheckingPhysicInfo) == true)
                    {
                        SeperateObjectObject(pPhysicInfo, pCheckingPhysicInfo);
                        bResetList = true;
                        pCheckingPhysicInfo->pCollidedObject = pPhysicInfo;
                    }
                }
                pCheckingPhysicInfo = pCheckingPhysicInfo->pNext;
            }
            pPhysicInfo->iStateBits.iTmpFlg = 1;
        }

        if (bResetList == true)
        {
            pPhysicInfo = m_pPhysicInfoList;
            bResetList = false;
        }
        else
        {
            pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
        }
    }
}

/*
================
GamePhysic::CheckObjectToObject

Tests whether two objects touch, each as the circle or the box that its flags ask for. Two boxes are tested as circles
================
*/
bool GamePhysic::CheckObjectToObject(PHYSIC_INFO *pPI1, PHYSIC_INFO *pPI2)
{
    bool bCollision = false;

    if (pPI1->iBitFlgs.bitCollide)
    {
        if (pPI2->iBitFlgs.bitCollide)
        {
            bCollision = CheckSphereToObjectSphere(pPI1, pPI2);
        }
        else if (pPI2->iBitFlgs.bitBoxCollide)
        {
            bCollision = CheckSphereToObjectBox(pPI2, pPI1->position, pPI1->position, pPI1->fRadius, -1);
        }
    }
    else if (pPI1->iBitFlgs.bitBoxCollide)
    {
        if (pPI2->iBitFlgs.bitCollide)
        {
            bCollision = CheckSphereToObjectBox(pPI1, pPI2->position, pPI2->position, pPI2->fRadius, -1);
        }
        else if (pPI2->iBitFlgs.bitBoxCollide)
        {
            bCollision = CheckSphereToObjectSphere(pPI1, pPI2);
        }
    }

    return bCollision;
}

/*
================
GamePhysic::CheckSphereToObjectBox

Tests whether a circle, a fighter or another object, touches an object's box or has gone through one of its sides since the last frame.
When it does, m_vecCollisionSeparation says how the circle has to move
================
*/
bool GamePhysic::CheckSphereToObjectBox(PHYSIC_INFO *pPhysicInfo, float *vecPosition, float *vecPrevPosition,
        float fRadius, int iPlayerID)
{
    pxVec4f vecPos;
    bool bIntersection = false;
    float fRadiusSum;
    int within_f;
    pxVec4f tvecPosition;
    pxVec4f tvecPrevPosition;
    pxVec4f collisionPoints[4];
    int i;

    fRadiusSum = fRadius + pPhysicInfo->fRadius;

    if (pPhysicInfo->iStateBits.iBreaking && pPhysicInfo->iStateBits.iBreaking != 2)
    {
        return false;
    }

    if (pPhysicInfo->iBitFlgs.bitHideOnBreak || pPhysicInfo->iBitFlgs.bitFadeAfterBreak)
    {
        if (!SphereBoxCollide(pPhysicInfo->position, pPhysicInfo->Box, vecPosition, fRadius))
        {
            return false;
        }
    }

    if (Distance_2D_Float(pPhysicInfo->position[0], pPhysicInfo->position[2], vecPosition[0], vecPosition[2]) > fRadiusSum * 2.0f)
    {
        return false;
    }

    for (i = 0; i < 4; i++)
    {
        collisionPoints[0][i] = pPhysicInfo->Box[7][i] + pPhysicInfo->position[i];
        collisionPoints[1][i] = pPhysicInfo->Box[6][i] + pPhysicInfo->position[i];
        collisionPoints[2][i] = pPhysicInfo->Box[5][i] + pPhysicInfo->position[i];
        collisionPoints[3][i] = pPhysicInfo->Box[4][i] + pPhysicInfo->position[i];
    }

    pxMath_CopyVector(vecPos, vecPosition);
    pxMath_CopyVector(tvecPosition, vecPosition);
    pxMath_CopyVector(tvecPrevPosition, vecPrevPosition);

    vecPos[1] = collisionPoints[0][1];
    tvecPosition[1] = collisionPoints[0][1];
    tvecPrevPosition[1] = collisionPoints[0][1];

    within_f = WithinSplineCheck(vecPos, 4, collisionPoints);

    if (CheckPointToSpline(vecPos, tvecPrevPosition, 4, collisionPoints, fRadius, 1) || within_f)
    {
        if (iPlayerID >= 0 && within_f)
        {
            m_fCharVelocity[iPlayerID] = g_Physics_Menu_Info.iImpactVel + 1;
        }
        bIntersection = true;

        // Who was in the box already isn't moved
        if (WithinSplineCheck(tvecPrevPosition, 4, collisionPoints))
        {
            pxMath_SetFVector(m_vecCollisionSeparation, 0.0f, 0.0f, 0.0f, 1.0f);
        }
        else
        {
            m_vecCollisionSeparation[0] = tvecPosition[0] - vecPos[0];
            m_vecCollisionSeparation[1] = tvecPosition[1] - vecPos[1];
            m_vecCollisionSeparation[2] = tvecPosition[2] - vecPos[2];
        }
    }

    return bIntersection;
}

/*
================
GamePhysic::CheckSphereToBox

Tests whether a circle touches a box that is turned: the circle is turned back into the box's own space and tested against the side that is nearest
================
*/
bool GamePhysic::CheckSphereToBox(float *vecBoxPosition, float *vecBoxAngles, float fBoxRadius, pxVec4f *pVecBox,
        float *vecSpherePosition, float fSphereRadius)
{
    pxVec4f vecPos[3];
    pxVec4f vecWorkPos;
    bool bIntersection;
    float fRadiusSum;

    fRadiusSum = fSphereRadius + fBoxRadius;

    vecWorkPos[0] = vecSpherePosition[0] - vecBoxPosition[0];
    vecWorkPos[1] = vecSpherePosition[1] - vecBoxPosition[1];
    vecWorkPos[2] = vecSpherePosition[2] - vecBoxPosition[2];
    vecWorkPos[3] = 1.0f;

    if (Distance_2D_Float(vecWorkPos[0], vecWorkPos[2], 0.0f, 0.0f) > fRadiusSum * 2.0f)
    {
        return false;
    }

    if (vecBoxAngles[0] != 0.0f || vecBoxAngles[1] != 0.0f || vecBoxAngles[2] != 0.0f)
    {
        pxVec4f vecRot;
        pxMatrix44 matrix;
        pxMatrix44 matrix_rot;

        vecRot[0] = -(vecBoxAngles[0] * 6.2831855f / 4096.0f);
        vecRot[1] = -(vecBoxAngles[1] * 6.2831855f / 4096.0f);
        vecRot[2] = -(vecBoxAngles[2] * 6.2831855f / 4096.0f);
        vecRot[3] = 1.0f;

        pxMath_UnitMatrix(matrix);
        pxMath_RotMatrix(matrix_rot, matrix, vecRot);
        pxMath_ApplyMatrix(vecPos[0], matrix_rot, vecWorkPos);
    }
    else
    {
        vecPos[0][0] = vecWorkPos[0];
        vecPos[0][1] = vecWorkPos[1];
        vecPos[0][2] = vecWorkPos[2];
    }

    if (vecPos[0][0] > pVecBox[6][0] && vecPos[0][0] < pVecBox[7][0])
    {
        // guess: the value. Something is set here, but the second `if` sets bIntersection in any case. The same arm further down means true
        bIntersection = true;
    }
    else
    {
        // Beside the box: its left or its right side
        if (vecPos[0][0] < 0.0f)
        {
            vecPos[2][0] = pVecBox[6][0];
            vecPos[2][1] = pVecBox[6][1];
            vecPos[2][2] = pVecBox[6][2];

            vecPos[1][0] = pVecBox[5][0];
            vecPos[1][1] = pVecBox[5][1];
            vecPos[1][2] = pVecBox[5][2];
        }
        else
        {
            vecPos[1][0] = pVecBox[7][0];
            vecPos[1][1] = pVecBox[7][1];
            vecPos[1][2] = pVecBox[7][2];

            vecPos[2][0] = pVecBox[4][0];
            vecPos[2][1] = pVecBox[4][1];
            vecPos[2][2] = pVecBox[4][2];
        }

        if (SphereToLineIntersection(vecPos, fSphereRadius))
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    if (vecPos[0][2] > pVecBox[5][2] && vecPos[0][2] < pVecBox[6][2])
    {
        // Its middle is in the box
        bIntersection = true;
    }
    else
    {
        // In front of the box or behind it
        if (vecPos[0][2] > 0.0f)
        {
            vecPos[1][0] = pVecBox[6][0];
            vecPos[1][1] = pVecBox[6][1];
            vecPos[1][2] = pVecBox[6][2];

            vecPos[2][0] = pVecBox[7][0];
            vecPos[2][1] = pVecBox[7][1];
            vecPos[2][2] = pVecBox[7][2];
        }
        else
        {
            vecPos[1][0] = pVecBox[4][0];
            vecPos[1][1] = pVecBox[4][1];
            vecPos[1][2] = pVecBox[4][2];

            vecPos[2][0] = pVecBox[5][0];
            vecPos[2][1] = pVecBox[5][1];
            vecPos[2][2] = pVecBox[5][2];
        }

        bIntersection = SphereToLineIntersection(vecPos, fSphereRadius);
    }

    return bIntersection;
}

/*
================
GamePhysic::ThisGroupCanBreak

Allows the break group with this number to break although it is marked as STRICT_BREAK
================
*/
void GamePhysic::ThisGroupCanBreak(int group)
{
    m_strictBreakGroupAllowed = group;
}

/*
================
GamePhysic::CheckSphereToObjectSphere

Tests whether two objects touch, both taken as circles. When they do, m_vecCollisionSeparation says how the first one has to move
================
*/
bool GamePhysic::CheckSphereToObjectSphere(PHYSIC_INFO *pPhysicInfo, PHYSIC_INFO *pCheckingPhysicInfo)
{
    float fDistance;
    float fRadiusSum;
    pxVec4f vecPos;
    pxVec4f vecOPos;

    if (!SphereBoxCollide(pPhysicInfo->position, pPhysicInfo->Box, pCheckingPhysicInfo->position, pCheckingPhysicInfo->fSphereRad))
    {
        return false;
    }

    vecPos[0] = pCheckingPhysicInfo->position[0];
    vecPos[1] = 0.0f;
    vecPos[2] = pCheckingPhysicInfo->position[2];
    vecOPos[0] = pPhysicInfo->position[0];
    vecOPos[1] = 0.0f;
    vecOPos[2] = pPhysicInfo->position[2];

    fRadiusSum = pPhysicInfo->fRadius + pCheckingPhysicInfo->fRadius;
    fDistance = Distance_3D_Float(vecOPos[0], vecPos[1], vecOPos[2], vecPos[0], vecPos[1], vecPos[2]);

    if (fDistance <= fRadiusSum)
    {
        float distToOverlap;

        distToOverlap = 1.0f / fDistance * (fRadiusSum - fDistance);
        m_vecCollisionSeparation[0] = (vecOPos[0] - vecPos[0]) * distToOverlap;
        m_vecCollisionSeparation[1] = (vecOPos[1] - vecPos[1]) * distToOverlap;
        m_vecCollisionSeparation[2] = (vecOPos[2] - vecPos[2]) * distToOverlap;
        return true;
    }
    return false;
}

/*
================
GamePhysic::MindControlStart

Marks up to five throwable objects near a fighter, whom mind control can move. Returns false when there is none
================
*/
bool GamePhysic::MindControlStart(G_Object_Type *pCharacter)
{
    PHYSIC_INFO *pPhysicInfo;
    pxVec4f vecPos;
    pxVec4f vecOPos;
    float fRadiusSum;
    int iObjectMindControlID = 0;
    int iRadius;
    int iVisibleBits;

    iRadius = g_Physics_Menu_Info.iMindControlRadius;
    m_MindControlSuccess = false;

    vecPos[0] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][0];
    vecPos[1] = 0.0f;
    vecPos[2] = pCharacter->fPartPos[PHYSIC_BODY_PART_PELVIS][2];

    pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo && iObjectMindControlID < 5)
    {
        iVisibleBits = *(int *) &pPhysicInfo->iVisibleBits;

        if (((iVisibleBits >> Background_Sub_Number) & 1) && pPhysicInfo->iBitFlgs.bitThrow && !pPhysicInfo->iStateBits.iBreaking)
        {
            pPhysicInfo->iStateBits.iMindControlTgt = 0;

            vecOPos[0] = pPhysicInfo->position[0];
            vecOPos[1] = 0.0f;
            vecOPos[2] = pPhysicInfo->position[2];

            fRadiusSum = pPhysicInfo->fRadius + iRadius;
            if (Distance_3D_Float(vecOPos[0], vecOPos[1], vecOPos[2], vecPos[0], vecPos[1], vecPos[2]) <= fRadiusSum)
            {
                iObjectMindControlID++;
                pPhysicInfo->iStateBits.iMindControlTgt = 1;
            }
        }

        pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
    }

    return iObjectMindControlID != 0;
}

/*
================
GamePhysic::MindControlSuccess

Notes that the fighter has got the marked objects under control
================
*/
void GamePhysic::MindControlSuccess()
{
    m_MindControlSuccess = true;
}

/*
================
GamePhysic::InitiateMindControl

Takes the objects that MindControlStart has marked under the fighter's control, at most five. Returns false when there is none
================
*/
bool GamePhysic::InitiateMindControl(G_Object_Type *pCharacter, int iSpeed, int iDelayFrameCount, int iThrowSpeed)
{
    PHYSIC_INFO *pPhysicInfo;
    int iObjectMindControlID = 0;
    bool bRet = false;

    pPhysicInfo = m_pPhysicInfoList;

    while (pPhysicInfo && iObjectMindControlID < 5)
    {
        if (pPhysicInfo->iStateBits.iMindControlTgt)
        {
            pPhysicInfo->pCollidedPlayer = pCharacter;
            pPhysicInfo->iStateBits.iMindControl = 1;

            StartObjectMindControl(pPhysicInfo, iSpeed, iObjectMindControlID);
            iObjectMindControlID++;
        }
        pPhysicInfo = GetNextVisiblePhysicInfo(pPhysicInfo);
    }

    if (iObjectMindControlID)
    {
        m_iMindControlFrameDelayCount = iDelayFrameCount;
        m_iMindControlThrowSpeed = iThrowSpeed;
        bRet = true;
    }

    return bRet;
}

/*
================
GamePhysic::StartObjectMindControl

Gives an object that is taken under control a physics model that lifts it at this speed and lets it tumble
================
*/
PHYSICS_MODEL *GamePhysic::StartObjectMindControl(PHYSIC_INFO *pPhysicInfo, int iSpeed, int iObjectMindControlID)
{
    PHYSICS_MODEL *pModel;

    pModel = PhysicsModelCreate(NULL, PB_MOVE, NULL);
    if (!pModel)
    {
        return NULL;
    }
    pPhysicInfo->iStateBits.iMindControl = 1;
    pPhysicInfo->iStateBits.iMindControlTgt = 0;
    pPhysicInfo->iStateBits.iIgnoreObjectCollision = 1;
    pPhysicInfo->iStateBits.iIgnorePlayerCollision = 1;

    pModel->iUserData[0] = iObjectMindControlID;

    pModel->vecPos[0] = pPhysicInfo->position[0];
    pModel->vecPos[1] = pPhysicInfo->position[1];
    pModel->vecPos[2] = pPhysicInfo->position[2];

    pModel->vecRot[0] = pPhysicInfo->vecAnglesFP[0];
    pModel->vecRot[1] = pPhysicInfo->vecAnglesFP[1];
    pModel->vecRot[2] = pPhysicInfo->vecAnglesFP[2];

    pModel->vecVel[0] = 0.0f;
    pModel->vecVel[1] = -(float) iSpeed;
    pModel->vecVel[2] = 0.0f;

    pModel->vecRotVel[0] = rand_pete() % 64 - 32;
    pModel->vecRotVel[1] = rand_pete() % 64 - 32;
    pModel->vecRotVel[2] = rand_pete() % 64 - 32;

    pModel->fGravityAdjust = 0.2f;
    pModel->iKillFrame = -1;
    pModel->pUserData = pPhysicInfo;
    pModel->iUserData[1] = 0;

    pModel->bitFlgs.iBitGravityPull = 1;
    pModel->bitFlgs.iBitCollFloor = 1;

    pModel->fnFrameHandler = MindControlObjectFrameCallback;
    pModel->fnFloorCollisionHandler = MindControlObjectCollisionCallback;
    pModel->fnDestroyHandler = MindControlObjectFinishedCallback;
    return pModel;
}

/*
================
GamePhysic::MindControlObjectFrameCallback

Moves an object that is under mind control: it rises, floats up and down for a while, then flies at the opponent of the fighter who controls it and
breaks
================
*/
void GamePhysic::MindControlObjectFrameCallback(PHYSICS_MODEL *pPM)
{
    G_Object_Type *pPlayer;
    PHYSIC_INFO *pPhysicInfo;

    pPhysicInfo = (PHYSIC_INFO *) pPM->pUserData;

    if (pPhysicInfo->iSubObjectID == -1)    // a group
    {
        PHYSIC_INFO *pPhysicCopy;

        pPhysicCopy = pPhysicInfo->pFirstChild;
        while (pPhysicCopy)
        {
            if (pPhysicCopy->iBitFlgs.bitshadow)
            {
                SetSubsHiddenFlag(pPhysicCopy->iSubObjectID, 16);
            }
            arena_subs_transparency[pPhysicCopy->iSubObjectID] = 0;
            pPhysicCopy = pPhysicCopy->pNext;
        }
    }

    switch (pPhysicInfo->iStateBits.iMindControl)
    {
    case 1:         // it rises
        pPM->iUserData[1]++;

        pPhysicInfo->vecAnglesFP[0] += pPM->vecRotVel[0];
        pPhysicInfo->vecAnglesFP[1] += pPM->vecRotVel[1];

        if (pPM->vecMovement[1] > 0.0f && pPM->iActiveFrameCount > 0)
        {
            pPhysicInfo->iStateBits.iMindControl = 2;
            pPM->fGravityAdjust = 0.0f;
            pPM->vecVel[0] = pPM->vecVel[1] = pPM->vecVel[2] = 0.0f;
        }
        else
        {
            float fAngle;
            float fFluxY;

            pPhysicInfo->position[0] += pPM->vecMovement[0];
            pPhysicInfo->position[1] += pPM->vecMovement[1];
            pPhysicInfo->position[2] += pPM->vecMovement[2];

            fAngle = pPM->iUserData[1];
            fAngle = fAngle / 20.0f * 2.0f * 3.1415927f;
            fFluxY = sinf(fAngle) * 30.0f;

            pPhysicInfo->position[1] = pPM->vecPos[1] + fFluxY;
        }
        break;

    case 2:    // it floats
    {
        float fAngle;
        float fFluxY;

        pPhysicInfo->vecAnglesFP[0] += pPM->vecRotVel[0];
        pPhysicInfo->vecAnglesFP[1] += pPM->vecRotVel[1];
        pPM->vecRotVel[0] *= 0.95f;
        pPM->vecRotVel[1] *= 0.95f;

        fAngle = pPM->iUserData[1];
        fAngle = fAngle / 20.0f * 2.0f * 3.1415927f;
        fFluxY = sinf(fAngle) * 30.0f;

        pPhysicInfo->position[1] = pPM->vecPos[1] + fFluxY;

        if (++pPM->iUserData[1] > gpGamePhysic->m_iMindControlFrameDelayCount)
        {
            pxVec4f vecDif;
            pxVec4f vecCharacterPos;

            pPhysicInfo->iStateBits.iMindControl = 3;
            pPhysicInfo->iStateBits.iIgnorePlayerCollision = 0;

            pPlayer = (G_Object_Type *) pPhysicInfo->pCollidedPlayer;
            if (pPlayer)
            {
                if (pPlayer->object_number == 1)
                {
                    pPM->bitFlgs.iBitCollChar2 = 1;
                }
                else
                {
                    pPM->bitFlgs.iBitCollChar1 = 1;
                }
            }

            G_Object_Type *pPlayer = (G_Object_Type *) pPhysicInfo->pCollidedPlayer;       // hides the one above
            if (pPlayer->object_number == 1)
            {
                FX_GetSubObjectPosition(&G_Objects[2], 0, vecCharacterPos);
            }
            else if (pPlayer->object_number == 2)
            {
                FX_GetSubObjectPosition(&G_Objects[1], 0, vecCharacterPos);
            }

            vecDif[0] = vecCharacterPos[0] - pPhysicInfo->position[0];
            vecDif[1] = vecCharacterPos[1] - pPhysicInfo->position[1];
            vecDif[2] = vecCharacterPos[2] - pPhysicInfo->position[2];
            pxMath_Normalize(vecDif, vecDif);

            pPM->vecVel[0] = vecDif[0] * 90.0f;
            pPM->vecVel[1] = vecDif[1] * 90.0f;
            pPM->vecVel[2] = vecDif[2] * 90.0f;
            pPM->fGravityAdjust = 0.0f;
        }
        break;
    }

    case 3:         // it flies at the opponent
        pPhysicInfo->position[0] += pPM->vecMovement[0];
        pPhysicInfo->position[1] += pPM->vecMovement[1];
        pPhysicInfo->position[2] += pPM->vecMovement[2];

        if (pPhysicInfo->iStateBits.iBreaking == 1)
        {
            pPM->bitFlgs.iBitDestroy = 1;
            PlayPositionalSound(EGYPT_TMB_BR02_SOUND, 45, 60, 4096, 0x8000, pPhysicInfo->position);
        }
        break;
    }

    if (pPhysicInfo->pFirstChild)
    {
        gpGamePhysic->GroupSetRotation(pPhysicInfo, pPhysicInfo->vecAnglesFP);
    }
    else if (pPhysicInfo->iSubObjectID >= 0 && pPhysicInfo->iSubObjectID < numOfArenaSubs)
    {
        GS_Object_Type tempObj;

        if (pPhysicInfo->iStateBits.iLockXAxis)
        {
            pPhysicInfo->position[0] = pPhysicInfo->vecInitialPosition[0];
            pPhysicInfo->vecAnglesFP[0] = pPhysicInfo->vecInitialAnglesFP[0];
        }
        if (pPhysicInfo->iStateBits.iLockYAxis)
        {
            pPhysicInfo->position[1] = pPhysicInfo->vecInitialPosition[1];
            pPhysicInfo->vecAnglesFP[1] = pPhysicInfo->vecInitialAnglesFP[1];
        }
        if (pPhysicInfo->iStateBits.iLockZAxis)
        {
            pPhysicInfo->position[2] = pPhysicInfo->vecInitialPosition[2];
            pPhysicInfo->vecAnglesFP[2] = pPhysicInfo->vecInitialAnglesFP[2];
        }

        tempObj.xr = pPhysicInfo->vecAnglesFP[0];
        tempObj.yr = pPhysicInfo->vecAnglesFP[1];
        tempObj.zr = pPhysicInfo->vecAnglesFP[2];
        tgtSet_Sub_Object_Rotation_World(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);

        tempObj.x = pPhysicInfo->position[0];
        tempObj.y = pPhysicInfo->position[1];
        tempObj.z = pPhysicInfo->position[2];
        tgtSet_Sub_Object_Position(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);
    }
}

/*
================
GamePhysic::MindControlObjectCollisionCallback

An object under mind control has hit something: it breaks
================
*/
void GamePhysic::MindControlObjectCollisionCallback(PHYSICS_MODEL *pPM)
{
    PHYSIC_INFO *pPhysicInfo;

    pPhysicInfo = (PHYSIC_INFO *) pPM->pUserData;
    if (!pPhysicInfo->iStateBits.iBreaking)
    {
        gpGamePhysic->BreakingObjectStart(pPhysicInfo);
        pPM->bitFlgs.iBitDestroy = 1;
    }
}

/*
================
GamePhysic::MindControlObjectFinishedCallback

Does nothing in this release
================
*/
void GamePhysic::MindControlObjectFinishedCallback(PHYSICS_MODEL *pPM)
{
}

/*
================
GamePhysic::BreakingObjectGroupStart

Lets a group of things begin to break, with the particles and sounds of its parts. A group that hangs falls down first
================
*/
void GamePhysic::BreakingObjectGroupStart(PHYSIC_INFO *pPhysicInfo)
{
    PHYSIC_INFO *pChild;

    pChild = pPhysicInfo->pFirstChild;
    if (pChild)
    {
        if (pPhysicInfo->iBitFlgs.bitHanging && !pPhysicInfo->iStateBits.iFalling)
        {
            TriggerFallingObject(pPhysicInfo);
            return;
        }

        pPhysicInfo->iStateBits.iBreaking = 1;
        pPhysicInfo->iStateBits.iIgnorePlayerCollision = 1;
        pPhysicInfo->iStateBits.iIgnoreObjectCollision = 1;

        while (pChild)
        {
            if (pChild->iParticleBits.bitGroupBrk)
            {
                TriggerParticleEffect(pChild, PHYSIC_PARTICLE_EVENT_BREAKING_OBJECT);
            }
            if (pChild->iSoundBits.bitGroupBrk)
            {
                TriggerSoundEffect(pChild, PHYSIC_SOUND_EVENT_BREAKING_OBJECT);
            }

            // Something of it stays in the way
            if (pChild->iBitFlgs.bitColAfterBreak)
            {
                pPhysicInfo->iStateBits.iIgnorePlayerCollision = 0;
                pPhysicInfo->iStateBits.iIgnoreObjectCollision = 0;
            }
            pChild = pChild->pNext;
        }
    }
}

/*
================
GamePhysic::BreakingObjectStart

Lets one part of a group break: it is hidden or shown as its flags say, or a physics model makes it fly, away from the middle of the group and from
the fighter who hit it
================
*/
PHYSICS_MODEL *GamePhysic::BreakingObjectStart(PHYSIC_INFO *pPhysicInfo)
{
    PHYSICS_MODEL *pModel;
    pxVec4f vecDir;
    pxVec4f vecDir2;
    pxVec4f vecPos;
    pxVec4f vecGroupPos;
    GS_Object_Type tempObj;
    pxVec4f vecDim;

    if (pPhysicInfo->pFirstChild)
    {
        return NULL;
    }
    if (pPhysicInfo->iBitFlgs.bitBreakCollide)
    {
        return NULL;
    }
    if (pPhysicInfo->iBitFlgs.bitHideOnBreak)
    {
        if (!CheckSubsHiddenFlag(pPhysicInfo->iSubObjectID))
        {
            if (pPhysicInfo->iParticleBits.bitOnBreak)
            {
                TriggerParticleEffect(pPhysicInfo, PHYSIC_PARTICLE_EVENT_BREAKING_OBJECT);
            }
            if (pPhysicInfo->iSoundBits.bitOnBreak)
            {
                TriggerSoundEffect(pPhysicInfo, PHYSIC_SOUND_EVENT_BREAKING_OBJECT);
            }
            SetSubsHiddenFlag(pPhysicInfo->iSubObjectID, 16);
        }
        return NULL;
    }
    else if (pPhysicInfo->iBitFlgs.bitShowOnBreak)
    {
        SetSubsHiddenFlag(pPhysicInfo->iSubObjectID, ~24);
    }

    pModel = PhysicsModelCreate(NULL, PB_MOVE, NULL);
    if (!pModel)
    {
        return NULL;
    }
    if (pPhysicInfo->iBitFlgs.bitFadeAfterBreak)
    {
        pModel->bitFlgs.iFade = 1;
    }
    pPhysicInfo->iStateBits.iBreaking = 1;

    vecPos[0] = pPhysicInfo->position[0];
    vecPos[1] = pPhysicInfo->position[1];
    vecPos[2] = pPhysicInfo->position[2];
    pModel->vecPos[0] = vecPos[0];
    pModel->vecPos[1] = vecPos[1];
    pModel->vecPos[2] = vecPos[2];

    if (pPhysicInfo->iBitFlgs.bitTransitionBreak && Background_Number == 4)
    {
        pPhysicInfo->pParent->pCollidedPlayer = NULL;
    }

    // Which way it flies
    if (!pPhysicInfo->iBitFlgs.bitIgnoreImpactPos && pPhysicInfo->pParent->pCollidedPlayer)
    {
        G_Object_Type *pPlayer = (G_Object_Type *) pPhysicInfo->pParent->pCollidedPlayer;        // our name

        vecGroupPos[0] = pPhysicInfo->pParent->position[0];
        vecGroupPos[1] = pPhysicInfo->pParent->position[1] - pPhysicInfo->pParent->Box[7][1];        // without effect, as the next line shows
        vecGroupPos[1] = pPhysicInfo->pParent->position[1];
        vecGroupPos[2] = pPhysicInfo->pParent->position[2];

        vecDir[0] = vecPos[0] - vecGroupPos[0];
        vecDir[1] = vecPos[1] - vecGroupPos[1];
        vecDir[2] = vecPos[2] - vecGroupPos[2];
        vecDir[3] = 1.0f;
        pxMath_Normalize(vecDir, vecDir);

        tgtGet_Sub_Object_Position(pPlayer, &tempObj, body_part[pPlayer->object_number - 1][0], 0, 0, 0);

        vecDir2[0] = vecPos[0] - tempObj.x;
        vecDir2[1] = vecPos[1] - tempObj.y;
        vecDir2[2] = vecPos[2] - tempObj.z;
        vecDir2[3] = 1.0f;
        pxMath_Normalize(vecDir2, vecDir2);

        pModel->vecDir[0] = vecDir[0] * 0.5f + vecDir2[0] * 0.9f;
        pModel->vecDir[1] = vecDir[1] * 0.5f + vecDir2[1] * 0.9f;
        pModel->vecDir[2] = vecDir[2] * 0.5f + vecDir2[2] * 0.9f;
    }
    else
    {
        if (pPhysicInfo->pParent)
        {
            vecGroupPos[0] = pPhysicInfo->pParent->position[0];
            vecGroupPos[1] = pPhysicInfo->pParent->position[1];
            vecGroupPos[2] = pPhysicInfo->pParent->position[2];

            vecDir[0] = vecPos[0] - vecGroupPos[0];
            vecDir[1] = vecPos[1] - vecGroupPos[1];
            vecDir[2] = vecPos[2] - vecGroupPos[2];
            vecDir[3] = 1.0f;
        }
        else
        {
            vecDir[0] = 0.0f;
            vecDir[1] = -1.0f;
            vecDir[2] = 0.0f;
            vecDir[3] = 1.0f;
        }
        pxMath_Normalize(pModel->vecDir, vecDir);
    }

    if (IsFloatZero(pModel->vecDir[0]) && IsFloatZero(pModel->vecDir[1]) && IsFloatZero(pModel->vecDir[2]))
    {
        pModel->vecDir[0] = 0.333f;
        pModel->vecDir[1] = -0.333f;
        pModel->vecDir[2] = 0.333f;
    }

    // How it tumbles: something high and thin falls over
    pModel->vecRotVel[0] = -g_fCollisionAngleVel[0] * pModel->vecDir[2];
    pModel->vecRotVel[1] = g_fCollisionAngleVel[1];
    pModel->vecRotVel[2] = g_fCollisionAngleVel[2] * pModel->vecDir[0];

    vecDim[0] = pPhysicInfo->Box[7][0] - pPhysicInfo->Box[0][0];
    vecDim[1] = pPhysicInfo->Box[7][1] - pPhysicInfo->Box[0][1];
    vecDim[2] = pPhysicInfo->Box[7][2] - pPhysicInfo->Box[0][2];

    if (pModel->vecDir[1] > 0.0f)
    {
        pModel->vecDir[1] = -pModel->vecDir[1];
    }

    if (vecDim[0] * 10.0f < vecDim[1])
    {
        if (pModel->vecRotVel[2] > 0.0f)
        {
            pModel->vecRotVel[2] = 64.0f;
        }
        else
        {
            pModel->vecRotVel[2] = -64.0f;
        }
    }
    else if (vecDim[2] * 10.0f < vecDim[1])
    {
        if (pModel->vecRotVel[0] > 0.0f)
        {
            pModel->vecRotVel[0] = 64.0f;
        }
        else
        {
            pModel->vecRotVel[0] = -64.0f;
        }
    }

    pModel->vecRot[0] = g_fCollisionAngleStart[0];
    pModel->vecRot[1] = g_fCollisionAngleStart[1];
    pModel->vecRot[2] = g_fCollisionAngleStart[2];

    pModel->fGndRes = 0.3f;
    pModel->fGravityAdjust = 0.9f;
    pModel->iKillFrame = 120;

    // The speeds are metres in a second, as in FX_CreatePhysics
    if (pPhysicInfo->iGroupNumber == 3)
    {
        pModel->vecVel[0] = 12.0f * 1.667f / 0.204f;
        pModel->vecVel[1] = 6.0f * 1.667f / 0.204f;
        pModel->vecVel[2] = 12.0f * 1.667f / 0.204f;
        pModel->iKillFrame = 600;
        pModel->fGravityAdjust = 0.87f;
    }
    else
    {
        pModel->vecVel[0] = 6.0f * 1.667f / 0.204f * 0.9f;
        pModel->vecVel[1] = 4.0f * 1.667f / 0.204f * 0.9f;
        pModel->vecVel[2] = 6.0f * 1.667f / 0.204f * 0.9f;
    }
    pModel->vecVel[0] *= pModel->vecDir[0];
    pModel->vecVel[1] *= pModel->vecDir[1];
    pModel->vecVel[2] *= pModel->vecDir[2];

    pModel->pUserData = pPhysicInfo;
    pModel->bitFlgs.iBitGravityPull = 1;
    pModel->bitFlgs.iBitCollFloor = 1;
    pModel->fnFrameHandler = BreakingObjectFrameCallback;
    pModel->fnFloorCollisionHandler = NULL;
    pModel->fnCollisionHandler = NULL;
    pModel->fnDestroyHandler = BreakingObjectFinishedCallback;

    if (pPhysicInfo->iBitFlgs.bitNoImpactVel)
    {
        pModel->bitFlgs.iBitDestroy = 1;
        pModel->vecVel[0] = 0.0f;
        pModel->vecVel[1] = 0.0f;
        pModel->vecVel[2] = 0.0f;
        pModel->vecRotVel[0] = 0.0f;
        pModel->vecRotVel[1] = 0.0f;
        pModel->vecRotVel[2] = 0.0f;
    }

    if (pPhysicInfo->iStateBits.iRandomRot)
    {
        pModel->vecRotVel[0] = (rand_pete() & 127) * pPhysicInfo->iStateBits.iRandomRot / 16 - 64.0f;
        pModel->vecRotVel[1] = (rand_pete() & 127) * pPhysicInfo->iStateBits.iRandomRot / 16 - 64.0f;
        pModel->vecRotVel[2] = (rand_pete() & 127) * pPhysicInfo->iStateBits.iRandomRot / 16 - 64.0f;
    }

    if (pPhysicInfo->iParticleBits.bitOnBreak)
    {
        TriggerParticleEffect(pPhysicInfo, PHYSIC_PARTICLE_EVENT_BREAKING_OBJECT);
    }
    if (pPhysicInfo->iSoundBits.bitOnBreak)
    {
        TriggerSoundEffect(pPhysicInfo, PHYSIC_SOUND_EVENT_BREAKING_OBJECT);
    }

    return pModel;
}

/*
================
GamePhysic::BreakingObjectFinishedCallback

A part of a group has stopped flying. With the last one the group is broken: parts are shown or hidden as their flags say, and a group with a part
that stays in the way can be hit again
================
*/
void GamePhysic::BreakingObjectFinishedCallback(PHYSICS_MODEL *pPM)
{
    int flag = 0;
    PHYSIC_INFO *pPhysicInfo;

    pPhysicInfo = (PHYSIC_INFO *) pPM->pUserData;

    pPhysicInfo->iStateBits.iBreaking = 2;
    pPhysicInfo->vecAnglesFP[0] = pPM->vecRot[0];
    pPhysicInfo->vecAnglesFP[1] = pPM->vecRot[1];
    pPhysicInfo->vecAnglesFP[2] = pPM->vecRot[2];

    if (pPhysicInfo->pParent)
    {
        PHYSIC_INFO *pChild;

        pChild = pPhysicInfo->pParent->pFirstChild;
        while (pChild && pChild->iStateBits.iBreaking != 1)
        {
            pChild = pChild->pNext;
        }

        if (!pChild)
        {
            pPhysicInfo->pParent->iStateBits.iBreaking = 2;

            pChild = pPhysicInfo->pParent->pFirstChild;
            while (pChild)
            {
                if (pChild->iBitFlgs.bitShowAfterBreak)
                {
                    SetSubsHiddenFlag(pChild->iSubObjectID, ~24);
                }
                else if (pChild->iBitFlgs.bitHideAfterBreak)
                {
                    SetSubsHiddenFlag(pChild->iSubObjectID, 16);
                }

                if (pChild->iBitFlgs.bitColAfterBreak)
                {
                    flag = 1;
                }
                pChild = pChild->pNext;
            }

            if (flag)
            {
                pPhysicInfo->pParent->iStateBits.iBreaking = 0;

                pChild = pPhysicInfo->pParent->pFirstChild;
                while (pChild)
                {
                    pChild->iStateBits.iBreaking = 0;
                    pChild = pChild->pNext;
                }
            }
        }
    }
}

int g_iXPosEdgeList[8] = { 5, 6, 1, 0, 3, 4, 7, 2 };
int g_iXNegEdgeList[8] = { 3, 2, 7, 4, 5, 0, 1, 6 };

/*
================
GamePhysic::BreakingObjectAgainstBreakCollide

Looks whether a flying part is in the box of one of the first parts of its group that things can fall onto, and hands out how high that box is
================
*/
bool GamePhysic::BreakingObjectAgainstBreakCollide(PHYSIC_INFO *pPhysicInfo, float *pfFloorY)
{
    PHYSIC_INFO *pChild;
    PHYSIC_INFO *pParent;
    pxVec4f vecPos;
    bool bCollision;
    float fMin;
    float fMax;

    pParent = pPhysicInfo->pParent;
    pChild = pParent->pFirstChild;

    vecPos[0] = pPhysicInfo->position[0];
    vecPos[1] = pPhysicInfo->position[1];
    vecPos[2] = pPhysicInfo->position[2];

    while (pChild && pChild->iBitFlgs.bitBreakCollide)
    {
        bCollision = true;

        for (int iAxis = 0; iAxis < 3; iAxis++)
        {
            fMin = pChild->Box[0][iAxis] + pChild->position[iAxis];
            fMax = pChild->Box[7][iAxis] + pChild->position[iAxis];

            if (vecPos[iAxis] < fMin || vecPos[iAxis] > fMax)
            {
                bCollision = false;
                break;
            }
        }

        if (bCollision == true)
        {
            *pfFloorY = pChild->Box[0][1] + pChild->position[1];
            return true;
        }
        pChild = pChild->pNext;
    }
    return false;
}

/*
================
GamePhysic::BreakingObjectFrameCallback

Moves a part that has broken off to where its physics model is. A part that reaches the floor bounces, turns over the corner that is lowest and comes
to rest
================
*/
void GamePhysic::BreakingObjectFrameCallback(PHYSICS_MODEL *pPM)
{
    PHYSIC_INFO *pPhysicInfo;
    PHYSIC_INFO *pParent;
    GS_OBJECT_STRUCT tempObj;
    float fLowestY;
    float fFloorY;
    bool bIgnoreFloor = true;

    pPhysicInfo = (PHYSIC_INFO *) pPM->pUserData;
    pParent = pPhysicInfo->pParent;

    // A part that is to fade goes into the list of what fades
    if (pPhysicInfo && pPM->bitFlgs.iFade)
    {
        gpGamePhysic->m_FadeThese[gpGamePhysic->m_NextFade] = pPhysicInfo;
        if (arena_subs_transparency[pPhysicInfo->iSubObjectID] == 0)
        {
            gpGamePhysic->m_FadeValue[gpGamePhysic->m_NextFade] = 126;
        }
        else
        {
            gpGamePhysic->m_FadeValue[gpGamePhysic->m_NextFade] = arena_subs_transparency[pPhysicInfo->iSubObjectID];
        }
        gpGamePhysic->m_NextFade++;
        if (gpGamePhysic->m_NextFade >= 200)
        {
            gpGamePhysic->m_NextFade = 0;
        }
        pPM->bitFlgs.iFade = 0;
    }

    fFloorY = G_Objects[1].floor_height;
    fLowestY = pPM->vecPos[1] + pPhysicInfo->fSphereRad;

    if (fLowestY < fFloorY)
    {
        // Above the floor, but it may land on another part
        if (pParent && pParent->iBitFlgs.bitBreakCollide)
        {
            if (gpGamePhysic->BreakingObjectAgainstBreakCollide(pPhysicInfo, &fFloorY) == true)
            {
                bIgnoreFloor = false;
            }
        }
    }
    else
    {
        bIgnoreFloor = false;
    }

    if (bIgnoreFloor != true)
    {
        if (pPhysicInfo->pParent->iElementNumber > 150)
        {
            pPM->vecVel[0] *= 0.6f;
            pPM->vecVel[1] = -pPM->vecVel[1] * 0.5f;
            pPM->vecVel[2] *= 0.6f;

            if (pPM->vecVel[0] < 2.0f && pPM->vecVel[2] < 2.0f)
            {
                pPM->vecRotVel[0] = 0.0f;
                pPM->vecRotVel[1] = 0.0f;
                pPM->vecRotVel[2] = 0.0f;
                pPM->vecRot[0] = 1024.0f;
                pPM->vecRot[2] = 0.0f;
                pPM->bitFlgs.iBitDestroy = 1;
            }
            pPM->vecPos[1] = fFloorY - 5.0f;
        }
        else if (fLowestY >= fFloorY && pPhysicInfo->iSubObjectID >= 0 && pPhysicInfo->iSubObjectID < numOfArenaSubs)
        {
            pxVec4f worldPos[8];
            int iPointsUnderFloorCount = 0;
            int iLowestYPointID = 0;

            gpGamePhysic->GenerateObjectWorldBoundsXZ(pPhysicInfo, worldPos, pPM->vecPos, pPM->vecRot);

            fLowestY = -1000000.0f;
            for (int iPnt = 0; iPnt < 8; iPnt++)
            {
                worldPos[iPnt][1] -= fFloorY;
                if (worldPos[iPnt][1] > 0.0f)
                {
                    iPointsUnderFloorCount++;
                    if (worldPos[iPnt][1] > fLowestY)
                    {
                        fLowestY = worldPos[iPnt][1];
                        iLowestYPointID = iPnt;
                    }
                    worldPos[iPnt][3] = 1.0f;
                }
                else
                {
                    worldPos[iPnt][3] = 0.0f;
                }
            }

            if (iPointsUnderFloorCount)
            {
                pxVec4f vecCOB;
                pxVec4f vecDif;
                int iXSidePointID;

                vecCOB[0] = pPM->vecPos[0];
                vecCOB[1] = pPM->vecPos[1] - fFloorY;
                vecCOB[2] = pPM->vecPos[2];

                vecDif[0] = vecCOB[0] - worldPos[iLowestYPointID][0];
                vecDif[1] = vecCOB[1] - worldPos[iLowestYPointID][1];
                vecDif[2] = vecCOB[2] - worldPos[iLowestYPointID][2];

                // It goes on turning over that corner, or is turned back
                if (vecDif[2] < 0.0f)
                {
                    if (pPM->vecRotVel[0] < 0.0f)
                    {
                        pPM->vecRotVel[0] *= g_fCollisionReverseAngleReduction;
                    }
                    else
                    {
                        pPM->vecRotVel[0] *= g_fCollisionAngleReduction;
                    }
                    // guess: which of the two lists. Both arms read one here, but the next `if` sets iXSidePointID
                    // in any case, and its arms are the model
                    iXSidePointID = g_iXPosEdgeList[iLowestYPointID];
                }
                else
                {
                    if (pPM->vecRotVel[0] > 0.0f)
                    {
                        pPM->vecRotVel[0] *= g_fCollisionReverseAngleReduction;
                    }
                    else
                    {
                        pPM->vecRotVel[0] *= g_fCollisionAngleReduction;
                    }
                    iXSidePointID = g_iXNegEdgeList[iLowestYPointID];
                }

                if (vecDif[0] > 0.0f)
                {
                    if (pPM->vecRotVel[2] < 0.0f)
                    {
                        pPM->vecRotVel[2] *= g_fCollisionReverseAngleReduction;
                    }
                    else
                    {
                        pPM->vecRotVel[2] *= g_fCollisionAngleReduction;
                    }
                    iXSidePointID = g_iXPosEdgeList[iLowestYPointID];
                }
                else
                {
                    if (pPM->vecRotVel[2] > 0.0f)
                    {
                        pPM->vecRotVel[2] *= g_fCollisionReverseAngleReduction;
                    }
                    else
                    {
                        pPM->vecRotVel[2] *= g_fCollisionAngleReduction;
                    }
                    iXSidePointID = g_iXNegEdgeList[iLowestYPointID];
                }

                if (pPM->vecRotVel[0] > 64.0f)
                {
                    pPM->vecRotVel[0] = 64.0f;
                }
                if (pPM->vecRotVel[0] < -64.0f)
                {
                    pPM->vecRotVel[0] = -64.0f;
                }
                if (pPM->vecRotVel[2] > 64.0f)
                {
                    pPM->vecRotVel[2] = 64.0f;
                }
                if (pPM->vecRotVel[2] < -64.0f)
                {
                    pPM->vecRotVel[2] = -64.0f;
                }

                vecDif[0] = worldPos[iLowestYPointID][0] - worldPos[iXSidePointID][0];
                vecDif[1] = worldPos[iLowestYPointID][1] - worldPos[iXSidePointID][1];
                vecDif[2] = worldPos[iLowestYPointID][2] - worldPos[iXSidePointID][2];

                pPM->vecPos[1] -= fLowestY + 0.01f;

                pPM->vecVel[0] *= 0.4f;
                pPM->vecVel[1] = -pPM->vecVel[1] * g_fCollisionBounce;
                pPM->vecVel[2] *= 0.4f;

                if (iPointsUnderFloorCount != 4)
                {
                    if (pPM->vecVel[0] != 0.0f || pPM->vecVel[2] != 0.0f)
                    {
                        pPM->iActiveFrameCount--;
                    }
                }
            }
        }
    }

    pPM->vecRot[0] += pPM->vecRotVel[0];
    pPM->vecRot[2] += pPM->vecRotVel[2];

    if (pPhysicInfo->iSubObjectID >= 0 && pPhysicInfo->iSubObjectID < numOfArenaSubs)
    {
        if (!pPhysicInfo->pFirstChild)
        {
            if (pPhysicInfo->iStateBits.iLockXAxis)
            {
                pPM->vecPos[0] = pPhysicInfo->vecInitialPosition[0];
                pPM->vecRot[0] = pPhysicInfo->vecInitialAnglesFP[0];
            }
            if (pPhysicInfo->iStateBits.iLockYAxis)
            {
                pPM->vecPos[1] = pPhysicInfo->vecInitialPosition[1];
                pPM->vecRot[1] = pPhysicInfo->vecInitialAnglesFP[1];
            }
            if (pPhysicInfo->iStateBits.iLockZAxis)
            {
                pPM->vecPos[2] = pPhysicInfo->vecInitialPosition[2];
                pPM->vecRot[2] = pPhysicInfo->vecInitialAnglesFP[2];
            }
        }

        tempObj.xr = pPM->vecRot[0];
        tempObj.yr = pPM->vecRot[1];
        tempObj.zr = pPM->vecRot[2];
        tgtSet_Sub_Object_Rotation_World(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);

        tempObj.x = pPM->vecPos[0];
        tempObj.y = pPM->vecPos[1];
        tempObj.z = pPM->vecPos[2];
        tgtSet_Sub_Object_Position(&G_Objects[0], &tempObj, pPhysicInfo->iSubObjectID);
    }

    pPhysicInfo->position[0] = pPM->vecPos[0];
    pPhysicInfo->position[1] = pPM->vecPos[1];
    pPhysicInfo->position[2] = pPM->vecPos[2];

    // A part that stays in the way takes the place of its group
    if (pPhysicInfo->iBitFlgs.bitColAfterBreak)
    {
        pPhysicInfo->pParent->position[0] = pPM->vecPos[0];
        pPhysicInfo->pParent->position[1] = pPM->vecPos[1];
        pPhysicInfo->pParent->position[2] = pPM->vecPos[2];
    }
}

/*
================
PrintNumberWorldPos

Does nothing in this release
================
*/
void PrintNumberWorldPos(float *vecPos, int iValue)
{
}

/*
================
DebugGroup

Does nothing in this release
================
*/
void DebugGroup(PHYSIC_INFO *pPhysicInfo)
{
}
