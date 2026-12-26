// fe_charinfo.cpp -- the fighters in the menus: their names, who is still locked, and who is chosen
// The sprites of a menu with fighters (vers_spr_lst) begin with the frames of the two players, their signs "P1" and "P2", and the two large pictures.
// So `pad` is a player's frame, and `pad + 4` the large picture

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "sixty.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

const int NUM_CHAR_PLACES = 25;         // our name; the places of versusCharLst: the 24 fighters and the random choice

int g_LoadedCharModel[2] = { -1, -1 };  // the fighter whose model is loaded for each player, -1 for none
_UnLockDlg g_UnLockDlg = {
    0,
    320, 120, 498,                      // "Congratulations. You have unlocked:"
    320, 220, "",                       // the fighters
    320, 240, "",                       // the arena
    320, 260, "",                       // the costumes
    320, 280, 499,                      // "Please remember to save your game."
    DrawUnLockDlg, DoUnLockDlg
};
stCharInfo gsCharInfo[NUM_CHARACTERS] = {
    { 0, 0, 0, 219, 104, 0 },          // cyclops
    { 0, 0, 0, 239, 105, 1 },          // wolverine
    { 0, 0, 0, 222, 106, 2 },          // gambit
    { 0, 0, 0, 237, 107, 3 },          // storm
    { 0, 0, 0, 216, 108, 4 },          // beast
    { 0, 0, 0, 229, 109, 5 },          // phoenix
    { 0, 0, 0, 238, 110, 6 },          // toad
    { 0, 0, 0, 227, 111, 7 },          // mystique
    { 0, 0, 0, 234, 112, 8 },          // sabretooth
    { 0, 0, 0, 226, 113, 9 },          // magneto
    { 0, 0, 0, 228, 114, 10 },         // nightcrawler
    { 0, 0, 0, 233, 115, 11 },         // rogue
    { 0, 0, 0, 221, 116, 12 },         // forge
    { 0, 0, 0, 224, 117, 13 },         // juggernaut
    { 0, 0, 0, 230, 118, 14 },         // psylocke
    { 0, 0, 0, 223, 119, 15 },         // havok
    { 0, 0, 0, 225, 120, 16 },         // lady deathstrike
    { 0, 0, 0, 231, 121, 17 },         // psylocke b
    { 0, 0, 0, 217, 122, 18 },         // bishop
    { 0, 0, 0, 220, 123, 19 },         // dark phoenix
    { 0, 0, 0, 240, 124, 20 },         // sentinel a
    { 0, 0, 0, 241, 125, 21 },         // sentinel b
    { 0, 0, 0, 242, 126, 22 },         // bastion
    { 0, 0, 0, 218, 127, 23 },         // blob
    { 0, 0, 1, 243, 129, 0 }           // the random choice
};

// Whether the fighter at each place of versusCharLst is locked: 0 no, 1 yes, 2 yes, and nobody shall know yet who it is. The last place is
// the random choice. The second table has what they are at the start
int g_bCharLockInfo[NUM_CHAR_PLACES] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1,                            // sentinel a and b, bastion
    2, 2, 2, 2,                         // dark phoenix, psylocke, bishop and blob, the "secret characters"
    0
};
int g_InitCharLock[NUM_CHAR_PLACES] = {  // our name
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1,
    2, 2, 2, 2,
    0
};

// Whether the second, third and fourth costumes are locked, and their entries in g_Assets, by the number of the fighter. The second ones are all won
// together
int g_bSecondSkinLock = true;           // our name
int g_bThirdSkinLock[NUM_CHARACTERS] = {    // our name
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};
int g_SecondSkinAsset[24] = {           // our name
    56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79
};
int g_ThirdSkinAsset[24] = {            // our name
    80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103
};
int g_bSkinLockInfo[NUM_CHARACTERS] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};
int g_SkinAsset[24] = {                 // our name
    104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127
};
int charOutfit[2] = { 0 };              // which clothes each player has chosen: InitCharInfo clears it, and nothing reads it
stCharInfo g_sCurrSelCharInfo[2] = {    // the entry of gsCharInfo that each player has chosen
    { 0, 0, 1, 0, 104, 0 },
    { 0, 0, 1, 0, 104, 0 }
};

// The order of the fighters on the screens where they are chosen
stCharInfoLst versusCharLst[NUM_CHAR_PLACES] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 }, { 4, 0 }, { 5, 0 }, { 6, 0 }, { 7, 0 }, { 8, 0 },
    { 9, 0 }, { 10, 0 }, { 11, 0 }, { 12, 0 }, { 13, 0 }, { 17, 0 }, { 15, 0 }, { 16, 0 }, { 20, 0 },
    { 21, 0 }, { 22, 0 }, { 19, 0 }, { 14, 0 }, { 18, 0 }, { 23, 0 }, { -1, 0 }
};

// The same order once more, with 24 for the random choice
int g_CharListIds[NUM_CHAR_PLACES] = {   // our name
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 17, 15, 16, 20, 21, 22, 19, 14, 18, 23, 24
};

// What a fighter goes back to whom the loaded game doesn't have
int g_CharLockAgain[NUM_CHAR_PLACES] = { // our name
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 1,
    2, 2, 2, 2,
    0
};
int g_VersusCharCount = 25;
int g_SelectFrameTex[2] = { 42, 44 };   // our name; the texture of each player's frame around a small picture
int g_RandomFrameTex[2] = { 43, 45 };   // our name; and around the wider one of the random choice

/*
================
check_unlock_character

Unlocks the fighters that params2 has as won, and adds the names of the new ones to the message of the dialog. Those that it doesn't have are locked
again: another game may have been loaded. Returns true when there was a new one
================
*/
bool check_unlock_character()
{
    int total_unlocked = 0;     // counted and never read
    int i;
    char *pStr;
    bool bUnlock = false;

    // One bit for each fighter. Those with the numbers 20, 21 and 22, sentinel a and b and bastion, have other large pictures while they are locked;
    // nobody has 24 in this release
    for (i = 0; i < 32; i++)
    {
        if ((params2.unlockedChar >> i) & 1)
        {
            int char_sel = 0;           // our name

            for (int j = 0; j < NUM_CHAR_PLACES; j++)
            {
                if (g_CharListIds[j] == i)
                {
                    char_sel = j;
                    break;
                }
            }

            if (g_bCharLockInfo[char_sel])
            {
                total_unlocked++;
                g_bCharLockInfo[char_sel] = 0;

                g_UnLockDlg.iDrawDlg_f = 1;

                pStr = fe_text[gsCharInfo[i].c_name];

                func_001E5520(char_sel);

                if (gsCharInfo[i].model_id == 20)
                {
                    gsCharInfo[i].tim_idx = 235;
                }

                if (gsCharInfo[i].model_id == 21)
                {
                    gsCharInfo[i].tim_idx = 236;
                }

                if (gsCharInfo[i].model_id == 22)
                {
                    gsCharInfo[i].tim_idx = 215;
                }

                if (gsCharInfo[i].model_id == 24)
                {
                    gsCharInfo[i].tim_idx = 232;
                }

                if (strlen(g_UnLockDlg.unLockCharMsgBuf))
                {
                    strcat(g_UnLockDlg.unLockCharMsgBuf, pStr);
                }
                else
                {
                    strcpy(g_UnLockDlg.unLockCharMsgBuf, pStr);
                }

                strcat(g_UnLockDlg.unLockCharMsgBuf, "\n");

                bUnlock = true;
            }
        }
        else
        {
            int char_sel = 0;           // our name

            for (int j = 0; j < NUM_CHAR_PLACES; j++)
            {
                if (g_CharListIds[j] == i)
                {
                    char_sel = j;
                    break;
                }
            }

            g_bCharLockInfo[char_sel] = g_CharLockAgain[char_sel];

            if (g_bCharLockInfo[char_sel] == 1 || g_bCharLockInfo[char_sel] == 2)
            {
                func_001E53B0(char_sel);

                if (gsCharInfo[i].model_id == 20)
                {
                    gsCharInfo[i].tim_idx = 240;
                }

                if (gsCharInfo[i].model_id == 21)
                {
                    gsCharInfo[i].tim_idx = 241;
                }

                if (gsCharInfo[i].model_id == 22)
                {
                    gsCharInfo[i].tim_idx = 242;
                }

                if (gsCharInfo[i].model_id == 24)
                {
                    gsCharInfo[i].tim_idx = 244;
                }
            }
        }
    }

    return bUnlock;
}

/*
================
check_unlockskin

The same for the costumes: unlocks those that params2 has as won, their entries in g_Assets as well, and writes into the dialog how many fighters
have a new one. Returns whether there was one
================
*/
bool check_unlockskin()
{
    char text[128];             // our name
    bool bUnlock = false;
    int count = 0;              // our name; the fighters with a new costume

    // The second costumes, of all fighters at once
    if (params2.unknown_98 & 1)
    {
        if (g_bSecondSkinLock)
        {
            int total;          // our name

            g_bSecondSkinLock = false;

            g_UnLockDlg.iDrawDlg_f = 1;

            if (strlen(g_UnLockDlg.unLockSkinMsgBuf))
            {
                strcat(g_UnLockDlg.unLockSkinMsgBuf, fe_text[501]);     // "a second set of costumes for 24 characters"
            }
            else
            {
                strcpy(g_UnLockDlg.unLockSkinMsgBuf, fe_text[501]);
            }

            strcat(g_UnLockDlg.unLockSkinMsgBuf, "\n");

            bUnlock = true;

            total = 24;

            for (int i = 0; i < total; i++)
            {
                int asset = g_SecondSkinAsset[i];       // our name

                func_001CFE60(asset);
            }
        }
    }

    // The third ones, one bit for each fighter
    if (params2.unknown_9C)
    {
        int total;              // our name

        count = 0;
        total = 24;

        for (int i = 0; i < total; i++)
        {
            if (g_bThirdSkinLock[i] && ((params2.unknown_9C >> i) & 1))
            {
                int asset;      // our name

                g_bThirdSkinLock[i] = false;
                count++;
                bUnlock = true;

                asset = g_ThirdSkinAsset[i];

                func_001CFE60(asset);
            }
        }

        if (bUnlock)
        {
            char *pStr;

            g_UnLockDlg.iDrawDlg_f = 1;

            pStr = fe_text[505];      // "characters"

            if (count == 1)
            {
                pStr = fe_text[504];        // "character"
            }

            sprintf(text, "%s %d %s", fe_text[502], count, pStr);

            if (strlen(g_UnLockDlg.unLockSkinMsgBuf))
            {
                strcat(g_UnLockDlg.unLockSkinMsgBuf, text);
            }
            else
            {
                strcpy(g_UnLockDlg.unLockSkinMsgBuf, text);
            }

            strcat(g_UnLockDlg.unLockSkinMsgBuf, "\n");
        }
    }

    // And the fourth ones
    if (params2.unlockedSkin)
    {
        int total;              // our name

        count = 0;
        total = 24;

        for (int i = 0; i < total; i++)
        {
            if (g_bSkinLockInfo[i] && ((params2.unlockedSkin >> i) & 1))
            {
                int asset;      // our name

                g_bSkinLockInfo[i] = false;
                count++;
                bUnlock = true;

                asset = g_SkinAsset[i];

                func_001CFE60(asset);
            }
        }

        if (bUnlock)
        {
            char *pStr;

            g_UnLockDlg.iDrawDlg_f = 1;

            pStr = fe_text[505];      // "characters"

            if (count == 1)
            {
                pStr = fe_text[504];        // "character"
            }

            sprintf(text, "%s %d %s", fe_text[503], count, pStr);

            if (strlen(g_UnLockDlg.unLockSkinMsgBuf))
            {
                strcat(g_UnLockDlg.unLockSkinMsgBuf, text);
            }
            else
            {
                strcpy(g_UnLockDlg.unLockSkinMsgBuf, text);
            }

            strcat(g_UnLockDlg.unLockSkinMsgBuf, "\n");
        }
    }

    return bUnlock;
}

/*
================
func_001D11D8

Locks the fighters again that are locked at the start, with their large pictures and their entries in g_Assets
================
*/
void func_001D11D8()
{
    int total = 25;     // our name

    // BUG: i is a place of versusCharLst for g_bCharLockInfo and the number of a fighter for gsCharInfo
    for (int i = 0; i < total; i++)
    {
        g_bCharLockInfo[i] = g_InitCharLock[i];

        if (g_bCharLockInfo[i])
        {
            func_001E53B0(i);
        }

        if (gsCharInfo[i].model_id == 20)
        {
            gsCharInfo[i].tim_idx = 240;
            func_001CFE08(47);      // "sentinel a"
        }

        if (gsCharInfo[i].model_id == 21)
        {
            gsCharInfo[i].tim_idx = 241;
            func_001CFE08(48);      // "sentinel b"
        }

        if (gsCharInfo[i].model_id == 22)
        {
            gsCharInfo[i].tim_idx = 242;
            func_001CFE08(49);      // "bastion"
        }

        if (gsCharInfo[i].model_id == 24)
        {
            gsCharInfo[i].tim_idx = 244;
        }

        func_001CFE08(50);          // "secret character 1" to 4
        func_001CFE08(51);
        func_001CFE08(52);
        func_001CFE08(53);
    }
}

/*
================
func_001D1420

Locks all costumes but the first ones again, with their entries in g_Assets
================
*/
void func_001D1420()
{
    int total;          // our name

    g_bSecondSkinLock = true;

    total = 24;

    for (int i = 0; i < total; i++)
    {
        int asset = g_SecondSkinAsset[i];       // our name

        func_001CFE08(asset);
    }

    for (int j = 0; j < total; j++)
    {
        int asset;      // our name

        g_bThirdSkinLock[j] = true;

        asset = g_ThirdSkinAsset[j];

        func_001CFE08(asset);
    }

    for (int k = 0; k < total; k++)
    {
        int asset;      // our name

        g_bSkinLockInfo[k] = true;

        asset = g_SkinAsset[k];

        func_001CFE08(asset);
    }
}

/*
================
func_001D15C0

Are the second costumes still locked?
================
*/
int func_001D15C0()
{
    return g_bSecondSkinLock;
}

/*
================
func_001D15F8

Is the third costume of the fighter at this place of versusCharLst still locked?
================
*/
int func_001D15F8(int char_sel)
{
    int char_id = g_CharListIds[char_sel];      // our name

    return g_bThirdSkinLock[char_id];
}

/*
================
IsSkinUnlocked

The other way round than its name says: is the fourth costume of the fighter at this place of versusCharLst still locked?
================
*/
int IsSkinUnlocked(int char_sel)
{
    int char_id = g_CharListIds[char_sel];      // our name

    return g_bSkinLockInfo[char_id];
}

/*
================
feIsCharLocked

Is the fighter at this place of versusCharLst still locked? 2 when it isn't shown who it is
================
*/
int feIsCharLocked(int char_sel)
{
    if (char_sel == 25)
    {
        char_sel = 24;
    }

    return g_bCharLockInfo[char_sel];
}

/*
================
InitLoadedCharModel
================
*/
void InitLoadedCharModel()
{
    for (int i = 0; i < 2; i++)
    {
        g_LoadedCharModel[i] = -1;
    }
}

/*
================
SetLoadedCharModel
================
*/
void SetLoadedCharModel(int iPlayer, int iModelId)
{
    g_LoadedCharModel[iPlayer] = iModelId;
}

/*
================
feSetupCharInfo

Notes the fighter at this place of the list as the choice of a player. The random choice, -1 in the list, has the last entry of gsCharInfo
================
*/
void feSetupCharInfo(stCharInfoLst *charinfo_list, int char_sel, int pad)
{
    int charInfoId;
    stCharInfo temp;
    int size = 24;

    charInfoId = charinfo_list[char_sel].char_idx;

    if (charInfoId == -1)
    {
        charInfoId = 24;
    }

    temp = gsCharInfo[charInfoId];

    memcpy(&g_sCurrSelCharInfo[pad], &temp, size);
}

/*
================
feGetCurrSelCharId

Returns the number of the fighter that the player's cursor stands on. For the random choice it takes one of those that aren't locked
================
*/
int feGetCurrSelCharId(S_Menu *pmm, int pad)
{
    int idx = pmm->char_sel[pad];
    int char_id = pmm->psCharInfo[idx].char_idx;        // our name

    if (char_id == -1)
    {
        do
        {
            idx = rand_pete() % 24;
        }
        while (feIsCharLocked(idx));
    }

    char_id = pmm->psCharInfo[idx].char_idx;

    return char_id;
}

/*
================
feGetCurrSelCharName

Returns the name of the player's fighter as a number for fe_text
================
*/
int feGetCurrSelCharName(int pad)
{
    return g_sCurrSelCharInfo[pad].c_name;
}

/*
================
MoveCharSelectFrame

Shows the player's frame around the picture of the fighter that the cursor stands on. The pictures stand in two rows of twelve, and below them the
random choice
================
*/
void MoveCharSelectFrame(S_Menu *pmm, int pad)
{
    GS_Object_Type *object_p;
    int GSObjId;
    int tex_id;         // our name
    int sel;
    int row;
    int col;

    if (!pmm->pMenuSprLst)
    {
        return;
    }

    GSObjId = pmm->pMenuSprLst[pad].gs_object_id;

    object_p = feSprites[GSObjId];

    tex_id = g_SelectFrameTex[pad];

    object_p->nTex = textureNum[tex_id];

    object_p->hidden_f = 0;

    sel = pmm->char_sel[pad];

    row = sel / 12;
    col = sel % 12;

    object_p->x_scn = col * g_SelectFrame_dx + g_SelectFrame_x;

    object_p->y_scn = row * g_SelectFrame_dy + g_SelectFrame_y;

    if (row == 2)
    {
        tex_id = g_RandomFrameTex[pad];

        object_p->nTex = textureNum[tex_id];

        object_p->x_scn = g_SelectFrame_dx * 5 + g_SelectFrame_x - 12;
        object_p->y_scn += 2.0f;
    }
}

/*
================
HideCharSelectFrame

Hides the player's frame. A sprite that waits before it appears (move_info_id 12) will wait again
================
*/
void HideCharSelectFrame(S_Menu *pmm, int pad)
{
    GS_Object_Type *object_p;
    int GSObjId;

    if (!pmm->pMenuSprLst)
    {
        return;
    }

    GSObjId = pmm->pMenuSprLst[pad].gs_object_id;

    object_p = feSprites[GSObjId];

    object_p->hidden_f = 1;

    if (pmm->pMenuSprLst[pad].move_info_id == 12)
    {
        object_p->animation_info.frame = 0;
    }
}

/*
================
func_001D1D18

Hides the large picture of the player's fighter, and lets it wait again
================
*/
void func_001D1D18(S_Menu *pmm, int pad)
{
    GS_Object_Type *object_p;       // our name
    int GSObjId;                    // our name

    GSObjId = pmm->pMenuSprLst[pad + 4].gs_object_id;

    object_p = feSprites[GSObjId];

    object_p->hidden_f = 1;

    if (pmm->pMenuSprLst[pad + 4].move_info_id == 12)
    {
        object_p->animation_info.frame = 0;
    }
}

/*
================
UnHideBigChar

Shows the large picture of the player's fighter
================
*/
void UnHideBigChar(S_Menu *pmm, int pad)
{
    GS_Object_Type *object_p;
    int GSObjId = pmm->pMenuSprLst[pad + 4].gs_object_id;

    object_p = feSprites[GSObjId];

    object_p->hidden_f = 0;
}

/*
================
MoveArenaSelectFrame

Shows the frame around the picture of the chosen arena. The pictures stand in two rows of ten, the second one with nine of them 21 pixels further
to the right, and below them the random choice
================
*/
void MoveArenaSelectFrame(S_Menu *pmm, int pad)
{
    GS_Object_Type *object_p;
    int GSObjId = pmm->pMenuSprLst[pad].gs_object_id;
    int tex_id;         // our name
    int sel;
    int row;
    int col;

    object_p = feSprites[GSObjId];

    object_p->hidden_f = 0;

    tex_id = g_SelectFrameTex[pad];

    object_p->nTex = textureNum[tex_id];

    sel = pmm->sel;

    row = sel / 10;
    col = sel % 10;

    object_p->x_scn = col * g_ArenaSelFrame_dx + g_ArenaSelFrame_x;

    object_p->y_scn = row * g_ArenaSelFrame_dy + g_ArenaSelFrame_y;

    if (sel == 19)
    {
        tex_id = g_RandomFrameTex[pad];

        object_p->nTex = textureNum[tex_id];

        object_p->x_scn = g_ArenaSelFrame_dx * 4 + g_ArenaSelFrame_x - 8;
        object_p->y_scn = g_ArenaSelFrame_dy * 2 + g_ArenaSelFrame_y + 2;
    }
    else if (row)
    {
        object_p->x_scn += 21.0f;
    }
}

/*
================
HideArenaSelectFrame
================
*/
void HideArenaSelectFrame(S_Menu *pmm, int pad)
{
    GS_Object_Type *object_p;
    int GSObjId = pmm->pMenuSprLst[pad].gs_object_id;

    object_p = feSprites[GSObjId];

    object_p->hidden_f = 1;
}

/*
================
ResetDefaultCharSels

Puts each player's cursor on the fighter whose model is loaded, if there is one
================
*/
void ResetDefaultCharSels(S_Menu *pmm)
{
    int iCharType;
    int i;
    int j;

    if (pmm->char_count == 0)
    {
        return;
    }

    for (i = 0; i < 2; i++)
    {
        iCharType = g_LoadedCharModel[i];

        if (iCharType < 0)
        {
            continue;
        }

        for (j = 0; pmm->char_count > j; j++)
        {
            if (iCharType == pmm->psCharInfo[j].char_idx)
            {
                pmm->char_sel[i] = j;
                break;
            }
        }
    }
}
