// HitFX.cpp -- notes of particles that wait for the hit of a projectile: a small array of them, handed out and taken back here

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

static HitFXArrayHead g_ManagedHitFX;

/*
================
HitFX_Initialize

Empties the array. The record of its list stands in front of each note, in HitFXMember
================
*/
void HitFX_Initialize()
{
    Array_Initialise(&g_ManagedHitFX, 10, sizeof(HitFXMember), 2, NULL);
}

/*
================
HitFX_GetHitFX

A new note, for the caller to fill in: which particles, at which limb, and how long (FX_AddHitParticle does it). NULL when the array is full
================
*/
HitFX *HitFX_GetHitFX()
{
    HitFXMember *pMember;

    pMember = (HitFXMember *) Array_GetNewMember(&g_ManagedHitFX, 3, NULL, 1);

    if (pMember)
    {
        return &pMember->hitFX;
    }
    return NULL;
}

/*
================
HitFX_FreeHitFX

Gives a note back. The array manager removes it from the list later
================
*/
void HitFX_FreeHitFX(HitFX *pHitFX)
{
    HitFXMember *pFX;

    pFX = FindHitFXDef(pHitFX);

    if (pFX)
    {
        pFX->header.free = 1;
    }
}

/*
================
FindHitFXDef

The member of the array that holds this note. NULL when it isn't in use
================
*/
HitFXMember *FindHitFXDef(HitFX *pFind)
{
    HitFXMember *pDef;

    for (pDef = (HitFXMember *) g_ManagedHitFX.header.used; pDef; pDef = (HitFXMember *) pDef->header.next)
    {
        if (&pDef->hitFX == pFind)
        {
            return pDef;
        }
    }
    return NULL;
}
