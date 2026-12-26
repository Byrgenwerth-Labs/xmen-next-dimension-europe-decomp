// VarLink.cpp -- hands the variables that an arena's model file has to the parts of the game that use them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "../../../Paradox/PxDebug.h"

int gParticleBodge = 0;
VarLink *gpVarLink = NULL;

/*
================
VarLink::VarLink
================
*/
VarLink::VarLink()
{
    gpVarLink = this;
    m_bInitialised = false;
}

/*
================
VarLink::~VarLink
================
*/
VarLink::~VarLink()
{
}

/*
================
VarLink::DistributeVarLists

Hands the arena's variable lists to the physics, the dust, the events, the particles and the walls
================
*/
void VarLink::DistributeVarLists(int object_number)
{
    if (m_bInitialised)
    {
        AllocateArenaSubsMemory();

        if (gpGamePhysic->Physics_Extract_Arena_Physics_Bits(m_pMEFile, (VarList_Physics *) m_pVarLists[PMEVAR_PHYSICS], m_iVarCount[PMEVAR_PHYSICS]))
        {
            gpGamePhysic->Physics_Extract_Arena_Material_Bits(m_pMEFile, (VarList_ObjectMat *) m_pVarLists[PMEVAR_OBJECTMAT],
                    m_iVarCount[PMEVAR_OBJECTMAT]);
            gpGamePhysic->Physics_Extract_Arena_Particle_Bits(m_pMEFile, (VarList_PhysicParticles *) m_pVarLists[PMEVAR_PHYSICPARTICLES],
                    m_iVarCount[PMEVAR_PHYSICPARTICLES]);
            gpGamePhysic->Physics_Extract_Arena_Sound_Bits(m_pMEFile, (VarList_PhysicSounds *) m_pVarLists[PMEVAR_PHYSICSOUNDS],
                    m_iVarCount[PMEVAR_PHYSICSOUNDS]);
            gpGamePhysic->Physics_Extract_Arena_Visible_Bits(m_pMEFile, (VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
            gpGamePhysic->Physics_Extract_Arena_User_Data(m_pMEFile);
            gpGamePhysic->Physics_Final_Arena_Setup();
        }

        gpDustSystem->InitDustSystem((VarList_SurfaceDust *) m_pVarLists[PMEVAR_SURFACEDUST], m_iVarCount[PMEVAR_SURFACEDUST],
                (VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        GameEvents_VariableSetup();

        gParticleBodge = 1;
        ArenaParticles_VariablesSetup((VarList_Particles *) m_pVarLists[PMEVAR_PARTICLES], m_iVarCount[PMEVAR_PARTICLES],
                (VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        gParticleBodge = 0;

        ObjectVisibiltySetup((VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        ObjectVisibiltyGroupSetup((VarList_SeeThruGroup *) m_pVarLists[PMEVAR_SEETHRUGROUP], m_iVarCount[PMEVAR_SEETHRUGROUP]);
        ObjectVisibiltyGroupSetup((VarList_SeeThruGroup *) m_pVarLists[PMEVAR_SEETHRUGROUP2], m_iVarCount[PMEVAR_SEETHRUGROUP2]);
        ObjectVisibiltyGroupSetup((VarList_SeeThruGroup *) m_pVarLists[PMEVAR_SEETHRUGROUP3], m_iVarCount[PMEVAR_SEETHRUGROUP3]);
        ObjectVisibiltyGroupSetup((VarList_SeeThruGroup *) m_pVarLists[PMEVAR_SEETHRUGROUP4], m_iVarCount[PMEVAR_SEETHRUGROUP4]);
        WallCollisionSetup((VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        CeilingSplineSetup((VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        GetInteractionInformation((VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        SetupBackgroundSectionShadows(object_number, (VarList_Physics *) m_pVarLists[PMEVAR_PHYSICS], m_iVarCount[PMEVAR_PHYSICS]);
    }
}

/*
================
VarLink::PreCreateDistributeVarLists

The part of it that is needed before the objects of the arena exist
================
*/
void VarLink::PreCreateDistributeVarLists(int object_number)
{
    if (m_bInitialised)
    {
        SetupBackgroundSectionVariables(m_pMEFile);
        SetupBackgroundSectionVisibility(object_number, (VarList_Visible *) m_pVarLists[PMEVAR_VISIBLE], m_iVarCount[PMEVAR_VISIBLE]);
        SetupBackgroundSectionTexture(object_number, (VarList_Texture *) m_pVarLists[PMEVAR_TEXTURE], m_iVarCount[PMEVAR_TEXTURE]);
    }
}
