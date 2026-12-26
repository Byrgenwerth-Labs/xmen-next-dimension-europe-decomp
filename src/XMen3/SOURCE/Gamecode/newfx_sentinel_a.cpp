// newfx_sentinel_a.cpp -- the effects of Sentinel A: the lists of its particles and models, and the task that updates them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

/*
================
func_001CB7B8

Keeps the cracked glass over the whole screen as long as the effect lasts, and frees its object when the time is over or in the
introduction
================
*/
void func_001CB7B8(Sentinel_aFX *pFX)
{
    if (pFX->iLifeTime == 0 || intro_f)
    {
        if (pFX->pGSObject)
        {
            pFX->pGSObject->header.free = 1;
        }
    }
    else
    {
        pFX->pGSObject->x_scn = 0.0f;
        pFX->pGSObject->y_scn = 0.0f;
        pFX->pGSObject->xs = 2.5f;
        pFX->pGSObject->ys = 2.0f;
    }
}

/*
================
func_001CB818

Shows cracked glass over the whole screen for iLifeTime frames, as Toad's effect does. Does nothing while another effect is on.
Each player has one object for such pictures, gpLenseCrackObject; it is made the first time and only hidden afterwards
================
*/
void func_001CB818(Sentinel_aFX *pFX, G_Object_Type *pGObj, int iAnim, int iLifeTime)
{
    if (!pFX->eEffectMode)
    {
        pFX->eEffectMode = SENTINEL_A_FX_BLAR;
        pFX->pGSObject = NULL;
        pFX->iLifeTime = iLifeTime;
        pFX->iLifeTimeStart = iLifeTime;

        if (!gpLenseCrackObject[pGObj->object_number - 1])
        {
            pFX->pGSObject = GetAvailableObject();
            if (!pFX->pGSObject)
            {
                return;
            }

            if (!func_001CBAB0(pFX->pGSObject, TIMER_SPRITE))
            {
                return;
            }

            gpLenseCrackObject[pGObj->object_number - 1] = pFX->pGSObject;
        }
        else
        {
            pFX->pGSObject = gpLenseCrackObject[pGObj->object_number - 1];
            pFX->pGSObject->hidden_f = 0;
        }

        pFX->pGSObject->x_scn = 0.0f;
        pFX->pGSObject->y_scn = 0.0f;
        pFX->pGSObject->xs = 2.5f;
        pFX->pGSObject->ys = 2.0f;

        pFX->eEffectMode = SENTINEL_A_FX_BLAR;

        pFX->pGSObject->sort_adjust = 0;
    }
}

/*
================
FX_SENTINEL_A_Init

Clears the effects of the player's Sentinel A, starts the task that updates them and sets up the lists of particles and models
================
*/
void FX_SENTINEL_A_Init(int iPlayerID, Sentinel_aFX *pFX)
{
    GameTask *pGameTask;

    memset(pFX, 0, sizeof(Sentinel_aFX));

    pFX->eEffectMode = (SENTINEL_A_FX) 0;
    pFX->iPlayerID = iPlayerID;

    pGameTask = AddGameTask(FX_SENTINEL_A_GameTaskUpdate);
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
FX_SENTINEL_A_DeInit

Ends the task and gives the models back
================
*/
void FX_SENTINEL_A_DeInit(int iPlayerID, Sentinel_aFX *pFX)
{
    if (pFX->gametask)
    {
        RemoveGameTask(pFX->gametask);
    }

    FX_DeInitGSObjectContainer(&pFX->objectContainer, pFX->pObjectFX);
}

/*
================
FX_SENTINEL_A_GameTaskUpdate

Counts down the time of the current effect and puts its object away at the end, then updates the particles and models. While the
character is hidden they are told to go
================
*/
void FX_SENTINEL_A_GameTaskUpdate(GameTask *pGameTask)
{
    Sentinel_aFX *pFX;

    pFX = (Sentinel_aFX *) pGameTask->pUserData;

    if (pFX->iLifeTime)
    {
        pFX->iLifeTime--;
        if (pFX->iLifeTime == 0 && pFX->pGSObject)
        {
            if (pFX->eEffectMode == SENTINEL_A_FX_BLAR)
            {
                pFX->pGSObject->hidden_f = 1;
            }
            else
            {
                pFX->pGSObject->header.free = 1;
            }
            pFX->pGSObject = NULL;
        }

        switch (pFX->eEffectMode)
        {
        case SENTINEL_A_FX_BLAR:
            func_001CB7B8(pFX);
            break;
        }

        if (pFX->iLifeTime == 0)
        {
            pFX->eEffectMode = (SENTINEL_A_FX) 0;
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
func_001CBAB0

Gives an object the picture of the cracked glass, 256 pixels wide and high, as this sprite. Returns 0 when the sprite can't be loaded
================
*/
int func_001CBAB0(GS_Object_Type *sobject_p, MASTER_ENUM sprite)
{
    spriteinfo_t spriteInfo;
    spriteinfo_t *ptr;

    memset(&spriteInfo, 0, sizeof(spriteInfo));

    sobject_p->nTex = tgtGetTextureHandle(FILE_EFFECTS_TOAD_ZZTOADGLASS001_P2N);

    spriteInfo.type = 0;
    tgtLoadModel(&spriteInfo, sprite, NULL);

    ptr = (spriteinfo_t *) tgtGetAssociation(sprite, 0);
    if (!ptr)
    {
        return 0;
    }

    tgtAssociateObjectModel((tgt_Object_Type *) sobject_p, sobject_p->object_number, sprite);

    ptr->pfSTs[0][0] = 0.0f;
    ptr->pfSTs[0][1] = 0.0f;

    ptr->pfSTs[1][0] = 0.0f;
    ptr->pfSTs[1][1] = 1.0f;

    ptr->pfSTs[2][0] = 1.0f;
    ptr->pfSTs[2][1] = 0.0f;

    ptr->pfSTs[3][0] = 1.0f;
    ptr->pfSTs[3][1] = 1.0f;

    ptr->flags = 1;

    ptr->width = 256;
    ptr->height = 256;

    sobject_p->spr_info = ptr;

    return 1;
}

/*
================
FX_SENTINEL_A_ProcessEffectTrigger

Starts the effect that an animation asks for: the cracked glass, for iArg1 frames
================
*/
void FX_SENTINEL_A_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, SENTINEL_A_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4)
{
    Sentinel_aFX *pFX;    // our name

    pFX = &g_CharacterFX[pGObj->object_number - 1].charFX.Sentinel_a;

    switch (eEffect)
    {
    case SENTINEL_A_FX_BLAR:
        func_001CB818(pFX, pGObj, iAnim, iArg1);
        break;
    }
}
