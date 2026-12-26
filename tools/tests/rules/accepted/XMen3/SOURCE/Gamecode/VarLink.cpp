// VarLink.cpp -- examples for tools/rules.c: places that accepted.csv of this folder lists. An entry excuses one place, and where the instructions can decide,
// only while they show it. Each marked line must be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"

#define GONE() do { } while (0)    //! R31

volatile int gParticleBodge = 0;    // volatile: an example    //! R17
VarLink *volatile gpVarLink = NULL;    //! R17 match

/*
================
VarLink::VarLink

These two match with the form, but without it as well
================
*/
VarLink::VarLink()
{
    int spare;    // set and never used    //! R17 match

    if (gParticleBodge) {    //! R17 match
        // nothing under this test in the release
    }
    gpVarLink = this;
    m_bInitialised = false;
    spare = 1;
}

/*
================
VarLink::~VarLink
================
*/
VarLink::~VarLink()
{
    return;
    // never reached
    m_bInitialised = false;    //! R17 match
}

/*
================
VarLink::DistributeVarLists

One entry is for one place: the second one is reported
================
*/
void VarLink::DistributeVarLists(int object_number)
{
    if (0) {    //! R17
        gParticleBodge = 1;
    }
    do {    //! R17
        gParticleBodge = 0;
    } while (0);
    {    //! R17
    }
    object_number;    //! R17
    if (0) {    //! R17 match
        gParticleBodge = 1;
    }
    do {    //! R17 match
        gParticleBodge = 0;
    } while (0);
    {    //! R17 match
    }
    object_number;    //! R17 match
    if (gParticleBodge == 2000) {
        gParticleBodge = 2000;
    }
    {
        volatile int held;    // our name; volatile: an example    //! R17
        held = gParticleBodge;
        gParticleBodge = held;
    }
}

/*
================
VarLink::PreCreateDistributeVarLists

Its listed statement isn't there
================
*/
void VarLink::PreCreateDistributeVarLists(int object_number)    //! R17 match
{
    if (m_bInitialised) {
        SetupBackgroundSectionVariables(m_pMEFile);
        GONE();    //! R17 match
        SetupBackgroundSectionVisibility(object_number, (VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        SetupBackgroundSectionTexture(object_number, (VarList_Texture *) m_pVarLists[PMEVAR_TEXTURE], m_iVarCount[PMEVAR_TEXTURE]);
    }
}
