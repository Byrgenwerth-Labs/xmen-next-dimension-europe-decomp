// WideScrn.cpp -- the two black borders above and below the picture that make it look like a film

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

int widescreen_f = 0;
WIDESCREEN_DEF widescreen_list[2];
int BORDER_HEIGHT;
int border_pos_top;
int border_pos_bottom;

/*
================
UpdateWideScreenObjects

A border's routine for each frame: moves it by its speed until it is in its place, or hides it once it is outside the picture. 0x4 in its flags
marks the upper one
================
*/
void UpdateWideScreenObjects(GS_Object_Type *sobject_p)
{
    if (!sobject_p->hidden_f)
    {
        if (sobject_p->vy != 0.0f)
        {
            sobject_p->y_scn += (short) sobject_p->vy;

            if (sobject_p->flags & 0x4)
            {
                if (sobject_p->y_scn >= sobject_p->y)
                {
                    sobject_p->y_scn = (short) sobject_p->y;
                    sobject_p->vy = 0.0f;
                }
                else if (sobject_p->y_scn <= sobject_p->y - BORDER_HEIGHT)
                {
                    sobject_p->hidden_f = 1;
                }
            }
            else
            {
                if (sobject_p->y_scn <= sobject_p->y)
                {
                    sobject_p->y_scn = (short) sobject_p->y;
                    sobject_p->vy = 0.0f;
                }
                else if (sobject_p->y_scn >= sobject_p->y + BORDER_HEIGHT)
                {
                    sobject_p->hidden_f = 1;
                }
            }
        }
    }

    widescreen_f = 1 - sobject_p->hidden_f;
}

/*
================
InitWideScreenObjects

Makes both borders, hidden, unless they are there already. The first is the upper one
================
*/
void InitWideScreenObjects()
{
    int i;
    spriteinfo_t *ptr;
    WIDESCREEN_DEF *border_p;

    if (G_Pal_Flag)
    {
        border_pos_top = -2;
        border_pos_bottom = 512;
        BORDER_HEIGHT = 80;
    }
    else
    {
        border_pos_top = 0;
        border_pos_bottom = 480;
        BORDER_HEIGHT = 88;
    }

    border_p = widescreen_list;

    for (i = 0; i < 2; i++, border_p++)
    {
        if (border_p->sobject_p == NULL)
        {
            border_p->sobject_p = GetAvailableObject();
            AssignPanelSprite(border_p->sobject_p, 0, 40, BLACK_SPRITE);

            ptr = border_p->sobject_p->spr_info;
            ptr->width = 1280;
            ptr->height = BORDER_HEIGHT;

            if (i == 0)
            {
                border_p->sobject_p->flags = 0x814;
                border_p->sobject_p->x_scn = 320.0f;
                border_p->sobject_p->y_scn = border_pos_top;
                border_p->sobject_p->y = border_p->sobject_p->y_scn;
                border_p->sobject_p->vy = 0.0f;
            }
            else
            {
                border_p->sobject_p->flags = 0x818;
                border_p->sobject_p->x_scn = 320.0f;
                border_p->sobject_p->y_scn = border_pos_bottom;
                border_p->sobject_p->y = border_p->sobject_p->y_scn;
                border_p->sobject_p->vy = 0.0f;
            }

            border_p->sobject_p->flags |= 0x800;
            border_p->sobject_p->alpha = 0;
            border_p->sobject_p->sort_adjust = 7;
            border_p->sobject_p->UpdateRoutine = UpdateWideScreenObjects;
            border_p->sobject_p->flipped_f = 0;
            border_p->sobject_p->hidden_f = 1;
        }
    }
}

/*
================
ReleaseWideScreenObjects

Gives both borders back
================
*/
void ReleaseWideScreenObjects()
{
    int i;
    WIDESCREEN_DEF *border_p;

    border_p = widescreen_list;

    for (i = 0; i < 2; i++)
    {
        // BUG: without a sprite border_p stays where it is, so what comes behind it is never reached
        if (border_p->sobject_p == NULL)
        {
            continue;
        }

        border_p->sobject_p->header.free = 1;
        border_p->sobject_p = NULL;
        border_p++;
    }
}

/*
================
SetWideScreenOn

Shows both borders in their places at once
================
*/
void SetWideScreenOn()
{
    int i;
    WIDESCREEN_DEF *border_p;

    border_p = widescreen_list;

    for (i = 0; i < 2; i++)
    {
        if (border_p->sobject_p->flags & 0x4)
        {
            border_p->sobject_p->y_scn = border_pos_top;
        }
        else
        {
            border_p->sobject_p->y_scn = border_pos_bottom;
        }
        border_p->sobject_p->vy = 0.0f;
        border_p->sobject_p->hidden_f = 0;
        border_p++;
    }
}

/*
================
SetWideScreenOff

Hides both borders at once
================
*/
void SetWideScreenOff()
{
    int i;
    WIDESCREEN_DEF *border_p;

    border_p = widescreen_list;

    for (i = 0; i < 2; i++)
    {
        border_p->sobject_p->hidden_f = 1;
        border_p++;
    }
}

/*
================
SlideWideScreenOn

Lets both borders move in from outside
================
*/
void SlideWideScreenOn()
{
    int i;
    WIDESCREEN_DEF *border_p;

    border_p = widescreen_list;

    for (i = 0; i < 2; i++)
    {
        if (border_p->sobject_p->flags & 0x4)
        {
            border_p->sobject_p->y_scn = (short) (border_p->sobject_p->y - BORDER_HEIGHT);
            border_p->sobject_p->vy = 2.0f;
        }
        else
        {
            border_p->sobject_p->y_scn = (short) (border_p->sobject_p->y + BORDER_HEIGHT);
            border_p->sobject_p->vy = -2.0f;
        }
        border_p->sobject_p->hidden_f = 0;
        border_p++;
    }
}

/*
================
SlideWideScreenOff

Lets both borders move out of the picture. The match begins with it: the panel slides in, and so do the words "ready" and "begin"
================
*/
void SlideWideScreenOff()
{
    int i;
    WIDESCREEN_DEF *border_p;
    WS_START_DEF Val;

    border_p = widescreen_list;

    g_Panel_Slide.bActive = true;

    Val = g_WS_Move.WS_Gen[READY01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
    Start_Word_Slide(READY01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);
    Val = g_WS_Move.WS_Gen[BEGIN01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
    Start_Word_Slide(BEGIN01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);

    for (i = 0; i < 2; i++)
    {
        if (border_p->sobject_p->flags & 0x4)
        {
            border_p->sobject_p->y_scn = border_pos_top;
            border_p->sobject_p->vy = -2.0f;
        }
        else
        {
            border_p->sobject_p->y_scn = border_pos_bottom;
            border_p->sobject_p->vy = 2.0f;
        }
        border_p->sobject_p->hidden_f = 0;
        border_p++;
    }
}
