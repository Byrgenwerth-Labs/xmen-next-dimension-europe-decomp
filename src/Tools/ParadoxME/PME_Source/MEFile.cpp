// MEFile.cpp -- the files of the ParadoxME tool, with models, cameras, lights and splines. A file is a chain of chunks that point to each other

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "MEFile.h"

#define ME_FILE_ID 'XDOM'                       // our name: "MODX" in the file
#define ME_FILE_ID_2 'PME2'                     // our name: "2EMP" in the file, which also has materials
#define ME_UNUSED 0xCCCCCCCC                    // our name: what the tool's compiler put into memory that got no value
#define ME_CHUNKS_END 0xFDFDFDFD                // our name: and behind the end of allocated memory

/*
================
MEFile::MEFile
================
*/
MEFile::MEFile()
{
    m_bSrchVertex = false;
}

/*
================
MEFile::~MEFile
================
*/
MEFile::~MEFile()
{
}

/*
================
MEFile::FixPointer

A pointer in a file counts from the start of the file. This makes an address out of it, unless it is 0
================
*/
inline void MEFile::FixPointer(void *pElement, void *pBase)
{
    if (*(int *) pElement)
    {
        *(int *) pElement += (int) pBase;
    }
}

/*
================
MEFile::Initialise

Takes a file that was loaded at pBase, and makes addresses out of its pointers. With bDoAssert it stops at errors; m_eError has the reason
================
*/
bool MEFile::Initialise(void *pBase, bool bDoAssert)
{
    MEChunkDummyData *pMDD;

    m_pBH = (MEBinaryHeader_V2 *) pBase;

    m_bDoAssert = bDoAssert;

    m_iBinaryHeaderVersionID = 1;

    if (*(int *) m_pBH->identifier == ME_FILE_ID_2)
    {
        MEChunkMaterial *pMaterialChunk;

        m_iBinaryHeaderVersionID = m_pBH->iBinaryHeaderVersionID;

        FixPointer(&m_pBH->pMaterialChunks, m_pBH);

        pMaterialChunk = m_pBH->pMaterialChunks;

        while (pMaterialChunk)
        {
            InitialiseChunk((MEChunkDummyData *) pMaterialChunk);

            pMaterialChunk = (MEChunkMaterial *) pMaterialChunk->m_Header.pNext;
        }
    }
    else if (*(int *) m_pBH->identifier != ME_FILE_ID)
    {
        m_eError = ME_NOT_MODX_FILE;
        if (m_bDoAssert)
        {
            PX_ASSERT(0, 103);
        }
        return false;
    }

    if (m_pBH->versionID < 3.11f)
    {
        m_eError = ME_OLD_FILE_FORMAT;
        if (m_bDoAssert)
        {
            PX_ASSERT(0, 114);
        }
        return false;
    }

    m_iChunkCount = 0;
    memset(m_iChunkTypeCount, 0, sizeof(m_iChunkTypeCount));

    FixPointer(&m_pBH->pChunkData, m_pBH);
    FixPointer(&m_pBH->pVariable, m_pBH);

    pMDD = (MEChunkDummyData *) m_pBH->pChunkData;

    if ((int) pMDD & 3)
    {
        if (m_bDoAssert)
        {
            PX_ASSERT(0, 157);
        }
        return false;
    }

    while (pMDD)
    {
        if (pMDD->pNext == (void *) ME_CHUNKS_END)
        {
            break;
        }

        if (!InitialiseChunk(pMDD))
        {
            m_eError = ME_CHUNK_INIT_FAILURE;
            if (m_bDoAssert)
            {
                PX_ASSERT(0, 172);
            }
            return false;
        }

        pMDD = (MEChunkDummyData *) pMDD->pNext;
    }

    m_iMaterialIDCached = -1;
    m_iTextureIDCached = -1;

    m_eError = ME_SUCCESS;
    return true;
}

/*
================
MEFile::ChunkSearchFirst

Begins to search for the chunks of a type, or of every type with ME_CHUNK_ERR: at pvChunk, or at the first of the file. Returns the first, or NULL
================
*/
void *MEFile::ChunkSearchFirst(ME_CHUNK_TYPE eChunkType, void *pvChunk)
{
    m_eSearchChunkType = eChunkType;

    if (pvChunk)
    {
        m_pSearchNext = (MEChunkDummyData *) pvChunk;
    }
    else
    {
        m_pSearchNext = (MEChunkDummyData *) m_pBH->pChunkData;
    }

    return ChunkSearchNext();
}

/*
================
MEFile::ChunkSearchNext

Returns the next one, or NULL
================
*/
void *MEFile::ChunkSearchNext()
{
    MEChunkDummyData *pMDD;

    pMDD = m_pSearchNext;

    while (pMDD)
    {
        if (pMDD->eChunkType == m_eSearchChunkType || m_eSearchChunkType == ME_CHUNK_ERR)
        {
            m_pSearchNext = (MEChunkDummyData *) pMDD->pNext;
            return pMDD;
        }
        pMDD = (MEChunkDummyData *) pMDD->pNext;
    }

    return NULL;
}

/*
================
MEFile::InitialiseChunk

Repairs the pointers of a chunk and of the chunks that belong to it, and counts them
================
*/
bool MEFile::InitialiseChunk(MEChunkDummyData *pMDD)
{
    bool bReturn = false;
    static int level;                   // never read

    level++;

    if (!pMDD)
    {
        level--;
        return true;
    }

    FixPointer(&pMDD->pNext, m_pBH);

    switch (pMDD->eChunkType)
    {
    case ME_CHUNK_HAVOK_RBC:
    {
        MEChunkHavokRBC *pChunk = (MEChunkHavokRBC *) pMDD;    // our name

        FixPointer(&pChunk->m_pExtraData, m_pBH);

        bReturn = true;
        break;
    }
    case ME_CHUNK_LIGHT_EXPANDED:
    {
        MEChunkLightDataExpanded *pChunk = (MEChunkLightDataExpanded *) pMDD;    // our name

        if (pChunk->pExtraData == (void *) ME_UNUSED)
        {
            bReturn = true;
        }
        else
        {
            FixPointer(&pChunk->pExtraData, m_pBH);

            bReturn = InitAllNextChunks(pChunk->pExtraData);
        }
        break;
    }
    case ME_CHUNK_TRI_MESH:
        bReturn = InitTriMeshChunk(pMDD);
        break;
    case ME_CHUNK_LIGHT_VOLUME:
        bReturn = InitLightVolumeChunk(pMDD);
        break;
    case ME_CHUNK_INSTANCE:
        bReturn = InitInstanceChunk(pMDD);
        break;
    case ME_CHUNK_PHYSIQUE:
        bReturn = InitPhysiqueChunk(pMDD);
        break;
    case ME_CHUNK_BONE:
        bReturn = InitBoneChunk(pMDD);
        break;
    case ME_CHUNK_SKIN:
        bReturn = InitSkinChunk(pMDD);
        break;
    case ME_CHUNK_CAMERA:
    {
        MEChunkCameraData *pChunk = (MEChunkCameraData *) pMDD;

        FixPointer(&pChunk->pNextFrame, m_pBH);

        m_iChunkCount++;
        m_iChunkTypeCount[pMDD->eChunkType]++;

        // the camera's other frames
        pChunk = (MEChunkCameraData *) pChunk->pNextFrame;

        while (pChunk)
        {
            m_iChunkCount++;
            m_iChunkTypeCount[pMDD->eChunkType]++;

            FixPointer(pChunk, m_pBH);
            FixPointer(&pChunk->pNextFrame, m_pBH);

            pChunk = (MEChunkCameraData *) pChunk->pNextFrame;
        }

    }
    // that was all for a camera, and the others have nothing to repair
    case ME_CHUNK_HIDDEN:
    case ME_CHUNK_HELPER:
    case ME_CHUNK_LIGHT:
    case ME_CHUNK_CBOX:
    case ME_CHUNK_BBOX:
    case ME_CHUNK_VBOX:
    case ME_CHUNK_VARIABLE:
    case ME_CHUNK_TRANFRAME:
    case ME_CHUNK_USERDATA:
    case ME_CHUNK_GROUP:
    case ME_CHUNK_MATERIAL:
    case ME_CHUNK_PX_NAME_TABLE:
        bReturn = true;
        break;
    case ME_CHUNK_CAMERA_EXPANDED:
    {
        MEChunkCameraDataExpanded *pChunk = (MEChunkCameraDataExpanded *) pMDD;

        FixPointer(&pChunk->pNextFrame, m_pBH);
        FixPointer(&pChunk->pExtraData, m_pBH);

        m_iChunkCount++;
        m_iChunkTypeCount[pMDD->eChunkType]++;

        bReturn = InitAllNextChunks(pChunk->pExtraData);

        pChunk = (MEChunkCameraDataExpanded *) pChunk->pNextFrame;

        while (pChunk)
        {
            m_iChunkCount++;
            m_iChunkTypeCount[pMDD->eChunkType]++;

            FixPointer(pChunk, m_pBH);
            FixPointer(&pChunk->pNextFrame, m_pBH);
            FixPointer(&pChunk->pExtraData, m_pBH);

            InitAllNextChunks(pChunk->pExtraData);

            pChunk = (MEChunkCameraDataExpanded *) pChunk->pNextFrame;
        }
        break;
    }
    case ME_CHUNK_STRIP:
        bReturn = InitStripChunk(pMDD);
        break;
    case ME_CHUNK_ASSIGNED_VAR:
        bReturn = InitAssignedVarChunk(pMDD);
        break;
    case ME_CHUNK_SPLINE:
        bReturn = InitSplineChunk(pMDD);
        break;
    case ME_CHUNK_ERR:
        bReturn = false;
        if (m_bDoAssert)
        {
            PX_ASSERT(0, 420);
        }
        break;
    }

    if (bReturn == true)
    {
        m_iChunkCount++;
        m_iChunkTypeCount[pMDD->eChunkType]++;
    }

    level--;
    return bReturn;
}

/*
================
MEFile::InitAllNextChunks

The same for a chain of chunks, until one goes wrong
================
*/
bool MEFile::InitAllNextChunks(void *pvChunk)
{
    bool bRet = true;
    MEChunkDummyData *pdChunk = (MEChunkDummyData *) pvChunk;

    while (pdChunk)
    {
        bRet = InitialiseChunk(pdChunk);

        if (bRet == true)
        {
            pdChunk = (MEChunkDummyData *) pdChunk->pNext;
        }
        else
        {
            pdChunk = NULL;
        }
    }

    return bRet;
}

/*
================
MEFile::InitLightVolumeChunk

The chunk, what belongs to it, and the other frames
================
*/
bool MEFile::InitLightVolumeChunk(void *pvChunk)
{
    bool bRet;
    MEChunkLightVolumeData *pChunk;

    pChunk = (MEChunkLightVolumeData *) pvChunk;

    FixPointer(&pChunk->pExtraData, m_pBH);
    FixPointer(&pChunk->pMaxParent, m_pBH);
    FixPointer(&pChunk->pVertexData, m_pBH);
    FixPointer(&pChunk->pNextFrame, m_pBH);

    bRet = InitAllNextChunks(pChunk->pNextFrame);

    if (m_bDoAssert)
    {
        PX_ASSERT(bRet, 477);
    }

    if (bRet == true)
    {
        bRet = InitAllNextChunks(pChunk->pExtraData);

        if (m_bDoAssert)
        {
            // guess: a place to stop at in the debugger
            if (bRet == false)
            {
                bRet = false;
            }

            PX_ASSERT(bRet, 492);
        }
    }

    return bRet;
}

/*
================
MEFile::InitTriMeshChunk

The chunk, what belongs to it, and the other frames
================
*/
bool MEFile::InitTriMeshChunk(void *pvChunk)
{
    bool bRet;
    MEChunkTriMeshData *pChunk;

    pChunk = (MEChunkTriMeshData *) pvChunk;

    FixPointer(&pChunk->pExtraData, m_pBH);
    FixPointer(&pChunk->pMaxParent, m_pBH);
    FixPointer(&pChunk->pVertexData, m_pBH);
    FixPointer(&pChunk->pNextFrame, m_pBH);

    bRet = InitAllNextChunks(pChunk->pNextFrame);

    if (m_bDoAssert)
    {
        PX_ASSERT(bRet, 517);
    }

    if (bRet == true)
    {
        bRet = InitAllNextChunks(pChunk->pExtraData);

        if (m_bDoAssert)
        {
            // guess: a place to stop at in the debugger
            if (bRet == false)
            {
                bRet = false;
            }

            PX_ASSERT(bRet, 532);
        }
    }

    return bRet;
}

/*
================
MEFile::InitInstanceChunk
================
*/
bool MEFile::InitInstanceChunk(void *pvChunk)
{
    bool bRet;
    MEChunkInstanceData *pChunk;

    pChunk = (MEChunkInstanceData *) pvChunk;

    FixPointer(&pChunk->pParent, m_pBH);
    FixPointer(&pChunk->pExtraData, m_pBH);
    FixPointer(&pChunk->pMaxParent, m_pBH);

    bRet = InitAllNextChunks(pChunk->pExtraData);
    if (m_bDoAssert)
    {
        PX_ASSERT(bRet, 556);
    }

    return bRet;
}

/*
================
MEFile::InitSplineChunk
================
*/
bool MEFile::InitSplineChunk(void *pvChunk)
{
    bool bRet;
    MEChunkSpline *pChunk;

    pChunk = (MEChunkSpline *) pvChunk;

    FixPointer(&pChunk->pExtraData, m_pBH);
    FixPointer(&pChunk->pParent, m_pBH);
    FixPointer(&pChunk->pPoints, m_pBH);

    bRet = InitAllNextChunks(pChunk->pExtraData);
    if (m_bDoAssert)
    {
        PX_ASSERT(bRet, 579);
    }

    return bRet;
}

/*
================
MEFile::InitPhysiqueChunk
================
*/
bool MEFile::InitPhysiqueChunk(void *pvChunk)
{
    MEChunkPhysiqueData *pChunk;

    pChunk = (MEChunkPhysiqueData *) pvChunk;

    FixPointer(&pChunk->pFirstBone, m_pBH);
    FixPointer(&pChunk->pFirstSkin, m_pBH);

    return true;
}

/*
================
MEFile::InitBoneChunk
================
*/
bool MEFile::InitBoneChunk(void *pvChunk)
{
    MEChunkBoneData *pChunk;

    pChunk = (MEChunkBoneData *) pvChunk;

    FixPointer(&pChunk->pParent, m_pBH);
    FixPointer(&pChunk->pExtraData, m_pBH);

    return true;
}

/*
================
MEFile::InitSkinChunk
================
*/
bool MEFile::InitSkinChunk(void *pvChunk)
{
    MEChunkSkinData *pChunk;

    pChunk = (MEChunkSkinData *) pvChunk;

    FixPointer(&pChunk->pParent, m_pBH);
    FixPointer(&pChunk->pExtraData, m_pBH);
    FixPointer(&pChunk->pVertexData, m_pBH);

    return InitAllNextChunks(pChunk->pExtraData);
}

/*
================
MEFile::InitCameraChunk

Nothing calls it
================
*/
bool MEFile::InitCameraChunk(void *pvChunk)
{
    MEChunkCameraData *pChunk;
    bool bRet;

    pChunk = (MEChunkCameraData *) pvChunk;

    FixPointer(&pChunk->pNextFrame, m_pBH);

    bRet = InitialiseChunk((MEChunkDummyData *) pChunk->pNextFrame);

    if (m_bDoAssert)
    {
        PX_ASSERT(bRet, 651);
    }

    return true;
}

/*
================
MEFile::InitStripChunk
================
*/
bool MEFile::InitStripChunk(void *pvChunk)
{
    FixPointer(&((MEChunkStripData *) pvChunk)->pVertexIDs, m_pBH);

    return true;
}

/*
================
MEFile::InitAssignedVarChunk
================
*/
bool MEFile::InitAssignedVarChunk(void *pvChunk)
{
    FixPointer(&((MEChunkAssignedVariable *) pvChunk)->pVariables, m_pBH);

    return true;
}

/*
================
MEFile::GetVertexStripIndex

How many vertices GetVertex has returned
================
*/
int MEFile::GetVertexStripIndex()
{
    return m_iSrchVertexCount;
}

/*
================
MEFile::SetVertexStripIndex

Lets it go on at another one
================
*/
void MEFile::SetVertexStripIndex(int index)
{
    m_iSrchVertexCount = index;
}

/*
================
MEFile::GetVertex

Begins to go through the vertices of a chunk. Returns the first, or NULL if it has none. With bIgnoreStrips they come in the order in which they
are stored, each once, even if the chunk has strips
================
*/
void *MEFile::GetVertex(void *pvChunk, bool *pbStripStart, bool bIgnoreStrips)
{
    MEChunkDummyData *pDummy;
    MEChunkTriMeshData *pTriMesh;
    VertexType eSrchVertexType;

    pDummy = (MEChunkDummyData *) pvChunk;

    m_pSrchVertexBase = NULL;
    m_bSrchVertexIsLightVolume = false;

    switch (pDummy->eChunkType)
    {
    case ME_CHUNK_LIGHT_VOLUME:
        m_pSrchVertexBase = ((MEChunkLightVolumeData *) pDummy)->pVertexData;
        m_iSrchVertexMax = ((MEChunkLightVolumeData *) pDummy)->iVertexCount;
        m_bSrchVertexIsLightVolume = true;

        pDummy = (MEChunkDummyData *) ((MEChunkLightVolumeData *) pDummy)->pExtraData;
        break;
    case ME_CHUNK_TRI_MESH:
        m_pSrchVertexBase = ((MEChunkTriMeshData *) pDummy)->pVertexData;
        m_iSrchVertexMax = ((MEChunkTriMeshData *) pDummy)->iVertexCount;
        eSrchVertexType = ((MEChunkTriMeshData *) pDummy)->eVertexType;

        pDummy = (MEChunkDummyData *) ((MEChunkTriMeshData *) pDummy)->pExtraData;
        break;
    case ME_CHUNK_INSTANCE:
        if (((MEChunkInstanceData *) pDummy)->eParentChunkType == ME_CHUNK_TRI_MESH)
        {
            pTriMesh = (MEChunkTriMeshData *) ((MEChunkInstanceData *) pDummy)->pParent;
            m_pSrchVertexBase = pTriMesh->pVertexData;
            m_iSrchVertexMax = pTriMesh->iVertexCount;
            eSrchVertexType = pTriMesh->eVertexType;
            pDummy = (MEChunkDummyData *) pTriMesh->pExtraData;
        }
        break;
    case ME_CHUNK_SKIN:
        m_pSrchVertexBase = ((MEChunkSkinData *) pDummy)->pVertexData;
        m_iSrchVertexMax = ((MEChunkSkinData *) pDummy)->iVertexCount;
        eSrchVertexType = ((MEChunkSkinData *) pDummy)->eVertexType;
        pDummy = (MEChunkDummyData *) ((MEChunkSkinData *) pDummy)->pExtraData;
        break;
    }

    if (!m_pSrchVertexBase)
    {
        return NULL;
    }

    if (!m_bSrchVertexIsLightVolume)
    {
        switch (eSrchVertexType)
        {
        case LIT_VERTEX:
        case LIT_VERTEX_SHORT:
        case SKINNED_VERTEX:
        case SKINNED_VERTEX_SHORT:
            m_eSrchVertexType = eSrchVertexType;
            break;
        default:
            return NULL;
        }
    }

    // with numbers of vertices that make up strips, those count
    if (m_pBH->bitFlgs.strippedPack && !m_bSrchVertexIsLightVolume)
    {
        m_pSrchVertexStripData = NULL;

        while (pDummy)
        {
            if (pDummy->eChunkType == ME_CHUNK_STRIP)
            {
                m_pSrchVertexStripData = (MEChunkStripData *) pDummy;
                break;
            }
            pDummy = (MEChunkDummyData *) pDummy->pNext;
        }

        if (m_pSrchVertexStripData && !bIgnoreStrips)
        {
            m_iSrchVertexMax = m_pSrchVertexStripData->iVertexCount;
        }
    }

    m_iSrchVertexCount = 0;
    m_bSrchVertex = true;

    return GetVertex(pbStripStart, bIgnoreStrips);
}

/*
================
MEFile::GetVertex

Returns the next vertex, or NULL behind the last. pbStripStart gets true when a new strip begins with it. bIgnoreStrips has to
be the same as in the first call
================
*/
void *MEFile::GetVertex(bool *pbStripStart, bool bIgnoreStrips)
{
    void *pVertex = NULL;
    char *pcVertexBase;
    MELitVertex *pLV;
    MELitVertex_Short *pLVS;
    MESkinnedVertex *pSV;
    MESkinnedVertex_Short *pSVS;
    MEPosVertex *pPV;

    if (pbStripStart)
    {
        *pbStripStart = false;
    }

    if (!m_bSrchVertex)
    {
        return NULL;
    }

    if (m_iSrchVertexCount >= m_iSrchVertexMax)
    {
        return NULL;
    }

    pcVertexBase = (char *) m_pSrchVertexBase;

    if (m_bSrchVertexIsLightVolume == true)
    {
        pPV = (MEPosVertex *) pcVertexBase;
    }
    else
    {
        switch (m_eSrchVertexType)
        {
        case LIT_VERTEX:
            pLV = (MELitVertex *) pcVertexBase;
            break;
        case LIT_VERTEX_SHORT:
            pLVS = (MELitVertex_Short *) pcVertexBase;
            break;
        case SKINNED_VERTEX:
            pSV = (MESkinnedVertex *) pcVertexBase;
            break;
        case SKINNED_VERTEX_SHORT:
            pSVS = (MESkinnedVertex_Short *) pcVertexBase;
            break;
        }
    }

    if (m_bSrchVertexIsLightVolume == true)
    {
        pVertex = &pPV[m_iSrchVertexCount];
    }
    else if (m_pSrchVertexStripData && m_pBH->bitFlgs.strippedPack)
    {
        short *psStripList;
        short sVertexID;

        if (bIgnoreStrips)
        {
            sVertexID = m_iSrchVertexCount;
        }
        else
        {
            psStripList = (short *) m_pSrchVertexStripData->pVertexIDs;
            sVertexID = psStripList[m_iSrchVertexCount];

            if (pbStripStart && sVertexID & 0x8000)
            {
                *pbStripStart = true;
            }
        }

        sVertexID &= 0x7FFF;

        switch (m_eSrchVertexType)
        {
        case LIT_VERTEX:
            pVertex = &pLV[sVertexID];
            break;
        case LIT_VERTEX_SHORT:
            pVertex = &pLVS[sVertexID];
            break;
        case SKINNED_VERTEX:
            pVertex = &pSV[sVertexID];
            break;
        case SKINNED_VERTEX_SHORT:
            pVertex = &pSVS[sVertexID];
            break;
        }
    }
    else if (m_pSrchVertexStripData && m_pBH->bitFlgs.strippedBit)
    {
        switch (m_eSrchVertexType)
        {
        case LIT_VERTEX:
            pVertex = &pLV[m_iSrchVertexCount];
            if (pbStripStart && pLV->bitFlgs & 1)
            {
                *pbStripStart = true;
            }
            break;
        case LIT_VERTEX_SHORT:
            pVertex = &pLVS[m_iSrchVertexCount];
            if (pbStripStart && pLVS->bitFlgs & 1)
            {
                *pbStripStart = true;
            }
            break;
        case SKINNED_VERTEX:
            pVertex = &pSV[m_iSrchVertexCount];
            if (pbStripStart && pSV->bitFlgs & 1)
            {
                *pbStripStart = true;
            }
            break;
        case SKINNED_VERTEX_SHORT:
            pVertex = &pSVS[m_iSrchVertexCount];
            if (pbStripStart && pSVS->bitFlgs & 1)
            {
                *pbStripStart = true;
            }
            break;
        }
    }
    else
    {
        switch (m_eSrchVertexType)
        {
        case LIT_VERTEX:
            pVertex = &pLV[m_iSrchVertexCount];
            break;
        case LIT_VERTEX_SHORT:
            pVertex = &pLVS[m_iSrchVertexCount];
            break;
        case SKINNED_VERTEX:
            pVertex = &pSV[m_iSrchVertexCount];
            break;
        case SKINNED_VERTEX_SHORT:
            pVertex = &pSVS[m_iSrchVertexCount];
            break;
        }
    }

    m_iSrchVertexCount++;

    return pVertex;
}

/*
================
MEFile::GetVertexCount

How many it will return
================
*/
int MEFile::GetVertexCount()
{
    if (!m_bSrchVertex)
    {
        return 0;
    }

    return m_iSrchVertexMax;
}

/*
================
MEFile::GetVertexType

And what kind they are
================
*/
VertexType MEFile::GetVertexType()
{
    if (!m_bSrchVertex)
    {
        return LIT_VERTEX;
    }

    return m_eSrchVertexType;
}

/*
================
MEFile::GetVariable

One of the values that SetVariableStruct took from a chunk
================
*/
unsigned int MEFile::GetVariable(PMEVAR_LABEL eVariable, PMEVariables *pPMEVariables)
{
    // the variables stand in the order of PMEVAR_LABEL
    return ((unsigned int *) &pPMEVariables->iVisible)[eVariable];
}

/*
================
MEFile::GetVariableState

Bits of a value. liPMEVarEncoded has the number of the variable in its upper half and the bits in its lower
================
*/
unsigned int MEFile::GetVariableState(long liPMEVarEncoded, PMEVariables *pPMEVariables)
{
    int iDataID;

    iDataID = liPMEVarEncoded & 0xFFFF;

    return ((unsigned int *) &pPMEVariables->iVisible)[liPMEVarEncoded >> 32] & iDataID;
}

/*
================
MEFile::SetVariableStruct

Takes the variables that the level's author gave to a chunk. Returns how many there are
================
*/
int MEFile::SetVariableStruct(void *pvChunk, PMEVariables *pPMEVariables)
{
    int iCount = 0;
    MEChunkDummyData *pChunk = (MEChunkDummyData *) pvChunk;

    memset(pPMEVariables, 0, sizeof(PMEVariables));

    switch (pChunk->eChunkType)
    {
    case ME_CHUNK_LIGHT_VOLUME:
        pChunk = (MEChunkDummyData *) ((MEChunkLightVolumeData *) pvChunk)->pExtraData;
        break;
    case ME_CHUNK_TRI_MESH:
        pChunk = (MEChunkDummyData *) ((MEChunkTriMeshData *) pvChunk)->pExtraData;
        break;
    case ME_CHUNK_INSTANCE:
        pChunk = (MEChunkDummyData *) ((MEChunkInstanceData *) pvChunk)->pExtraData;
        break;
    case ME_CHUNK_SPLINE:
        pChunk = (MEChunkDummyData *) ((MEChunkSpline *) pvChunk)->pExtraData;
        break;
    case ME_CHUNK_CAMERA_EXPANDED:
        pChunk = (MEChunkDummyData *) ((MEChunkCameraDataExpanded *) pvChunk)->pExtraData;
        break;
    case ME_CHUNK_LIGHT_EXPANDED:
        pChunk = (MEChunkDummyData *) ((MEChunkLightDataExpanded *) pvChunk)->pExtraData;
        if (pChunk == (MEChunkDummyData *) ME_UNUSED)
        {
            pChunk = NULL;
        }
        break;
    case ME_CHUNK_HAVOK_RBC:
        pChunk = (MEChunkDummyData *) ((MEChunkHavokRBC *) pvChunk)->m_pExtraData;
        break;
    default:
        pChunk = NULL;
        break;
    }

    while (pChunk)
    {
        if (pChunk->eChunkType == ME_CHUNK_ASSIGNED_VAR)
        {
            iCount = ExpandVariableData((MEChunkAssignedVariable *) pChunk, pPMEVariables);
            break;
        }
        pChunk = (MEChunkDummyData *) pChunk->pNext;
    }

    return iCount;
}

/*
================
MEFile::ExpandVariableData

A chunk has only the variables that got a value, each with a bit in iUsedVarFlgs. The others become 0
================
*/
int MEFile::ExpandVariableData(MEChunkAssignedVariable *pChunk, PMEVariables *pPMEVariables)
{
    int iBitCounter;
    int iVarCount;
    int *pDestVarData;
    int *pSourceVarData;

    if (pChunk->m_Header.eChunkType != ME_CHUNK_ASSIGNED_VAR)
    {
        return 0;
    }

    iBitCounter = 0;
    iVarCount = 0;

    pSourceVarData = (int *) pChunk->pVariables;
    pDestVarData = (int *) pPMEVariables;

    // the flags are first in the structure, then the variables in the order of the bits
    *pDestVarData++ = pChunk->iUsedVarFlgs;

    do
    {
        if ((pChunk->iUsedVarFlgs >> iBitCounter) & 1)
        {
            *pDestVarData++ = *pSourceVarData++;
            iVarCount++;
        }
        else
        {
            *pDestVarData++ = 0;
        }

        iBitCounter++;
    }
    while (iBitCounter < pChunk->iVariableCount);

    return iVarCount;
}

/*
================
MEFile::GetUserDataCount

How many texts the level's author gave to a chunk
================
*/
int MEFile::GetUserDataCount(MEChunkDummyData *pDummy)
{
    int iUDCount = 0;
    MEChunkDummyData *pDummyExtra = NULL;

    switch (pDummy->eChunkType)
    {
    case ME_CHUNK_LIGHT_VOLUME:
    {
        MEChunkLightVolumeData *pChunk = (MEChunkLightVolumeData *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_TRI_MESH:
    {
        MEChunkTriMeshData *pChunk = (MEChunkTriMeshData *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_INSTANCE:
    {
        MEChunkInstanceData *pChunk = (MEChunkInstanceData *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_LIGHT_EXPANDED:
    {
        MEChunkLightDataExpanded *pChunk = (MEChunkLightDataExpanded *) pDummy;    // our name

        if (pChunk->pExtraData != (void *) ME_UNUSED)
        {
            pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        }
        else
        {
            pDummyExtra = NULL;
        }
        break;
    }
    case ME_CHUNK_SPLINE:
    {
        MEChunkSpline *pChunk = (MEChunkSpline *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_CAMERA_EXPANDED:
    {
        MEChunkCameraDataExpanded *pChunk = (MEChunkCameraDataExpanded *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_HAVOK_RBC:
    {
        MEChunkHavokRBC *pChunk = (MEChunkHavokRBC *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->m_pExtraData;
        break;
    }
    }

    while (pDummyExtra)
    {
        if (pDummyExtra->eChunkType == ME_CHUNK_USERDATA)
        {
            iUDCount++;
        }
        pDummyExtra = (MEChunkDummyData *) pDummyExtra->pNext;
    }

    return iUDCount;
}

/*
================
MEFile::GetUserDataString

Returns such a text: number iUserDataID of the chunk, but only if it belongs to the name pVarString. Else NULL
================
*/
char *MEFile::GetUserDataString(char *pVarString, MEChunkDummyData *pDummy, int iUserDataID)
{
    MEChunkDummyData *pDummyExtra = NULL;
    char pSearchStr[32];
    int iUDCount;

    switch (pDummy->eChunkType)
    {
    case ME_CHUNK_LIGHT_VOLUME:
    {
        MEChunkLightVolumeData *pChunk = (MEChunkLightVolumeData *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_TRI_MESH:
    {
        MEChunkTriMeshData *pChunk = (MEChunkTriMeshData *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_INSTANCE:
    {
        MEChunkInstanceData *pChunk = (MEChunkInstanceData *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_LIGHT_EXPANDED:
    {
        MEChunkLightDataExpanded *pChunk = (MEChunkLightDataExpanded *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_SPLINE:
    {
        MEChunkSpline *pChunk = (MEChunkSpline *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_CAMERA_EXPANDED:
    {
        MEChunkCameraDataExpanded *pChunk = (MEChunkCameraDataExpanded *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->pExtraData;
        break;
    }
    case ME_CHUNK_HAVOK_RBC:
    {
        MEChunkHavokRBC *pChunk = (MEChunkHavokRBC *) pDummy;    // our name

        pDummyExtra = (MEChunkDummyData *) pChunk->m_pExtraData;
        break;
    }
    }

    iUDCount = 0;

    strcpy(pSearchStr, pVarString);

    while (pDummyExtra)
    {
        if (pDummyExtra->eChunkType == ME_CHUNK_USERDATA)
        {
            if (iUserDataID == iUDCount)
            {
                if (strcmp(pSearchStr, ((MEChunkUserData *) pDummyExtra)->varName) == 0)
                {
                    return ((MEChunkUserData *) pDummyExtra)->varData;
                }
            }
            iUDCount++;
        }
        pDummyExtra = (MEChunkDummyData *) pDummyExtra->pNext;
    }

    return NULL;
}

/*
================
MEFile::GetUserDataFromChunk

Returns the text of a chunk that belongs to a name, or NULL
================
*/
char *MEFile::GetUserDataFromChunk(char *pVarName, MEChunkDummyData *pDummy)
{
    int iUD;
    int iUserDataTotal;
    char *pVarData;

    iUserDataTotal = GetUserDataCount(pDummy);

    for (iUD = 0; iUD < iUserDataTotal; iUD++)
    {
        pVarData = GetUserDataString(pVarName, pDummy, iUD);

        if (pVarData)
        {
            return pVarData;
        }
    }

    return NULL;
}

/*
================
MEFile::PullUserData

Goes through all texts of the file, and calls pFunction for each whose name is in the table pUVT. An empty name ends the table
================
*/
void MEFile::PullUserData(ME_USERDATA_VAR_TABLE *pUVT, void (*pFunction)(_ME_USERDATA_VAR_TABLE *, MEChunkDummyData *, char *))
{
    int iUD;
    int iUserDataTotal;
    char *pVarData;
    MEChunkDummyData *pDummy;

    pDummy = (MEChunkDummyData *) m_pBH->pChunkData;

    while (pDummy)
    {
        iUserDataTotal = GetUserDataCount(pDummy);

        for (iUD = 0; iUD < iUserDataTotal; iUD++)
        {
            int iUVTCount = 0;

            while (strlen(pUVT[iUVTCount].varName))
            {
                pVarData = GetUserDataString(pUVT[iUVTCount].varName, pDummy, iUD);

                if (pVarData)
                {
                    pFunction(&pUVT[iUVTCount], pDummy, pVarData);
                    break;
                }

                iUVTCount++;
            }
        }

        pDummy = (MEChunkDummyData *) pDummy->pNext;
    }
}

/*
================
MEFile::GetChunkIDFromChunkPtr

The number of a chunk in the file. 0 also if it isn't there
================
*/
int MEFile::GetChunkIDFromChunkPtr(MEChunkDummyData *pSearchChunk)
{
    int iChunkID = 0;
    MEChunkDummyData *pChunk;

    pChunk = (MEChunkDummyData *) ChunkSearchFirst(ME_CHUNK_ERR, NULL);

    while (pChunk)
    {
        if (pChunk == pSearchChunk)
        {
            return iChunkID;
        }

        pChunk = (MEChunkDummyData *) pChunk->pNext;
        iChunkID++;
    }

    return 0;
}

/*
================
MEFile::GetChunkPtrFromChunkID

The chunk with this number, or NULL. It goes on where the last search ended
================
*/
void *MEFile::GetChunkPtrFromChunkID(int ID)
{
    // BUG: all files share these two, so after a search in another file it goes on in that one
    static MEChunkDummyData *pChunk = NULL;
    static int iCurrentChunkID = 0;

    if (ID < iCurrentChunkID || !pChunk)
    {
        iCurrentChunkID = 0;
        pChunk = (MEChunkDummyData *) ChunkSearchFirst(ME_CHUNK_ERR, NULL);
    }

    while (pChunk)
    {
        if (ID == iCurrentChunkID)
        {
            return pChunk;
        }

        iCurrentChunkID++;

        pChunk = (MEChunkDummyData *) pChunk->pNext;
    }

    return NULL;
}

/*
================
MEFile::GetTextureIDFromMaterialID

The texture of a material. A file without materials has the textures' numbers instead
================
*/
int MEFile::GetTextureIDFromMaterialID(int iMaterialID)
{
    int iTextureID;
    int iMat;
    MEChunkMaterial *pMaterialChunk;

    if (m_iBinaryHeaderVersionID == 1)
    {
        return iMaterialID;
    }

    if (iMaterialID == m_iMaterialIDCached)
    {
        return m_iTextureIDCached;
    }

    pMaterialChunk = m_pBH->pMaterialChunks;

    iMat = iMaterialID;

    while (pMaterialChunk && iMaterialID)
    {
        pMaterialChunk = (MEChunkMaterial *) pMaterialChunk->m_Header.pNext;
        iMaterialID--;
    }

    iTextureID = 0;
    if (pMaterialChunk)
    {
        iTextureID = pMaterialChunk->iTextureID;
    }

    m_iMaterialIDCached = iMat;
    m_iTextureIDCached = iTextureID;

    return iTextureID;
}
