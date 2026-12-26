// newfx_gambit.cpp -- the effects of Gambit: the lists of his particles and models, and the super move in which the opponent picks a card

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

pxVec4i vecPinkFlash = { 255, 100, 100, 255 };

// for a card that Gambit throws; nothing uses them any more
pxVec4i vecBlackFlash = { 0 };
float g_fGamCardVelocityMPS = 13.0f;
int g_iGamCardParticleTrailID = 9;
int g_iGamCardParticleHitFloorID = 4;
int g_iGamCardParticleHitCharID = 10;
GENERATOR_DEF_t *g_pGamCardGenerator = NULL;

_GS1 g_Gam_Sup1[2];

/*
================
FXGambit_Level4Super
================
*/
void FXGambit_Level4Super(G_Object_Type *pObject)
{
}

/*
================
FXGambit_ProcessDefault

Starts what goes with the animation that Gambit plays. Only his fourth super move has a function, and that is empty
================
*/
void FXGambit_ProcessDefault(GS_Object_Type *pObject)
{
    if (pObject->animation_info.current_animation >= GAMBIT_ANIM_START && pObject->animation_info.current_animation <= GAMBIT_ANIM_END)
    {
        // nothing is left of the other cases. guess: which animations they were, apart from the first one; there were at least six
        switch (pObject->animation_info.current_animation)
        {
        case GAMBIT_G01_A0_S_ANIM:
            break;

        case GAMBIT_G10_A0_S_ANIM:
            break;

        case GAMBIT_G20_A0_S_ANIM:
            break;

        case GAMBIT_G30_A0_S_ANIM:
            break;

        case GAMBIT_H00_A0_C_ANIM:
            break;

        case GAMBIT_L00_SPCL_ANIM:
            break;

        case GAMBIT_M30_SUPR_ANIM:
            FXGambit_Level4Super((G_Object_Type *) pObject);
            break;
        }
    }
}

/*
================
FX_GAMBIT_Init

Clears the effects of the player's Gambit, starts the task that updates them and sets up the lists of particles and models
================
*/
void FX_GAMBIT_Init(int iPlayerID, GambitFX *pFX)
{
    GameTask *pGameTask;

    memset(pFX, 0, sizeof(GambitFX));

    pFX->eEffectMode = (GAMBIT_FX) 0;
    pFX->iPlayerID = iPlayerID;

    pGameTask = AddGameTask(FX_GAMBIT_GameTaskUpdate);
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
FX_GAMBIT_DeInit

Ends the task and gives the models back
================
*/
void FX_GAMBIT_DeInit(int iPlayerID, GambitFX *pFX)
{
    if (pFX->gametask)
    {
        RemoveGameTask(pFX->gametask);
    }

    FX_DeInitGSObjectContainer(&pFX->objectContainer, pFX->pObjectFX);
}

/*
================
FX_GAMBIT_GameTaskUpdate

Counts down the time of the current effect and frees its object at the end, then updates his card trick, the particles and the models. While the
character is hidden they are told to go
================
*/
void FX_GAMBIT_GameTaskUpdate(GameTask *pGameTask)
{
    GambitFX *pFX;

    pFX = (GambitFX *) pGameTask->pUserData;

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
            pFX->eEffectMode = (GAMBIT_FX) 0;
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

    FX_GS1_Pick_A_Card(pFX);

    FX_ParticlesUpdate(&pFX->particleContainer, pFX->iPlayerID);
    FX_GSObjectsUpdate(&pFX->objectContainer, pFX->iPlayerID);
}

/*
================
FX_GAMBIT_ProcessEffectTrigger

Gambit has no effects of this kind
================
*/
void FX_GAMBIT_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, GAMBIT_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4)
{
}

/*
================
FX_GS1_Pick_A_Card

Meant to run a super move in which Gambit shows three cards in front of the camera and the opponent has to choose one: the queen, the
king and the joker lie in a random order, and the card decides what the opponent loses. The release returns at once
================
*/
void FX_GS1_Pick_A_Card(GambitFX *pFX)
{
    int ii;
    int jj;
    int ll;
    int mm;
    int iPadd;
    int iRandom_Card_Count;
    int iRand;
    int pRandom_Choices[3];
    int pRandom_Container[3];
    CharGSObjectFX *pCOFX;
    CharGSObjectFXContainer *pCOFC;
    G_Object_Type *pObject;
    G_Object_Type *pOpp;

    return;                                     // the rest is never reached. guess: what stands behind it; its texts are in the program

    pObject = &G_Objects[pFX->iPlayerID + 1];
    pOpp = &G_Objects[pObject->last_nearest_player + 1];
    pCOFC = &pFX->objectContainer;

    switch (g_Gam_Sup1[pFX->iPlayerID].iState_f)
    {
    case 1:
        // the attack has hit: the opponent disappears and can't move
        pOpp->hidden_f = 1;
        pOpp->disable_boundary_f = 1;
        pOpp->slide_delay = 154;
        pOpp->fall_delay = 154;

        start_animation(pFX->iPlayerID, GAMBIT_M01_SUPR_ANIM);
        pObject->current_move = ATTACK_MOVE;

        g_Gam_Sup1[pFX->iPlayerID].iState_f = 2;
        g_Gam_Sup1[pFX->iPlayerID].iCount = 65;
        break;

    case 2:
        if (pObject->animation_info.frame == 13 && pObject->animation_info.current_animation == GAMBIT_M01_SUPR_ANIM)
        {
            g_Gam_Sup1[pFX->iPlayerID].iState_f = 3;
        }
        break;

    case 3:
        // lay the three cards out: each takes one of the places that are still free
        for (ll = 2; ll >= 0; ll--)
        {
            pRandom_Choices[ll] = ll;
        }

        for (ii = 0; ii < 3; ii++)
        {
            iRandom_Card_Count = 0;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].iLifeTime = 360;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].fScale = 3.5f;

            for (jj = 0; jj < 3; jj++)
            {
                if (pRandom_Choices[jj] != -1)
                {
                    pRandom_Container[iRandom_Card_Count] = jj;
                    iRandom_Card_Count++;
                }
            }

            switch (ii)
            {
            case 0:
                iRand = rand_pete() % iRandom_Card_Count;
                g_Gam_Sup1[pFX->iPlayerID].Data[ii].iPlacement_f = pRandom_Container[iRand];
                pRandom_Choices[g_Gam_Sup1[pFX->iPlayerID].Data[ii].iPlacement_f] = -1;
                pFX->objectContainer.iModelID = GAMBIT_MESH_CARD_QUEEN;
                break;

            case 1:
                iRand = rand_pete() % iRandom_Card_Count;
                g_Gam_Sup1[pFX->iPlayerID].Data[ii].iPlacement_f = pRandom_Container[iRand];
                pRandom_Choices[g_Gam_Sup1[pFX->iPlayerID].Data[ii].iPlacement_f] = -1;
                pFX->objectContainer.iModelID = GAMBIT_MESH_CARD_KING;
                break;

            case 2:
                iRand = rand_pete() % iRandom_Card_Count;
                g_Gam_Sup1[pFX->iPlayerID].Data[ii].iPlacement_f = pRandom_Container[iRand];
                pRandom_Choices[g_Gam_Sup1[pFX->iPlayerID].Data[ii].iPlacement_f] = -1;
                pFX->objectContainer.iModelID = GAMBIT_MESH_CARD_JOKER;
                break;

            default:
                return;
            }

            if (!(pCOFX = FX_GetAvailableGSObjectStruct(pCOFC)))
            {
                return;
            }

            pCOFX->bOn = true;
            pCOFX->iLifeTime = g_Gam_Sup1[pFX->iPlayerID].Data[ii].iLifeTime;
            pCOFX->iLifeTimeStart = g_Gam_Sup1[pFX->iPlayerID].Data[ii].iLifeTime;

            if (!(g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject = pCOFX->pGSObject))
            {
                return;
            }

            FX_SetupModel(pCOFC, pCOFX, g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject, (int) pObject->yr);

            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->xs = g_Gam_Sup1[pFX->iPlayerID].Data[ii].fScale;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->ys = g_Gam_Sup1[pFX->iPlayerID].Data[ii].fScale;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->zs = g_Gam_Sup1[pFX->iPlayerID].Data[ii].fScale;

            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->xr2 = 0.0f;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->yr2 = 0.0f;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->zr2 = 0.0f;

            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->face_camera_f = 0;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->hidden_f = 1;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].iHidden_f = 1;

            g_Gam_Sup1[pFX->iPlayerID].Data[ii].fRotate_Spd = 0.0f;
            g_Gam_Sup1[pFX->iPlayerID].iState_f = 4;

            FX_AssociateModelToGSObject(pFX->iPlayerID, g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject, pCOFC->iModelID);

            g_Gam_Sup1[pFX->iPlayerID].Data[ii].fCard_yr = 0.0f;
        }
        break;

    case 4:
        // the opponent chooses with a button, or the time decides
        PrintStringCentered(150, 350, 128, 1, "(");
        PrintStringCentered(325, 350, 128, 1, "*");
        PrintStringCentered(500, 350, 128, 1, "&");
        PrintStringCentered(325, 400, 128, 1, "PICK A CARD");

        FX_GS1_Update_Cards(pFX);

        iPadd = Read_Joystick(control_list[pOpp->object_number - 1], 10);

        // BUG: a choice made with a button isn't written to iChoice
        if (iPadd & SCE_PADRleft)    // the card on the left
        {
            for (mm = 0; mm < 3; mm++)
            {
                if (g_Gam_Sup1[pFX->iPlayerID].Data[mm].iPlacement_f == 2)
                {
                    g_Gam_Sup1[pFX->iPlayerID].Data[mm].fRotate_Spd = 0.7f;
                    g_Gam_Sup1[pFX->iPlayerID].iCount = 3;
                    g_Gam_Sup1[pFX->iPlayerID].iState_f = 5;
                }
            }
        }
        else if (iPadd & SCE_PADRdown)    // the one in the middle
        {
            for (mm = 0; mm < 3; mm++)
            {
                if (g_Gam_Sup1[pFX->iPlayerID].Data[mm].iPlacement_f == 1)
                {
                    g_Gam_Sup1[pFX->iPlayerID].Data[mm].fRotate_Spd = 0.7f;
                    g_Gam_Sup1[pFX->iPlayerID].iCount = 3;
                    g_Gam_Sup1[pFX->iPlayerID].iState_f = 5;
                }
            }
        }
        else if (iPadd & SCE_PADRright)    // the one on the right
        {
            for (mm = 0; mm < 3; mm++)
            {
                if (g_Gam_Sup1[pFX->iPlayerID].Data[mm].iPlacement_f == 0)
                {
                    g_Gam_Sup1[pFX->iPlayerID].Data[mm].fRotate_Spd = 0.7f;
                    g_Gam_Sup1[pFX->iPlayerID].iCount = 3;
                    g_Gam_Sup1[pFX->iPlayerID].iState_f = 5;
                }
            }
        }
        else
        {
            if (g_Gam_Sup1[pFX->iPlayerID].iCount <= 0)
            {
                iRand = rand_pete() % 3;
                g_Gam_Sup1[pFX->iPlayerID].Data[iRand].fRotate_Spd = 0.7f;
                g_Gam_Sup1[pFX->iPlayerID].iCount = 3;
                g_Gam_Sup1[pFX->iPlayerID].iState_f = 5;
                g_Gam_Sup1[pFX->iPlayerID].iChoice = iRand;
            }
            else
            {
                g_Gam_Sup1[pFX->iPlayerID].iCount--;
            }
        }
        break;

    case 5:
        // the chosen card turns round three times
        FX_GS1_Update_Cards(pFX);

        for (ii = 0; ii < 3; ii++)
        {
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->yr += g_Gam_Sup1[pFX->iPlayerID].Data[ii].fCard_yr;

            if (g_Gam_Sup1[pFX->iPlayerID].Data[ii].fCard_yr >= 6.2831855f)
            {
                g_Gam_Sup1[pFX->iPlayerID].Data[ii].fCard_yr = 0.0f;
                g_Gam_Sup1[pFX->iPlayerID].iCount--;
            }
            else
            {
                g_Gam_Sup1[pFX->iPlayerID].Data[ii].fCard_yr += g_Gam_Sup1[pFX->iPlayerID].Data[ii].fRotate_Spd;
            }
        }

        if (g_Gam_Sup1[pFX->iPlayerID].iCount <= 0)
        {
            g_Gam_Sup1[pFX->iPlayerID].iState_f = 6;
            g_Gam_Sup1[pFX->iPlayerID].iCount = 30;
        }
        break;

    case 6:
        FX_GS1_Update_Cards(pFX);

        if (g_Gam_Sup1[pFX->iPlayerID].iCount <= 0)
        {
            g_Gam_Sup1[pFX->iPlayerID].iState_f = 7;
            g_Gam_Sup1[pFX->iPlayerID].iCount = 0;
        }
        else
        {
            g_Gam_Sup1[pFX->iPlayerID].iCount--;
        }
        break;

    case 7:
        // the end: both are free again, and the opponent pays for the card
        pOpp->hidden_f = 0;
        pOpp->disable_boundary_f = 0;
        pObject->ending_combo_f = 0;

        start_animation(pFX->iPlayerID, moves_to_anims[pObject->character_type][IDLE_MOVE]);

        G_Canned_Follow->camera_control = 0;
        pObject->current_move = IDLE_MOVE;
        pObject->state = STATE_STANDING;

        pOpp->slide_delay = 0;
        pOpp->fall_delay = 0;

        g_Gam_Sup1[pFX->iPlayerID].iState_f = 0;

        for (mm = 0; mm < 3; mm++)
        {
            g_Gam_Sup1[pFX->iPlayerID].Data[mm].pGSObject->hidden_f = 1;
        }

        switch (g_Gam_Sup1[pFX->iPlayerID].iChoice)
        {
        case 1:
            if (pOpp->energy_meter - 6000 >= 0)
            {
                pOpp->energy_meter -= 6000;
            }
            else
            {
                pOpp->energy_meter = 0;
            }
            break;

        case 2:
            if (pOpp->energy_meter - 6000 >= 0)
            {
                pOpp->energy_meter -= 6000;
            }
            else
            {
                pOpp->energy_meter = 0;
            }

            pOpp->super1 -= 2000;
            pOpp->super2 -= 2000;
            pOpp->super3 -= 2000;

            if (pOpp->super1 < 0)
            {
                pOpp->super1 = 0;
            }
            if (pOpp->super2 < 0)
            {
                pOpp->super2 = 0;
            }
            if (pOpp->super3 < 0)
            {
                pOpp->super3 = 0;
            }
            break;
        }
        break;
    }
}

/*
================
FX_Check_Gambit_Effects_On_Hit

Asks for the card trick when the first part of Gambit's super move hits with limb 16. FX_GS1_Pick_A_Card doesn't run it any more
================
*/
void FX_Check_Gambit_Effects_On_Hit(G_Object_Type *pAttacker, G_Object_Type *pOpp, int iAttack_Part)
{
    if (pAttacker->last_attack_anim == GAMBIT_M00_SUPR_ANIM && iAttack_Part == 16)
    {
        g_Gam_Sup1[pAttacker->object_number - 1].iState_f = 1;
    }
}

/*
================
FX_GS1_Update_Cards

Keeps the three cards side by side in front of the camera, turned to it. From the first call on they can be seen
================
*/
void FX_GS1_Update_Cards(GambitFX *pFX)
{
    int ii;
    float fAngle;
    float fCos;
    float fSin;    // our name

    for (ii = 0; ii < 3; ii++)
    {
        fAngle = G_Camera.yr * 6.2831855f / 4096.0f;
        fCos = cos(fAngle);
        fSin = sin(fAngle);
        g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->x = G_Camera.x + fSin * 800.0f;
        g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->y = G_Camera.y;
        g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->z = G_Camera.z + fCos * 800.0f;

        switch (g_Gam_Sup1[pFX->iPlayerID].Data[ii].iPlacement_f)
        {
        case 0:
            fAngle = G_Camera.yr * 6.2831855f / 4096.0f - 3.1415927f;
            if (fAngle > 3.1415927f)
            {
                fAngle -= 6.2831855f;
            }
            else if (fAngle < -3.1415927f)
            {
                fAngle += 6.2831855f;
            }

            fCos = -cos(fAngle);
            fSin = sin(fAngle);
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->x += fCos * 200.0f;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->z += fSin * 200.0f;
            break;

        case 2:
            fAngle = G_Camera.yr * 6.2831855f / 4096.0f + 3.1415927f;
            if (fAngle > 3.1415927f)
            {
                fAngle -= 6.2831855f;
            }
            else if (fAngle < -3.1415927f)
            {
                fAngle += 6.2831855f;
            }

            fCos = cos(fAngle);
            fSin = -sin(fAngle);
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->x += fCos * 200.0f;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->z += fSin * 200.0f;
            break;
        }

        if (g_Gam_Sup1[pFX->iPlayerID].Data[ii].iHidden_f)
        {
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->hidden_f = 0;
            g_Gam_Sup1[pFX->iPlayerID].Data[ii].iHidden_f = 0;
        }

        g_Gam_Sup1[pFX->iPlayerID].Data[ii].pGSObject->yr = G_Camera.yr * 6.2831855f / 4096.0f;
    }
}
