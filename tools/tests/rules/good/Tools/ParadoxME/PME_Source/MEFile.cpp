// MEFile.cpp -- reads the chunks of a model file
// Example for tools/rules.c: nothing here breaks a rule. The bodies are made up, only names and types are the game's

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "MEFile.h"

/*
================
MEFile::MEFile
================
*/
MEFile::MEFile() : m_pBH(NULL), m_iChunkCount(0)
{
    m_eError = (ME_ERROR) 0x7FFF;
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
MEFile::GetVertex

Two of one name: this one starts with another chunk
================
*/
void *MEFile::GetVertex(void *pvChunk, bool *pbStripStart, bool bIgnoreStrips)
{
    MEChunkDummyData *pDummy = (MEChunkDummyData *) pvChunk;
    MEChunkTriMeshData *pTriMesh;
    VertexType eSrchVertexType;

    pTriMesh = (MEChunkTriMeshData *) pvChunk;
    eSrchVertexType = GetVertexType();
    if (pDummy == NULL || eSrchVertexType != m_eSrchVertexType) {
        m_eSrchVertexType = eSrchVertexType;
        return pTriMesh;
    }
    return GetVertex(pbStripStart, bIgnoreStrips);
}
