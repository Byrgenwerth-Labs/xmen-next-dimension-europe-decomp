// Written by tools/extract.py from the American build's records and the tables in config/. Do not edit.
#ifndef GLOBALS_H
#define GLOBALS_H

#include "types.h"

// XMen3/SOURCE/Gamecode/AI.cpp
extern char *pcFileName[20];
extern char *pcDiff_FileName[13];
extern char *pcAI_Char_Name[25];
extern int Null_Sequence[2];
extern int Seq_Crouch[2];
extern int Seq_Block[2];
extern int Seq_Block_High[2];
extern int Seq_Counter[2];
extern int Seq_Idle[2];
extern int Seq_Throw[4];
extern int Seq_B_Throw[2];
extern int Seq_Jump_Front[2];
extern int Seq_Jump_Back[2];
extern int Seq_Jump_Up[2];
extern int Seq_Dash_Front[8];
extern int Seq_Dash_Back[8];
extern int Seq_Step_Left[4];
extern int Seq_Step_Right[4];
extern int Seq_Walk_Front[2];
extern int Seq_Walk_Back[2];
extern int Seq_Walk_Left[2];
extern int Seq_Walk_Right[2];
extern int Seq_Fly[2];
extern int Seq_s[2];
extern int Seq_a[2];
extern int Seq_x[2];
extern int Seq_o[2];
extern int Seq_spa[2];
extern int Seq_xpo[2];
extern int Seq_apx[2];
extern int Seq_f_s[4];
extern int Seq_f_a[4];
extern int Seq_f_x[4];
extern int Seq_f_o[4];
extern int Seq_b_s[4];
extern int Seq_b_a[4];
extern int Seq_b_x[4];
extern int Seq_b_o[4];
extern int Seq_bf_s[6];
extern int Seq_bf_a[6];
extern int Seq_bf_x[6];
extern int Seq_bf_o[6];
extern int Seq_bf_spa[6];
extern int Seq_bf_xpo[6];
extern int Seq_fb_s[6];
extern int Seq_fb_a[6];
extern int Seq_fb_x[6];
extern int Seq_fb_o[6];
extern int Seq_fb_spa[6];
extern int Seq_fb_xpo[6];
extern int Seq_ff_s[8];
extern int Seq_ff_a[8];
extern int Seq_ff_x[8];
extern int Seq_ff_o[8];
extern int Seq_ff_spa[8];
extern int Seq_ff_xpo[8];
extern int Seq_bb_s[8];
extern int Seq_bb_a[8];
extern int Seq_bb_x[8];
extern int Seq_bb_o[8];
extern int Seq_bb_spa[8];
extern int Seq_bb_xpo[8];
extern int Seq_qcf_s[8];
extern int Seq_qcf_a[8];
extern int Seq_qcf_x[8];
extern int Seq_qcf_o[8];
extern int Seq_qcf_spa[8];
extern int Seq_qcf_xpo[8];
extern int Seq_qcb_s[8];
extern int Seq_qcb_a[8];
extern int Seq_qcb_x[8];
extern int Seq_qcb_o[8];
extern int Seq_qcb_spa[8];
extern int Seq_qcb_xpo[8];
extern int Seq_d_s[4];
extern int Seq_d_a[4];
extern int Seq_d_x[4];
extern int Seq_d_o[4];
extern int Seq_df_s[4];
extern int Seq_df_a[4];
extern int Seq_df_x[4];
extern int Seq_df_o[4];
extern int Seq_db_s[4];
extern int Seq_db_a[4];
extern int Seq_db_x[4];
extern int Seq_db_o[4];
extern int Seq_ws_s[6];
extern int Seq_ws_a[6];
extern int Seq_ws_x[6];
extern int Seq_ws_o[6];
extern int Seq_sss[10];
extern int Seq_aaa[10];
extern int Seq_ooo[10];
extern int Seq_xxx[10];
extern int Seq_f_ss[8];
extern int Seq_f_aa[8];
extern int Seq_f_xx[8];
extern int Seq_f_oo[8];
extern int Seq_ff_ss[12];
extern int Seq_ff_aa[12];
extern int Seq_ff_xx[12];
extern int Seq_ff_oo[12];
extern my_Sequence_Container g_Single_Seq[102];
extern my_AI_Container AI[2];
extern my_Sequence_Container g_Gen_Seq[2][102];
extern int g_iTest_Rec_f;
extern AI_DIFF g_Diff_Global;
extern AI_DIFF g_Diff_Stage;

// XMen3/SOURCE/Gamecode/Anim.cpp
extern int slomo_f;
extern int AIR_COMBO_PELVIS_OFFSET;
extern int abs_to_rel_anim[3705];
extern int temp_xr;
extern int temp_yr;
extern int temp_zr;

// XMen3/SOURCE/Gamecode/Animtrig.cpp
extern int trig_last_frame[2];
extern int XAWhenFreePlay;
extern int XAWaitingForFreeStarted;
extern int right_left_flip[23];
extern int show_anim_once_f;

// XMen3/SOURCE/Gamecode/arcade.cpp
extern _BOSS_MATCH g_Boss_Match[25];
extern PRESS_START_TAUNT g_Start_Taunt;
extern ARCADE_MATCH_LIST g_AC_Match;

// XMen3/SOURCE/Gamecode/Async.cpp
extern int init_stuff_f;
extern int loading_flag;
extern unsigned short intro_camera_list[9];
extern short arena_events_list[9];
extern short arena_event_ptr_list[9];
extern short arena_sets_list[9];
extern short arena_anim_list[9];
extern CHARACDEF charac_data_list[25];
extern ASYNC_FILEDEF_tag files_to_load[32];
extern ASYNC_FILEDEF *loading_file;
extern int load_sound_count;
extern int load_anims_count;
extern int loading_state;
extern int load_length;
extern int clut_offset_store;
extern LOAD_SOUND_DEF load_sound_info[4];
extern LOAD_ANIMS_DEF load_anims_info[4];

// XMen3/SOURCE/Gamecode/Backgrnd.cpp
extern char gArenaNoClip_f;
extern struct_light G_Lights_XMansion[5];
extern struct_light G_Lights_Eygpt[5];
extern struct_light G_Lights_Morlock[5];
extern struct_light G_Lights_Default[5];
extern int viewing_arc;
extern int numOfArenaSubs;

// XMen3/SOURCE/Gamecode/beamsystem.cpp
extern int ollie_test;
extern BEAM_ARRAY_DEF_t g_BeamArray;
extern int g_nNumBeams;

// XMen3/SOURCE/Gamecode/camera.cpp
extern int G_Bens_Hack_f;
extern pxVec4f g_vecRealdown;
extern GAME_CAM_DEF camera_info;
extern int furthest_obj;
extern float lastcentx;
extern float lastcentz;
extern float focusx;
extern float focusy;
extern float focusz;
extern int campos_init;
extern float game_camera_height;
extern float x_base;
extern int G_Free_Camera;
extern int world_coords;
extern char *debug_trans_text[160];
extern int shake_frame_delay;
extern tgt_Object_Type G_Camera;
extern int camera_target_yy;
extern int G_No_Canned_Camera_f;
extern int within_limits;
extern CAMERA_INTERACTION_DEF interaction_info;
extern float target_angle;
extern char *CCC_p;
extern int furthest_opp;
extern int focus_count;
extern char excluded[2];
extern float target_xpos;
extern float target_ypos;
extern float target_zpos;
extern float target_yrot;
extern float target_dist;
extern GS_OBJECT_STRUCT sub_pelvis[3];
extern int camera_effect_adjust_y;
extern CAMINFO camera_target;
extern float absolute_angle;
extern int cam;
extern int cam_frame;
extern float y_base;
extern float z_base;
extern int dir_base;
extern int G_Canned_Camera_Animation;
extern G_Object_Type *G_Canned_Follow;
extern int last_cam_frame;

// XMen3/SOURCE/Gamecode/charact.cpp
extern unsigned char kill_mode_done_f;
extern unsigned char draw_all_f;
extern unsigned char black_smoke_f;
extern MOVE_ENUM block_stand_high_list[4];
extern MOVE_ENUM block_stand_mid_list[4];
extern MOVE_ENUM block_crouch_mid_list[4];
extern MOVE_ENUM block_crouch_low_list[4];
extern MOVE_ENUM block_air_list[4];
extern int g_snap_to_face_flag;
extern int Char_Type_To_Size[25];
extern float character_radius[25];
extern char Jump_Hands[25][2];
extern char Stand_Hands[25][2];
extern char Block_Hands[25][2];
extern char Recoil_Hands[25][2];
extern int hit_range[36];
extern int hit_range_recoil[36];
extern int collision_range[36];
extern int collision_range_toes[36];
extern int collision_range_crouch[36];
extern int g_Collision_Range_Offset[36][4];
extern int g_Throw_Range_Offset[36][4];
extern int g_Camera_Offsets[36][2];
extern int g_Sort_Weapon_Part2[36];
extern char *id_list[40];
extern char *character_text[37];
extern short gSMICommands[25][5];
extern int absolute_anim_ranges_start[36];
extern int absolute_anim_ranges_end[36];
extern int absolute_fx_anim_start[36];
extern int dash_bk_list[25];
extern int dash_ft_list[25];
extern int walk_bk_list[25];
extern int walk_ft_list[25];
extern int step_lf_list[25];
extern int step_rt_list[25];
extern int left_8_way_list[25];
extern int right_8_way_list[25];
extern int forward_right_8_way_list[25];
extern int backward_right_8_way_list[25];
extern int forward_left_8_way_list[25];
extern int backward_left_8_way_list[25];
extern short practice_files[36];
extern short male_high_hit_sounds[3];
extern short male_hit_sounds[3];
extern HITDEF male_hit_list[2];
extern HITDEF *charact_hit_sounds[36];
extern SOUND_DEF pain_sound_list[36];
extern FILE_SOUND_DEF vag_sound_list[36];
extern void (*object_anim_control[51])(G_OBJECT_STRUCT *, int);
extern void (*object_end_anim_control[51])(G_OBJECT_STRUCT *, int);
extern int beam_to_body_part_table[6];
extern int pelvis_offsets[36];
extern int body_part[2][23];
extern char Hidden_Pieces[5][200];

// XMen3/SOURCE/Gamecode/Chunk_Container.cpp
extern ChunkContainer *gpChunkContainer;

// XMen3/SOURCE/Gamecode/cmb_rate.cpp
extern tagCOMBO_RATING gComboRating[2];

// XMen3/SOURCE/Gamecode/collide.cpp
extern int g_Merged_Collision_Offset;
extern int g_Last_Collision_Offset;
extern float wall_collision_angle[2];

// XMen3/SOURCE/Gamecode/control.cpp
extern float character_seperation;
extern MOVE_SPEEDS cyclops_move_speeds[1];
extern MOVE_SPEEDS wolverine_move_speeds[1];
extern MOVE_SPEEDS gambit_move_speeds[1];
extern MOVE_SPEEDS storm_move_speeds[1];
extern MOVE_SPEEDS beast_move_speeds[1];
extern MOVE_SPEEDS phoenix_move_speeds[1];
extern MOVE_SPEEDS toad_move_speeds[1];
extern MOVE_SPEEDS mystique_move_speeds[1];
extern MOVE_SPEEDS sabretooth_move_speeds[1];
extern MOVE_SPEEDS magneto_move_speeds[1];
extern MOVE_SPEEDS nightcrawler_move_speeds[1];
extern MOVE_SPEEDS rogue_move_speeds[1];
extern MOVE_SPEEDS forge_move_speeds[1];
extern MOVE_SPEEDS juggernaut_move_speeds[1];
extern MOVE_SPEEDS psylocke_move_speeds[1];
extern MOVE_SPEEDS havok_move_speeds[1];
extern MOVE_SPEEDS lady_deathstrike_move_speeds[1];
extern MOVE_SPEEDS psylocke_b_move_speeds[1];
extern MOVE_SPEEDS bishop_move_speeds[1];
extern MOVE_SPEEDS dark_phoenix_move_speeds[1];
extern MOVE_SPEEDS sentina_move_speeds[1];
extern MOVE_SPEEDS sentinb_move_speeds[1];
extern MOVE_SPEEDS bastion_move_speeds[1];
extern MOVE_SPEEDS blob_move_speeds[1];
extern MOVE_SPEEDS pyro_move_speeds[1];
extern MOVE_SPEEDS *character_speed_list[25];
extern int button_dir_abs_to_rel[16];

// XMen3/SOURCE/Gamecode/Debug.cpp
extern int ed_event_ind;
extern int ed_what_ind;
extern int c_char;
extern int c_anim;
extern int c_frame;
extern int single_step_f;
extern int gUnpause_assert;
extern hide_type hide;
extern int hide_text_f;
extern int game_loop;
extern int cnt;

// XMen3/SOURCE/Gamecode/DRAW.CPP
extern pxVec4f org;
extern pxVec4f mins;
extern pxVec4f maxs;
extern pxVec4i colors;
extern pxVec4f angs;
extern int paused_f;

// XMen3/SOURCE/Gamecode/drawtext.cpp
extern C3DFont *gpLargeFont;
extern C3DFont *gpSmallFont;
extern C3DFont gLargeFont;
extern C3DFont gSmallFont;
extern int G_Text_Transparency;
extern int G_Text_Sort_Adjust;
extern LOAD_FONT_DEF load_font_info[2];
extern int load_font_count;

// XMen3/SOURCE/Gamecode/Extras.cpp
extern char *g_cpApoc_Animation_Order[25];
extern char *g_cpRat_Animation_Order[6];
extern char *g_cpPtera_Animation_Order[18];
extern char *g_cpSchoolgirlA_Animation_Order[22];
extern char *g_cpSchoolgirlB_Animation_Order[22];
extern char *g_cpChariot_Animation_Order[62];
extern char *g_cpMorlock_Animation_Order[20];
extern char *g_cpBot1_Animation_Order[14];
extern char *g_cpBot2_Animation_Order[3];
extern char *g_cpBot3_Animation_Order[10];
extern char *g_cpHelicopter_Animation_Order[5];
extern EXTRAS g_Extras;

// XMen3/SOURCE/Gamecode/Fade.cpp
extern int fade_brightness;
extern int fade_active_f;
extern GS_Object_Type *fade_object_p;

// XMen3/SOURCE/Gamecode/Filename.cpp
extern char *hd_file_names[1626];

// XMen3/SOURCE/Gamecode/GameEvents.cpp
extern int g_iGameEventCount;
extern GameEvent *g_pGameEvents;
extern GameEvent *g_pGameEventLast;
extern bool g_bGameEvent_FullReset;
extern bool g_bGameEvent_Test;
extern _GameEventGameChunk g_TestGEGC[200];
extern int gTest_extras_on;

// XMen3/SOURCE/Gamecode/GameInit.cpp
extern ChunkContainer g_ClassChunkContainer;
extern VarLink g_ClassVarLink;
extern GamePhysic g_ClassGamePhysic;
extern DustSystem g_ClassDustSystem;

// XMen3/SOURCE/Gamecode/Gameload.cpp
extern MODEL_LOAD_INFO Character_Model_Load[25];
// Background_Model_Load: its type has no name, so only its own file can declare it
extern int use_num_swap_left_right_standard[51];
extern int use_num_swap_left_right_detailed[140];
extern int Hair_parts[13];
extern int Elements_Left_Hand[21];
extern int Elements_Right_Hand[21];
extern int Elements_Head[49];
extern int elements_mouth[25];
extern int elements_eyes[26];
extern char *frontend_animation_order[39];
extern char *animation_order_standard[42];
extern char *animation_order_detailed[131];
extern char *toad_animation_order[50];
extern char *magneto_animation_order[34];
extern char *nightcrawler_animation_order_standard[43];
extern char *nightcrawler_animation_order_detailed[132];
extern int nightcrawler_use_num_swap_left_right_standard[43];
extern int nightcrawler_use_num_swap_left_right_detailed[132];
extern char *weapons_to_animate[10];
extern int default_position_anims[25];
extern CLOTH_HAIR cloth_param_ladydeath;
extern CLOTH_HAIR cloth_param_storm;
extern CLOTH_HAIR cloth_param_phoenix;
extern CLOTH_HAIR cloth_param_magneto;
extern _deflector cloak_subset_ladydeath[19];
extern int load_obj_tex_count;
extern int g_IsFirstCharacterModel;
extern char *Camera_Sequence_Addrs[2];
extern int gBodge_Magneto_f;
extern EFFECT_PTRARRAY_DEF_s g_EffectArrays[2];
extern LOAD_CAMERA_DEF load_camera_info[2];
extern LOAD_OBJ_MODEL_DEF load_obj_model_info[64];
extern int load_obj_model_count;
extern LOAD_OBJ_EFFECTS_DEF load_obj_effects_info[24];
extern int load_obj_effects_count;
extern LOAD_FRONT_SPRITE_DEF load_front_sprite_info[164];
extern int load_front_sprite_count;

// XMen3/SOURCE/Gamecode/GameMem.cpp
extern VRAM_INIT_DEF vram_init_list[6];

// XMen3/SOURCE/Gamecode/Gamepsx.cpp
extern int control_version;
extern int joy_block;
extern int current_character;
extern button_node_tag *current_node_p;
extern button_node_tag *node_array_p;

// XMen3/SOURCE/Gamecode/Gametext.cpp
extern char *in_game_text[9];

// XMen3/SOURCE/Gamecode/Global.cpp
extern GLOBAL_STRUCT global;

// XMen3/SOURCE/Gamecode/ingame_menu.cpp
// g_sPracOptionsTextIdx: its type has no name, so only its own file can declare it
extern S_InGame_MenuInfo g_sInGameMenuInfo;
extern S_InGame_Menu g_sPauseMenu;
extern S_InGame_Menu g_sPause2Menu;
extern S_InGame_Menu g_sPractice2Menu;
extern S_InGame_Menu g_sConfirmMenu;
extern S_InGame_Menu g_sMoveLstMenu;
extern S_InGame_Menu g_sCcfgMenu;
extern S_InGame_Menu g_sTestingMenu;
extern S_InGame_Menu g_sContinueMenu;
extern S_InGame_Menu g_sRematchMenu;
extern S_InGame_Menu g_sStoryCharMenu;
extern S_InGame_Menu g_sVersCharMenu;
extern S_InGame_Menu *p_RootMenuTbl[7];
extern S_InGame_Menu *p_InGameMenuTbl[23];
extern bool g_baCharUnlocked[25];
extern bool g_Arena_Unlock[9];
extern int g_eaRandomArenaTbl[7];
extern int g_ArcadeWinningFMV[25];
extern int g_iaPracInfoIndex[6];
extern int g_iaPracInfoMaxOptions[6];
extern S_InGame_Menu *p_sCurrMenu;
extern S_InGame_Menu *p_sPrevMenu;

// XMen3/SOURCE/Gamecode/InGame_Sprites.cpp
extern int g_iInGameSprites;
extern FE_TEXTURE_INFO inGameTexInfo[1];
extern SPRITE_INFO inGame_Ccfg_Spr_Lst[3];
extern GS_Object_Type *InGameSprites[10];
extern int inGameTexNum[1];

// XMen3/SOURCE/Gamecode/ingame_text.cpp
extern char *ingame_text[64];
extern char *InGame_Text[188];
extern char *cpNo_Controller_Msg[3];
extern char *cpMiss_Controller0_Msg[3];
extern char *cpMiss_Controller1_Msg[3];
extern char *cpPanel_Char_Names[25];

// XMen3/SOURCE/Gamecode/INTRO.cpp
extern int intro_f;
extern int intro_ending_f;
extern int begin_time;
extern int ready_flag;
extern int character_id_flag;
extern int g_Cam_Ref_Lookup[8];
extern int panel_y_offset[4];
extern int i;
extern int start_flag;
extern int start_delay;
extern int living_count;
extern int door_open_effect_channel_1;
extern int door_open_effect_channel_2;
extern int door_slide_effect_channel_1;
extern int door_slide_effect_channel_2;

// XMen3/SOURCE/Gamecode/JoyPad.cpp
extern PAD_INFO joypad_data;

// XMen3/SOURCE/Gamecode/joypadShared.cpp
extern JOYPADDEF preset_joypads[4];
extern JOYPADDEF custom_joypads[2];
extern int gButton_Through_Delay;
extern sPadInputDlg gPadInputDialog;
extern FE_JOYPADINFO g_sJoypadInfo;

// XMen3/SOURCE/Gamecode/Main.cpp
extern int G_Pal_Flag;
extern int arcade_continued_f;
extern unsigned int loop;
extern unsigned int g_game_frame_count;
extern int open_court_f;
extern int sfx_test_repeat;
extern int sfx_test_snd;
extern int second_game_f;
extern unsigned short arena_music[8];
extern button_node_tag *Node_Types[36][7];
extern button_node_tag *chamber_node_p;
extern button_node_tag *character_node_base_p;
extern NAVANIMS nav_anim_lookup[2];
extern sphere_tag Spheres[2][16];
extern int Exit_Set;
extern reaction_tag default_reaction;
extern G_OBJECT_STRUCT G_Objects[5];
extern GS_OBJECT_STRUCT GS_Objects[250];
extern struct_light G_Lights[5];
extern unsigned char arena_subs_hidden_f[2000];
extern char arena_subs_transparency[2000];
extern int character_adjust[5][40];
extern int G_NoSkin[2][40];
extern int Number_of_Objects;
extern int Number_of_SObjects;
extern int Menu_Flag;
extern int play_arcade_movie_f;
extern event_type *event_pointers[3705];
extern int display_character_animations_f;
extern int show_anim_movehips_f;
extern int show_anim_buttons_f;
extern int Killer;
extern int Victim;
extern int Victim_f;
extern int Kill_Time_f;
extern int kill_time_left;
extern int Hide_Panel_f;
extern int Hide_Shadows_f;
extern int Camera_Shake;
extern int Camera_Shake_x;
extern int Camera_Shake_z;
extern int view_throws_f;
extern int viewer_f;
extern int char_viewer_f;
extern int camera_pull_back_dist;
extern int camera_pull_back_count;
extern int arena_u_offset;
extern int arena_v_offset;
extern int char_u_offsets[4];
extern int char_v_offsets[4];
extern int super_combo_f;
extern GS_OBJECT_STRUCT tfoot[4];
extern GS_OBJECT_STRUCT otfoot[4];
extern int to_kill_mode_f;
extern int killer_pause_count;
extern int victims_pause_count;
extern int shadow_objects;
extern int chain_objects;
extern int hair_objects;
extern int joy_crouch;
extern int joy_jump;
extern int joy_toggle;
extern GS_Object_Type attack_part;
extern int g_hit_part;
extern jump_info_tag Jump_Info[36];
extern int kill_done_f;
extern int kill_length;
extern int kill_anim_length;
extern int kill_rec_anim_length;
extern int kill_cam_length;
extern int kill_cam_counter;
extern char *kill_load_addr;
extern char *kill_rec_load_addr;
extern char *kill_rec_explode_load_addr;
extern char *kill_trig_load_addr;
extern char *kill_trig_rec_load_addr;
extern char *Kill_Chain_Addr;
extern int milestone_f;
extern int high_res;
extern int milestone_kill_f;
extern int dta_header_mismatch_f;
extern char *Camera_Load_Address;
extern int exbody_f;
extern int t_lf_bicep;
extern int t_lf_calf;
extern int t_lf_foot;
extern int t_lf_forearm;
extern int t_lf_hand;
extern int t_lf_thigh;
extern int t_rt_bicep;
extern int t_rt_calf;
extern int t_rt_foot;
extern int t_rt_forearm;
extern int t_rt_hand;
extern int t_rt_thigh;
extern int sparkx;
extern int sparky;
extern int sparkz;
extern int fadeCount;
extern int fadeLength;
extern int fade_f;
extern int fade_finish_f;
extern int explode_f;
extern int explodee;
extern int frame_skip;
extern int ai_temp;
extern int temp;
extern int temp2;
extern GS_Object_Type tsobject;
extern GS_Object_Type sub_object;
extern GS_Object_Type sub_object2;
extern anim_info_struct *anim_p_info[3705];
extern int start_hit;
extern int end_hit;
extern int hit_speed;
extern character_base_tag character_load_bases[5];
extern int no_kill_f;
extern int start_ai_on_f;
extern button_node_struct *combo_store[5][20];
extern int no_intro_f;
extern int iNo_Map_Camera_Intro_f;
extern unsigned char lightning_target_f;
extern short moves_to_anims[36][105];
extern int fast_to_kills_f;
extern int g_Danger_Transition_f;
extern int frameNum;
extern button_node_tag *G_Initial_Practice_Node_p;
extern int Practice_Combo_Length;
extern int Practice_Move_Num;
extern int Practice_Buttons_Down;
extern int G_Dont_Face;
extern int G_Practice_No_Play_f;
extern int G_Practice_State;
extern int G_ai_hold_f;
extern int bad_button;
extern int bad_button_index;
extern int bad_button_count;
extern unsigned char hide_trigger_sound_f;
extern int font_loaded_f;
extern int button_store_ind;
extern short button_store[35];
extern int button_store_f;
extern unsigned char do_kill_f;
extern int flap_gravity;
extern int no_flaps_f;
extern int display_arena_f;
extern int G_Skin2_f;
extern int G_bits;
extern int G_Block_Once_count;
extern int G_no_ai_f;
extern int G_Skip_Frame;
extern int G_fast_to_matrix_f;
extern int gEvadeTimer;
extern int fast_to_final_kill_f;
extern int Living_Players;
extern int get_up_count;
extern int G_practice_controller2_f;
extern int G_Last_Victim;
extern int G_Last_Attacker;
extern int nosky_f;
extern int test_attack_delay_f;
extern int frontend_f;
extern int standalone_demo_f;
extern int bootstrap_demo_f;
extern int bootstrap_mode;
extern int bootstrap_timeout;
extern int bootstrap_music_track;
extern int pad_record_f;
extern int pad_playback_f;
extern int pad_buff_index[2];
extern int pad_buff_count;
extern int no_hit_sprite;
extern int iInfinite_Counters_f;
extern int G_Canned_Camera_Active;
extern float FAST_FALL_TRANSITION_HEIGHT;
extern int gDisplayMove;
extern int gMC_Checked_f;
extern int show_padd_f;
extern int gShowSuperNumbers_f;
extern int gInfiniteSupers_f;
extern int gSpecialRel1;
extern int gSpecialRel2;
extern int gSpecialRel3;
extern float g_collision_range;
extern float g_collision_y_range;
extern float g_collision_z_range;
extern float g_collision_dist_range;
extern int g_show_camera;
extern int gCurrentRound;
extern int gSkipOutro_f;
extern int demo_timeout;
extern int Total_Tracks;
extern int Play_FMV;
extern int gLegalScreen_started;
extern char gInfiniteTime;
extern int no_fx_called_f;
extern int G_No_Anim_Names_f;
extern int gAcademyShowScrollingText_f;
extern int gDebounce_f;
extern short gProfXSprite1;
extern short gProfXSprite2;
extern int Loading_Text_Ind;
extern int loading_bar_colour;
extern int Show_Loading_Text_Active_f;
extern short gStormBallHit_f;
extern int input_disabled;
extern int joypad;
extern int button_info;
extern int multitap;
extern PRACTICE_INFO gPracticeInfo;
extern NEW_GS_OBJECTS_DEF New_GS_Objects;
extern int gWins[2];
extern int G_Match_Number;
extern int survival_info[10];
extern int Background_Number;
extern int Background_Sub_Number;
extern int skip_frame_f;
extern int g_Do_Ceiling_Collision;
extern int GAME_FPS;
extern GS_Object_Type *g_pTestSprite;
extern int blank_frame;
extern float gTest_xscroll;
extern float gTest_yscroll;

// XMen3/SOURCE/Gamecode/main_not.cpp
extern int game_paused_f;
extern int g_anim_request_f;
extern MOVE_ENUM hard_high_hit_list[4];
extern MOVE_ENUM hard_mid_hit_list[4];
extern MOVE_ENUM high_hit_list[4];
extern MOVE_ENUM mid_hit_list[4];
extern MOVE_ENUM low_hit_list[4];
extern MOVE_ENUM hard_crouch_hit_list[4];
extern MOVE_ENUM high_crouch_hit_list[4];
extern MOVE_ENUM low_crouch_hit_list[4];
extern char left_dir_adjust[4];
extern char right_dir_adjust[4];
extern short reaction_anim_convert[25][20][2];
extern STUNS g_pStun_Types;
extern float defense_modifier[25];
extern float damage_scaling[12];
extern int pBase_End_Reaction[4];
extern int survival_order[30];
extern int option_item;
extern int action_item;
extern int state_item;
extern int block_item;
extern int facing_item;
extern int damage_item;
extern int practice_player;
extern int human_player;
extern int dummy_player;
extern short combo_index[4];
extern short combo_sindex[4];
extern int *combo_buttons[4];
extern char *combo_names[4];
extern int practice_opponent;
extern int practice_count;
extern int replay_game_f;
extern int hit_power[2];
extern int hit_total[2];
extern char *old_stack;
extern int rand_seed;
extern int rtable[256];

// XMen3/SOURCE/Gamecode/Menu.cpp
extern char *sound_names[701];
extern int camera_frame;
extern int sub_exited_f;
extern int control_list[4];
extern int demo_anims_flag;
extern int show_events_menu_f;
extern char personality_strings[16][30];
extern char body_strings[16][20];
extern int selection_f;
extern char *walk_dir_strings[4];
extern char *flag_menu_text[21];
extern char *flag_menu_type[21];
extern char *Camera_Strings[4];
extern char *event_strings[230];
extern char move_chrs[62][3];
extern int step_frame;
extern int demo_anims_obj;
extern int Anim_tween_flip;
extern int Anim_tween_lock;
extern char stringBuffer[60];
extern int gTest_cloth_char;
extern int gTest_cloth_type;

// XMen3/SOURCE/Gamecode/meshanimate.cpp
extern ANIM_ARRAY_DEF_t g_AnimArray;
extern int g_nLastTick;
extern float g_fFrameTime;
extern float g_fLerp;

// XMen3/SOURCE/Gamecode/movelst.cpp
extern char *CyclopsMoveLst[31];
extern char *WolverineMoveLst[31];
extern char *GambitMoveLst[31];
extern char *StormMoveLst[31];
extern char *BeastMoveLst[31];
extern char *PhoenixMoveLst[31];
extern char *ToadMoveLst[31];
extern char *MystiquMoveLst[31];
extern char *SabretoMoveLst[31];
extern char *MagnetoMoveLst[31];
extern char *NightcrMoveLst[31];
extern char *RogueMoveLst[31];
extern char *ForgeMoveLst[31];
extern char *JuggernMoveLst[31];
extern char *PsylockMoveLst[31];
extern char *HavokMoveLst[31];
extern char *LadyDeaMoveLst[31];
extern char *BPsylocMoveLst[31];
extern char *BishopMoveLst[31];
extern char *DarkphoMoveLst[31];
extern char *SentinaMoveLst[31];
extern char *SentinbMoveLst[31];
extern char *BastionMoveLst[31];
extern char *BlobMoveLst[31];
extern char *PyroMoveLst[31];
extern StMoveLstInfo g_sMoveLstInfo[25];

// XMen3/SOURCE/Gamecode/Obj_Proc.cpp
extern TRANS_DEF interaction_parameter_list[161];
extern TRANS_SPLINE_DEF spline_parameter_list[37];
extern int gTestLineOfSight;
extern OBJPROCDEF object_process_list;

// XMen3/SOURCE/Gamecode/Opponent.cpp
extern int in_game_combo_flag[2];

// XMen3/SOURCE/Gamecode/Panel.cpp
extern PANEL_POSITIONS g_Panel_Pos;
extern PANEL_SLIDE g_Panel_Slide;
extern volatile int GameTimer_Pause_f;
extern int g_PN_Sprite_Lookup[10];
extern PANELTEXTUREINFO panel_texture_list[2];
extern _PM_RGB PM_Rgb[7];
extern UV_INFO panel_sprites[81];
extern COMBO_DISPLAY_VALUES g_CD_Values;
extern _BISHOP_CHARGE_DISPLAY g_Bishop_Display[2];
extern SCREEN_FLASH g_Flash;
extern PANEL_INFO gPanel;
extern tagXMETER_ANIM gXMeter[2];
extern tagSUPER_BAR_ANIM gSuperBar[2][3];
extern char super_4_active[2];
extern int g_Sprite_Flash_Loop;
extern tagCOMBO_COUNTER gComboCounter[2];
extern tagENERGY_METER_ANIM gEnergyMeter[2];
extern _SPRITE_FLASH g_Sprite_Flash[8];
extern _PANEL_NUMBERS g_Panel_Numbers[3];
extern _SUPER_NUMER g_Sup_Num[8];
extern _SL_SPRITE g_SL_Sprite[2];

// XMen3/SOURCE/Gamecode/panel2.cpp
extern short gHideAcademyTimer;
extern int Hide_Super_Bars_f;
extern int *g_pCurrentObject;
extern int gSuperBarArrowYPos;
extern int gStartPanelObjects;
extern int gEndPanelObjects;
extern int gStartSuperPanelObjects;
extern int gEndSuperPanelObjects;

// XMen3/SOURCE/Gamecode/PanelLoad.cpp
extern PANEL_TEXTURE_DEF load_panel_texture_info[2];

// XMen3/SOURCE/Gamecode/params.cpp
extern param_tag params2;

// XMen3/SOURCE/Gamecode/Pause2.cpp
extern int gMenuBoxActive_f;
extern int continue_menu[4];
extern int rematch_menu[4];
extern int confirm_menu[4];
extern int practice2_menu_supers[2];
extern int practice2_menu_action[3];
extern int practice2_menu_block[3];
extern int GeneralMenuSprites[4];
extern POLY_F4 text_box[2];

// XMen3/SOURCE/Gamecode/Physics.cpp
extern int g_iPhysicPartList[13];
extern _PHYSIC_PARTICLE_INFO g_PhysicParticleInfo[26];
extern _PHYSIC_SOUND_INFO g_PhysicSoundInfo[20];
extern float g_fCollisionAngleVel[3];
extern float g_fCollisionAngleStart[3];
extern float g_fCollisionBounce;
extern float g_fCollisionAngleReduction;
extern float g_fCollisionReverseAngleReduction;
extern int g_debugPhysicSubID;
extern PHYSICS_MENU_DEF g_Physics_Menu_Info;
extern int g_iSphereTestPlayer;
extern bool g_bSphereTestParts;
extern float g_fCharCamOffset;
extern int g_iXPosEdgeList[8];
extern int g_iXNegEdgeList[8];
extern GamePhysic *gpGamePhysic;

// XMen3/SOURCE/Gamecode/PhysicsModel.cpp
extern PHYSICS_MODEL *g_pPMHeap;
extern PHYSICS_MODEL *g_pPMInActive;
extern PHYSICS_MODEL *g_pPMActive;
extern int g_iPMActiveCount;

// XMen3/SOURCE/Gamecode/Practice.cpp
extern int practice_flag;
extern int practice_info;
extern _KEY_DISPLAY g_Kd[2];
extern char *practext[1];
extern int fireball_forward[3];
extern int fireball_backward[3];
extern int halfcircle[3];
extern int fullcircle[4];
extern int uppercut[3];
extern int LARGE_FONT_K1;
extern int LARGE_FONT_K2;
extern int LARGE_FONT_P1;
extern int LARGE_FONT_P2;
extern int plus_left_text;
extern int plus_right_text;
extern int plus_up_text;
extern int plus_down_text;
extern short left_text;
extern short right_text;
extern short up_text;
extern short down_text;
extern char *crouch_text;
extern short block_text;
extern short comma_text;
extern short plus_text;
extern short arrow_up_text;
extern short arrow_down_text;
extern char *complete_text;
extern short fireball_text;
extern int uppercut_text;
extern short half_circle_text;
extern short full_circle_text;
extern short charge_underline_text;
extern int practice_controls;
extern int practice_active;
extern int charge_flag;
extern int charge_count;
extern int playback_index;
extern int playback_wait;
extern int button_table[8];
extern int practice_y;
extern int practice_ysize;
extern pxRect copy_scr;
extern short gShoutTime;
extern unsigned long gShoutSeq1[10];
extern unsigned long gShoutSeq2[10];
extern unsigned long gShoutSeq3[10];
extern unsigned long gShoutSeq4[10];
extern unsigned long gShoutSeq5[10];
extern char gShout1[8];
extern char gShout12[47];
extern char gShout13[7];
extern char gShout2[44];
extern char gShout22[52];
extern char gShout23[50];
extern char gShout24[31];
extern char gShout25[16];
extern char gShout3[46];
extern char gShout4[7];
extern char gShout42[30];
extern char gShout43[35];
extern char gShout44[42];
extern char gShout45[32];
extern char gShout46[14];
extern char gShout47[6];
extern char gShout5[32];
extern PRACTEXTDEF *practice_text_data[4];
extern PRACBUTTDEF *practice_buttons_data[4];
extern int last_practice_info;
extern int last_practice_player;
extern int last_practice_opponent;
extern PRACHEADDEF *practice_load_addr[4];
extern int plus_cross_text;
extern int plus_square_text;
extern int plus_triangle_text;
extern int plus_circle_text;
extern int plus_r1_text;
extern int plus_r2_text;
extern int cross_text;
extern int square_text;
extern int triangle_text;
extern int circle_text;
extern int r1_text;
extern int r2_text;
extern int combo_buffer[16];
extern short gShoutOut_f;
extern short gShoutCurrButton;
extern unsigned long gShoutBuffer[10];
extern short gShoutSeqMatch;

// XMen3/SOURCE/Gamecode/present.cpp
extern _PRES_MODEL_LOOKUP g_PM_Lookup[79];
extern _PRES_CHAR_LOOKUP g_Char_Pres_Lookup[50];
extern CONTINUE g_Con;
extern WS_MOVE g_WS_Move;
extern _WORD_SLIDE g_Word_Slide[5];

// XMen3/SOURCE/Gamecode/rounds.cpp
extern int gNumOfRounds;
extern int gTimer;
extern ROUND_END_INFO gRoundEnd;
extern char *gWinCamLoadAddress1;
extern char *gWinCamLoadAddress2;
extern char *gWinCamLoadAddress3;
extern char *gDrawCamLoadAddress;
extern int Will_Exit;
extern int gGameMode;
extern int x_roundend_cam;
extern int gAnimLength1;
extern int gAnimLength2;
extern char *gWinCamLoadAddress;

// XMen3/SOURCE/Gamecode/SFX_Cntl.cpp
extern SFX_CNTL_DEF citadel_sound_list[9];
extern SFX_CNTL_DEF danger_sound_list[24];
extern SFX_CNTL_DEF egypt_sound_list[51];
extern SFX_CNTL_DEF manhattan_sound_list[5];
extern SFX_CNTL_DEF morlock_sound_list[28];
extern SFX_CNTL_DEF savage_sound_list[11];
extern SFX_CNTL_DEF space_sound_list[39];
extern SFX_CNTL_DEF xmansion_sound_list[4];
extern int Sound_Sub_Number;

// XMen3/SOURCE/Gamecode/sharedGlobal.cpp
extern sCtrlConfig g_sCtrlConfig;
extern sAudioSetting g_sAudioSettingInfo;

// XMen3/SOURCE/Gamecode/smi.cpp
extern int gSMIEngage[2];
extern int gSMIStage[2];
extern int gSMIType[2];
extern int gSMICounter[2];
extern int gSMIComplete[2];
extern int gSMIStarted[2];
extern GS_Object_Type *gSMISpriteList[2][5];
extern int gSMIYPos;
extern int gSMIXPos1;
extern int gSMIXPos2;
extern int gSMIRotList[4];

// XMen3/SOURCE/Gamecode/Sound.cpp
extern tBlockSoundInfo block_sound_info[1];
extern int effect_channel_1;
extern int effect_channel_2;

// XMen3/SOURCE/Gamecode/Splines.cpp
extern int g_iCurrentPedVert;
extern float g_fPedestrianSpeed;
extern float gTestX;
extern float gTestZ;
extern int g_iSplineTempData;
extern int gTest_spline_avoid_corners;

// XMen3/SOURCE/Gamecode/spritesUtil.cpp
extern void *g_feStartAddr;
extern int g_feAllocSize;
extern int g_LoadBgTexture;
extern FE_TEXTURE_INFO texture_info[16];
extern int MAX_TEX_FILES;
extern int gpCurrObj;
extern int g_nTotalSprites;
extern UV_INFO sub_texture_UVs[21];
extern Sprite_Move_Info spr_move_info[38];
extern int g_eaFeSprites[9];
extern GS_Object_Type *feSprites[100];
extern int textureNum[253];
extern GS_Object_Type *g_pTestSpr;

// XMen3/SOURCE/Gamecode/STUBS.cpp
extern G_Flags2_tag G_Flags2;

// XMen3/SOURCE/Gamecode/survival.cpp
extern SV_GAME_OVER SV_Game_Over;
extern SURVIVAL_RANDOM_OPP SV_Opp_List;
extern SURVIVAL_RANDOM_ARENA SV_Arena_List;

// XMen3/SOURCE/Gamecode/trails_game.cpp
extern _TR_Trail g_TR_Trail[2][12];
extern int g_Last_Frames_Camera_f;

// XMen3/SOURCE/Gamecode/Transition.cpp
extern int G_Transition_f;
extern TRANSITION_ITEM game_transition_list[161];
extern TRANSITION_DEF transition_list;
extern unsigned char background_transition_start[9];
extern unsigned char background_transition_end[9];
extern int g_last_transition;
extern float lift_ypos;
extern float lift_offset;
extern float lift_control_ypos;
extern float lift_control_offset;
extern float orig_sort;
extern DANGER_TRANS g_Dan_Tran;
extern int G_Transition_Number;
extern TRANSITION_ITEM *G_Transition_ptr;
extern TRANSITION_SPLINE_DEF transition_spline_list[4];
extern float trans_obj_x;
extern float trans_obj_y;
extern float trans_obj_z;
extern float trans_obj_yr;
extern unsigned int g_last_transition_time;

// XMen3/SOURCE/Gamecode/Tweak.cpp
extern int reload_data_f;
extern button_node_tag *node_array_store;
extern event_type *event_start_pointers[36];
extern event_type *event_end_pointers[36];
extern char *shared_data_ptr;
extern char *arena_data_ptr;
extern char *charac_data_ptr[2];
extern char *last_loaded_event_ptr;
extern TWEAK_INFO_DEF tweak_info_list[2];

// XMen3/SOURCE/Gamecode/VarLink.cpp
extern int gParticleBodge;
extern VarLink *gpVarLink;
extern unsigned char __ti7VarLink[12];

// XMen3/SOURCE/Gamecode/wall.cpp
extern int g_egypt_hole_f;
extern int g_xmansion_court_f;
extern float WallIntersectionX;
extern float WallIntersectionZ;
extern NEW_COLLISION_DEF G_Arena_Collision[6];

// XMen3/SOURCE/Gamecode/WideScrn.cpp
extern int widescreen_f;
extern WIDESCREEN_DEF widescreen_list[2];
extern int BORDER_HEIGHT;
extern int border_pos_top;
extern int border_pos_bottom;

// Paradox/Anim/pxAnimate.cpp
extern MODEL_STRUCT model_info[40];
extern INITIALIZED_INFO_STRUCT Initialized_Info;
extern int Global_Half_Frame;

// Paradox/ClothHair/BonedAnim.cpp
extern pxVec4f vectest;
extern float gTest_ang_limit;
extern float cloak_vert_widest;
extern float cloak_vert_highest_y;
extern float cloak_vert_lowest_y;
extern float hair_vert_highest_y;
extern float hair_vert_lowest_y;
extern _CloakLoad gCloakLoad;
extern float gCloth_rand_wind;
extern VU_VECTOR hair_pos[2][14];
extern VU_VECTOR hair_vel[2][14];
extern tDeflector *gDeflectors_p[2][2];
extern CLOTH_HAIR *gCloth_Params[2][2];
extern int gDeflectors_Num[2][2];
extern int gNum_collision_checks;
extern pxVec4f cloak_bones[30];

// Paradox/Array_Manager.cpp
extern signed char array_memory_type[15];
extern int array_count;
extern int protected_array_count;
extern void *array_list[32];

// Paradox/Async_Manager.cpp
extern ASYNC_DEF async_info;

// Tools/ParadoxME/PME_Source/MEFile.cpp
extern unsigned char __ti6MEFile[8];

// Paradox/Memory_Manager.cpp
extern char *mem_type_list[26];
extern int block_granularity[19];
extern int gCurrentAllocType;
extern int gMemoryErrorIgnore_f;

// Paradox/Debug/PxDebug.cpp
extern bool bPxAssertion;

// Paradox/PxErrors.cpp
extern int G_Message_Level;

// Paradox/VariableLink.cpp
extern int g_iVarListStructureSizes[38];
extern unsigned char __ti12VariableLink[8];

// PS2/Renderer/Effects/beamdraw.cpp
extern pxVec4f g_pfBeam[12];
extern pxVec4f g_pfBeamUV[6];
extern pxVec4f g_pfBeamWork[6];

// PS2/Renderer/Effects/meshdraw.cpp
extern MEFile g_MeFile;
extern float g_matLocal_Screen[4][4];
extern int g_nLightTex;
extern pxVec4f g_VertexBuffer[96];
extern pxVec4f g_NormalBuffer[96];
extern pxVec4f g_ColorBuffer[96];
extern pxVec4f g_STBuffer[96];
extern int g_nHackMesh;
extern tgt_Object_Type *g_pHackMesh;
extern float MmatLocalWorld[4][4];
extern float MmatLocalScreen[4][4];
extern float MmatRot[4][4];
extern float gTest_offset_s;
extern float gTest_offset_t;
// warp_info: its type has no name, so only its own file can declare it
extern int g_RAMeshNum;

// PS2/Renderer/Effects/particlesystem.cpp
extern int g_minx;
extern int g_maxx;
extern int g_miny;
extern int g_maxy;
extern int g_bigminx;
extern int g_bigmaxx;
extern int g_bigminy;
extern int g_bigmaxy;
extern pxVec4f g_pfQuad[4];
extern pxVec4f g_pfScratchQuad[4];
extern pxVec4f g_pfSpark[4];
extern pxVec4f g_pfRain[4];
extern pxVec4f g_pfQuadUV[16];
extern pxVec4f g_pfSpriteUV[8];
extern pxVec4f g_pfTempUV[4];
extern pxVec4f g_pfGravity;
extern pxVec4f g_pfWind;
extern int gTest_partciles_on;
extern int g_pnTemp[4];
extern pxVec4f g_pfQuadUVRotated[64];
extern QWdata_t g_regAlphaNormal;
extern QWdata_t g_regAlphaSub;
extern QWdata_t g_regAlphaAdd;
extern QWdata_t g_regTex;
// cycles: its type has no name, so only its own file can declare it
extern int gTest_particle_z;

// PS2/Renderer/Effects/Sprite.cpp
extern int spriteFrame;

// PS2/Renderer/Effects/trails.cpp
extern TR_TRAIL *g_pTR_Trail[2];
extern gifpacket_t g_TR_Packet;
extern pxVec4f g_Trail_VertexBuffer[400];
extern pxVec4f g_Trail_ColorBuffer[400];
extern pxVec4f g_Trail_STBuffer[400];
extern bool g_bTrails_Init_f[2];

// PS2/Renderer/Texture/TextureManager.cpp
extern int g_nTim2SizeHack;
extern int G_MIP_f;
extern unsigned long long GifBase[100];
extern sceVif1Packet vif1_pkt;

// PS2/Renderer/Character/framebuf.cpp
extern int gTest_anti_z;
extern int gTest_anti_x;
extern int gTest_anti_y;
extern int gClearBackgroundEachFrame;
extern int gg_off1;
extern int gg_off2;

// PS2/Renderer/ps2_3dfont.cpp
extern pxVec4f vecOp0;
extern pxVec4f vecOp1;
extern pxVec4f vecResult;
extern unsigned char font_large[128];
extern unsigned char font_small[128];
extern float g_Loc2WldMatrix[4][4];
extern float g_Wld2WiewMatrix[4][4];
extern float g_View2ScrMatrix[4][4];
extern float g_Local2ScrMatrix[4][4];
extern FONT2DVERTEX g_sFontVertices[300];
// uFontGifTag: its type has no name, so only its own file can declare it

// PS2/Renderer/Character/ps2render.cpp
extern int gTest_no_half_pixel_dest;
extern int gTest_use_main_model_as_shadow;
extern int gTest_Update_Textures;
extern int gScreenCapture_f;
extern int gPacketInvalidate;
extern int SCREEN_WIDTH;
extern int SCREEN_HEIGHT;
extern float SCREEN_Z;
extern int gBackgroundClear_R;
extern int gBackgroundClear_G;
extern int gBackgroundClear_B;
extern int gReflection_f;
extern unsigned int frame_cnt;
extern pxVec4f zero_vector;
extern VU_VECTOR ambient;
extern VU_VECTOR ambient2;
extern VU_VECTOR shadow_delta;
extern sceDmaChan *dmaGIF;
extern sceDmaChan *dmaVIF0;
extern sceDmaChan *dmaVIF1;
extern sceDmaChan *dmaFromSPR;
extern Fog_Struct gFog_Monk[5];
extern Fog_Struct gFog[5];
extern Fog_Struct gFog_Danger[5];
extern Fog_Struct gFog_Savage[5];
extern Fog_Struct gFog_Morlock[5];
extern struct_G_Flag G_Flags;
extern struct_G_Flag G_Flags_Limits;
extern int gTest_tex_switch;
extern int TimerControl;
// unpack_data: its type has no name, so only its own file can declare it
extern int oddFrame;
extern char *gDebugPartNames[18];
extern float gFalloff_start;
extern float gFalloff_end;
extern float gShadFalloff_start;
extern float gShadFalloff_end;
extern VU_VECTOR colour_to_fast_int;
extern int test_sec_limit;
extern int test_block_clip;
extern int g_xoff;
extern int g_yoff;
extern int gTest_hair_on;
extern int gTest_backlight_z;
extern int gTest_backlight_blur_dist;
extern int gTest_text_on;
extern float sh_offset;
extern int gNearestShadow;
extern tgt_Object_Type *gsLoadingScreen_p;
extern int red;
extern int green;
extern int blue;
extern int vred;
extern int vgreen;
extern int vblue;
extern float ASPECT_RATIO_X;
extern float ASPECT_RATIO_Y;
extern dispDoubleBuff gDblBuff;
extern float g_matUnit[4][4];
extern int gTest_no_half_pixel_source;
extern float cur_alias;
extern s_time gTimings;
extern int gTest_Hide_Alpha_Objects;
// RenderObjectTracker: its type has no name, so only its own file can declare it
extern sceDmaChan *g_pDMAGIF;
extern sceDmaChan *g_pDMAVIF1;
extern int Visibility_Sub_Number;
extern int Update_Position_Count;
extern int gPrevious_Render_flag;
extern int gPrevious_Shad_Render_flag;
extern int gTestAllTextures;
extern int gRTestAllTextures;
extern int gTestUpTextures;
extern int gRTestUpTextures;
extern int g_nTex;
extern int g_nSnowTex;
extern int g_nHitTex;
extern int gSubAlpha;
// GS_Time: its type has no name, so only its own file can declare it
extern VU_VECTOR normal_light_vecs[4];
extern float normal_light_mtx[4][4];
extern float lightcolour_fast_int[4][4];
extern float local2light[4][4] __attribute__((aligned(16)));
extern float local2camera[4][4];
extern MODEL_HIERARCHY_STRUCT hierarchies[2325];
extern MODEL_TWEEN_STRUCT pmds[2325];
extern MODEL_TEXTURES_STRUCT ModelTextureInfo[7300];
extern VU_VECTOR ambient_fast_int;
extern float shadow_color[4][4];
extern float gShadow_Alpha;
extern float gShadow_Alpha_Plus_y;
extern float gShadow_Stretch;
extern float World2ShadowScreen[4][4];
extern float World2ShadowWorld[4][4];
extern float World2ShadowClipCh[4][4];
extern float work[4][4];
extern float local2clip[4][4];
extern float local2objectclip[4][4];
extern float local2totalclip[4][4];
extern Camera_Mats_t grCamera;
extern dispDoubleBuff *pgDblBuff;
extern gsDrawDecalSprite copySprite;
extern gsDrawDecalSprite *pCopySprite;
extern sceVif1Packet vif_matrix_pkt;
// gLast_Uploaded_Textures: its type has no name, so only its own file can declare it
extern Fog_Struct *gFog_p;
extern char vifbuf1[550000];
extern char vifbuf2[550000];
extern int nloop;
extern int nreg;
// int prim: not declared here, because meshdraw.cpp has a static of this name
extern int eop;
extern int pre;
extern int regs[16];
extern matrix_type show_matrix;
// TimerCycles: its type has no name, so only its own file can declare it
extern CycleTimer gCycleTimer;
extern VIF_PACKET_STATUS VifPacketStatus;
extern int gTestMaxCacheUsed;
// gTestRenderedPolyTypes: its type has no name, so only its own file can declare it
// gRTestRenderedPolyTypes: its type has no name, so only its own file can declare it
extern int gTestRenderedPolyTotal;
extern int gTestRenderedVertexTotal;
extern MODEL_HIERARCHY_TYPE *hier_stack[30];
extern VU_VECTOR ps2light_pos[32][3];
extern VU_VECTOR ps2light_rgb[32][3];
extern float ps2light_falloff_start[32][3];
extern float ps2light_falloff_end[32][3];
extern int ps2light_priority[3];
extern MODEL_SECTION_TYPE *sorted_sections[2825];
extern MODEL_SECTION_TYPE *trans_sections[2825];
extern int gTransparent_sections_count;
extern int n_blocking_sections;
extern int gTestActive;
extern int gTestInActive;
extern int gTestFull;
extern int gTest_Off_Sprite;
extern int gTest_anti_expand;
extern int gTest_num_textures_uploaded;
extern int gTest_backlight;
extern _gBurrEffect gBlurEffect;
extern float gShadow_d;
extern unsigned long long awork[400];
extern sceGifPacket packetGS2;
// MainGifTag2: its type has no name, so only its own file can declare it
// gTLine2Line: its type has no name, so only its own file can declare it
extern int cloth_vert_count;
extern int gNoShadows;
extern int previous_stack;
extern int gTest_no_trans;
extern int LoadingScreenCallbackHID;
extern int LoadScreenUpdates;
extern int reg_save[200];
extern unsigned long GS_signal;

// PS2/Renderer/Character/ps2Setup.cpp
extern ARENA_LIGHT_DEFS gArena_Light_Defs;
extern int gModelTypeStart[6];
extern MEFile dummy;
extern int gHighlights;
extern int gStrip_Display;
extern int gPoly_Display;
extern int gNotPrelit;
extern int gCont_Display;
extern int gNumSections;
extern int gNumHierarchies;
extern int gNumberStandardModels;
extern int gNumPmds;
extern int gNumModelTextureInfo;
extern float model_scale;
extern int gShowStripcol;
extern MODEL_LOAD_DEF model_load_info[40];
extern int No_Names_Flag;
extern _gBackground_Sections gBackground_Sections;
extern _gStream gStream[2][400];
extern int links_to_from0[1825];
extern ModelLoad_t gModelLoad;
extern int gLoadGroup;
extern char *g_pHackTriBuf;
// gRenderModels: its type has no name, so only its own file can declare it
extern STRUCT_RENDER_OBJECT gRenderObjects[300];
extern MODEL_SECTION_STRUCT sections[2825];
extern char *gModelDataStart;
extern int G_Texture_Offsets[4];
extern int gTestAlphaBlending;
extern int use_animation_part[3][1825];
extern int gNTextures;
extern int gNumberBackgroundTextures;
extern int gStartBackgroundTextures;
extern int gBackgroundVRAM_start;
extern unsigned short gBackgroundVRAM_max;
extern char gStreamCode[614400];
extern char *gStreamCode_p;
extern int gTest_biggest_stream_code;
extern int gVRAM_memory_fifo_p;
extern int gTest_Alpha_Textures_size;
extern int gTest_Alpha_Textures_num;
extern int gTestMaxTexturesPerObject;
// conv: its type has no name, so only its own file can declare it
extern sceVif1Packet vif_pkt;
// MainGifTag: its type has no name, so only its own file can declare it
// Mip_01: its type has no name, so only its own file can declare it
// Tex_01: its type has no name, so only its own file can declare it
// Tex_02: its type has no name, so only its own file can declare it
// TexGifTag: its type has no name, so only its own file can declare it
extern int gStripLinks;
extern sceGifPacket packetGS;
extern int gTestBackgroundGeometrySize;
extern char *gLoadModelAndTexturesStartHighMemory;
extern int gTestRenderTypes[16];
extern int gNoMip_Count;

// PS2/FileIODrv/FileIODrv.cpp
extern int Use_CD_f;
extern int Use_HD_f;
extern int wadding_f;
extern CD_LOAD_DEF cd_load_info;
extern int gFileSize;
extern WAD_DEF *wad_file_ptr;
extern WAD_HDR *wad_hdr_ptr;
extern FILEDETAILS wad_file_info;
extern sceCdRMode CDmode;
extern int HD_file_id;
extern int HD_file_length;
extern int gNumFilesAllocated;
extern char *gFileBases[40];

// PS2/mpegmovie/disp.cpp
extern volatile int isCountVblank;
extern volatile int vblankCount;
extern int isFrameEnd;
extern volatile int oddeven;
extern volatile int handler_error;
extern int DISP_HEIGHT;
extern Rect g_LetterBox;

// PS2/mpegmovie/ps2Movie.cpp
extern int isWithAudio;
extern char *commandname;
extern char *VERSION;
extern VoBuf voBuf;
extern unsigned int g_SndVol;
extern VoData voBufData[2];
extern VoTag *voBufTag;
extern u_long128 *viBufTag;
extern unsigned char *mpegWork;
extern u_long128 *viBufData;
extern TimeStamp *timeStamp;
extern unsigned char *audioBuff;
extern char *defStack;
extern char *videoDecStack;
extern ReadBuf *readBuf;
extern unsigned char *readBufData;
extern int videoDecTh;
extern int defaultTh;
extern StrFile infile;
extern VideoDec videoDec;
extern AudioDec audioDec;
extern int frd;
extern unsigned int controller_val;
extern sceGsDBuff db;

// PS2/MemoryCard/Memcard.cpp
extern char *countryGameNames[5];
extern char *countryGamePaths[5];
extern int dfltCountry;
extern int currCountry;
extern MEMFILEFORMAT mcSaveFile;
extern char mcAccessEnabled_f;
extern sMCMessage gMCmsg;
extern long mcFileCount;
extern MEMFILEFORMAT mcLoadFile;
// g_sMcInfo: its type has no name, so only its own file can declare it

// PS2/streamTex/StreamTex.cpp
extern sceIpuRGB32 *g_pCscBuff;
extern ASYNC_FILE_DEF g_FileInfo;

// PS2/JoypadDrv/JoyPadDrv.cpp
extern int actuator_init[2];
extern unsigned char align[6];
extern int shock_override;
extern int active_shock;
extern int shock_pad;
extern ACTUATORDEF actuator_info[2];

// PS2/Main/PS2Main.cpp
extern CTextureManager *g_pTextureManager;
extern CSprite *g_pSpriteMan;
extern CParticleSystem *g_pParticleSystem;
extern CMeshManager *g_pMeshManager;
extern CBeamDraw *g_pBeamDraw;
extern int required_iop_list[7];
extern QWdata_t *g_pPacketSpace;

// PS2/Sound/PS2Sound.cpp
extern SPU_TRANS_DEF spu_transfer_info;
extern sceSifClientData IOP_Audio_Handle;
extern unsigned char DataToIOP[1024];
extern SOUND_INFO *soundList;
extern SOUND_INFO_DEF effects_info_list;
extern void *iop_buffer;

// XMen3/SOURCE/Gamecode/DustSystem.cpp
extern int g_iCharacterPartsDustList[6];
extern int g_iCharacterPartsDustDelay[6];
extern DustParticleInfo ManhattanParticleInfo[6];
extern DustParticleInfo SavageParticleInfo[10];
extern DustParticleInfo XMansionParticleInfo[15];
extern DustParticleInfo DangerParticleInfo[5];
extern DustParticleInfo SpaceParticleInfo[1];
extern DustParticleInfo MorlockParticleInfo[15];
extern DustParticleInfo CitadelParticleInfo[9];
extern DustParticleInfo EgyptParticleInfo[5];
extern DustParticleInfo BarParticleInfo[1];
extern DustSystem *gpDustSystem;

// XMen3/SOURCE/Gamecode/menu_particle.cpp
extern particleflag_s g_pParticleFlags[23];
extern particleflag_s g_pEmitterFlags[14];
extern keyoffset_s g_pCommandOFS[1];
extern int g_nMaxFlags;
extern int g_nMaxGenFlags;

// XMen3/SOURCE/Gamecode/neweffects.cpp
extern void (*fx_process_control[35])(GS_OBJECT_STRUCT *);
extern EFFECT_ARRAY_t g_EffectArray;
extern int g_nNumEffects;

// XMen3/SOURCE/Gamecode/newfx_gambit.cpp
extern pxVec4i vecPinkFlash;
extern pxVec4i vecBlackFlash;
extern float g_fGamCardVelocityMPS;
extern int g_iGamCardParticleTrailID;
extern int g_iGamCardParticleHitFloorID;
extern int g_iGamCardParticleHitCharID;
extern GENERATOR_DEF_t *g_pGamCardGenerator;
extern pxVec4f g_vecGamCardFloorRot;
extern _GS1 g_Gam_Sup1[2];

// XMen3/SOURCE/Gamecode/newfx_main.cpp
extern int g_KillEffects_f;
extern const int POST_KILL_RELEASE_TIME;
extern _CHARACTER_FX_FILE FX_BASTION_FileList[2];
extern _CHARACTER_FX_FILE FX_BEAST_FileList[1];
extern _CHARACTER_FX_FILE FX_BISHOP_FileList[1];
extern _CHARACTER_FX_FILE FX_BLOB_FileList[1];
extern _CHARACTER_FX_FILE FX_BPSYLOC_FileList[1];
extern _CHARACTER_FX_FILE FX_CYCLOPS_FileList[1];
extern _CHARACTER_FX_FILE FX_DARKPHO_FileList[9];
extern _CHARACTER_FX_FILE FX_FORGE_FileList[7];
extern _CHARACTER_FX_FILE FX_GAMBIT_FileList[6];
extern _CHARACTER_FX_FILE FX_HAVOK_FileList[3];
extern _CHARACTER_FX_FILE FX_JUGGERN_FileList[1];
extern _CHARACTER_FX_FILE FX_LADYDEA_FileList[1];
extern _CHARACTER_FX_FILE FX_MAGNETO_FileList[6];
extern _CHARACTER_FX_FILE FX_MYSTIQU_FileList[1];
extern _CHARACTER_FX_FILE FX_NIGHTCR_FileList[1];
extern _CHARACTER_FX_FILE FX_PHOENIX_FileList[9];
extern _CHARACTER_FX_FILE FX_PSYLOCK_FileList[1];
extern _CHARACTER_FX_FILE FX_PYRO_FileList[1];
extern _CHARACTER_FX_FILE FX_ROGUE_FileList[1];
extern _CHARACTER_FX_FILE FX_SABRETO_FileList[1];
extern _CHARACTER_FX_FILE FX_SENTINA_FileList[1];
extern _CHARACTER_FX_FILE FX_SENTINB_FileList[4];
extern _CHARACTER_FX_FILE FX_STORM_FileList[3];
extern _CHARACTER_FX_FILE FX_TOAD_FileList[1];
extern _CHARACTER_FX_FILE FX_WOLVERI_FileList[1];
extern _FX_CHARACTER g_CharacterFX[2];
extern CharLightFX g_CharLightFX;
extern BeamFX g_BeamFX[2];
extern int g_FXCurrentParticleCount;
extern int g_FXCurrentObjectCount;

// XMen3/SOURCE/Gamecode/particles.cpp
extern pxVec4f g_VecZero;
extern int load_particle_count;
extern PARTICLECOMMAND_s g_pGlobalParticleEffects[4][128];
extern PARTICLECOMMAND_t g_ParticleCommand;
extern GENERATOR_ARRAY_DEF_t g_ManagedGens;
extern PARTICLE_ARRAY_DEF_t m_ManagedParticles;
extern particle_globals_t g_GlobalParticleVars;
extern LOAD_PARTICLE_DEF load_particle_info[4];

// XMen3/SOURCE/Gamecode/particles_arena.cpp
extern _ARENA_PARTICLE_INFO ManhattanParticleEffectLookup[16];
extern _ARENA_PARTICLE_INFO SavageParticleEffectLookup[14];
extern _ARENA_PARTICLE_INFO XMansionParticleEffectLookup[19];
extern _ARENA_PARTICLE_INFO DangerParticleEffectLookup[20];
extern _ARENA_PARTICLE_INFO SpaceParticleEffectLookup[6];
extern _ARENA_PARTICLE_INFO MorlockParticleEffectLookup[22];
extern _ARENA_PARTICLE_INFO CitadelParticleEffectLookup[9];
extern _ARENA_PARTICLE_INFO EgyptParticleEffectLookup[13];
extern _ARENA_PARTICLE_INFO BarParticleEffectLookup[14];
extern ARENA_PARTICLE_SOUND g_ArenaParticleSounds[27];
extern _ARENA_PARTICLE_GEN g_ArenaParticleGens[100];

// XMen3/SOURCE/Gamecode/XMenBeamTextures.cpp
extern int g_nBeamTextures[10];

// XMen3/SOURCE/Gamecode/fe_audioUtil.cpp
extern int vol_sprite_id[2];
extern float gVolMeter;

// XMen3/SOURCE/Gamecode/fe_camera.cpp
extern FeCamFile *g_pFeCamFile;
extern FeCamFile gFeCamFile;
extern char *g_cCameraIdName[16];
extern unsigned char __ti9FeCamFile[12];

// XMen3/SOURCE/Gamecode/fe_charinfo.cpp
extern int g_LoadedCharModel[2];
extern _UnLockDlg g_UnLockDlg;
extern stCharInfo gsCharInfo[25];
extern int g_bCharLockInfo[25];
extern int g_bSkinLockInfo[25];
extern int charOutfit[2];
extern stCharInfo g_sCurrSelCharInfo[2];
extern stCharInfoLst arcadeCharLst[25];
extern stCharInfoLst versusCharLst[25];
extern stCharInfoLst survivalCharLst[25];
extern stCharInfoLst academyCharLst[25];
extern int g_VersusCharCount;

// XMen3/SOURCE/Gamecode/fe_draw.cpp
extern char *fe_text[520];
extern int G_err_msg_id;
extern int G_lit_help_info_f;
extern bool g_bNormalAnimSprites;
extern S_Menu *menu_addr[20];
extern S_Option_Menu_Pos option_menu_pos[2];
extern int opt_disp_name[9];
extern int G_menu_top;
extern int G_menu_center;
extern int G_menu_bottom;
extern int G_cerebro_menu_top;
extern int G_cerebro_menu_center;
extern int G_cerebro_menu_bottom;
extern int G_scroll_up;
extern int G_scroll_down;
extern int G_item_move_f;
extern structPXRect key_def_box[8];
extern int key_def_text[8];
extern int flash_counter;
extern GS_Object_Type *gs_background_p;
extern Helpbar_Pos_Info helpbar_pos[21];
extern int item_pos[10];
extern int cerebro_menu_item_pos[14];
extern int gTest_No_Drawn;

// XMen3/SOURCE/Gamecode/fe_drawutil.cpp
extern _ScreenTransInfo g_ScreenTransInfo;
extern _SubObjCtrlInfo g_SubObjCtrlInTitle[1];
extern _SubObjCtrlInfo g_SubObjCtrlInMain[10];
extern _SubObjCtrlInfo g_SubObjCtrlInVers[30];
extern _SubObjCtrlInfo g_SubObjCtrlInArcade[30];
extern _SubObjCtrlInfo g_SubObjCtrlInSurvival[30];
extern _SubObjCtrlInfo g_SubObjCtrlInPractice[30];
extern _SubObjCtrlInfo g_SubObjCtrlInArena[29];
extern _SubObjCtrlInfo g_SubObjCtrlInText[8];
extern _SubObjCtrlInfo g_SubObjCtrlInAudio[4];
extern _SubObjCtrlInfo g_SubObjCtrlInCcfg[4];
extern _SubObjCtrlInfo g_SubObjCtrlInScrAdj[4];
extern _SubObjCtrlInMenu g_SubObjCtrlInfo[20];
extern _SubObjAnimInfo g_SubObjAnimInfo[169];

// XMen3/SOURCE/Gamecode/fe_mcutil.cpp
extern int mc_op_f;
extern int mc_op_count;
extern int G_lit_help_info;
extern int G_block_reset_f;
extern S_MCUtilInfo g_sMcUtilInfo;
extern int G_memcard_found_f;
extern MC_MSG_INFO g_sMcMsgInfo;

// XMen3/SOURCE/Gamecode/fe_menu.cpp
extern int g_ActiveGeomIn;
extern int G_fade_out_f;
extern int G_start[2];
extern int G_ready[2];
extern int g_bSelectOpp;
extern bool g_bLoadCharModel[2];
extern pxRect screen_backup;
extern sGameOption g_sGameOption;
extern S_Option vers_option_menu[2][7];
extern S_VersOptionInfo g_sVersOptionInfo;
extern char g_eArenaType[20];
extern bool g_ArenaLockInfo[20];
extern int g_BigArenaTexId[20];
extern bool g_bSwitchCharHead;
extern bool g_bSwitchArena;
extern int g_SubArena[20];
extern int g_SubArenaName[20];
extern ArenaInfo g_stArenaInfo;
extern SubArenaInfo g_eSubArenaInfoTbl[9][6];
extern char *g_cMenuName[20];
extern S_Menu loading_menu;
extern S_Menu title_menu;
extern S_Menu main_menu;
extern S_Menu acad_menu;
extern S_Menu acad_mode_menu;
extern S_Menu stor_menu;
extern S_Menu arcade_menu;
extern S_Menu arcade_option_menu;
extern S_Menu surv_menu;
extern S_Menu surv_result_menu;
extern S_Menu vers_menu;
extern S_Menu arena_menu;
extern S_Menu sub_arena_menu;
extern S_Menu opt_menu;
extern S_Menu audio_menu;
extern S_Menu scr_adj_menu;
extern S_Menu ccfg_menu;
extern S_Menu game_option_menu;
extern S_Menu key_setting_menu;
extern S_Menu mc_menu;
extern S_Menu mc_util_menu;
extern S_Menu records_menu;
extern S_Menu Fmv_test_menu;
extern S_Menu *old_menu;
extern S_Menu *curr_menu;
extern int selected[2];

// XMen3/SOURCE/Gamecode/fe_spr_lst.cpp
extern int g_SelectFrame_x;
extern int g_SelectFrame_y;
extern int g_SelectFrame_dx;
extern int g_SelectFrame_dy;
extern int g_ArenaSelFrame_x;
extern int g_ArenaSelFrame_y;
extern int g_ArenaSelFrame_dx;
extern int g_ArenaSelFrame_dy;
extern SPRITE_INFO loading_spr_lst[5];
extern SPRITE_INFO pal_loading_spr_lst[5];
extern SPRITE_INFO char_spr_lst[41];
extern SPRITE_INFO main_spr_lst[23];
extern SPRITE_INFO vers_spr_lst[58];
extern SPRITE_INFO story_spr_lst[3];
extern SPRITE_INFO ccfg_spr_lst[18];
extern SPRITE_INFO acad_spr_lst[1];
extern SPRITE_INFO audio_spr_lst[20];
extern SPRITE_INFO scr_adj_lst[14];
extern SPRITE_INFO arena_spr_lst[39];
extern SPRITE_INFO mem_spr_lst[17];
extern SPRITE_INFO option_spr_lst[18];
extern SPRITE_INFO bg_spr_lst[5];
extern SPRITE_INFO pal_bg_spr_lst[5];
extern SPRITE_INFO legal_spr_lst[5];
extern SPRITE_INFO pal_legal_spr_lst[5];

// XMen3/SOURCE/Gamecode/feAnimInit.cpp
extern int g_ArenaObjIds[22];
extern int g_ArenaObjBIds[22];
extern int g_ArenaObjDIds[22];
extern int g_CharSelHeadObjIds[24];
extern int g_CharheadObjIds[24];
extern _SubObjInitInfo g_SubObjInitInfo[169];

// XMen3/SOURCE/Gamecode/feMeshProc.cpp
extern int g_LastGsObjNum;
extern _FE_MESH_INFO g_FeMeshInfo[10];
extern _FE_MENU_MESHES g_FeMenuMeshes[21];
extern int MAX_FE_MESHS;
extern int MAX_FRAME;
extern float gMeshPos[4][3];

// XMen3/SOURCE/Gamecode/feStreamTex.cpp
extern int g_iTotalTexChannels;
extern IDEC_MOVIE g_MovieInfo[6];

// XMen3/SOURCE/Gamecode/fmv_play.cpp
extern StrInfo *pal_movie_list[48];
extern StrInfo *movie_list[48];

// XMen3/SOURCE/Gamecode/Frontend.cpp
extern short gSecretTime;
extern int gFrontendState;
extern int g_ShowDlgTime;
extern bool g_MapUnLock_f;
extern int g_iDelayTime;
extern int soft_reset_f;
extern int G_str_play_f;
extern int in_frontend_f;
extern int key_count;
extern int g_DefaultChar[2];
extern short gSecretCurrButton;

// XMen3/SOURCE/Gamecode/story.cpp
extern SS_TIMER_POS SS_Time;
extern STORY_CONTINUE Story_Continue;
extern _StoryMapData g_StoryMapInfo[7];
extern _StoryMatchData g_StoryMatchInfo[25];
extern StoryFMVData g_StoryFMVInfo;
extern SCS_STORY_CHAR_SELECT g_Scs;
extern StoryProgData g_StoryProgression;
extern ST_RAND_OPPONENT ST_Rand_Opp;

// XMen3/SOURCE/Gamecode/anim_bis.cpp
extern BISHOP_CHARGE g_Bis_Charge;
extern int pBis_Charge_Lookup[4];

// XMen3/SOURCE/Gamecode/Anim_bps.cpp
extern int gTest_face;

// XMen3/SOURCE/Gamecode/Anim_cyc.cpp
extern int gTest_Hand_frame;
extern int gTest_Hand_on;
extern int gTest_Head;

// XMen3/SOURCE/Gamecode/Anim_for.cpp
extern _FORGE_SUPER_STANCE Super_Stance[2];

// XMen3/SOURCE/Gamecode/Anim_mag.cpp
extern _deflector cloak_subset_magneto[10];

// XMen3/SOURCE/Gamecode/anim_nig.cpp
extern int g_Nig4_Anim_Lookup[3];
extern NIG_LEVEL4 g_Nig4;
extern _BAMF g_Bamf[2];

// XMen3/SOURCE/Gamecode/Anim_pho.cpp
extern _deflector cloak_subset_phoenix[16];

// XMen3/SOURCE/Gamecode/anim_rog.cpp
extern int Rogue_Steal_List[25];

// XMen3/SOURCE/Gamecode/Anim_sto.cpp
extern _deflector cloak_subset_storm[16];

// new in this release; most of the names are ours
extern AI_DIFF g_AI_Diff[13];                       // our name
extern int Seq_Counter_Front[2];                    // our name
extern int Seq_Counter_Back[2];                     // our name
extern int Seq_Counter_Down[2];                     // our name
extern int g_iSeperation;                           // our name; how far the two fighters are from each other
extern int g_iAI_Attack_Max;                        // our name; how far my_AI_Container.Learn.iAttack_Count goes
extern int g_iAI_Test_Diff;                         // our name; unless one of the two is -1, the computer plays with this difficulty
extern int g_iAI_Test_Level;                        // our name; and with this stage, in the modes that set none themselves
extern int g_iAI_Counter_Rate;                      // our name; what func_00106E98 divides to get the chance of a counter
extern int unknown_0022A110;                        // our name; nothing uses it
extern int g_iAI_Block_Max;                         // our name; after so many frames of blocking comes a counter
extern int g_iAI_Throw_Rate;                        // our name; one frame in so many brings a jump at an opponent who flies
extern int trig_last_anim[2];                       // our name
extern int last_demo;                               // our name
extern unsigned int idle_start_time;                // our name; when the last button was pressed, in milliseconds
extern unsigned int idle_limit;                     // our name; how long to wait, in milliseconds
extern int idle_timer_f;                            // our name; does the time run?
extern TURNING_SUB turning_subs[58];                // our name
extern int turning_subs_set_f;                      // our name; they have their first directions
extern float camera_max_height;                     // our name; the y axis points down
extern float camera_min_height;                     // our name
extern int switch_sides_delay;                      // our name
extern int iFoot_Lock_Range;                        // our name; how far a locked foot may be from the line of an attack to be put onto it
extern int iBack_Dash_Frames;                       // our name; so long a dash backward can't turn into a walk
extern char *magneto_animation_order_detailed[123]; // our name
extern CLOTH_HAIR cloth_param_nightcrawler;         // our name
extern CLOTH_HAIR cloth_param_bpsyloc;              // our name
extern CLOTH_HAIR cloth_param_gambit;               // our name
extern int char_list_place[25];                     // our name
extern int arcade_ending_asset[24];                 // our name
extern int iDelayed_Controller_Check;               // no warning that a controller is missing in the first frames
extern int arcade_finished_f[3];                    // our name; for each difficulty. Nothing reads it
extern float multi_hit_scaling[4];                  // our name; the same for animations that hit several times
extern float unknown_00235210;                      // our name; so much higher the first Sentinel flies than the others
extern int callout_green[4];                        // our name
extern int callout_white[4];                        // our name
extern int callout_blue[4];                         // our name
extern int callout_pink[4];                         // our name
extern CALLOUT callouts[2];                         // our name
extern int super_full_pitch[4];                     // our name
extern int super_full_volume[4];                    // our name
extern int story_lost_f;                            // our name; fight 23 of the story was lost
extern char own_defeat_anims_f[25];                 // our name; Juggernaut, the first Sentinel and Blob have their own, animations 35 to 37
extern SFX_CNTL_DEF bar_sound_list[4];              // our name
extern FE_TEXTURE_INFO loading_texture_info[54];
extern FE_TEXTURE_INFO ending_texture_info[24];
extern int g_eaLoadingSprites[2];                   // our name; the only kind of sprite on the loading screen
extern int gNoWalls_f;                              // our name; no wall stops anything. Nothing sets it
extern int g_door_wall_f;                           // our name; 1 while the wall that is tested is one that SetArenaCollision switches, and outside of a test
extern int gTest_anti_date;                         // our name: they leave out the points whose alpha in the frame buffer has its highest bit set
extern unsigned char font_small_accents[128];       // our name
extern unsigned char font_small_signs[40];          // our name
extern unsigned char font_large_signs[40];          // our name
extern unsigned char font_large_accents[128];       // our name
extern int unknown_0026B4E4[5][3];                  // our name; colours? Nobody reads them
extern pxVec4f zero_light;                          // our name
extern float shadow_scale_1;                        // our name
extern float gShadow_Sort_Scale;                    // our name
extern int unknown_0026BA70;                        // our name; nobody reads it and the next two
extern int unknown_0026BA74;                        // our name
extern int unknown_0026BA78;                        // our name
extern int gTest_first_section;                     // our name; where ps2DrawSortedAndClippedModel begins in sorted_sections
extern int even_odd_buffer;                         // which of the two places in the scratchpad the last section went to
extern int last_slot;                               // our name: see FindFreeSlot; tgtNew_LoadTextureRange sets both
extern int slots_in_a_row;                          // our name
extern int movie_width;                             // our name: the size of the film's pictures
extern int movie_height;                            // our name
extern int (*movie_callback)(int);
extern int unknown_0026C3DC;                        // our name; nobody reads it
extern int reqSpace;                                // in KB
extern int stopwatch_runs_f;
extern int g_AssetName[128];                        // our name
extern int g_AssetHint[128];                        // our name
extern S_Asset g_Assets[128];                       // our name
extern int g_InitCharLock[25];                      // our name
extern int g_bSecondSkinLock;                       // our name
extern int g_bThirdSkinLock[25];                    // our name
extern int g_SecondSkinAsset[24];                   // our name
extern int g_ThirdSkinAsset[24];                    // our name
extern int g_SkinAsset[24];                         // our name
extern int g_CharListIds[25];                       // our name
extern int g_CharLockAgain[25];                     // our name
extern int g_SelectFrameTex[2];                     // our name; the texture of each player's frame around a small picture
extern int g_RandomFrameTex[2];                     // our name; and around the wider one of the random choice
extern int g_bNoUnlockDlg;                          // our name; 1 when a game was loaded: frontend then doesn't announce what it has unlocked
extern int g_bDimMenu;                              // our name; a message stands in front of the menus, which are drawn darker
extern int g_bNoPadMsgBack;                         // our name; a player has left the message of the versus menu with the triangle button
extern int g_bAssetMsg;                             // our name; assets_menu shows a message about the chosen line
extern int g_bStartStory;                           // our name; story mode was chosen in main_menu: frontend shows a film first and then begins with the story
extern int g_bPracticeArena;                        // our name; practice: both fighters are chosen, and arena_menu goes back to acad_menu
extern int g_bOutfitChosen[2];                      // our name; the player has chosen the costume as well
extern int g_OtherOutfit[8];                        // our name
extern S_OutfitMenu g_sOutfitMenu[2];               // our name
extern S_Menu *prev_menu;                           // our name; the menu that was seen before old_menu. Nothing reads it
extern S_Menu show_asset_menu;
extern S_Menu assets_menu;
extern int g_FirstArena[9];                         // our name
extern int paused_text[2];                          // "paused"
extern int no_pads_text[2];                         // "Please reinsert the controller to continue."
extern int no_pad1_text[2];                         // "The controller in controller port 1 has been removed."
extern int no_pad2_text[2];                         // "The controller in controller port 2 has been removed."
extern int old_char_sel[2];                         // our name; the choice of each player in the frame before
extern int old_arena_sel[2];                        // our name
extern SPRITE_INFO title_spr_lst[2];                // our name
extern SPRITE_INFO pal_title_spr_lst[2];            // our name
extern SPRITE_INFO pal_main_spr_lst[23];            // our name
extern SPRITE_INFO stor_spr_lst[2];                 // our name
extern SPRITE_INFO pal_stor_spr_lst[2];             // our name
extern SPRITE_INFO game_option_spr_lst[14];         // our name
extern SPRITE_INFO assets_spr_lst[15];              // our name
extern int gSecretSequence[7];                      // our name
extern int g_bNoSoftReset;                          // our name; a memory card is in use, so SoftReset does nothing
extern int g_bPlayCredits;                          // our name; the credits are to be shown. Nothing sets it
extern STORY_LEVEL story_level[25];                 // our name
extern _deflector cloak_subset_gambit[8];           // our name
extern GS_Object_Type *gpLenseCrackObject[2];       // our name; for each player the object of the picture that covers the whole screen. NULL until it is used
extern int end_intro_end_frame;                     // our name; the frame that ends the introduction
extern int unknown_002B7084;                        // our name; how far when_hit has come with the last hit. Nothing reads it
extern int panel_base_y;                            // our name; the panel's height on the screen once it has slid in
extern int __snmodel_info;
extern float gCloth_time;                           // our name; how long the last hair or cloak took
extern float stopwatch_lines;
extern float stopwatch_last_count;
extern gsDrawDecalQuad *pCopyQuad;                  // our name
extern int trans_section_start;                     // the first section in sorted_sections that the first pass has put behind the others
extern int num_moving_sections;                     // our name
extern int max_player_sounds;                       // how many entries each of player_sounds has room for
extern SOUND_INFO *player_sounds[2];                // our name: what PS2SoundBackupPlayerSounds has copied, for each player
extern int __sng_RandomChar;
extern int __sng_RandomArena;
extern int g_iMenuState;                            // our name; 1: the menu stands, 2: the old one goes out, 3: the new one comes in
extern short g_Sub_Char_Trail_RGBS[25][10][12][2][3]; // a colour for each trail of a costume, or -1
extern int survival_wins_now[25];
extern pxVec4f *ceiling_splines[6][2];              // our name; the ceilings of each area
extern int area_part_count[9];                      // our name; how many of object_process_list belong to each area
extern OBJPROCINFO **area_parts[9];                 // our name; and which
extern spriteinfo_t loadingSpriteInfo;              // our name
extern int loadingTextureNum[4];                    // our name; the textures of the loading screen
extern gsDrawDecalQuad copyQuad;                    // our name
extern VU_VECTOR camera_planes[6];                  // our name
extern pxVec4f camera_plane;                        // our name; where func_0019DBD0 works on one of them
extern u_int *packet_marks[16];                     // our name; where the parts of the frame begin in its packet. Nothing reads it
extern MODEL_SECTION_TYPE *moving_sections[400];    // our name: the sections of the arena whose textures move or change
extern RandomSelect g_RandomChar[2];                // our name; one for each player
extern RandomSelect g_RandomArena;                  // our name
extern SPRITE_INFO pal_vers_spr_lst[58];            // our name
extern SPRITE_INFO pal_arena_spr_lst[39];           // our name
extern int gSecretButtons[7];                       // our name; the buttons that were pressed for the secret

#endif
