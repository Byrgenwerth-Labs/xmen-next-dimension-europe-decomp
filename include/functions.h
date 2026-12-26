// Written by tools/extract.py from the American build's records and the tables in config/. Do not edit.
#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "types.h"

// XMen3/SOURCE/Gamecode/AI.cpp
int Get_AI(int iPlayer, int padd);
void Get_AI_Sequence(int padd, int iPlayer, G_Object_Type *object_p);
void Play_AI_Sequence(int *padd, SEQUENCE *pSeq, int iPlayer, G_Object_Type *object_p);
void Play_Temp_AI_Sequence(int *padd, int iPlayer, G_Object_Type *object_p);
void Write_AI_Sequence(int iPlayer, int iSeq);
void Load_AI_Data(int iPlayer, char *pData);
int Menu_New_AI();
int Flip_AI_Controls(int iPadd, G_Object_Type *object_p);
void Find_Active_Events(int iPlayer, int iOpp, G_Object_Type *object_p, G_Object_Type *opp_p);
int Choose_Active_Event(int iPlayer);
void Choose_AI_Action(int iEvent, int iPlayer, G_Object_Type *object_p, G_Object_Type *opp_p);
int Check_For_Active_Seq(int iPlayer);
void Choose_AI_Final_Action(int iPlayer, G_Object_Type *object_p, G_Object_Type *opp_p);
void Check_Action_Validity(int iAction, SEQUENCE *pSeq, int iPlayer, G_Object_Type *opp_p, G_Object_Type *object_p);
int Sort_Weapon_Part(G_Object_Type *opp_p);
void Check_For_Sequence_Interrupt(FILTER *pFilter, int iPlayer, G_Object_Type *object_p, G_Object_Type *opp_p);
void Assign_Previous_Sequence(int iPlayer);
void AI_Flag_Manage(int iPlayer, int iId);
int Merge_Random_Value(int iPlayer, SET_SEQUENCE_NODES *Sequence);
void Write_AI_Diff(int iPlayer, AI_DIFF *Diff, int iIndex);
void Set_Up_AI_Test(int iPlayer1_AI_On_Off, int iPlayer2_AI_On_Off);
int Add_Random_Value(int iNode_Rand, int iDiff, int iLevel);
void AI_Learn(int iPlayer, int iOpp, G_Object_Type *object_p, G_Object_Type *opp_p, int iEvent);
int AI_Merge_Learned_Values(int iPlayer, int iRand_Merge, SET_SEQUENCE_NODES *Sequence);
void Update_AI_Character(int iCharacter);
void Init_AI_Character(int iCharacter);
void Disable_AI_Character(int iCharacter);
void AI_Do_Reaction_Controls(G_Object_Type *object_p);
int func_00106E98(int iPlayer, int kind);
void func_00107928(int player, int event, int kind);

// XMen3/SOURCE/Gamecode/Anim.cpp
int NullSpecialEffects();
void Update_Animations();
int check_natural2(G_Object_Type *object_p);
void check_natural();
void default_end_anim(int i, G_Object_Type *object_p);
void AdjustYOffsets(G_Object_Type *object_p);
void upd_anim1();
float dist_2d(float vx, float vz);
void do_apex(G_Object_Type *object_p);
int check_shared(int i, G_Object_Type *object_p);
int sign(int t);
int DoRisingAttack(G_Object_Type *object_p);
int IsCharacterInAnIdleAnimation(G_Object_Type *object_p);
void upd_anim2();
void from_blk_high(int i, G_Object_Type *object_p);
void from_blk_low(int i, G_Object_Type *object_p);
void from_blk_jump(int i, G_Object_Type *object_p);
void Do_Tech_Roll(G_Object_Type *pObject);
void Do_Rising_Attack(G_Object_Type *pObject);

// XMen3/SOURCE/Gamecode/Animtrig.cpp
void Pre_Scan_Triggers_To_Frame(G_Object_Type *object_p, int anim, int cframe);
void Scan_Triggers_To_Frame(G_Object_Type *object_p, int anim, int lframe, int cframe);
void Copy_Triggers(G_Object_Type *attacker_p, G_Object_Type *opp_p);
void Do_Triggers(int character);
void DoBarclaySounds(G_Object_Type *object_p, int type);
void setup_events();
void general_triggers(G_Object_Type *object_p, int event, long value, int cframe);
int Swap_Character_Animation(int iPlayer, int *pAnim);

// XMen3/SOURCE/Gamecode/arcade.cpp
void Init_Arcade_Progression();
void Update_Arcade_Progression();
void Set_Arcade_Opponent_Order();
void Set_Arcade_Arena_Order();
void Randomize_List(int *pList, int iNum_Elements);
bool Is_New_Arcade_Map();
void Press_Start_To_Join(int iFlag);

// XMen3/SOURCE/Gamecode/Async.cpp
bool UploadSoundData(int type, char *ptr, int mem);
int ProcessLoadedSound(ASYNC_FILE_DEF *file_info_p);
void LoadGameSounds(int type, int mem);
int ProcessLoadedAnimSets(ASYNC_FILE_DEF *file_info_p);
int ProcessLoadedAnimEvents(ASYNC_FILE_DEF *file_info_p);
int ProcessLoadedAnimEventPointers(ASYNC_FILE_DEF *file_info_p);
int ProcessLoadedAnimations(ASYNC_FILE_DEF *file_info_p);
void LoadGeneralAnimations();
void LoadArenaData();
int ProcessLoadedThrowAwayData(ASYNC_FILE_DEF *file_info_p);
int ProcessLoadedKeepData(ASYNC_FILE_DEF *file_info_p);
int ProcessLoadedCharacterAnimations(ASYNC_FILE_DEF *file_info_p);
void LoadCharacterData(int charac, int type, int sub_type, int mem, int sound_mem);
void LoadCharacterData4Fe(int charac, int type, int sub_type, int mem, int sound_mem);

// XMen3/SOURCE/Gamecode/unnamed_00113C30.cpp
int func_00113C30();
int func_00113C88();
int func_00113CF0();
int func_00113D28(int frame);
int func_00113D88(int frame);
int func_00113E08(int movie, unsigned int volume, int (*callback)(int));
void func_00113F58();
int func_001141E0();
void func_00114230(int what);
int func_001142E8();
int func_00114380(int what);
void func_001144D8();
void func_00114528();
void func_00114560(long seconds);
int func_001145C0(int what, long seconds);

// XMen3/SOURCE/Gamecode/Backgrnd.cpp
void func_001146E0(float sort_adjust);
void SetSubsHiddenFlag(int obj, int flag);
int CheckSubsHiddenFlag(int obj);
void InitArenaSound();
void Initialise_Background();
void UpdateManhattanArena();
void UpdateSavageArena();
void UpdateXMansionArena();
void UpdateDangerArena();
void UpdateSpaceArena();
void func_00115548();
void UpdateMorlockArena();
void UpdateCitadelArena();
void UpdateEgyptArena();
void UpdateBarArena();
void Update_Background(int Background_Number);
void func_00115798();
void show_arena_objects();
void set_arena_general_info();
void AllocateArenaSubsMemory();

// XMen3/SOURCE/Gamecode/beamsystem.cpp
void BeamSystem_Initialize();
void BeamSystem_UnInitialize();
BEAM_OBJECT_DEF_t *BeamSystem_GetSlot(int nPriority);
void BeamSystem_KillBeam(beamdesc_t *pBeamRemove);
beamdesc_t *BeamSystem_CreateBeam(beamdesc_t *pBeamAdd);
void BeamSystem_BuildBeamLine(beamdesc_t *pBeam, float *start, float *end);
void BeamSystem_SetBeamLine(beamdesc_t *pBeam);
void BeamSystem_Update();
void func_00116108();
void BeamSystem_ResetStartObjectIterator();
beamdesc_t *BeamSystem_GetBeamByStartObject(void *pObject);
beamdesc_t *BeamSystem_GetBeamByNonStartObject(void *pObject);
bool BeamSystem_ActiveBeams();

// XMen3/SOURCE/Gamecode/calculat.cpp
float LesserOf2Floats(float point1, float point2);
float Distance_2D_Float(float x1, float y1, float x2, float y2);
float Distance_3D_Float(float x1, float y1, float z1, float x2, float y2, float z2);
float Distance_3D_vec4_t(float *point1, float *point2);

// XMen3/SOURCE/Gamecode/camera.cpp
void func_00116320();
void FindFocusObjects();
int ObjectMoving(G_Object_Type *object_p);
void CalculateTargetPosition(float *centx, float *centy, float *centz);
void CalculateCameraPosition();
void AddCameraShake();
char *check_for_canned_camera(G_Object_Type *object_p, int suggested_cam, int cam_anim);
int Get_Camera_Length(char *sc_address);
int Get_Num_Camera_Frames(char *sc_address);
int get_canned_anim(G_Object_Type *object_p);
void NewSetCameraFrameRelative3D(int ver, int frame, CAMERA_FRAME_DEF *cam_frame, float x, float y, float z, float yr, int dir);
void New_Update_Camera_Sequence_Relative(int frame, float x, float y, float z, float yr, int dir, char *sc_address);
void Reset_Canned_Camera();
int CannedCameraControl();
void ProcessCameraLineOfSight();
void Position_Camera();
void Second_Canned_Camera2();
void Position_Camera2();
void Get_Cam_Forward(float *vec);
void Get_Cam_Down(float *vec);
void Get_Cam_Right(float *vec);
void Update_Cam_Vectors();

// XMen3/SOURCE/Gamecode/charact.cpp
void InitCharacter(G_Object_Type *object_p, int i);
void InitialiseCharacter2(int ch);
void set_individual_links(int i);
void set_body_parts(int ch);
void Init_moves_to_anims();
void init_jump();
void Initialise_Per_Limb(G_Object_Type *object_p);
int get_dying_type(int opp);
int get_dying_type_wall(int opp);
void get_snap_to_face(int attacker, int opp);
int get_reaction_direction(int attacker, int opp);
int get_reaction_type(int opp);
int get_attacker_reaction_type(int opp);
int get_wall_reaction_type(G_Object_Type *opp_p);
void init_default_reaction();
int CheckBeamToPoint(beamdesc_t *pBeam, float *point, float *intersection);
int CheckInitialBeamToCharacterCollision(beamdesc_t *pBeam, G_Object_Type *pObject);
int CheckBeamToCharacterCollision(int attacker, int character, int body_part);
int Character_Is_Hit_Weapon(int i, int attacking_part, int j, int k);
void Init_Character_Specific_Cameras(G_Object_Type *pObject);
void Hide_And_Unhide_Parts(int iObj_Number, int iId, bool iOn_Off_f);
void func_0011E610(G_Object_Type *object_p);

// XMen3/SOURCE/Gamecode/cmb_rate.cpp
void StartComboRating(int player, int hits);
void UpdateComboRating(int player);
void ResetComboRating();

// XMen3/SOURCE/Gamecode/collide.cpp
void DoWallShock(G_Object_Type *object_p);
void check_wall_animation(G_Object_Type *object_p, int vel, int flags);
void found_collision(G_Object_Type *object_p, float dx, float dz, int flags);
int Get_Nearest_Wall_Angle(G_Object_Type *object_p);
void Update_Collision_Spheres();
int check_perimeter2(int i, int range);
void check_perimeter(int i);
int CheckUninterruptable(G_Object_Type *attacker_p, G_Object_Type *opp_p);
void Uncollide();
int Get_Facing_Relative(int iPlayer, int iOpponent);
void Slide_Attacker_Away_From_Wall(int iAttacker, int iReactor);
void Do_Ceiling_Collision(int iPlayer_Obj);

// XMen3/SOURCE/Gamecode/control.cpp
void Find_Nearest_Player(int i, float vx, float vz, int *nearest_player_p, float *nearest_dist_p);
void Find_Nearest_Player_Ahead(int i, int *nearest_player_p, float *nearest_dist_p);
float angle_diff(float a1, float a2);
float angle_diff_rad(float a1, float a2);
void start_tween_animation(int i, int anim, int frame, int steps);
void start_tween_no_resets_animation(int i, int anim, int frame, int steps);
void start_tween_animation_flip(int i, int anim, int frame, int steps);
void set_foot_lock(G_Object_Type *object_p, int part);
void Change_Character_State(G_Object_Type *object_p, int iNew_State);
void set_high_low_state(G_Object_Type *object_p);
int IsCharacterMidCombo(G_Object_Type *object_p);
void clear_buffered_moves(int charac);
void set_always_fly(int i);
void set_fly_attack(G_Object_Type *object_p, int anim);
void check_jump(int i, G_Object_Type *object_p, int padd);
void tween_lock();
void check_charge(G_Object_Type *object_p);
void Turn_To2(float ang, G_Object_Type *object_p, int nearest_dist);
void pre_block(int i, G_Object_Type *object_p);
float Get_Speed(G_Object_Type *object_p, int anim);
void navigation_choose_move(int i, G_Object_Type *object_p, int movement, int direction);
int Can_Turn(G_Object_Type *object_p);
void reset_initial_direction(G_Object_Type *object_p, int direction);
unsigned int add_combo_direction(G_Object_Type *object_p, int padd);
void CalcFrameOffsetAdjust(int i, G_Object_Type *object_p, int anim1, int frame1, int anim2, int frame2, int tween);
int CheckForGunType(G_Object_Type *object_p, button_node_tag *cnode_p, int anim);
void playback_combo(int i, G_Object_Type *object_p);
void do_combo(int i, G_Object_Type *object_p, int padd);
void uncrouch(int i, G_Object_Type *object_p);
void try_crouch(int i, G_Object_Type *object_p);
void check_crouch(int i, G_Object_Type *object_p, int padd);
void ClearHardLineInfo(G_Object_Type *object_p);
float GetFaceCharacterAngle(int charac, int opponent);
float GetOpponentDirection(int charac, int opponent);
float CalculateSeperation(G_Object_Type *charac, G_Object_Type *opponent, float dx, float dz);
void CheckCharacterSeperation(G_Object_Type *charac, G_Object_Type *opponent, float seperation, float dx, float dz);
int ReverseControls(int padd);
void FlyingMovement(G_Object_Type *object_p, int anim, NAVANIMS *nav_anims, int dir);
void Control();
void Update_Analogue_Navigation(int player, int *pPad);
void func_0012AB40();
void Set_Walk_Direction(G_Object_Type *pObject, int iNew_Direction);
void Set_Fly_Navigation_Breakout(G_Object_Type *object_p, float *pSpeed);
float Set_Analogue_Walk_Speed(G_Object_Type *pObject, float fSpeed, int iWalk_Dir_Flag);
void Super_Meter_Transfer(G_Object_Type *pObject, int iPad);
int Check_Large_Rotation(G_Object_Type *object_p, int iAnim, int iFlag);

// XMen3/SOURCE/Gamecode/Debug.cpp
void assert_m(char *string1, char *file, char *func, int lin);
void clear_stuff(int i, G_Object_Type *object_p);
int check_air_throw(G_Object_Type *object_p, G_Object_Type *throwee_p, int anim);
void check_throw();
void ForceThrowPositioning(G_Object_Type *thrower_p, G_Object_Type *throwee_p);
void start_throw_or_tween_animation(int i, int anim, int frame, int steps, int flag);
void start_throw_or_tween_animation_immediately(int i, int anim, int flag);

// XMen3/SOURCE/Gamecode/defines.cpp
void Set_Flags();

// XMen3/SOURCE/Gamecode/DRAW.CPP
void Draw_AllChars();
void Draw_All();
void Draw_All_No_Updates();

// XMen3/SOURCE/Gamecode/drawtext.cpp
int ProcessLoadedGameFont(ASYNC_FILE_DEF *file_info_p);
void LoadGameFont(int file, int type, int mem, int vram);
void InstallFont();
void PrintString(int x, int y, int brightness, int size_flag, char *string_ptr);
void PrintStringCentered(int x, int y, int brightness, int size_flag, char *string_ptr);
void PrintStringScaled(int x, int y, int brightness, int size_flag, char *string_ptr, float xscale, float yscale);
void PrintStringCenteredScaled(int x, int y, int brightness, int size_flag, char *string_ptr, float xscale, float yscale);
int GetPixelLengthLarge(char *str_p);
int GetPixelLength(char *str_p);
float CalTextScaleX(char *pStr, int iFontType, int iMaxWidth);
void tgtRenderText();
void tgtResetText();

// XMen3/SOURCE/Gamecode/Extras.cpp
int Load_Background_Extras();
void Create_Dupe_Extra_Characters();
int func_0012DA08(float x, float z);
void Update_Extra_Apoc(GS_Object_Type *pGSObject);
void Update_Extra_Ptera(GS_Object_Type *pGSObject);
void Update_Extra_SchoolgirlA(GS_Object_Type *pGSObject);
void Update_Extra_SchoolgirlB(GS_Object_Type *pGSObject);
void Update_Extra_Chariot(GS_Object_Type *pGSObject);
void Update_Extra_Rat(GS_Object_Type *pGSObject);
void Update_Bot1_Space(GS_Object_Type *pGSObject);
void Update_Extra_Helicopter(GS_Object_Type *pGSObject);
int Hide_Unhide_Extras_Objects(GS_Object_Type *pGSObject);

// XMen3/SOURCE/Gamecode/Fade.cpp
void UpdateFadeValue(GS_Object_Type *sobject_p);
void func_0012E838();
void InitFadeObject();
void ReleaseFadeObject();

// XMen3/SOURCE/Gamecode/GameEvents.cpp
void InitGameEventsSystem();
void GameEventsInit_System(int iSystemEventsCount);
void GameEvents_VariableSetup();
void GameEventsSetup_Visible(VarList_Visible *pVisibleList, int iCount);
void GameEventsSetup_SystemGroup(VarList_EventGroup *pEventGroupList, int iCount);
void GameEventsSetup_SystemSplineFlags(VarList_EventSplineFlags *pEventSplineFlagsList, int iCount);
void GameEventsSetup_SystemObjectFlags(VarList_EventObjectFlags *pEOFList, int iCount);
void GameEventsSetup_SystemTriggerFlags(VarList_EventTriggerFlags *pETFList, int iCount);
void GameEventsSetup_SystemEffects(VarList_EventEffects *pEEList, int iCount);
bool GameEvent_Reset(GameEvent *pGameEvent, int iGameEventID);
void GameEvents_Reset();
void start_peds();
void GameEvents_Update(GameTask *pGameTask);
void GameEventUpdate_System(GameEvent *pGameEvent);
void GameEventCheck_System(GameEvent *pGameEvent);
void GameEvents_SetGSRotation(float (*in_matrix)[4], int iSubObjectID, float fRotSpeed, PMEVar_EventObjectFlags eEOFlags);
void GameEvents_CopyGSMatrix(int iSubDestObjectID, int iSubSourceObjectID);
bool GameEvents_StartEventViaID(int iEventID);
void GameEvents_StartEvent(GameEvent *pGameEvent);
void GameEvents_EndEvent(GameEvent *pGameEvent);
int GameEvent_GetTime(PMEVar_EventSplineFlags iFlags, int iFrameInterval);
GAME_CHUNK_CONTAINER *GameEvent_FindChildGCC(GameEvent *pGameEvent, GAME_CHUNK_CONTAINER *pParentGCC);
GAME_CHUNK_CONTAINER *GameEvent_FindYoungestChild(GameEvent *pGameEvent, GAME_CHUNK_CONTAINER *pParentGCC);

// XMen3/SOURCE/Gamecode/GameInit.cpp
void InitPermanentGameData();
void DeInitPermanentGameData();
void InitGeneralGameData();
void GeneralGameInit4Fe();
void PartialGameDataReset();
void DeInitGeneralGameData();

// XMen3/SOURCE/Gamecode/Gameload.cpp
void setup_nav_lookup(int ch);
void make_all_abs_to_rel();
void SetControllersConfig();
void set_Animation_Info(int character_type);
int ProcessLoadedCamera(ASYNC_FILE_DEF *file_info_p);
void LoadArenaCameras();
int ProcessLoadedParticleTextures(ASYNC_FILE_DEF *file_info_p);
void LoadParticleTextures();
int ProcessLoadedObjectTextureWad(ASYNC_FILE_DEF *file_info_p);
void LoadObjectTextureWad(int file, int model, MASTER_ENUM model_type, int mem, unsigned int vram, ASYNC_FLAGS flags);
void LoadObjectDamageTexture(int file, int model, MASTER_ENUM model_type, int mem, unsigned int vram, ASYNC_FLAGS flags);
int ProcessLoadedObjectModel(ASYNC_FILE_DEF *file_info_p);
void LoadObjectModel(int file, MASTER_ENUM model, int object, int mem, unsigned int vram, int group);
int ProcessLoadedObjectEffect(ASYNC_FILE_DEF *file_info_p);
void LoadObjectEffect(int file, int player, MASTER_ENUM type, int mem);
int ProcessLoadedObjectTexture(ASYNC_FILE_DEF *file_info_p);
void LoadObjectTexture(int file, int type, int mem, unsigned int vram, ASYNC_FLAGS flags);
int Loaded_Texture_To_Memory(ASYNC_FILE_DEF *file_info_p);
int ProcessLoadedLoadingScreenTexture(ASYNC_FILE_DEF *file_info_p);
int ProcessLoadedFrontSpriteTexture(ASYNC_FILE_DEF *file_info_p);
int ProcessLoadedFrontSpriteTextureWad(ASYNC_FILE_DEF *file_info_p);
void LoadLoadingScreenTexture(int file, int type, int *texnum, int mem, unsigned int vram);
void LoadFrontSpriteTexture(int file, int type, int *texnum, int mem, unsigned int vram);
void LoadFrontSpriteTextureWad(int file, int type, int *texnum, int mem, unsigned int vram);
void InitFileInfoCounters();
void SetPlayerOneFiles();
void SetPlayerTwoFiles();
void func_00131E98(int player);
void Load_Data_For_Game();
void LoadNewCharacterData(int player, int type);

// XMen3/SOURCE/Gamecode/GameMem.cpp
void InitialiseVRAMDataBlocks();
void InitialiseObjectDataBlocks();
void InitialiseCharacterDataBlocks();

// XMen3/SOURCE/Gamecode/Gamepsx.cpp
button_node_tag *find_main_nodes(int type, button_node_tag *node_p);
void clear_main_nodes(int type);

// XMen3/SOURCE/Gamecode/GameTasks.cpp
void InitGameTaskSystem();
GameTask *AddGameTask(void (*pFunction)(_GameTask *));
void RemoveGameTask(GameTask *pGameTask);
int UpdateGameTasks(int iTaskID);

// XMen3/SOURCE/Gamecode/HitFX.cpp
void HitFX_Initialize();
HitFX *HitFX_GetHitFX();
void HitFX_FreeHitFX(HitFX *pHitFX);
HitFXMember *FindHitFXDef(HitFX *pFind);

// XMen3/SOURCE/Gamecode/ingame_menu.cpp
int Check_Pause();
int Check_Controller();
int InGame_Menu_Ctrl(S_InGame_Menu *pmm, int pad);
void General_InGame_Func(S_InGame_Menu *pmm);
void Exit_Confirm_Func(S_InGame_Menu *pmm);
void Ccfg_InGame_Func(S_InGame_Menu *pmm);
void Practice2_InGame_Func(S_InGame_Menu *pmm);
void MoveLst_InGame_Func(S_InGame_Menu *pmm);
void Init_Story_Char_menu(S_InGame_Menu *pmm);
void Story_Char_Choice_Func(S_InGame_Menu *pmm);
void Vers_Char_Choice_Func(S_InGame_Menu *pmm);
void Draw_InGame_Menu(S_InGame_Menu *pmm);
void Draw_InGame_MoveLst(S_InGame_Menu *pmm);
void Draw_InGame_CcfgMenu(S_InGame_Menu *pmm);
void Draw_Prac2Menu(S_InGame_Menu *pmm);
void Draw_Vers_Char_Menu(S_InGame_Menu *pmm);
void PrintMenuText(S_InGame_Menu *pmm);
void doMenuAction(int act);
int SetArcadeOpponent(int iCharType);
void RandomizeArenaTbl();
bool isArenaEnable(int iArena_Id);
bool isCharEnable(int iCharId);
void InitCountDownTimer();
void UpdateCountDownTimer(GS_Object_Type *sobject_p);
bool IsCountDownOver();
void func_001360C8(int iEnding);
void PlayArcadeWinningSequnece(int iCharType);

// XMen3/SOURCE/Gamecode/InGame_Sprites.cpp
void LoadInGameMenuTexture();
void HideInGameSprite(int iSprIdx);
void DeleteInGameSprites();
void DeleteSprite(GS_Object_Type *sobject_p);

// XMen3/SOURCE/Gamecode/INTRO.cpp
void StartCourtDoorsOpeningSound();
void StartCourtDoorsSlidingSound();
int StartCourtDoorsOpening();
void UpdateCourtDoorsOpening();
void FinishCourtDoorsOpening();
void GameIntroductionMini();
void GameIntroduction();

// XMen3/SOURCE/Gamecode/JoyPad.cpp
void InitialiseControllers();
void Update_Joysticks(int read_type);
int Read_Joystick(int pad, int read_type);
int CheckPadConnection(int pad);
void UpdatePadInfo();
void ClearPadInfo(int padNum);
void SetJoystickRepeatDelayAndRate(int start_delay, int repeat_delay);
void ConfigureJoystick(unsigned char joy_id, ushort old_key, ushort new_key);

// XMen3/SOURCE/Gamecode/joypadShared.cpp
void InitJoypad();
void ProcessJoypad();
int IsJoypadDisabled();
void DisableJoypad();
void EnableJoypad();
int JoypadInput(char *p, int PadNum);
int IsNoControllers();
int IsRowButtonPressed(int padnum);
int IsButtonPressed(int padnum);
int func_001382E8(int padnum);
int IsButtonLeftPressed(int padnum);
int IsButtonRightPressed(int padnum);
int IsButtonUpPressed(int padnum);
int IsButtonDownPressed(int padnum);
int IsButtonCrossPressed(int padnum);
int IsButtonSquarePressed(int padnum);
int IsButtonCirclePressed(int padnum);
int IsButtonTrianglePressed(int padnum);
int IsButtonStartPressed(int padnum);
int IsButtonSelectPressed(int padnum);
int IsButtonL1Pressed(int padnum);
int IsButtonL2Pressed(int padnum);
int IsButtonR1Pressed(int padnum);
int IsButtonR2Pressed(int padnum);
int func_00138798(int padnum);
int func_001387E8(int padnum);
int IsUnLockButtonComboPressed(int padnum);
int IsButtonComboR1CrossPressed(int padnum);
int IsButtonComboR1SquarePressed(int padnum);
int IsButtonComboR1CirclePressed(int padnum);
void ClearJoypadBuf(int padnum);
void ClearAllJoypadBuf();
void CopyJoypadBuf(int iSrc, int iDest);
int GetJoypadNum();
int IsJoypadDisconnected(int PadNum);
int IsJoypadBufEmpty(int PadNum);
void vibration_check(int pad);
bool IsSoftReset(int pad);
int func_00138EA0(int padnum);
int func_00138F70(int padnum);
int func_00139040(int padnum, int buttons);
int func_001390F8(int padnum, int buttons);
int func_001391B8(int padnum, int held_button, int button);

// XMen3/SOURCE/Gamecode/LoadScreenLoad.cpp
int ProcessLoadingScreen(ASYNC_FILE_DEF *file_info_p);
void LoadScreenStart();

// XMen3/SOURCE/Gamecode/Local.cpp
void Local_Set_Flags();
void Local_Select_Arena_and_Characters();

// XMen3/SOURCE/Gamecode/Main.cpp
void FrameBasedTimerAdjust();
void func_00139878();
void main_loop();
void InitialiseGameArrays();
int GetCharacterArenaStartSubObjectID(int iPlayerID, int iSubArena);
void FindStartPoints(int *pos1, int *pos2);
void SetCharacterPositions(int flag);
void func_0013ACA8();
void GameMain();
void SetGamePlayParamAndGlobal();
void New_Character_Facing();

// XMen3/SOURCE/Gamecode/graphlib.h
void test_param_is_G_Object(G_Object_Type *object_p);
void test_param_is_GS_Object(GS_Object_Type *object_p);

// XMen3/SOURCE/Gamecode/main_not.cpp
void func_0013D1A8(int player);
void func_0013D280(G_Object_Type *object_p, int damage);
void update_kill_meter(int attacker, int amount, int victim, int guard_flag, int multi_hit_f);
int choose_block(G_Object_Type *object_p, int attacker, int *high, int attack_anim);
void DoHitSounds(int attacker, int opp);
void hit_distancing(int block_f, int attacker, int opp);
int change_hit_height(G_Object_Type *object_p, int height);
int get_reaction_required(int attacker, int opp, int part);
int AdjustReactionDirection(int attacker, int opp, int direction);
int get_landing_required(int attacker, int opp);
int get_get_up_required(int attacker, int opp);
int get_position_relative_f(int attacker, int opp);
int get_distance(int attacker, int opp);
int geta_slide_steps(int attacker, int opp);
int geta_distance(int attacker, int opp);
int geta_slide(int attacker, int opp);
int geta_angle(int attacker, int opp);
int geta_slide_friction(int attacker, int opp);
int get_reaction_float_recovery(int attacker, int opp);
void get_float(int attacker, int opp);
int get_hardhit(int attacker, int opp);
int get_angle(int attacker, int opp);
int get_slide(int attacker, int opp);
int get_slide_friction(int attacker, int opp);
int get_slide_steps(int attacker, int opp);
int get_wall_friction(int attacker, int opp);
int get_wall_position_relative_f(int attacker, int opp);
int get_wall_distance(int attacker, int opp);
int get_wall_slide(int attacker, int opp);
int get_wall_steps(int attacker, int opp);
void do_hit_reaction(int attacker, int opp, int level);
int do_block(int attacker, int opp, int high, int anim, int part);
int do_mblock(int attacker, int opp, int part, int a_anim);
void check_reaction_delay(int attacker, int opp);
int CheckFlipFlags(G_Object_Type *object_p);
int when_hit(int attacker, int apart, int opp, int part);
int Is_Hit(int i, int attacking_part, int j, int k);
void check_throw_hit(int attacker);
void post_hit(int attacker, int opp);
int ProcessArmor(G_Object_Type *attacker_p, G_Object_Type *opp_p);
void func_00144120(int attacker, int opp, int part);
void Do_Hits(int attacker);
void set_to_hip_position(int i);
void InitialiseGameData();
void start_anim3(G_Object_Type *object_p, int anim);
void start_animation2(G_Object_Type *object_p, int anim);
void start_animation(int object, int anim);
void start_animation_at_frame(int object, int anim, int frame);
float Distance_2D(float x1, float y1, float x2, float y2);
float NewDistance_2D(float x1, float z1, float x2, float z2);
void start_move(int player, MOVE_ENUM move);
void start_tween_move(int player, int move, int frame, int steps);
void start_tween_move_flip(int player, int move, int frame, int steps);
void set_no_tween_information(G_Object_Type *thrower_p, G_Object_Type *throwee_p);
void start_canned_animation(int i, int opp, int anim_i, int anim_opp);
void start_throw_hit_animation(int i, int opp, int anim_i, int anim_opp, int frame);
void Unlock(int secret);
int Check_Unlock(int secret);
void set_round_length();
void set_arena_num_rounds();
void sort_survival_order();
void SetDisplayEnvironment();
int check_bootstrap_timeout();
void reset_lights();
void set_which_light();
void Turn_Heads(int i, int nearest_player);
void do_turning();
int Update_Projectil_Shield(int iAttacker, int iAttack_Part, int iOpponent);
void Update_Projectil_Shield_Counter(int iPlayer);
bool Death_Reaction(int iPlayer, DEATH_REC *Death_Rec, int iFlag);
void Process_Stun_Reaction(enSTUN_REACTION iFlag, int iAttacker, int iReactor, int iPart);

// XMen3/SOURCE/Gamecode/Menu.cpp
void Toggle_Debug_Mode(int padd);
void Do_Anim_Triggers(int i);
int GetAnimCharacter(int anim);
int menu_general(int *index_p, int *inc_p, int *paddp, int *paddp2);
int Do_Main_Menu();
void show_animations_menu();
void do_nav_menu();
void jump_menu();
void do_character_menu();
void DoSoundEffectMenu();
void DoPhysicsMenu();
void do_game_variables_menu();
void do_render_menu();
void write_lighting_file(struct_light *lights_p);
void read_lighting_file(struct_light *lights_p);
void do_arena_light_menu();
void do_camera_menu();
void Show_Animations();
void move_xz();
int inc_animation(int c_anim, int inc);
void move_character(int padd0, G_Object_Type *object_p);
void Print_Debug_Info();
void update_show_animation_throw(int object);
void start_show_animation_throw(int i, int anim, int frame, int tween);
int menu_general_one(int *index_p, int *inc_p, int *paddp);
int menu_general_two(int *index_p, int *inc_p, int *paddp);
void show_current_moves();
void Move_Camera(int padd1);
void Cloth_Hair_Menu();
void Fog_Menu();

// XMen3/SOURCE/Gamecode/meshanimate.cpp
void MeshAnim_Initialize();
void MeshAnim_ArrayInit();
void MeshAnim_UpdateFrames(GS_Object_Type *pObject);
void MeshAnim_Update();
void MatrixAnim_UpdateFrames(GS_Object_Type *pObject);

// XMen3/SOURCE/Gamecode/newcharacter.cpp
int NewChar_Is_Hit_Effect(G_Object_Type *attacker_p, G_Object_Type *opponent_p, int attacking_part, int defending_part);
void New_Char_Reset_Part_Itr();
int New_Char_Get_Next_Part();
void New_Char_Get_Tolerance(int target, float *tolerance);
void New_Char_Get_Part_Position(int target, int part, float *position);

// XMen3/SOURCE/Gamecode/Obj_Proc.cpp
void CopyCollisionSpline(GAME_CHUNK_SPLINE *pSplineChunk, NEW_BOUNDARY_DEF *bound_ptr, NEW_WALLSECTION_DEF *wall_ptr, unsigned int flags, int count);
void WallCollisionSetup(VarList_Visible *pVisibleVarList, int iElements);
void CeilingSplineSetup(VarList_Visible *pVisibleVarList, int iElements);
int func_0015CF58(float *pPoint, float *pHeight);
void ObjectVisibiltySetup(VarList_Visible *pVisibleVarList, int iElements);
void CreateVisibilitySphere(OBJPROCINFO *proc_ptr);
void ObjectVisibiltyGroupSetup(VarList_SeeThruGroup *pSeeThruGroupVarList, int iElements);
void GetInteractionInformation(VarList_Visible *pVisibleVarList, int iElements);
void UpdateVisibiltyGroup(OBJPROCINFO *proc_ptr, int val);
void func_0015DD50(OBJPROCINFO *proc_ptr);
void SetObjectsGroupVisibility(int id, int val);
void CheckObjectLineOfSight(float x0, float z0, float radius0, float x1, float z1, float radius1);
void func_0015EC50(OBJPROCINFO *proc_ptr, VU_VECTOR vecPoint);

// XMen3/SOURCE/Gamecode/Objects.cpp
void SetObjectInformation(GS_Object_Type *object_p, int *model, int *object, int *x, int *y, int *z, int adjust);
GS_Object_Type *GetAvailableObject();
void FreeAllObjects();
void Draw_All_GSObjects();
void Update_All_GSObjects();
void GS_Object_Destructor(void *pData);

// XMen3/SOURCE/Gamecode/Opponent.cpp
void find_distancing(int i);
void init_opps();

// XMen3/SOURCE/Gamecode/Panel.cpp
void AssignPanelSprite(GS_Object_Type *sobject_p, int texture, int sub_texture, MASTER_ENUM sprite);
void DeletePanelSprite(GS_Object_Type *sobject_p);
void ReAssignPanelSprite(GS_Object_Type *sobject_p, int sub_texture);
void DefaultPanelCallback(GS_Object_Type *sobject_p);
void UpdateTimerPanel(GS_Object_Type *sobject_p);
void UpdateEnergyBar(GS_Object_Type *sobject_p);
void UpdateSuperBar(GS_Object_Type *sobject_p);
void UpdateSuperBar4(GS_Object_Type *sobject_p);
void UpdateRoundWins(GS_Object_Type *sobject_p);
void InitTimerPanel();
void Update_Timer_Graphic(GS_Object_Type *sobject_p);
void InitPlayer1EnergyBar();
void InitPlayer1Character();
void InitPlayer1SuperBars();
void InitPlayer2EnergyBar();
void InitPlayer2Character();
void InitPlayer2SuperBars();
void InitPanel();
void UpdateSuperBarFullState(int player, int bar);
void UpdateSuperBarStates(int i);
void UpdateComboMeterHits(int player, int numHits);
void UpdateComboMeter(int player);
void ResetComboCounter();
void Drain_Super_For_Flying(G_Object_Type *pObject, int iDrain);
void UpdatePanel();
void Init_Character_Names(int iPlayer);
void Update_Character_Names(int iPlayer);
void Init_Flying_Meter(int iPlayer);
void Update_Flying_Meter(int iPlayer);
void DefaultPanelNumberCallback(GS_Object_Type *sobject_p);
void Init_Panel_Numbers();
void Update_Panel_Numbers();
void Set_Panel_Number_Positions(int iNumber, int iID);
void Do_Consecutive_Wins();
void Init_Transition_Icons();
void Update_Transition_Icons(GS_Object_Type *sobject_p);
void Init_Super_Numbers();
void Update_Super_Numbers(GS_Object_Type *sobject_p);
void Update_Super_Number_State(GS_Object_Type *sobject_p, int iIndex, int iPlayer);
void func_00163898();
void Start_Sprite_Flash(GS_Object_Type *sobject_p, enFLASH_TYPE iBrightness);
void Update_Sprite_Flash();
void func_00163B38(GS_Object_Type *sobject_p);
void Do_Transfer_Icons(int iPlayer);
void Init_Player1_Background();
void Init_Player2_Background();
void Update_Player_Panel_Background(GS_Object_Type *sobject_p);
void Panel_Intro_Slide();
void Init_No_Super();
void Update_No_Super(GS_Object_Type *sobject_p);
void Super_Lock();
void Start_Bishop_Charge_Display(int iPlayer, int iLevel);
void Update_Bishop_Charge_Display();
void Init_Screen_Flash();
void Start_Screen_Flash(int iLength, int iFlag, int iRed, int iGreen, int iBlue);
void Update_Screen_Flash();
void func_00164A98(char *text, int *colour, int player);
void func_00164B68();
void func_00164BA0();

// XMen3/SOURCE/Gamecode/PanelLoad.cpp
int ProcessPanelTexture(ASYNC_FILE_DEF *file_info_p);
void LoadPanelTextures(int iFlag);

// XMen3/SOURCE/Gamecode/params.cpp
void UnLockChar(int unlock_f);
void UnLockMap(int unlock_f);
void func_00164EF8(int unlock_f);
void func_00164F20(int unlock_f);
void func_00164F60(int unlock_f);
void UnLockSkin(int unlock_f);

// XMen3/SOURCE/Gamecode/Physics.cpp
int IsFloatZero(float a);
bool SphereBoxCollide(float *boxPos, float (*box)[4], float *spherePos, float sphereRad);
void DrawBox(pxVec4f *pVerts);
void PrintNumberWorldPos(float *vecPos, int iValue);
void DebugGroup(PHYSIC_INFO *pPhysicInfo);

// XMen3/SOURCE/Gamecode/PhysicsModel.cpp
void PhysicsModelTest();
void PhysicsModelInit();
void PhysicsModelSetBehaviour(PHYSICS_MODEL *pPM, PHYSICS_BEHAVIOUR eBehaviour, float *pfBehaviourData);
PHYSICS_MODEL *PhysicsModelCreate(G_Object_Type *pCharacter, PHYSICS_BEHAVIOUR eBehaviour, void (*pCollisionCB)(PHYSICS_MODEL *));
void PhysicsModelDestroy(PHYSICS_MODEL *pPM);
void PhysicsModelsUpdate();
bool PhysicsModelFloorCollisionCheck(PHYSICS_MODEL *pPM);
void PhysicsModelBehaviourMove(PHYSICS_MODEL *pPM);
void PhysicsModelBehaviourShake(PHYSICS_MODEL *pPM);
void PhysicsModelSetupPattern1(PHYSICS_MODEL *pPM, float fRadius, float fStep, float fStart);
void PhysicsModelBehaviourPattern1(PHYSICS_MODEL *pPM);
void PhysicsModelBehaviourPattern2(PHYSICS_MODEL *pPM);
void PhysicsModelBehaviourPattern3(PHYSICS_MODEL *pPM);
void PhysicsModelBehaviourPattern4(PHYSICS_MODEL *pPM);
bool PhysicsModelCheckCollision(float *position, float *tolerance, PHYSICS_MODEL *pPM);

// XMen3/SOURCE/Gamecode/Practice.cpp
void LoadPracticeData();
void DisplayHitInfo(int x, int y);
void StoreNewShoutButton(u_long button);
void ResetShoutBufferStore();
int CheckShoutBufferMatch(int seq);
void UpdatePractice2Mode();
void HelpShout(char *buff);
void ShoutOut();
void Do_New_Key_Press_Display(int iPlayer, int iBase_x, int iBase_y);

// XMen3/SOURCE/Gamecode/present.cpp
void Load_General_Presentation();
void Load_Character_Presentation(int iPlayer);
void func_0016FAD0(int player);
void Init_Presentation();
void Update_Presentation();
void Init_Word_Slide();
void Start_Word_Slide(MASTER_ENUM iModel_Id, enWS_SIDE iDir, float fHeight, float fScale, int iFade_Delay, int iStart_Delay);
void Update_Word_Slide();
void Position_Word_Slide(WORD_SLIDE *pSlide);
void Clear_Word_Slides();
void Init_Continue();
int Update_Continue();
void Update_Continue_Default();
void Hide_Unhide_Continue_Parts(enCON_HIDE iFlag);
void Set_Moves_List();
void Do_Moves_List();
void Do_Practice_Options();
void Do_Practice_Record();
void Do_Practice_Toggle_Main();
void Do_Practice_Toggle_Character();
void Do_Practice_Toggle_Arena();
void Do_Practice_Toggle_Confirm();
void func_001733B0(int iPage);

// XMen3/SOURCE/Gamecode/readpairs.cpp
int ReadPair_Count_Value_Pairs(char *pszTextBlock, int nSize);
valuepair_t *ReadPair_Parse_Value_Block(char *pszTextBlock, int nSize, int *nPairSize);
bool ReadPair_Write_Value_Block(valuepair_t *pBlock, char *pszFilename);

// XMen3/SOURCE/Gamecode/rounds.cpp
void CheckForRoundEnd();
void ResetHealth();
void ResetRound();
void ResetPlayersEndRound();
void EndRound(int winner, int type, int perfect_f);
void RoundDraw(int type);
void EndGame(int winner, int perfect_f);
void EndRoundSequence();
void RoundEndNormalSequence();
void RoundEndTimerSequence();
void RoundDrawTimerSequence();

// XMen3/SOURCE/Gamecode/SFX_Cntl.cpp
SFX_CNTL_DEF *GetBackgroundSFXList();
void InitArenaSFX();
void UpdateArenaSFX(int flag);

// XMen3/SOURCE/Gamecode/Sound.cpp
int PlayFrontEndSound(int theSoundNum, int thePitch, short iVolType);
void DoHitAllSound(int attacker, int opp, int part, int level);
void DoPainSounds(int character);
void DoBlockSounds(int attacker, int opp);
void Calculate3DVolumes(int volume, float *pos, float min_dist, float max_dist, int *front_left_volume, int *front_right_volume, int *rear_left_volume, int *rear_right_volume);
void PlayPositionalSound(int sound, int volume, int pitch, int min_dist, int max_dist, float *pos);
void UpdatePositionalSound(int voice1, int voice2, int volume, int min_dist, int max_dist, float *pos);
void PlayStandardSound(int sound, int pitch, int volume);
void WallHitSound(G_Object_Type *object_p);
void Jump_Sound(G_Object_Type *object_p);
void Land_Sound(G_Object_Type *object_p);
void Fall_Sound(G_Object_Type *object_p);
void WaitForSoundsToEnd();
void StopGameSounds();
void RestartGameSounds();
void func_00176B78();
void func_00176BF0(G_Object_Type *object_p);
void func_00176C48();

// XMen3/SOURCE/Gamecode/Splines.cpp
GAME_CHUNK_SPLINE *Spline_GetSplineForChunkID(int iGameChunkID);
GS_Object_Type *Spline_GetSpecialObj(int iSpecialObjType);
bool Spline_LeftOfCheck(float *vpos, float *vpnt1, float *vpnt2);
int Spline_ControllerUpdate(int iGameChunkID, int iSplineChunkID, PMEVar_EventSplineFlags iFlags, int iActiveTime);
bool Spline_PlayerInsideCheck(int iPlayerID, int iGameChunkID);
bool Spline_PosInsideCheck(float *pfPos, int iGameChunkID);
bool Box_PlayerInsideCheck(int iPlayerID, int iGameChunkID);
bool Box_SubObjPosInsideCheck(int iPosGameChunkID, int iGameChunkID);
bool Box_PosInsideCheck(float *pfPos, int iGameChunkID);
int Spline_SpecialControllerUpdate(int iSpecialObjType, int iSplineChunkID, PMEVar_EventSplineFlags iFlags, int iActiveTime);
void GetSplineVertexWrap(float *point, GAME_CHUNK_SPLINE *pSpline, int index);
float Spline_TimeTranslateGS(int iTime, int iTotalTime, GAME_CHUNK_SPLINE *pSpline, GS_Object_Type *pGSObject, int iFlag, PMEVar_EventSplineFlags iSplineFlags);
int Spline_TimeRotateGS(int iTime, int iTotalTime, GAME_CHUNK_SPLINE *pSpline, GS_Object_Type *pGSObject, float fPercent);
void Spline_SetInitialYR(GAME_CHUNK_SPLINE *pSpline, GS_Object_Type *pGSObject, int iFrom, int iTo);

// XMen3/SOURCE/Gamecode/spritesUtil.cpp
void func_00177F90();
void func_00178040();
void LoadFeSprites();
void LoadFrontendTexture();
void func_001783D8(int iPicture, int iChar1, int iChar2);
void LoadLoadingTexture(int iPicture);
void func_001785C0();
void func_00178640(int iPicture, int iChar1, int iChar2);
void func_00178798();
void func_00178818(SPRITE_INFO *pSpriteInfo);
void AssignTexture2Sprite(GS_Object_Type *sobject_p, int texture, int sub_texture, MASTER_ENUM sprite);
void InitGS_Objects();
void SetupGS_Objects(SPRITE_INFO *pSpriteInfo);
void InitGS_ObjRervAmin(SPRITE_INFO *pSpriteInfo);
void Delete_StreamTexCh(SPRITE_INFO *pSpriteInfo);
void Update_GS_Objects(SPRITE_INFO *pSpriteInfo);
void Set_Sprite_RGB_Object(GS_Object_Type *object_p, int r, int g, int b);
void Set_Sprite_Texture(GS_Object_Type *object_p, int texnum);
void feSet_Sprite_Transparency(GS_Object_Type *object_p, int trans);
void init_front_sprites();
void HideGsObject(GS_Object_Type *object_p);
void UnHideGsObject(GS_Object_Type *object_p);
void UploadSpritesTexToVram();

// XMen3/SOURCE/Gamecode/STUBS.cpp
void Animate_All();
int Count_Living_Players();
void check_release_holdee(G_Object_Type *object_p);

// XMen3/SOURCE/Gamecode/survival.cpp
void Init_Survival_Progression();
void Update_Survival_Progression();
void Reset_Random_Opponent_Order();
void Reset_Random_Sub_Arena_Order();
void Do_Survival_Game_Over_Screen();

// XMen3/SOURCE/Gamecode/trails_game.cpp
void TR_Build_Trails();
bool TR_Make_Trail(TR_TRAIL *pTrail, G_Object_Type *pObject);
int TR_Get_Smooth_Curve(TR_TRAIL *pTrail, TR_VERTS *pPoints, TR_VERTS *pPoint4, TR_VERTS *pBuff);
void TR_Add_Vert(TR_TRAIL *pTrail, TR_VERTS *pOut, TR_VERTS *pInn);
void func_0017C8C0();
void TR_Kill_Trail(TR_TRAIL *pTrail, int iPlayer);
void func_0017CAA0(int player);

// XMen3/SOURCE/Gamecode/Transition.cpp
void InitTransitionInstances();
void ResetTransitionInstanceFlags();
void AdjustInteractionPosition(TRANSITION_ITEM *transition, INTERACTION_DEF *interaction_ptr, float *trans_x, float *trans_y, float *trans_z, float *trans_yr);
int CheckTransition(TRANSITION_ITEM *transition, INTERACTION_DEF *interaction_ptr, G_Object_Type *attacker_p, G_Object_Type *opponent_p);
int CheckForInteraction(G_Object_Type *object_p, int anim);
int CheckForTransition(G_Object_Type *attacker_p, G_Object_Type *opponent_p);
int IsTransitionActive();
void ProcessTransitions(G_Object_Type *attacker_p, G_Object_Type *opponent_p);
void EndTransition(G_Object_Type *object_p);
void ResetTransitionInfo();
void StartElevatorSound();
void func_0017E058();
void UpdateTransition();
void Check_For_Transition_On_Frame();
void DT_Update_Danger_Transition();
void DT_Hide_Unhide_Grid(int iFlag);
void DT_Update_Fog(int iFlag);
void DT_Update_Fade(int iFlag);
void DT_Update_Sound();

// XMen3/SOURCE/Gamecode/Tweak.cpp
void load_naturals(int chr, char *ptr1);
void init_event_data();
void load_events(int charac, int type, char *ptr1, int ptr1_len, char *ptr2, int mem);
void unload_events(int type);
button_node_tag *load_nodes(int type, char *ptr, int len, int mem);
void unload_nodes();
int Get_Section_Length(int sec, int *file_offsets);
void SetKeepData(int i);
void NewSetAnimationTriggers(int type);
void NewSetEventData(int type);
void NewSetEventPointers(int type);
void NewSetThrowAwayData(int charac, int mem);
void NewSetKeepData(int charac);
void NewClearAnimationEventData(int player);
void setup_per_ch_loads();

// XMen3/SOURCE/Gamecode/wall.cpp
int Intersect_Lines(float *line1_start, float *line1_end, float *line2_start, float *line2_end);
SPLINE_COLLISION_RESULT CheckPointsToLine(float *point, float *prev_point, float *spline_point1, float *spline_point2, float radius, int flag);
int CheckPointToSpline(float *point, float *prev_point, int spline_oount, pxVec4f *spline_ptr, float radius, int flag);
int CheckPointToWalls(float *point, float *prev_point, int wall_oount, NEW_WALLSECTION_DEF *wall_ptr, float radius, int flag, unsigned int *wall_flags);
int CheckPointToWallProximity(float *point, float *prev_point, float radius, int flag, unsigned int *wall_flags);
void SetArenaCollision(int flags);
int IntersectingWallLeft_F(float *point, float *spline_point1, float *spline_point2);
int InsideArenaWallCheck(float *point, float *spline_point1, float *spline_point2);
int WithinWallCheck(float *point, int spline_oount, NEW_WALLSECTION_DEF *spline_ptr);
int WithinSplineCheck(float *point, int spline_oount, pxVec4f *spline_ptr);

// XMen3/SOURCE/Gamecode/WideScrn.cpp
void UpdateWideScreenObjects(GS_Object_Type *sobject_p);
void InitWideScreenObjects();
void ReleaseWideScreenObjects();
void SetWideScreenOn();
void SetWideScreenOff();
void SlideWideScreenOn();
void SlideWideScreenOff();

// Paradox/Math/matrixmath.cpp
void decompose_matrixZYX(float (*mat_p)[4], float *vec);
void pxMath_SetFVector(float *v0, float f1, float f2, float f3, float f4);
void pxMath_SetIVector(int *v0, int n1, int n2, int n3, int n4);
void pxMath_InterpolateVector(float *out, float *in2, float *in1, float lerp);
void pxMath_CopyMatrix(float (*m0)[4], float (*m1)[4]);
float pxMath_DistanceSquared(float *p1, float *p2);
float Line_to_Line(float *uvector, float *start1, float *end1, float *start2, float *end2);
float pxMath_SumVector(float *v0);
int pxMath_LineToSphereIntersection(float *line_start, float *line_end, float *sphere_pos, float radius, pxVec4f *intersect1, pxVec4f *intersect2);
float pxMath_LengthSquaredVector(float *vec1);
float pxMath_DotProductVector(float *vec1, float *vec2);
float func_00181368(float *vec1, float *vec2);
void pxMath_Limit_Closeness_To(float *pos, float *from, float dist);
void pxMath_Limit_Distance_From(float *pos, float *from, float dist);
void pxMath_Limit_Distance_From_Elastic(float *pos, float *from, float dist, float lerp);
float pxMath_ProjectPointOntoSegment(float *point, float *beginSegment, float *endSegment, float &t);
void func_001816F0(float *v0, float *v1);
void func_00181718(float *v0);
void func_00181728(float (*m0)[4], float (*m1)[4], float *rot);
float func_00181780(float *point, float *line_start, float *line_end);

// Paradox/Anim/pxAnimate.cpp
void RotMatrixTgt(pxMatrix44 *matrix_p, float *vec);
void RotOnly_MatrixTgt(pxMatrix44 &matrix_p, int x, int y, int z);
MODEL_STRUCT *Get_Instance_Model(tgt_Object_Type *object_p);
long func_00181968(int x, int y, int z);
int get_num_parts_in_animations(int type, short *animation_p);
void tgtGet_Limb_Offset(tgt_Object_Type *object_p, int limb, tgt_Object_Type *tobj);
float tgtGet_Pelvis_Height(tgt_Object_Type *object_p);
void tgtGet_Frame_Offsets(tgt_Object_Type *object_p, int animation, int frame, int *xoffset, int *yoffset, int *zoffset);
void Transfer_Movement_From_Anim_To_Object(tgt_Object_Type *object_p);
void func_00181CE0(tgt_Object_Type *object_p, int anim, int frame);
void tgtAnimate_Object(tgt_Object_Type *object_p);
void tgtlib_set_to_hip(tgt_Object_Type *object_p, int x, int z);
void Animate_Object_Step(tgt_Object_Type *object_p, MODEL_STRUCT *model_info_p);
void simplify_scaled_vector2(int *vec_p);
void simplify_xryrzr_twice_scaled(int *xr, int *yr, int *zr, int *px, int *py, int *pz);
void tgtUpdate_Tween(tgt_Object_Type *object_p, int dx, int dy, int dz);
void AnimateFirstStep(tgt_Object_Type *object_p, MODEL_STRUCT *model_p, int to_frame, int to_animation);
void Set_Tween_Matrix(tgt_Object_Type *object_p, MODEL_STRUCT *model_info_p);
int Get_Total_Animations_Loaded();
char *Get_Animation_Name(int animation);
int Get_Number_Of_Frames(int animation);
void SetAnimationMatrix(int frame, int current_animation, MODEL_STRUCT *model_info_p);
void tgtSet_Swap_Left_Right(int variation, int *flip);
void tgtSet_Animation_Order_List(int animation_order_variation, char **list, int number);
void tgtSet_Weapons_to_Animation_List(char **list, int number);
void Set_Animation_Usage(int animation_order_variation, MODEL_STRUCT *model_info_p, int *use_num, int nlimbs);
void tgtMirror_Limb_Offset(tgt_Object_Type *object_p, int limb);
void tgtReset_Limb_Offset(tgt_Object_Type *object_p, int limb);
void tgtSet_Limb_Join(tgt_Object_Type *object_p, tgt_Object_Type *object2_p, int to, int from);
void AddFlip(MODEL_HIERARCHY_TYPE *seg_p);
int *Get_Animation_Usage_Lookup(MODEL_STRUCT *model_info_p, int type, short *animation_p);
void SetAnimTrans(int frame, int current_animation, MODEL_STRUCT *model_info_p);
void SetAnim_10bit(int frame, int current_animation, MODEL_STRUCT *model_info_p);
void SetAnim_Key_10bit(int frame, int current_animation, MODEL_STRUCT *model_info_p);
void SetAnim_Key_ShortRot_FloatTrans(int frame, int current_animation, MODEL_STRUCT *model_info_p);
void func_00186168(tgt_Object_Type *object_p, int anim, int frame);
void SetAnim_Key(int frame, int current_animation, MODEL_STRUCT *model_info_p);
void SetAnimNoTrans(int frame, int current_animation, MODEL_STRUCT *model_info_p);
void init_absolute_to_relative_anim_table();
void make_absolute_to_relative_anim_table(int ch, int abs_start, int abs_end);
unsigned int *Get_Canned_Camera(int anim, int cam_no);
void tgtLock_Sub_Object(tgt_Object_Type *object_p, int sub_num);
void tgtUnLock_Sub_Object(tgt_Object_Type *object_p, int sub_num);
int Use_Animations(char *anim_base_char_p, char **names_pp);
void func_00187DB0(int anim);
void func_00187ED8(int animation, int *z_p, int maxf);
void func_001882E8(int anim, int *z_p, int maxf, int ch);

// Paradox/Anim/SubObjs.cpp
void PxAnim_Lock_Sub_Object(tgt_Object_Type *object_p, int sub_num);
void PxAnim_UnLock_Sub_Object(tgt_Object_Type *object_p, int sub_num);
void PxAnim_Get_Sub_Object_Local_Bound(tgt_Object_Type *object_p, float *bounds_p, int sub_num);
float PxAnim_Get_Sub_Object_Volume(tgt_Object_Type *object_p, int sub_num);

// Paradox/ClothHair/BonedAnim.cpp
int pxAnim_SlowReverseLookup(tgt_Object_Type *object_p, int part);
void tgtSet_Deflectors(int character, int deflector_type, tDeflector *deflector);
void tgtSet_Cloth_Params(int character, int cloth_type, CLOTH_HAIR *cloth_param_p);
void Get_Bones_Pos_For_Deflection(int ch, int type, tgt_Object_Type *object_p);
void Update_Boned_Hair(tgt_Object_Type *object_p);
int cloak_verts_priority_cmp(const void *p1, const void *p2);
int cloak_verts_cmp(const void *p1, const void *p2);
void choose_cloak_vert_parent(MODEL_TYPE *model_p);
void Update_Cloak(tgt_Object_Type *object_p);
void tgtResetHairAndCloth();

// Paradox/Array_Manager.cpp
void Array_SystemInitialise();
void Array_Initialise(void *array_ptr, int count, int size, int flag, void (*destructor)(void *));
void Array_UnInitialise(void *array_ptr);
void Array_PartialSystemReset();
void *Array_GetNewMember(void *array_ptr, int priority, void (*destructor)(void *), int flags);
int Array_ScanMembers(void *array_ptr, int flags);
void Array_ProcessArrays();
void Array_FreeArrays();
MEMBER_HEADER *Array_GetFirstUsedElement(void *array_ptr);
MEMBER_HEADER *Array_GetNextUsedElement(void *array_ptr);

// Paradox/Async_Manager.cpp
void Async_InitList();
void Async_AddToLoadList(int file, char *ptr, int mem, void *data, int (*func)(ASYNC_FILE_DEF_tag *), ASYNC_FLAGS flags);
void Async_InitLoad();
void Async_DataLoad();
void Async_BlockDataLoad();

// Paradox/Memory_Manager.cpp
void Memory_Initialise(char *start, char *end);
int Memory_AssignBlock();
void Memory_UnAssignBlock(int id);
int Memory_SetBlock(int type, char *ptr, int length, int dir, int reset);
char *Memory_ResetBlock(int type);
char *func_0018C840(int type, int *length);
void Memory_ResetAllBlocks();
int Memory_Available(int type);
int Memory_Used(int type);
char *Memory_AllocBlock(int type, int length, char *file, char *function, int line);
char *Memory_CurrentBlock(int type);
char *Memory_FreeBlock(int type, int length, char *file, char *function, int line);

// Paradox/Debug/PxDebug.cpp
extern "C" int printf(const char *format, ...);

// Paradox/unnamed_0018CBE0.cpp
int func_0018CBE0(char *name, unsigned int volume, int width, int height, int (*callback)(int));

// Paradox/unnamed_0018CC58.cpp
void init_rand();
int rand_pete();
int func_0018CD38();
void func_0018CD58();

// Paradox/pxSound.cpp
void pxSoundInitialise(int sample_count, int player_sample_count);
void pxSoundUnInitialise();
int pxSoundAddSample(void *sample_ptr, int sample_id, int memory_id);
void pxSoundUpdateSystem();
void pxSoundSetMode(SOUND_MODE sound_mode);
void pxSoundEffectVolume(int volume);
void pxSoundStreamVolume(int volume);
void pxSoundMasterVolume(int volume);
void pxSoundVoiceVolume(unsigned int voice_id, short left_volume, short right_volume);
void pxSoundVoicePitch(unsigned int voice_id, unsigned short pitch);
void pxSoundVoiceADSR(unsigned int voice_id, unsigned int adsr);
void pxSoundVoiceDelay(unsigned int voice_id, unsigned short delay);
int pxSoundStartVoice(unsigned int sample_id, short pitch, short left_volume, short right_volume, unsigned int adsr, unsigned short delay);
int pxSoundStatusVoice(unsigned int voice_id);
int pxSoundStatusAllVoices();
void pxSoundStopVoice(unsigned int voice_id);
void pxSoundStopAllVoices();
void pxSoundStopLoopingVoices();
void pxSoundStreamMedia(MEDIA_TYPE media);
void pxSoundInitStreamSystem();
void pxSoundUnInitStreamSystem();
void pxSoundPlayStream(int file_id);
void pxSoundCueStream(int file_id);
void pxSoundStopStream();
void pxSoundPauseStream(int volume);
void pxSoundUnPauseStream(int volume);
void pxSoundLoopStream(int flag);
int func_0018D180();
void pxSoundWaitForVoicesToEnd();
void pxSound_ReleaseAllVoices(bool bForceStop);
void func_0018D228(int player, int first_sample, int count);
void func_0018D248(int player, int first_sample, int count);

// Paradox/unnamed_0018D268.cpp
unsigned int func_0018D268();
unsigned int func_0018D2A0(unsigned int start_time);
void func_0018D318();

// PS2/Renderer/Effects/meshdraw.cpp
int tgtGet_Number_Of_MeshFrames(tgt_Object_Type *object_p);

// PS2/Renderer/Effects/particlesystem.cpp
int particle_cmp(const void *arg1, const void *arg2);
int RalphClip2D(int minx, int miny, int maxx, int maxy, int *screenVert);
void Particle_Destructor(void *pData);
void tgtCopy_U_long128(u_long128 *long1, u_long128 *long2);
void tgtAdd_In_Particles(PARTICLECOMMAND_t *pCommand, float *vecOrg, float *vecDir);

// PS2/Renderer/Effects/Sprite.cpp
int sprite_cmp(const void *arg1, const void *arg2);
void Flip_STs(pxVec4f *UVs, int nFlipFlag);

// PS2/Renderer/Effects/trails.cpp
void tgtTR_Draw_Trails();
void TR_Set_Trail(TR_TRAIL *pTrail);
int TR_Make_Packet(TR_TRAIL *pTrail, QWdata_t *pPackets);
void TR_Init_Trails(TR_TRAIL *TR_Trail, int iPlayer);

// PS2/Renderer/Texture/TextureManager.cpp
unsigned short tgtGet_VRAM_Memory(int nSlot);

// PS2/Renderer/Texture/tim2.cpp
int Tim2CheckFileHeader(void *pTim2);
TIM2_PICTUREHEADER *Tim2GetPictureHeader(void *pTim2, int imgno);
int Tim2GetMipMapPictureSize(TIM2_PICTUREHEADER *ph, int mipmap, int *pWidth, int *pHeight);
void *Tim2GetImage(TIM2_PICTUREHEADER *ph, int mipmap);
void *Tim2GetClut(TIM2_PICTUREHEADER *ph);
unsigned int Tim2LoadPicture(TIM2_PICTUREHEADER *ph, unsigned int tbp, unsigned int cbp);
unsigned int Tim2LoadImage(TIM2_PICTUREHEADER *ph, unsigned int tbp);
unsigned int Tim2LoadClut(TIM2_PICTUREHEADER *ph, unsigned int cbp);

// PS2/Renderer/Character/framebuf.cpp
void CalcFrameBufferPositions(dispDoubleBuff *buff, short dispW, short dispH, short dispPSM);
void SetupDoubleBuffers(dispDoubleBuff *buff, short dispW, short dispH, short dispPSM, short ztest, short zPSM, short clear);
void SetDispBuffer(dispDoubleBuff *buff);
void SetDrawBuffer(dispDoubleBuff *buff, short w, short h, short psm, short fbp, short fbp1, short zbp, short ztest, short zpsm, short clear);
void PutDispBuffer(dispDoubleBuff *buff, int oddFrame);
void PutDrawBuffer(dispDoubleBuff *buff, int oddFrame, int noZnoClear, int noHalfOffset);
void PutCopySprite(sceGifTag *spriteTag);
void ClearFrameDestinationAlpha(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, int oddFrame);
void SetDrawWhiteAtDepthWithAlpha(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, short oddFrame, int zdepth);
void SetCopySameFrameSpriteUseAlpha(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, int oddFrame, int xoff, int yoff);
void SetCopyPreviousFrameSprite(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, int oddFrame, short enlarge);
void func_0019ADD8(dispDoubleBuff *buff, int oddFrame, short enlarge);
void func_0019B0F0(dispDoubleBuff *buff, gsDrawDecalQuad *spriteStruct, int oddFrame, short enlarge, float angle);
void SetCopySameFrameSprite(dispDoubleBuff *buff, gsDrawDecalSprite *spriteStruct, int oddFrame, int xoff, int yoff);
void func_0019B9C0(dispDoubleBuff *buff, int oddFrame, int xoff, int yoff);

// PS2/Renderer/ps2_3dfont.cpp
int TransSmall(unsigned char **p);
int TransLargeInc(unsigned char **p);

// PS2/Renderer/Character/ps2render.cpp
void wait_dma_to_spr();
void tgtSet_Mip_Values(int mip_k, int download_main_below_z, int download_mip_above_z, int mip_l);
void func_0019D278(dispDoubleBuff *buff, tgt_Object_Type *object_p, MODEL_STRUCT *model_p);
void func_0019D5D0(dispDoubleBuff *buff);
void func_0019D678(dispDoubleBuff *buff);
void ps2Init_Shadow();
void tgtSet_Resolution(int width, int height);
void tgtInitGraphics();
void tgtSetScreenPos(short x, short y);
void RalphsSpriteInitialise();
int TO_PSX_ANGLE(float a);
void func_0019DBD0();
int func_0019DDF8(VU_VECTOR center, float radius);
void ps2Init_Camera();
void Draw_Sprite(GS_OBJECT_STRUCT *object_p);
void SetMatrixVifStart();
void SetMatrixVifEnd();
void AddCallUpload(char *data_p);
void SetShadowVIFPkt(MODEL_SECTION_TYPE *section_p, MODEL_TYPE *model_p, unsigned int *code_p, int flag);
void ClearVRAM(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
void SetPacketClearStencil(dispDoubleBuff *buff, int oddframe, bool clear);
void SetAmountAlpha(int alpha, int mode);
void func_0019ED48(int alpha, int mode);
void Update_Position(MODEL_TYPE *model_p);
void Update_Sub_Position_Forced(tgt_Object_Type *object_p, int sub_num);
void Update_Sub_Position(tgt_Object_Type *object_p, int sub_num);
void camera_vector(VU_VECTOR vec);
void set_nearest_lights(int ch, MODEL_HIERARCHY_TYPE *seg_p);
void tgtSet_Background_Lighting_On_Characters();
void tgtOverride_Character_Lighting(int priority, int light_no, float *pos, float r, float g, float b, float start_falloff, float end_falloff);
void set_local2light_and_lightcolour(int ch, MODEL_HIERARCHY_TYPE *seg_p, int area, SetLightFunction function);
int compare_section_z_blockers(const void *p1, const void *p2);
int compare_section_z_alpha(const void *p1, const void *p2);
void send_render_code(void *microcode);
void send_Vu0_code(void *microcode);
void send_render_code_pkt(void *microcode);
void tgtClearRenderPipline();
void sendvifpacket();
void tgtDraw_Object(tgt_Object_Type *object_p);
void ps2CreateModelPackets();
void AddGS_Signal(int signal);
void func_001A0830();
void tgtEnd_Draw();
float camera_change(tgt_Object_Type *object_p);
void Update_Textures(RENDER_OBJECT *renderobj_p);
void CountDcacheMissForOneLq(u_long128 *ptr, u_long128 *ptr1, u_long128 *ptr2, int control, char *str);
void func_001A0D80();
void func_001A10A8();
void anti_alias_or_blur();
void screen_capture();
void tgtStart_Draw();
void shadow_update(int ch, VU_VECTOR obj_translation, float floor_height);
void Draw2DLinesRGBA(float *linesf_p, int *rgba_p, int npoints);
void Draw_2D_Bar_RGBA(int x1, int y1, int x2, int y2, int r, int g, int b, int a);
void DrawStencilBox(VU_VECTOR point1, VU_VECTOR point2, float offset);
void DrawStencilBacks(MODEL_STRUCT *model_p);
void WaitForAFrame();
void Vu0GetScreenBounds(float (*xlocal2screen)[4], BOUNDS_TYPE *bounds_p);
void ps2DrawLightVolumes(tgt_Object_Type *object_p, MODEL_STRUCT *modelshared_p, MODEL_STRUCT *model_p, int pass);
void ps2DrawCharacterShadowReflections(tgt_Object_Type *object_p, MODEL_STRUCT *model_p);
int ClipFindBoundsMaybeFindTransparency(MODEL_STRUCT *model_p, int n_sec, MODEL_SECTION_TYPE **section_pp, int area_visible_bit, int *cclip_count_p, int pass);
void func_001A3840(int reflection_f);
int func_001A3850(tgt_Object_Type *object_p, MODEL_STRUCT *model_p, int background_object_f, int area_visible_bit, int pass);
void ps2DrawSortedAndClippedModel(MODEL_STRUCT *model_p, int background_object_f, int pass, int n_sec);
void ps2DrawBasicModel(tgt_Object_Type *object_p, MODEL_STRUCT *modelshared_p, MODEL_STRUCT *model_p, int pass);
void sceVu0ViewScreenMatrix2(float (*m)[4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);
float func_001A5BA0();
float tgtGet_FOV();
void func_001A5BC0();
void ps2Init_View();
bool Get_Sub_Object_Has_Alpha(tgt_Object_Type *object_p, int sub_num);
void Get_Sub_Object_Min_Vector(tgt_Object_Type *object_p, int sub_num, float *bounds_p);
void Get_Sub_Object_Max_Vector(tgt_Object_Type *object_p, int sub_num, float *bounds_p);
void tgtGet_Sub_Object_Rotation(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num);
void tgtSet_Sub_Object_Rotation(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num);
void tgtSet_Sub_Object_Scale(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num);
void tgtSet_Sub_Object_Rotation_World(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num);
void tgtGet_Sub_Object_Matrix(tgt_Object_Type *object_p, float (*matrix)[4][4], int sub_num);
float (*tgtGet_Sub_Object_Matrix_Pointer(tgt_Object_Type *object_p, int sub_num))[4][4];
pxVec4f *tgtGet_Sub_Object_Original_Rotation(tgt_Object_Type *object_p, int sub_num);
pxVec4f *tgtGet_Sub_Object_Original_Pos(tgt_Object_Type *object_p, int sub_num);
void tgtGet_Sub_Object_World_Matrix(tgt_Object_Type *object_p, float (*matrix)[4][4], int sub_num);
void Get_Sub_Object_MatrixNative(tgt_Object_Type *object_p, float (*matrix)[4][4], int sub_num, bool bTrans, bool bLocal);
void Get_Sub_Object_Vectors(tgt_Object_Type *object_p, int nObj, float *vup, float *vright, float *vfwd);
void tgtSet_Sub_Object_Matrix(tgt_Object_Type *object_p, float (*matrix)[4][4], int sub_num);
void tgtSet_Sub_Object_Position(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num);
void tgtGet_Sub_Object_Position(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num, int xoffset, int yoffset, int zoffset);
void tgtGet_Sub_Object_PositionFast(tgt_Object_Type *object_p, tgt_Object_Type *sub_object_p, int sub_num, int xoffset, int yoffset, int zoffset);
void tgtInitSystem();
int ratan2(float y, float x);
int SquareRoot0(int a);
int rcos(float y);
int rsin(float y);
int sceVu0ClipPointWithClipRange(pxVec4f *v);
int sceVu0ClipPoint(float (*lc)[4], pxVec4f *v);
int sceVu0ClipBBox(float (*lc)[4], pxVec4f *v);
int Vu0ClipBBoxFast(float (*lc)[4], float *v);
int NeedToClipBounds(BOUNDS_TYPE *bounds_p);
void sceVu0ViewClipMatrix(float (*vc)[4], float scrw, float scrh, float scrz, float zmin, float zmax);
void DropShadowMatrix(float (*m)[4], VU_VECTOR lp, float a, float b, float c, int mode);
int func_001A7630(tgt_Object_Type *object_p, int sub_num, unsigned char **verts_pp, unsigned char **cols_pp);
void UVScroll_Sub_Object(MODEL_TYPE *model_p, int sub_num, short vx, short vy);
void tgtRemove_Sprite(spriteinfo_t *pSpriteInfo);
void tgtInit_Sprites();
void tgtInit_Particles(int flag);
void tgtInit_Meshes();
void tgtInit_Beams();
void tgtUpdate_All_Particles();
void tgtDraw_All_Particles();
void tgtNew_Get_Particle_Textures(int file, char *pLoadAddr);
int tgtGetTextureHandle(int nEnum);
void tgtGet_Camera_Vectors();
void tgtReset_Texture();
void tgtDraw_All_Beams();
int tgtDetect_Alpha(tgt_Object_Type *object_p, MODEL_STRUCT *model_p, char *instance_p, int nType);
void FastMulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4]);
int LoadingScreenUpdateCallback(int arg);
void AddLoadingScreenUpdate(int tex_no);
void tgtSetLowerBonset(tgt_Object_Type *object_p, int value);
void RemoveLoadingScreenUpdate();
void AddVIF1Callback(int (*func)(int));
void AddGSCallback(int (*func)(int));
int GS_Callback(int arg);
void func_001A8830(VU_VECTOR vec, VU_VECTOR v1, VU_VECTOR v2);
void DisableAlphaWritePkt();
void EnableAlphaWritePkt();
void func_001A8AC8();
int tgtGetTextureLoadPosition();

// PS2/Renderer/Character/ps2Setup.cpp
void CreateCelShadeTexture();
void tgtSetTextureType(unsigned int nType);
void tgtInitTextureLoad(unsigned int nType);
int tgtNew_CreateAndBindTexture(int FileID, char *nTex_p, int nType, int nfree, int nLock);
int tgtNew_CreateTexture(int nTex, char *nTex_p, int nType, int nLock);
void tgtNew_LoadTextureRange(int first, char *wad_ptr, int type, int free, int nLock);
void tgtFreeAllTexture();
void func_001A8EC0(int vram);
void func_001A8EE8(int nTex);
void new_load_texture_sections(int first, char *wad_ptr, int type, int nLock);
char *calc_texture_upload(MODEL_SECTION_TYPE *section_p, char *uploadxx_p, int sec, int pass);
char *calc_anim_texture_upload(MODEL_SECTION_TYPE *section_p, char *uploadxx_p, int sec, int pass, int tex_ind);
void find_textures_used_vert_alpha_set(MODEL_SECTION_TYPE *section_p, MEChunkTriMeshData *Model_Data_p);
void New_Load_3D_Data0(char *header_char_p, int model_number, char *load_address, int no_names_f);
void tgtLoad_Animations(char *animation_p, int model_number, tag_load_info *load_info, int no_names_f);
void tgtNew_Load_Animations(char *animation_p, int model_number, int no_names_f);
void Load_3d_get_header(unsigned int *file_p, char *header_char_p);
void WaitPipelineInactive();
void WaitDMA();
void init_screen_bounds(BOUNDS_TYPE *bounds_p);
void init_bounds(BOUNDS_TYPE *bounds_p);
void set_bounds(BOUNDS_TYPE *bounds_p, float x, float y, float z);
void MyOpenGifTag(sceVif1Packet *vif_p, u_long128 GifTag);
void MyCloseGifTag(sceVif1Packet *vif_p, int packet_size);
void MyCloseGifTagTest(sceVif1Packet *vif_p, int length, int packet_size, int stripped_f);
void MyCloseGifTagStrip(sceVif1Packet *vif_p, int packet_size);
void MyCloseGifTagStripEasy(sceVif1Packet *vif_p, int packet_size, int num_packets);
void Set_Texture_Upload_Info(unsigned long tex0, unsigned long mip0, int highlight, int twoContext, unsigned long tex1, int highlight2);
void Set_Texture_Info(int tex_no, int highlight);
int MakeSkinnedVifFromIntermediate2(unsigned int *out_p, MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, MODEL_HIERARCHY_TYPE *hier_p);
int MakeSkinnedVifFromIntermediate_short(unsigned int *out_p, MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, MODEL_HIERARCHY_TYPE *hier_p);
int Make1BoneVifFromIntermediate2(unsigned int *out_p, MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, MODEL_HIERARCHY_TYPE *hier_p);
int Make1BoneVifFromIntermediate_short(unsigned int *out_p, MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, MODEL_HIERARCHY_TYPE *hier_p);
void Make1BoneFromMany_short(MEChunkSkinData *skin_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, MODEL_HIERARCHY_TYPE *hier_p, int from_bone, int second_bone);
int Make1TriVifFromIntermediate2(unsigned int *out_p, MEChunkTriMeshData *tri_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, int bone);
int Make1TriVifFromIntermediate2_Short(unsigned int *out_p, MEChunkTriMeshData *tri_data_p, BOUNDS_TYPE *bounds_p, int stripped_f, int bone);
void MakeStripHeader(MODEL_SECTION_TYPE *section_p, MELitVertex *in_p);
int MakeLightVolumeVifFromIntermediate(MODEL_SECTION_TYPE *section_p, unsigned int *out_p, MEChunkLightVolumeData *Model_Data_p, int *vertex_count, int *poly_count, BOUNDS_TYPE *bounds_p);
int MakeStripVifFromIntermediate(MODEL_SECTION_TYPE *section_p, unsigned int *out_p, MEChunkTriMeshData *Model_Data_p, int *vertex_count, int *poly_count, BOUNDS_TYPE *bounds_p);
void func_001AE308(int x, int z, int corner, int no_triangle_f);
int func_001AE3E8(char *output_p);
void tgtSetup_Hierarchy(MODEL_TYPE *model_p, int *links_to_frm_p);
char *Process_Character_Data(void *input_p, char *output_p);
void tgtSet_Position_Parts(tgt_Object_Type *object_p, int part_group, int frame);
void tgtSet_Default_Postion_Animation(int anim);
void tgtSet_Elements(int index, int part, int *part_list, int num_elements);
int reverse_lookup(int *list, int part);
char *Freeze_Parts_To_Single_Parts(char *output_p, MODEL_TYPE *model_p, int *replace_parts_p, int num_replaced_parts, int relative_to_bone_in, int jointo_section, int version);
char *Process_Character_FaceAndHands(void *input_p, char *output_p);
int compare_section_texture(const void *p1, const void *p2);
void separate_and_sort_sections(MODEL_TYPE *model_p);
int check_sections_share_same_textures(MODEL_SECTION_TYPE *section1_p, MODEL_SECTION_TYPE *section2_p);
bool Extract_RenderFlags(MEFile *pFile, VarList_RenderFlags *pRenderFlagsVarList, int iElements, MODEL_TYPE *model_p);
void BuildLightDefs();
void *New_Process_Background(void *input_data, void *extra_info_p);
void *New_Process_Character(void *input_data);
void tgtNew_LoadModel(void *file_buffer, MASTER_ENUM model_handle_as_enum, int player);
void func_001B1670(MASTER_ENUM eModel);
void tgtLoadModel(void *file_buffer, MASTER_ENUM model_handle_as_enum, void *extra_info_p);
void tgtResetLoadingModel(int group);
void tgtResetLoadingModels();
void tgtDeAllocateLoadedData();
void *BackgroundModel_BuildTransforms(void *model_data_p);
void *Associate_BackgroundModel(tgt_Object_Type *object_p, void *model_data_p, MASTER_ENUM menum);
MODEL_STRUCT *func_001B1E88(tgt_Object_Type *object_p, MODEL_STRUCT *model_p, MASTER_ENUM menum, MODEL_STRUCT *model2_p);
void tgtReAssociate(tgt_Object_Type *object_p, int object_number, MASTER_ENUM modelenum);
void *Associate_CharacterModel(tgt_Object_Type *object_p, void *model_data_p, MASTER_ENUM menum);
void *tgtGetAssociation(unsigned int modelhandle, int player);
void tgtAssociateObjectModel(tgt_Object_Type *object_p, int object_number, MASTER_ENUM modelenum);
void Bounds_Make_Box(MODEL_TYPE *model_p);
void choose_clip_blockers(MODEL_TYPE *model_p);
void SetupBackgroundSectionShadows(int object_number, VarList_Physics *pPhyVarList, int iElements);
void SetupBackgroundSectionVisibility(int object_number, VarList_Visible *pVisibleVarList, int iElements);
void SetupBackgroundSectionTexture(int object_number, VarList_Texture *pTextureVarList, int iElements);
void SetupBackgroundSectionVariables(MEFile *pFile);
void tgtProcessTextureWad(int file, char *wad_ptr, int type, MASTER_ENUM model_enum, eTextureFlags free);
void tgtProcessObjectModel(void *file_buffer, MASTER_ENUM model_enum, int group);
void tgtProcessObjectModelFaceAndHands(void *file_buffer, MASTER_ENUM model_enum, int group);
void tgtResetBonePositions(int obj_index);

// PS2/Renderer/endian.cpp
void swap_u_int_4(unsigned int *tni4);

// PS2/FileIODrv/FileIODrv.cpp
void CD_Initialise(int flag);
void CreateFileName(char *buffer, int id, int flag);
void Init_WAD_Table();
int GetCDFileSize(int index);
void StartAsyncCDLoad(char *buff);
int AsyncProcessLoad();
int GetHDFileSize(int index);
int StartAsyncHDLoad(char *buff);
int GetAsyncFileSize(int index);
void StartAsyncLoadFile(char *buff);
int AsyncLoadStatus();
int BlockedLoadFile(int index, char *buff);
int LoadSubWadFile(int index, char *buff);
int LoadSubWadFileHIGH(int index, char **ptr);
int GetWadFileCount(char *ptr);
void GetWadFileInformation(char *ptr, int file, char **file_ptr, int *file_length);
void *AllocateFile(int file);
void FreeFile();

// PS2/General/General.cpp
void OldRotate2DCoords(float angle, float *input, float *output);
void Rotate2DCoords(float angle, float *input, float *output);

// PS2/Renderer/ps2Timer.cpp
void tgtInitTimer();
void tgtStartTimer();
int tgtReadTimer();
int func_001B3E68();
float func_001B3E80();

// PS2/Maths/ps2math.cpp
void RalphVu0RotTransPersNClipCol(u_long128 *v0, float (*m0)[4], pxVec4f *v1, pxVec4f *st, pxVec4f *c, int n);
void Vu0RotTransPersNWarp(u_long128 *v0, float (*m0)[4], pxVec4f *v1, pxVec4f *st, pxVec4f *c, int n, void *warp_info);
void Vu0RotTransPersNWarpST(u_long128 *v0, float (*m0)[4], pxVec4f *v1, pxVec4f *st, pxVec4f *c, int n);
void Vu0RotTransPersNf(float *v0, float (*m0)[4], float *v1, int num);
float RalphVu0RotTransPers(int *v0, float (*m0)[4], float *v1, int mode);
float RalphVu0RotTransPersFloat(float *v0, float (*m0)[4], float *v1);
float pxMath_NormalizeLength(float *v0, float *v1);
void RalphVu0DecomposeMatrix(float (*m0)[4], float *vec);
void pxMath_SetTranslation(float (*matrix)[4], float *trans);
void pxMath_GetTranslation(float *trans, float (*matrix)[4]);
void pxMath_ApplyMatrix(float *v0, float (*m0)[4], float *v1);
void pxMath_MulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4]);
void pxMath_OuterProduct(float *v0, float *v1, float *v2);
float pxMath_InnerProduct(float *v0, float *v1);
void pxMath_Normalize(float *v0, float *v1);
void func_001B44D8(float *v0, float *v1);
void pxMath_TransposeMatrix(float (*m0)[4], float (*m1)[4]);
void pxMath_InverseMatrix(float (*m0)[4], float (*m1)[4]);
void pxMath_AddVector(float *v0, float *v1, float *v2);
void func_001B45D0(float *v0, float *v1, float *v2);
void pxMath_SubVector(float *v0, float *v1, float *v2);
void func_001B4600(float *v0, float *v1, float *v2);
void pxMath_MulVector(float *v0, float *v1, float *v2);
void func_001B4630(float *v0, float *v1, float *v2);
void pxMath_MulVector(float *v0, float *v1);
void pxMath_ScaleVector(float *v0, float t);
void func_001B4680(float *v0, float *v1, float *v2);
void func_001B4698(float *v0, float *v1, float *v2);
void pxMath_MulMatrix(float (*m0)[4], float (*m1)[4]);
void func_001B4750(float *v0, float *v1);
void func_001B4768(float *v0, float *v1);
void pxMath_Normalize(float *v0);
void pxMath_TransMatrix(float (*m0)[4], float *tv);
void pxMath_RotMatrixX(float (*m0)[4], float rx);
void pxMath_RotMatrixY(float (*m0)[4], float ry);
void pxMath_RotMatrixZ(float (*m0)[4], float rz);
void pxMath_RotMatrix(float (*m0)[4], float *rot);
void func_001B4A28(float (*m0)[4], float (*m1)[4]);
void pxMath_ScaleVector(float *v0, float *v1, float t);
void pxMath_TransMatrix(float (*m0)[4], float (*m1)[4], float *tv);
void pxMath_CopyVector(float *v0, float *v1);
void pxMath_FTOI0Vector(int *v0, float *v1);
void pxMath_ITOF0Vector(float *v0, int *v1);
void pxMath_UnitMatrix(float (*m0)[4]);
extern "C" void _sceVu0ecossin(float t);
void pxMath_RotMatrixZ(float (*m0)[4], float (*m1)[4], float rz);
void pxMath_RotMatrixX(float (*m0)[4], float (*m1)[4], float rx);
float func_001B4D28(float *v0);
void pxMath_RotMatrixY(float (*m0)[4], float (*m1)[4], float ry);
void pxMath_RotMatrix(float (*m0)[4], float (*m1)[4], float *rot);
void pxMath_LightColorMatrix(float (*m)[4], float *c0, float *c1, float *c2, float *a);
void pxMath_RotTransPers(int *v0, float (*m0)[4], float *v1, int mode);
void pxMath_RotateVector(float *v0, float *v1, float *vAng);
void pxMath_ScaleMatrix(float (*m0)[4], float *v0);
float pxMath_VectorLength(float *v0);
void PS2Math_RotateUV(float fAngle, float *t0, float *d0);
int tgtSideOfLine2D(float *point, float *line_start, float *line_end);
float tgtPoint2LineSquared(float *point, float *line_start, float *line_end, float *intersection);
float tgtPoint2LineLimitedSquared(float *point, float *line_start, float *line_end, float *intersection, int flags, int *outside_f);
int tgtIntersectLineLineXZ(float *start1, float *end1, float *start2, float *end2);
void tgtGet_Camera_VectorFwd(float *fwdVec);
void tgtGet_Camera_VectorRight(float *rightVec);
void tgtGet_Camera_VectorUp(float *upVec);
void tgtMake_Vector_Relative_Camera(float *output, float *input);
void Get_Sub_Object_AnglesR(tgt_Object_Type *object_p, int sub_num, float *vector);
void tgtTransMatrixW(float (*m0)[4], float (*m1)[4], float *tv);

// PS2/mpegmovie/audiodec.cpp
int audioDecCreate(AudioDec *ad, u_char *buff, int buffSize, int iopBuffSize);
int audioDecDelete(AudioDec *ad);
void audioDecPause(AudioDec *ad);
void audioDecResume(AudioDec *ad);
void audioDecStart(AudioDec *ad);
void audioDecReset(AudioDec *ad);
void audioDecBeginPut(AudioDec *ad, u_char **ptr0, int *len0, u_char **ptr1, int *len1);
void audioDecEndPut(AudioDec *ad, int size);
int audioDecIsPreset(AudioDec *ad);
int audioDecSendToIOP(AudioDec *ad);
void changeInputVolume(u_int val);

// PS2/mpegmovie/disp.cpp
void clearGsMem(int r, int g, int b, int disp_width, int disp_height);
void setImageTag(u_int *tags, void *image, int index, int image_w, int image_h);
int vblankHandler(int val);
int handler_endimage(int val);
void startDisplay(int waitEven);
void endDisplay();
void SaveImageFromVram();
void LoadImageToVram();

// PS2/mpegmovie/ps2Movie.cpp
void Alloc_Buf();
void Free_Buf();
int mpegmovie(char *name, unsigned int volume, int width, int height);
int func_001B7270(char *name, unsigned int volume, int width, int height, int (*callback)(int));
void switchThread();
void ErrMessage(char *message);
void proceedAudio();
void SetAudioPlayFlag(bool bWithAudio);

// PS2/mpegmovie/read.cpp
int videoCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data);
int pcmCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data);

// PS2/mpegmovie/readbuf.cpp
void readBufCreate(ReadBuf *b, u_char *data_p);
void readBufDelete(ReadBuf *b);
int readBufBeginPut(ReadBuf *b, u_char **ptr);
int readBufEndPut(ReadBuf *b, int size);
int readBufBeginGet(ReadBuf *b, u_char **ptr);
int readBufEndGet(ReadBuf *b, int size);

// PS2/mpegmovie/strfile.cpp
int strFileOpen(StrFile *file, char *filename);
int strFileClose(StrFile *file);
int strFileRead(StrFile *file, void *buff, int size);

// PS2/mpegmovie/util.cpp
void *DmaAddr(void *val);
void *UncAddr(void *val);

// PS2/mpegmovie/vibuf.cpp
int getFIFOindex(ViBuf *f, void *addr);
void setD3_CHCR(u_int val);
void setD4_CHCR(u_int val);
void scTag2(QWORD *q, void *addr, u_int id, u_int qwc);
int viBufCreate(ViBuf *f, u_long128 *data, u_long128 *tag, int size, TimeStamp *ts, int n_ts);
int viBufReset(ViBuf *f);
void viBufBeginPut(ViBuf *f, u_char **ptr0, int *len0, u_char **ptr1, int *len1);
void viBufEndPut(ViBuf *f, int size);
int viBufAddDMA(ViBuf *f);
int viBufStopDMA(ViBuf *f);
int viBufRestartDMA(ViBuf *f);
int viBufDelete(ViBuf *f);
int viBufCount(ViBuf *f);
void viBufFlush(ViBuf *f);
int viBufModifyPts(ViBuf *f, TimeStamp *new_ts);
int viBufPutTs(ViBuf *f, TimeStamp *ts);
int viBufGetTs(ViBuf *f, TimeStamp *ts);

// PS2/mpegmovie/videodec.cpp
int videoDecCreate(VideoDec *vd, u_char *mpegWork, int mpegWorkSize, u_long128 *data, u_long128 *tag, int tagSize, TimeStamp *pts, int n_pts);
void videoDecSetDecodeMode(VideoDec *vd, int ni, int np, int nb);
int videoDecSetStream(VideoDec *vd, int strType, int ch, sceMpegCallback cb, void *data);
void videoDecBeginPut(VideoDec *vd, u_char **ptr0, int *len0, u_char **ptr1, int *len1);
void videoDecEndPut(VideoDec *vd, int size);
void videoDecReset(VideoDec *vd);
int videoDecDelete(VideoDec *vd);
void videoDecAbort(VideoDec *vd);
u_int videoDecGetState(VideoDec *vd);
u_int videoDecSetState(VideoDec *vd, u_int state);
int videoDecPutTs(VideoDec *vd, long pts_val, long dts_val, u_char *start, int len);
int videoDecInputCount(VideoDec *vd);
int videoDecInputSpaceCount(VideoDec *vd);
int videoDecFlush(VideoDec *vd);
int videoDecIsFlushed(VideoDec *vd);
void videoDecMain(VideoDec *vd);
int decBs0(VideoDec *vd);
int mpegError(sceMpeg *mp, sceMpegCbDataError *cberror, void *anyData);
int mpegNodata(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);
int mpegStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);
int mpegRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);
int mpegTS(sceMpeg *mp, sceMpegCbDataTimeStamp *cbts, void *anyData);

// PS2/mpegmovie/vobuf.cpp
void voBufCreate(VoBuf *f, VoData *data, VoTag *tag, int size);
void voBufDelete(VoBuf *f);
void voBufReset(VoBuf *f);
int voBufIsFull(VoBuf *f);
void voBufIncCount(VoBuf *f);
VoData *voBufGetData(VoBuf *f);
int voBufIsEmpty(VoBuf *f);
VoTag *voBufGetTag(VoBuf *f);
void voBufDecCount(VoBuf *f);

// PS2/MemoryCard/Memcard.cpp
int MC_Control();
void func_001BB058(int port, int slot);
int func_001BB0C8();
int MemCardAccept(int port, int slot);
int MemCardCreateGame(int port, int slot);
int MemCardReadGame(int port, int slot);
int MemCardSaveGame(int port, int slot);
int MemCardFormat(int port, int slot);
int MemCardUnformat(int port, int slot);
int MemCardDirInfo(sceMcTblGetDir *info, int maxent);
int McDefaultEnt();
void LoadIop4Mc();
void MC_InitFE();
void MC_UnInit();
void MC_InitiateLoad(int card, funcDataRoutine *pDataRtn, void *pPassalong);
void MC_InitiateSave(int card, eMCForce forceFlag, funcDataRoutine *pDataRtn, void *pPassalong);
void MC_EnableMemoryCardAccess();
int MC_CardSpaceAvailable();

// PS2/streamTex/StreamTex.cpp
int LoadStreamTexFile(int iFileId, IDEC_MOVIE *pMovieInfo);
void InitStreamTex();
void DeInitStreamTex();
void DestroyStreamTex(IDEC_MOVIE *pMovieInfo);
void SetStreamTexInfo(IDEC_MOVIE *pMovieInfo);
void RestartStreamTex(IDEC_MOVIE *pMovieInfo);
void StartDecTex(IDEC_MOVIE *pMovieInfo);
void EndDecTex(IDEC_MOVIE *pMovieInfo);
void func_001BDAC8(IDEC_MOVIE *pMovieInfo);
int openFileForStreamRead(int iFileId, IDEC_MOVIE *pMovieInfo);
int resetOpenFile(IDEC_MOVIE *pMovieInfo);
int readDataToBuf(IDEC_MOVIE *pMovieInfo);
int readFile(int fileId, IDEC_MOVIE *pMovieInfo, int *filesize);
int ProcessLoadedIPU(ASYNC_FILE_DEF *file_info_p);
void setToIPUtags(unsigned int *tag, unsigned char *p, int size);
void setDMAtoIPU(unsigned int *tag);
void setDMAfromIPU(sceIpuRGB32 *rgb32, int count);
void setDMAfromIPU16Bit(sceIpuRGB16 *rgb16, int count);
void ReadIPUHeader(IDEC_MOVIE *movie, unsigned char *fileData, unsigned int texbp);
unsigned int getFlags();
void setLoadImageTags(unsigned int *tags, void *image, IDEC_MOVIE movie);
void loadImage(unsigned int *tags);
void loadTexture(IDEC_MOVIE *pMovieInfo, u_long128 *pBuff);
void SetStreamTexSprInfo(IDEC_MOVIE *pMovieInfo, int x, int y, int w, int h);

// PS2/JoypadDrv/JoyPadDrv.cpp
void JoyPad_SystemInitialise();
void JoyPad_PadInitialise(int pad, PLATFORM_PAD_DEF *ptr);
void Process_Joystick(int index, PLATFORM_PAD_DEF *ptr, int read_type);
int JoyPad_UpdateInfo(int pad, PLATFORM_PAD_DEF *ptr, int type);
void OutputShockData(int index);
void JoyPad_SetShockValue(int index, int value1, int value2, int time);
void JoyPad_UpdateShockValues();
void JoyPad_StopAllShocks();

// PS2/Main/PS2Main.cpp
void LoadIOPModules();
void PermanentRalphInitialisation();
void SomeRalphInitialisation();

// PS2/Sound/PS2Sound.cpp
int Send_To_IOP_Audio(void *ptr, int size, int command, int flag, int retry);
void Sound_AsyncCallback(void *);
void PS2SoundSystemInitialise(int effect_count, int player_sound_count);
void PS2SoundSystemUnInitialise();
int Sound_GetPitchValue(VAG_HEADER *VagHdr);
void Sound_StartAsyncUpload(char *buffer, unsigned short *pitch, int size, int mem);
int Sound_ProcessAsyncUpload();
bool AddSoundToList(SOUND_INFO *theSound, int sound);
int AssignSoundToVoice(unsigned int theSoundNum);
int PS2SoundAddSample(void *buffer, int sound, int mem);
void PS2SoundUpdateSystem();
void PS2SoundSetMode(SOUND_MODE mode);
void PS2SoundEffectVolume(int volume);
void PS2SoundStreamVolume(int volume);
void PS2SoundMasterVolume(int volume);
void ScaleEffectChannelVolume(short *volume);
void PS2SoundVoiceVolume(unsigned int voiceNum, short left_volume, short right_volume);
void PS2SoundVoicePitch(unsigned int voiceNum, unsigned short pitch);
void PS2SoundVoiceADSR(int voice, unsigned int adsr);
void PS2SoundVoiceDelay(int voice, unsigned short delay);
int PS2SoundStatusVoice(int voice);
int PS2SoundStatusAllVoices();
void PS2SoundStopVoice(int voice);
void PS2SoundStopAllVoices();
void PS2SoundStreamMedia(MEDIA_TYPE media);
void PS2SoundInitStream();
void PS2SoundUnInitStream();
void PS2SoundPlayStream(int file_id);
void PS2SoundCueStream(int file_id);
void PS2SoundStopStream();
void PS2SoundPauseStream();
void PS2SoundUnPauseStream();
void PS2SoundLoopStream(int flag);
int func_001C0000();
void PS2SoundBackupPlayerSounds(int player, int first_sound, int count);
void PS2SoundRestorePlayerSounds(int player, int first_sound, int count);

// XMen3/SOURCE/Gamecode/BeamFX.cpp
void TriggerBeamHitParticle(GS_Object_Type *pObject, beamdesc_t *pBeam, float *vecPos);

// XMen3/SOURCE/Gamecode/DustSystem.cpp
void UpdateCharacterDust(GameTask *pGameTask);

// XMen3/SOURCE/Gamecode/fx_gen.cpp
void func_001C1088(float x, float y, float z);
void StartBlockEffect(float x, float y, float z);
void StartHitParticleEffect(int x, int y, int z, int group, int type);
void Start_HitParticle1_Sprite(int x, int y, int z, int vx, int vy, int vz);
void StartHitParticle1Effect(int x, int y, int z, int damage_type);
void ClearAllFX();

// XMen3/SOURCE/Gamecode/menu_particle.cpp
void read_particlefile(CParticleGenerator *pGen);
void write_particlefile(CParticleGenerator *pGen);
void process_particleflags(CParticleGenerator *pGen);
void makeflagvalue(CParticleGenerator *pGen);
void particle_menu();
char *ps2_block_read_file(char *filename, MEM_BLOCKS memType, int *pReadLen);
int ps2_open_file_append(char *filename);

// XMen3/SOURCE/Gamecode/neweffects.cpp
void NewEffect_Destructor(void *pData);
void EffectSystem_NullParent(effectdesc_t *pEffect);
void EffectSystem_Initialize();
void EffectSystem_UnInitialize();
void EffectSystem_ApplyEffect(float fLerp, effectdesc_t *pEffect);
void EffectSystem_RemoveEffect(effectdesc_t *pEffect);
effectdesc_t *EffectSystem_DestroyEffect(effectdesc_t *pDesc);
void EffectSystem_Update();
void EffectSystem_ProcessDefault(GS_Object_Type *pObject);
void EffectSystem_CheckEffects();
void EffectSystem_Trigger_Event(G_Object_Type *object_p, unsigned int nTrigger, unsigned int nArg);
EFFECT_PTR_DEF_t *EffectSystem_FindGObjectRef(G_Object_Type *pObject, EFFECT_OBJECT_DEF_t *pEffect);

// XMen3/SOURCE/Gamecode/newfx_bastion.cpp
void FX_BASTION_Init(int iPlayerID, BastionFX *pFX);
void FX_BASTION_DeInit(int iPlayerID, BastionFX *pFX);
void FX_BASTION_GameTaskUpdate(GameTask *pGameTask);
void FX_BASTION_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, BASTION_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_beast.cpp
void FX_BEAST_Init(int iPlayerID, BeastFX *pFX);
void FX_BEAST_DeInit(int iPlayerID, BeastFX *pFX);
void FX_BEAST_GameTaskUpdate(GameTask *pGameTask);
void FX_BEAST_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, BEAST_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_bishop.cpp
void FX_BISHOP_Init(int iPlayerID, BishopFX *pFX);
void FX_BISHOP_DeInit(int iPlayerID, BishopFX *pFX);
void FX_BISHOP_GameTaskUpdate(GameTask *pGameTask);
void FX_BISHOP_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, BISHOP_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_blob.cpp
void FX_BLOB_Init(int iPlayerID, BlobFX *pFX);
void FX_BLOB_DeInit(int iPlayerID, BlobFX *pFX);
void FX_BLOB_GameTaskUpdate(GameTask *pGameTask);
void FX_BLOB_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, BLOB_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_bpsylocke.cpp
void FX_BPSYLOCKE_Init(int iPlayerID, BpsylockeFX *pFX);
void FX_BPSYLOCKE_DeInit(int iPlayerID, BpsylockeFX *pFX);
void FX_BPSYLOCKE_GameTaskUpdate(GameTask *pGameTask);
void FX_BPSYLOCKE_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, BPSYLOCKE_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_cyclops.cpp
void FX_CYCLOPS_Init(int iPlayerID, CyclopsFX *pFX);
void FX_CYCLOPS_DeInit(int iPlayerID, CyclopsFX *pFX);
void FX_CYCLOPS_GameTaskUpdate(GameTask *pGameTask);
void FX_CYCLOPS_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, CYCLOPS_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_darkphoenix.cpp
void FX_DARKPHOENIX_Init(int iPlayerID, DarkphoenixFX *pFX);
void FX_DARKPHOENIX_DeInit(int iPlayerID, DarkphoenixFX *pFX);
void FX_DARKPHOENIX_GameTaskUpdate(GameTask *pGameTask);
void FX_DARKPHOENIX_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, DARKPHOENIX_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_forge.cpp
void FX_FORGE_Init(int iPlayerID, ForgeFX *pFX);
void FX_FORGE_DeInit(int iPlayerID, ForgeFX *pFX);
void FX_FORGE_GameTaskUpdate(GameTask *pGameTask);
void FX_FORGE_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, FORGE_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_gambit.cpp
void FXGambit_Level4Super(G_Object_Type *pObject);
void FXGambit_ProcessDefault(GS_Object_Type *pObject);
void FX_GAMBIT_Init(int iPlayerID, GambitFX *pFX);
void FX_GAMBIT_DeInit(int iPlayerID, GambitFX *pFX);
void FX_GAMBIT_GameTaskUpdate(GameTask *pGameTask);
void FX_GAMBIT_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, GAMBIT_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);
void FX_GS1_Pick_A_Card(GambitFX *pFX);
void FX_Check_Gambit_Effects_On_Hit(G_Object_Type *pAttacker, G_Object_Type *pOpp, int iAttack_Part);
void FX_GS1_Update_Cards(GambitFX *pFX);

// XMen3/SOURCE/Gamecode/newfx_havok.cpp
void FX_HAVOK_Init(int iPlayerID, HavokFX *pFX);
void FX_HAVOK_DeInit(int iPlayerID, HavokFX *pFX);
void FX_HAVOK_GameTaskUpdate(GameTask *pGameTask);
void FX_HAVOK_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, HAVOK_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_juggernaut.cpp
void FX_JUGGERNAUT_Init(int iPlayerID, JuggernautFX *pFX);
void FX_JUGGERNAUT_DeInit(int iPlayerID, JuggernautFX *pFX);
void FX_JUGGERNAUT_GameTaskUpdate(GameTask *pGameTask);
void FX_JUGGERNAUT_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, JUGGERNAUT_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_ladydeath.cpp
void FX_LADYDEATH_Init(int iPlayerID, LadydeathFX *pFX);
void FX_LADYDEATH_DeInit(int iPlayerID, LadydeathFX *pFX);
void FX_LADYDEATH_GameTaskUpdate(GameTask *pGameTask);
void FX_LADYDEATH_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, LADYDEATH_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_magneto.cpp
void FX_MAGNETO_Init(int iPlayerID, MagnetoFX *pFX);
void FX_MAGNETO_DeInit(int iPlayerID, MagnetoFX *pFX);
void FX_MAGNETO_GameTaskUpdate(GameTask *pGameTask);
void FX_MAGNETO_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, MAGNETO_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_main.cpp
void FX_InitCharacter(int iPlayerID);
void FX_InitCharacters();
void FX_DeInitCharacter(int iPlayerID);
bool FX_HitOccurred(int iPlayerID, int iHit_Sprite_Height);
void FX_LoadCharacterModels(int iPlayerID, int iPlayerMem, unsigned int iVram);
void ProcessEffectTrigger(void *ptr, int type, int iAnim, int iFrame, int iEffectID, int iArg1, int iArg2, int iArg3, int iArg4);
void ProcessGlobalCharEffectTrigger(CharParticleFXContainer *pCPFC, CharGSObjectFXContainer *pCOFC, G_Object_Type *pGObj, int iAnim, int iFrame, CHARACTER_FX_COMMANDS eEffect, int iArg1, int iArg2, int iArg3, int iArg4);
void FX_KillCharacterEffects(G_Object_Type *object_p);
bool FX_ShowHitParticle(CharGSObjectFX *pCOFX, CharParticleFXContainer *pCPFC, G_Object_Type *pGObj);
void ProcessCharEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, int iEffectID, int iArg1, int iArg2, int iArg3, int iArg4);
void ProcessModelEffectTrigger(void *ptr, int iAnim, int iFrame, int iEffectID, int iArg1, int iArg2, int iArg3, int iArg4);
bool FX_AssociateModelToGSObject(int iPlayerID, GS_Object_Type *pGSObj, int iModelID);
PHYSICS_MODEL *FX_CreatePhysics(GS_Object_Type *pGSObj, GS_Object_Type *pGSModel, float *pfOrg, float *pfDir, float fSpeedMPS, float fGravity, int iAnimID);
void FX_GetSubObjectPosition(G_Object_Type *pGObj, int iSubObj, float *vecPos);
int GeneralSub2CharacterSub(G_Object_Type *object_p, int sub);
int GeneralSub2CharacterSubAndOffset(G_Object_Type *object_p, int sub, float *vecOffset);
void FX_InitParticleContainer(CharParticleFXContainer *pCPFC, CharParticleFX *pCPFX, int iMaxParticles, int iPFXType);
void FX_InitGSObjectContainer(CharGSObjectFXContainer *pCOFC, CharGSObjectFX *pCOFX, int iMaxObjects);
void FX_DeInitGSObjectContainer(CharGSObjectFXContainer *pCOFC, CharGSObjectFX *pCOFX);
CharParticleFX *FX_GetAvailableParticleStruct(CharParticleFXContainer *pCPFC);
CharGSObjectFX *FX_GetAvailableGSObjectStruct(CharGSObjectFXContainer *pCOFC);
CharParticleFX *FX_AttachParticleToLimb(CharParticleFXContainer *pCPFC, G_Object_Type *pGObj, int iLimb, int iLifeTime, int iParticleID, int iFlexVar);
GS_Object_Type *FX_AttachModelToLimb(CharGSObjectFXContainer *pCOFC, G_Object_Type *pGObj, int iLimb, int iLifeTime, int iModelID, int iArgument);
CharParticleFX *FX_AttachParticleToObject(CharParticleFXContainer *pCPFC, GS_Object_Type *pGSObj, int iLifeTime, int iParticleID);
CharParticleFXContainer *GetCharParticleFXContainer(int iPlayerID, int iPlayerType);
CharGSObjectFXContainer *GetCharGSObjFXContainer(int iPlayerID, int iPlayerType);
int GetTarget(PHYSICS_MODEL *pPM);
void CollisionCheck(PHYSICS_MODEL *pPM);
void FX_UpdateProjectileCollisions();
void FX_ClearEffectHitTriggers(CharGSObjectFX *pCOFX);
void FX_GSObjectsUpdate(CharGSObjectFXContainer *pCOFC, int iPlayerID);
void FX_ParticlesUpdate(CharParticleFXContainer *pCPFC, int iPlayerID);
void FX_SetProjectileParams(CharParticleFXContainer *pCPFC, float fGravity, int iControl, int iSpeed, int iExtraArg);
void FX_SetParticleCollision(CharParticleFXContainer *pCPFC, int iCollision, int iRange);
void FX_Set_Floor_Bomb(CharParticleFXContainer *pCPFC, int time, int iParticleID1, int iParticleID2, int iParticleID3);
void FX_SetProjectileDirection(CharParticleFXContainer *pCPFC, int iFlip_f, int iXDir, int iYDir, int iZDir);
void FX_SetModelFade(CharGSObjectFXContainer *pCOFC, int iInFrames, int iInAlpha, int iOutFrames, int iOutAlpha);
void FX_SetModelFlexUp(CharGSObjectFXContainer *pCOFC, int iFlexFrames, int iXScale, int iYScale, int iZScale);
void FX_SetModelFlexDown(CharGSObjectFXContainer *pCOFC, int iFlexFrames, int iXScale, int iYScale, int iZScale);
void FX_SetModelParams(CharGSObjectFXContainer *pCOFC, int iID, int iFlags, int iAlpha, float fScale);
void FX_SetModelScale(CharGSObjectFXContainer *pCOFC, int iXScale, int iYScale, int iZScale);
void FX_SetModelOffset(CharGSObjectFXContainer *pCOFC, int iXOffset, int iYOffset, int iZOffset);
void FX_SetModelAngles(CharGSObjectFXContainer *pCOFC, int iXAngle, int iYAngle, int iZAngle, G_Object_Type *pGObj);
void FX_SetParticleOffset(CharParticleFXContainer *pCPFC, int iXOffset, int iYOffset, int iZOffset);
void FX_SetModelRotate(CharGSObjectFXContainer *pCOFC, int iXAngle, int iYAngle, int iZAngle);
void FX_SetParticleDirection(CharParticleFXContainer *pCPFC, int iAngle);
void FX_SetParticleLifeTime(CharParticleFXContainer *pCPFC, int iLifeTime);
void FX_SetParticleWavelength(CharParticleFXContainer *pCPFC, int iY_Steps, int iY_Radius, int iZ_Steps, int iZ_Radius);
void FX_SetParticleHoming(CharParticleFXContainer *pCPFC, int iHomingFrameCount, int iHomingSpeed);
void FX_EndParticleProjectile(PHYSICS_MODEL *pPM);
void FX_StartBomb(PHYSICS_MODEL *pPM);
int Bomb_Check(PHYSICS_MODEL *pPM);
void Explode_Bomb(PHYSICS_MODEL *pPM);
void FX_CollisionHitProjectile(PHYSICS_MODEL *pPM);
void FX_SetupModel(CharGSObjectFXContainer *pCOFC, CharGSObjectFX *pCOFX, GS_Object_Type *pGSModel, int iYAngle);
PHYSICS_MODEL *FX_StartProjectile(CharParticleFXContainer *pCPFC, CharGSObjectFXContainer *pCOFC, G_Object_Type *pGObj, int iSpecificFlags, int iParticleID, int iLifetime, int iLimb, int iAnimID);
void FX_ParticlesRemoveAll(CharParticleFXContainer *pCPFC, bool bKillInstant, G_Object_Type *pGObj);
void FX_GetOpponentDirVector(G_Object_Type *pGMe, float *vecDir);
void FX_GetForwardDirVector(G_Object_Type *pGObj, float *pfPos, float *pfDir);
void FX_SetLight(int red, int green, int blue);
void FX_LightCallback(GameTask *pGT);
void FX_AddParticleLight(CharParticleFX *pCPFX);
void FX_AddModelLight(CharGSObjectFX *pCOFX);
HitFX *FX_AddHitParticle(int limb, int particleID, int extraArg, int lifeTime, int iAnim, int particleLife, float dirAngle, int *offset);
CharGSObjectFX *FX_FindGSObjHit(CharGSObjectFX *pObjectArray, int maxObjects);
int Get_Model_Data_Origin(G_Object_Type *pGObj);

// XMen3/SOURCE/Gamecode/newfx_mystique.cpp
void func_001CA940(MystiqueFX *pFX);
void func_001CA988(MystiqueFX *pFX, G_Object_Type *pGObj, int iAnim, int iLifeTime);
void FX_MYSTIQUE_Init(int iPlayerID, MystiqueFX *pFX);
void FX_MYSTIQUE_DeInit(int iPlayerID, MystiqueFX *pFX);
void FX_MYSTIQUE_GameTaskUpdate(GameTask *pGameTask);
int func_001CAC28(GS_Object_Type *sobject_p, MASTER_ENUM sprite);
void FX_MYSTIQUE_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, MYSTIQUE_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_nightcrawler.cpp
void FX_NIGHTCRAWLER_Init(int iPlayerID, NightcrawlerFX *pFX);
void FX_NIGHTCRAWLER_DeInit(int iPlayerID, NightcrawlerFX *pFX);
void FX_NIGHTCRAWLER_GameTaskUpdate(GameTask *pGameTask);
void FX_NIGHTCRAWLER_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, NIGHTCRAWLER_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_phoenix.cpp
void FX_PHOENIX_Init(int iPlayerID, PhoenixFX *pFX);
void FX_PHOENIX_DeInit(int iPlayerID, PhoenixFX *pFX);
void FX_PHOENIX_GameTaskUpdate(GameTask *pGameTask);
void FX_PHOENIX_L40(PhoenixFX *pFX, G_Object_Type *pGObj, int iLifeTime, int iAnim);
void FX_PHOENIX_L40Update(PhoenixFX *pFX);
void FX_PHOENIX_L50Update(PhoenixFX *pFX);
void FX_PHOENIX_M00Update(PhoenixFX *pFX);
void FX_PHOENIX_M01Update(PhoenixFX *pFX);
void FX_PHOENIX_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, PHOENIX_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_psylocke.cpp
void FX_PSYLOCKE_Init(int iPlayerID, PsylockeFX *pFX);
void FX_PSYLOCKE_DeInit(int iPlayerID, PsylockeFX *pFX);
void FX_PSYLOCKE_GameTaskUpdate(GameTask *pGameTask);
void FX_PSYLOCKE_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, PSYLOCKE_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_pyro.cpp
void FX_PYRO_Init(int iPlayerID, PyroFX *pFX);
void FX_PYRO_DeInit(int iPlayerID, PyroFX *pFX);
void FX_PYRO_GameTaskUpdate(GameTask *pGameTask);
void FX_PYRO_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, PYRO_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_rogue.cpp
void FX_ROGUE_Init(int iPlayerID, RogueFX *pFX);
void FX_ROGUE_DeInit(int iPlayerID, RogueFX *pFX);
void FX_ROGUE_GameTaskUpdate(GameTask *pGameTask);
void FX_ROGUE_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, ROGUE_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_sabretooth.cpp
void FX_SABRETOOTH_Init(int iPlayerID, SabretoothFX *pFX);
void FX_SABRETOOTH_DeInit(int iPlayerID, SabretoothFX *pFX);
void FX_SABRETOOTH_GameTaskUpdate(GameTask *pGameTask);
void FX_SABRETOOTH_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, SABRETOOTH_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_sentinel_a.cpp
void func_001CB7B8(Sentinel_aFX *pFX);
void func_001CB818(Sentinel_aFX *pFX, G_Object_Type *pGObj, int iAnim, int iLifeTime);
void FX_SENTINEL_A_Init(int iPlayerID, Sentinel_aFX *pFX);
void FX_SENTINEL_A_DeInit(int iPlayerID, Sentinel_aFX *pFX);
void FX_SENTINEL_A_GameTaskUpdate(GameTask *pGameTask);
int func_001CBAB0(GS_Object_Type *sobject_p, MASTER_ENUM sprite);
void FX_SENTINEL_A_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, SENTINEL_A_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_sentinel_b.cpp
void FX_SENTINEL_B_Init(int iPlayerID, Sentinel_bFX *pFX);
void FX_SENTINEL_B_DeInit(int iPlayerID, Sentinel_bFX *pFX);
void FX_SENTINEL_B_GameTaskUpdate(GameTask *pGameTask);
void FX_SENTINEL_B_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, SENTINEL_B_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_storm.cpp
void FX_STORM_Init(int iPlayerID, StormFX *pFX);
void FX_STORM_DeInit(int iPlayerID, StormFX *pFX);
void FX_STORM_GameTaskUpdate(GameTask *pGameTask);
void FX_STORM_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, STORM_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_toad.cpp
void FX_TOAD_Lense_Crack_Update(ToadFX *pFX);
void FX_TOAD_Lense_Crack_Start(ToadFX *pFX, G_Object_Type *pGObj, int iAnim, int iLifeTime);
void FX_TOAD_Init(int iPlayerID, ToadFX *pFX);
void FX_TOAD_DeInit(int iPlayerID, ToadFX *pFX);
void FX_TOAD_GameTaskUpdate(GameTask *pGameTask);
int FX_TOAD_Assign_Sprite(GS_Object_Type *sobject_p, MASTER_ENUM sprite);
void FX_TOAD_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, TOAD_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/newfx_wolverine.cpp
void FX_WOLVERINE_Init(int iPlayerID, WolverineFX *pFX);
void FX_WOLVERINE_DeInit(int iPlayerID, WolverineFX *pFX);
void FX_WOLVERINE_GameTaskUpdate(GameTask *pGameTask);
void FX_WOLVERINE_ProcessEffectTrigger(G_Object_Type *pGObj, int iAnim, int iFrame, WOLVERINE_FX eEffect, int iArg1, int iArg2, int iArg3, int iArg4);

// XMen3/SOURCE/Gamecode/particles.cpp
void New_Particle_Add_Subwad_To_Globals(char *pLoadAddr, int nSlot);
int ProcessLoadedParticles(ASYNC_FILE_DEF *file_info_p);
void Particle_Load_General_Data();
void Particle_Load_Object_Data(int file, int type, int mem);
void Particle_Trigger_Event(G_Object_Type *object_p, unsigned int nTrigger, unsigned int nArg);
void Particle_Set_Attribute(G_Object_Type *object_p, unsigned int nTrigger, unsigned int nArg);
GENERATOR_DEF_t *Particle_Add_Generator(PARTICLECOMMAND_t *pDesc);
void Particle_Destroy_Generator(CParticleGenerator *pGenerator);
CParticleGenerator *Particle_Find_Generator(int nUID, G_Object_Type *pObject);
CParticleGenerator *Particle_Find_Generator(G_Object_Type *pObject);
CParticleGenerator *Particle_Find_Generator(effectdesc_s *pEffect);
void Particle_Get_Attributes(PARTICLECOMMAND_t *pGenCom);
PARTICLECOMMAND_t *Particle_Get_Stored_Effect(int nType, int nNum, PARTICLECOMMAND_t *pCom);
void Particle_Get_Command_From_File(char *pBuf, int nBufSize, PARTICLECOMMAND_t *pCommand);
void Particle_Get_Object_Location(tgt_Object_Type *object_p, float *vecPosition);
void TriggerParticleHitEffect(PARTICLE_DEF_t *pParticle);
int CheckParticleToCharacterCollisions(int i, int attacking_part, int j, int k);
void func_001CF4C0(float x1, float z1, float x2, float z2, float camera_x, float camera_z);

// XMen3/SOURCE/Gamecode/particles_arena.cpp
void ArenaParticles_InitGenerators();
ARENA_PARTICLE_GEN *ArenaParticles_AddGenerator(float *vecPos, float *vecEnd, PARTICLECOMMAND_t *pDesc);
void ArenaParticles_RemoveGenerator(ARENA_PARTICLE_GEN *pGen);
void ArenaParticles_UpdateGenerators(GameTask *pGameTask);
bool ArenaParticles_StartEffect(ARENA_PARTICLE_EFFECT eArenaParticleEffect, float *vecPosition, float *vecDir, int iVisibleFlags, void *pUserData, void (*pUpdateFunction)(_ARENA_PARTICLE_GEN *), void (*pRemoveFunction)(_ARENA_PARTICLE_GEN *));
void ArenaParticles_VariablesSetup(VarList_Particles *pParticlesList, int iParticlesListCount, VarList_Visible *pVisibleList, int iVisibleListCount);

// XMen3/SOURCE/Gamecode/fe_Assets.cpp
void func_001CFE08(int asset);
void func_001CFE60(int asset);
void func_001CFEB0();
void SaveAssetsUnlockInfo();
void LoadAssetsUnlockInfo();
void px_assert(bool holds, char *text, char *message, char *file, int line, char *function);

// XMen3/SOURCE/Gamecode/fe_audioUtil.cpp
void UpdateVolMeter(S_Menu *pmm, int curr_sel, int vol);
void UpdateVolSprite(GS_Object_Type *sobject_p, int curr_vol);

// XMen3/SOURCE/Gamecode/fe_camera.cpp
void DeleteFeCamera();
float GetFeCamZoomInZ();
float GetFeCamZoomOutZ();

// XMen3/SOURCE/Gamecode/fe_charinfo.cpp
bool check_unlock_character();
bool check_unlockskin();
void func_001D11D8();
void func_001D1420();
int func_001D15C0();
int func_001D15F8(int char_sel);
int IsSkinUnlocked(int char_sel);
int feIsCharLocked(int char_sel);
void InitLoadedCharModel();
void SetLoadedCharModel(int iPlayer, int iModelId);
void feSetupCharInfo(stCharInfoLst *charinfo_list, int char_sel, int pad);
int feGetCurrSelCharId(S_Menu *pmm, int pad);
int feGetCurrSelCharName(int pad);
void MoveCharSelectFrame(S_Menu *pmm, int pad);
void HideCharSelectFrame(S_Menu *pmm, int pad);
void func_001D1D18(S_Menu *pmm, int pad);
void UnHideBigChar(S_Menu *pmm, int pad);
void MoveArenaSelectFrame(S_Menu *pmm, int pad);
void HideArenaSelectFrame(S_Menu *pmm, int pad);
void ResetDefaultCharSels(S_Menu *pmm);

// XMen3/SOURCE/Gamecode/fe_draw.cpp
void InitFe3DObject();
void PostInitFe3DObject();
int FlashColor(int color, int inc);
void UpdateSpriteObjectAnimFrame(GS_Object_Type *object_p);
void Draw_Front(S_Menu *pmm);
void func_001D28E0(S_Menu *pmm);
void PrintMenuTitle(S_Menu *pmm);
void draw_menutext(S_Menu *pmm, int scroll_item, int font_f, int pad);
void draw_stor_menu(S_Menu *pmm);
void draw_vers_menu(S_Menu *pmm);
void draw_acad_menu(S_Menu *pmm);
void draw_surv_menu(S_Menu *pmm);
void draw_arena_menu(S_Menu *pmm);
void draw_audio_menu(S_Menu *pmm);
void draw_game_option_menu(S_Menu *pmm);
void draw_option_menu(S_Menu *pmm, int font_f, int pad);
void draw_title_menu(S_Menu *pmm);
void draw_ccfg_menu(S_Menu *pmm);
void draw_key_setting_menu(S_Menu *pmm, int font_f, int pad);
void draw_key_preset_menu(S_Menu *pmm, int font_f, int pad);
void func_001D5F10(S_Menu *pmm);
void update_NFront_sprites(S_Menu *pmm);
void update_sprites(S_Menu *pmm);
void PrintErrMsg(S_Menu *pmm);
void PrintHelpInfo(S_Menu *pmm);
void prnt_char_name(S_Menu *pmm, int pad);
void DrawUnLockDlg();
void func_001D7628(S_Menu *pmm);
void func_001D7A28(int x, int y, int iYes);

// XMen3/SOURCE/Gamecode/fe_mcutil.cpp
void restore_params();
void cbLoad(char *pInfo, void *pPassthru);
void cbSave(char *pInfo, void *pPassthru);
int save_confirm(S_Menu *pmm, int pad);
void drawSaveConfirmMsg();
void MCReadInit();
int mc_read(int pad, char *msg);
void mc_process(S_Menu *pmm, int pad);
void DispDialog(char *msg);
void ProcessErrMsg(S_Menu *pmm, char *msg);
void display_err(char *msg);
void display_warning(char *msg);
void PrntWarningMsg(int x, int y);
void mcDrawMsg();
void setupDialogMsg(char *msg);
void setupWarningMsg(char *msg);
void setupErrMsg(char *msg);
void DisableDrawMcMsg();

// XMen3/SOURCE/Gamecode/fe_menu.cpp
void menu_init(S_Menu *pmm);
void InitCharInfo(S_Menu *pmm);
void title_func(S_Menu *pmm);
void menu_func(S_Menu *pmm);
void sub_menu_func(S_Menu *pmm);
void stor_func(S_Menu *pmm);
void arcade_func(S_Menu *pmm);
void arcade_option_func(S_Menu *pmm);
void surv_func(S_Menu *pmm);
void surv_result_func(S_Menu *pmm);
void arena_func(S_Menu *pmm);
void SubArenaFunc(S_Menu *pmm);
void vers_func(S_Menu *pmm);
void acad_func(S_Menu *pmm);
void SelectOpp(S_Menu *pmm);
void opt_func(S_Menu *pmm);
void func_001DDFD0(S_Menu *pmm);
void func_001DE498(S_Menu *pmm);
void ProcessAudioSetting(S_Menu *pmm, sAudioSetting *pAudioSettingInfo, int PadNum);
void audio_func(S_Menu *pmm);
void mc_func(S_Menu *pmm);
void records_func(S_Menu *pmm);
void screen_func(S_Menu *pmm);
void ccfg_func(S_Menu *pmm);
void game_option_func(S_Menu *pmm);
void navi_character_list(S_Menu *pmm, int pad);
void SetCharInfo(S_Menu *pmm, int iPad);
void navi_arena_list(S_Menu *pmm, int pad);
void setArenaTexture(S_Menu *pmm);
void init_key_setting_menu(int pad);
void key_setting_func(S_Menu *pmm, int pad);
void func_001E2418(S_Menu *pmm, int pad);
void func_001E25F8(S_Menu *pmm, int pad);
void func_001E26A8(S_Menu *pmm, int pad);
void func_001E2B48(S_Menu *pmm, int pad);
void *FEMenu_LookupAction(int action_id);
void func_001E3098(S_Menu *pmm);
void setGameCharParam(S_Menu *pmm, int padIdx);
void setGameAudioVol();
void setGameMode(int mode);
int IsArenaLocked(int iArena);
void setBigArenaTex(S_Menu *pmm);
void setGameArena(S_Menu *pmm, int iSel);
void setGameSubArena(int iSel);
void InitSubArenaMenu(S_Menu *pmm);
void InitPadInputDlg(S_Menu *pmm);
void ResetDialog();
void InitUnLockDlg();
void DoUnLockDlg();
void UnLockAll();
void MemCardCheck(S_Menu *pmm);
bool check_unlockmap();

// XMen3/SOURCE/Gamecode/fe_sound.cpp
bool IsFrontEndSoundPlaying();

// XMen3/SOURCE/Gamecode/unnamed_001E44C8.cpp
void func_001E44C8(int which);
bool func_001E49D0(int pad);
bool func_001E4A48(int pad);
bool func_001E4AB8(int pad);
bool func_001E4B18(int pad);
void func_001E4B78(int pad);
int func_001E4BF0(int pad);
void func_001E4C88(int pad);
int func_001E4CE8(int pad);
void func_001E4D58(S_Menu *pmm, int pad);
void func_001E4E58(S_Menu *pmm, int pad);

// XMen3/SOURCE/Gamecode/fe_spr_lst.cpp
void func_001E53B0(int character_type);
void func_001E5520(int character_type);
void func_001E5690(int which);
void func_001E5848(int which);
void func_001E5A00(int player, int count, int hidden_f);

// XMen3/SOURCE/Gamecode/feMeshProc.cpp
void feMeshInit();
void feInitLoadMesh();
bool feProcLoadMesh();
void fePostProcMesh();
void HideAllMesh();
void InitFeMeshesPosInArena();
void SetFeMenuMeshAnim(int iMenuId);
void SetFeMenuReverseMeshAnim(int iMenuId);
bool IsFeMeshAnim(int iMenuId);
bool IsFeMeshReverseAnim(int iMenuId);
void AnimateFeMesh();
void DrawFeMesh(int iMenuId);
void FreeFeMeshGsObj();

// XMen3/SOURCE/Gamecode/feStreamTex.cpp
void DisableTexChannel(int iTexChannel);
void EnableTexChannel(int iTexChannel);
void DisableAllTexChannels();
void func_001E9238();
void func_001E9278();
void func_001E92C0();
bool isTexChannelActive(int iTexChannel);
bool func_001E9320(int iTexChannel);
int SetupTexChannel(int iTexId, int iStrFile);
void SetupTexSprite(int iTexChannel, int x, int y, int w, int h);
void UpdateTexChannel(int iChannel);
void ResetTexChannel(int iChannel);
void DeleteTexChannel(int iTexChannel);
void DeleteAllTexChannels();

// XMen3/SOURCE/Gamecode/fmv_play.cpp
int MoviePlayback(int fmv_num);
void intr_movie_play();
void credit_movie_play();
int ProcessPlayback(char *file_name, int movie, int volume, int width, int height);

// XMen3/SOURCE/Gamecode/Frontend.cpp
void frontend();
void init_front_sounds();
void init_frontend();
void SetFrontendRunState();
void CleanUpFe();
void init_params();
void PlayEndingFmv();
void SoftReset();
void func_001EAD60(int iButtons);
void func_001EAE18();
bool func_001EAEA0();
void func_001EAF68();

// XMen3/SOURCE/Gamecode/unnamed_001EB0A8.cpp
void func_001EB0A8(int iPicture);
void func_001EB2C0(int iPicture);
void func_001EB4D8();
void func_001EB528(int frames, int bLoad);
void func_001EB6E0(int picture);
void func_001EB828();
void func_001EB8F0();

// XMen3/SOURCE/Gamecode/story.cpp
void InitStoryProgression();
void UpdateStoryProgression(int iMatch);
bool isStoryCharChoice();
bool isStoryOppAIOff();
bool isStoryNewChar();
bool isStoryNewOpp();
bool isStoryNewArena();
short GetStoryChar();
short GetStoryOpp();
short GetStoryDifficulty(int iMatch);
short GetStoryStage(int iMatch);
short Get_Story_Rounds(int iMatch);
bool isStory_Timed_Survival(int iMatch);
bool isStory_Timed_Survival_End(int iMatch);
bool isStory_Timed_Survival_Round(int iMatch);
void is_Char_Same_As_Opp();
void SetCurrStoryOpp();
void SetCurrStoryArena(int iMap);
void SetCurrStorySubArena(int iMatch);
void setStoryCharParam();
void StoryOutroMoviePlay(int iMatch);
void StoryIntroMoviePlay(int iMatch);
void PrintStoryInfo();
void Init_Story_Continue();
void Update_Story_Continue(int iType);
int Story_Survival_Change_Opp();
void Story_Survival_Timer();
void Draw_Story_Survival_Timer_Numbers();
void Check_Story_Char_Select();
void Update_Story_Char_Select();
void Position_Story_Char_Select();
void Update_Story_Char_Select_Text();
void IGM_Set_Base_Parameters();
int IGM_Set_No_Controller();
void IGM_Check_For_Controller();
void IGM_Update_Menu_Controls();
void IGM_Do_Menu_Text();
void IGM_Update_Menu_Sounds();
int IGM_Do_Menu_Exit();
void IGM_Do_Menu_Directions();
void IGM_Do_Practice_Main_Menu();
void IGM_Do_New_Menu_Directions(int iFlag);
int IGM_Do_Practice_Options(int iDummy, int iPad);
void func_001F0528();
void func_001F0630(G_Object_Type *attacker, G_Object_Type *defender);
void func_001F06E0();
void func_001F0768();

// XMen3/SOURCE/Gamecode/anim_bas.cpp
void BastionAnimControl(G_Object_Type *object_p, int i);
void BastionEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_bea.cpp
void BeastAnimControl(G_Object_Type *object_p, int i);
void BeastEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_bis.cpp
void BishopAnimControl(G_Object_Type *object_p, int i);
void BishopEndAnimControl(G_Object_Type *object_p, int i);
void Update_Bishop_Charge(G_Object_Type *pObject, enBIS_CHARGE_TYPE iType, int iAttack_Part);
int Swap_Bishop_Charge_Attack(G_Object_Type *pObject, int iAnim);

// XMen3/SOURCE/Gamecode/anim_blo.cpp
void BlobAnimControl(G_Object_Type *object_p, int i);
void BlobEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_bps.cpp
void BPsylocAnimControl(G_Object_Type *object_p, int i);
void BPsylocEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_cyc.cpp
void CyclopsAnimControl(G_Object_Type *object_p, int i);
void CyclopsEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_dar.cpp
void DarkPhoAnimControl(G_Object_Type *object_p, int i);
void DarkPhoEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_for.cpp
void ForgeAnimControl(G_Object_Type *object_p, int i);
void ForgeEndAnimControl(G_Object_Type *object_p, int i);
int Forge_Super_Stance(G_Object_Type *pObject, int iPadd);

// XMen3/SOURCE/Gamecode/Anim_gam.cpp
void GambitAnimControl(G_Object_Type *object_p, int i);
void GambitEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_hav.cpp
void HavokAnimControl(G_Object_Type *object_p, int i);
void HavokEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_jug.cpp
void JuggernAnimControl(G_Object_Type *object_p, int i);
void JuggernEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_lad.cpp
void LadyDeaAnimControl(G_Object_Type *object_p, int i);
void LadyDeaEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_mag.cpp
void MagnetoAnimControl(G_Object_Type *object_p, int i);
void MagnetoEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_mys.cpp
void MystiquAnimControl(G_Object_Type *object_p, int i);
void MystiquEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_nig.cpp
void NightCrAnimControl(G_Object_Type *object_p, int i);
void NightCrEndAnimControl(G_Object_Type *object_p, int i);
void Nightcrawler_Bamf(G_Object_Type *pObject, int iAnim, int iFrame);
bool func_001F1A68(G_Object_Type *pObject, int iAnim);
void Start_Nightcrawler_Level_4_Super(int iPlayer);
int Update_Nightcrawler_Level_4_Super(int iFlag, int iApart, int iHeight_Part, int iPlayer);

// XMen3/SOURCE/Gamecode/Anim_pho.cpp
void PhoenixAnimControl(G_Object_Type *object_p, int i);
void PhoenixEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_psy.cpp
void PsylockAnimControl(G_Object_Type *object_p, int i);
void PsylockEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_pyr.cpp
void PyroAnimControl(G_Object_Type *object_p, int i);
void PyroEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_rog.cpp
void RogueAnimControl(G_Object_Type *object_p, int i);
void RogueEndAnimControl(G_Object_Type *object_p, int i);
int Check_Rogue_Steal(G_Object_Type *pObject, int iAnim);

// XMen3/SOURCE/Gamecode/Anim_sab.cpp
void SabretoAnimControl(G_Object_Type *object_p, int i);
void SabretoEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/ANIM_SHA.cpp
void SharedAnimControl(G_Object_Type *object_p, int i);
void SharedEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_sna.cpp
void SentinAAnimControl(G_Object_Type *object_p, int i);
void SentinAEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/anim_snb.cpp
void SentinBAnimControl(G_Object_Type *object_p, int i);
void SentinBEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_sto.cpp
void StormAnimControl(G_Object_Type *object_p, int i);
void StormEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_toa.cpp
void ToadAnimControl(G_Object_Type *object_p, int i);
void ToadEndAnimControl(G_Object_Type *object_p, int i);

// XMen3/SOURCE/Gamecode/Anim_wol.cpp
void WolveriAnimControl(G_Object_Type *object_p, int i);
void WolveriEndAnimControl(G_Object_Type *object_p, int i);

#endif
