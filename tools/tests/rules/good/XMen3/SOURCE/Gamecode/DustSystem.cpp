// DustSystem.cpp -- clouds of dust where something lands
// Example for tools/rules.c: nothing here breaks a rule. The bodies are made up, only names and types are the game's

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
DustSystem::FindDustType
================
*/
PMEVar_SurfaceDust DustSystem::FindDustType(int subArena, float *position, float radius)
{
    BoxList *pList;
    PMEVar_SurfaceDust test;

    memset(&test, 0, sizeof(test));
    for (pList = m_pBoxList[subArena]; pList; pList = pList->pNext) {
        if (pList->box.fRadius + radius > position[0]) {
            return pList->box.iSurfDust;
        }
    }
    return test;
}

/*
================
DustSystem::InsertByVolume
================
*/
void DustSystem::InsertByVolume(DustSystem::BoxList **pList, DustSystem::BoxList *pInsert)
{
    DustSystem::BoxList *pListIt = *pList;

    while (pListIt && pListIt->box.fVolume < pInsert->box.fVolume) {
        pListIt = pListIt->pNext;
    }
    pInsert->pNext = pListIt;
    if (!pListIt) {
        *pList = pInsert;
    }
}

/*
================
DustSystem::ComputeVolume
================
*/
float DustSystem::ComputeVolume(pxVec4f *boundingBox)
{
    float width = boundingBox[1][0] - boundingBox[0][0];
    float height = boundingBox[2][1] - boundingBox[0][1];
    float depth = boundingBox[4][2] - boundingBox[0][2];

    return width * height * depth;
}
