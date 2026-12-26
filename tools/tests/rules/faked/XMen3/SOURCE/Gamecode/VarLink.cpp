// VarLink.cpp -- examples for tools/rules.c: tests with nothing under them that an optimised file doesn't show. Each marked line must be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"

int gParticleBodge = 0;
VarLink *gpVarLink = NULL;

/*
================
VarLink::VarLink

The function matches, but the test leaves nothing, and a comment is no proof
================
*/
VarLink::VarLink()
{
    if (gParticleBodge) {    //! R17 match
        // nothing under this test in the release
    }
    gpVarLink = this;
    m_bInitialised = false;
    if (gpVarLink) {
        m_bInitialised = false;
    } else {    //! R17 match
        // nothing under this test in the release
    }
}

/*
================
VarLink::~VarLink
================
*/
VarLink::~VarLink()
{
    return;
    gpVarLink = NULL;    //! R17 match
}

/*
================
VarLink::PreCreateDistributeVarLists

With the wrong comment, and with none
================
*/
void VarLink::PreCreateDistributeVarLists(int object_number)
{
    if (m_bInitialised) {
        SetupBackgroundSectionVariables(m_pMEFile);
        SetupBackgroundSectionVisibility(object_number, (VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        SetupBackgroundSectionTexture(object_number, (VarList_Texture *) m_pVarLists[PMEVAR_TEXTURE], m_iVarCount[PMEVAR_TEXTURE]);
        if (object_number == 3) {    //! R17 match
            // a message stood here
        }
        if (object_number == 4) {
            ;    //! R17 match
        }
    } else {    //! R17 match
    }
}
