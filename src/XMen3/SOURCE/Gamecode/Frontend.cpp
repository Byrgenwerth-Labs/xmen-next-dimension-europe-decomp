// Frontend.cpp -- the menus before a match: their loop, what they load at the start and give back at the end

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "header_inline.h"

short gSecretTime = 0;
int gFrontendState = 0;
int g_ShowDlgTime = 0;              // set together with the dialog of g_UnLockDlg, and read nowhere
bool g_MapUnLock_f = false;
int g_iDelayTime = 0;               // frames in which the pads aren't listened to
int soft_reset_f = 0;
int G_str_play_f = 0;               // the credits are to be shown
int in_frontend_f = 0;
int key_count = 0;
short gSecretCurrButton;

/*
================
frontend

Runs the menus until a match is to begin. When the game comes from no match, the parameters get their defaults and the intro films are shown; after a
match PlayEndingFmv decides about a film. Then it loads what the menus need, goes round its loop once for each frame until in_frontend_f is 0, and
gives everything back behind the loading screen
================
*/
void frontend()
{
    static bool bMenuOut = false;

    InitUnLockDlg();

    if (params2.game_mode == GAME_MODE_FRONTEND)
    {
        init_params();
    }

    pxSoundSetMode(params2.audio_mode);
    pxSoundEffectVolume(params2.effect_vol);

    if (params2.game_mode == GAME_MODE_FRONTEND)
    {
        intr_movie_play();
    }
    else
    {
        PlayEndingFmv();
    }

    in_frontend_f = 1;

    init_frontend();

    if (gMC_Checked_f == 0)
    {
        MC_InitFE();
        gMC_Checked_f = 1;
    }

    if (check_unlock_character())
    {
        g_ShowDlgTime = 600;
    }

    if (check_unlockmap())
    {
        g_ShowDlgTime = 600;
    }

    if (check_unlockskin())
    {
        g_ShowDlgTime = 600;
    }

    for (int i = 0; i < 4; i++)
    {
        ResetTexChannel(i);
    }

    while (in_frontend_f)
    {
        if (g_UnLockDlg.iDrawDlg_f)
        {
            if (g_UnLockDlg.pfnDrawDlg)
            {
                g_UnLockDlg.pfnDrawDlg();
            }

            for (int i = 0; i < MAX_PLAYERS; i++)
            {
                if (IsButtonCrossPressed(i))
                {
                    ClearJoypadBuf(i);
                    g_UnLockDlg.iDrawDlg_f = 0;
                    break;
                }
            }
        }

        G_lit_help_info_f = 0;

        if (G_str_play_f)
        {
            WaitDMA();
            credit_movie_play();
            G_str_play_f = 0;
            UploadSpritesTexToVram();
        }

        // The pads are read, unless a menu comes in while the other still goes out
        if (!IsFeMeshAnim(curr_menu->menu_id) || !IsFeMeshReverseAnim(old_menu->menu_id))
        {
            ProcessJoypad();
        }

        if (g_iDelayTime)
        {
            g_iDelayTime--;
            ClearAllJoypadBuf();
        }

        for (int i = 0; i < MAX_PLAYERS; i++)
        {
            int buttPressed;

            if (IsRowButtonPressed(i))
            {
                key_count = 0;
            }

            buttPressed = IsSoftReset(i);

            if (curr_menu != &title_menu && buttPressed)
            {
                SoftReset();
            }

            vibration_check(i);
        }

        if (g_UnLockDlg.iDrawDlg_f == 0 && curr_menu == old_menu)
        {
            menu_func(curr_menu);
        }

        // Another menu was chosen: first the old one goes out, then the new one comes in
        if (curr_menu != old_menu)
        {
            if (!bMenuOut)
            {
                SetFeMenuReverseMeshAnim(old_menu->menu_id);
                InitGS_ObjRervAmin(old_menu->pMenuSprLst);
                bMenuOut = true;
            }

            if (!IsFeMeshReverseAnim(old_menu->menu_id))
            {
                if (old_menu->pMenuSprLst)
                {
                    Delete_StreamTexCh(old_menu->pMenuSprLst);
                }

                menu_init(curr_menu);
                if (curr_menu->init)
                {
                    curr_menu->init(curr_menu);
                }

                old_menu = curr_menu;
                bMenuOut = false;

                SetFeMenuMeshAnim(curr_menu->menu_id);
                tgtResetText();
            }
        }

        Draw_Front(curr_menu);
        pxSoundUpdateSystem();
        rand_pete();
    }

    Delete_StreamTexCh(curr_menu->pMenuSprLst);
    Delete_StreamTexCh(main_menu.pBgSprLst);

    DeInitStreamTex();

    InitLoadingScreen();

    gClearBackgroundEachFrame = 0;
    G_Flags.anti_alias = 0;

    for (int i = 0; i < 10; i++)
    {
        DrawLoadingScreen(curr_menu);
    }

    G_Flags.anti_alias = 60;

    CleanUpFe();
}

/*
================
init_front_sounds

Loads the sounds of the menus, and waits until they are there
================
*/
void init_front_sounds()
{
    Memory_ResetBlock(SPU1_MEM);

    Async_InitList();
    InitFileInfoCounters();
    LoadGameSounds(25, SPU1_MEM);   // the sounds of the menus
    Async_InitLoad();
    Async_BlockDataLoad();
}

/*
================
init_frontend

Loads the sprites, meshes and sounds of the menus behind the loading screen, and opens the first menu
================
*/
void init_frontend()
{
    InitLoadedCharModel();
    InitStreamTex();
    tgtInit_Sprites();
    LoadFeSprites();
    Init_Loading_Sprites();
    InitLoadingScreen();

    G_Flags.anti_alias = 0;
    gClearBackgroundEachFrame = 0;

    for (int i = 0; i < 8; i++)
    {
        DrawLoadingScreen(curr_menu);
    }

    G_Flags.anti_alias = 60;

    init_front_sprites();
    InitFe3DObject();
    PostInitFe3DObject();

    feMeshInit();
    feInitLoadMesh();

    G_Flags.anti_alias = 0;
    while (feProcLoadMesh())
    {
    }
    G_Flags.anti_alias = 60;

    fePostProcMesh();

    init_front_sounds();
    InitJoypad();

    SetFrontendRunState();
    menu_init(curr_menu);
    SetFeMenuMeshAnim(curr_menu->menu_id);

    RemoveLoadingScreenUpdate();

    gClearBackgroundEachFrame = 1;

    for (int i = 0; i < 4; i++)
    {
        ResetTexChannel(i);
    }
}

/*
================
InitLoadingScreen

Makes the loading screen the current menu, and loads what the loading screen of the match shows. Returns when it is loaded
================
*/
void InitLoadingScreen()
{
    curr_menu = &loading_menu;

    if (G_Pal_Flag)
    {
        curr_menu->pMenuSprLst = pal_loading_spr_lst;
    }
    else
    {
        curr_menu->pMenuSprLst = loading_spr_lst;
    }

    menu_init(curr_menu);

    Loading_Text_Ind = 0;
    loading_bar_colour = 50;
    Show_Loading_Text_Active_f = 1;

    Async_InitList();
    InitFileInfoCounters();
    LoadScreenStart();
    Async_InitLoad();
    Async_BlockDataLoad();
}

/*
================
SetFrontendRunState

Chooses the menu to begin with: the one of the mode that was played last, or the title
================
*/
void SetFrontendRunState()
{
    if (params2.game_mode)
    {
        if (g_sInGameMenuInfo.iInGameSelect == 12)    // "quit"
        {
            params2.game_mode = 10;
        }

        switch (params2.game_mode)
        {
        case 10:    // back to the title
            params2.game_mode = GAME_MODE_FRONTEND;
            gFrontendState = 0;
            break;
        case 2:     // the main menu
            gFrontendState = 1;
            break;
        case GAME_MODE_ARCADE:
            gFrontendState = 3;
            break;
        case GAME_MODE_STORY:
            gFrontendState = 2;
            break;
        case GAME_MODE_VERSUS:
            gFrontendState = 4;

            selected[0] = 2;
            selected[1] = 2;
            break;
        case GAME_MODE_SURVIVAL:
            gFrontendState = 5;
            break;
        case GAME_MODE_ACADEMY:
            gFrontendState = 6;
            break;
        case GAME_MODE_DEMO:
            gFrontendState = 0;
            break;
        default:
            gFrontendState = 0;
        }
    }

    curr_menu = menu_addr[gFrontendState];
    old_menu = curr_menu;
}

/*
================
CleanUpFe

Gives back what the menus had loaded, and gets the two fighters ready to be seen again. Returns when the last sound has ended
================
*/
void CleanUpFe()
{
    G_Object_Type *model_object_p;

    DeleteFeCamera();

    G_Flags.Shadows.on = 1;

    InitLoadedCharModel();

    WaitForAFrame();
    WaitForAFrame();

    tgtFreeAllTexture();
    Free_FeMemory();

    model_object_p = &G_Objects[1];

    for (int i = 0; i < MAX_PLAYERS; i++)
    {
        model_object_p->hidden_f = 0;
        model_object_p++;
    }

    FreeFeMeshGsObj();
    WaitForSoundsToEnd();
}

/*
================
Free_FeMemory

Empties all blocks of memory, not only those of the menus
================
*/
void Free_FeMemory()
{
    Memory_ResetAllBlocks();

    return;
}

int g_DefaultChar[2] = { 0, 1 };    // cyclops and wolverine

/*
================
init_params

Sets everything that a player can choose to its default, and forgets which fighters and arenas were won
================
*/
void init_params()
{
    int i;
    int j;

    params2.unlockedChar = 0;
    params2.unlockedMap = 0;

    for (i = 0; i < MAX_PLAYERS; i++)
    {
        params2.param_player_info[i].health = 2;                // "100 %"
        params2.param_player_info[i].character_type = g_DefaultChar[i];
        params2.param_player_info[i].computer_f = 1;
        params2.param_player_info[i].control_conf = 0;

        params2.survival_wins[i] = 0;
        params2.versus_wins[i] = 0;

        for (j = 0; j < 6; j++)
        {
            vers_option_menu[i][j].select = vers_option_menu[i][j].preset;
        }
    }

    params2.number_of_rounds = 3;
    params2.round_length = 99;

    params2.movie_flag = 1;
    params2.movie_volume = 80;

    params2.screen_x = 0;
    params2.screen_y = 0;
    params2.play_demo_f = 1;

    params2.effect_vol = g_sAudioSettingInfo.iSoundVol[0];
    params2.music_vol = g_sAudioSettingInfo.iSoundVol[1];
    params2.audio_mode = g_sAudioSettingInfo.iSoundType;

    // BUG: custom_joypads has only two entries, params2 has room for four, and all four are copied
    memcpy(params2.custom_joypads, custom_joypads, sizeof(params2.custom_joypads));

    params2.param_player_info[0].vibration_f = 1;
    params2.param_player_info[1].vibration_f = 1;

    g_sCtrlConfig.iVibration[0] = 1;
    g_sCtrlConfig.iVibration[1] = 1;

    if (G_Pal_Flag)
    {
        params2.screen_x = 6;
        params2.screen_y = 0;
        SetDisplayEnvironment();
    }
    else
    {
        // nothing under this test in the release
    }
}

/*
================
PlayEndingFmv

Shows the intro film again after some modes: always after the demonstration, and only with Play_FMV set after arcade, academy and practice
================
*/
void PlayEndingFmv()
{
    printf("game mode = %d\n", params2.game_mode);

    if (params2.game_mode)
    {
        if (params2.game_mode == GAME_MODE_DEMO)
        {
            printf("play movie = %d\n", 2);

            WaitDMA();
            MoviePlayback(2);

            params2.game_mode = GAME_MODE_FRONTEND;
        }

        if (params2.game_mode == GAME_MODE_ARCADE)
        {
            if (Play_FMV)
            {
                WaitDMA();
                MoviePlayback(2);
            }
        }

        if (params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE)
        {
            if (Play_FMV)
            {
                WaitDMA();
                MoviePlayback(2);
            }
        }
    }
}

/*
================
SoftReset

Goes back to the title
================
*/
void SoftReset()
{
    params2.game_mode = GAME_MODE_FRONTEND;
    curr_menu = &title_menu;
}

/*
================
check_unlockmap

Prepares the dialog that says that Magneto's Citadel was won. Returns true when that is new. The lock in g_ArenaLockInfo stays as it is
================
*/
bool check_unlockmap()
{
    char *pStr;

    if (params2.unlockedMap & 1)
    {
        if (!g_MapUnLock_f)
        {
            int i;

            g_UnLockDlg.iDrawDlg_f = 1;

            i = 338;    // "Magneto's Citadel"
            pStr = fe_text[i];

            strcpy(g_UnLockDlg.unLockMapMsgBuf, pStr);

            g_MapUnLock_f = true;

            return true;
        }
    }

    return false;
}
