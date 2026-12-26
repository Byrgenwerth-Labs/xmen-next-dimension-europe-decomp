// Main.cpp -- the game from the front end to the end of a fight and back, one frame of a fight, and most of the game's global variables

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "wad.h"
#include "header_inline.h"
#include "graphlib.h"

int G_Pal_Flag = 0;
int arcade_continued_f = 0;
unsigned int loop = 0;
unsigned int g_game_frame_count = 0;
int open_court_f = 0;
int sfx_test_repeat = 48;
int sfx_test_snd = 2;
int second_game_f = 0;

// The music of the arenas. The first one has Background_Number 4
// BUG: the ninth arena, the bar, has none
unsigned short arena_music[8] = {
    FILE_MUSIC_XM3_SENTINEL_RAW,
    FILE_MUSIC_XM3_SENTINEL_RAW,
    FILE_MUSIC_XM3_MANSION_RAW,
    FILE_MUSIC_XM3_DANGER_RAW,
    FILE_MUSIC_XM3_SENTINEL_RAW,
    FILE_MUSIC_XM3_SENTINEL_RAW,
    FILE_MUSIC_XM3_SENTINEL_RAW,
    FILE_MUSIC_XM3_EGYPT_RAW
};

button_node_tag *Node_Types[36][7];
button_node_tag *chamber_node_p;
button_node_tag *character_node_base_p;
NAVANIMS nav_anim_lookup[MAX_PLAYERS];
sphere_tag Spheres[MAX_PLAYERS][16];
int Exit_Set;
reaction_tag default_reaction;
G_OBJECT_STRUCT G_Objects[MAX_OBJECT];
GS_OBJECT_STRUCT GS_Objects[250];
struct_light G_Lights[MAX_OBJECT];
unsigned char arena_subs_hidden_f[MAX_NUMBER_ARENA_SUB_OBJECTS];
char arena_subs_transparency[MAX_NUMBER_ARENA_SUB_OBJECTS];
int character_adjust[MAX_OBJECT][40];
int G_NoSkin[MAX_PLAYERS][40];
int Number_of_Objects;
int Number_of_SObjects;
int Menu_Flag;
int play_arcade_movie_f;
event_type *event_pointers[MAX_GAME_ANIMATIONS];
int display_character_animations_f;
int show_anim_movehips_f;
int show_anim_buttons_f;
int Killer;
int Victim;
int Victim_f;
int Kill_Time_f;
int kill_time_left;
int Hide_Panel_f;
int Hide_Shadows_f;
int Camera_Shake;
int Camera_Shake_x;
int Camera_Shake_z;
int view_throws_f;
int viewer_f;
int char_viewer_f;
int camera_pull_back_dist;
int camera_pull_back_count;
int arena_u_offset;
int arena_v_offset;
int char_u_offsets[4];
int char_v_offsets[4];
int super_combo_f;
GS_OBJECT_STRUCT tfoot[4];
GS_OBJECT_STRUCT otfoot[4];
int to_kill_mode_f;
int killer_pause_count;
int victims_pause_count;
int shadow_objects;
int chain_objects;
int hair_objects;
int joy_crouch;
int joy_jump;
int joy_toggle;
GS_Object_Type attack_part;
int g_hit_part;
jump_info_tag Jump_Info[36];
int kill_done_f;
int kill_length;
int kill_anim_length;
int kill_rec_anim_length;
int kill_cam_length;
int kill_cam_counter;
char *kill_load_addr;
char *kill_rec_load_addr;
char *kill_rec_explode_load_addr;
char *kill_trig_load_addr;
char *kill_trig_rec_load_addr;
char *Kill_Chain_Addr;
int milestone_f;
int high_res;
int milestone_kill_f;
int dta_header_mismatch_f;
char *Camera_Load_Address;
int exbody_f;
int t_lf_bicep;
int t_lf_calf;
int t_lf_foot;
int t_lf_forearm;
int t_lf_hand;
int t_lf_thigh;
int t_rt_bicep;
int t_rt_calf;
int t_rt_foot;
int t_rt_forearm;
int t_rt_hand;
int t_rt_thigh;
int sparkx;
int sparky;
int sparkz;
int fadeCount;
int fadeLength;
int fade_f;
int fade_finish_f;
int explode_f;
int explodee;
int frame_skip;
int ai_temp;
int temp;
int temp2;
GS_Object_Type tsobject;
GS_Object_Type sub_object;
GS_Object_Type sub_object2;
anim_info_struct *anim_p_info[MAX_GAME_ANIMATIONS];
int start_hit;
int end_hit;
int hit_speed;
character_base_tag character_load_bases[MAX_OBJECT];
int no_kill_f;
int start_ai_on_f;
button_node_struct *combo_store[MAX_OBJECT][20];
int no_intro_f;
int iNo_Map_Camera_Intro_f;
unsigned char lightning_target_f;
short moves_to_anims[36][NUM_MOVES];
int fast_to_kills_f;
int g_Danger_Transition_f;
int frameNum;
button_node_tag *G_Initial_Practice_Node_p;
int Practice_Combo_Length;
int Practice_Move_Num;
int Practice_Buttons_Down;
int G_Dont_Face;
int G_Practice_No_Play_f;
int G_Practice_State;
int G_ai_hold_f;
int bad_button;
int bad_button_index;
int bad_button_count;
unsigned char hide_trigger_sound_f;
int font_loaded_f;
int button_store_ind;
short button_store[35];
int button_store_f;
unsigned char do_kill_f;
int flap_gravity;
int no_flaps_f;
int display_arena_f;
int G_Skin2_f;
int G_bits;
int G_Block_Once_count;
int G_no_ai_f;
int G_Skip_Frame;
int G_fast_to_matrix_f;
int gEvadeTimer;
int fast_to_final_kill_f;
int Living_Players;
int get_up_count;
int G_practice_controller2_f;
int G_Last_Victim;
int G_Last_Attacker;
int nosky_f;
int test_attack_delay_f;
int frontend_f;
int standalone_demo_f;
int bootstrap_demo_f;
int bootstrap_mode;
int bootstrap_timeout;
int bootstrap_music_track;
int pad_record_f;
int pad_playback_f;
int pad_buff_index[2];
int pad_buff_count;
int no_hit_sprite;
int iInfinite_Counters_f;
int G_Canned_Camera_Active;
float FAST_FALL_TRANSITION_HEIGHT;
int gDisplayMove;
int gMC_Checked_f;
int show_padd_f;
int gShowSuperNumbers_f;
int gInfiniteSupers_f;
int gSpecialRel1;
int gSpecialRel2;
int gSpecialRel3;
float g_collision_range;
float g_collision_y_range;
float g_collision_z_range;
float g_collision_dist_range;
int g_show_camera;
int gCurrentRound;
int gSkipOutro_f;
int demo_timeout;
int Total_Tracks;
int Play_FMV;
int gLegalScreen_started;
char gInfiniteTime;
int no_fx_called_f;
int G_No_Anim_Names_f;
int gAcademyShowScrollingText_f;
int gDebounce_f;
short gProfXSprite1;
short gProfXSprite2;
int Loading_Text_Ind;
int loading_bar_colour;
int Show_Loading_Text_Active_f;
short gStormBallHit_f;
int input_disabled;
int joypad;
int button_info;
int multitap;
PRACTICE_INFO gPracticeInfo;
NEW_GS_OBJECTS_DEF New_GS_Objects;
int gWins[MAX_PLAYERS];
int G_Match_Number;
int survival_info[10];
int Background_Number;
int Background_Sub_Number;
int skip_frame_f;
int g_Do_Ceiling_Collision;
int GAME_FPS;
GS_Object_Type *g_pTestSprite;
int blank_frame;
float gTest_xscroll;
float gTest_yscroll;

/*
================
FrameBasedTimerAdjust

Counts the timers of both characters down by one frame
================
*/
void FrameBasedTimerAdjust()
{
    int i;
    G_Object_Type *object_p = &G_Objects[1];

    for (i = 0; i < MAX_PLAYERS; i++)
    {
        if (object_p->damage_timer)
        {
            object_p->damage_timer -= 1;
        }

        if (object_p->empathy_timer)
        {
            object_p->empathy_timer -= 1;
        }

        if (object_p->reaction_counter_timer)
        {
            object_p->reaction_counter_timer -= 1;
        }

        object_p->collision_this_frame = 0;

        object_p++;
    }
}

/*
================
main_loop

Runs a fight, one frame each time round, until Exit_Set is set or the time of a demonstration is over
================
*/
void main_loop()
{
    while (Exit_Set == 0)
    {
        if (G_Objects[1].interrupt_jump_f || G_Objects[2].interrupt_jump_f)
        {
            G_Flags.Shadows.on = 0;
        }
        else
        {
            G_Flags.Shadows.on = 1;
        }

        Array_ProcessArrays();

        UpdatePadInfo();

        pxSoundUpdateSystem();

        UpdateArenaSFX(0);

        tgtSet_Background_Lighting_On_Characters();

        FrameBasedTimerAdjust();

        G_Objects[1].prevx = Spheres[0][0].x;
        G_Objects[1].prevz = Spheres[0][0].z;
        G_Objects[2].prevx = Spheres[1][0].x;
        G_Objects[2].prevz = Spheres[1][0].z;

        show_arena_objects();

        Check_For_Transition_On_Frame();

        ProcessTransitions(&G_Objects[2], &G_Objects[1]);

        if (G_Pal_Flag && loop % 6 == 0 && !CCC_p && intro_f == 0)
        {
            skip_frame_f = 1;
        }
        else
        {
            skip_frame_f = 0;
        }

        if ((intro_f == 0 || intro_ending_f) && gRoundEnd.step == 0)
        {
            Position_Camera2();
        }
        else
        {
            Reset_Canned_Camera();
        }

        Update_Presentation();
        Update_Story_Char_Select();
        Update_Nightcrawler_Level_4_Super(4, 0, 0, 0);

        if (check_bootstrap_timeout())
        {
            break;
        }

        loop++;
        g_game_frame_count++;

        G_Block_Once_count--;

        JoyPad_UpdateShockValues();

        if (hide.animate1 == 0)
        {
            Animate_All();
        }

        if (Menu_Flag)
        {
            if (Do_Main_Menu())
            {
                Exit_Set = 1;
                return;
            }
        }

        if (display_character_animations_f)
        {
            disp_ch_anims();
        }
        if (G_Flags2.show_animations)
        {
            int t;

            t = input_disabled;
            input_disabled = 0;
            Show_Animations();
            input_disabled = t;
        }
        else
        {
            if (hide.update == 0)
            {
                Update_Animations();
            }
            if (frame_skip && loop % frame_skip == 0)
            {
                if (hide.update == 0)
                {
                    Update_Animations();
                }
            }

            if (intro_f)
            {
                GameIntroduction();
            }
        }

        CheckForRoundEnd();
        {
            int i;

            if (intro_f == 0)
            {
                check_throw();

                if (hide.control == 0)
                {
                    Control();
                }

                if (G_Flags2.attack_distancing)
                {
                    G_Objects[2].current_move = ATTACK_MOVE;
                }
            }

            if (hide.animate2 == 0)
            {
                Animate_All();
            }
            tween_lock();

            if (G_Flags2.show_animations == 0)
            {
                if (hide.spheres == 0)
                {
                    Update_Collision_Spheres();
                }
                CheckParticleToParticleCollisions();

                // Each player is the first one in every second frame, so that none has an advantage
                if (loop & 1)
                {
                    for (i = 0; i < MAX_PLAYERS; i++)
                    {
                        if (G_Objects[i + 1].character_type != -1)
                        {
                            Do_Triggers(i);

                            Do_Hits(i);
                        }
                    }
                }
                else
                {
                    for (i = MAX_PLAYERS - 1; i >= 0; i--)
                    {
                        if (G_Objects[i + 1].character_type != -1)
                        {
                            Do_Triggers(i);

                            Do_Hits(i);
                        }
                    }
                }
            }

            if (G_Transition_f == 0 && G_Objects[1].interaction_f == 0 && G_Objects[2].interaction_f == 0)
            {
                for (i = 0; i < MAX_PLAYERS; i++)
                {
                    if (G_Objects[i + 1].character_type != -1)
                    {
                        check_perimeter(i);
                    }
                }
            }

            g_Do_Ceiling_Collision = 1;
            if (hide.animate3 == 0)
            {
                Animate_All();
            }
            g_Do_Ceiling_Collision = 0;

            if (G_Transition_f == 0)
            {
                if (hide.uncollide == 0)
                {
                    Uncollide();
                }
            }
        }

        EndRoundSequence();

        if (hide.effects == 0)
        {
            CheckForSMISuper();
            UpdateSMISuper();

            UpdateTransition();
        }

        if (Menu_Flag || G_Skip_Frame == 0 || loop % G_Skip_Frame != 0)
        {
            set_which_light();
        }

        if (hide.back == 0)
        {
            Update_Background(Background_Number);
        }

        if (intro_f == 0 && gRoundEnd.step == 0)
        {
            gpGamePhysic->UpdatePhysics();
            PhysicsModelsUpdate();
            FX_UpdateProjectileCollisions();
        }

        UpdateGameTasks(0);

        MeshAnim_Update();
        BeamSystem_Update();
        DT_Update_Danger_Transition();

        do_turning();
        Second_Canned_Camera2();

        New_Character_Facing();

        Draw_All();

        // For the developers: the right stick of the second controller stores a picture of the screen
        if (joypad_data.pad[1].R_Analog_X >= 251U)
        {
            tgtScreen_Capture(2);
        }
        if (joypad_data.pad[1].R_Analog_X < 10U)
        {
            tgtScreen_Capture(0);
        }
        if (joypad_data.pad[1].R_Analog_Y >= 251U)
        {
            tgtScreen_Capture(1);
        }

        Press_Start_To_Join(1);

        if (Check_Pause())
        {
            switch (params2.game_mode)
            {
            case GAME_MODE_STORY:
            case GAME_MODE_ARCADE:
            case GAME_MODE_VERSUS:
            case GAME_MODE_SURVIVAL:
                Update_Story_Continue(IGM_TYPE_PAUSE);

                break;
            case GAME_MODE_PRACTICE:
                Update_Story_Continue(IGM_TYPE_PAUSE);

                break;
            }
        }
        else
        {
            // Not in the first 60 frames
            static int iDelayed_Controller_Check = 60;

            iDelayed_Controller_Check--;
            if (iDelayed_Controller_Check < 0)
            {
                iDelayed_Controller_Check = 0;
            }

            if (no_intro_f == 0 && iDelayed_Controller_Check == 0)
            {
                Update_Story_Continue(IGM_TYPE_NO_CONTROLLER);
            }
        }
    }
}

/*
================
InitialiseGameArrays

Sets up the array of the objects that aren't characters
================
*/
void InitialiseGameArrays()
{
    New_GS_Objects.gs_objects = GS_Objects;

    Array_Initialise(&New_GS_Objects, 250, sizeof(GS_Object_Type), 1, GS_Object_Destructor);

    MeshAnim_ArrayInit();
}

/*
================
GetCharacterArenaStartSubObjectID

Returns the number of the arena's chunk where a player starts in this part of the arena, or -1 when there is none. iPlayerID is 0 or 1
================
*/
int GetCharacterArenaStartSubObjectID(int iPlayerID, int iSubArena)
{
    int iVar;
    int iVarCount = gpVarLink->m_iVarCount[PMEVAR_CHARACTERSTART];
    int iStartFlags;
    int iAreaMask;
    int iSubObject;
    VarList_CharStart *pCharStarts;

    iSubObject = -1;

    pCharStarts = (VarList_CharStart *) gpVarLink->m_pVarLists[PMEVAR_CHARACTERSTART];

    if (iPlayerID == 0)
    {
        iAreaMask = 1 << (iSubArena * 2);
    }
    else
    {
        iAreaMask = 2 << (iSubArena * 2);
    }

    for (iVar = 0; iVar < iVarCount; iVar++, pCharStarts++)
    {
        // The flags as one number: two bits for each part of the arena, one for each player
        iStartFlags = *(int *) &pCharStarts->iStartFlags;

        if (iStartFlags & iAreaMask)
        {
            iSubObject = pCharStarts->iChunkIndex;
        }
    }

    return iSubObject;
}

/*
================
FindStartPoints

Writes the numbers of the chunks where the two players start in the current part of the arena to *pos1 and *pos2. One without a start stays as it is
================
*/
void FindStartPoints(int *pos1, int *pos2)
{
    int iVar;
    int iVarCount = gpVarLink->m_iVarCount[PMEVAR_CHARACTERSTART];
    VarList_CharStart *pCharStarts = (VarList_CharStart *) gpVarLink->m_pVarLists[PMEVAR_CHARACTERSTART];
    int iStartFlags;
    int iAreaMaskP1;
    int iAreaMaskP2;

    iAreaMaskP1 = 1 << (Background_Sub_Number * 2);
    iAreaMaskP2 = 2 << (Background_Sub_Number * 2);

    for (iVar = 0; iVar < iVarCount; iVar++, pCharStarts++)
    {
        // The flags as one number: two bits for each part of the arena, one for each player
        iStartFlags = *(int *) &pCharStarts->iStartFlags;

        if (iStartFlags & iAreaMaskP1)
        {
            *pos1 = pCharStarts->iChunkIndex;
        }
        else if (iStartFlags & iAreaMaskP2)
        {
            *pos2 = pCharStarts->iChunkIndex;
        }
    }
}

/*
================
SetCharacterPositions

Puts both characters at the start points of the current part of the arena. Without flag only their height is set; with it they also face each other,
and the camera looks at them from the side
================
*/
void SetCharacterPositions(int flag)
{
    float ang;
    pxVec4f point_vec;
    G_Object_Type *arena_p;
    G_Object_Type *player1_p;
    G_Object_Type *player2_p;
    int iSubObjectP1 = -1;
    int iSubObjectP2 = -1;

    arena_p = G_Objects;
    player1_p = &G_Objects[1];
    player2_p = &G_Objects[2];

    FindStartPoints(&iSubObjectP1, &iSubObjectP2);

    player1_p->floating = 0;
    player2_p->floating = 0;

    if (iSubObjectP1 != -1)
    {
        tgtGet_Sub_Object_Position(arena_p, &sub_object, iSubObjectP1, 0, 0, 0);

        if (flag)
        {
            player1_p->x = sub_object.x;
            player1_p->z = sub_object.z;
        }

        player1_p->y = sub_object.y;

        player1_p->floor_height = sub_object.y;
    }
    else
    {
        player1_p->x = 0.0f;
        player1_p->y = 0.0f;
        player1_p->z = 5000.0f;
        player1_p->floor_height = 0.0f;
    }

    player1_p->prevx = player1_p->x;
    player1_p->prevz = player1_p->z;

    if (iSubObjectP2 != -1)
    {
        tgtGet_Sub_Object_Position(arena_p, &sub_object, iSubObjectP2, 0, 0, 0);

        if (flag)
        {
            player2_p->x = sub_object.x;
            player2_p->z = sub_object.z;
        }
    }
    else
    {
        player2_p->x = 0.0f;
        player2_p->z = 5000.0f;
    }

    player2_p->prevx = player2_p->x;
    player2_p->prevz = player2_p->z;

    player2_p->y = player1_p->y;
    player2_p->floor_height = player1_p->floor_height;

    if (flag)
    {
        for (int i = 0; i < MAX_PLAYERS; i++)
        {
            tgtAnimate_Object((tgt_Object_Type *) &G_Objects[i + 1]);
        }

        Update_Collision_Spheres();

        player1_p->yr = GetFaceCharacterAngle(player1_p->object_number, player2_p->object_number);

        if (player1_p->yr > 2048.0f)
        {
            player1_p->yr -= 4096.0f;
        }
        else if (player1_p->yr < -2048.0f)
        {
            player1_p->yr += 4096.0f;
        }

        player2_p->yr = fmodf(player1_p->yr + 2048.0f, 4096.0f);

        if (player2_p->yr > 2048.0f)
        {
            player2_p->yr -= 4096.0f;
        }
        else if (player2_p->yr < -2048.0f)
        {
            player2_p->yr += 4096.0f;
        }
    }

    campos_init = -1;
    target_angle = 0.0f;

    if (flag)
    {
        ang = player1_p->yr + 3072.0f;

        if (ang > 2048.0f)
        {
            ang -= 4096.0f;
        }
        else if (ang < -2048.0f)
        {
            ang += 4096.0f;
        }

        pxMath_SetFVector(point_vec, 0.0f, 0.0f, 2000.0f, 0.0f);

        OldRotate2DCoords(ang, point_vec, point_vec);

        G_Camera.x = point_vec[0];
        G_Camera.z = point_vec[2];

        G_Camera.x += (player1_p->x + player2_p->x) / 2.0f;
        G_Camera.z += (player1_p->z + player2_p->z) / 2.0f;

        G_Camera.yr = ang + 2048.0f;

        if (G_Camera.yr > 2048.0f)
        {
            G_Camera.yr -= 4096.0f;
        }
        else if (G_Camera.yr < -2048.0f)
        {
            G_Camera.yr += 4096.0f;
        }
    }

    G_Camera.floor_height = (player1_p->floor_height + player2_p->floor_height) / 2.0f;
}

/*
================
GameMain

The whole game: front end, loading, fight, what follows from its result, and again from the start. Returns when Exit_Set is set after the front end
or after loading
================
*/
void GameMain()
{
    int i;
    G_Object_Type *object_p;

    InitialiseVRAMDataBlocks();

    InstallFont();

    G_Pal_Flag = 0;
    GAME_FPS = 60;

    pxSoundSetMode(params2.audio_mode);

    pxSoundMasterVolume(100);

    pxSoundUpdateSystem();

    font_loaded_f = 0;
    gMC_Checked_f = 0;

    G_Objects[1].object_number = 1;
    G_Objects[2].object_number = 2;
    G_Objects[3].object_number = 3;
    G_Objects[4].object_number = 4;

    demo_timeout = 30;

    Set_Flags();

    if (frontend_f)
    {
        params2.game_mode = GAME_MODE_FRONTEND;
    }
    init_rand();

    // second_game_f says how the next fight begins: 0 through the front end, 1 all data is loaded, 2 with the data that is there, 4 with two other
    // characters, 5 with another opponent, 6 with another character for the player
    do
    {
        if (second_game_f != 2 && second_game_f != 4 && second_game_f != 5 && second_game_f != 6)
        {
            Initialized_Info.number_of_animations = 0;

            for (i = 0; i < MAX_PLAYERS; i++)
            {
                unload_events(G_Objects[i + 1].character_type);
                clear_main_nodes(G_Objects[i + 1].character_type);
            }

            unload_nodes();
        }

        tgtSetScreenPos((short) params2.screen_x, (short) params2.screen_y);

        if (frontend_f && second_game_f == 0)
        {
            SetDisplayEnvironment();

            Exit_Set = 0;

            gClearBackgroundEachFrame = 1;
            G_Flags.Visibility = 0;

            if (params2.game_mode)
            {
                FreeAllObjects();
            }

            frontend();
            G_Flags.Visibility = 1;

            if (Exit_Set)
            {
                break;
            }
            sort_survival_order();

            RandomizeArenaTbl();
            memset(survival_info, 0, sizeof(survival_info));
            G_Match_Number = 0;
            arcade_continued_f = 0;
            Play_FMV = 0;
            gInfiniteSupers_f = 0;

            Hide_Panel_f = 0;
            G_Flags2.block_disable = 0;
            G_Flags2.block_type = 0;
            ResetComboCounter();
            ResetComboRating();

            G_Objects[1].test_state = 0;
            G_Objects[2].test_state = 0;

            BeamSystem_UnInitialize();
            EffectSystem_UnInitialize();

            second_game_f = 1;

            FreeAllObjects();
        }

        switch (second_game_f)
        {
            int iCharType;

        case 4:
            iCharType = params2.param_player_info[human_player - 1].character_type;
            LoadNewCharacterData(human_player - 1, iCharType);

            iCharType = params2.param_player_info[dummy_player - 1].character_type;
            LoadNewCharacterData(dummy_player - 1, iCharType);
            second_game_f = 2;

            break;
        case 5:
            iCharType = params2.param_player_info[dummy_player - 1].character_type;
            LoadNewCharacterData(dummy_player - 1, iCharType);
            second_game_f = 2;

            break;
        case 6:
            iCharType = params2.param_player_info[human_player - 1].character_type;
            LoadNewCharacterData(human_player - 1, iCharType);
            second_game_f = 2;

            break;
        }

        if (second_game_f != 2)
        {
            SetGamePlayParamAndGlobal();

            set_arena_num_rounds();

            set_round_length();

            if (params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE)
            {
                practice_player = human_player - 1;
                practice_opponent = dummy_player - 1;

                for (i = 0; i < MAX_PLAYERS; i++)
                {
                    combo_index[i] = 0;
                    combo_sindex[i] = 0;
                    combo_buttons[i] = NULL;
                    combo_names[i] = NULL;
                }

                if (params2.param_player_info[practice_player].vibration_f)
                {
                    active_shock = 1 << practice_player;
                }
                else
                {
                    active_shock = 0;
                }
                G_Flags2.block_disable = 1 << practice_player;
            }

            if (frontend_f == 0)
            {
                Local_Select_Arena_and_Characters();

                params2.effect_vol = g_sAudioSettingInfo.iSoundVol[0];
                params2.music_vol = g_sAudioSettingInfo.iSoundVol[1];
                params2.audio_mode = g_sAudioSettingInfo.iSoundType;
            }

            switch (second_game_f)
            {
            case 1:
                InitGeneralGameData();

                Load_Data_For_Game();

                RemoveLoadingScreenUpdate();

                if (params2.game_mode == GAME_MODE_STORY)
                {
                    pxSoundStreamVolume(params2.music_vol);

                    pxSoundUpdateSystem();

                    StoryIntroMoviePlay(G_Match_Number);
                }
                break;
            default:
                InitGeneralGameData();
                Load_Data_For_Game();
                break;
            }

            if (Exit_Set)
            {
                break;
            }

            InitialiseGameData();
            InitFadeObject();
            InitWideScreenObjects();

            InitPanel();
            Init_Presentation();

            init_opps();

            Animate_All();

            if (G_fast_to_matrix_f)
            {
                G_Objects[1].lives = 120;
                G_Objects[2].lives = 120;
                G_Objects[3].lives = 120;
                G_Objects[4].lives = 120;
            }

            if (fast_to_final_kill_f)
            {
                G_Objects[1].lives = 1;
                G_Objects[2].lives = 1;
            }

            if (params2.game_mode == GAME_MODE_PRACTICE || params2.game_mode == GAME_MODE_ACADEMY)
            {
                LoadPracticeData();
            }
            Show_Loading_Text_Active_f = 0;

            InitArenaSound();
        }

        if (no_intro_f == 0)
        {
            intro_f = 1;
        }
        G_Objects[2].flipped_f = 1;

        SetDisplayEnvironment();

        input_disabled = 0;
        gCurrentRound = 0;
        shock_override = 0;
        loop = 40;
        frame_skip = 0;

        SetCharacterPositions(1);

        EffectSystem_Initialize();
        BeamSystem_Initialize();

        gpGamePhysic->ResetBrokenObjects();

        gpGamePhysic->ResetBrokenObjects();

        ResetTransitionInstanceFlags();

        pxSoundSetMode(params2.audio_mode);

        pxSoundEffectVolume(params2.effect_vol);

        printf("Memory High Low Free %dk\n", Memory_Available(LOW_MEM) / 1024);

        printf("Memory Arena    Free %dk\n", Memory_Available(USER1_MEM) / 1024);
        printf("Memory P1       Free %dk\n", Memory_Available(USER2_MEM) / 1024);
        printf("Memory P2       Free %dk\n", Memory_Available(USER3_MEM) / 1024);

        pxSoundStreamMedia(Media_CD);

        pxSoundInitStreamSystem();

        pxSoundStreamVolume(params2.music_vol);

        pxSoundPlayStream(arena_music[Background_Number - FIRST_ARENA]);

        pxSoundLoopStream(1);

        gPacketInvalidate = 1;

        RemoveLoadingScreenUpdate();

        gClearBackgroundEachFrame = 1;

        main_loop();

        pxSoundUnInitStreamSystem();

        pxSoundStopAllVoices();

        pxSoundUpdateSystem();

        JoyPad_StopAllShocks();

        G_Match_Number++;

        if (params2.game_mode != GAME_MODE_PRACTICE)
        {
            second_game_f = 1;
        }

        skip_frame_f = 0;

        // How it goes on after the fight. Exit_Set is 1 when the player has left it
        switch (params2.game_mode)
        {
        case GAME_MODE_FRONTEND:
            second_game_f = 0;

            DeInitGeneralGameData();
            break;
        case GAME_MODE_DEMO:
            if (Exit_Set != 1)
            {
                demo_timeout = 5;
            }
            else
            {
                demo_timeout = 30;
            }
            second_game_f = 0;

            break;
        case GAME_MODE_PRACTICE:
            // 5: practice goes on with another character or arena, and second_game_f is set already
            if (Exit_Set == 5)
            {
                if (second_game_f == 1)
                {
                    DeInitGeneralGameData();
                }
                else
                {
                    PartialGameDataReset();
                }
            }
            else
            {
                second_game_f = 0;
                DeInitGeneralGameData();
            }

            break;
        case GAME_MODE_ACADEMY:
        case 10:    // back to the title
            second_game_f = 0;
            DeInitGeneralGameData();

            break;
        case GAME_MODE_VERSUS:
            if (Exit_Set == 1)
            {
                second_game_f = 0;

                DeInitGeneralGameData();
            }
            else
            {
                // BUG: char_info has 10 entries, too few for the characters from number 20 on
                for (i = 0; i < MAX_PLAYERS; i++)
                {
                    params2.char_info[(short) (G_Objects[i + 1].character_type / 2)].versus_matches++;
                }

                // BUG: after a draw winner is -1. It is tested only below
                params2.param_player_info[gRoundEnd.winner].versus_consecutive_wins++;
                params2.param_player_info[1 - gRoundEnd.winner].versus_consecutive_wins = 0;

                if (gRoundEnd.winner != -1)
                {
                    params2.char_info[(short) (G_Objects[gRoundEnd.winner + 1].character_type / 2)].versus_wins++;
                    params2.char_info[(short) (G_Objects[2 - gRoundEnd.winner].character_type / 2)].versus_losses++;
                    gWins[gRoundEnd.winner]++;
                }

                if (g_sInGameMenuInfo.iInGameSelect == 11 || g_sInGameMenuInfo.iInGameSelect == 12)
                {
                    second_game_f = 0;

                    DeInitGeneralGameData();
                }
                else
                {
                    Background_Sub_Number = params2.arena_sub_type;
                    Visibility_Sub_Number = Background_Sub_Number;

                    second_game_f = 2;
                }
            }

            break;
        case GAME_MODE_SURVIVAL:
            if (Exit_Set == 1)
            {
                second_game_f = 0;

                DeInitGeneralGameData();
            }
            else
            {
                if (gRoundEnd.winner == -1 || params2.param_player_info[gRoundEnd.winner].computer_f)
                {
                    second_game_f = 0;

                    DeInitGeneralGameData();
                }
                else
                {
                    if (gRoundEnd.winner == human_player - 1)
                    {
                        Update_Survival_Progression();

                        second_game_f = 5;
                        PartialGameDataReset();

                        if (G_Match_Number >= 20)
                        {
                            UnLockChar(0x200000);
                        }

                        if (G_Match_Number >= 30)
                        {
                            UnLockSkin(2);
                        }
                    }
                }
            }
            break;
        case GAME_MODE_ARCADE:
            if (Exit_Set == 1)
            {
                second_game_f = 0;

                DeInitGeneralGameData();
            }
            else
            {
                if (gRoundEnd.winner == -1 || params2.param_player_info[gRoundEnd.winner].computer_f)
                {
                    if (g_sInGameMenuInfo.iInGameSelect == 12)
                    {
                        second_game_f = 0;

                        DeInitGeneralGameData();
                    }
                    else
                    {
                        G_Match_Number--;
                        arcade_continued_f = 1;
                        second_game_f = 2;
                    }
                }
                else
                {
                    if (G_Match_Number >= 50)
                    {
                        second_game_f = 0;

                        DeInitGeneralGameData();

                        WaitForAFrame();

                        PlayArcadeWinningSequnece(G_Objects[human_player].character_type);

                        UnLockSkin(2);
                    }
                    else
                    {
                        Update_Arcade_Progression();

                        if (Is_New_Arcade_Map())
                        {
                            second_game_f = 1;
                            DeInitGeneralGameData();
                        }
                        else
                        {
                            second_game_f = 5;
                            PartialGameDataReset();
                        }
                    }
                }
            }
            break;
        case GAME_MODE_STORY:
            if (Exit_Set == 1)
            {
                second_game_f = 0;

                DeInitGeneralGameData();

                params2.game_mode = 10;
            }
            else
            {
                if (gRoundEnd.winner == -1 || params2.param_player_info[gRoundEnd.winner].computer_f)
                {
                    if (g_sInGameMenuInfo.iInGameSelect == 12)
                    {
                        second_game_f = 0;

                        DeInitGeneralGameData();

                        params2.game_mode = 2;
                    }
                    else
                    {
                        G_Match_Number--;
                        arcade_continued_f = 1;
                        second_game_f = 2;

                        PartialGameDataReset();
                    }
                }
                else
                {
                    // The story ends after two fights, so the number 25 below is never reached
                    if (G_Match_Number >= 2)
                    {
                        second_game_f = 0;

                        StoryOutroMoviePlay(G_Match_Number - 1);

                        DeInitGeneralGameData();

                        params2.game_mode = 2;

                        break;
                    }

                    if (G_Match_Number == 25)
                    {
                        Play_FMV = 1;

                        second_game_f = 0;

                        DeInitGeneralGameData();

                        WaitForAFrame();

                        StoryOutroMoviePlay(G_Match_Number - 1);

                        params2.game_mode = 10;
                    }
                    else
                    {
                        if (isStory_Timed_Survival_End(G_Match_Number - 1))
                        {
                            second_game_f = 5;
                            PartialGameDataReset();

                            G_Match_Number--;
                        }
                        else
                        {
                            int iOpp;
                            int iChar;

                            second_game_f = 2;

                            WaitDMA();

                            StoryOutroMoviePlay(G_Match_Number - 1);

                            UpdateStoryProgression(G_Match_Number);

                            is_Char_Same_As_Opp();

                            setStoryCharParam();

                            iOpp = GetStoryOpp();

                            if (!isCharEnable(iOpp))
                            {
                                params2.param_player_info[dummy_player - 1].character_type = 0;
                                second_game_f = 5;

                                PartialGameDataReset();
                            }

                            iChar = GetStoryChar();

                            if (!isCharEnable(iChar))
                            {
                                params2.param_player_info[human_player - 1].character_type = 0;
                                second_game_f = 4;

                                PartialGameDataReset();
                            }

                            if (isStoryNewOpp())
                            {
                                second_game_f = 5;

                                PartialGameDataReset();
                            }

                            if (isStoryNewChar())
                            {
                                second_game_f = 4;

                                PartialGameDataReset();
                            }

                            if (isStoryNewArena())
                            {
                                second_game_f = 1;
                                DeInitGeneralGameData();
                            }
                        }
                    }
                }
            }
            break;
        }
        Exit_Set = 0;

        object_p = &G_Objects[1];

        for (i = 0; i < MAX_PLAYERS; i++, object_p++)
        {
            if (object_p->character_type == -1)
            {
                continue;
            }
            InitCharacter(object_p, i);
            Initialise_Per_Limb(object_p);
        }

        ClearAllFX();
    }
    while (Exit_Set == 0);

    WaitForAFrame();
}

/*
================
dbgObeyDebugInput

For the developers: the right stick pressed plays the next music. With L1 and L2 held, select leaves the fight, and up and down go to the next part of
the arena. Nothing calls it
================
*/
static void dbgObeyDebugInput()
{
    if (joypad_data.general.debounced & SCE_PADj)
    {
        static int stream = 0;

        pxSoundPlayStream(arena_music[stream]);

        stream = (stream + 1) % 8;
    }

    if ((joypad_data.general.raw & (SCE_PADL1 | SCE_PADL2)) == (SCE_PADL1 | SCE_PADL2))
    {
        if (joypad_data.general.debounced & SCE_PADselect)
        {
            Exit_Set = 1;
        }

        if (joypad_data.general.debounced & (SCE_PADLup | SCE_PADLdown))
        {
            if (joypad_data.general.debounced & SCE_PADLup)
            {
                Background_Sub_Number++;

                gpGamePhysic->ResetBrokenObjects();

                ResetTransitionInstanceFlags();

                // The arenas have between two and five parts
                switch (Background_Number)
                {
                case 4:
                    if (Background_Sub_Number >= 3)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                case 5:
                    if (Background_Sub_Number >= 4)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                case 6:
                    if (Background_Sub_Number >= 5)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                case 7:
                    if (Background_Sub_Number >= 3)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                case 8:
                    if (Background_Sub_Number >= 3)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                case 9:
                    if (Background_Sub_Number >= 3)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                case 10:
                    if (Background_Sub_Number >= 2)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                case 11:
                    if (Background_Sub_Number >= 3)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                case 12:
                    if (Background_Sub_Number >= 3)
                    {
                        Background_Sub_Number = 0;
                    }

                    break;
                }
            }

            if (joypad_data.general.debounced & SCE_PADLdown)
            {
                Background_Sub_Number--;

                gpGamePhysic->ResetBrokenObjects();

                ResetTransitionInstanceFlags();

                if (Background_Sub_Number < 0)
                {
                    switch (Background_Number)
                    {
                    case 4:
                        Background_Sub_Number = 2;

                        break;
                    case 5:
                        Background_Sub_Number = 3;

                        break;
                    case 6:
                        Background_Sub_Number = 4;

                        break;
                    case 7:
                        Background_Sub_Number = 2;

                        break;
                    case 8:
                        Background_Sub_Number = 2;

                        break;
                    case 9:
                        Background_Sub_Number = 2;

                        break;
                    case 10:
                        Background_Sub_Number = 1;

                        break;
                    case 11:
                        Background_Sub_Number = 2;

                        break;
                    case 12:
                        Background_Sub_Number = 2;

                        break;
                    }
                }
            }

            SetCharacterPositions(1);

            tgtResetHairAndCloth();
            Visibility_Sub_Number = Background_Sub_Number;
        }
    }

    return;
}

/*
================
SetGamePlayParamAndGlobal

Sets the fight up as the player chose it in the front end: who plays which character, the arena, and what the mode needs
================
*/
void SetGamePlayParamAndGlobal()
{
    int i;
    G_Object_Type *object_p;

    // In the demonstration the computer plays both characters
    if (params2.game_mode == GAME_MODE_DEMO)
    {
        params2.param_player_info[0].character_type = rand_pete() % 10 * 2;
        params2.param_player_info[1].character_type = rand_pete() % 10 * 2;
        params2.param_player_info[0].subtype = rand_pete() & 1;
        params2.param_player_info[1].subtype = rand_pete() & 1;

        params2.param_player_info[0].computer_f = 1;
        params2.param_player_info[1].computer_f = 1;
        G_Objects[1].difficulty = 1;
        G_Objects[2].difficulty = 1;
        G_Match_Number = 7;
    }

    object_p = &G_Objects[1];
    active_shock = 0;

    for (i = 0; i < MAX_PLAYERS; i++, object_p++)
    {
        if (params2.param_player_info[i].character_type == -1)
        {
            continue;
        }
        if (params2.param_player_info[i].computer_f == 0)
        {
            object_p->human_f = 1;

            human_player = i + 1;

            if (params2.param_player_info[i].vibration_f && params2.game_mode != GAME_MODE_DEMO)
            {
                active_shock |= 1 << i;
            }
        }
        else
        {
            dummy_player = i + 1;

            if (params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE)
            {
                object_p->human_f = 1;
            }
            else
            {
                object_p->human_f = 0;
            }

            if (params2.game_mode == GAME_MODE_STORY && isStoryOppAIOff())
            {
                object_p->human_f = 1;
            }
        }

        Update_AI_Character(i);
    }

    if (dummy_player == 0)
    {
        dummy_player = 3 - human_player;
    }

    if (params2.game_mode == GAME_MODE_ARCADE)
    {
        Init_Arcade_Progression();
    }

    if (params2.game_mode == GAME_MODE_SURVIVAL)
    {
        Init_Survival_Progression();
    }

    if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        short subSelected;      // never read
        int padd;

        subSelected = 0;

        gPracticeInfo.fullSupers = 0;
        gPracticeInfo.action = 0;
        gPracticeInfo.block = 0;
        gPracticeInfo.display = 0;

        gDisplayMove = 1;

        Update_Joysticks(9);
        padd = Read_Joystick(human_player - 1, 9);

        if ((padd & SCE_PADLleft) || (padd & SCE_PADLright) || (padd & SCE_PADRleft))
        {
            subSelected = 1;
        }

        if (g_Con.Practice.iReload_From_Menu_f == 0)
        {
            params2.arena_type = 7;     // the danger room
            params2.arena_sub_type = 0;
        }
        else
        {
            g_Con.Practice.iReload_From_Menu_f = 0;
        }
    }

    if (params2.game_mode == GAME_MODE_STORY)
    {
        gNumOfRounds = Get_Story_Rounds(G_Match_Number);
        {
            int iOpp;
            int iChar;

            iOpp = GetStoryOpp();
            if (!isCharEnable(iOpp))
            {
                params2.param_player_info[dummy_player - 1].character_type = 0;
            }

            iChar = GetStoryChar();
            if (!isCharEnable(iChar))
            {
                params2.param_player_info[human_player - 1].character_type = 0;
            }
        }
    }

    i = 1;
    G_Objects[i].character_type = params2.param_player_info[i - 1].character_type;
    G_Objects[i].character_sub_type = params2.param_player_info[i - 1].subtype;
    i++;
    G_Objects[i].character_type = params2.param_player_info[i - 1].character_type;
    G_Objects[i].character_sub_type = params2.param_player_info[i - 1].subtype;
    i++;

    while (i < MAX_OBJECT)
    {
        G_Objects[i].character_type = -1;
        i++;
    }
    i++;

    Background_Number = params2.arena_type;
    if (Background_Number < FIRST_ARENA)
    {
        Background_Number = FIRST_ARENA;
    }
    Background_Sub_Number = params2.arena_sub_type;
    Visibility_Sub_Number = Background_Sub_Number;

    int value;

    if (params2.game_mode == GAME_MODE_ARCADE || params2.game_mode == GAME_MODE_SURVIVAL)
    {
        int iDiff;      // never read

        value = params2.game_difficult;

        switch (value)
        {
        case 0:
            iDiff = 0;
            break;
        case 1:
            iDiff = 1;
            break;
        case 2:
            iDiff = 2;
            break;
        default:
            iDiff = 0;
        }

        Update_AI_Character(dummy_player - 1);
    }
}

/*
================
New_Character_Facing

Keeps a character in a move with hard_line_f turned to that move's angle, but not while it is hit, falls or lies on the floor
================
*/
void New_Character_Facing()
{
    if (G_Flags2.show_animations)
    {
        return;
    }

    if (G_Objects[1].hard_line_f && G_Objects[1].current_move != RECOIL_MOVE && G_Objects[1].current_move != FALL_MOVE
            && G_Objects[1].current_move != LIE_MOVE)
    {
        G_Objects[1].yr = G_Objects[1].hard_object_angle;
    }

    if (G_Objects[2].hard_line_f && G_Objects[2].current_move != RECOIL_MOVE && G_Objects[2].current_move != FALL_MOVE
            && G_Objects[2].current_move != LIE_MOVE)
    {
        G_Objects[2].yr = G_Objects[2].hard_object_angle;
    }
}
