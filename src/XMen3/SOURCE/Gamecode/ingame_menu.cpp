// ingame_menu.cpp -- the menus of a match: pause, practice, continue, rematch, choice of a character. Nothing calls InGame_Menu in the release, whose
// menus are in story.cpp; what is still used are the checks for the pause and the controllers, and the arcade mode's functions at the end

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "header_inline.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

// For the first four lines of g_sPractice2Menu: where the values of each begin in the list, and the list, as numbers of InGame_Text
struct { int iaPracInfoTextOffset[6]; int iaPracInfoTextIdx[16]; } g_sPracOptionsTextIdx = {
    { 0, 2, 5, 8 },
    {
        71, 70,                                 // full supers: off, on
        72, 73, 74,                             // action: stand, crouch, jump
        71, 70, 75,                             // block: off, on, auto
        77, 78, 79, 80,                         // display: all, text only, super_only, none
        75, 75, 75
    }
};
S_InGame_MenuInfo g_sInGameMenuInfo = { 0 };

// The menus. The fields are
//     menuRect, cx, cy, caption, stn, static_text, x0, y0, dx, dy, count, sel,
//     menutext, menu_act, confirm, back, menu_id, help_info_id, pMenuSprLst, pfnDrawMenu, pFunc
// caption, menutext and help_info_id are numbers of InGame_Text; menu_act and back are places in p_InGameMenuTbl

// PAUSED: resume, move list, controller config, exit, quit
S_InGame_Menu g_sPauseMenu = {
    { 0, 0, 160, 200 }, 320, 90, 1, 0, { { 120, 50, 0 } }, 320, 120, 0, 24, 5, 0,
    { 7, 8, 9, 10, 11 }, { 1, 8, 9, 11, 12 }, 0, 0, 0, 17, NULL, NULL, General_InGame_Func
};

// The same with a choice of the character
S_InGame_Menu g_sPause2Menu = {
    { 0, 0, 160, 200 }, 320, 90, 1, 0, { { 120, 50, 0 } }, 320, 120, 0, 24, 6, 0,
    { 7, 8, 9, 6, 10, 11 }, { 1, 8, 9, 22, 11, 12 }, 0, 0, 0, 17, NULL, NULL, General_InGame_Func
};

// PRACTICE: full supers, action, block, display, resume, exit practice
S_InGame_Menu g_sPractice2Menu = {
    { 0, 0, 160, 200 }, 320, 90, 65, 0, { { 120, 50, 0 } }, 320, 120, 0, 24, 6, 0,
    { 66, 67, 68, 69, 7, 76 }, { 17, 18, 19, 20, 1, 11 }, 0, 0, 0, 17, NULL, Draw_Prac2Menu, Practice2_InGame_Func
};

// CONFIRM: no, yes
S_InGame_Menu g_sConfirmMenu = {
    { 0, 0, 160, 200 }, 320, 120, 4, 0, { { 120, 50, 0 } }, 320, 150, 0, 24, 2, 0,
    { 13, 12 }, { 14, 13 }, 0, 14, 0, 17, NULL, NULL, Exit_Confirm_Func
};

// MOVE LIST
S_InGame_Menu g_sMoveLstMenu = {
    { 0, 0, 160, 200 }, 320, 100, 3, 0, { { 105, 120, 0 } }, 320, 150, 0, 24, 5, 0,
    { 3 }, { 3 }, 0, 3, 0, 19, NULL, Draw_InGame_MoveLst, MoveLst_InGame_Func
};

// CONTROLLER CONFIG: current set, edit, vibration
S_InGame_Menu g_sCcfgMenu = {
    { 0, 0, 160, 200 }, 320, 40, 20, 0, { { 105, 120, 0 } }, 40, 280, 0, 20, 3, 0,
    { 21, 22, 23 }, { 3 }, 0, 3, 0, 17, inGame_Ccfg_Spr_Lst, Draw_InGame_CcfgMenu, Ccfg_InGame_Func
};

// GAME TEST: player win, player draw, player loss
S_InGame_Menu g_sTestingMenu = {
    { 0, 0, 160, 200 }, 320, 120, 24, 0, { { 105, 120, 0 } }, 320, 150, 0, 20, 3, 0,
    { 26, 27, 28 }, { 16, 16, 16 }, 0, 3, 0, 18, NULL, NULL, General_InGame_Func
};

// CONTINUE: retry, exit
S_InGame_Menu g_sContinueMenu = {
    { 0, 0, 160, 200 }, 320, 120, 2, 0, { { 105, 120, 0 } }, 320, 150, 0, 24, 2, 0,
    { 15, 10 }, { 10, 11 }, 0, 0, 0, 18, NULL, NULL, General_InGame_Func
};

// GAME OVER: rematch, exit
S_InGame_Menu g_sRematchMenu = {
    { 0, 0, 160, 200 }, 320, 120, 5, 0, { { 105, 120, 0 } }, 320, 150, 0, 24, 2, 0,
    { 16, 10 }, { 6, 11 }, 0, 0, 0, 18, NULL, NULL, General_InGame_Func
};

// choice character: Init_Story_Char_menu enters the characters of the story's map
S_InGame_Menu g_sStoryCharMenu = {
    { 0, 0, 160, 200 }, 320, 120, 6, 0, { { 105, 120, 0 } }, 320, 150, 0, 24, 2, 0,
    { 142, 10 }, { 0, 11 }, 0, 0, 0, 18, NULL, NULL, Story_Char_Choice_Func
};

// choice character: Draw_Vers_Char_Menu prints the names
S_InGame_Menu g_sVersCharMenu = {
    { 0, 0, 160, 200 }, 320, 120, 6, 0, { { 105, 120, 0 } }, 320, 150, 0, 24, 1, 0,
    { 142 }, { 0 }, 0, 14, 0, 18, NULL, Draw_Vers_Char_Menu, Vers_Char_Choice_Func
};

// The menus that InGame_Menu can begin with
S_InGame_Menu *p_RootMenuTbl[7] = {
    NULL, &g_sPauseMenu, &g_sPause2Menu, &g_sContinueMenu, &g_sRematchMenu, &g_sPractice2Menu, &g_sStoryCharMenu
};
// The actions of doMenuAction and the menu that each leads to
S_InGame_Menu *p_InGameMenuTbl[23] = {
    NULL,
    NULL,                                       // 1: resume
    NULL,
    &g_sPauseMenu,
    &g_sPause2Menu,
    &g_sContinueMenu,
    NULL,                                       // 6: rematch
    &g_sConfirmMenu,
    &g_sMoveLstMenu,
    &g_sCcfgMenu,
    NULL,                                       // 10: retry
    &g_sConfirmMenu,                            // 11: exit
    &g_sConfirmMenu,                            // 12: quit
    NULL,                                       // 13: exit or quit, confirmed
    NULL,                                       // 14: back; InGame_Menu enters the menu that it began with
    &g_sTestingMenu,
    NULL,                                       // 16: the match ends with the chosen result
    NULL,                                       // 17 to 20: an option of the practice menu
    NULL,
    NULL,
    NULL,
    NULL,                                       // 21: a character of the story
    &g_sVersCharMenu
};
int g_iaPracInfoIndex[6];                      // the chosen value of each option of g_sPractice2Menu
int g_iaPracInfoMaxOptions[6];                 // how many it has
S_InGame_Menu *p_sCurrMenu;
S_InGame_Menu *p_sPrevMenu;

/*
================
Check_Pause

Returns 1 when a human player holds the start button, and keeps that player's pad for the menu. In practice the
pad of the computer's fighter counts, too
================
*/
int Check_Pause()
{
    int i;
    G_Object_Type *object_p;

    if (G_Flags2.show_animations)
    {
        return 0;
    }

    object_p = &G_Objects[1];

    for (i = 0; i < 2; i++, object_p++)
    {
        if (object_p->human_f)
        {
            if (joypad_data.pad[i].raw & SCE_PADstart)
            {
                if (params2.param_player_info[i].computer_f && params2.game_mode != GAME_MODE_PRACTICE)
                {
                    return 0;
                }

                g_sInGameMenuInfo.iActivePad = control_list[i];

                return 1;
            }
        }
    }

    return 0;
}

/*
================
Check_Controller

Returns 0 when both controllers are connected, 1 or 2 for the one that is missing, and 3 when both are
================
*/
int Check_Controller()
{
    bool bPadRemoved[2];
    int padnum = 0;
    PAD_GENERAL_DATA *general_ptr;
    int i;

    general_ptr = &joypad_data.general;

    for (i = 0; i < 2; i++)
    {
        bPadRemoved[i] = false;

        if (((general_ptr->connected >> i) & 1) == 0)
        {
            bPadRemoved[i] = true;
            padnum++;
        }
    }

    if (padnum == 0)
    {
        return 0;
    }
    else
    {
        if (padnum == 2)
        {
            return 3;
        }
        else
        {
            if (bPadRemoved[0])
            {
                return 1;
            }
            else
            {
                return 2;
            }
        }
    }
}

/*
================
InGame_Menu

Shows one of p_RootMenuTbl, and the menus it leads to, until the player leaves. The match stands still meanwhile, and its sounds stop.
g_sInGameMenuInfo.iInGameSelect then has the chosen action. Always returns 0
================
*/
int InGame_Menu(int Menu_Id)
{
    if (Menu_Id < 7)
    {
        g_sInGameMenuInfo.iRootMenuId = Menu_Id;
        g_sInGameMenuInfo.iInGameSelect = 0;
        p_sCurrMenu = p_RootMenuTbl[Menu_Id];

        if (!p_sCurrMenu)
        {
            return 0;
        }

        p_sPrevMenu = p_sCurrMenu;

        p_InGameMenuTbl[14] = p_RootMenuTbl[g_sInGameMenuInfo.iRootMenuId];
    }
    else
    {
        return 0;
    }

    Init_InGame_Menu(p_sCurrMenu);

    StopGameSounds();

    while (g_sInGameMenuInfo.bInGameMenu_Active)
    {
        ProcessJoypad();

        pxSoundUpdateSystem();

        p_sCurrMenu->pFunc(p_sCurrMenu);

        if (p_sCurrMenu != p_sPrevMenu)
        {
            Init_InGame_Menu(p_sCurrMenu);

            p_sPrevMenu = p_sCurrMenu;
        }

        Draw_InGame_Menu(p_sCurrMenu);
    }

    for (int i = 0; i < 2; i++)
    {
        tgtStart_Draw();
        tgtEnd_Draw();

        ClearPadInfo(i);
    }

    DeleteInGameSprites();

    RestartGameSounds();

    return 0;
}

/*
================
Init_InGame_Menu

Prepares a menu each time it is entered: the selection goes to its first line. The settings of the buttons are kept, so that triangle can restore them
================
*/
void Init_InGame_Menu(S_InGame_Menu *pmm)
{
    int i;
    G_Object_Type *object_p;

    g_sInGameMenuInfo.bInGameMenu_Active = true;

    pmm->sel = 0;

    for (i = 0; i < 2; i++)
    {
        g_sCtrlConfig.bCfgEnble_f[i] = 1;

        g_sCtrlConfig.iCtrlCfgSel[i] = 0;
        g_sCtrlConfig.iBkpCfgSet[i] = g_sCtrlConfig.iCurrCfgSet[i];
        g_sCtrlConfig.iBkpVibration[i] = g_sCtrlConfig.iVibration[i];

        object_p = &G_Objects[i + 1];

        if (object_p->human_f == 0)
        {
            g_sCtrlConfig.bCfgEnble_f[i] = 0;
            HideInGameSprite(i);
        }
    }

    if (pmm == &g_sMoveLstMenu)
    {
        for (int i = 0; i < 2; i++)
        {
            // BUG: this looks at the fighter of the round before, at first at G_Objects[2]. With one human player the menu gets the number of pages
            // of the other fighter's list
            if (object_p->human_f == 0)
            {
                continue;
            }

            object_p = &G_Objects[i + 1];
            break;
        }

        int max_pages = g_sMoveLstInfo[object_p->character_type].iMaxPages;

        pmm->count = max_pages;
    }

    if (pmm == &g_sPractice2Menu)
    {
        g_iaPracInfoIndex[0] = gPracticeInfo.fullSupers;
        g_iaPracInfoMaxOptions[0] = 2;

        g_iaPracInfoIndex[1] = gPracticeInfo.action;
        g_iaPracInfoMaxOptions[1] = 3;

        g_iaPracInfoIndex[2] = gPracticeInfo.block;
        g_iaPracInfoMaxOptions[2] = 3;

        g_iaPracInfoIndex[3] = gPracticeInfo.display;
        g_iaPracInfoMaxOptions[3] = 4;
    }

    if (pmm == &g_sStoryCharMenu)
    {
        Init_Story_Char_menu(pmm);
    }

    if (pmm == &g_sContinueMenu)
    {
        InitCountDownTimer();
    }

    if (pmm == &g_sVersCharMenu)
    {
        pmm->count = g_VersusCharCount;
    }
}

/*
================
InGame_Menu_Ctrl

Moves the selection up or down with one of the pads. After the last line comes the first one. Returns 0 for a pad that isn't connected or
belongs to the computer
================
*/
int InGame_Menu_Ctrl(S_InGame_Menu *pmm, int pad)
{
    int i = pad;
    int j;
    G_Object_Type *object_p = &G_Objects[i + 1];

    if (IsJoypadDisconnected(i))
    {
        return 0;
    }

    if (object_p->human_f == 0)
    {
        return 0;
    }

    if (IsButtonUpPressed(i))
    {
        ClearAllJoypadBuf();

        j = pmm->sel;
        j = j == 0 ? pmm->count - 1 : j - 1;

        pmm->sel = j;
    }

    if (IsButtonDownPressed(i))
    {
        ClearAllJoypadBuf();

        j = pmm->sel;
        j = j != pmm->count - 1 ? j + 1 : 0;

        pmm->sel = j;
    }

    return 1;
}

/*
================
General_InGame_Func

The input of the menus that only have lines to choose from. Only the pad that opened the menu counts. Cross does the action of the line; triangle
closes the menu, except after a match
================
*/
void General_InGame_Func(S_InGame_Menu *pmm)
{
    int i;
    int act;

    for (i = 0; i < 2; i++)
    {
        if (g_sInGameMenuInfo.iActivePad != i)
        {
            continue;
        }

        if (!InGame_Menu_Ctrl(pmm, i))
        {
            continue;
        }

        if (IsButtonCrossPressed(i))
        {
            ClearJoypadBuf(i);

            act = pmm->menu_act[pmm->sel];

            g_sInGameMenuInfo.iInGameSelect = act;

            doMenuAction(act);
        }

        if (IsButtonTrianglePressed(i))
        {
            ClearJoypadBuf(i);

            if (g_sInGameMenuInfo.iRootMenuId == 4)    // rematch
            {
                break;
            }

            g_sInGameMenuInfo.bInGameMenu_Active = false;
        }
    }
}

/*
================
Exit_Confirm_Func

The input of the menu that asks "yes" or "no" before the match is left. "no" and triangle go back
================
*/
void Exit_Confirm_Func(S_InGame_Menu *pmm)
{
    int i;
    int act;

    for (i = 0; i < 2; i++)
    {
        if (!InGame_Menu_Ctrl(pmm, i))
        {
            continue;
        }

        if (IsButtonCrossPressed(i))
        {
            ClearJoypadBuf(i);

            act = pmm->menu_act[pmm->sel];

            if (pmm->sel == 0)
            {
                g_sInGameMenuInfo.iInGameSelect = 0;
            }

            doMenuAction(act);
        }

        if (IsButtonTrianglePressed(i))
        {
            ClearJoypadBuf(i);

            act = pmm->back;

            g_sInGameMenuInfo.iInGameSelect = 0;

            doMenuAction(act);
        }
    }
}

/*
================
Ccfg_InGame_Func

The input of the button settings, for each human player with a selection of its own. Cross keeps the settings and goes back, triangle restores the old
ones. On the line "edit" cross goes to the menu for single buttons
================
*/
void Ccfg_InGame_Func(S_InGame_Menu *pmm)
{
    int i;
    int j;
    int act;
    G_Object_Type *object_p;

    for (j = 0; j < 2; j++)
    {
        object_p = &G_Objects[j + 1];

        if (object_p->human_f == 0)
        {
            continue;
        }

        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (g_sCtrlConfig.bCfgEnble_f[j] == 0)
        {
            continue;
        }

        if (g_sCtrlConfig.bKeySetting[j] == 1)
        {
            key_setting_func(&key_setting_menu, j);
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            i = g_sCtrlConfig.iCtrlCfgSel[j];
            i = i == 0 ? pmm->count - 1 : i - 1;
            g_sCtrlConfig.iCtrlCfgSel[j] = i;

            if (g_sCtrlConfig.bVibEnable_f[j] == 0 && g_sCtrlConfig.iCtrlCfgSel[j] == 2)
            {
                g_sCtrlConfig.iCtrlCfgSel[j] = 1;
            }

            if (g_sCtrlConfig.iCtrlCfgSel[j] != 1)
            {
                g_sCtrlConfig.bKeySetting[j] = 0;
            }
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            i = g_sCtrlConfig.iCtrlCfgSel[j];
            i = i != pmm->count - 1 ? i + 1 : 0;
            g_sCtrlConfig.iCtrlCfgSel[j] = i;

            if (g_sCtrlConfig.bVibEnable_f[j] == 0 && g_sCtrlConfig.iCtrlCfgSel[j] == 2)
            {
                g_sCtrlConfig.iCtrlCfgSel[j] = 0;
            }

            if (g_sCtrlConfig.iCtrlCfgSel[j] != 1)
            {
                g_sCtrlConfig.bKeySetting[j] = 0;
            }
        }

        if (IsButtonLeftPressed(j))
        {
            ClearJoypadBuf(j);

            if (g_sCtrlConfig.iCtrlCfgSel[j] == 2)
            {
                g_sCtrlConfig.iVibration[j] ^= 1;
            }
            else
            {
                if (g_sCtrlConfig.iCtrlCfgSel[j] == 0)
                {
                    i = g_sCtrlConfig.iCurrCfgSet[j];
                    i = i ? i - 1 : 4;
                    g_sCtrlConfig.iCurrCfgSet[j] = i;
                }
                else
                {
                    // nothing under this test in the release
                }
            }
        }

        if (IsButtonRightPressed(j))
        {
            ClearJoypadBuf(j);

            if (g_sCtrlConfig.iCtrlCfgSel[j] == 2)
            {
                g_sCtrlConfig.iVibration[j] ^= 1;
            }
            else
            {
                if (g_sCtrlConfig.iCtrlCfgSel[j] == 0)
                {
                    i = g_sCtrlConfig.iCurrCfgSet[j];
                    i = i != 4 ? i + 1 : 0;
                    g_sCtrlConfig.iCurrCfgSet[j] = i;
                }
                else
                {
                    // nothing under this test in the release
                }
            }
        }

        if (IsButtonCrossPressed(j))
        {
            if (g_sCtrlConfig.iCtrlCfgSel[j] == 1 && g_sCtrlConfig.bKeySetting[j] == 0)
            {
                ClearJoypadBuf(j);

                g_sCtrlConfig.bKeySetting[j] = 1;
                init_key_setting_menu(j);
            }

            if (g_sCtrlConfig.iCtrlCfgSel[j] != 1)
            {
                ClearJoypadBuf(j);

                act = pmm->menu_act[g_sCtrlConfig.iCtrlCfgSel[j]];

                doMenuAction(act);

                g_sCtrlConfig.bKeyConfig_f = 1;

                for (int k = 0; k < 2; k++)
                {
                    params2.param_player_info[k].control_conf = g_sCtrlConfig.iCurrCfgSet[k];
                }
            }
        }

        if (IsButtonTrianglePressed(j))
        {
            if (g_sCtrlConfig.bKeySetting[j] == 0)
            {
                ClearJoypadBuf(j);

                for (int c = 0; c < 2; c++)
                {
                    g_sCtrlConfig.iCurrCfgSet[c] = g_sCtrlConfig.iBkpCfgSet[c];
                    g_sCtrlConfig.iVibration[c] = g_sCtrlConfig.iBkpVibration[c];
                }

                act = pmm->back;

                doMenuAction(act);
            }
        }
    }
}

/*
================
Practice2_InGame_Func

The input of the practice menu. Left and right change the option of the line, cross takes over all of them
================
*/
void Practice2_InGame_Func(S_InGame_Menu *pmm)
{
    int i;
    int j;
    int max_options;
    int act;
    G_Object_Type *object_p;

    for (j = 0; j < 2; j++)
    {
        object_p = &G_Objects[j + 1];

        if (object_p->human_f == 0)
        {
            continue;
        }

        if (IsJoypadDisconnected(j))
        {
            continue;
        }

        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;

            i = i == 0 ? pmm->count - 1 : i - 1;

            pmm->sel = i;
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;

            i = i != pmm->count - 1 ? i + 1 : 0;

            pmm->sel = i;
        }

        if (IsButtonLeftPressed(j))
        {
            ClearJoypadBuf(j);

            i = g_iaPracInfoIndex[pmm->sel];
            max_options = g_iaPracInfoMaxOptions[pmm->sel];

            i = i == 0 ? max_options - 1 : i - 1;

            g_iaPracInfoIndex[pmm->sel] = i;
        }

        if (IsButtonRightPressed(j))
        {
            ClearJoypadBuf(j);

            i = g_iaPracInfoIndex[pmm->sel];
            max_options = g_iaPracInfoMaxOptions[pmm->sel];

            i = i != max_options - 1 ? i + 1 : 0;

            g_iaPracInfoIndex[pmm->sel] = i;
        }

        if (IsButtonCrossPressed(j))
        {
            ClearJoypadBuf(j);

            gPracticeInfo.fullSupers = g_iaPracInfoIndex[0];
            gPracticeInfo.action = g_iaPracInfoIndex[1];
            gPracticeInfo.block = g_iaPracInfoIndex[2];
            gPracticeInfo.display = g_iaPracInfoIndex[3];

            act = pmm->menu_act[pmm->sel];

            doMenuAction(act);
        }

        if (IsButtonTrianglePressed(j))
        {
            ClearJoypadBuf(j);

            g_sInGameMenuInfo.bInGameMenu_Active = false;
        }
    }
}

/*
================
MoveLst_InGame_Func

The input of the move list. Up and down turn the pages, cross and triangle go back
================
*/
void MoveLst_InGame_Func(S_InGame_Menu *pmm)
{
    int i;
    int j;
    int act;
    G_Object_Type *object_p;

    for (i = 0; i < 2; i++)
    {
        object_p = &G_Objects[i + 1];

        if (IsJoypadDisconnected(i))
        {
            continue;
        }

        if (object_p->human_f == 0)
        {
            continue;
        }

        if (IsButtonUpPressed(i))
        {
            ClearAllJoypadBuf();

            j = pmm->sel;
            j = j ? j - 1 : 0;

            pmm->sel = j;
        }

        if (IsButtonDownPressed(i))
        {
            ClearAllJoypadBuf();

            j = pmm->sel;
            j = j == pmm->count - 1 ? pmm->count - 1 : j + 1;

            pmm->sel = j;
        }

        if (IsButtonCrossPressed(i))
        {
            ClearJoypadBuf(i);

            act = pmm->back;

            doMenuAction(act);
        }

        if (IsButtonTrianglePressed(i))
        {
            ClearJoypadBuf(i);

            act = pmm->back;

            doMenuAction(act);
        }
    }
}

/*
================
Init_Story_Char_menu

Fills g_sStoryCharMenu with the characters that the story has for the current fight
================
*/
void Init_Story_Char_menu(S_InGame_Menu *pmm)
{
    int iMap = g_StoryProgression.currMapId;

    pmm->count = g_StoryMapInfo[iMap].maxCharacters;

    for (int i = 0; i < pmm->count; i++)
    {
        pmm->menutext[i] = g_StoryMapInfo[iMap].charactersId[i] + FIRST_CHARACTER_TEXT;
    }
}

/*
================
Story_Char_Choice_Func

The input of the choice of a character in the story. Triangle takes the first one
================
*/
void Story_Char_Choice_Func(S_InGame_Menu *pmm)
{
    int i;
    int act;

    for (i = 0; i < 2; i++)
    {
        if (!InGame_Menu_Ctrl(pmm, i))
        {
            continue;
        }

        if (IsButtonCrossPressed(i))
        {
            int iMap;

            ClearJoypadBuf(i);

            act = 21;                           // a character of the story

            g_sInGameMenuInfo.iInGameSelect = act;

            iMap = g_StoryProgression.currMapId;

            if (pmm->sel < pmm->count)
            {
                g_StoryProgression.currCharId = g_StoryMapInfo[iMap].charactersId[pmm->sel];
            }

            doMenuAction(act);
        }

        if (IsButtonTrianglePressed(i))
        {
            int iMap;

            ClearJoypadBuf(i);

            if (g_sInGameMenuInfo.iRootMenuId == 4)    // rematch
            {
                break;
            }

            iMap = g_StoryProgression.currMapId;

            g_StoryProgression.currCharId = g_StoryMapInfo[iMap].charactersId[0];

            g_sInGameMenuInfo.bInGameMenu_Active = false;
        }
    }
}

/*
================
Vers_Char_Choice_Func

The input of the choice of a new character in versus mode. Its model is loaded at once
================
*/
void Vers_Char_Choice_Func(S_InGame_Menu *pmm)
{
    int i;
    int act;

    for (i = 0; i < 2; i++)
    {
        if (!InGame_Menu_Ctrl(pmm, i))
        {
            continue;
        }

        if (IsButtonCrossPressed(i))
        {
            int iCharId;

            ClearJoypadBuf(i);

            iCharId = versusCharLst[pmm->sel].char_idx;
            params2.param_player_info[i].character_type = iCharId;

            act = 1;                            // resume

            gPacketInvalidate = 1;

            LoadNewCharacterData(i, iCharId);

            doMenuAction(act);
        }

        if (IsButtonTrianglePressed(i))
        {
            ClearJoypadBuf(i);

            if (g_sInGameMenuInfo.iRootMenuId == 4)    // rematch
            {
                break;
            }

            act = pmm->back;

            doMenuAction(act);
        }
    }
}

/*
================
Draw_InGame_Menu

Draws one frame: the menu, and the match behind it as it stands. The continue menu has a countdown, at whose end the player leaves
================
*/
void Draw_InGame_Menu(S_InGame_Menu *pmm)
{
    if (pmm->pfnDrawMenu)
    {
        pmm->pfnDrawMenu(pmm);
    }
    else
    {
        PrintMenuText(pmm);
    }

    switch (g_sInGameMenuInfo.iRootMenuId)    // the place in p_RootMenuTbl
    {
    case 0:
    case 1:
    case 2:
    case 5:
        Draw_All_No_Updates();
        break;
    case 3:
        Draw_All_No_Updates();
        UpdateCountDownTimer(NULL);

        if (IsCountDownOver())
        {
            Exit_Set = 1;
            g_sInGameMenuInfo.bInGameMenu_Active = false;
            g_sInGameMenuInfo.iInGameSelect = 11;    // exit
        }
        break;
    case 4:
        tgtStart_Draw();
        tgtEnd_Draw();
        break;
    default:
        tgtStart_Draw();
        tgtEnd_Draw();
        break;
    }
}

/*
================
Draw_InGame_MoveLst

Draws the page of the move list that sel has, with five moves. When both players are human it is the list of the second one
================
*/
void Draw_InGame_MoveLst(S_InGame_Menu *pmm)
{
    int sx;
    int sy;
    short height;
    char *str_p;
    int start_line;
    int end_line;
    G_Object_Type *object_p;
    StMoveLstInfo *pMoveLstInfo;
    int char_type;
    int max_moves;

    for (int i = 0; i < 2; i++)
    {
        object_p = &G_Objects[i + 1];

        if (object_p->human_f == 0)
        {
            continue;
        }

        char_type = object_p->character_type;

        if (char_type < NUM_CHARACTERS)
        {
            pMoveLstInfo = &g_sMoveLstInfo[char_type];
        }
        else
        {
            return;
        }
    }

    max_moves = pMoveLstInfo->iMaxMoves;

    if (pmm->caption != -1)
    {
        sx = pmm->cx + pmm->menuRect.x;
        sy = pmm->cy + pmm->menuRect.y;

        str_p = InGame_Text[char_type + FIRST_CHARACTER_TEXT];
        PrintStringCentered(sx, sy, 120, 1, str_p);

        sy += pmm->dy;

        str_p = InGame_Text[pmm->caption];
        PrintStringCentered(sx, sy, 120, 1, str_p);
    }

    start_line = pmm->sel * 5 % max_moves;
    end_line = start_line + 5;

    if (end_line >= max_moves)
    {
        end_line = max_moves;
    }

    sx = pmm->x0 + pmm->menuRect.x;
    sy = pmm->y0 + pmm->menuRect.y;
    height = pmm->dy;

    for (int i = start_line; i < end_line; i++)
    {
        str_p = pMoveLstInfo->ppMoveLst[i];
        PrintStringCentered(sx, sy, 128, 1, str_p);
        sy += height;
    }

    str_p = InGame_Text[pmm->help_info_id];

    PrintStringCentered(320, 280, 120, 0, str_p);
}

/*
================
Draw_InGame_CcfgMenu

Draws the button settings, which look like the front end's
================
*/
void Draw_InGame_CcfgMenu(S_InGame_Menu *pmm)
{
    S_Menu *pMenu = &ccfg_menu;

    draw_ccfg_menu(pMenu);
}

/*
================
Draw_Prac2Menu

Draws the practice menu. The first four lines are the options, each with its value: "<stand>"
================
*/
void Draw_Prac2Menu(S_InGame_Menu *pmm)
{
    char tempBuffer[255];
    int j;
    int text_idx;
    int offset;
    int sx;
    int sy;
    int x0;
    short top;
    short height;
    char *str_p;

    if (pmm->caption != -1)
    {
        sx = pmm->cx + pmm->menuRect.x;
        sy = pmm->cy + pmm->menuRect.y;
        str_p = InGame_Text[pmm->caption];
        PrintStringCentered(sx, sy, 120, 1, str_p);
    }

    for (j = 0; j < pmm->stn; j++)
    {
        sx = pmm->static_text[j].stx + pmm->menuRect.x;
        sy = pmm->static_text[j].sty + pmm->menuRect.y;
        str_p = InGame_Text[pmm->static_text[j].text];

        PrintString(sx, sy, 128, 1, str_p);
    }

    x0 = pmm->x0;
    top = pmm->y0;
    height = pmm->dy;

    for (j = 0; j < pmm->count; j++)
    {
        if (pmm->menutext[j] == -1)
        {
            continue;
        }

        str_p = InGame_Text[pmm->menutext[j]];

        if (j < 4)
        {
            PrintString(x0 - 120, top, -0x404040, 1, str_p);

            offset = g_sPracOptionsTextIdx.iaPracInfoTextOffset[j] + g_iaPracInfoIndex[j];
            text_idx = g_sPracOptionsTextIdx.iaPracInfoTextIdx[offset];

            str_p = InGame_Text[text_idx];

            strcpy(tempBuffer, "<");
            strcat(tempBuffer, str_p);
            strcat(tempBuffer, ">");

            PrintString(x0 + 40, top, pmm->sel == j ? -0xFFFF00 : 128, 1, tempBuffer);
        }
        else
        {
            if (j == pmm->sel)
            {
                PrintStringCentered(x0, top, -0xFFFF00, 1, str_p);
            }
            else
            {
                PrintStringCentered(x0, top, 128, 1, str_p);
            }
        }

        top += height + 2;
    }

    str_p = InGame_Text[pmm->help_info_id];

    PrintStringCentered(320, 280, 120, 0, str_p);
}

/*
================
Draw_Vers_Char_Menu

Draws the choice of a character in versus mode: the chosen name with the one before and the one after it
================
*/
void Draw_Vers_Char_Menu(S_InGame_Menu *pmm)
{
    int j;
    int idx;
    int text_id;
    int sx;
    int sy;
    int x0 = pmm->x0 + pmm->menuRect.x;
    short top = pmm->y0 + pmm->menuRect.y;
    short height = pmm->dy;
    char *str_p;
    float fXScale;

    if (pmm->caption != -1)
    {
        sx = pmm->cx + pmm->menuRect.x;
        sy = pmm->cy + pmm->menuRect.y;
        str_p = InGame_Text[pmm->caption];

        fXScale = CalTextScaleX(str_p, 1, pmm->menuRect.w);

        PrintStringCenteredScaled(sx, sy, 120, 1, str_p, fXScale, 1.0f);
    }

    for (j = 0; j < 3; j++)
    {
        if (pmm->sel == 0 && j == 0)
        {
            idx = pmm->count - 1;
        }
        else
        {
            idx = (pmm->sel - 1 + j) % pmm->count;
        }

        text_id = gsCharInfo[versusCharLst[idx].char_idx].c_name;

        str_p = fe_text[text_id];

        fXScale = CalTextScaleX(str_p, 1, pmm->menuRect.w);

        if (j == 1)
        {
            PrintStringCenteredScaled(x0, top, -0xFFFF00, 1, str_p, fXScale, 1.0f);
        }
        else
        {
            PrintStringCenteredScaled(x0, top, 128, 1, str_p, fXScale, 1.0f);
        }

        top += height + 2;
    }

    str_p = InGame_Text[pmm->help_info_id];

    fXScale = CalTextScaleX(str_p, 0, pmm->menuRect.w);

    PrintStringCenteredScaled(320, top, 120, 0, str_p, fXScale, 1.0f);
}

/*
================
PrintMenuText

Draws a menu that has no function of its own for it: the caption, the texts, the lines to choose from and the help line. A long text is made narrower
================
*/
void PrintMenuText(S_InGame_Menu *pmm)
{
    int j;
    int sx;
    int sy;
    int x0 = pmm->x0 + pmm->menuRect.x;
    short top = pmm->y0 + pmm->menuRect.y;
    short height = pmm->dy;
    char *str_p;
    float fXScale;

    if (pmm->caption != -1)
    {
        sx = pmm->cx + pmm->menuRect.x;
        sy = pmm->cy + pmm->menuRect.y;
        str_p = InGame_Text[pmm->caption];

        fXScale = CalTextScaleX(str_p, 1, pmm->menuRect.w);

        PrintStringCenteredScaled(sx, sy, 120, 1, str_p, fXScale, 1.0f);
    }

    for (j = 0; j < pmm->stn; j++)
    {
        sx = pmm->static_text[j].stx + pmm->menuRect.x;
        sy = pmm->static_text[j].sty + pmm->menuRect.y;
        str_p = InGame_Text[pmm->static_text[j].text];

        PrintString(sx, sy, 128, 1, str_p);
    }

    for (j = 0; j < pmm->count; j++)
    {
        if (pmm->menutext[j] == -1)
        {
            continue;
        }

        str_p = InGame_Text[pmm->menutext[j]];

        fXScale = CalTextScaleX(str_p, 1, pmm->menuRect.w);

        if (j == pmm->sel)
        {
            PrintStringCenteredScaled(x0, top, -0xFFFF00, 1, str_p, fXScale, 1.0f);
        }
        else
        {
            PrintStringCenteredScaled(x0, top, 128, 1, str_p, fXScale, 1.0f);
        }

        top += height + 2;
    }

    str_p = InGame_Text[pmm->help_info_id];

    fXScale = CalTextScaleX(str_p, 0, pmm->menuRect.w);

    PrintStringCenteredScaled(320, top, 120, 0, str_p, fXScale, 1.0f);
}

/*
================
doMenuAction

Does an action of p_InGameMenuTbl, and goes to the menu that it leads to
================
*/
void doMenuAction(int act)
{
    S_InGame_Menu *pInGame_Menu = p_sCurrMenu;

    switch (act)
    {
    case 1:                                     // resume
        g_sInGameMenuInfo.bInGameMenu_Active = false;
        g_sInGameMenuInfo.iInGameSelect = 0;
        break;
    case 13:                                    // exit or quit, confirmed
        Exit_Set = 1;
        g_sInGameMenuInfo.bInGameMenu_Active = false;
        break;
    case 14:                                    // back
        break;
    case 10:                                    // retry
        g_sInGameMenuInfo.bInGameMenu_Active = false;
        break;
    case 6:                                     // rematch
        g_sInGameMenuInfo.bInGameMenu_Active = false;
        break;
    case 16:                                    // the menu GAME TEST: win, draw or loss
        g_sInGameMenuInfo.bInGameMenu_Active = false;
        Exit_Set = 2;

        switch (pInGame_Menu->sel)
        {
        case 0:
            gRoundEnd.winner = human_player - 1;
            break;
        case 1:
            gRoundEnd.winner = -1;
            break;
        case 2:
            gRoundEnd.winner = dummy_player - 1;
            break;
        }
        break;
    case 17:                                    // the options of the practice menu
    case 18:
    case 19:
    case 20:
        g_sInGameMenuInfo.bInGameMenu_Active = false;
        break;
    case 21:                                    // a character of the story
        g_sInGameMenuInfo.bInGameMenu_Active = false;
        break;
    case 22:                                    // choice of a character
        g_sInGameMenuInfo.bInGameMenu_Active = false;
        break;
    default:
        break;
    }

    if (act < 23)
    {
        pInGame_Menu = p_InGameMenuTbl[act];

        if (pInGame_Menu)
        {
            p_sCurrMenu = pInGame_Menu;
        }
    }
}

// Outside of the story only cyclops, wolverine, beast, phoenix, toad and havok are free. Nothing changes this table in the release
bool g_baCharUnlocked[NUM_CHARACTERS] = {
    true, true, false, false, true, true, true, false, false, false, false, false, false, false, false, true
};

// All arenas except the last one. Nothing changes this table, either
bool g_Arena_Unlock[NUM_ARENAS] = { true, true, true, true, true, true, true, true };

/*
================
SetArcadeOpponent

Empty. Nothing calls it
================
*/
int SetArcadeOpponent(int iCharType)
{
    return 0;
}

// guess: the numbers of arenas as in Background_Number. Only RandomizeArenaTbl uses the table
int g_eaRandomArenaTbl[7] = { 6, 7, 9, 4, 10, 11, 5 };

/*
================
RandomizeArenaTbl

Mixes the arenas of g_eaRandomArenaTbl: seven times two of them change places
================
*/
void RandomizeArenaTbl()
{
    int rand1;
    int rand2;
    int temp;
    int count = 7;

    for (int i = 0; i < count; i++)
    {
        rand1 = rand_pete() % count;
        rand2 = rand_pete() % count;

        if (rand1 == rand2)
        {
            continue;
        }

        temp = g_eaRandomArenaTbl[rand1];
        g_eaRandomArenaTbl[rand1] = g_eaRandomArenaTbl[rand2];
        g_eaRandomArenaTbl[rand2] = temp;
    }
}

/*
================
isArenaEnable

Can this arena be chosen? iArena_Id counts from 0. In the story all of them can, except the first
================
*/
bool isArenaEnable(int iArena_Id)
{
    if (iArena_Id < 0 || iArena_Id >= NUM_ARENAS)
    {
        return false;
    }

    if (params2.game_mode == GAME_MODE_STORY)
    {
        return iArena_Id != 0;
    }
    else
    {
        return g_Arena_Unlock[iArena_Id];
    }
}

/*
================
isCharEnable

Can this character be chosen? In the story all of them can, except the first
================
*/
bool isCharEnable(int iCharId)
{
    if (iCharId < 0 || iCharId >= NUM_CHARACTERS)
    {
        return false;
    }

    if (params2.game_mode == GAME_MODE_STORY)
    {
        return iCharId != 0;
    }
    else
    {
        return g_baCharUnlocked[iCharId];
    }
}

/*
================
InitCountDownTimer

Sets the countdown of the continue menu to its start
================
*/
void InitCountDownTimer()
{
    gTimer = 99;
}

/*
================
UpdateCountDownTimer

Counts down once a second and prints the number at the top of the screen
================
*/
void UpdateCountDownTimer(GS_Object_Type *sobject_p)
{
    static int iFrameCount = 10000000;
    char tempString[4];

    if (iFrameCount < 0)
    {
        iFrameCount = 10000000;
    }

    iFrameCount--;

    // guess: two kinds of academy mode once had numbers of their own
    if (params2.game_mode != GAME_MODE_ACADEMY && params2.game_mode != GAME_MODE_ACADEMY && gTimer >= 0)
    {
        if (gTimer < 100)
        {
            if (iFrameCount % GAME_FPS == 0)
            {
                if (gTimer > 0)
                {
                    gTimer--;
                }
            }

            sprintf(tempString, "%d", gTimer);

            PrintStringCentered(320, 40, 128, 1, tempString);
        }
    }
}

/*
================
IsCountDownOver
================
*/
bool IsCountDownOver()
{
    if (gTimer == 0)
    {
        return true;
    }

    return false;
}

// The number of each character's film for MoviePlayback
int g_ArcadeWinningFMV[NUM_CHARACTERS] = {
    19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43
};

/*
================
PlayArcadeWinningSequnece

Plays the film of a character that has won the arcade mode, and then the credits. The last character, pyro, gets neither, though the
table has its film
================
*/
void PlayArcadeWinningSequnece(int iCharType)
{
    if (iCharType < 0 || iCharType >= 24)
    {
        return;
    }

    MoviePlayback(g_ArcadeWinningFMV[iCharType]);
    MoviePlayback(3);                           // the credits
}
