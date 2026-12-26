// fe_charinfo.cpp -- the fighters in the menus: their names, who is still locked, and who is chosen
// The sprites of a menu with fighters (vers_spr_lst) begin with the frames of the two players, their signs "P1" and "P2", and the two large pictures.
// So `pad` is a player's frame, and `pad + 4` the large picture

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int g_LoadedCharModel[2] = { -1, -1 };  // the fighter whose model is loaded for each player, -1 for none
_UnLockDlg g_UnLockDlg = {
    0,
    320, 200, 336,                      // "Congratulations! You have unlocked:"
    320, 220, "",                       // the fighters
    320, 240, "",                       // the arena or the outfit
    320, 260, 337,                      // "Please remember to save your game."
    DrawUnLockDlg, DoUnLockDlg
};
stCharInfo gsCharInfo[NUM_CHARACTERS] = {
    { 0, 0, 0, 201, 128, 0 },          // cyclops
    { 0, 0, 0, 202, 129, 1 },          // wolverine
    { 0, 0, 0, 203, 130, 2 },          // gambit
    { 0, 0, 0, 204, 131, 3 },          // storm
    { 0, 0, 0, 205, 132, 4 },          // beast
    { 0, 0, 0, 206, 133, 5 },          // phoenix
    { 0, 0, 0, 207, 134, 6 },          // toad
    { 0, 0, 0, 208, 135, 7 },          // mystique
    { 0, 0, 0, 209, 136, 8 },          // sabretooth
    { 0, 0, 0, 210, 137, 9 },          // magneto
    { 0, 0, 0, 211, 138, 10 },         // nightcrawler
    { 0, 0, 0, 212, 139, 11 },         // rogue
    { 0, 0, 0, 213, 140, 12 },         // forge
    { 0, 0, 0, 214, 141, 13 },         // juggernaut
    { 0, 0, 0, 215, 142, 14 },         // psylocke
    { 0, 0, 0, 216, 143, 15 },         // havok
    { 0, 0, 0, 217, 144, 16 },         // lady deathstrike
    { 0, 0, 0, 218, 145, 17 },         // psylocke b
    { 0, 0, 0, 219, 146, 18 },         // bishop
    { 0, 0, 0, 221, 147, 19 },         // dark phoenix
    { 0, 0, 0, 220, 148, 20 },         // sentinel a
    { 0, 0, 0, 222, 149, 21 },         // sentinel b
    { 0, 0, 0, 224, 150, 22 },         // bastion
    { 0, 0, 0, 223, 151, 23 },         // blob
    { 0, 0, 0, 225, 152, 24 }          // pyro
};
bool g_bCharLockInfo[NUM_CHARACTERS] = {
    false,                  // cyclops
    false,                  // wolverine
    true,                   // gambit
    true,                   // storm
    false,                  // beast
    false,                  // phoenix
    false,                  // toad
    true,                   // mystique
    true,                   // sabretooth
    true,                   // magneto
    true,                   // nightcrawler
    true,                   // rogue
    true,                   // forge
    true,                   // juggernaut
    true,                   // psylocke
    false,                  // havok
    true,                   // lady deathstrike
    true,                   // psylocke b
    true,                   // bishop
    true,                   // dark phoenix
    true,                   // sentinel a
    true,                   // sentinel b
    true,                   // bastion
    true,                   // blob
    true                    // pyro
};
bool g_bSkinLockInfo[3] = { true, true, true };     // goes by the bit of params2.unlockedSkin: 2 is "third tb skin"
int charOutfit[2] = { 0 };              // which clothes each player has chosen
stCharInfo g_sCurrSelCharInfo[2] = {    // the entry of gsCharInfo that each player has chosen
    { 0, 0, 1, 0, 128, 0 },
    { 0, 0, 1, 0, 128, 0 }
};

// The order of the fighters on the screens where they are chosen. Only versusCharLst is used, by all of them
stCharInfoLst arcadeCharLst[NUM_CHARACTERS] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 }, { 4, 0 }, { 5, 0 }, { 6, 0 }, { 7, 0 }, { 8, 0 },
    { 9, 0 }, { 10, 0 }, { 11, 0 }, { 12, 0 }, { 13, 0 }, { 14, 0 }, { 15, 0 }, { 16, 0 }, { 17, 0 },
    { 18, 0 }, { 19, 0 }, { 20, 0 }, { 21, 0 }, { 22, 0 }, { 23, 0 }, { 24, 0 }
};
stCharInfoLst versusCharLst[NUM_CHARACTERS] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 }, { 4, 0 }, { 5, 0 }, { 6, 0 }, { 7, 0 }, { 8, 0 },
    { 9, 0 }, { 10, 0 }, { 11, 0 }, { 12, 0 }, { 13, 0 }, { 14, 0 }, { 15, 0 }, { 16, 0 }, { 17, 0 },
    { 18, 0 }, { 20, 0 }, { 19, 0 }, { 21, 0 }, { 23, 0 }, { 22, 0 }, { 24, 0 }
};
stCharInfoLst survivalCharLst[NUM_CHARACTERS] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 }, { 4, 0 }, { 5, 0 }, { 6, 0 }, { 7, 0 }, { 8, 0 },
    { 9, 0 }, { 10, 0 }, { 11, 0 }, { 12, 0 }, { 13, 0 }, { 14, 0 }, { 15, 0 }, { 16, 0 }, { 17, 0 },
    { 18, 0 }, { 19, 0 }, { 20, 0 }, { 21, 0 }, { 22, 0 }, { 23, 0 }, { 24, 0 }
};
stCharInfoLst academyCharLst[NUM_CHARACTERS] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 }, { 4, 0 }, { 5, 0 }, { 6, 0 }, { 7, 0 }, { 8, 0 },
    { 9, 0 }, { 10, 0 }, { 11, 0 }, { 12, 0 }, { 13, 0 }, { 14, 0 }, { 15, 0 }, { 16, 0 }, { 17, 0 },
    { 18, 0 }, { 19, 0 }, { 20, 0 }, { 21, 0 }, { 22, 0 }, { 23, 0 }, { 24, 0 }
};

/*
================
check_unlock_character

Unlocks the fighters that the game has given since the last call, and adds their names to the message of the dialog. Returns true when there was
one
================
*/
bool check_unlock_character()
{
    static int total_unlocked = 0;
    int i;
    char *pStr;
    bool bUnlock = false;

    // One bit for each fighter, in the order of g_bCharLockInfo
    for (i = 0; i < 32; i++)
    {
        if ((params2.unlockedChar >> i) & 1)
        {
            if (g_bCharLockInfo[i])
            {
                total_unlocked++;
                g_bCharLockInfo[i] = false;

                g_UnLockDlg.iDrawDlg_f = 1;

                pStr = fe_text[gsCharInfo[i].c_name];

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
    }

    printf(" Total unlocked character = %d\n", total_unlocked);

    return bUnlock;
}

/*
================
check_unlockskin

The same for the two sets of clothes that can be won, one of them for each call. Returns true when one was unlocked
================
*/
bool check_unlockskin()
{
    char *pStr;

    if (params2.unlockedSkin & 2)
    {
        if (g_bSkinLockInfo[2])
        {
            int i;

            g_bSkinLockInfo[2] = false;

            g_UnLockDlg.iDrawDlg_f = 1;

            i = 339;    // "third tb skin"

            pStr = fe_text[i];

            strcpy(g_UnLockDlg.unLockMapMsgBuf, pStr);

            return true;
        }
    }

    if (params2.unlockedSkin & 4)
    {
        // BUG: g_bSkinLockInfo has three entries. The fifth is charOutfit[0], the clothes of the first player
        if (g_bSkinLockInfo[4])
        {
            int i;

            g_bSkinLockInfo[4] = false;

            g_UnLockDlg.iDrawDlg_f = 1;

            i = 340;    // "paradox skin"

            pStr = fe_text[i];

            strcpy(g_UnLockDlg.unLockMapMsgBuf, pStr);

            return true;
        }
    }

    return false;
}

/*
================
IsSkinUnlocked

Takes the bit of params2.unlockedSkin, not a number of clothes
================
*/
bool IsSkinUnlocked(int flag)
{
    // BUG: 4, the bit of the "paradox skin", looks at the first entry, which nothing ever unlocks
    return !g_bSkinLockInfo[flag & 3];
}

int g_VersusCharCount = 25;

/*
================
feIsCharLocked

Is the fighter at this place of the list still locked?
================
*/
int feIsCharLocked(stCharInfoLst *charinfo_list, int char_sel)
{
    int char_id = charinfo_list[char_sel].char_idx;

    return g_bCharLockInfo[char_id];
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

Notes the fighter at this place of the list as the choice of a player
================
*/
void feSetupCharInfo(stCharInfoLst *charinfo_list, int char_sel, int pad)
{
    int charInfoId;
    stCharInfo temp;
    int size = 24;

    charInfoId = charinfo_list[char_sel].char_idx;
    temp = gsCharInfo[charInfoId];

    memcpy(&g_sCurrSelCharInfo[pad], &temp, size);
}

/*
================
LoadNewCharModel

Does nothing
================
*/
void LoadNewCharModel(int pad)
{
}

/*
================
feGetCurrSelCharId

Returns the number of the fighter that the player's cursor stands on
================
*/
int feGetCurrSelCharId(S_Menu *pmm, int pad)
{
    int idx = pmm->char_sel[pad];

    return pmm->psCharInfo[idx].char_idx;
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

Shows the player's frame around the picture of the fighter that the cursor stands on. The pictures stand in rows of twelve
================
*/
void MoveCharSelectFrame(S_Menu *pmm, int pad)
{
    GS_Object_Type *object_p;
    int GSObjId;
    int sel;
    int row;
    int col;

    if (!pmm->pMenuSprLst)
    {
        return;
    }

    GSObjId = pmm->pMenuSprLst[pad].gs_object_id;

    object_p = feSprites[GSObjId];

    object_p->hidden_f = 0;

    sel = pmm->char_sel[pad];

    row = sel / 12;
    col = sel % 12;

    object_p->x_scn = col * g_SelectFrame_dx + g_SelectFrame_x;

    object_p->y_scn = row * g_SelectFrame_dy + g_SelectFrame_y;
}

/*
================
HideCharSelectFrame

Hides the player's frame and the large picture of the fighter. A sprite that waits before it appears (move_info_id 12) will wait again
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

Shows the frame around the picture of the chosen arena. The pictures stand in rows of ten, the second row 21 pixels further to the right
================
*/
void MoveArenaSelectFrame(S_Menu *pmm, int pad)
{
    GS_Object_Type *object_p;
    int GSObjId = pmm->pMenuSprLst[pad].gs_object_id;
    int sel;
    int row;
    int col;

    object_p = feSprites[GSObjId];

    object_p->hidden_f = 0;

    sel = pmm->sel;

    row = sel / 10;
    col = sel % 10;

    object_p->x_scn = col * g_ArenaSelFrame_dx + g_ArenaSelFrame_x;

    object_p->y_scn = row * g_ArenaSelFrame_dy + g_ArenaSelFrame_y;

    if (row)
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
