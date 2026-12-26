// MEFile.cpp -- reads the chunks of a model file
// Example for tools/rules.c: which of two functions of one name is it? Each marked line must be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"

/*
================
MEFile::GetVertex
================
*/
void *MEFile::GetVertex(bool *pbStripStart, bool bIgnoreStrips)    //! R7
{
    if (!m_bSrchVertex || GetChunkTypeCount(ME_CHUNK_TRI_MESH) == 0) {
        return NULL;
    }
    switch (m_eSearchChunkType) {
    case ME_CHUNK_TRI_MESH:
        *pbStripStart = true;
        break;
    default:
        *pbStripStart = false;
    }
    return (char *) m_pSrchVertexBase + m_iSrchVertexCount * 16;
}

/*
================
MEFile::GetVertex
================
*/
void *MEFile::GetVertex(void *pvChunk, int *pbStripStart, bool bIgnoreStrips)    //! R25, R15
{
    MEChunkDummyData *pDummy = (MEChunkDummyData *) pvChunk;
    MEChunkTriMeshData *pTriMesh = (MEChunkTriMeshData *) pvChunk;
    VertexType eSrchVertexType = GetVertexType();

    m_eSrchVertexType = eSrchVertexType;
    return pDummy == NULL ? NULL : pTriMesh;
}
