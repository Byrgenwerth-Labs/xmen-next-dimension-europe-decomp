// PhysicsModel.cpp -- things that fly, fall or circle by themselves: projectiles, bombs and what breaks off in an arena

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

PHYSICS_MODEL *g_pPMHeap;
PHYSICS_MODEL *g_pPMInActive;
PHYSICS_MODEL *g_pPMActive;
int g_iPMActiveCount;

/*
================
PhysicsModelTest

Does nothing in this build. The debug info still has the blocks of a call like tgtGet_Sub_Object_Position, which left no code
================
*/
void PhysicsModelTest()
{
    GS_Object_Type gsTemp;  // unused
    pxVec4f vec;            // unused
}

/*
================
PhysicsModelInit

Allocates the pool of 512 physics models, links them into the inactive list, clears the active list and runs PhysicsModelTest
================
*/
void PhysicsModelInit()
{
    PHYSICS_MODEL *pPM;

    g_pPMHeap = (PHYSICS_MODEL *) MEMORY_ALLOC(LOW_MEM, sizeof(PHYSICS_MODEL) * 512, 167);
    memset(g_pPMHeap, 0, sizeof(PHYSICS_MODEL) * 512);

    g_pPMInActive = pPM = g_pPMHeap;

    for (int iModel = 0; iModel < 512; iModel++, pPM++)
    {
        memset(pPM, 0, sizeof(PHYSICS_MODEL));

        if (iModel == 0)
        {
            pPM->pNext = pPM + 1;
            pPM->pPrev = NULL;
        }
        else if (iModel == 511)
        {
            pPM->pNext = NULL;
            pPM->pPrev = pPM - 1;
        }
        else
        {
            pPM->pNext = pPM + 1;
            pPM->pPrev = pPM - 1;
        }
    }

    g_pPMActive = NULL;
    g_iPMActiveCount = 0;

    PhysicsModelTest();
}

/*
================
PhysicsModelSetBehaviour

Assigns the behaviour callback for eBehaviour to pPM, or clears it when none matches.
For PB_PATTERN_1, also passes pfBehaviourData's three floats to PhysicsModelSetupPattern1 when non-NULL
================
*/
void PhysicsModelSetBehaviour(PHYSICS_MODEL *pPM, PHYSICS_BEHAVIOUR eBehaviour, float *pfBehaviourData)
{
    switch (eBehaviour)
    {
    case PB_MOVE:
        pPM->fnBehaviourHandler = PhysicsModelBehaviourMove;
        break;

    case PB_SHAKE:
        pPM->fnBehaviourHandler = PhysicsModelBehaviourShake;
        break;

    case PB_PATTERN_1:
        pPM->fnBehaviourHandler = PhysicsModelBehaviourPattern1;
        if (pfBehaviourData)
        {
            PhysicsModelSetupPattern1(pPM, pfBehaviourData[0], pfBehaviourData[1], pfBehaviourData[2]);
        }
        break;

    case PB_PATTERN_2:
        pPM->fnBehaviourHandler = PhysicsModelBehaviourPattern2;
        break;

    case PB_PATTERN_3:
        pPM->fnBehaviourHandler = PhysicsModelBehaviourPattern3;
        break;

    case PB_PATTERN_4:
        pPM->fnBehaviourHandler = PhysicsModelBehaviourPattern4;
        break;

    default:
        pPM->fnBehaviourHandler = NULL;
        break;
    }
}

/*
================
PhysicsModelCreate

Takes a model from the inactive list, prepends it to the active list and initialises its fields, callbacks and
opposing fighter collision bit from pCharacter. Returns NULL when the pool is full
================
*/
PHYSICS_MODEL *PhysicsModelCreate(G_Object_Type *pCharacter, PHYSICS_BEHAVIOUR eBehaviour, void (*pCollisionCB)(PHYSICS_MODEL *))
{
    PHYSICS_MODEL *pPM;

    pPM = g_pPMInActive;
    if (!pPM)
    {
        return NULL;
    }

    g_pPMInActive = pPM->pNext;
    if (g_pPMInActive)
    {
        g_pPMInActive->pPrev = NULL;
    }

    if (g_pPMActive)
    {
        g_pPMActive->pPrev = pPM;
        pPM->pNext = g_pPMActive;
    }
    else
    {
        pPM->pNext = NULL;
    }
    g_pPMActive = pPM;
    pPM->pPrev = NULL;

    // BUG: value and size arguments are swapped, so zero bytes are cleared
    memset(pPM, sizeof(PHYSICS_MODEL), 0);

    *(int *) &pPM->bitFlgs = 0;

    pPM->pGSObj = NULL;
    pPM->fAirRes = 0.0f;
    pPM->fGndRes = 0.0f;
    pPM->iActiveFrameCount = 0;
    pPM->iKillFrame = 0;
    pPM->fGravityAdjust = 1.0f;
    pPM->fRadius = 5.0f;
    pPM->fGravity = 0.0f;

    pPM->vecRot[0] = 0.0f;
    pPM->vecRot[1] = 0.0f;
    pPM->vecRot[2] = 0.0f;

    pPM->vecRotVel[0] = 0.0f;
    pPM->vecRotVel[1] = 0.0f;
    pPM->vecRotVel[2] = 0.0f;

    if (pCharacter)
    {
        pPM->iAnimID = pCharacter->animation_info.current_animation;

        if (pCharacter->object_number == 1)
        {
            pPM->bitFlgs.iBitCollChar2 = 1;
        }
        if (pCharacter->object_number == 2)
        {
            pPM->bitFlgs.iBitCollChar1 = 1;
        }
    }

    PhysicsModelSetBehaviour(pPM, eBehaviour, NULL);

    pPM->fnCollisionHandler = pCollisionCB;
    pPM->fnFrameHandler = NULL;
    pPM->fnDestroyHandler = NULL;

    pPM->pUserData = NULL;
    pPM->pExtraUserData[0] = NULL;
    pPM->pExtraUserData[1] = NULL;

    g_iPMActiveCount++;

    return pPM;
}

/*
================
PhysicsModelDestroy

Unlinks pPM from the active list, pushes it onto the inactive list and invokes its destroy callback if set
================
*/
void PhysicsModelDestroy(PHYSICS_MODEL *pPM)
{
    PHYSICS_MODEL *pPrevPM;
    PHYSICS_MODEL *pNextPM;

    pPrevPM = pPM->pPrev;
    pNextPM = pPM->pNext;

    g_iPMActiveCount--;

    if (g_pPMInActive)
    {
        pPM->pPrev = NULL;
        pPM->pNext = g_pPMInActive;
        g_pPMInActive = pPM;
    }
    else
    {
        g_pPMInActive = pPM;
        pPM->pPrev = NULL;
        pPM->pNext = NULL;
    }

    if (pPrevPM)
    {
        if (pNextPM)
        {
            pPrevPM->pNext = pNextPM;
            pNextPM->pPrev = pPrevPM;
        }
        else
        {
            pPrevPM->pNext = NULL;
        }
    }
    else
    {
        if (pNextPM)
        {
            pNextPM->pPrev = NULL;
            g_pPMActive = pNextPM;
        }
        else
        {
            g_pPMActive = NULL;
        }
    }

    if (pPM->fnDestroyHandler)
    {
        pPM->fnDestroyHandler(pPM);
    }
}

/*
================
PhysicsModelsUpdate

Steps every active physics model for one frame: destroys flagged models, skips paused ones, runs behaviour and frame
callbacks, advances lifetime, triggers bombs and handles floor collisions
================
*/
void PhysicsModelsUpdate()
{
    PHYSICS_MODEL *pPM;
    PHYSICS_MODEL *pPMNext;

    pPM = g_pPMActive;

    while (pPM)
    {
        pPMNext = pPM->pNext;

        if (pPM->bitFlgs.iBitDestroy)
        {
            PhysicsModelDestroy(pPM);
        }
        else if (!pPM->bitFlgs.iBitPaused)
        {
            if (pPM->iActiveFrameCount == 0)
            {
                pPM->vecPrevPos[0] = pPM->vecPos[0];
                pPM->vecPrevPos[1] = pPM->vecPos[1];
                pPM->vecPrevPos[2] = pPM->vecPos[2];
            }

            if (pPM->fnBehaviourHandler)
            {
                pPM->fnBehaviourHandler(pPM);
            }

            if (pPM->fnFrameHandler)
            {
                pPM->fnFrameHandler(pPM);
            }

            if (++pPM->iActiveFrameCount == pPM->iKillFrame)
            {
                pPM->bitFlgs.iBitDestroy = 1;
            }

            if (Bomb_Check(pPM))
            {
                Explode_Bomb(pPM);
            }

            if (PhysicsModelFloorCollisionCheck(pPM) == true)
            {
                if (pPM->fnFloorCollisionHandler)
                {
                    pPM->fnFloorCollisionHandler(pPM);
                }
                else if (pPM->bitFlgs.iBitDestroyOnCollision)
                {
                    pPM->bitFlgs.iBitDestroy = 1;
                }
            }
        }

        pPM = pPMNext;
    }
}

/*
================
PhysicsModelFloorCollisionCheck

Tests whether a floor-colliding model has passed below the arena floor height (player 1's floor_height) and sets iBitHitFloor when it has
================
*/
bool PhysicsModelFloorCollisionCheck(PHYSICS_MODEL *pPM)
{
    bool bCollided;

    bCollided = false;

    if (pPM->bitFlgs.iBitCollFloor)
    {
        float fFloorY;

        fFloorY = G_Objects[1].floor_height;

        if (pPM->vecPos[1] > fFloorY)
        {
            bCollided = true;
            pPM->bitFlgs.iBitHitFloor = 1;
        }
    }

    return bCollided;
}

/*
================
PhysicsModelBehaviourMove

Moves a model for one frame: by its velocity, gravity and the resistance of air or ground, then by what its flags and members ask for besides:
steering with the pad, waves up and down or to the sides, and homing in on the opponent
================
*/
void PhysicsModelBehaviourMove(PHYSICS_MODEL *pPM)
{
    pxVec4f vecMovement;
    GS_Object_Type *pGSObj;
    G_Object_Type *object_p;
    PAD_CONTROL_DATA *pGPad;
    float fAngle;
    float fCos;
    float fSin;
    float yr;
    float zr;
    float dx;
    float dy;
    float dz;

    pGSObj = pPM->pGSObj;

    if (pPM->bitFlgs.iBitGravityPull)
    {
        vecMovement[0] = pPM->vecVel[0];
        vecMovement[1] = pPM->vecVel[1];
        vecMovement[2] = pPM->vecVel[2];
        pPM->vecVel[1] += pPM->fGravityAdjust * 2.5f;
    }
    else
    {
        // vecVel is the speed along vecDir
        vecMovement[0] = pPM->vecDir[0] * pPM->vecVel[0];
        vecMovement[1] = pPM->vecDir[1] * pPM->vecVel[1];
        vecMovement[2] = pPM->vecDir[2] * pPM->vecVel[2];
        pPM->vecVel[1] -= pPM->fGravityAdjust * 2.5f;
    }

    // The wave of the last frame doesn't count for the way
    if (!pPM->iWaveInit && (pPM->fWaveYRadius != 0.0f || pPM->fWaveZRadius != 0.0f))
    {
        pxMath_CopyVector(pPM->vecPos, pPM->vecPreWavePos);
    }

    pPM->vecMovement[0] = vecMovement[0];
    pPM->vecMovement[1] = vecMovement[1];
    pPM->vecMovement[2] = vecMovement[2];
    pPM->vecPrevPos[0] = pPM->vecPos[0];
    pPM->vecPrevPos[1] = pPM->vecPos[1];
    pPM->vecPrevPos[2] = pPM->vecPos[2];
    pPM->vecPos[0] += vecMovement[0];
    pPM->vecPos[1] += vecMovement[1];
    pPM->vecPos[2] += vecMovement[2];

    if (pGSObj)
    {
        pGPad = &joypad_data.pad[pPM->player - 1];
        object_p = &G_Objects[pPM->player];

        if (pPM->bitFlgs.iBitYControl)
        {
            if (pGPad->raw & SCE_PADLup)
            {
                pPM->vecPos[1] -= 10.0f;
            }
            else if (pGPad->raw & SCE_PADLdown)
            {
                pPM->vecPos[1] += 10.0f;
            }
        }

        if (pPM->bitFlgs.iBitZControl)
        {
            dx = pPM->vecPos[0] - pPM->vecPrevPos[0];
            dz = pPM->vecPos[2] - pPM->vecPrevPos[2];
            yr = ratan2(dx, dz);
            if (yr > 2048.0f)
            {
                yr -= 4096.0f;
            }
            else if (yr < -2048.0f)
            {
                yr += 4096.0f;
            }

            // Up and down push it to one side of its way, which one depends on where the fighter looks
            if (((pGPad->raw & SCE_PADLup) && (object_p->move_direction & 2)) || ((pGPad->raw & SCE_PADLdown) && (object_p->move_direction & 1)))
            {
                fAngle = yr * 6.2831855f / 4096.0f + 3.1415927f;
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
                pPM->vecPos[0] += fCos * 20.0f;
                pPM->vecPos[2] += fSin * 20.0f;
            }
            else if (((pGPad->raw & SCE_PADLup) && (object_p->move_direction & 1))
                    || ((pGPad->raw & SCE_PADLdown) && (object_p->move_direction & 2)))
            {
                fAngle = yr * 6.2831855f / 4096.0f - 3.1415927f;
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
                pPM->vecPos[0] += fCos * 20.0f;
                pPM->vecPos[2] += fSin * 20.0f;
            }
        }

        pGSObj->x = pPM->vecPos[0];
        pGSObj->y = pPM->vecPos[1];
        pGSObj->z = pPM->vecPos[2];
    }

    if (pPM->bitFlgs.iBitOnGround)
    {
        pPM->vecVel[0] -= pPM->vecVel[0] * pPM->fGndRes;
        pPM->vecVel[1] -= pPM->vecVel[1] * pPM->fGndRes;
        pPM->vecVel[2] -= pPM->vecVel[2] * pPM->fGndRes;
    }
    else
    {
        pPM->vecVel[0] -= pPM->vecVel[0] * pPM->fAirRes;
        pPM->vecVel[1] -= pPM->vecVel[1] * pPM->fAirRes;
        pPM->vecVel[2] -= pPM->vecVel[2] * pPM->fAirRes;
    }

    if (pPM->fWaveYRadius != 0.0f || pPM->fWaveZRadius != 0.0f)
    {
        pxMath_CopyVector(pPM->vecPreWavePos, pPM->vecPos);
        pPM->iWaveInit = 0;

        if (pPM->fWaveYRadius != 0.0f)
        {
            pPM->vecPos[1] += sin(pPM->fWaveYAngle) * pPM->fWaveYRadius;

            pPM->fWaveYAngle += pPM->fWaveYStep;
            if (pPM->fWaveYAngle > 3.1415927f)
            {
                pPM->fWaveYAngle -= 6.2831855f;
            }
            else if (pPM->fWaveYAngle < -3.1415927f)
            {
                pPM->fWaveYAngle += 6.2831855f;
            }

            if (pGSObj)
            {
                pGSObj->x = pPM->vecPos[0];
                pGSObj->y = pPM->vecPos[1];
                pGSObj->z = pPM->vecPos[2];
            }
        }

        if (pPM->fWaveZRadius != 0.0f)
        {
            float temp;

            // Across the direction of the movement
            temp = sin(pPM->fWaveZAngle) * pPM->fWaveZRadius;
            yr = ratan2(vecMovement[0], vecMovement[2]);
            if (yr > 2048.0f)
            {
                yr -= 4096.0f;
            }
            else if (yr < -2048.0f)
            {
                yr += 4096.0f;
            }
            fAngle = yr * 6.2831855f / 4096.0f;
            fSin = sin(fAngle);
            fCos = cos(fAngle);
            pPM->vecPos[0] += temp * fCos;
            pPM->vecPos[2] -= temp * fSin;

            pPM->fWaveZAngle += pPM->fWaveZStep;
            if (pPM->fWaveZAngle > 3.1415927f)
            {
                pPM->fWaveZAngle -= 6.2831855f;
            }
            else if (pPM->fWaveZAngle < -3.1415927f)
            {
                pPM->fWaveZAngle += 6.2831855f;
            }

            if (pGSObj)
            {
                pGSObj->x = pPM->vecPos[0];
                pGSObj->y = pPM->vecPos[1];
                pGSObj->z = pPM->vecPos[2];
            }
        }
    }

    // It homes in when these frames are over
    if (pPM->iHomingFrameCount)
    {
        pPM->iHomingFrameCount--;
        if (pPM->iHomingFrameCount == 0)
        {
            pPM->iHoming_f = 1;
        }
    }

    if (pPM->iHoming_f)
    {
        float speed;
        float y_speed;
        float z_speed;

        dx = Spheres[(pPM->player ^ 3) - 1][0].x - pPM->vecPrevPos[0];
        dy = Spheres[(pPM->player ^ 3) - 1][0].y - pPM->vecPrevPos[1];
        dz = Spheres[(pPM->player ^ 3) - 1][0].z - pPM->vecPrevPos[2];

        zr = ratan2(dy, SquareRoot0((int) (dx * dx + dz * dz)));
        if (zr > 2048.0f)
        {
            zr -= 4096.0f;
        }
        else if (zr < -2048.0f)
        {
            zr += 4096.0f;
        }
        fAngle = zr * 6.2831855f / 4096.0f;
        fSin = sin(fAngle);
        fCos = cos(fAngle);

        speed = pxMath_VectorLength(pPM->vecMovement) + pPM->iHomingSpeed;
        y_speed = speed * fSin;
        z_speed = speed * fCos;

        yr = ratan2(dx, dz) - 1024.0f;
        if (yr > 2048.0f)
        {
            yr -= 4096.0f;
        }
        else if (yr < -2048.0f)
        {
            yr += 4096.0f;
        }
        fAngle = yr * 6.2831855f / 4096.0f;
        fSin = sin(fAngle);
        fCos = cos(fAngle);

        pPM->vecPos[0] = pPM->vecPrevPos[0] + z_speed * fCos;
        pPM->vecPos[1] = pPM->vecPrevPos[1] + y_speed;
        pPM->vecPos[2] = pPM->vecPrevPos[2] - z_speed * fSin;

        if (pGSObj)
        {
            pGSObj->x = pPM->vecPos[0];
            pGSObj->y = pPM->vecPos[1];
            pGSObj->z = pPM->vecPos[2];
        }
    }
}

/*
================
PhysicsModelBehaviourShake

Does nothing in this build
================
*/
void PhysicsModelBehaviourShake(PHYSICS_MODEL *pPM)
{
}

/*
================
PhysicsModelSetupPattern1

Prepares a model for PhysicsModelBehaviourPattern1: it circles around the place where it is now. fStep and fStart are angles in degrees, fStep for
each frame
================
*/
void PhysicsModelSetupPattern1(PHYSICS_MODEL *pPM, float fRadius, float fStep, float fStart)
{
    pPM->fUserData[0] = fRadius;
    pPM->fUserData[1] = fStep;
    pPM->fUserData[2] = fStart;

    pPM->vecPrevPos[0] = pPM->vecPos[0];
    pPM->vecPrevPos[1] = pPM->vecPos[1];
    pPM->vecPrevPos[2] = pPM->vecPos[2];
}

/*
================
PhysicsModelBehaviourPattern1

Moves pPM in a vertical circular path around its starting position (vecPrevPos) along vecDir using radius, angle step
and start angle stored in fUserData[0..2], and updates its graphics object position
================
*/
void PhysicsModelBehaviourPattern1(PHYSICS_MODEL *pPM)
{
    float fStep;
    float fRadian;
    float fRadius;
    pxVec4f vecOffset;
    pxVec4f vecPos;
    pxVec4f vecStartPos;
    GS_Object_Type *pGSObj;

    fStep = pPM->fUserData[1] * pPM->iActiveFrameCount;
    fStep += pPM->fUserData[2];
    fRadian = (fStep / 360.0f) * 2.0f * 3.1415927f;
    fRadius = pPM->fUserData[0];

    vecOffset[1] = fRadius * sinf(fRadian);
    vecOffset[0] = fRadius * cosf(fRadian) * pPM->vecDir[0];
    vecOffset[2] = fRadius * cosf(fRadian) * pPM->vecDir[2];

    for (int iAxis = 0; iAxis < 3; iAxis++)
    {
        vecStartPos[iAxis] = pPM->vecPrevPos[iAxis];
        vecPos[iAxis] = vecStartPos[iAxis] + vecOffset[iAxis];
        pPM->vecMovement[iAxis] = vecPos[iAxis] - pPM->vecPos[iAxis];
        pPM->vecPos[iAxis] = vecPos[iAxis];
    }

    pGSObj = pPM->pGSObj;
    if (pGSObj)
    {
        pGSObj->x = pPM->vecPos[0];
        pGSObj->y = pPM->vecPos[1];
        pGSObj->z = pPM->vecPos[2];
    }
}

/*
================
PhysicsModelBehaviourPattern2

Does nothing in this build
================
*/
void PhysicsModelBehaviourPattern2(PHYSICS_MODEL *pPM)
{
}

/*
================
PhysicsModelBehaviourPattern3

Does nothing in this build
================
*/
void PhysicsModelBehaviourPattern3(PHYSICS_MODEL *pPM)
{
}

/*
================
PhysicsModelBehaviourPattern4

Does nothing in this build
================
*/
void PhysicsModelBehaviourPattern4(PHYSICS_MODEL *pPM)
{
}

/*
================
PhysicsModelCheckCollision

Checks whether pPM's graphics object lies within tolerance of position (overriding tolerance from fYRadius and fRadius
when non-zero). On a hit, records vecCollPos, updates hit flags and invokes fnCollisionHandler
================
*/
bool PhysicsModelCheckCollision(float *position, float *tolerance, PHYSICS_MODEL *pPM)
{
    pxVec4f finalPos;

    if (pPM->fYRadius != 0.0f)
    {
        tolerance[1] = pPM->fYRadius;
    }

    if (pPM->fRadius != 0.0f)
    {
        tolerance[0] = pPM->fRadius;
        tolerance[2] = pPM->fRadius;
    }

    Particle_Get_Object_Location((tgt_Object_Type *) pPM->pGSObj, finalPos);

    if (fabsf(finalPos[0] - position[0]) < tolerance[0]
            && fabsf(finalPos[1] - position[1]) < tolerance[1]
            && fabsf(finalPos[2] - position[2]) < tolerance[2])
    {
        pPM->vecCollPos[0] = finalPos[0];
        pPM->vecCollPos[1] = finalPos[1];
        pPM->vecCollPos[2] = finalPos[2];

        pPM->bitFlgs.iBitHitChar = 1;

        if (pPM->bitFlgs.iBitCollChar1)
        {
            pPM->bitFlgs.iBitHitChar1 = 1;
            pPM->bitFlgs.iBitHitChar2 = 0;
        }
        else if (pPM->bitFlgs.iBitCollChar2)
        {
            pPM->bitFlgs.iBitHitChar1 = 0;
            pPM->bitFlgs.iBitHitChar2 = 1;
        }

        if (pPM->fnCollisionHandler)
        {
            pPM->fnCollisionHandler(pPM);
        }

        return true;
    }

    return false;
}
