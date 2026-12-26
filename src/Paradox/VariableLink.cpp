// VariableLink.cpp -- finds the variables that the artists gave to the objects of a model file, and makes a list for each kind

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "PxDebug.h"
#include "VariableLink.h"

int g_iVarListStructureSizes[38] = {
    12, 12, 12, 12, 0, 0, 12, 0, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 0, 12, 12, 12
};

/*
================
VariableLink::VariableLink
================
*/
VariableLink::VariableLink()
{
    m_bInitialised = false;
}

/*
================
VariableLink::~VariableLink
================
*/
VariableLink::~VariableLink()
{
}

/*
================
VariableLink::New_Initialise

Makes the lists of a model file
================
*/
void VariableLink::New_Initialise(MEFile *pMEFile)
{
    m_pMEFile = pMEFile;

    for (int i = 0; i < PMEVAR_TOTAL; i++)
    {
        m_iVarCount[i] = 0;
    }

    CountVariables();
    New_BuildVarLists();
    m_bInitialised = true;
}

/*
================
VariableLink::RenderedChunk

Whether a chunk is drawn: a mesh, or an instance of one
================
*/
bool VariableLink::RenderedChunk(void *pvChunk)
{
    bool bPull;

    switch (((MEChunkDummyData *) pvChunk)->eChunkType)
    {
    case ME_CHUNK_TRI_MESH:
        bPull = true;
        break;
    case ME_CHUNK_INSTANCE:
        bPull = ((MEChunkInstanceData *) pvChunk)->eParentChunkType == ME_CHUNK_TRI_MESH;
        break;
    default:
        bPull = false;
        break;
    }

    return bPull;
}

/*
================
VariableLink::CountVariables

Counts the chunks that have each kind of variable
================
*/
bool VariableLink::CountVariables()
{
    PMEVariables pmeVar;
    void *pvChunk;

    pvChunk = m_pMEFile->ChunkSearchFirst(ME_CHUNK_ERR, NULL);

    while (pvChunk)
    {
        memset(&pmeVar, 0, sizeof(pmeVar));
        m_pMEFile->SetVariableStruct(pvChunk, &pmeVar);

        for (int i = 0; i < PMEVAR_TOTAL; i++)
        {
            if (pmeVar.iUsedFlgs & (1 << i))
            {
                m_iVarCount[i]++;
            }
        }

        pvChunk = m_pMEFile->ChunkSearchNext();
    }

    return true;
}

/*
================
VariableLink::New_BuildVarLists

Gets the memory of the lists and fills them. An entry has the number of the chunk in the file, its number among the drawn ones or -1, and the variable
================
*/
void VariableLink::New_BuildVarLists()
{
    int iVar;
    int iBit;
    int iRenderedObjectIndex;
    int iChunkIndex;
    PMEVariables pmeVar;
    void *pvChunk;

    for (iVar = 0; iVar < PMEVAR_TOTAL; iVar++)
    {
        if (m_iVarCount[iVar] && g_iVarListStructureSizes[iVar])
        {
            m_pVarLists[iVar] = MEMORY_ALLOC(gCurrentAllocType, g_iVarListStructureSizes[iVar] * m_iVarCount[iVar], 317);
        }
        else
        {
            m_pVarLists[iVar] = NULL;
        }
    }

    for (iVar = 0; iVar < PMEVAR_TOTAL; iVar++)
    {
        VarList_Dummy *pVarList;

        iBit = 1 << iVar;

        if (!m_pVarLists[iVar])
        {
            continue;
        }

        pVarList = (VarList_Dummy *) m_pVarLists[iVar];
        iRenderedObjectIndex = 0;

        pvChunk = m_pMEFile->ChunkSearchFirst(ME_CHUNK_ERR, NULL);
        iChunkIndex = 0;

        while (pvChunk)
        {
            m_pMEFile->SetVariableStruct(pvChunk, &pmeVar);

            if (!pvChunk)
            {
                printf(" WARNING : VarLink Function 'SetVariableStruct' has a potential memory leak problem !!!");
                break;
            }

            if (pmeVar.iUsedFlgs & iBit)
            {
                int *pVariables = (int *) &pmeVar;    // our name; the variables stand behind the flags, in the order of PMEVAR_LABEL

                pVarList->iRenderedObjectIndex = -1;
                pVarList->iChunkIndex = iChunkIndex;
                pVarList->iVariable = pVariables[iVar + 1];
            }

            iChunkIndex++;

            if (RenderedChunk(pvChunk))
            {
                if (pmeVar.iUsedFlgs & iBit)
                {
                    pVarList->iRenderedObjectIndex = iRenderedObjectIndex;
                }
                iRenderedObjectIndex++;
            }

            if (pmeVar.iUsedFlgs & iBit)
            {
                pVarList++;
            }

            pvChunk = m_pMEFile->ChunkSearchNext();
        }
    }
}

