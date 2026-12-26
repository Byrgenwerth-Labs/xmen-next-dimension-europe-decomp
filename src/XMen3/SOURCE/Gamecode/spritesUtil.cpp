// spritesUtil.cpp -- the sprites of the front end: their textures, and how a menu makes them from its table and moves them in and out

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "sixty.h"
#include "two.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"
#include "header_inline.h"

int g_LoadBgTexture = 1;                        // 0 when a streamed texture was thrown out of the video memory since InitGS_Objects
// The files with the textures of the front end, and how many each has. On the right the place of the first one in textureNum: the tables of sprites
// have these numbers as tex_id
FE_TEXTURE_INFO texture_info[16] = {
    { FILE_FRONT_LOADINGSCREEN_XMENTITLESCREEN_P2N, P2N_FILE, 1 },// 0
    { FILE_FRONT_LOADINGSCREEN_MANHATTANCONSTRUCTION_P2N, P2N_FILE, 1 },// 1
    { FILE_FRONT_SPRITES_BACKGROUND01_TGA, TGA_FILE, 1 },       // 2
    { FILE_FRONT_SPRITES_MAIN_WAD, WAD_FILE, 47 },              // 3
    { FILE_FRONT_SPRITES_CHARHEADS_WAD, WAD_FILE, 30 },         // 50
    { FILE_FRONT_SPRITES_NUMERIC_WAD, WAD_FILE, 8 },            // 80
    { FILE_FRONT_SPRITES_COMPUTER_WAD, WAD_FILE, 8 },           // 88
    { FILE_FRONT_SPRITES_PROGRAM_WAD, WAD_FILE, 14 },           // 96
    { FILE_FRONT_SPRITES_GRAPH_WAD, WAD_FILE, 8 },              // 110
    { FILE_FRONT_SPRITES_SCORE_WAD, WAD_FILE, 27 },             // 118
    { FILE_FRONT_SPRITES_SIDEONE_WAD, WAD_FILE, 8 },            // 145
    { FILE_FRONT_SPRITES_CERE_WAD, WAD_FILE, 8 },               // 153
    { FILE_FRONT_SPRITES_SUBARENAS_WAD, WAD_FILE, 27 },         // 161
    { FILE_FRONT_SPRITES_ARENAS_WAD, WAD_FILE, 27 },            // 188
    { FILE_FRONT_SPRITES_BIGCHARHEADS_WAD, WAD_FILE, 30 },      // 215
    { FILE_FRONT_SPRITES_ICONS_WAD, WAD_FILE, 8 }               // 245
};
int MAX_TEX_FILES = 16;
// The pictures of the loading screen: the legal text and the title, one for each part of the arenas, "VS", and the fighters from 29 on
FE_TEXTURE_INFO loading_texture_info[54] = {
    { FILE_FRONT_LOADINGSCREEN_XNDLEGALSCREEN4PAL_P2N, P2N_FILE, 1 },       // 0
    { FILE_FRONT_LOADINGSCREEN_XMENTITLESCREEN_P2N, P2N_FILE, 1 },          // 1
    { FILE_FRONT_LOADINGSCREEN_MANHATTANCONSTRUCTION_P2N, P2N_FILE, 1 },    // 2
    { FILE_FRONT_LOADINGSCREEN_MANHATTANSTREET_P2N, P2N_FILE, 1 },          // 3
    { FILE_FRONT_LOADINGSCREEN_MANHATTANSTREET_P2N, P2N_FILE, 1 },          // 4
    { FILE_FRONT_LOADINGSCREEN_SAVAGEWATERFALL_P2N, P2N_FILE, 1 },          // 5
    { FILE_FRONT_LOADINGSCREEN_SAVAGEWATERFALL_P2N, P2N_FILE, 1 },          // 6
    { FILE_FRONT_LOADINGSCREEN_SAVAGEWATERFALL_P2N, P2N_FILE, 1 },          // 7
    { FILE_FRONT_LOADINGSCREEN_SAVAGELAGOON_P2N, P2N_FILE, 1 },             // 8
    { FILE_FRONT_LOADINGSCREEN_XMANSIONINTERIOR_P2N, P2N_FILE, 1 },         // 9
    { FILE_FRONT_LOADINGSCREEN_XMANSIONEXTERIOR_P2N, P2N_FILE, 1 },         // 10
    { FILE_FRONT_LOADINGSCREEN_XMANSIONEXTERIOR_P2N, P2N_FILE, 1 },         // 11
    { FILE_FRONT_LOADINGSCREEN_XMANSIONHANGAR_P2N, P2N_FILE, 1 },           // 12
    { FILE_FRONT_LOADINGSCREEN_XMANSIONHANGAR_P2N, P2N_FILE, 1 },           // 13
    { FILE_FRONT_LOADINGSCREEN_DANGERROOMMATRIX_P2N, P2N_FILE, 1 },         // 14
    { FILE_FRONT_LOADINGSCREEN_DANGERROOMCOLLESIUM_P2N, P2N_FILE, 1 },      // 15
    { FILE_FRONT_LOADINGSCREEN_DANGERROOMWW2_P2N, P2N_FILE, 1 },            // 16
    { FILE_FRONT_LOADINGSCREEN_ASTEROIDM_P2N, P2N_FILE, 1 },                // 17
    { FILE_FRONT_LOADINGSCREEN_ASTEROIDMCONTROLROOM_P2N, P2N_FILE, 1 },     // 18
    { FILE_FRONT_LOADINGSCREEN_ASTEROIDMGENERATOR_P2N, P2N_FILE, 1 },       // 19
    { FILE_FRONT_LOADINGSCREEN_MORLOCKSUBWAYSTATION_P2N, P2N_FILE, 1 },     // 20
    { FILE_FRONT_LOADINGSCREEN_MORLOCKTUNNELSEWER_P2N, P2N_FILE, 1 },       // 21
    { FILE_FRONT_LOADINGSCREEN_MORLOCKTUNNELSEWER_P2N, P2N_FILE, 1 },       // 22
    { FILE_FRONT_LOADINGSCREEN_SAVAGECITADEL_P2N, P2N_FILE, 1 },            // 23
    { FILE_FRONT_LOADINGSCREEN_SAVAGELAVAPIT_P2N, P2N_FILE, 1 },            // 24
    { FILE_FRONT_LOADINGSCREEN_EGYPTTHRONE_P2N, P2N_FILE, 1 },              // 25
    { FILE_FRONT_LOADINGSCREEN_EGYPTCRYPT_P2N, P2N_FILE, 1 },               // 26
    { FILE_FRONT_LOADINGSCREEN_EGYPTTOMB_P2N, P2N_FILE, 1 },                // 27
    { FILE_FRONT_LOADINGSCREEN_VS_P2N, P2N_FILE, 1 },                       // 28
    { FILE_FRONT_LOADINGSCREEN_CYCLOPS_P2N, P2N_FILE, 1 },                  // 29
    { FILE_FRONT_LOADINGSCREEN_WOLVERINE_P2N, P2N_FILE, 1 },                // 30
    { FILE_FRONT_LOADINGSCREEN_GAMBIT_P2N, P2N_FILE, 1 },                   // 31
    { FILE_FRONT_LOADINGSCREEN_STORM_P2N, P2N_FILE, 1 },                    // 32
    { FILE_FRONT_LOADINGSCREEN_BEAST_P2N, P2N_FILE, 1 },                    // 33
    { FILE_FRONT_LOADINGSCREEN_PHOENIX_P2N, P2N_FILE, 1 },                  // 34
    { FILE_FRONT_LOADINGSCREEN_TOAD_P2N, P2N_FILE, 1 },                     // 35
    { FILE_FRONT_LOADINGSCREEN_MYSTIQUE_P2N, P2N_FILE, 1 },                 // 36
    { FILE_FRONT_LOADINGSCREEN_SABRETOOTH_P2N, P2N_FILE, 1 },               // 37
    { FILE_FRONT_LOADINGSCREEN_MAGNETO_P2N, P2N_FILE, 1 },                  // 38
    { FILE_FRONT_LOADINGSCREEN_NIGHTCRAWLER_P2N, P2N_FILE, 1 },             // 39
    { FILE_FRONT_LOADINGSCREEN_ROGUE_P2N, P2N_FILE, 1 },                    // 40
    { FILE_FRONT_LOADINGSCREEN_FORGE_P2N, P2N_FILE, 1 },                    // 41
    { FILE_FRONT_LOADINGSCREEN_JUGGERNAUT_P2N, P2N_FILE, 1 },               // 42
    { FILE_FRONT_LOADINGSCREEN_PSYLOCKE_P2N, P2N_FILE, 1 },                 // 43
    { FILE_FRONT_LOADINGSCREEN_HAVOK_P2N, P2N_FILE, 1 },                    // 44
    { FILE_FRONT_LOADINGSCREEN_LADYDEATHSTRIKE_P2N, P2N_FILE, 1 },          // 45
    { FILE_FRONT_LOADINGSCREEN_BETSY_P2N, P2N_FILE, 1 },                    // 46
    { FILE_FRONT_LOADINGSCREEN_BISHOP_P2N, P2N_FILE, 1 },                   // 47
    { FILE_FRONT_LOADINGSCREEN_DARKPHOENIX_P2N, P2N_FILE, 1 },              // 48
    { FILE_FRONT_LOADINGSCREEN_SENTINELA_P2N, P2N_FILE, 1 },                // 49
    { FILE_FRONT_LOADINGSCREEN_SENTINELB_P2N, P2N_FILE, 1 },                // 50
    { FILE_FRONT_LOADINGSCREEN_BASTION_P2N, P2N_FILE, 1 },                  // 51
    { FILE_FRONT_LOADINGSCREEN_BLOB_P2N, P2N_FILE, 1 },                     // 52
    { FILE_FRONT_LOADINGSCREEN_PYRO_P2N, P2N_FILE, 1 }                      // 53
};
// The pictures that are shown for each fighter when it has won the arcade mode
FE_TEXTURE_INFO ending_texture_info[24] = {
    { FILE_FRONT_LOADINGSCREEN_CYC_P2N, P2N_FILE, 1 },                      // 0
    { FILE_FRONT_LOADINGSCREEN_WOL_P2N, P2N_FILE, 1 },                      // 1
    { FILE_FRONT_LOADINGSCREEN_GAM_P2N, P2N_FILE, 1 },                      // 2
    { FILE_FRONT_LOADINGSCREEN_STO_P2N, P2N_FILE, 1 },                      // 3
    { FILE_FRONT_LOADINGSCREEN_BEA_P2N, P2N_FILE, 1 },                      // 4
    { FILE_FRONT_LOADINGSCREEN_PHO_P2N, P2N_FILE, 1 },                      // 5
    { FILE_FRONT_LOADINGSCREEN_TOA_P2N, P2N_FILE, 1 },                      // 6
    { FILE_FRONT_LOADINGSCREEN_MYS_P2N, P2N_FILE, 1 },                      // 7
    { FILE_FRONT_LOADINGSCREEN_SAB_P2N, P2N_FILE, 1 },                      // 8
    { FILE_FRONT_LOADINGSCREEN_MAG_P2N, P2N_FILE, 1 },                      // 9
    { FILE_FRONT_LOADINGSCREEN_NIG_P2N, P2N_FILE, 1 },                      // 10
    { FILE_FRONT_LOADINGSCREEN_ROG_P2N, P2N_FILE, 1 },                      // 11
    { FILE_FRONT_LOADINGSCREEN_FOR_P2N, P2N_FILE, 1 },                      // 12
    { FILE_FRONT_LOADINGSCREEN_JUG_P2N, P2N_FILE, 1 },                      // 13
    { FILE_FRONT_LOADINGSCREEN_BET_P2N, P2N_FILE, 1 },                      // 14
    { FILE_FRONT_LOADINGSCREEN_HAV_P2N, P2N_FILE, 1 },                      // 15
    { FILE_FRONT_LOADINGSCREEN_LAD_P2N, P2N_FILE, 1 },                      // 16
    { FILE_FRONT_LOADINGSCREEN_PSY_P2N, P2N_FILE, 1 },                      // 17
    { FILE_FRONT_LOADINGSCREEN_BIS_P2N, P2N_FILE, 1 },                      // 18
    { FILE_FRONT_LOADINGSCREEN_DAR_P2N, P2N_FILE, 1 },                      // 19
    { FILE_FRONT_LOADINGSCREEN_SNA_P2N, P2N_FILE, 1 },                      // 20
    { FILE_FRONT_LOADINGSCREEN_SNB_P2N, P2N_FILE, 1 },                      // 21
    { FILE_FRONT_LOADINGSCREEN_BAS_P2N, P2N_FILE, 1 },                      // 22
    { FILE_FRONT_LOADINGSCREEN_BLO_P2N, P2N_FILE, 1 }                       // 23
};
int gpCurrObj = 0;                              // the number of feSprites that are used
int g_nTotalSprites = 0;                        // the same
// The parts of a texture that has several pictures, for sub_tex_id
UV_INFO sub_texture_UVs[21] = {
    { 0, 0, 234, 23 },
    { 0, 81, 114, 102 },
    { 0, 101, 229, 119 },
    { 0, 24, 48, 79 },
    { 50, 24, 129, 79 },
    { 131, 24, 150, 43 },
    { 152, 24, 171, 43 },
    { 173, 24, 200, 43 },
    { 202, 24, 229, 43 },
    { 131, 45, 158, 64 },
    { 160, 46, 171, 63 },
    { 173, 46, 186, 63 },
    { 188, 46, 201, 63 },
    { 0, 121, 71, 136 },
    { 74, 121, 145, 136 },
    { 148, 121, 218, 136 },
    { 0, 138, 67, 149 },
    { 69, 138, 136, 149 },
    { 138, 138, 204, 149 },
    { 0, 151, 27, 175 },
    { 29, 151, 53, 178 }
};
int g_eaFeSprites[9] = {
    CHAR1_SPRITE, CHAR2_SPRITE, SOUND_BAR_SPRITE, MUSIC_BAR_SPRITE, SOUND_VOL_SPRITE, MUSIC_VOL_SPRITE, LOADING_SPRITE, ARENA_SPRITE, -1
};
int g_eaLoadingSprites[2] = { MENU_SPRITE, -1 };    // our name; the only kind of sprite on the loading screen
spriteinfo_t loadingSpriteInfo;                 // our name
int textureNum[253];
int loadingTextureNum[4];                       // our name; the textures of the loading screen
GS_Object_Type *feSprites[MAX_FE_GSOBJECT];

/*
================
func_00177F90

Frees the empty model of the loading screen's sprites, which func_00178040 has made
================
*/
void func_00177F90()
{
    spriteinfo_t *pInfo;        // our name

    for (int i = 0; g_eaLoadingSprites[i] != -1; i++)
    {
        pInfo = (spriteinfo_t *) tgtGetAssociation(g_eaLoadingSprites[i], 0);

        tgtRemove_Sprite(pInfo);
    }
}

/*
================
func_00178040

Makes the empty model for the sprites of the loading screen. func_00177F90 frees it
================
*/
void func_00178040()
{
    for (int i = 0; g_eaLoadingSprites[i] != -1; i++)
    {
        memset(&loadingSpriteInfo, 0, sizeof(loadingSpriteInfo));
        loadingSpriteInfo.type = 0;

        tgtLoadModel(&loadingSpriteInfo, (MASTER_ENUM) g_eaLoadingSprites[i], NULL);
    }
}

/*
================
LoadFeSprites

Makes an empty model for each kind of sprite that the menus use
================
*/
void LoadFeSprites()
{
    spriteinfo_t spriteInfo;

    for (int i = 0; g_eaFeSprites[i] != -1; i++)
    {
        memset(&spriteInfo, 0, sizeof(spriteInfo));
        spriteInfo.type = 0;

        tgtLoadModel(&spriteInfo, (MASTER_ENUM) g_eaFeSprites[i], NULL);
    }
}

/*
================
LoadFrontendTexture

Loads all textures of the menus and waits until they are there
================
*/
void LoadFrontendTexture()
{
    int i;
    int j;

    Async_InitList();

    InitFileInfoCounters();

    for (i = 0, j = 0; i < MAX_TEX_FILES; i++)
    {
        if (texture_info[i].type != WAD_FILE)
        {
            LoadFrontSpriteTexture(texture_info[i].name, texture_info[i].type, &textureNum[j], LOW_MEM, VRAM7_MEM);
        }
        else
        {
            LoadFrontSpriteTextureWad(texture_info[i].name, P2N_FILE, &textureNum[j], LOW_MEM, VRAM7_MEM);
        }

        j += texture_info[i].count;
    }

    Async_InitLoad();

    Async_BlockDataLoad();

    if (G_Message_Level >= 4)
    {
        for (i = 0; i < j; i++)
        {
            printf(" textureNum[ %d ] = %x \n", i, textureNum[i]);
        }
        printf(" total texture id = %d\n", 253);
    }
}

/*
================
func_001783D8

Loads one picture of loading_texture_info for the loading screen and waits until it is there. The two fighters aren't used
================
*/
void func_001783D8(int iPicture, int iChar1, int iChar2)
{
    Async_InitList();

    InitFileInfoCounters();

    const int iVram = VRAM6_MEM;    // our name

    tgtInitTextureLoad(iVram);

    for (int i = 0; i < 1; i++)
    {
        LoadLoadingScreenTexture(loading_texture_info[iPicture].name, loading_texture_info[iPicture].type, &loadingTextureNum[i], LOW_MEM, iVram);
    }

    Async_InitLoad();

    Async_BlockDataLoad();
}

/*
================
LoadLoadingTexture

Loads the picture that is shown at the end of the arcade mode, one for each fighter, and waits until it is there
================
*/
void LoadLoadingTexture(int iPicture)
{
    Async_InitList();

    InitFileInfoCounters();

    const int iVram = VRAM6_MEM;    // our name

    tgtInitTextureLoad(iVram);

    for (int i = 0; i < 1; i++)
    {
        LoadLoadingScreenTexture(ending_texture_info[iPicture].name, ending_texture_info[iPicture].type, &loadingTextureNum[i], LOW_MEM, iVram);
    }

    Async_InitLoad();

    Async_BlockDataLoad();
}

/*
================
func_001785C0

Gives back the picture that func_001783D8 has loaded
================
*/
void func_001785C0()
{
    for (int i = 0; i < 1; i++)
    {
        func_001A8EE8(loadingTextureNum[i]);
    }
}

/*
================
func_00178640

Loads the four pictures of the loading screen in front of a match and waits until they are there: the arena, both fighters and the "VS" between them
================
*/
void func_00178640(int iPicture, int iChar1, int iChar2)
{
    static int iaPictures[4] = { 0, 0, 0, 28 };     // our name; places in loading_texture_info

    iaPictures[0] = iPicture;
    iaPictures[1] = iChar1 + 29;                    // 29 is the first fighter
    iaPictures[2] = iChar2 + 29;

    Async_InitList();

    InitFileInfoCounters();

    const int iVram = VRAM6_MEM;    // our name

    tgtInitTextureLoad(iVram);

    for (int i = 0; i < 4; i++)
    {
        LoadLoadingScreenTexture(loading_texture_info[iaPictures[i]].name, loading_texture_info[iaPictures[i]].type, &loadingTextureNum[i], LOW_MEM,
                iVram);
    }

    Async_InitLoad();

    Async_BlockDataLoad();
}

/*
================
func_00178798

Gives back the four pictures that func_00178640 has loaded
================
*/
void func_00178798()
{
    for (int i = 0; i < 4; i++)
    {
        func_001A8EE8(loadingTextureNum[i]);
    }
}

/*
================
func_00178818

Makes the sprites of the loading screen from their table, up to the entry with sprite_id -1. SetupGS_Objects does the same for a menu: here the
textures are those of loadingTextureNum, and nothing moves
================
*/
void func_00178818(SPRITE_INFO *pSpriteInfo)
{
    short r;                    // our name
    short g;                    // our name
    short b;                    // our name
    short trans;                // our name
    GS_Object_Type *sobject_p;  // our name

    // BUG: feSprites has no place for number MAX_FE_GSOBJECT
    if (gpCurrObj > MAX_FE_GSOBJECT)
    {
        if (G_Message_Level > 0)
        {
            printf("Sprites buffer is full: MAX_FE_GSOBJECT(%d )> gpCurrObj%d!\n", MAX_FE_GSOBJECT, gpCurrObj);
        }
        return;
    }

    tgtClearRenderPipline();

    while (pSpriteInfo->sprite_id != -1)
    {
        sobject_p = GetAvailableObject();

        feSprites[gpCurrObj] = sobject_p;

        g_nTotalSprites++;

        sobject_p->model_number = pSpriteInfo->sprite_id;
        pSpriteInfo->gs_object_id = gpCurrObj;
        trans = pSpriteInfo->trans;
        feSet_Sprite_Transparency(sobject_p, trans);

        tgtAssociateObjectModel((tgt_Object_Type *) sobject_p, sobject_p->object_number, (MASTER_ENUM) sobject_p->model_number);

        sobject_p->nTex = loadingTextureNum[pSpriteInfo->tex_id];

        sobject_p->sort_adjust = (int) pSpriteInfo->sort_z;

        switch (pSpriteInfo->move_info_id)
        {
        case -1:
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        default:
            break;
        }

        sobject_p->xr = 0.0f;
        sobject_p->yr = 0.0f;
        sobject_p->zr = pSpriteInfo->rotz;

        sobject_p->xs = pSpriteInfo->xs;
        sobject_p->ys = pSpriteInfo->ys;
        sobject_p->zs = 0.0f;

        sobject_p->flipped_f = pSpriteInfo->flipped_f;
        sobject_p->hidden_f = pSpriteInfo->hidden_f;

        sobject_p->flags = pSpriteInfo->flag;
        sobject_p->flags |= 0x80;

        r = pSpriteInfo->r;
        g = pSpriteInfo->g;
        b = pSpriteInfo->b;

        sobject_p->red = r;
        sobject_p->green = g;
        sobject_p->blue = b;

        pSpriteInfo++;

        gpCurrObj++;
    }
}

/*
================
AssignTexture2Sprite

Gives a sprite one of the pictures of its texture. texture isn't used
================
*/
void AssignTexture2Sprite(GS_Object_Type *sobject_p, int texture, int sub_texture, MASTER_ENUM sprite)
{
    float u;
    float v;
    float w;
    float h;
    spriteinfo_t *ptr = (spriteinfo_t *) tgtGetAssociation(sprite, 0);

    u = sub_texture_UVs[sub_texture].u0;
    v = sub_texture_UVs[sub_texture].v0;
    w = sub_texture_UVs[sub_texture].u1 - sub_texture_UVs[sub_texture].u0;
    h = sub_texture_UVs[sub_texture].v1 - sub_texture_UVs[sub_texture].v0;

    ptr->pfSTs[0][0] = u / 256.0f;
    ptr->pfSTs[0][1] = v / 256.0f;

    ptr->pfSTs[1][0] = u / 256.0f;
    ptr->pfSTs[1][1] = (v + h) / 256.0f;

    ptr->pfSTs[2][0] = (u + w) / 256.0f;
    ptr->pfSTs[2][1] = v / 256.0f;

    ptr->pfSTs[3][0] = (u + w) / 256.0f;
    ptr->pfSTs[3][1] = (v + h) / 256.0f;

    ptr->flags = 1;

    ptr->width = (int) w;
    ptr->height = (int) h;

    sobject_p->spr_info = ptr;
}

/*
================
InitGS_Objects

Gives back all sprites of the front end
================
*/
void InitGS_Objects()
{
    for (int i = 0; i < g_nTotalSprites; i++)
    {
        if (feSprites[i])
        {
            feSprites[i]->header.free = 1;
        }
    }

    Array_ProcessArrays();

    for (int i = 0; i < MAX_FE_GSOBJECT; i++)
    {
        feSprites[i] = NULL;

        g_nTotalSprites = 0;
    }

    gpCurrObj = 0;

    tgtInitTextureLoad(VRAM7_MEM);

    g_LoadBgTexture = 1;
}

/*
================
SetupGS_Objects

Makes the sprites of a menu's table, up to the entry with sprite_id -1. Those that have a move_info_id begin outside of the screen, or without size or
colour, and Update_GS_Objects brings them to their places
================
*/
void SetupGS_Objects(SPRITE_INFO *pSpriteInfo)
{
    short r;
    short g;
    short b;
    short trans;
    GS_Object_Type *sobject_p;
    int flag;

    // BUG: feSprites has no place for number MAX_FE_GSOBJECT, and the table that begins here can be longer than what is left
    if (gpCurrObj > MAX_FE_GSOBJECT)
    {
        if (G_Message_Level > 0)
        {
            printf("Sprites buffer is full: MAX_FE_GSOBJECT(%d )> gpCurrObj%d!\n", MAX_FE_GSOBJECT, gpCurrObj);
        }
        return;
    }

    tgtClearRenderPipline();

    tgtInitTextureLoad(VRAM7_MEM);

    while (pSpriteInfo->sprite_id != -1)
    {
        sobject_p = GetAvailableObject();

        feSprites[gpCurrObj] = sobject_p;

        g_nTotalSprites++;

        sobject_p->model_number = pSpriteInfo->sprite_id;
        pSpriteInfo->gs_object_id = gpCurrObj;
        trans = pSpriteInfo->trans;
        feSet_Sprite_Transparency(sobject_p, trans);

        tgtAssociateObjectModel((tgt_Object_Type *) sobject_p, sobject_p->object_number, (MASTER_ENUM) sobject_p->model_number);

        flag = pSpriteInfo->flag;

        // A sprite that shows several textures one after the other. animation_info has their number, the first one and the one that is shown
        if (flag & 0xF)
        {
            if (flag & 1)
            {
                sobject_p->animation_info.tween_steps_count = 8;
            }
            if (flag & 2)
            {
                sobject_p->animation_info.tween_steps_count = 14;
            }
            if (flag & 4)
            {
                sobject_p->animation_info.tween_steps_count = 27;
            }
            if (flag & 8)
            {
                sobject_p->animation_info.tween_steps_count = 7;
            }

            flag &= ~7;

            sobject_p->animation_info.frame = 0;
            sobject_p->animation_info.tween_from_current = textureNum[pSpriteInfo->tex_id];
        }
        else
        {
            sobject_p->animation_info.tween_from_current = 0;
            sobject_p->animation_info.tween_steps_count = 0;
        }

        switch (pSpriteInfo->move_info_id)
        {
        case -1:                                // stands in its place
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 1:                                 // from the right
            sobject_p->x_scn = (short) (pSpriteInfo->x + 320.0f);
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 2:                                 // from the left
            sobject_p->x_scn = (short) (pSpriteInfo->x - 320.0f);
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 4:                                 // from above
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) (pSpriteInfo->y - 240.0f);
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 3:                                 // from below
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) (pSpriteInfo->y + 240.0f);
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 5:                                 // from the four corners
            sobject_p->x_scn = (short) (pSpriteInfo->x + 320.0f);
            sobject_p->y_scn = (short) (pSpriteInfo->y - 240.0f);
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 6:
            sobject_p->x_scn = (short) (pSpriteInfo->x + 320.0f);
            sobject_p->y_scn = (short) (pSpriteInfo->y + 240.0f);
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 7:
            sobject_p->x_scn = (short) (pSpriteInfo->x - 320.0f);
            sobject_p->y_scn = (short) (pSpriteInfo->y - 240.0f);
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 8:
            sobject_p->x_scn = (short) (pSpriteInfo->x - 320.0f);
            sobject_p->y_scn = (short) (pSpriteInfo->y + 240.0f);
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 10:                                // grows in width
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->xs = 0.0f;
            sobject_p->ys = pSpriteInfo->ys;
            break;
        case 11:                                // grows in height
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->ys = 0.0f;
            sobject_p->xs = pSpriteInfo->xs;
            break;
        case 13:                                // grows in both
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->xs = 0.0f;
            sobject_p->ys = 0.0f;
            break;
        case 14:                                // fades in
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->alpha = 1;
            break;
        case 12:                                // appears after some frames
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->animation_info.frame = 20;
            break;
        case 15:
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->animation_info.frame = 10;
            break;
        case 16:
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->animation_info.frame = 12;
            break;
        case 17:
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->animation_info.frame = 14;
            break;
        case 18:
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->animation_info.frame = 16;
            break;
        case 19:
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->animation_info.frame = 18;
            break;
        }

        // one picture of the main wad stands lower in PAL mode
        if (G_Pal_Flag && pSpriteInfo->tex_id == 46)
        {
            sobject_p->y_scn += 16.0f;
        }

        sobject_p->nTex = textureNum[pSpriteInfo->tex_id];

        if (pSpriteInfo->sub_tex_id != -1)
        {
            AssignTexture2Sprite(sobject_p, textureNum[pSpriteInfo->tex_id], pSpriteInfo->sub_tex_id, (MASTER_ENUM) sobject_p->model_number);
        }

        sobject_p->sort_adjust = (int) pSpriteInfo->sort_z;

        sobject_p->xr = 0.0f;
        sobject_p->yr = 0.0f;
        sobject_p->zr = pSpriteInfo->rotz;

        sobject_p->xs = pSpriteInfo->xs;
        sobject_p->ys = pSpriteInfo->ys;
        sobject_p->zs = 0.0f;

        sobject_p->flipped_f = pSpriteInfo->flipped_f;
        sobject_p->hidden_f = pSpriteInfo->hidden_f;

        sobject_p->flags = flag;
        sobject_p->flags |= 0x80;

        r = pSpriteInfo->r;
        g = pSpriteInfo->g;
        b = pSpriteInfo->b;

        sobject_p->red = r;
        sobject_p->green = g;
        sobject_p->blue = b;

        Set_Sprite_Texture(sobject_p, pSpriteInfo->tex_id);

        // A texture that is streamed from the disc
        if (flag & 0x100)
        {
            if (pSpriteInfo->texchannel == -1)
            {
                int iFileId;
                int iTexChannel;

                iFileId = pSpriteInfo->str_id;
                iTexChannel = SetupTexChannel(sobject_p->nTex, iFileId);

                SetupTexSprite(iTexChannel, (int) pSpriteInfo->x, (int) pSpriteInfo->y, 0, 0);

                EnableTexChannel(iTexChannel);

                pSpriteInfo->texchannel = iTexChannel;
            }
            else
            {
                EnableTexChannel(pSpriteInfo->texchannel);
            }
        }

        pSpriteInfo++;

        gpCurrObj++;
    }
}

/*
================
InitGS_ObjRervAmin

Prepares the sprites of a menu's table for the way out when the menu is left: Update_GS_Objects then moves them off the screen
================
*/
void InitGS_ObjRervAmin(SPRITE_INFO *pSpriteInfo)
{
    GS_Object_Type *sobject_p;
    int flag;
    int objId;

    tgtClearRenderPipline();

    if (!pSpriteInfo)
    {
        return;
    }

    if (!pSpriteInfo)
    {
        return;
    }

    while (pSpriteInfo->sprite_id != -1)
    {
        objId = pSpriteInfo->gs_object_id;

        if (objId == -1)
        {
            pSpriteInfo++;
            continue;
        }

        sobject_p = feSprites[objId];

        flag = pSpriteInfo->flag;

        if (flag & 0xF)
        {
            if (flag & 1)
            {
                sobject_p->animation_info.tween_steps_count = 8;
            }
            if (flag & 2)
            {
                sobject_p->animation_info.tween_steps_count = 14;
            }
            if (flag & 4)
            {
                sobject_p->animation_info.tween_steps_count = 27;
            }
            if (flag & 8)
            {
                sobject_p->animation_info.tween_steps_count = 7;
            }

            flag &= ~7;

            sobject_p->animation_info.frame = 0;
            sobject_p->animation_info.tween_from_current = textureNum[pSpriteInfo->tex_id];
        }
        else
        {
            sobject_p->animation_info.tween_from_current = 0;
            sobject_p->animation_info.tween_steps_count = 0;
        }

        switch (pSpriteInfo->move_info_id)
        {
        case -1:                                // vanishes at once
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->hidden_f = 1;
            break;
        case 1:                                 // to the right
            sobject_p->x = (short) (pSpriteInfo->x + 320.0f);
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 2:                                 // to the left
            sobject_p->x = (short) (pSpriteInfo->x - 320.0f);
            sobject_p->y = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 4:                                 // upwards
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) (pSpriteInfo->y - 240.0f);
            sobject_p->z = 100.0f;
            break;
        case 3:                                 // downwards
            sobject_p->x = (short) pSpriteInfo->x;
            sobject_p->y = (short) (pSpriteInfo->y + 240.0f);
            sobject_p->z = 100.0f;
            break;
        case 5:                                 // to the four corners
            sobject_p->x = (short) (pSpriteInfo->x + 320.0f);
            sobject_p->y = (short) (pSpriteInfo->y - 240.0f);
            sobject_p->z = 100.0f;
            break;
        case 6:
            sobject_p->x = (short) (pSpriteInfo->x + 320.0f);
            sobject_p->y = (short) (pSpriteInfo->y + 240.0f);
            sobject_p->z = 100.0f;
            break;
        case 7:
            sobject_p->x = (short) (pSpriteInfo->x - 320.0f);
            sobject_p->y = (short) (pSpriteInfo->y - 240.0f);
            sobject_p->z = 100.0f;
            break;
        case 8:
            sobject_p->x = (short) (pSpriteInfo->x - 320.0f);
            sobject_p->y = (short) (pSpriteInfo->y + 240.0f);
            sobject_p->z = 100.0f;
            break;
        case 9:
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            break;
        case 14:
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->alpha = 1;
            sobject_p->hidden_f = 1;
            break;
        case 12:
            sobject_p->hidden_f = 1;
            break;
        case 15:                                // vanish one after the other
            sobject_p->animation_info.frame = 10;
            break;
        case 16:
            sobject_p->animation_info.frame = 8;
            break;
        case 17:
            sobject_p->animation_info.frame = 6;
            break;
        case 18:
            sobject_p->animation_info.frame = 4;
            break;
        case 19:
            sobject_p->animation_info.frame = 2;
            break;
        }

        pSpriteInfo++;
    }
}

/*
================
Delete_StreamTexCh

Ends the streaming of all streamed textures of a menu's table. The table can be NULL
================
*/
void Delete_StreamTexCh(SPRITE_INFO *pSpriteInfo)
{
    if (!pSpriteInfo)
    {
        return;
    }

    while (pSpriteInfo->sprite_id != -1)
    {
        if (pSpriteInfo->flag & 0x100)
        {
            int iTexChannel;

            iTexChannel = pSpriteInfo->texchannel;

            if (iTexChannel == -1)
            {
                pSpriteInfo++;
                continue;
            }

            DeleteTexChannel(iTexChannel);
            DisableTexChannel(iTexChannel);

            pSpriteInfo->texchannel = -1;
        }

        pSpriteInfo++;
    }
}

/*
================
Update_GS_Objects

One frame of the movement of a menu's sprites, in or out. A sprite goes a sixteenth of what is left in each frame, so it slows down.
g_bNormalAnimSprites is 0 when those that grew have to shrink again
================
*/
void Update_GS_Objects(SPRITE_INFO *pSpriteInfo)
{
    GS_OBJECT_STRUCT *sobject_p;

    while (pSpriteInfo->sprite_id != -1)
    {
        if (pSpriteInfo->gs_object_id > MAX_FE_GSOBJECT)
        {
            printf("MAX_FE_GSOBJECT( %d )>pSpriteInfo->gs_object_id( %d )!\n", MAX_FE_GSOBJECT, pSpriteInfo->gs_object_id);
            pSpriteInfo++;
            continue;
        }

        sobject_p = feSprites[pSpriteInfo->gs_object_id];

        switch (pSpriteInfo->move_info_id)
        {
        case -1:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            sobject_p->x_scn += (sobject_p->x - sobject_p->x_scn) / 16.0f;
            sobject_p->y_scn += (sobject_p->y - sobject_p->y_scn) / 16.0f;
            break;
        case 14:
            if (sobject_p->alpha < 40)
            {
                if (oddFrame)
                {
                    sobject_p->alpha++;
                }
                sobject_p->alpha += sobject_p->alpha >> 2;
            }
            break;
        case 10:
            if (g_bNormalAnimSprites)
            {
                if (fabs(sobject_p->xs - 1.0f) > FLT_EPSILON)
                {
                    sobject_p->xs += 0.2f;

                    if (sobject_p->xs > 1.0f)
                    {
                        sobject_p->xs = 1.0f;
                    }
                }
            }
            else
            {
                if (sobject_p->xs >= 0.0f)
                {
                    sobject_p->xs -= 0.2f;
                }
            }
            break;
        case 11:
            if (g_bNormalAnimSprites)
            {
                if (G_Pal_Flag)
                {
                    if (fabs(sobject_p->ys - 0.9f) > FLT_EPSILON)
                    {
                        sobject_p->ys += 0.05f;

                        if (sobject_p->ys > 0.9f)
                        {
                            sobject_p->ys = 0.9f;
                        }
                    }
                }
                else
                {
                    if (fabs(sobject_p->ys - 0.8f) > FLT_EPSILON)
                    {
                        sobject_p->ys += 0.05f;

                        if (sobject_p->ys > 0.8f)
                        {
                            sobject_p->ys = 0.8f;
                        }
                    }
                }
            }
            else
            {
                if (sobject_p->ys >= 0.0f)
                {
                    sobject_p->ys -= 0.05f;
                }
            }
            break;
        case 13:
            if (g_bNormalAnimSprites)
            {
                if (fabs(sobject_p->xs - 1.0f) > FLT_EPSILON)
                {
                    sobject_p->xs += 0.05f;
                    sobject_p->ys += 0.05f;

                    if (sobject_p->xs > 1.0f)
                    {
                        sobject_p->xs = 1.0f;
                        sobject_p->ys += 0.05f;
                    }
                }
            }
            else
            {
                if (sobject_p->xs >= 0.0f)
                {
                    sobject_p->xs -= 0.05f;
                    sobject_p->ys -= 0.05f;
                }
            }
            break;
        case 12:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
            if (g_bNormalAnimSprites)
            {
                if (sobject_p->animation_info.frame > 0)
                {
                    sobject_p->hidden_f = 1;

                    sobject_p->animation_info.frame--;

                    if (sobject_p->animation_info.frame == 0)
                    {
                        sobject_p->hidden_f = 0;
                    }
                }
            }
            else
            {
                if (sobject_p->animation_info.frame > 0)
                {
                    sobject_p->animation_info.frame--;

                    if (sobject_p->animation_info.frame == 0)
                    {
                        sobject_p->hidden_f = 1;
                    }
                }
            }
            break;
        }

        pSpriteInfo++;
    }
}

/*
================
Set_Sprite_RGB_Object

Sets the colour of a sprite; 128 is the brightness of the texture
================
*/
void Set_Sprite_RGB_Object(GS_Object_Type *object_p, int r, int g, int b)
{
    object_p->red = r;
    object_p->green = g;
    object_p->blue = b;

    func_00163B38(object_p);
}

/*
================
Set_Sprite_Texture

Gives a sprite the texture with this place in textureNum. When the sprite is shown, the texture is loaded into the video memory at once; one that is
streamed (flag 0x100), or a large picture (0x1000), stays as it is when it is there already
================
*/
void Set_Sprite_Texture(GS_Object_Type *object_p, int texnum)
{
    object_p->nTex = textureNum[texnum];

    if ((object_p->flags & 0x100) && g_LoadBgTexture)
    {
        g_LoadBgTexture = 0;
        g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
    }

    if (object_p->hidden_f == 0)
    {
        if (!(object_p->flags & 0x100) && !(object_p->flags & 0x1000))
        {
            g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
        }

        g_pTextureManager->BindTexture(object_p->nTex, 0, false);
    }
}

/*
================
feSet_Sprite_Transparency

trans: 0 opaque, 1 three quarters, 2 half; any other number is the alpha itself
================
*/
void feSet_Sprite_Transparency(GS_Object_Type *object_p, int trans)
{
    switch (trans)
    {
    case 0:
        object_p->alpha = 128;
        break;
    case 1:
        object_p->alpha = 96;
        break;
    case 2:
        object_p->alpha = 64;
        break;
    default:
        object_p->alpha = trans;
        break;
    }
}

/*
================
init_front_sprites

Prepares the sprites and the textures of the menus
================
*/
void init_front_sprites()
{
    InitGS_Objects();

    LoadFrontendTexture();
}

/*
================
HideGsObject
================
*/
void HideGsObject(GS_Object_Type *object_p)
{
    object_p->hidden_f = 1;
}

/*
================
UnHideGsObject
================
*/
void UnHideGsObject(GS_Object_Type *object_p)
{
    object_p->hidden_f = 0;
}

/*
================
UploadSpritesTexToVram

Loads the textures of all visible sprites into the video memory again. Those that are streamed (flag 0x100) and the large pictures (0x1000) stay as
they are when they are there already
================
*/
void UploadSpritesTexToVram()
{
    GS_Object_Type *object_p = feSprites[0];

    tgtInitTextureLoad(VRAM7_MEM);

    for (int i = 0; i < g_nTotalSprites; i++)
    {
        if (object_p->hidden_f == 0)
        {
            if (!(object_p->flags & 0x100) && !(object_p->flags & 0x1000))
            {
                g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
            }
            g_pTextureManager->BindTexture(object_p->nTex, 0, false);
        }
        // BUG: this should be i + 1. The first sprite is done twice, the last one never
        object_p = feSprites[i];
    }
}
