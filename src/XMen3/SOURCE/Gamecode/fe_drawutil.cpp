// fe_drawutil.cpp -- plays the animations of feAnimInit.cpp, with which the objects of the menus come in and go out
// The objects are parts of the front end's model. All of this is left over: only SetupSubObjAnim still has callers, and it starts animations that
// nothing moves on. What is seen of the menus are sprites and the meshes of feMeshProc.cpp

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

_ScreenTransInfo g_ScreenTransInfo = { false, true };

// The objects of each menu, up to the entry with -1. The numbers in the middle are OBJ_ANIM_ bits (names.h). Only 0x2 has an effect here, OBJ_ANIM_SHOWN
_SubObjCtrlInfo g_SubObjCtrlInTitle[1] = {
    { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInMain[10] = {
    { 82, 0x2, false }, { 2, 0xB00, false }, { 4, 0x800, false }, { 5, 0x800, false }, { 6, 0x800, false },
    { 7, 0x800, false }, { 8, 0x800, false }, { 9, 0x800, false }, { 10, 0x800, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInVers[30] = {
    { 82, 0x2, false }, { 166, 0x80, false }, { 75, 0x80, false }, { 19, 0x80, false }, { 26, 0x80, false },
    { 32, 0x300, false }, { 33, 0x300, false }, { 31, 0x300, false }, { 34, 0x300, false }, { 36, 0x300, false },
    { 37, 0x300, false }, { 35, 0x300, false }, { 38, 0x300, false }, { 27, 0x300, false }, { 30, 0x300, false },
    { 28, 0x300, false }, { 29, 0x300, false }, { 40, 0x300, false }, { 41, 0x300, false }, { 39, 0x300, false },
    { 42, 0x300, false }, { 45, 0x300, false }, { 44, 0x300, false }, { 46, 0x300, false }, { 43, 0x300, false },
    { 49, 0x300, false }, { 48, 0x300, false }, { 50, 0x300, false }, { 47, 0x300, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInArcade[30] = {
    { 82, 0x2, false }, { 3, 0x80, false }, { 1, 0x80, false }, { 75, 0x80, false }, { 26, 0x80, false },
    { 32, 0x300, false }, { 33, 0x300, false }, { 31, 0x300, false }, { 34, 0x300, false }, { 36, 0x300, false },
    { 37, 0x300, false }, { 35, 0x300, false }, { 38, 0x300, false }, { 27, 0x300, false }, { 30, 0x300, false },
    { 28, 0x300, false }, { 29, 0x300, false }, { 40, 0x300, false }, { 41, 0x300, false }, { 39, 0x300, false },
    { 42, 0x300, false }, { 45, 0x300, false }, { 44, 0x300, false }, { 46, 0x300, false }, { 43, 0x300, false },
    { 49, 0x300, false }, { 48, 0x300, false }, { 50, 0x300, false }, { 47, 0x300, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInSurvival[30] = {
    { 82, 0x2, false }, { 3, 0x80, false }, { 1, 0x80, false }, { 75, 0x80, false }, { 26, 0x80, false },
    { 32, 0x300, false }, { 33, 0x300, false }, { 31, 0x300, false }, { 34, 0x300, false }, { 36, 0x300, false },
    { 37, 0x300, false }, { 35, 0x300, false }, { 38, 0x300, false }, { 27, 0x300, false }, { 30, 0x300, false },
    { 28, 0x300, false }, { 29, 0x300, false }, { 40, 0x300, false }, { 41, 0x300, false }, { 39, 0x300, false },
    { 42, 0x300, false }, { 45, 0x300, false }, { 44, 0x300, false }, { 46, 0x300, false }, { 43, 0x300, false },
    { 49, 0x300, false }, { 48, 0x300, false }, { 50, 0x300, false }, { 47, 0x300, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInPractice[30] = {
    { 82, 0x2, false }, { 3, 0x80, false }, { 1, 0x80, false }, { 75, 0x80, false }, { 26, 0x80, false },
    { 32, 0x300, false }, { 33, 0x300, false }, { 31, 0x300, false }, { 34, 0x300, false }, { 36, 0x300, false },
    { 37, 0x300, false }, { 35, 0x300, false }, { 38, 0x300, false }, { 27, 0x300, false }, { 30, 0x300, false },
    { 28, 0x300, false }, { 29, 0x300, false }, { 40, 0x300, false }, { 41, 0x300, false }, { 39, 0x300, false },
    { 42, 0x300, false }, { 45, 0x300, false }, { 44, 0x300, false }, { 46, 0x300, false }, { 43, 0x300, false },
    { 49, 0x300, false }, { 48, 0x300, false }, { 50, 0x300, false }, { 47, 0x300, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInArena[29] = {
    { 82, 0x2, false }, { 25, 0x80, false }, { 102, 0x80, false }, { 103, 0x80, false }, { 157, 0x80, false },
    { 139, 0x80, false }, { 121, 0x80, false }, { 122, 0x80, false }, { 123, 0x80, false }, { 124, 0x80, false },
    { 125, 0x80, false }, { 126, 0x80, false }, { 127, 0x80, false }, { 128, 0x80, false }, { 129, 0x80, false },
    { 130, 0x80, false }, { 131, 0x80, false }, { 132, 0x80, false }, { 133, 0x80, false }, { 134, 0x80, false },
    { 135, 0x80, false }, { 136, 0x80, false }, { 137, 0x80, false }, { 138, 0x80, false }, { 140, 0x80, false },
    { 141, 0x80, false }, { 142, 0x80, false }, { 143, 0x80, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInText[8] = {
    { 82, 0x2, false }, { 2, 0x80, false }, { 14, 0x800, false }, { 15, 0x800, false }, { 16, 0x800, false },
    { 17, 0x800, false }, { 18, 0x800, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInAudio[4] = {
    { 82, 0x2, false }, { 2, 0x80, false }, { 20, 0x800, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInCcfg[4] = {
    { 82, 0x2, false }, { 23, 0x800, false }, { 120, 0x800, false }, { -1, 0, true }
};
_SubObjCtrlInfo g_SubObjCtrlInScrAdj[4] = {
    { 82, 0x2, false }, { 2, 0x80, false }, { 21, 0x800, false }, { -1, 0, true }
};

// The animations of each menu. From option to memory the places are those of g_cMenuName, one more than menu_id: the cerebro menu has been taken out
// of the menus, but not out of this table
_SubObjCtrlInMenu g_SubObjCtrlInfo[20] = {
    { true, false, g_SubObjCtrlInTitle, NULL, NULL },                                               // title
    { true, true, g_SubObjCtrlInMain, feMainMenuAnimInInit, feMainMenuAnimOutInit },                // main
    { true, true, g_SubObjCtrlInVers, NULL, NULL },                                                 // story
    { true, true, g_SubObjCtrlInArcade, feArcadeMenuAnimInInit, feArcadeMenuAnimOutInit },          // arcade
    { true, true, g_SubObjCtrlInVers, feVersusMenuAnimInInit, feVersusMenuAnimOutInit },            // versus
    { true, true, g_SubObjCtrlInSurvival, feSurvivalMenuAnimInInit, feVersusMenuAnimOutInit },      // survival
    { true, true, g_SubObjCtrlInPractice, fePracticeMenuAnimInInit, fePracticeMenuAnimOutInit },    // academy
    { false, false, NULL, NULL, NULL },                                                             // cerebro
    { true, true, g_SubObjCtrlInText, feOptionMenuAnimInInit, feOptionMenuAnimOutInit },            // option
    { true, true, g_SubObjCtrlInAudio, feAudioMenuAnimInInit, feAudioMenuAnimOutInit },             // audio
    { true, true, g_SubObjCtrlInScrAdj, feScrAdjMenuAnimInInit, feScrAdjMenuAnimOutInit },          // screen
    { true, true, g_SubObjCtrlInCcfg, feCtrlMenuAnimInInit, feCtrlMenuAnimOutInit },                // control
    { true, true, g_SubObjCtrlInText, feRecordsMenuAnimOutInit, feRecordsMenuAnimOutInit },         // records
    { true, true, g_SubObjCtrlInText, NULL, NULL },                                                 // result
    { true, true, g_SubObjCtrlInText, feMcMenuAnimInInit, feMcMenuAnimOutInit },                    // memory
    { true, true, g_SubObjCtrlInArena, NULL, NULL },
    { true, true, g_SubObjCtrlInArena, feArenaMenuAnimInInit, feArenaMenuAnimOutInit },             // arena
    { true, true, g_SubObjCtrlInArena, NULL, NULL },
    { true, true, g_SubObjCtrlInText, NULL, NULL },
    { true, true, g_SubObjCtrlInText, NULL, NULL }
};

_SubObjAnimInfo g_SubObjAnimInfo[169];     // the animation that each object is in

/*
================
SetScreenTransitionFlag

Says whether a menu is coming in or going out
================
*/
void SetScreenTransitionFlag(bool bFlag)
{
    g_ScreenTransInfo.bScreenTransition = bFlag;

    if (!bFlag)
    {
        g_bSwitchCharHead = false;
        g_bSwitchArena = false;
    }
}

/*
================
IsScreenTransition
================
*/
bool IsScreenTransition()
{
    return g_ScreenTransInfo.bScreenTransition;
}

/*
================
InitFeSubObj

Gives every mesh of the front end's model an object, and notes where it stands and how it is turned
================
*/
void InitFeSubObj()
{
    int i;
    GS_Object_Type *pGsObj;

    AllocateArenaSubsMemory();
    set_arena_general_info();

    for (i = 0; i < 169; i++)
    {
        g_SubObjAnimInfo[i].pSubObj = NULL;
        g_SubObjAnimInfo[i].iSubObjId = -1;
        g_SubObjAnimInfo[i].iSplineId = -1;
        g_SubObjAnimInfo[i].iTotalFrame = 0;
    }

    InitObjSplineAnimData();

    for (i = 0; i < 169; i++)
    {
        if (g_SubObjAnimInfo[i].iSubObjId == -1)
        {
            continue;
        }

        if (g_SubObjAnimInfo[i].iSubObjId < 0 || g_SubObjAnimInfo[i].iSubObjId >= 169)
        {
            continue;
        }

        pGsObj = GetAvailableObject();
        g_SubObjAnimInfo[i].pSubObj = pGsObj;

        pGsObj->xs = 4096.0f;
        pGsObj->ys = 4096.0f;
        pGsObj->zs = 4096.0f;
        pGsObj->red = 255;
        pGsObj->green = 255;
        pGsObj->blue = 255;

        tgtGet_Sub_Object_Position((tgt_Object_Type *) gs_background_p, (tgt_Object_Type *) pGsObj, i, 0, 0, 0);

        g_SubObjAnimInfo[i].xStart = pGsObj->x;
        g_SubObjAnimInfo[i].yStart = pGsObj->y;
        g_SubObjAnimInfo[i].zStart = pGsObj->z;

        tgtGet_Sub_Object_Rotation((tgt_Object_Type *) gs_background_p, (tgt_Object_Type *) pGsObj, i);

        g_SubObjAnimInfo[i].xRot = pGsObj->xr;
        g_SubObjAnimInfo[i].yRot = pGsObj->yr;
        g_SubObjAnimInfo[i].zRot = pGsObj->zr;
    }
}

/*
================
UpdateFeSubObj

Moves the animations of all objects on by one frame. When none is left, the transition is over
================
*/
void UpdateFeSubObj()
{
    int i;
    GS_Object_Type *pSubObj;
    int iSubObjId;
    int iSplineId;
    GAME_CHUNK_SPLINE *pSpline;
    int iCurrFrame;
    int iFrame;
    int iAnimFlags;
    int iStartFrame;
    int iEndFrame;
    int iTotalAnimObj = 0;
    _SubObjAnimInfo *pObjAnimInfo;
    pxMatrix44 objMatrix;

    for (i = 0; i < 169; i++)
    {
        if (!g_SubObjAnimInfo[i].pSubObj)
        {
            continue;
        }

        // It is hidden for good
        if (g_SubObjAnimInfo[i].animFlags & OBJ_ANIM_GONE)
        {
            continue;
        }

        pObjAnimInfo = &g_SubObjAnimInfo[i];

        iCurrFrame = pObjAnimInfo->iCurrFrame++;
        iFrame = pObjAnimInfo->iTotalFrame;

        iAnimFlags = pObjAnimInfo->animFlags;

        // Vanish at the start frame
        if (pObjAnimInfo->animFlags & OBJ_ANIM_HIDE)
        {
            iTotalAnimObj++;

            iStartFrame = pObjAnimInfo->hide_Frame;

            if (iCurrFrame == iStartFrame)
            {
                SetSubsHiddenFlag(i, 2);

                pObjAnimInfo->animFlags &= ~OBJ_ANIM_HIDE;
                pObjAnimInfo->animFlags |= OBJ_ANIM_GONE;
                continue;
            }
        }

        // Along the spline
        if (iAnimFlags & OBJ_ANIM_SPLINE)
        {
            iTotalAnimObj++;

            pSubObj = pObjAnimInfo->pSubObj;
            iSubObjId = pObjAnimInfo->iSubObjId;
            iSplineId = pObjAnimInfo->iSplineId;

            iStartFrame = pObjAnimInfo->spline_StartFrame;
            iEndFrame = pObjAnimInfo->spline_EndFrame;

            if (iCurrFrame >= iEndFrame)
            {
                pObjAnimInfo->animFlags &= ~OBJ_ANIM_SPLINE;
            }

            if (iCurrFrame == iStartFrame)
            {
                SetSubsHiddenFlag(i, ~3);
            }

            if (iSubObjId < 0 || iSubObjId >= 170)
            {
                pObjAnimInfo->animFlags &= ~OBJ_ANIM_SPLINE;
                continue;
            }

            if (iSplineId < 0 || iSplineId >= 170)
            {
                pObjAnimInfo->animFlags &= ~OBJ_ANIM_SPLINE;
                continue;
            }

            if (iCurrFrame >= iStartFrame)
            {
                pSpline = Spline_GetSplineForChunkID(iSplineId);

                ObjSplineTranslateGS(iCurrFrame - iStartFrame, iEndFrame - iStartFrame, pSpline, pSubObj, iAnimFlags,
                        i);
            }
        }

        // Turn without end; that doesn't count as a transition
        if (pObjAnimInfo->animFlags & OBJ_ANIM_SPIN_Y)
        {
            pSubObj = pObjAnimInfo->pSubObj;

            pSubObj->yr += pObjAnimInfo->yRot;
            pSubObj->yr = (int) pSubObj->yr % 4096;

            tgtSet_Sub_Object_Rotation((tgt_Object_Type *) gs_background_p, (tgt_Object_Type *) pSubObj, i);
        }

        if (pObjAnimInfo->animFlags & OBJ_ANIM_SPIN_X)
        {
            pSubObj = pObjAnimInfo->pSubObj;

            pSubObj->xr += pObjAnimInfo->xRot;
            pSubObj->xr = (int) pSubObj->xr % 4096;

            tgtSet_Sub_Object_Rotation((tgt_Object_Type *) gs_background_p, (tgt_Object_Type *) pSubObj, i);
        }

        if (pObjAnimInfo->animFlags & OBJ_ANIM_SPIN_Z)
        {
            pSubObj = pObjAnimInfo->pSubObj;

            pSubObj->zr += pObjAnimInfo->zRot;
            pSubObj->zr = (int) pSubObj->zr % 4096;

            tgtSet_Sub_Object_Rotation((tgt_Object_Type *) gs_background_p, (tgt_Object_Type *) pSubObj, i);
        }

        // Grow or shrink in width
        if (pObjAnimInfo->animFlags & OBJ_ANIM_SCALE_X)
        {
            iTotalAnimObj++;

            iStartFrame = pObjAnimInfo->xScale_StartFrame;
            iEndFrame = pObjAnimInfo->xScale_EndFrame;

            if (iCurrFrame == iStartFrame + 1)
            {
                SetSubsHiddenFlag(i, ~3);
            }

            pSubObj = pObjAnimInfo->pSubObj;

            if (iCurrFrame > iEndFrame)
            {
                tgtGet_Sub_Object_Matrix((tgt_Object_Type *) gs_background_p, &objMatrix, i);
                pObjAnimInfo->animFlags &= ~OBJ_ANIM_SCALE_X;
                continue;
            }

            if (iCurrFrame >= iStartFrame)
            {
                tgtGet_Sub_Object_Matrix((tgt_Object_Type *) gs_background_p, &objMatrix, i);

                if (pObjAnimInfo->animFlags & OBJ_ANIM_BACK)
                {
                    objMatrix[0][0] = 1.0f - pObjAnimInfo->xScale * (iCurrFrame - iStartFrame);

                    if (iCurrFrame >= iEndFrame)
                    {
                        SetSubsHiddenFlag(i, 2);
                    }
                }
                else
                {
                    objMatrix[0][0] = pObjAnimInfo->xScale * (iCurrFrame - iStartFrame);
                }

                tgtSet_Sub_Object_Matrix((tgt_Object_Type *) gs_background_p, &objMatrix, i);
            }
        }

        // And in height
        if (pObjAnimInfo->animFlags & OBJ_ANIM_SCALE_Y)
        {
            iTotalAnimObj++;

            iStartFrame = pObjAnimInfo->yScale_StartFrame;
            iEndFrame = pObjAnimInfo->yScale_EndFrame;

            if (iCurrFrame == iStartFrame + 1)
            {
                SetSubsHiddenFlag(i, ~3);
            }

            pSubObj = pObjAnimInfo->pSubObj;

            if (iCurrFrame > iEndFrame)
            {
                tgtGet_Sub_Object_Matrix((tgt_Object_Type *) gs_background_p, &objMatrix, i);
                pObjAnimInfo->animFlags &= ~OBJ_ANIM_SCALE_Y;
                continue;
            }

            if (iCurrFrame >= iStartFrame)
            {
                tgtGet_Sub_Object_Matrix((tgt_Object_Type *) gs_background_p, &objMatrix, i);

                // BUG: this is the step of the width. SetObjAnimData gives both the same in every call
                if (pObjAnimInfo->animFlags & OBJ_ANIM_BACK)
                {
                    objMatrix[1][1] = 1.0f - pObjAnimInfo->xScale * (iCurrFrame - iStartFrame);

                    if (iCurrFrame >= iEndFrame)
                    {
                        SetSubsHiddenFlag(i, 2);
                    }
                }
                else
                {
                    objMatrix[1][1] = pObjAnimInfo->xScale * (iCurrFrame - iStartFrame);
                }

                tgtSet_Sub_Object_Matrix((tgt_Object_Type *) gs_background_p, &objMatrix, i);
            }
        }

        // Turn about x, beginning at three quarters of a turn
        if (pObjAnimInfo->animFlags & OBJ_ANIM_TURN_X)
        {
            iTotalAnimObj++;

            pSubObj = pObjAnimInfo->pSubObj;
            iStartFrame = pObjAnimInfo->xRot_StartFrame;
            iEndFrame = pObjAnimInfo->xRot_EndFrame;

            if (iCurrFrame == iStartFrame)
            {
                SetSubsHiddenFlag(i, ~3);
                pSubObj->xr = 3072.0f;
            }

            if (iCurrFrame >= iFrame)
            {
                continue;
            }

            if (iCurrFrame >= iEndFrame)
            {
                pObjAnimInfo->animFlags &= ~OBJ_ANIM_TURN_X;
            }

            if (iCurrFrame >= iStartFrame)
            {
                pSubObj->xr += pObjAnimInfo->xRot;
                pSubObj->xr = (int) pSubObj->xr % 4096;

                tgtSet_Sub_Object_Rotation((tgt_Object_Type *) gs_background_p, (tgt_Object_Type *) pSubObj, i);
            }
        }

        // And about y
        if (pObjAnimInfo->animFlags & OBJ_ANIM_TURN_Y)
        {
            iTotalAnimObj++;

            // BUG: these are the frames of the turn about x
            pSubObj = pObjAnimInfo->pSubObj;
            iStartFrame = pObjAnimInfo->xRot_StartFrame;
            iEndFrame = pObjAnimInfo->xRot_EndFrame;

            if (iCurrFrame == iStartFrame)
            {
                SetSubsHiddenFlag(i, ~3);
            }

            if (iCurrFrame >= iFrame)
            {
                continue;
            }

            if (iCurrFrame >= iEndFrame)
            {
                pObjAnimInfo->animFlags &= ~OBJ_ANIM_TURN_Y;
            }

            if (iCurrFrame >= iStartFrame)
            {
                pSubObj->yr += pObjAnimInfo->yRot;
                pSubObj->yr = (int) pSubObj->yr % 4096;

                tgtSet_Sub_Object_Rotation((tgt_Object_Type *) gs_background_p, (tgt_Object_Type *) pSubObj, i);
            }
        }
    }

    if (iTotalAnimObj == 0)
    {
        SetScreenTransitionFlag(false);
    }
}

/*
================
HideAllFeSubObjs

Hides all objects and forgets their animations
================
*/
void HideAllFeSubObjs()
{
    int i;
    int j = 169;    // nothing reads it

    for (i = 0; i < 169; i++)
    {
        if (g_SubObjAnimInfo[i].iSubObjId == -1)
        {
            continue;
        }

        SetSubsHiddenFlag(i, 2);

        g_SubObjAnimInfo[i].animFlags |= OBJ_ANIM_GONE;
    }

    ClearObjAnimInfo();
}

/*
================
HideFeSubObj

Hides one object and stops its animations. Unlike HideAllFeSubObjs, this doesn't mark it with OBJ_ANIM_GONE
================
*/
void HideFeSubObj(int iSubObjId)
{
    if (iSubObjId < 0 || iSubObjId >= 169)
    {
        return;
    }

    SetSubsHiddenFlag(iSubObjId, 2);

    g_SubObjAnimInfo[iSubObjId].animFlags &= OBJ_ANIM_GONE;
}

/*
================
SetupSubObjAnim

Starts the animation that SetObjAnimData has put together for this object
================
*/
void SetupSubObjAnim(int iSubObjId)
{
    if (iSubObjId < 0 || iSubObjId >= 169)
    {
        return;
    }

    g_SubObjAnimInfo[iSubObjId].animFlags = g_SubObjInitInfo[iSubObjId].iAnimFlags;
    g_SubObjAnimInfo[iSubObjId].iCurrFrame = 0;
    g_SubObjAnimInfo[iSubObjId].iTotalFrame = g_SubObjInitInfo[iSubObjId].totalFrame;

    g_SubObjAnimInfo[iSubObjId].xMove_StartFrame = g_SubObjInitInfo[iSubObjId].xMove_StartFrame;
    g_SubObjAnimInfo[iSubObjId].xMove_EndFrame = g_SubObjInitInfo[iSubObjId].xMove_EndFrame;
    g_SubObjAnimInfo[iSubObjId].yMove_StartFrame = g_SubObjInitInfo[iSubObjId].yMove_StartFrame;
    g_SubObjAnimInfo[iSubObjId].yMove_EndFrame = g_SubObjInitInfo[iSubObjId].yMove_EndFrame;
    g_SubObjAnimInfo[iSubObjId].zMove_StartFrame = g_SubObjInitInfo[iSubObjId].zMove_StartFrame;
    g_SubObjAnimInfo[iSubObjId].zMove_EndFrame = g_SubObjInitInfo[iSubObjId].zMove_EndFrame;
    g_SubObjAnimInfo[iSubObjId].xRot_StartFrame = g_SubObjInitInfo[iSubObjId].xRot_StartFrame;
    g_SubObjAnimInfo[iSubObjId].xRot_EndFrame = g_SubObjInitInfo[iSubObjId].xRot_EndFrame;
    g_SubObjAnimInfo[iSubObjId].yRot_StartFrame = g_SubObjInitInfo[iSubObjId].yRot_StartFrame;
    g_SubObjAnimInfo[iSubObjId].yRot_EndFrame = g_SubObjInitInfo[iSubObjId].yRot_EndFrame;
    g_SubObjAnimInfo[iSubObjId].zRot_StartFrame = g_SubObjInitInfo[iSubObjId].zRot_StartFrame;
    g_SubObjAnimInfo[iSubObjId].zRot_EndFrame = g_SubObjInitInfo[iSubObjId].zRot_EndFrame;
    g_SubObjAnimInfo[iSubObjId].xScale_StartFrame = g_SubObjInitInfo[iSubObjId].xScale_StartFrame;
    g_SubObjAnimInfo[iSubObjId].xScale_EndFrame = g_SubObjInitInfo[iSubObjId].xScale_EndFrame;
    g_SubObjAnimInfo[iSubObjId].yScale_StartFrame = g_SubObjInitInfo[iSubObjId].yScale_StartFrame;
    g_SubObjAnimInfo[iSubObjId].yScale_EndFrame = g_SubObjInitInfo[iSubObjId].yScale_EndFrame;
    g_SubObjAnimInfo[iSubObjId].zScale_StartFrame = g_SubObjInitInfo[iSubObjId].zScale_StartFrame;
    g_SubObjAnimInfo[iSubObjId].zScale_EndFrame = g_SubObjInitInfo[iSubObjId].zScale_EndFrame;
    g_SubObjAnimInfo[iSubObjId].spline_StartFrame = g_SubObjInitInfo[iSubObjId].spline_StartFrame;
    g_SubObjAnimInfo[iSubObjId].spline_EndFrame = g_SubObjInitInfo[iSubObjId].spline_EndFrame;

    g_SubObjAnimInfo[iSubObjId].xEnd = g_SubObjInitInfo[iSubObjId].xEnd;
    g_SubObjAnimInfo[iSubObjId].yEnd = g_SubObjInitInfo[iSubObjId].yEnd;
    g_SubObjAnimInfo[iSubObjId].zEnd = g_SubObjInitInfo[iSubObjId].zEnd;

    g_SubObjAnimInfo[iSubObjId].xStart = g_SubObjInitInfo[iSubObjId].xStart;
    g_SubObjAnimInfo[iSubObjId].yStart = g_SubObjInitInfo[iSubObjId].yStart;
    g_SubObjAnimInfo[iSubObjId].zStart = g_SubObjInitInfo[iSubObjId].zStart;

    g_SubObjAnimInfo[iSubObjId].xRot = g_SubObjInitInfo[iSubObjId].xRot;
    g_SubObjAnimInfo[iSubObjId].yRot = g_SubObjInitInfo[iSubObjId].yRot;
    g_SubObjAnimInfo[iSubObjId].zRot = g_SubObjInitInfo[iSubObjId].zRot;

    g_SubObjAnimInfo[iSubObjId].xScale = g_SubObjInitInfo[iSubObjId].xScale;
    g_SubObjAnimInfo[iSubObjId].yScale = g_SubObjInitInfo[iSubObjId].yScale;
    g_SubObjAnimInfo[iSubObjId].zScale = g_SubObjInitInfo[iSubObjId].zScale;

    g_SubObjAnimInfo[iSubObjId].xStep = g_SubObjInitInfo[iSubObjId].xStep;
    g_SubObjAnimInfo[iSubObjId].yStep = g_SubObjInitInfo[iSubObjId].yStep;
    g_SubObjAnimInfo[iSubObjId].zStep = g_SubObjInitInfo[iSubObjId].zStep;

    g_SubObjAnimInfo[iSubObjId].hide_Frame = g_SubObjInitInfo[iSubObjId].hide_Frame;
}

/*
================
ClearObjAnimInfo

Forgets the animations of all objects
================
*/
void ClearObjAnimInfo()
{
    for (int i = 0; i < 169; i++)
    {
        g_SubObjAnimInfo[i].animFlags = 0;
        g_SubObjAnimInfo[i].iCurrFrame = 0;
        g_SubObjAnimInfo[i].iTotalFrame = 0;

        g_SubObjAnimInfo[i].xMove_StartFrame = 0;
        g_SubObjAnimInfo[i].xMove_EndFrame = 0;
        g_SubObjAnimInfo[i].yMove_StartFrame = 0;
        g_SubObjAnimInfo[i].yMove_EndFrame = 0;
        g_SubObjAnimInfo[i].zMove_StartFrame = 0;
        g_SubObjAnimInfo[i].zMove_EndFrame = 0;
        g_SubObjAnimInfo[i].xRot_StartFrame = 0;
        g_SubObjAnimInfo[i].xRot_EndFrame = 0;
        g_SubObjAnimInfo[i].yRot_StartFrame = 0;
        g_SubObjAnimInfo[i].yRot_EndFrame = 0;
        g_SubObjAnimInfo[i].zRot_StartFrame = 0;
        g_SubObjAnimInfo[i].zRot_EndFrame = 0;
        g_SubObjAnimInfo[i].xScale_StartFrame = 0;
        g_SubObjAnimInfo[i].xScale_EndFrame = 0;
        g_SubObjAnimInfo[i].yScale_StartFrame = 0;
        g_SubObjAnimInfo[i].yScale_EndFrame = 0;
        g_SubObjAnimInfo[i].zScale_StartFrame = 0;
        g_SubObjAnimInfo[i].zScale_EndFrame = 0;
        g_SubObjAnimInfo[i].spline_StartFrame = 0;
        g_SubObjAnimInfo[i].spline_EndFrame = 0;

        g_SubObjAnimInfo[i].xEnd = 0.0f;
        g_SubObjAnimInfo[i].yEnd = 0.0f;
        g_SubObjAnimInfo[i].zEnd = 0.0f;

        g_SubObjAnimInfo[i].xStart = 0.0f;
        g_SubObjAnimInfo[i].yStart = 0.0f;
        g_SubObjAnimInfo[i].zStart = 0.0f;

        g_SubObjAnimInfo[i].xRot = 0.0f;
        g_SubObjAnimInfo[i].yRot = 0.0f;
        g_SubObjAnimInfo[i].zRot = 0.0f;

        g_SubObjAnimInfo[i].xScale = 0.0f;
        g_SubObjAnimInfo[i].yScale = 0.0f;
        g_SubObjAnimInfo[i].zScale = 0.0f;

        g_SubObjAnimInfo[i].xStep = 0.0f;
        g_SubObjAnimInfo[i].yStep = 0.0f;
        g_SubObjAnimInfo[i].zStep = 0.0f;

        g_SubObjAnimInfo[i].hide_Frame = 0;
    }
}

/*
================
SetupMenuAnim

Starts the animations of all objects of a menu. With iType 2 the menu goes out, otherwise it comes in
================
*/
void SetupMenuAnim(int iMenuId, int iType)
{
    int i;
    int iSubObjId;
    void (*pFunc)();
    _SubObjCtrlInfo *pSubObjCtrl;

    if (!g_SubObjCtrlInfo[iMenuId].bHide)
    {
        SetScreenTransitionFlag(false);
        return;
    }

    if (!g_SubObjCtrlInfo[iMenuId].bAnim)
    {
        SetScreenTransitionFlag(false);
        return;
    }

    if (iType == 2)
    {
        pFunc = g_SubObjCtrlInfo[iMenuId].pOutInitFunc;
    }
    else
    {
        pFunc = g_SubObjCtrlInfo[iMenuId].pInInitFunc;
    }

    if (pFunc)
    {
        pFunc();
    }

    pSubObjCtrl = g_SubObjCtrlInfo[iMenuId].pObjCtrl;

    for (i = 0; i < 169; i++, pSubObjCtrl++)
    {
        iSubObjId = pSubObjCtrl->iSubObjId;

        if (iSubObjId == -1)
        {
            break;
        }

        if (!pSubObjCtrl->bHidden && (pSubObjCtrl->iAnimFlag & OBJ_ANIM_SHOWN))
        {
            SetSubsHiddenFlag(iSubObjId, ~3);
        }

        if (!pSubObjCtrl->bHidden)
        {
            g_SubObjAnimInfo[iSubObjId].animFlags = g_SubObjInitInfo[iSubObjId].iAnimFlags;

            if (iType == 2)
            {
                g_SubObjAnimInfo[iSubObjId].animFlags |= OBJ_ANIM_BACK;
            }

            g_SubObjAnimInfo[iSubObjId].iCurrFrame = 0;
        }

        g_SubObjAnimInfo[iSubObjId].iTotalFrame = g_SubObjInitInfo[iSubObjId].totalFrame;

        g_SubObjAnimInfo[iSubObjId].xMove_StartFrame = g_SubObjInitInfo[iSubObjId].xMove_StartFrame;
        g_SubObjAnimInfo[iSubObjId].xMove_EndFrame = g_SubObjInitInfo[iSubObjId].xMove_EndFrame;
        g_SubObjAnimInfo[iSubObjId].yMove_StartFrame = g_SubObjInitInfo[iSubObjId].yMove_StartFrame;
        g_SubObjAnimInfo[iSubObjId].yMove_EndFrame = g_SubObjInitInfo[iSubObjId].yMove_EndFrame;
        g_SubObjAnimInfo[iSubObjId].zMove_StartFrame = g_SubObjInitInfo[iSubObjId].zMove_StartFrame;
        g_SubObjAnimInfo[iSubObjId].zMove_EndFrame = g_SubObjInitInfo[iSubObjId].zMove_EndFrame;
        g_SubObjAnimInfo[iSubObjId].xRot_StartFrame = g_SubObjInitInfo[iSubObjId].xRot_StartFrame;
        g_SubObjAnimInfo[iSubObjId].xRot_EndFrame = g_SubObjInitInfo[iSubObjId].xRot_EndFrame;
        g_SubObjAnimInfo[iSubObjId].yRot_StartFrame = g_SubObjInitInfo[iSubObjId].yRot_StartFrame;
        g_SubObjAnimInfo[iSubObjId].yRot_EndFrame = g_SubObjInitInfo[iSubObjId].yRot_EndFrame;
        g_SubObjAnimInfo[iSubObjId].zRot_StartFrame = g_SubObjInitInfo[iSubObjId].zRot_StartFrame;
        g_SubObjAnimInfo[iSubObjId].zRot_EndFrame = g_SubObjInitInfo[iSubObjId].zRot_EndFrame;
        g_SubObjAnimInfo[iSubObjId].xScale_StartFrame = g_SubObjInitInfo[iSubObjId].xScale_StartFrame;
        g_SubObjAnimInfo[iSubObjId].xScale_EndFrame = g_SubObjInitInfo[iSubObjId].xScale_EndFrame;
        g_SubObjAnimInfo[iSubObjId].yScale_StartFrame = g_SubObjInitInfo[iSubObjId].yScale_StartFrame;
        g_SubObjAnimInfo[iSubObjId].yScale_EndFrame = g_SubObjInitInfo[iSubObjId].yScale_EndFrame;
        g_SubObjAnimInfo[iSubObjId].zScale_StartFrame = g_SubObjInitInfo[iSubObjId].zScale_StartFrame;
        g_SubObjAnimInfo[iSubObjId].zScale_EndFrame = g_SubObjInitInfo[iSubObjId].zScale_EndFrame;
        g_SubObjAnimInfo[iSubObjId].spline_StartFrame = g_SubObjInitInfo[iSubObjId].spline_StartFrame;
        g_SubObjAnimInfo[iSubObjId].spline_EndFrame = g_SubObjInitInfo[iSubObjId].spline_EndFrame;

        g_SubObjAnimInfo[iSubObjId].xEnd = g_SubObjInitInfo[iSubObjId].xEnd;
        g_SubObjAnimInfo[iSubObjId].yEnd = g_SubObjInitInfo[iSubObjId].yEnd;
        g_SubObjAnimInfo[iSubObjId].zEnd = g_SubObjInitInfo[iSubObjId].zEnd;

        g_SubObjAnimInfo[iSubObjId].xStart = g_SubObjInitInfo[iSubObjId].xStart;
        g_SubObjAnimInfo[iSubObjId].yStart = g_SubObjInitInfo[iSubObjId].yStart;
        g_SubObjAnimInfo[iSubObjId].zStart = g_SubObjInitInfo[iSubObjId].zStart;

        g_SubObjAnimInfo[iSubObjId].xRot = g_SubObjInitInfo[iSubObjId].xRot;
        g_SubObjAnimInfo[iSubObjId].yRot = g_SubObjInitInfo[iSubObjId].yRot;
        g_SubObjAnimInfo[iSubObjId].zRot = g_SubObjInitInfo[iSubObjId].zRot;

        g_SubObjAnimInfo[iSubObjId].xScale = g_SubObjInitInfo[iSubObjId].xScale;
        g_SubObjAnimInfo[iSubObjId].yScale = g_SubObjInitInfo[iSubObjId].yScale;
        g_SubObjAnimInfo[iSubObjId].zScale = g_SubObjInitInfo[iSubObjId].zScale;

        g_SubObjAnimInfo[iSubObjId].xStep = g_SubObjInitInfo[iSubObjId].xStep;
        g_SubObjAnimInfo[iSubObjId].yStep = g_SubObjInitInfo[iSubObjId].yStep;
        g_SubObjAnimInfo[iSubObjId].zStep = g_SubObjInitInfo[iSubObjId].zStep;

        g_SubObjAnimInfo[iSubObjId].hide_Frame = g_SubObjInitInfo[iSubObjId].hide_Frame;
    }
}

/*
================
InitObjSplineAnimData

Notes for each object of the model its number, and the spline that it can move along
================
*/
void InitObjSplineAnimData()
{
    GAME_CHUNK_CONTAINER *pChunk;
    int iParentChunkID;
    int iChunkID;

    if (!gpChunkContainer)
    {
        printf("gpChunkContainer isn't initialised\n");
        return;
    }

    for (iChunkID = 0; iChunkID < gpChunkContainer->m_iChunkCount; iChunkID++)
    {
        pChunk = &gpChunkContainer->m_pChunkContainer[iChunkID];

        switch (pChunk->eChunkType)
        {
        case ME_CHUNK_TRI_MESH:
            // Its number is that of the object
            g_SubObjAnimInfo[iChunkID].iSubObjId = iChunkID;
            break;
        case ME_CHUNK_SPLINE:
            iParentChunkID = gpChunkContainer->GetParentID(iChunkID);

            if (iParentChunkID < 0 || iParentChunkID > gpChunkContainer->m_iChunkCount)
            {
                break;
            }

            g_SubObjAnimInfo[iParentChunkID].iSplineId = iChunkID;
            break;
        default:
            break;
        }
    }

    printf(" Object Animation Initialization Complete.\n");
}

/*
================
ObjSplineTranslateGS

Puts an object on the straight line between the first two points of its spline, after iTime of iTotalTime frames
================
*/
void ObjSplineTranslateGS(int iTime, int iTotalTime, GAME_CHUNK_SPLINE *pSpline, GS_Object_Type *pGSObject,
        int iAnimFlag, int iSubObjNum)
{
    pxVec4f vInterp;
    MESplinePnt *pPnt1;
    MESplinePnt *pPnt2;
    float iDir = 1.0f;  // nothing reads it

    if (!pSpline || !pGSObject)
    {
        return;
    }

    // Only the first two points of the spline count
    if (iAnimFlag & OBJ_ANIM_BACK)
    {
        pPnt1 = &pSpline->pPoints[1];
        pPnt2 = pSpline->pPoints;
    }
    else
    {
        pPnt1 = pSpline->pPoints;
        pPnt2 = &pSpline->pPoints[1];
    }

    vInterp[0] = pPnt1->x + (pPnt2->x - pPnt1->x) / iTotalTime * iTime;
    vInterp[1] = pPnt1->y + (pPnt2->y - pPnt1->y) / iTotalTime * iTime;
    vInterp[2] = pPnt1->z + (pPnt2->z - pPnt1->z) / iTotalTime * iTime;

    pGSObject->x = vInterp[0];
    pGSObject->y = vInterp[1];
    pGSObject->z = vInterp[2];
    pGSObject->hidden_f = 0;

    tgtSet_Sub_Object_Position((tgt_Object_Type *) gs_background_p, (tgt_Object_Type *) pGSObject, iSubObjNum);
}
