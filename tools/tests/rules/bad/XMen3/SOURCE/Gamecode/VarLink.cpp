// VarLink.cpp -- examples for tools/rules.c: planted violations in what C++ adds. Each marked line must be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"

const int gParticleBodge = 0;    //! R20

template <typename T> T First(T *p)    //! R22
{
    return *p;
}

using namespace std;    //! R22

VarLink::VarLink() : VariableLink()    //! R33, R35
{
    gpVarLink = this;
    this->m_bInitialised = false;    //! R35
}

/*
================
VarLink::VarLink
================
*/
VarLink::VarLink(const VarLink &other)    //! R17 match
{
    gpVarLink = this;
}

/*
================
VarLink::DistributeVarLists

0x00188C28 is an address of the original, and this example is of 2026-12-25    //! R21
================
*/
void VarLink::DistributeVarLists(int iObject)    //! R25
{
    VarLink::VarLink();
    delete gpVarLink;
}

/*
================
VarLink::PreCreateDistributeVarLists
================
*/
void VarLink::PreCreateDistributeVarLists(const int object_number)    //! R20
{
    class VarLink *pLink = gpVarLink;    //! R7, R35

    pLink->m_iVarCount[0] = object_number;
}

/*
================
VarLink::ReleaseEverything
================
*/
void VarLink::ReleaseEverything(void)    //! R7, R35
{
    m_pMEFile = NULL;
}
