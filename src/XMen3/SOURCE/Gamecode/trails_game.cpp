// trails_game.cpp -- the trails that limbs and weapons draw behind them: which points they have

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

#define TRAIL_OFFSETS 1    // our name; how many of the last places of its two parts a trail keeps: pOffset_Out and pOffset_Inn

_TR_Trail g_TR_Trail[2][12];
int g_Last_Frames_Camera_f;     // 1: no scripted camera runs, 2: one does
short g_Sub_Char_Trail_RGBS[NUM_CHARACTERS][LAST_TRAIL_SUB_TYPE][12][2][3];     // a colour for each trail of a costume, or -1

/*
================
TR_Build_Trails

Adds this frame's points to all active trails of both fighters. iBuilt_f says whether a trail can be drawn
================
*/
void TR_Build_Trails()
{
    int ii;
    int jj;

    for (jj = 0; jj < MAX_PLAYERS; jj++)
    {
        TR_Kill_Trail(g_TR_Trail[jj], jj);

        for (ii = 0; ii < 12; ii++)
        {
            if (g_TR_Trail[jj][ii].Trail_Data.iActive_f)
            {
                if (TR_Make_Trail(&g_TR_Trail[jj][ii], &G_Objects[jj + 1]))
                {
                    g_TR_Trail[jj][ii].Trail_Data.iBuilt_f = 1;
                }
                else
                {
                    g_TR_Trail[jj][ii].Trail_Data.iBuilt_f = 0;
                }
            }
        }
    }
}

/*
================
TR_Make_Trail

Adds the points of this frame to a trail: an outer and an inner one, each at a part of the body. Once it has three, five more points
on a curve lead up to them. False until TRAIL_OFFSETS places are kept, which is at once
================
*/
bool TR_Make_Trail(TR_TRAIL *pTrail, G_Object_Type *pObject)
{
    int ii;
    int jj;
    int iNum_Points;
    int iNum_Points_Inn = 0;
    int iIndex;
    GS_Object_Type pObj_Out;
    GS_Object_Type pObj_Inn;

    if (pObject->flipped_f)
    {
        tgtGet_Sub_Object_Position(pObject, &pObj_Out, pTrail->Trail_Data.iBody_Part_Flip[0], -pTrail->Trail_Data.fPart_Offset_Out[0],
                pTrail->Trail_Data.fPart_Offset_Out[1], pTrail->Trail_Data.fPart_Offset_Out[2]);

        tgtGet_Sub_Object_Position(pObject, &pObj_Inn, pTrail->Trail_Data.iBody_Part_Flip[1], -pTrail->Trail_Data.fPart_Offset_Inn[0],
                pTrail->Trail_Data.fPart_Offset_Inn[1], pTrail->Trail_Data.fPart_Offset_Inn[2]);
    }
    else
    {
        tgtGet_Sub_Object_Position(pObject, &pObj_Out, pTrail->Trail_Data.iBody_Part[0], pTrail->Trail_Data.fPart_Offset_Out[0],
                pTrail->Trail_Data.fPart_Offset_Out[1], pTrail->Trail_Data.fPart_Offset_Out[2]);

        tgtGet_Sub_Object_Position(pObject, &pObj_Inn, pTrail->Trail_Data.iBody_Part[1], pTrail->Trail_Data.fPart_Offset_Inn[0],
                pTrail->Trail_Data.fPart_Offset_Inn[1], pTrail->Trail_Data.fPart_Offset_Inn[2]);
    }

    pTrail->Trail_Data.iOffset_Index++;
    pTrail->Trail_Data.iOffset_Index %= TRAIL_OFFSETS;

    pTrail->pOffset_Out[pTrail->Trail_Data.iOffset_Index].pfVerts[0] = pObj_Out.x;
    pTrail->pOffset_Out[pTrail->Trail_Data.iOffset_Index].pfVerts[1] = pObj_Out.y;
    pTrail->pOffset_Out[pTrail->Trail_Data.iOffset_Index].pfVerts[2] = pObj_Out.z;

    pTrail->pOffset_Inn[pTrail->Trail_Data.iOffset_Index].pfVerts[0] = pObj_Inn.x;
    pTrail->pOffset_Inn[pTrail->Trail_Data.iOffset_Index].pfVerts[1] = pObj_Inn.y;
    pTrail->pOffset_Inn[pTrail->Trail_Data.iOffset_Index].pfVerts[2] = pObj_Inn.z;

    if (pTrail->Trail_Data.iOffset_Count < TRAIL_OFFSETS - 1)
    {
        pTrail->Trail_Data.iOffset_Count++;
        return false;
    }

    iIndex = pTrail->Trail_Data.iOffset_Index + 1;
    iIndex %= TRAIL_OFFSETS;

    if (pTrail->Trail_Data.iCount >= 3)
    {
        iNum_Points = TR_Get_Smooth_Curve(pTrail, pTrail->pOut, &pTrail->pOffset_Out[iIndex], pTrail->pBuff_Out);
        iNum_Points_Inn = TR_Get_Smooth_Curve(pTrail, pTrail->pInn, &pTrail->pOffset_Inn[iIndex], pTrail->pBuff_Inn);
    }
    else
    {
        iNum_Points = 0;
    }

    if (iNum_Points != iNum_Points_Inn)
    {
        iNum_Points = 0;
    }

    if (iNum_Points)
    {
        // the curve takes the place of the last two points
        for (jj = 0; jj < 2; jj++)
        {
            if (pTrail->Trail_Data.iCount < 200 && pTrail->Trail_Data.iCount > 0)
            {
                pTrail->Trail_Data.iCount--;
            }
            else if (pTrail->Trail_Data.iStart > 0)
            {
                pTrail->Trail_Data.iStart--;
            }
            else if (pTrail->Trail_Data.iCount >= 200 && pTrail->Trail_Data.iStart == 0)
            {
                pTrail->Trail_Data.iCount--;
            }
        }

        for (ii = 0; ii < iNum_Points; ii++)
        {
            TR_Add_Vert(pTrail, &pTrail->pBuff_Out[ii], &pTrail->pBuff_Inn[ii]);
        }
    }

    TR_Add_Vert(pTrail, &pTrail->pOffset_Out[iIndex], &pTrail->pOffset_Inn[iIndex]);
    return true;
}

/*
================
TR_Get_Smooth_Curve

Puts five points of the Bezier curve that the last three points of the trail and pPoint4 make into pBuff. Gives their number
================
*/
int TR_Get_Smooth_Curve(TR_TRAIL *pTrail, TR_VERTS *pPoints, TR_VERTS *pPoint4, TR_VERTS *pBuff)
{
    int ii;
    int jj;
    int kk;
    int iCount;
    int iStart;
    float pfPoint[4][3];
    float dVal_1;
    float dVal_2;
    float dVal_3;
    float dPercent;

    for (ii = 0; ii < 3; ii++)
    {
        iCount = pTrail->Trail_Data.iCount;
        iStart = pTrail->Trail_Data.iStart;

        for (jj = 2; jj >= 0; jj--)
        {
            if (iCount < 200 && iCount > 0)
            {
                pfPoint[jj][ii] = pPoints[iCount - 1].pfVerts[ii];
                iCount--;
            }
            else if (iStart > 0)
            {
                pfPoint[jj][ii] = pPoints[iStart - 1].pfVerts[ii];
                iStart--;
            }
            else if (iCount >= 200 && iStart == 0)
            {
                pfPoint[jj][ii] = pPoints[iCount - 1].pfVerts[ii];
                iCount--;
            }
            else
            {
                pfPoint[jj][ii] = pPoints[0].pfVerts[ii];
            }
        }

        pfPoint[3][ii] = pPoint4->pfVerts[ii];
    }

    for (kk = 0; kk < 5; kk++)
    {
        dPercent = (kk + 1.0f) * (1.0f / 6.0f);
        dVal_1 = 1.0f - dPercent;
        dVal_2 = dVal_1 * dVal_1 * dVal_1;
        dVal_3 = dPercent * dPercent * dPercent;

        pBuff[kk].pfVerts[0] = (dVal_2 * pfPoint[0][0]) +
                               (3.0f * dPercent * dVal_1 * dVal_1 * pfPoint[1][0]) +
                               (3.0f * dPercent * dPercent * dVal_1 * pfPoint[2][0]) +
                               (dVal_3 * pfPoint[3][0]);

        pBuff[kk].pfVerts[1] = (dVal_2 * pfPoint[0][1]) +
                               (3.0f * dPercent * dVal_1 * dVal_1 * pfPoint[1][1]) +
                               (3.0f * dPercent * dPercent * dVal_1 * pfPoint[2][1]) +
                               (dVal_3 * pfPoint[3][1]);

        pBuff[kk].pfVerts[2] = (dVal_2 * pfPoint[0][2]) +
                               (3.0f * dPercent * dVal_1 * dVal_1 * pfPoint[1][2]) +
                               (3.0f * dPercent * dPercent * dVal_1 * pfPoint[2][2]) +
                               (dVal_3 * pfPoint[3][2]);
    }

    return kk;
}

/*
================
TR_Add_Vert

Adds a pair of points to a trail. It has room for 200; after that the oldest are replaced
================
*/
void TR_Add_Vert(TR_TRAIL *pTrail, TR_VERTS *pOut, TR_VERTS *pInn)
{
    if (pTrail->Trail_Data.iCount < 200)
    {
        pTrail->pOut[pTrail->Trail_Data.iCount].pfVerts[0] = pOut->pfVerts[0];
        pTrail->pOut[pTrail->Trail_Data.iCount].pfVerts[1] = pOut->pfVerts[1];
        pTrail->pOut[pTrail->Trail_Data.iCount].pfVerts[2] = pOut->pfVerts[2];

        pTrail->pInn[pTrail->Trail_Data.iCount].pfVerts[0] = pInn->pfVerts[0];
        pTrail->pInn[pTrail->Trail_Data.iCount].pfVerts[1] = pInn->pfVerts[1];
        pTrail->pInn[pTrail->Trail_Data.iCount].pfVerts[2] = pInn->pfVerts[2];

        pTrail->Trail_Data.iCount++;
        pTrail->Trail_Data.iStart = 0;
    }
    else
    {
        pTrail->pOut[pTrail->Trail_Data.iStart].pfVerts[0] = pOut->pfVerts[0];
        pTrail->pOut[pTrail->Trail_Data.iStart].pfVerts[1] = pOut->pfVerts[1];
        pTrail->pOut[pTrail->Trail_Data.iStart].pfVerts[2] = pOut->pfVerts[2];

        pTrail->pInn[pTrail->Trail_Data.iStart].pfVerts[0] = pInn->pfVerts[0];
        pTrail->pInn[pTrail->Trail_Data.iStart].pfVerts[1] = pInn->pfVerts[1];
        pTrail->pInn[pTrail->Trail_Data.iStart].pfVerts[2] = pInn->pfVerts[2];

        if (pTrail->Trail_Data.iStart >= 199)
        {
            pTrail->Trail_Data.iStart = 0;
        }
        else
        {
            pTrail->Trail_Data.iStart++;
        }
    }
}

/*
================
func_0017C8C0

Ends all trails of both fighters
================
*/
void func_0017C8C0()
{
    int ii;
    int jj;

    for (jj = 0; jj < MAX_PLAYERS; jj++)
    {
        for (ii = 0; ii < 12; ii++)
        {
            g_TR_Trail[jj][ii].Trail_Data.iActive_f = 0;
        }
    }
}

/*
================
TR_Kill_Trail

Ends the trails of both fighters when a scripted camera begins, and those of this one when it lands. Trails that are to go fade
faster in each frame
================
*/
void TR_Kill_Trail(TR_TRAIL *pTrail, int iPlayer)
{
    int ii;
    int jj;
    G_Object_Type *pObject;

    pObject = &G_Objects[iPlayer + 1];

    if (g_Last_Frames_Camera_f == 1 && CCC_p != NULL)
    {
        for (jj = 0; jj < MAX_PLAYERS; jj++)
        {
            for (ii = 0; ii < 12; ii++)
            {
                g_TR_Trail[jj][ii].Trail_Data.iActive_f = 0;
            }
        }
        g_Last_Frames_Camera_f = 2;
    }
    else if (CCC_p != NULL)
    {
        g_Last_Frames_Camera_f = 2;
    }
    else
    {
        g_Last_Frames_Camera_f = 1;
    }

    if (pObject->animation_info.current_animation == moves_to_anims[pObject->character_type][LAND_MOVE] || pObject->current_move == LAND_MOVE)
    {
        for (ii = 0; ii < 12; ii++)
        {
            g_TR_Trail[iPlayer][ii].Trail_Data.iActive_f = 0;
        }
    }

    for (ii = 0; ii < 12; ii++)
    {
        if (pTrail[ii].Trail_Data.iKill_f & 1)
        {
            pTrail[ii].Trail_Data.iDecay_Delay = 0;
            pTrail[ii].Trail_Data.iDecay_Amount += 10;
        }
    }
}

/*
================
func_0017CAA0

Forgets the colours that the trails of a fighter's costume have. player is 0 or 1
================
*/
void func_0017CAA0(int player)
{
    G_Object_Type *object_p = &G_Objects[player + 1];           // our names
    int character_type = object_p->character_type;
    int character_sub_type = object_p->character_sub_type;

    for (int i = 0; i < 12; i++)
    {
        g_Sub_Char_Trail_RGBS[character_type][character_sub_type][i][TR_INNER][0] = -1;
        g_Sub_Char_Trail_RGBS[character_type][character_sub_type][i][TR_INNER][1] = -1;
        g_Sub_Char_Trail_RGBS[character_type][character_sub_type][i][TR_INNER][2] = -1;
        g_Sub_Char_Trail_RGBS[character_type][character_sub_type][i][TR_OUTER][0] = -1;
        g_Sub_Char_Trail_RGBS[character_type][character_sub_type][i][TR_OUTER][1] = -1;
        g_Sub_Char_Trail_RGBS[character_type][character_sub_type][i][TR_OUTER][2] = -1;
    }
}
