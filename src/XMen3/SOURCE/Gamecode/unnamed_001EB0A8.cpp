// unnamed_001EB0A8.cpp -- the loading screen: the picture of the arena with both fighters, the legal text in front of the menus, and the pictures
// at the end of the arcade mode. The original's file name isn't known

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "sixty.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"
#include "header_inline.h"

/*
================
func_001EB0A8

Gets the loading screen ready with one picture: iPicture, or the one of the arena when a match is about to be loaded (second_game_f).
func_001EB528 draws it
================
*/
void func_001EB0A8(int iPicture)
{
    int iPic = iPicture;                    // our name; a place in loading_texture_info

    func_00178040();
    InitGS_Objects();

    if (second_game_f)
    {
        static int iaArenaParts[9] = { 3, 4, 5, 3, 3, 3, 2, 3, 3 };    // our name; how many parts each arena has
        int iArena = params2.arena_type - FIRST_ARENA;                 // our name

        iPic = 2;

        for (int i = 0; i < iArena; i++)
        {
            iPic += iaArenaParts[i];
        }

        iPic += params2.arena_sub_type;
    }

    int iChar1 = params2.param_player_info[0].character_type;    // our name
    int iChar2 = params2.param_player_info[1].character_type;    // our name

    func_001783D8(iPic, iChar1, iChar2);

    curr_menu = &loading_menu;

    if (G_Pal_Flag)
    {
        curr_menu->pMenuSprLst = pal_loading_spr_lst;
    }
    else
    {
        curr_menu->pMenuSprLst = loading_spr_lst;
    }

    InitGS_Objects();

    if (curr_menu->pMenuSprLst)
    {
        func_00178818(curr_menu->pMenuSprLst);
    }

    // no fighters and no "VS" without a match
    if (second_game_f == 0)
    {
        GS_Object_Type *sobject_p;          // our name

        for (int i = 1; i < 4; i++)
        {
            sobject_p = feSprites[curr_menu->pMenuSprLst[i].gs_object_id];
            sobject_p->hidden_f = 1;
        }
    }
}

/*
================
func_001EB2C0

Gets the loading screen ready with the arena, both fighters and the "VS" when a match is about to be loaded (second_game_f), otherwise with the
picture iPicture alone. func_001EB528 draws it
================
*/
void func_001EB2C0(int iPicture)
{
    int iPic = iPicture;                    // our name; a place in loading_texture_info

    func_00178040();
    InitGS_Objects();

    if (second_game_f)
    {
        static int iaArenaParts[9] = { 3, 4, 5, 3, 3, 3, 2, 3, 3 };    // our name; how many parts each arena has
        int iArena = params2.arena_type - FIRST_ARENA;                 // our name

        iPic = 2;

        for (int i = 0; i < iArena; i++)
        {
            iPic += iaArenaParts[i];
        }

        iPic += params2.arena_sub_type;
    }

    int iChar1 = params2.param_player_info[0].character_type;    // our name
    int iChar2 = params2.param_player_info[1].character_type;    // our name

    func_00178640(iPic, iChar1, iChar2);

    curr_menu = &loading_menu;

    if (G_Pal_Flag)
    {
        curr_menu->pMenuSprLst = pal_loading_spr_lst;
    }
    else
    {
        curr_menu->pMenuSprLst = loading_spr_lst;
    }

    InitGS_Objects();

    if (curr_menu->pMenuSprLst)
    {
        func_00178818(curr_menu->pMenuSprLst);
    }

    if (second_game_f == 0)
    {
        GS_Object_Type *sobject_p;          // our name

        for (int i = 1; i < 4; i++)
        {
            sobject_p = feSprites[curr_menu->pMenuSprLst[i].gs_object_id];
            sobject_p->hidden_f = 1;
        }
    }
}

/*
================
func_001EB4D8

Loads the picture that is drawn while the game loads, and waits until it is there
================
*/
void func_001EB4D8()
{
    Async_InitList();
    InitFileInfoCounters();
    LoadScreenStart();
    Async_InitLoad();
    Async_BlockDataLoad();
}

/*
================
func_001EB528

Draws the loading screen for some frames, so that both frame buffers have it, and frees its sprites: the picture stays while the game loads. With
bLoad, the picture that moves on it is loaded, too
================
*/
void func_001EB528(int frames, int bLoad)
{
    GS_Object_Type *sobject_p;              // our name

    gClearBackgroundEachFrame = 0;
    G_Flags.anti_alias = 0;

    for (int i = 0; i < frames; i++)
    {
        tgtStart_Draw();
        tgtInitTextureLoad(VRAM6_MEM);

        for (int j = 0; j < g_nTotalSprites; j++)
        {
            sobject_p = feSprites[j];
            g_pTextureManager->BindTexture(sobject_p->nTex, 0, false);
            tgtDraw_Object((tgt_Object_Type *) sobject_p);
        }

        tgtEnd_Draw();
    }

    for (int i = 0; i < g_nTotalSprites; i++)
    {
        sobject_p = feSprites[i];
        sobject_p->hidden_f = 1;
        sobject_p->header.free = 1;
    }

    G_Flags.anti_alias = 60;

    func_00177F90();

    if (bLoad)
    {
        func_001EB4D8();
    }
}

/*
================
func_001EB6E0

Gets the picture ready that is shown for a fighter at the end of the arcade mode. func_001EB828 draws it, func_001EB8F0 frees it
================
*/
void func_001EB6E0(int picture)
{
    func_00178040();
    InitGS_Objects();

    LoadLoadingTexture(picture);

    if (G_Pal_Flag)
    {
        curr_menu->pMenuSprLst = pal_loading_spr_lst;
    }
    else
    {
        curr_menu->pMenuSprLst = loading_spr_lst;
    }

    InitGS_Objects();

    if (curr_menu->pMenuSprLst)
    {
        func_00178818(curr_menu->pMenuSprLst);
    }

    if (second_game_f == 0)
    {
        GS_Object_Type *sobject_p;          // our name

        for (int i = 1; i < 4; i++)
        {
            sobject_p = feSprites[curr_menu->pMenuSprLst[i].gs_object_id];
            sobject_p->hidden_f = 1;
        }
    }
}

/*
================
func_001EB828

Draws one frame of the picture that func_001EB6E0 has made ready
================
*/
void func_001EB828()
{
    GS_Object_Type *sobject_p;              // our name

    tgtStart_Draw();
    tgtInitTextureLoad(VRAM6_MEM);

    for (int i = 0; i < g_nTotalSprites; i++)
    {
        sobject_p = feSprites[i];
        g_pTextureManager->BindTexture(sobject_p->nTex, 0, false);
        tgtDraw_Object((tgt_Object_Type *) sobject_p);
    }

    tgtEnd_Draw();
}

/*
================
func_001EB8F0

Frees the sprites of the picture that func_001EB6E0 has made ready
================
*/
void func_001EB8F0()
{
    GS_Object_Type *sobject_p;              // our name

    for (int i = 0; i < g_nTotalSprites; i++)
    {
        sobject_p = feSprites[i];
        sobject_p->hidden_f = 1;
        sobject_p->header.free = 1;
    }

    func_00177F90();
}
