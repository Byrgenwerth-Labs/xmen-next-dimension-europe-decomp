// readpairs.cpp -- reads a text of pairs, a name in quotes and a number between < and >, into a table

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
ReadPair_Count_Value_Pairs

Counts the pairs of a text by its quotation marks, two for each name. nSize isn't used: the text has to end with a zero
================
*/
int ReadPair_Count_Value_Pairs(char *pszTextBlock, int nSize)
{
    char *pszPos;
    int nNum;

    nNum = 0;
    pszPos = strchr(pszTextBlock, '"');

    while (pszPos)
    {
        nNum++;
        pszPos = strchr(pszPos + 1, '"');
    }
    return nNum / 2;
}

/*
================
ReadPair_Parse_Value_Block

Makes a table of the pairs "name" <number> in a text. A number with a point goes to fValue, one without to iValue, and names are cut to 15 letters.
The table ends with the name EOV. nPairSize gets its size in bytes, and the caller owns the memory. Returns NULL for an empty or broken text
================
*/
valuepair_t *ReadPair_Parse_Value_Block(char *pszTextBlock, int nSize, int *nPairSize)
{
    int nIndex;
    int nSpan;
    int nEndPtr;
    int nPairBytes;
    char *pszPos;
    char *pszEnd;
    char *pszValPos;
    char *pszValEnd;
    valuepair_t *pValueChunk;
    char pszBuffer[32];

    if (!pszTextBlock)
    {
        return NULL;
    }
    if (nSize == 0)
    {
        return NULL;
    }
    pszPos = pszTextBlock;

    nSpan = ReadPair_Count_Value_Pairs(pszPos, nSize);
    nPairBytes = (nSpan + 1) * sizeof(valuepair_t);     // one more for the end

    pValueChunk = (valuepair_t *) MEMORY_ALLOC(gCurrentAllocType, nPairBytes, 56);
    memset(pValueChunk, 0, nPairBytes);
    *nPairSize = nPairBytes;

    pszPos = strchr(pszPos, '"');
    if (!pszPos)
    {
        return NULL;
    }

    nEndPtr = (int) pszTextBlock + nSize;
    nIndex = 0;
    while ((int) pszPos < nEndPtr)
    {
        pszPos++;
        pszEnd = strchr(pszPos, '"');
        if (!pszEnd)
        {
            return NULL;
        }

        nSpan = pszEnd - pszPos;
        if (nSpan > 15)
        {
            nSpan = 15;
        }
        pValueChunk[nIndex].bUseInt = false;
        pValueChunk[nIndex].iValue = 0;
        strncpy(pValueChunk[nIndex].pszKey, pszPos, nSpan);

        pszValPos = strchr(pszPos, '<');
        pszValEnd = strchr(pszPos, '>');
        if (!pszValEnd)
        {
            return NULL;
        }

        pszValPos++;
        nSpan = pszValEnd - pszValPos;
        strncpy(pszBuffer, pszValPos, nSpan);
        pszBuffer[nSpan] = 0;

        if (!strrchr(pszBuffer, '.'))
        {
            pValueChunk[nIndex].bUseInt = true;
            pValueChunk[nIndex].iValue = atoi(pszBuffer);
        }
        else
        {
            pValueChunk[nIndex].bUseInt = false;
            pValueChunk[nIndex].fValue = atof(pszBuffer);
        }

        nIndex++;
        pszPos = strchr(pszValEnd, '"');
        if (!pszPos)
        {
            break;
        }
    }

    strcpy(pValueChunk[nIndex].pszKey, "EOV");
    pValueChunk[nIndex].fValue = 0.0f;
    return pValueChunk;
}

/*
================
ReadPair_Write_Value_Block

Writes nothing in the release, and says that it did
================
*/
bool ReadPair_Write_Value_Block(valuepair_t *pBlock, char *pszFilename)
{
    return true;
}
