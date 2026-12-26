// beamsystem.cpp -- the list of the beams that are being shown: where they start and end, how they fade and grow, and when they go

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

BEAM_ARRAY_DEF_t g_BeamArray;
int g_nNumBeams;
static BEAM_OBJECT_DEF_t *g_pBeamItr;

/*
================
BeamSystem_Initialize
================
*/
void BeamSystem_Initialize()
{
    g_nNumBeams = 0;

    if (!g_BeamArray.header.mem_ptr)
    {
        Array_Initialise(&g_BeamArray, 16, sizeof(BEAM_OBJECT_DEF_t), 2, NULL);
    }
}

/*
================
BeamSystem_UnInitialize
================
*/
void BeamSystem_UnInitialize()
{
    if (g_BeamArray.header.mem_ptr)
    {
        Array_UnInitialise(&g_BeamArray);
    }

    g_nNumBeams = 0;
}

/*
================
BeamSystem_GetSlot

A free place in the list, or NULL
================
*/
BEAM_OBJECT_DEF_t *BeamSystem_GetSlot(int nPriority)
{
    return (BEAM_OBJECT_DEF_t *) Array_GetNewMember(&g_BeamArray, nPriority, NULL, 0);
}

/*
================
BeamSystem_KillBeam

Takes a beam out of the list, and frees the object that marks its end. The effect that it belongs to forgets it
================
*/
void BeamSystem_KillBeam(beamdesc_t *pBeamRemove)
{
    BEAM_OBJECT_DEF_t *pBeam;

    pBeam = (BEAM_OBJECT_DEF_t *) g_BeamArray.header.used;
    while (pBeam)
    {
        if (&pBeam->beam == pBeamRemove)
        {
            if (pBeam->beam.pEndObject)
            {
                ((GS_Object_Type *) pBeam->beam.pEndObject)->header.free = 1;
            }

            pBeam->header.free = 1;

            if (pBeam->beam.pEffect)
            {
                pBeam->beam.pEffect->pBeam = NULL;
            }
        }
        pBeam = (BEAM_OBJECT_DEF_t *) pBeam->header.next;
    }

    Array_ScanMembers(&g_BeamArray, 0);
}

/*
================
BeamSystem_CreateBeam

Adds a beam to the list as a copy of this description, and returns the copy. NULL when there are 16 already
================
*/
beamdesc_t *BeamSystem_CreateBeam(beamdesc_t *pBeamAdd)
{
    BEAM_OBJECT_DEF_t *pBeam;

    if (g_nNumBeams >= 16)
    {
        return NULL;
    }

    pBeam = BeamSystem_GetSlot(pBeamAdd->nPriority);
    if (!pBeam)
    {
        return NULL;
    }

    pBeamAdd->fAlpha = (float) pBeamAdd->pnColor[3];
    pBeamAdd->fAlpha2 = pBeamAdd->fAlpha;

    pBeam->beam = *pBeamAdd;
    pBeam->beam.nTimestamp = g_game_frame_count;

    return &pBeam->beam;
}

/*
================
BeamSystem_BuildBeamLine

Copies the two ends of a beam into vectors of four numbers
================
*/
void BeamSystem_BuildBeamLine(beamdesc_t *pBeam, float *start, float *end)
{
    start[0] = pBeam->pfStartLoc[0];
    start[1] = pBeam->pfStartLoc[1];
    start[2] = pBeam->pfStartLoc[2];
    start[3] = 0.0f;

    end[0] = pBeam->pfEndLoc[0];
    end[1] = pBeam->pfEndLoc[1];
    end[2] = pBeam->pfEndLoc[2];
    end[3] = 0.0f;
}

/*
================
BeamSystem_SetBeamLine

Works out where a beam starts and ends in this frame. It starts at its start object, or at a limb of it (nSubObject1). With a second
limb it goes from the first through the second, 10000 long or as long as fBeamLen says (flag 0x4000), without one to its end object
================
*/
void BeamSystem_SetBeamLine(beamdesc_t *pBeam)
{
    G_Object_Type *pCharObj;
    GS_Object_Type *pTgtObj;
    GS_Object_Type tempObj1;

    pCharObj = (G_Object_Type *) pBeam->pStartObject;
    if (pCharObj)
    {
        if (!pBeam->nSubObject1)
        {
            pBeam->pfStartLoc[0] = pCharObj->x;
            pBeam->pfStartLoc[1] = pCharObj->y;
            pBeam->pfStartLoc[2] = pCharObj->z;
        }
        else
        {
            tgtGet_Sub_Object_Position(pCharObj, &tempObj1, pBeam->nSubObject1, (int) pBeam->pfOffset[0], (int) pBeam->pfOffset[1],
                    (int) pBeam->pfOffset[2]);

            pBeam->pfStartLoc[0] = tempObj1.x;
            pBeam->pfStartLoc[1] = tempObj1.y;
            pBeam->pfStartLoc[2] = tempObj1.z;
        }
    }

    pTgtObj = (GS_Object_Type *) pBeam->pEndObject;
    if (pTgtObj)
    {
        if (pCharObj && pBeam->nSubObject2)
        {
            tgtGet_Sub_Object_Position(pCharObj, &tempObj1, pBeam->nSubObject2, 0, 0, 0);

            pBeam->pfEndLoc[0] = tempObj1.x = tempObj1.x - pBeam->pfStartLoc[0];
            pBeam->pfEndLoc[1] = tempObj1.y = tempObj1.y - pBeam->pfStartLoc[1];
            pBeam->pfEndLoc[2] = tempObj1.z = tempObj1.z - pBeam->pfStartLoc[2];

            pxMath_Normalize(pBeam->pfEndLoc, pBeam->pfEndLoc);

            if (!(pBeam->nFlags & 0x4000))
            {
                pBeam->pfEndLoc[0] *= 10000.0f;
                pBeam->pfEndLoc[1] *= 10000.0f;
                pBeam->pfEndLoc[2] *= 10000.0f;
            }
            else
            {
                pBeam->pfEndLoc[0] *= pBeam->fBeamLen;
                pBeam->pfEndLoc[1] *= pBeam->fBeamLen;
                pBeam->pfEndLoc[2] *= pBeam->fBeamLen;
            }

            pBeam->pfEndLoc[0] += pBeam->pfStartLoc[0];
            pBeam->pfEndLoc[1] += pBeam->pfStartLoc[1];
            pBeam->pfEndLoc[2] += pBeam->pfStartLoc[2];
        }
        else
        {
            pBeam->pfEndLoc[0] = pTgtObj->x;
            pBeam->pfEndLoc[1] = pTgtObj->y;
            pBeam->pfEndLoc[2] = pTgtObj->z;
        }
    }

    pBeam->pfEndLoc[3] = 1.0f;
    pBeam->pfStartLoc[3] = 1.0f;
}

int ollie_test = 2000;

/*
================
BeamSystem_Update

Moves every beam on by one frame: its lifetime, its position, and as its flags say its brightness (1 fades out, 2 fades in), its width
(4 grows, 8 shrinks) and its texture (0x10). A beam that is over is freed, and so is the object at its end
================
*/
void BeamSystem_Update()
{
    int flag;
    BEAM_OBJECT_DEF_t *pBeam;

    flag = 0;
    g_nNumBeams = 0;

    pBeam = (BEAM_OBJECT_DEF_t *) g_BeamArray.header.used;
    while (pBeam)
    {
        pBeam->beam.fLifetime -= 1.0f;

        if (pBeam->beam.fLifetime <= 0.0f)
        {
            pBeam->header.free = 1;
            if (pBeam->beam.pEffect)
            {
                pBeam->beam.pEffect->pBeam = NULL;
            }
            if (pBeam->beam.pEndObject)
            {
                ((GS_Object_Type *) pBeam->beam.pEndObject)->header.free = 1;
            }
            flag = 1;
        }
        else
        {
            g_nNumBeams++;

            BeamSystem_SetBeamLine(&pBeam->beam);

            if (pBeam->beam.nFlags & 1)
            {
                pBeam->beam.fAlpha -= pBeam->beam.nFadeSpeed * 0.01f;
                pBeam->beam.pnColor[3] = (int) pBeam->beam.fAlpha;
                pBeam->beam.pnColor2[3] = (int) pBeam->beam.fAlpha;

                if (pBeam->beam.pnColor[3] < 0)
                {
                    pBeam->beam.pnColor[3] = 0;

                    pBeam->header.free = 1;
                    if (pBeam->beam.pEffect)
                    {
                        pBeam->beam.pEffect->pBeam = NULL;
                    }
                    if (pBeam->beam.pEndObject)
                    {
                        ((GS_Object_Type *) pBeam->beam.pEndObject)->header.free = 1;
                    }
                    flag = 1;
                }
                if (pBeam->beam.pnColor2[3] < 0)
                {
                    pBeam->beam.pnColor2[3] = 0;

                    pBeam->header.free = 1;
                    if (pBeam->beam.pEffect)
                    {
                        pBeam->beam.pEffect->pBeam = NULL;
                    }
                    if (pBeam->beam.pEndObject)
                    {
                        ((GS_Object_Type *) pBeam->beam.pEndObject)->header.free = 1;
                    }
                    flag = 1;
                }
            }
            else if (pBeam->beam.nFlags & 2)
            {
                pBeam->beam.fAlpha += pBeam->beam.nFadeSpeed * 0.01f;
                pBeam->beam.pnColor[3] = (int) pBeam->beam.fAlpha;
                pBeam->beam.pnColor2[3] = (int) pBeam->beam.fAlpha;

                if (pBeam->beam.pnColor[3] > 128)
                {
                    pBeam->beam.pnColor[3] = 128;
                }
                if (pBeam->beam.pnColor2[3] > 128)
                {
                    pBeam->beam.pnColor2[3] = 128;
                }
            }

            if (pBeam->beam.nFlags & 4)
            {
                pBeam->beam.fSize += pBeam->beam.fScale;

                if (pBeam->beam.fSizeLimit != 0.0f)
                {
                    if (pBeam->beam.fSize > pBeam->beam.fSizeLimit)
                    {
                        pBeam->beam.fSize = pBeam->beam.fSizeLimit;
                    }
                }
            }
            else if (pBeam->beam.nFlags & 8)
            {
                pBeam->beam.fSize -= pBeam->beam.fScale;

                if (pBeam->beam.fSizeLimit != 0.0f)
                {
                    if (pBeam->beam.fSize < pBeam->beam.fSizeLimit)
                    {
                        pBeam->beam.fSize = pBeam->beam.fSizeLimit;
                    }
                }
                else if (pBeam->beam.fSize < 0.0f)
                {
                    pBeam->beam.fSize = 0.0f;

                    pBeam->header.free = 1;
                    if (pBeam->beam.pEffect)
                    {
                        pBeam->beam.pEffect->pBeam = NULL;
                    }
                    if (pBeam->beam.pEndObject)
                    {
                        ((GS_Object_Type *) pBeam->beam.pEndObject)->header.free = 1;
                    }
                    flag = 1;
                }
            }

            if (pBeam->beam.nFlags & 0x10)
            {
                pBeam->beam.fScrollXAcc += pBeam->beam.fScrollX;
                pBeam->beam.fScrollYAcc += pBeam->beam.fScrollY;
            }
        }

        // a beam that something has stopped (0x4000) gets its full length back after a while, or fades out
        if ((pBeam->beam.nFlags & 0x4000) && pBeam->beam.nHitBeamTime)
        {
            pBeam->beam.nHitBeamTime--;

            if (pBeam->beam.nHitBeamTime == 0)
            {
                if (pBeam->beam.nHitFadef == 0)
                {
                    pBeam->beam.nFlags &= ~0x4000;
                }
                else
                {
                    pBeam->beam.nFlags |= 1;
                    pBeam->beam.nFadeSpeed = ollie_test;
                }
            }
        }

        pBeam = (BEAM_OBJECT_DEF_t *) pBeam->header.next;
    }

    if (flag)
    {
        pBeam = (BEAM_OBJECT_DEF_t *) g_BeamArray.header.used;
        while (pBeam)
        {
            if (!pBeam->header.free)
            {
                pBeam->beam.nFlags &= ~0x1000;
            }
            pBeam = (BEAM_OBJECT_DEF_t *) pBeam->header.next;
        }
    }
}

/*
================
func_00116108

Frees all beams, and the objects at their ends
================
*/
void func_00116108()
{
    BEAM_OBJECT_DEF_t *pBeam;

    for (pBeam = (BEAM_OBJECT_DEF_t *) g_BeamArray.header.used; pBeam; pBeam = (BEAM_OBJECT_DEF_t *) pBeam->header.next)
    {
        pBeam->header.free = 1;

        if (pBeam->beam.pEffect)
        {
            pBeam->beam.pEffect->pBeam = NULL;
        }
        if (pBeam->beam.pEndObject)
        {
            ((GS_Object_Type *) pBeam->beam.pEndObject)->header.free = 1;
        }
    }
}

/*
================
BeamSystem_ResetStartObjectIterator

Lets the next two functions begin at the first beam again
================
*/
void BeamSystem_ResetStartObjectIterator()
{
    g_pBeamItr = (BEAM_OBJECT_DEF_t *) g_BeamArray.header.used;
}

/*
================
BeamSystem_GetBeamByStartObject

The next beam that starts at this object. NULL when there are no more
================
*/
beamdesc_t *BeamSystem_GetBeamByStartObject(void *pObject)
{
    beamdesc_t *pBeam = NULL;

    while (g_pBeamItr)
    {
        if (g_pBeamItr->beam.pStartObject == pObject)
        {
            pBeam = &g_pBeamItr->beam;
            g_pBeamItr = (BEAM_OBJECT_DEF_t *) g_pBeamItr->header.next;
            break;
        }
        g_pBeamItr = (BEAM_OBJECT_DEF_t *) g_pBeamItr->header.next;
    }

    return pBeam;
}

/*
================
BeamSystem_GetBeamByNonStartObject

The next beam that starts at another object than this. NULL when there are no more
================
*/
beamdesc_t *BeamSystem_GetBeamByNonStartObject(void *pObject)
{
    beamdesc_t *pBeam = NULL;

    while (g_pBeamItr)
    {
        if (g_pBeamItr->beam.pStartObject != pObject)
        {
            pBeam = &g_pBeamItr->beam;
            g_pBeamItr = (BEAM_OBJECT_DEF_t *) g_pBeamItr->header.next;
            break;
        }
        g_pBeamItr = (BEAM_OBJECT_DEF_t *) g_pBeamItr->header.next;
    }

    return pBeam;
}

/*
================
BeamSystem_ActiveBeams
================
*/
bool BeamSystem_ActiveBeams()
{
    return g_BeamArray.header.used != NULL;
}
