// spritesUtil.cpp -- the sprites of the front end: their textures, and how a menu makes them from its table and moves them in and out

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "header_inline.h"

struct FE_TEXTURE_INFO {
    int name;                                       // 0x0
    int type;                                       // 0x4
    int count;                                      // 0x8
};    // 0xC bytes

void *g_feStartAddr = NULL;                     // nothing uses this one and the next
int g_feAllocSize = 0;
int g_LoadBgTexture = 1;                        // 0 when a streamed texture was thrown out of the video memory since InitGS_Objects
// The files with the textures of the front end, and how many each has. On the right the place of the first one in textureNum: the tables of sprites
// have these numbers as tex_id. The first eight are loaded alone, for the screens that come before the menus
FE_TEXTURE_INFO texture_info[86] = {
    { FILE_FRONT_SPRITES_LEGALA_P2N, P2N_FILE, 1 },              // 0
    { FILE_FRONT_SPRITES_LEGALB_P2N, P2N_FILE, 1 },              // 1
    { FILE_FRONT_SPRITES_LEGALC_P2N, P2N_FILE, 1 },              // 2
    { FILE_FRONT_SPRITES_LEGALD_P2N, P2N_FILE, 1 },              // 3
    { FILE_FRONT_SPRITES_LOADINGA_P2N, P2N_FILE, 1 },            // 4
    { FILE_FRONT_SPRITES_LOADINGB_P2N, P2N_FILE, 1 },            // 5
    { FILE_FRONT_SPRITES_LOADINGC_P2N, P2N_FILE, 1 },            // 6
    { FILE_FRONT_SPRITES_LOADINGD_P2N, P2N_FILE, 1 },            // 7
    { FILE_FRONT_SPRITES_BGA_P2N, P2N_FILE, 1 },                 // 8
    { FILE_FRONT_SPRITES_BGB_P2N, P2N_FILE, 1 },                 // 9
    { FILE_FRONT_SPRITES_BGC_P2N, P2N_FILE, 1 },                 // 10
    { FILE_FRONT_SPRITES_BGD_P2N, P2N_FILE, 1 },                 // 11
    { FILE_FRONT_SPRITES_PRESSX_P2N, P2N_FILE, 1 },              // 12
    { FILE_PANEL_PANEL01_P2N, P2N_FILE, 1 },                     // 13
    { FILE_FRONT_SPRITES_MAINA1_P2N, P2N_FILE, 1 },              // 14
    { FILE_FRONT_SPRITES_MAINA2_P2N, P2N_FILE, 1 },              // 15
    { FILE_FRONT_SPRITES_MAINA3_P2N, P2N_FILE, 1 },              // 16
    { FILE_FRONT_SPRITES_MAINA4_P2N, P2N_FILE, 1 },              // 17
    { FILE_FRONT_SPRITES_MAINA5_P2N, P2N_FILE, 1 },              // 18
    { FILE_FRONT_SPRITES_MAINB1_P2N, P2N_FILE, 1 },              // 19
    { FILE_FRONT_SPRITES_MAINB2_P2N, P2N_FILE, 1 },              // 20
    { FILE_FRONT_SPRITES_MAINC1_P2N, P2N_FILE, 1 },              // 21
    { FILE_FRONT_SPRITES_SECONDA1_P2N, P2N_FILE, 1 },            // 22
    { FILE_FRONT_SPRITES_SECONDB1_P2N, P2N_FILE, 1 },            // 23
    { FILE_FRONT_SPRITES_SECONDB2_P2N, P2N_FILE, 1 },            // 24
    { FILE_FRONT_SPRITES_SECONDC1_P2N, P2N_FILE, 1 },            // 25
    { FILE_FRONT_SPRITES_SECONDD1_P2N, P2N_FILE, 1 },            // 26
    { FILE_FRONT_SPRITES_OPTIONA1_P2N, P2N_FILE, 1 },            // 27
    { FILE_FRONT_SPRITES_OPTIONB1_P2N, P2N_FILE, 1 },            // 28
    { FILE_FRONT_SPRITES_OPTIONB2_P2N, P2N_FILE, 1 },            // 29
    { FILE_FRONT_SPRITES_OPTIONC1_P2N, P2N_FILE, 1 },            // 30
    { FILE_FRONT_SPRITES_OPTIONC2_P2N, P2N_FILE, 1 },            // 31
    { FILE_FRONT_SPRITES_MENUBOXA1_P2N, P2N_FILE, 1 },           // 32
    { FILE_FRONT_SPRITES_CHARHEADS_WAD, WAD_FILE, 25 },          // 33 to 57
    { FILE_FRONT_SPRITES_SELECTOR1_P2N, P2N_FILE, 1 },           // 58
    { FILE_FRONT_SPRITES_SELECTOR2_P2N, P2N_FILE, 1 },           // 59
    { FILE_FRONT_SPRITES_P1_P2N, P2N_FILE, 1 },                  // 60
    { FILE_FRONT_SPRITES_P2_P2N, P2N_FILE, 1 },                  // 61
    { FILE_FRONT_SPRITES_NUMERIC_WAD, WAD_FILE, 8 },             // 62 to 69
    { FILE_FRONT_SPRITES_COMPUTER_WAD, WAD_FILE, 8 },            // 70 to 77
    { FILE_FRONT_SPRITES_PROGRAM_WAD, WAD_FILE, 14 },            // 78 to 91
    { FILE_FRONT_SPRITES_GRAPH_WAD, WAD_FILE, 8 },               // 92 to 99
    { FILE_FRONT_SPRITES_SCORE_WAD, WAD_FILE, 27 },              // 100 to 126
    { FILE_FRONT_SPRITES_SIDEONE_WAD, WAD_FILE, 8 },             // 127 to 134
    { FILE_FRONT_SPRITES_XLOGOA1_P2N, P2N_FILE, 1 },             // 135
    { FILE_FRONT_SPRITES_OVERLAY14_P2N, P2N_FILE, 1 },           // 136
    { FILE_FRONT_SPRITES_XLOGO_P2N, P2N_FILE, 1 },               // 137
    { FILE_FRONT_SPRITES_MEMORY1_P2N, P2N_FILE, 1 },             // 138
    { FILE_FRONT_SPRITES_MEMORY2_P2N, P2N_FILE, 1 },             // 139
    { FILE_FRONT_SPRITES_MUSICSELECT_P2N, P2N_FILE, 1 },         // 140
    { FILE_FRONT_SPRITES_SCREENADJUSTSELECT_P2N, P2N_FILE, 1 },  // 141
    { FILE_FRONT_SPRITES_PAD_P2N, P2N_FILE, 1 },                 // 142
    { FILE_FRONT_SPRITES_CERE_WAD, WAD_FILE, 8 },                // 143 to 150
    { FILE_FRONT_SPRITES_SUBARENAS_WAD, WAD_FILE, 22 },          // 151 to 172
    { FILE_FRONT_SPRITES_ARENAS_WAD, WAD_FILE, 22 },             // 173 to 194
    { FILE_FRONT_SPRITES_ARENASBOX_P2N, P2N_FILE, 1 },           // 195
    { FILE_FRONT_SPRITES_HEADSBOX_P2N, P2N_FILE, 1 },            // 196
    { FILE_FRONT_SPRITES_XCIRCLE2_P2N, P2N_FILE, 1 },            // 197
    { FILE_FRONT_SPRITES_BACKBOX_P2N, P2N_FILE, 1 },             // 198
    { FILE_FRONT_SPRITES_XMEN2_P2N, P2N_FILE, 1 },               // 199
    { FILE_FRONT_SPRITES_BACKGROUND01_TGA, TGA_FILE, 1 },        // 200
    { FILE_FRONT_SPRITES_CYCLOPS_P2N, P2N_FILE, 1 },             // 201
    { FILE_FRONT_SPRITES_WOLVERINE_P2N, P2N_FILE, 1 },           // 202
    { FILE_FRONT_SPRITES_GAMBIT_P2N, P2N_FILE, 1 },              // 203
    { FILE_FRONT_SPRITES_STORM_P2N, P2N_FILE, 1 },               // 204
    { FILE_FRONT_SPRITES_BEAST_P2N, P2N_FILE, 1 },               // 205
    { FILE_FRONT_SPRITES_PHOENIX_P2N, P2N_FILE, 1 },             // 206
    { FILE_FRONT_SPRITES_TOAD_P2N, P2N_FILE, 1 },                // 207
    { FILE_FRONT_SPRITES_MYSTIQUE_P2N, P2N_FILE, 1 },            // 208
    { FILE_FRONT_SPRITES_SABRETOOTH_P2N, P2N_FILE, 1 },          // 209
    { FILE_FRONT_SPRITES_MAGNETO_P2N, P2N_FILE, 1 },             // 210
    { FILE_FRONT_SPRITES_NIGHTCRAWLER_P2N, P2N_FILE, 1 },        // 211
    { FILE_FRONT_SPRITES_ROGUE_P2N, P2N_FILE, 1 },               // 212
    { FILE_FRONT_SPRITES_FORGE_P2N, P2N_FILE, 1 },               // 213
    { FILE_FRONT_SPRITES_JUGGERNAUT_P2N, P2N_FILE, 1 },          // 214
    { FILE_FRONT_SPRITES_PSYLOCKE_P2N, P2N_FILE, 1 },            // 215
    { FILE_FRONT_SPRITES_HAVOK_P2N, P2N_FILE, 1 },               // 216
    { FILE_FRONT_SPRITES_LADYDEATHSTRIKE_P2N, P2N_FILE, 1 },     // 217
    { FILE_FRONT_SPRITES_PSYLOCKE1_P2N, P2N_FILE, 1 },           // 218
    { FILE_FRONT_SPRITES_BISHOP_P2N, P2N_FILE, 1 },              // 219
    { FILE_FRONT_SPRITES_SENTINA_P2N, P2N_FILE, 1 },             // 220
    { FILE_FRONT_SPRITES_DARKPHOENIX_P2N, P2N_FILE, 1 },         // 221
    { FILE_FRONT_SPRITES_SENTINB_P2N, P2N_FILE, 1 },             // 222
    { FILE_FRONT_SPRITES_BLOB_P2N, P2N_FILE, 1 },                // 223
    { FILE_FRONT_SPRITES_BASTION_P2N, P2N_FILE, 1 },             // 224
    { FILE_FRONT_SPRITES_PYRO_P2N, P2N_FILE, 1 },                // 225
};
int MAX_TEX_FILES = 86;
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
// Nothing uses this table
Sprite_Move_Info spr_move_info[38] = {
    { 0, 1, -484, 12, 84, 12, 56, 0, 1, 1, 0, 0 },
    { 0, 1, -232, 12, 320, 12, 55, 0, 1, 1, 0, 0 },
    { 0, 1, 640, 147, 80, 147, -56, 0, 1, 1, 0, 0 },
    { 0, 1, 880, 147, 320, 147, -56, 0, 1, 1, 0, 0 },
    { 0, 1, -360, 45, 140, 45, 50, 0, 1, 1, 0, 0 },
    { 0, 1, -183, 45, 320, 45, 50, 0, 1, 1, 0, 0 },
    { 0, 1, 640, 165, 140, 165, -50, 0, 1, 1, 0, 0 },
    { 0, 1, 820, 165, 320, 165, -43, 0, 1, 1, 0, 0 },
    { 0, 1, 164, 500, 164, 440, 0, -6, 1, 1, 0, 0 },
    { 0, 1, 364, 500, 364, 440, 0, -6, 1, 1, 0, 0 },
    { 0, 1, -120, -144, 0, 0, 12, 14, 1, 1, 0, 0 },
    { 0, 1, 640, 480, 520, 336, -12, -14, 1, 1, 0, 0 },
    { 0, 1, 216, 480, 216, 272, 0, -20, 1, 1, 0, 0 },
    { 0, 1, -296, 8, 64, 8, 36, 0, 1, 1, 0, 0 },
    { 0, 1, -80, 8, 278, 8, 36, 0, 1, 1, 0, 0 },
    { 0, 1, 640, 8, 356, 8, -28, 0, 1, 1, 0, 0 },
    { 0, 1, 64, -22, 64, 8, 0, 3, 1, 1, 0, 0 },
    { 0, 1, -120, 140, 40, 140, 16, 0, 1, 1, 0, 0 },
    { 0, 1, -120, 158, 40, 158, 16, 0, 1, 1, 0, 0 },
    { 0, 1, -120, 176, 40, 176, 16, 0, 1, 1, 0, 0 },
    { 0, 1, -120, 194, 40, 194, 16, 0, 1, 1, 0, 0 },
    { 0, 1, 512, 140, 350, 140, -16, 0, 1, 1, 0, 0 },
    { 0, 1, 512, 158, 350, 158, -16, 0, 1, 1, 0, 0 },
    { 0, 1, 512, 176, 350, 176, -16, 0, 1, 1, 0, 0 },
    { 0, 1, 512, 194, 350, 194, -16, 0, 1, 1, 0, 0 },
    { 0, 1, 170, 102, 170, 102, 0, 0, 4, 1, 0, 0 },
    { 0, 1, 170, 122, 170, 122, 0, 0, 4, 1, 0, 0 },
    { 0, 1, 512, 130, 320, 130, -18, 0, 1, 1, 0, 0 },
    { 0, 1, -160, 130, 40, 130, 20, 0, 1, 1, 0, 0 },
    { 0, 1, -160, 125, 20, 125, 18, 0, 1, 1, 0, 0 },
    { 0, 1, 512, 125, 310, 125, -20, 0, 1, 1, 0, 0 },
    { 0, 1, -252, 20, 0, 20, 25, 0, 1, 1, 0, 0 },
    { 0, 1, 50, 256, 50, 120, 0, -13, 1, 1, 0, 0 },
    { 0, 1, 512, 50, 272, 50, -24, 0, 1, 1, 0, 0 },
    { 0, 1, 512, 28, 272, 28, -24, 0, 1, 1, 0, 0 },
    { 0, 1, 24, 260, 24, 156, 0, -10, 1, 1, 0, 0 },
    { 0, 1, 210, 260, 210, 156, 0, -10, 1, 1, 0, 0 },
    { 0, 1, 204, 148, 204, 148, 0, 0, 1, 1, 0, 0 }
};
int g_eaFeSprites[9] = {
    CHAR1_SPRITE, CHAR2_SPRITE, SOUND_BAR_SPRITE, MUSIC_BAR_SPRITE, SOUND_VOL_SPRITE, MUSIC_VOL_SPRITE, LOADING_SPRITE, ARENA_SPRITE, -1
};
GS_Object_Type *feSprites[MAX_FE_GSOBJECT];
int textureNum[226];
GS_Object_Type *g_pTestSpr;                     // nothing uses it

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

    for (i = 8, j = 8; i < MAX_TEX_FILES; i++)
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
        printf(" total texture id = %d\n", 226);
    }
}

/*
================
LoadLoadingTexture

Loads the textures of the screens that come before the menus, and waits until they are there
================
*/
void LoadLoadingTexture()
{
    int i;

    Async_InitList();

    InitFileInfoCounters();

    for (i = 0; i < 8; i++)
    {
        if (texture_info[i].type != WAD_FILE)
        {
            LoadFrontSpriteTexture(texture_info[i].name, texture_info[i].type, &textureNum[i], LOW_MEM, VRAM7_MEM);
        }
    }

    Async_InitLoad();

    Async_BlockDataLoad();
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
        case 12:                                // appears after 40 frames
            sobject_p->x_scn = (short) pSpriteInfo->x;
            sobject_p->y_scn = (short) pSpriteInfo->y;
            sobject_p->z = 100.0f;
            sobject_p->animation_info.frame = 40;
            break;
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

    while (pSpriteInfo->sprite_id != -1)
    {
        objId = pSpriteInfo->gs_object_id;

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
                    sobject_p->xs += 0.05f;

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
                    sobject_p->xs -= 0.05f;
                }
            }
            break;
        case 11:
            if (g_bNormalAnimSprites)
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
            if (sobject_p->animation_info.frame > 0)
            {
                sobject_p->hidden_f = 1;

                sobject_p->animation_info.frame--;

                if (sobject_p->animation_info.frame == 0)
                {
                    sobject_p->hidden_f = 0;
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
}

/*
================
Set_Sprite_Texture

Gives a sprite the texture with this place in textureNum. When the sprite is shown, the texture is loaded into the video memory at once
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
        if (!(object_p->flags & 0x100))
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
Init_Loading_Sprites

Prepares the sprites and the textures of the screens that come before the menus
================
*/
void Init_Loading_Sprites()
{
    InitGS_Objects();

    LoadLoadingTexture();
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

Loads the textures of all visible sprites into the video memory, except those that are streamed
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
            if (!(object_p->flags & 0x100))
            {
                g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
            }
            g_pTextureManager->BindTexture(object_p->nTex, 0, false);
        }
        // BUG: this should be i + 1. The first sprite is done twice, the last one never
        object_p = feSprites[i];
    }
}
