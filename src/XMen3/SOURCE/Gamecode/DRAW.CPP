// DRAW.CPP -- draws a frame of the match: the arena, the fighters, the effects and the sprites

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int paused_f;

/*
================
Draw_AllChars

Draws all fighters that aren't invisible. The first object is the arena, which the callers draw
================
*/
void Draw_AllChars()
{
    int i;
    G_Object_Type *object_p;

    object_p = G_Objects;

    for (i = 0; i < 5; i++, object_p++)
    {
        if (i != 0 && !object_p->invisible_f)
        {
            tgtDraw_Object((tgt_Object_Type *) object_p);
        }
    }
}

pxVec4f org = { 100.0f, 100.0f, 100.0f, 1.0f };
pxVec4f mins = { -50.0f, -50.0f, -50.0f, 1.0f };
pxVec4f maxs = { 50.0f, 50.0f, 50.0f, 1.0f };
pxVec4i colors = { 255, 255, 255, 35 };
pxVec4f angs = { 0.0f, 0.0f, 0.0f, 1.0f };

/*
================
Draw_All

Updates what only the picture needs, such as hair, particles, trails and the panel, and draws the frame. A frame that is skipped gets the updates
and no picture
================
*/
void Draw_All()
{
    int ii;

    func_00115798();

    for (ii = 0; ii < 2; ii++)
    {
        Update_Boned_Hair((tgt_Object_Type *) &G_Objects[ii + 1]);
    }
    tgtUpdate_All_Particles();

    if (skip_frame_f)
    {
        if (!hide.panel)
        {
            UpdatePanel();
        }
        EffectSystem_CheckEffects();
        return;
    }

    for (ii = 0; ii < 2; ii++)
    {
        TR_Init_Trails(g_TR_Trail[ii], ii);
    }
    TR_Build_Trails();
    Update_All_GSObjects();

    tgtStart_Draw();
    tgtDraw_Object((tgt_Object_Type *) &G_Objects[0]);

    if (!hide.panel)
    {
        UpdatePanel();
    }
    if (!hide.draw_chars)
    {
        Draw_AllChars();
    }
    EffectSystem_CheckEffects();

    if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        UpdatePractice2Mode();
    }

    if (params2.game_mode == GAME_MODE_STORY)
    {
        PrintStoryInfo();
    }

    // "DEMO" flashes
    if (params2.game_mode == GAME_MODE_DEMO)
    {
        if (g_game_frame_count & 0x20)
        {
            if (G_Pal_Flag)
            {
                PrintString(32, 460, 128, 1, InGame_Text[29]);
            }
            else
            {
                PrintString(32, 400, 128, 1, InGame_Text[29]);
            }
        }
    }

    EffectSystem_Update();
    Print_Debug_Info();
    Draw_All_GSObjects();
    tgtEnd_Draw();
}

/*
================
Draw_All_No_Updates

Draws the frame while the match stands still: the arena, the fighters and the sprites
================
*/
void Draw_All_No_Updates()
{
    paused_f = 1;
    tgtStart_Draw();
    tgtDraw_Object((tgt_Object_Type *) &G_Objects[0]);

    if (!hide.draw_chars)
    {
        Draw_AllChars();
    }

    Draw_All_GSObjects();
    tgtEnd_Draw();
    paused_f = 0;
}
