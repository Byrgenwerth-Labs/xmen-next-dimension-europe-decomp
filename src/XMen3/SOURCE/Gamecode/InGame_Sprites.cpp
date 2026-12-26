// InGame_Sprites.cpp -- the pictures of the in-game menu: two controllers for its page of button settings

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "header_inline.h"

struct FE_TEXTURE_INFO {
    int name;                                       // 0x0
    int type;                                       // 0x4
};    // 0x8 bytes

int g_iInGameSprites = 0;                   // the number of InGameSprites. Nothing in the release ever adds one
FE_TEXTURE_INFO inGameTexInfo[1] = {
    { FILE_FRONT_SPRITES_PAD_P2N, P2N_FILE },
};
// One controller for each player, side by side. The entry with sprite_id -1 is the end
SPRITE_INFO inGame_Ccfg_Spr_Lst[3] = {
    // tex_id, sub_tex_id, sprite_id, x, y, xs, ys, r, g, b, trans, rotz, sort_z, flag, flipped_f, hidden_f, move_info_id, gs_object_id,
    // str_id, texchannel
    { 0, -1, CHAR1_SPRITE, 32.0f, 100.0f, 0.75f, 0.5f, 128, 128, 128, 0, 0.0f, 30.0f, 0, 0, 0, -1, -1, 0, 0 },
    { 0, -1, CHAR1_SPRITE, 352.0f, 100.0f, 0.75f, 0.5f, 128, 128, 128, 0, 0.0f, 30.0f, 0, 0, 0, -1, -1, 0, 0 },
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, 0, 0 },
};
GS_Object_Type *InGameSprites[10];
int inGameTexNum[1];

/*
================
LoadInGameMenuTexture

Puts the texture files of the in-game menu on the list of files to load
================
*/
void LoadInGameMenuTexture()
{
    int i;

    for (i = 0; i < 1; i++)
    {
        LoadObjectTexture(inGameTexInfo[i].name, inGameTexInfo[i].type, LOW_MEM, VRAM4_MEM, (ASYNC_FLAGS) 0);
    }
}

/*
================
HideInGameSprite

Hides one of InGameSprites. It stays on the list
================
*/
void HideInGameSprite(int iSprIdx)
{
    GS_Object_Type *sobject_p;

    if (iSprIdx < g_iInGameSprites)
    {
        sobject_p = InGameSprites[iSprIdx];
        sobject_p->hidden_f = 1;
    }
}

/*
================
DeleteInGameSprites

Gives back the objects of all InGameSprites and drops their textures. As the list is always empty, this does nothing in the release
================
*/
void DeleteInGameSprites()
{
    for (int i = 0; i < g_iInGameSprites; i++)
    {
        DeleteSprite(InGameSprites[i]);

        g_pTextureManager->EvictTexture(InGameSprites[i]->nTex);
    }
}

/*
================
DeleteSprite

Hides a sprite and marks its object as free, so that it can be used again for another one
================
*/
void DeleteSprite(GS_Object_Type *sobject_p)
{
    sobject_p->hidden_f = 1;

    sobject_p->header.free = 1;
}
