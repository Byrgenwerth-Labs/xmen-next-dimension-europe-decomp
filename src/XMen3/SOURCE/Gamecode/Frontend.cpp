// Frontend.cpp -- the menus before a match: their loop, what they load at the start and give back at the end

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "sixty.h"
#include "two.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

// The buttons of the secret: right, right, left, left, down, up, circle, while L1 is held
int gSecretSequence[7] = { SCE_PADLright, SCE_PADLright, SCE_PADLleft, SCE_PADLleft, SCE_PADLdown, SCE_PADLup, SCE_PADRright };    // our name
short gSecretTime = 0;              // the frames that are left for the secret; below 0 when it was found
short gSecretCurrButton = 0;        // how many of its buttons were pressed
int gFrontendState = 0;
int g_ShowDlgTime = 0;              // set together with the dialog of g_UnLockDlg, and read nowhere
bool g_MapUnLock_f = false;
int g_iDelayTime = 0;               // frames in which the pads aren't listened to
int g_bNoSoftReset = 0;             // our name; a memory card is in use, so SoftReset does nothing
int G_str_play_f = 0;               // a film is to be shown: the credits, or the one chosen in show_asset_menu
int in_frontend_f = 0;
int g_bPlayCredits = 0;             // our name; the credits are to be shown. Nothing sets it
int key_count = 0;
int g_iMenuState;                   // our name; 1: the menu stands, 2: the old one goes out, 3: the new one comes in
int gSecretButtons[7];              // our name; the buttons that were pressed for the secret

/*
================
frontend

Runs the menus until a match is to begin. When the game comes from no match, the parameters get their defaults, and the legal text is shown while the
menus are loaded, then the intro films. The loop goes round once for each frame until in_frontend_f is 0; behind it everything is given back
================
*/
void frontend()
{
    static int iOutDelay = 0;           // our name; frames to wait behind the old menu when no mesh of it goes out
    static int iInDelay = 0;            // our name; the same for the new menu
    static bool bMenuOut = false;
    static bool bInvalidated = false;   // our name
    unsigned int start_time;            // our name
    unsigned int time;                  // our name

    InitUnLockDlg();

    if (params2.game_mode == GAME_MODE_FRONTEND)
    {
        init_params();

        // the legal text
        func_001EB0A8(0);
        gTest_text_on = 0;
        func_001EB528(10, 0);
        gTest_text_on = 1;

        start_time = func_0018D268();

        InstallFont();
    }

    in_frontend_f = 1;

    init_frontend();

    // The legal text stays for five seconds, and for five more if nobody presses start
    if (params2.game_mode == GAME_MODE_FRONTEND)
    {
        time = func_0018D2A0(start_time);

        while (time - start_time < 5000)
        {
            time = func_0018D2A0(start_time);
        }

        int wait_f = 1;                 // our name

        while (wait_f && time - start_time < 10000)
        {
            time = func_0018D2A0(start_time);

            ProcessJoypad();

            for (int i = 0; i < MAX_PLAYERS; i++)
            {
                if (IsButtonStartPressed(i))
                {
                    ClearJoypadBuf(i);
                    wait_f = 0;
                    break;
                }
            }
        }
    }

    if (params2.game_mode == GAME_MODE_FRONTEND)
    {
        intr_movie_play();
    }

    if (IsNoControllers())
    {
        func_001E44C8(3);
    }

    pxSoundSetMode(params2.audio_mode);
    pxSoundEffectVolume(g_sAudioSettingInfo.iMaxVol);

    MC_InitFE();

    if (gMC_Checked_f == 0)
    {
        g_bNoUnlockDlg = 0;
        MemCardCheck(curr_menu);
        gMC_Checked_f = 1;
    }

    tgtSetScreenPos(params2.screen_x, params2.screen_y);

    for (int i = 0; i < 4; i++)
    {
        ResetTexChannel(i);
    }

    g_iMenuState = 1;
    gSecretTime = 600;

    while (in_frontend_f)
    {
        G_Flags.anti_alias = 0;

        if (mc_op_f == 0 && check_unlock_character())
        {
            g_bDimMenu = 1;
        }

        if (mc_op_f == 0 && check_unlockmap())
        {
            g_bDimMenu = 1;
        }

        if (mc_op_f == 0 && check_unlockskin())
        {
            g_bDimMenu = 1;
        }

        // What a loaded game has unlocked isn't announced
        if (mc_op_f == 0 && g_bNoUnlockDlg)
        {
            g_UnLockDlg.iDrawDlg_f = 0;
            g_bNoUnlockDlg = 0;
            g_bDimMenu = 0;
        }

        if (g_UnLockDlg.iDrawDlg_f)
        {
            if (g_UnLockDlg.pfnDrawDlg)
            {
                g_UnLockDlg.pfnDrawDlg();
            }

            for (int i = 0; i < MAX_PLAYERS; i++)
            {
                if (func_00138798(i))
                {
                    ClearJoypadBuf(i);
                    PlayFrontEndSound(0, 16, 0);

                    g_UnLockDlg.iDrawDlg_f = 0;
                    g_UnLockDlg.unLockCharMsgBuf[0] = '\0';
                    g_UnLockDlg.unLockMapMsgBuf[0] = '\0';
                    g_UnLockDlg.unLockSkinMsgBuf[0] = '\0';
                    g_bDimMenu = 0;
                    break;
                }
            }
        }

        G_lit_help_info_f = 0;

        if (G_str_play_f)
        {
            WaitDMA();

            if (curr_menu == &main_menu)
            {
                credit_movie_play();
            }

            if (curr_menu == &show_asset_menu)
            {
                // most fighters have a picture with a voice at the end of the arcade mode, and no film
                switch (curr_menu->sel)
                {
                case 23:
                case 24:
                case 25:
                case 26:
                case 27:
                case 28:
                case 29:
                case 30:
                case 31:
                case 32:
                case 33:
                case 34:
                case 35:
                case 36:
                case 37:
                case 38:
                case 39:
                case 40:
                case 41:
                case 42:
                case 46:
                    func_001360C8(curr_menu->sel);
                    break;
                default:
                    MoviePlayback(curr_menu->sel);
                    break;
                }
            }

            // until all buttons are released
            for (int i = 0; i < MAX_PLAYERS; i++)
            {
                while (func_00138F70(i))
                {
                    ProcessJoypad();
                    Draw_Front(curr_menu);
                }
            }

            G_str_play_f = 0;
        }

        if (g_bPlayCredits)
        {
            WaitDMA();
            credit_movie_play();
            g_bPlayCredits = 0;
        }

        if (g_iMenuState == 3 && !IsFeMeshAnim(curr_menu->menu_id))
        {
            if (iInDelay > 0)
            {
                iInDelay--;
            }
            else
            {
                g_iMenuState = 1;
            }
        }

        if (g_iMenuState == 1)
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

            if (IsNoControllers())
            {
                func_001E44C8(3);
            }

            buttPressed = IsSoftReset(i);

            if (curr_menu != &title_menu && buttPressed)
            {
                SoftReset();
            }

            vibration_check(i);

            // The secret: seven buttons one after the other while L1 is held, before the time is over
            if (curr_menu == &main_menu)
            {
                int iButtons;           // our name

                if (gSecretCurrButton > 0)
                {
                    gSecretTime--;
                }

                iButtons = func_00138F70(i);

                if (iButtons & SCE_PADL1)
                {
                    iButtons = func_00138EA0(i);
                    func_001EAD60(iButtons);

                    if (gSecretCurrButton >= 7)
                    {
                        if (func_001EAEA0())
                        {
                            gSecretTime = -1;
                            func_001EAF68();
                        }
                        else
                        {
                            gSecretTime = 600;
                            func_001EAE18();
                        }
                    }
                }

                if (gSecretTime < 0 || IsButtonSelectPressed(i))
                {
                    gSecretTime = 600;
                    func_001EAE18();
                }
            }
        }

        if (g_iMenuState == 1 && g_UnLockDlg.iDrawDlg_f == 0)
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
                g_iMenuState = 2;

                if (!IsFeMeshReverseAnim(old_menu->menu_id))
                {
                    iOutDelay = 30;
                }

                bMenuOut = true;

                if (old_menu == &show_asset_menu)
                {
                    iOutDelay = 0;
                    bMenuOut = true;
                }
            }

            if (!IsFeMeshReverseAnim(old_menu->menu_id))
            {
                if (old_menu->pMenuSprLst)
                {
                    Delete_StreamTexCh(old_menu->pMenuSprLst);
                }

                if (iOutDelay > 0)
                {
                    iOutDelay--;
                }
                else
                {
                    menu_init(curr_menu);
                    if (curr_menu->init)
                    {
                        curr_menu->init(curr_menu);
                    }

                    if (!bInvalidated)
                    {
                        gPacketInvalidate = 1;
                        bInvalidated = true;
                    }

                    prev_menu = old_menu;
                    old_menu = curr_menu;
                    bMenuOut = false;

                    SetFeMenuMeshAnim(curr_menu->menu_id);
                    g_iMenuState = 3;

                    if (!IsFeMeshAnim(curr_menu->menu_id))
                    {
                        iInDelay = 30;
                    }

                    // The story begins with a film. Who breaks it off comes back to the menu
                    if (g_bStartStory)
                    {
                        int ret;        // our name

                        ret = MoviePlayback(5);

                        if (ret)
                        {
                            g_bStartStory = 0;
                        }
                        else
                        {
                            g_bStartStory = 0;
                            InitStoryProgression();
                            g_StoryProgression.bAI_Off = false;
                            setStoryCharParam();
                            setGameMode(GAME_MODE_STORY);
                            in_frontend_f = 0;
                            break;
                        }
                    }

                    tgtResetText();
                }
            }
        }

        if (in_frontend_f)
        {
            Draw_Front(curr_menu);
        }

        pxSoundUpdateSystem();
        rand_pete();
    }

    Delete_StreamTexCh(curr_menu->pMenuSprLst);
    Delete_StreamTexCh(curr_menu->pBgSprLst);
    Delete_StreamTexCh(main_menu.pBgSprLst);

    DeInitStreamTex();

    for (int i = 0; i < 10; i++)
    {
        tgtStart_Draw();
        tgtEnd_Draw();
    }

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

int g_DefaultChar[2] = { 0, 1 };    // cyclops and wolverine

/*
================
init_frontend

Loads the sprites, meshes and sounds of the menus behind the loading screen, and opens the first menu
================
*/
void init_frontend()
{
    InitStreamTex();
    tgtInit_Sprites();
    LoadFeSprites();

    if (params2.game_mode != GAME_MODE_FRONTEND)
    {
        func_001EB2C0(1);
        func_001EB528(8, 1);
    }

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
    func_001785C0();

    gClearBackgroundEachFrame = 1;

    for (int i = 0; i < 4; i++)
    {
        ResetTexChannel(i);
    }

    gBlurEffect.active_f = false;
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
        switch (params2.game_mode)
        {
        case 10:    // back to the title
            params2.game_mode = GAME_MODE_FRONTEND;
            gFrontendState = 0;
            break;
        case GAME_MODE_DEMO:
            // a demonstration that began at the title goes back to it, any other to the main menu
            if (gFrontendState == 0)
            {
                gFrontendState = 0;
            }
            else
            {
                gFrontendState = 1;
            }
            break;
        case 2:     // the main menu
            selected[0] = -1;
            selected[1] = -1;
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
        case GAME_MODE_PRACTICE:
            gFrontendState = 6;
            break;
        default:
            gFrontendState = 0;
        }
    }

    curr_menu = menu_addr[gFrontendState];
    prev_menu = old_menu;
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

    tgtResetText();

    G_Flags.Shadows.on = 1;

    WaitForAFrame();
    WaitForAFrame();

    tgtFreeAllTexture();
    Memory_ResetAllBlocks();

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
init_params

Sets everything that a player can choose to its default, and forgets what was won
================
*/
void init_params()
{
    int i;

    params2.unlockedChar = 0;
    params2.unlockedMap = 0;
    params2.unknown_98 = 0;
    params2.unknown_9C = 0;
    params2.unlockedSkin = 0;

    for (i = 0; i < 4; i++)
    {
        params2.unlockedAssets[i] = 0;
    }

    for (i = 0; i < MAX_PLAYERS; i++)
    {
        params2.param_player_info[i].health = 2;                // "100 %"
        params2.param_player_info[i].character_type = g_DefaultChar[i];
        params2.param_player_info[i].computer_f = 1;
        params2.param_player_info[i].control_conf = 0;

        params2.versus_wins[i] = 0;
        gWins[i] = 0;
    }

    for (i = 0; i < 25; i++)
    {
        params2.survival_wins[i] = 0;
        survival_wins_now[i] = 0;
    }

    params2.game_difficult = 1;
    params2.number_of_rounds = 3;
    params2.round_length = 99;

    params2.movie_flag = 1;

    params2.screen_x = 0;
    params2.screen_y = 0;
    params2.play_demo_f = 1;

    params2.effect_vol = g_sAudioSettingInfo.iSoundVol[0];
    params2.music_vol = g_sAudioSettingInfo.iSoundVol[1];
    params2.audio_mode = g_sAudioSettingInfo.iSoundType;
    params2.movie_volume = g_sAudioSettingInfo.iSoundVol[2];

    memcpy(params2.custom_joypads, custom_joypads, sizeof(params2.custom_joypads));

    params2.param_player_info[0].vibration_f = 1;
    params2.param_player_info[1].vibration_f = 1;

    g_sCtrlConfig.iVibration[0] = 1;
    g_sCtrlConfig.iVibration[1] = 1;

    if (G_Pal_Flag)
    {
        params2.screen_x = 0;
        params2.screen_y = 0;
        SetDisplayEnvironment();
    }

    InitStoryProgression();
}

/*
================
PlayEndingFmv

Shows the intro film again after arcade, academy and practice, if Play_FMV is set. Nothing calls it
================
*/
void PlayEndingFmv()
{
    printf("game mode = %d\n", params2.game_mode);

    if (params2.game_mode)
    {
        if (params2.game_mode == GAME_MODE_DEMO)
        {
            return;
        }

        if (params2.game_mode == GAME_MODE_ARCADE)
        {
            if (Play_FMV)
            {
                WaitDMA();
                MoviePlayback(3);
            }
        }

        if (params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE)
        {
            if (Play_FMV)
            {
                WaitDMA();
                MoviePlayback(3);
            }
        }
    }
}

/*
================
SoftReset

Goes back to the title with all parameters at their defaults. While a memory card is in use, g_bNoSoftReset forbids it
================
*/
void SoftReset()
{
    if (g_bNoSoftReset)
    {
        return;
    }

    init_params();

    params2.game_mode = GAME_MODE_FRONTEND;
    curr_menu = &title_menu;
    gFrontendState = 0;

    tgtSetScreenPos(params2.screen_x, params2.screen_y);
}

/*
================
func_001EAD60

Notes the buttons that were pressed for the secret, without L1, which is held all the time. func_001EAEA0 compares them
================
*/
void func_001EAD60(int iButtons)
{
    if (!iButtons)
    {
        return;
    }

    if (iButtons & SCE_PADL1)
    {
        return;
    }

    gSecretButtons[gSecretCurrButton % 7] = iButtons;
    gSecretCurrButton++;
}

/*
================
func_001EAE18

Forgets the buttons that func_001EAD60 has noted
================
*/
void func_001EAE18()
{
    for (int i = 0; i < 7; i++)
    {
        gSecretButtons[i] = 0;
    }

    gSecretCurrButton = 0;
}

/*
================
func_001EAEA0

Tells whether the buttons that func_001EAD60 has noted are those of the secret
================
*/
bool func_001EAEA0()
{
    int *pSequence = gSecretSequence;       // our name

    for (int i = 0; i < 7; i++)
    {
        if (gSecretButtons[i] != pSequence[i])
        {
            return false;
        }
    }

    return true;
}

/*
================
func_001EAF68

What the secret does: unlocks all fighters, arenas, costumes, films and pictures, with a sound at the first time
================
*/
void func_001EAF68()
{
    static bool bSoundPlayed = false;       // our name

    UnLockChar(0x100000);   // sentinel a
    UnLockChar(0x200000);   // sentinel b
    UnLockChar(0x4000);     // psylocke
    UnLockChar(0x40000);    // bishop
    UnLockChar(0x80000);    // dark phoenix
    UnLockChar(0x400000);   // bastion
    UnLockChar(0x800000);   // blob

    UnLockMap(1);           // the citadel

    func_00164F20(1);

    for (int i = 0; i < 24; i++)
    {
        func_00164F60(1 << i);
        UnLockSkin(1 << i);
    }

    func_001CFEB0();

    if (!bSoundPlayed)
    {
        PlayFrontEndSound(4, -112, 0);
        bSoundPlayed = true;
    }
}
