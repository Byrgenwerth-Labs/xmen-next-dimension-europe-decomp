// newfx_phoenix.cpp -- the effects of Phoenix: the lists of her particles and models, and what is left of a special move

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
FX_PHOENIX_Init

Clears the effects of the player's Phoenix, starts the task that updates them, and sets up the lists of particles and models
================
*/
void FX_PHOENIX_Init(int iPlayerID, PhoenixFX *pFX)
{
    GameTask *pGameTask;

    memset(pFX, 0, sizeof(PhoenixFX));

    pFX->eEffectMode = (PHOENIX_FX) 0;
    pFX->iPlayerID = iPlayerID;

    pGameTask = AddGameTask(FX_PHOENIX_GameTaskUpdate);
    if (pGameTask)
    {
        pGameTask->pUserData = pFX;
    }
    pFX->gametask = pGameTask;

    FX_InitParticleContainer(&pFX->particleContainer, pFX->pParticleFX, 128, iPlayerID + 2);
    FX_InitGSObjectContainer(&pFX->objectContainer, pFX->pObjectFX, 48);
}

/*
================
FX_PHOENIX_DeInit

Ends the task and gives the models back
================
*/
void FX_PHOENIX_DeInit(int iPlayerID, PhoenixFX *pFX)
{
    if (pFX->gametask)
    {
        RemoveGameTask(pFX->gametask);
    }

    FX_DeInitGSObjectContainer(&pFX->objectContainer, pFX->pObjectFX);
}

/*
================
FX_PHOENIX_GameTaskUpdate

Counts down the time of the current effect and frees its object at the end, then updates the particles and models. While the
character is hidden they are told to go
================
*/
void FX_PHOENIX_GameTaskUpdate(GameTask *pGameTask)
{
    PhoenixFX *pFX;

    pFX = (PhoenixFX *) pGameTask->pUserData;

    if (pFX->iLifeTime)
    {
        pFX->iLifeTime--;
        if (pFX->iLifeTime == 0 && pFX->pGSObject)
        {
            pFX->pGSObject->header.free = 1;
            pFX->pGSObject = NULL;
        }

        switch (pFX->eEffectMode)
        {
        case PHOENIX_FX_L40_SPCL:
            FX_PHOENIX_L40Update(pFX);
            break;

        case PHOENIX_FX_L50_SPCL:
            FX_PHOENIX_L50Update(pFX);
            break;

        case PHOENIX_FX_M00_SUPA:
            FX_PHOENIX_M00Update(pFX);
            break;

        case PHOENIX_FX_M01_SUPA:
            FX_PHOENIX_M01Update(pFX);
            break;
        }

        if (pFX->iLifeTime == 0)
        {
            pFX->eEffectMode = (PHOENIX_FX) 0;
        }
    }

    if (G_Objects[pFX->iPlayerID + 1].hidden_f)
    {
        pFX->particleContainer.iDeathToParticles = 1;
        pFX->objectContainer.iDeathToObjects = 1;
    }
    else
    {
        pFX->particleContainer.iDeathToParticles = 0;
        pFX->objectContainer.iDeathToObjects = 0;
    }

    FX_ParticlesUpdate(&pFX->particleContainer, pFX->iPlayerID);
    FX_GSObjectsUpdate(&pFX->objectContainer, pFX->iPlayerID);
}

/*
================
FX_PHOENIX_L40

Puts a small cosmic sphere on each of two limbs, 13 and 10, for this many frames. Does nothing while another effect is on
================
*/
void FX_PHOENIX_L40(PhoenixFX *pFX, G_Object_Type *pGObj, int iLifeTime, int iAnim)
{
    if (!pFX->eEffectMode)
    {
        pFX->pSupaParticles[0] = FX_AttachParticleToLimb(&pFX->particleContainer, pGObj, 13, iLifeTime, PHOENIX_PARTICLE_COSMIC_SPHERE, 0);
        pFX->pSupaParticles[1] = FX_AttachParticleToLimb(&pFX->particleContainer, pGObj, 10, iLifeTime, PHOENIX_PARTICLE_COSMIC_SPHERE, 0);

        pFX->pSupaParticles[0]->pParGen->generator.m_pfScale[0] = 0.1f;
        pFX->pSupaParticles[0]->pParGen->generator.m_pfScale[1] = 0.1f;
        pFX->pSupaParticles[0]->pParGen->generator.m_pfScale[2] = 0.1f;

        pFX->pSupaParticles[1]->pParGen->generator.m_pfScale[0] = 0.1f;
        pFX->pSupaParticles[1]->pParGen->generator.m_pfScale[1] = 0.1f;
        pFX->pSupaParticles[1]->pParGen->generator.m_pfScale[2] = 0.1f;
    }
}

/*
================
FX_PHOENIX_L40Update
================
*/
void FX_PHOENIX_L40Update(PhoenixFX *pFX)
{
}

/*
================
FX_PHOENIX_L50Update
================
*/
void FX_PHOENIX_L50Update(PhoenixFX *pFX)
{
}

/*
================
FX_PHOENIX_M00Update
================
*/
void FX_PHOENIX_M00Update(PhoenixFX *pFX)
{
}

/*
================
FX_PHOENIX_M01Update
================
*/
void FX_PHOENIX_M01Update(PhoenixFX *pFX)
{
}

/*
================
FX_PHOENIX_ProcessEffectTrigger

Starts the effect that an animation asks for
================
*/
void FX_PHOENIX_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, PHOENIX_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4)
{
    PhoenixFX *pFX;

    pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Phoenix;

    switch (eEffect)
    {
    case PHOENIX_FX_L40_SPCL:
    {
        int iLifeTime = iArg2;    // our name

        FX_PHOENIX_L40(pFX, pGObj, iLifeTime, iAnim);
        break;
    }
    }
}
