// newfx_psylocke.cpp -- the effects of Psylocke: the lists of her particles and models, and the task that updates them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
FX_PSYLOCKE_Init

Clears the effects of the player's Psylocke, starts the task that updates them and sets up the lists of particles and models
================
*/
void FX_PSYLOCKE_Init(int iPlayerID, PsylockeFX *pFX)
{
    GameTask *pGameTask;

    memset(pFX, 0, sizeof(PsylockeFX));

    pFX->eEffectMode = (PSYLOCKE_FX) 0;
    pFX->iPlayerID = iPlayerID;

    pGameTask = AddGameTask(FX_PSYLOCKE_GameTaskUpdate);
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
FX_PSYLOCKE_DeInit

Ends the task and gives the models back
================
*/
void FX_PSYLOCKE_DeInit(int iPlayerID, PsylockeFX *pFX)
{
    if (pFX->gametask)
    {
        RemoveGameTask(pFX->gametask);
    }

    FX_DeInitGSObjectContainer(&pFX->objectContainer, pFX->pObjectFX);
}

/*
================
FX_PSYLOCKE_GameTaskUpdate

Counts down the time of the current effect and frees its object at the end, then updates the particles and models. While the
character is hidden they are told to go
================
*/
void FX_PSYLOCKE_GameTaskUpdate(GameTask *pGameTask)
{
    PsylockeFX *pFX;

    pFX = (PsylockeFX *) pGameTask->pUserData;

    if (pFX->iLifeTime)
    {
        pFX->iLifeTime--;
        if (pFX->iLifeTime == 0 && pFX->pGSObject)
        {
            pFX->pGSObject->header.free = 1;
            pFX->pGSObject = NULL;
        }

        if (pFX->iLifeTime == 0)
        {
            pFX->eEffectMode = (PSYLOCKE_FX) 0;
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
FX_PSYLOCKE_ProcessEffectTrigger

Psylocke has no effects of this kind
================
*/
void FX_PSYLOCKE_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, PSYLOCKE_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4)
{
}
