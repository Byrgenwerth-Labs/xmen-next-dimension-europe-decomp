// Chunk_Container.cpp -- the table of an arena's chunks (meshes, instances, splines), made from its model file

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

// The types of chunks that the table keeps data for
static bool gpChunkHoldsDataTbl[ME_CHUNK_MAX] = {
    false,      // ME_CHUNK_ERR
    false,      // ME_CHUNK_HIDDEN
    false,      // ME_CHUNK_HELPER
    true,       // ME_CHUNK_TRI_MESH
    true,       // ME_CHUNK_INSTANCE
    false,      // ME_CHUNK_PHYSIQUE
    true,       // ME_CHUNK_LIGHT
    false,      // ME_CHUNK_CBOX
    false,      // ME_CHUNK_BBOX
    false,      // ME_CHUNK_VBOX
    false,      // ME_CHUNK_BONE
    false,      // ME_CHUNK_SKIN
    false,      // ME_CHUNK_SPHERE
    true,       // ME_CHUNK_CAMERA
    false,      // ME_CHUNK_VARIABLE
    false,      // ME_CHUNK_ASSIGNED_VAR
    false,      // ME_CHUNK_STRIP
    true,       // ME_CHUNK_SPLINE
    false,      // ME_CHUNK_TRANFRAME
    false,      // ME_CHUNK_USERDATA
    false,      // ME_CHUNK_GROUP
    true,       // ME_CHUNK_LIGHT_EXPANDED
    false,      // ME_CHUNK_MATERIAL
    true,       // ME_CHUNK_CAMERA_EXPANDED
    true,       // ME_CHUNK_LIGHT_VOLUME
    false,      // ME_CHUNK_PX_NAME_TABLE
    true,       // ME_CHUNK_HAVOK_RBC
};
ChunkContainer *gpChunkContainer;

/*
================
ChunkContainer::ChunkContainer

Makes this container the game's one, gpChunkContainer. It has no table yet
================
*/
ChunkContainer::ChunkContainer()
{
    gpChunkContainer = this;
    m_pChunkContainer = NULL;
}

/*
================
ChunkContainer::~ChunkContainer

The table isn't freed here
================
*/
ChunkContainer::~ChunkContainer()
{
}

/*
================
ChunkContainer::Initialise

Makes the table for a loaded model file. The meshes, instances and light volumes are the parts of the arena that can be drawn; their number
goes to numOfArenaSubs as well
================
*/
void ChunkContainer::Initialise(MEFile *pMEFile)
{
    int iTotalChunks = 0;

    for (int i = 0; i < ME_CHUNK_MAX; i++)
    {
        if (gpChunkHoldsDataTbl[i] == true)
        {
            iTotalChunks += pMEFile->m_iChunkTypeCount[i];
        }
    }

    m_pMEFile = pMEFile;
    m_iChunkCount = iTotalChunks;

    m_pChunkContainer = (GAME_CHUNK_CONTAINER *) MEMORY_ALLOC(gCurrentAllocType, m_iChunkCount * sizeof(GAME_CHUNK_CONTAINER), 152);

    m_iRenderChunkCount = pMEFile->m_iChunkTypeCount[ME_CHUNK_TRI_MESH] + pMEFile->m_iChunkTypeCount[ME_CHUNK_INSTANCE]
            + pMEFile->m_iChunkTypeCount[ME_CHUNK_LIGHT_VOLUME];

    numOfArenaSubs = m_iRenderChunkCount;

    InitialiseChunks();
}

/*
================
ChunkContainer::InitialiseChunks

Enters every chunk of the file, in its order, so that the index is the chunk's number. A second pass replaces the pointers into the file by the
game's own data, or by NULL for a type that has none
================
*/
void ChunkContainer::InitialiseChunks()
{
    int iChunkID;
    GAME_CHUNK_CONTAINER *pChunk;
    MEChunkDummyData *pFileChunk;

    if (G_Message_Level >= 3)
    {
        printf(" Initializing Chunk Container ..... please wait ...\n");
    }

    pFileChunk = (MEChunkDummyData *) m_pMEFile->ChunkSearchFirst(ME_CHUNK_ERR, NULL);
    iChunkID = 0;

    while (pFileChunk)
    {
        pChunk = &m_pChunkContainer[iChunkID];
        pChunk->iChunkID = iChunkID;
        pChunk->eChunkType = pFileChunk->eChunkType;
        pChunk->pData = pFileChunk;

        pFileChunk = (MEChunkDummyData *) m_pMEFile->ChunkSearchNext();
        iChunkID++;
    }

    m_iChunkCount = iChunkID;

    for (iChunkID = 0; iChunkID < m_iChunkCount; iChunkID++)
    {
        pChunk = &m_pChunkContainer[iChunkID];

        if (gpChunkHoldsDataTbl[pChunk->eChunkType] == true)
        {
            InitialiseChunk(pChunk, (MEChunkDummyData *) pChunk->pData);
        }
        else
        {
            pChunk->pData = NULL;
        }
    }

    if (G_Message_Level >= 3)
    {
        printf("   Arena File contains %d chunks\n", m_iChunkCount);
        printf(" Chunk Container Initialization Complete.\n");
    }
}

/*
================
ChunkContainer::CalcBoundingBox

Finds the smallest and the largest x, y and z of a mesh's vertices. The first call of GetVertex starts with the mesh, the others go on with it
================
*/
void ChunkContainer::CalcBoundingBox(MEChunkDummyData *pFileChunk, float *pfMin, float *pfMax)
{
    int i;
    bool bFlag;
    MELitVertex *pVertex;

    for (i = 0; i < 3; i++)
    {
        pfMin[i] = 320000.0f;
        pfMax[i] = -320000.0f;
    }

    pVertex = (MELitVertex *) m_pMEFile->GetVertex(pFileChunk, &bFlag);

    while (pVertex)
    {
        if (pVertex->pos.x < pfMin[0])
        {
            pfMin[0] = pVertex->pos.x;
        }
        if (pVertex->pos.y < pfMin[1])
        {
            pfMin[1] = pVertex->pos.y;
        }
        if (pVertex->pos.z < pfMin[2])
        {
            pfMin[2] = pVertex->pos.z;
        }
        if (pVertex->pos.x > pfMax[0])
        {
            pfMax[0] = pVertex->pos.x;
        }
        if (pVertex->pos.y > pfMax[1])
        {
            pfMax[1] = pVertex->pos.y;
        }
        if (pVertex->pos.z > pfMax[2])
        {
            pfMax[2] = pVertex->pos.z;
        }
        pVertex = (MELitVertex *) m_pMEFile->GetVertex(&bFlag);
    }
}

/*
================
ChunkContainer::InitialiseChunk

Makes the game's data of one chunk: a mesh with its bounding box, an instance of a mesh, or a spline with a copy of its points behind it.
Lights, cameras and all other types get none
================
*/
void ChunkContainer::InitialiseChunk(GAME_CHUNK_CONTAINER *pGameChunk, MEChunkDummyData *pFileChunk)
{
    int iAllocatedSize = 0;
    MEChunkTriMeshData *pMesh;
    MEChunkInstanceData *pInstance;
    MEChunkCameraData *pCamera;    // never read
    MEChunkLightData *pLight;    // never read
    MEChunkSpline *pSpline;
    void *pAllocatedMemory;
    GAME_CHUNK_MESH *pGameMesh;
    GAME_CHUNK_MESH_INSTANCE *pGameMeshInstance;
    GAME_CHUNK_SPLINE *pGameSpline;

    pAllocatedMemory = NULL;

    switch (pGameChunk->eChunkType)
    {
    case ME_CHUNK_TRI_MESH:
        pMesh = (MEChunkTriMeshData *) pFileChunk;

        iAllocatedSize = sizeof(GAME_CHUNK_MESH);

        pAllocatedMemory = MEMORY_ALLOC(gCurrentAllocType, iAllocatedSize, 301);

        PX_ASSERT(pAllocatedMemory != NULL, 305);

        pGameMesh = (GAME_CHUNK_MESH *) pAllocatedMemory;

        CalcBoundingBox(pFileChunk, pGameMesh->fMin, pGameMesh->fMax);

        pGameMesh->iParentChunkID = GetFileChunkIDFromFileChunkPtr((MEChunkDummyData *) pMesh->pMaxParent);

        pGameMesh->fRadius = pMesh->fRadius;
        pGameMesh->fCenterPos[0] = pMesh->center.x;
        pGameMesh->fCenterPos[1] = pMesh->center.y;
        pGameMesh->fCenterPos[2] = pMesh->center.z;

        memcpy(pGameMesh->pName, pMesh->name, sizeof(pGameMesh->pName));

        break;
    case ME_CHUNK_INSTANCE:
        pInstance = (MEChunkInstanceData *) pFileChunk;

        iAllocatedSize = sizeof(GAME_CHUNK_MESH_INSTANCE);

        pAllocatedMemory = MEMORY_ALLOC(gCurrentAllocType, iAllocatedSize, 341);

        PX_ASSERT(pAllocatedMemory!=NULL, 345);

        pGameMeshInstance = (GAME_CHUNK_MESH_INSTANCE *) pAllocatedMemory;

        pGameMeshInstance->iSubObjectID = pGameChunk->iChunkID;
        pGameMeshInstance->iParentChunkID = GetFileChunkIDFromFileChunkPtr((MEChunkDummyData *) pInstance->pMaxParent);
        pGameMeshInstance->iIParentChunkID = GetFileChunkIDFromFileChunkPtr((MEChunkDummyData *) pInstance->pParent);

        break;
    case ME_CHUNK_LIGHT:
        pLight = (MEChunkLightData *) pFileChunk;

        break;
    case ME_CHUNK_CAMERA:
        pCamera = (MEChunkCameraData *) pFileChunk;

        break;
    case ME_CHUNK_SPLINE:
        {
            MESplinePnt *pFilePnts;
            MESplinePnt *pGamePnts;

            pSpline = (MEChunkSpline *) pFileChunk;

            iAllocatedSize = sizeof(GAME_CHUNK_SPLINE);
            iAllocatedSize += pSpline->iVertexCount * sizeof(MESplinePnt);

            pAllocatedMemory = MEMORY_ALLOC(gCurrentAllocType, iAllocatedSize, 391);

            PX_ASSERT(pAllocatedMemory!=NULL, 395);

            pGameSpline = (GAME_CHUNK_SPLINE *) pAllocatedMemory;
            pAllocatedMemory = (char *) pAllocatedMemory + sizeof(GAME_CHUNK_SPLINE);
            pGameSpline->pPoints = (MESplinePnt *) pAllocatedMemory;

            pGameSpline->iPointCount = pSpline->iVertexCount;
            pGameSpline->iParentChunkID = GetFileChunkIDFromFileChunkPtr((MEChunkDummyData *) pSpline->pParent);
            pGameSpline->iCurrentPointIndex = 0;

            pFilePnts = pSpline->pPoints;
            pGamePnts = pGameSpline->pPoints;

            for (int iPnt = 0; iPnt < pSpline->iVertexCount; iPnt++)
            {
                pGamePnts->x = pFilePnts->x;
                pGamePnts->y = pFilePnts->y;
                pGamePnts->z = pFilePnts->z;
                pGamePnts->bitFlgs = pFilePnts->bitFlgs;

                pGamePnts++;
                pFilePnts++;
            }

            pAllocatedMemory = pGameSpline;
        }

        break;
    default:
        pAllocatedMemory = NULL;
        break;
    }

    pGameChunk->pData = pAllocatedMemory;
}

/*
================
ChunkContainer::GetFileChunkIDFromFileChunkPtr

Counts through the file's chunks up to this one. Returns its number, or -1 when it isn't there
================
*/
int ChunkContainer::GetFileChunkIDFromFileChunkPtr(MEChunkDummyData *pSearchingFileChunk)
{
    int iChunkID;
    MEChunkDummyData *pFileChunk;

    if (!pSearchingFileChunk)
    {
        return -1;
    }

    iChunkID = 0;
    pFileChunk = (MEChunkDummyData *) m_pMEFile->ChunkSearchFirst(ME_CHUNK_ERR, NULL);

    while (pFileChunk)
    {
        if (pFileChunk == pSearchingFileChunk)
        {
            return iChunkID;
        }

        pFileChunk = (MEChunkDummyData *) m_pMEFile->ChunkSearchNext();
        iChunkID++;
    }

    return -1;
}

/*
================
ChunkContainer::GetGameChunkPtrFromChunkID

Returns NULL for a number that the table doesn't have
================
*/
GAME_CHUNK_CONTAINER *ChunkContainer::GetGameChunkPtrFromChunkID(int iChunkID)
{
    if (iChunkID < 0 || iChunkID >= m_iChunkCount)
    {
        return NULL;
    }

    return &m_pChunkContainer[iChunkID];
}

/*
================
ChunkContainer::IsGameChunkPtrASpline

Is the chunk with this number a spline? false for a number that the table doesn't have
================
*/
bool ChunkContainer::IsGameChunkPtrASpline(int iChunkID)
{
    bool bRet = false;
    GAME_CHUNK_CONTAINER *pGameChunk;

    if (iChunkID < 0 || iChunkID >= m_iChunkCount)
    {
        return false;
    }

    pGameChunk = &m_pChunkContainer[iChunkID];

    if (pGameChunk->eChunkType == ME_CHUNK_SPLINE)
    {
        bRet = true;
    }

    return bRet;
}

/*
================
ChunkContainer::GetParentID

Returns the number of the chunk that a mesh, an instance or a spline belongs to. -1 when it has none, and for any other type
================
*/
int ChunkContainer::GetParentID(int iChunkID)
{
    int iParentID = -1;
    GAME_CHUNK_CONTAINER *pGameChunk;

    pGameChunk = GetGameChunkPtrFromChunkID(iChunkID);
    if (!pGameChunk)
    {
        return -1;
    }

    switch (pGameChunk->eChunkType)
    {
    case ME_CHUNK_TRI_MESH:
        {
            GAME_CHUNK_MESH *pChunkData;

            if ((pChunkData = (GAME_CHUNK_MESH *) pGameChunk->pData) != NULL)
            {
                iParentID = pChunkData->iParentChunkID;
            }
        }
        break;
    case ME_CHUNK_INSTANCE:
        {
            GAME_CHUNK_MESH_INSTANCE *pChunkData;

            if ((pChunkData = (GAME_CHUNK_MESH_INSTANCE *) pGameChunk->pData) != NULL)
            {
                iParentID = pChunkData->iParentChunkID;
            }
        }
        break;
    case ME_CHUNK_SPLINE:
        {
            GAME_CHUNK_SPLINE *pChunkData;

            if ((pChunkData = (GAME_CHUNK_SPLINE *) pGameChunk->pData) != NULL)
            {
                iParentID = pChunkData->iParentChunkID;
            }
        }
        break;
    default:
        break;
    }

    return iParentID;
}

/*
================
ChunkContainer::GetParentGameChunkPtr

Meant to return the entry of a chunk's parent, or NULL when it has none
================
*/
GAME_CHUNK_CONTAINER *ChunkContainer::GetParentGameChunkPtr(int iChunkID)
{
    GAME_CHUNK_CONTAINER *pGameChunk = NULL;

    if (GetParentID(iChunkID) != -1)
    {
        // BUG: this is the entry of the chunk itself. The number that GetParentID returned isn't used
        pGameChunk = GetGameChunkPtrFromChunkID(iChunkID);
    }

    return pGameChunk;
}
