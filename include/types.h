// The types of the American build with the changes of config/types_changed.csv and config/enums_changed.csv, written by tools/layouts.py. Do not edit.
#ifndef TYPES_H
#define TYPES_H

#include "common.h"

// VU0_CLIP_FLAGS: declared inside Vu0ClipBBoxFast__FPA3_fPf

class ARENA_LIGHT_DEFS;
class BeamFX;
class C3DFont;
class CBeamDraw;
class CMeshManager;
class CParticleGenerator;
class CParticleSystem;
class CSprite;
class CStateManager;
class CTextureManager;
class CTimer;
class ChunkContainer;
class CycleTimer;
class DeformableMeshMapping;
class DustSystem;
class FeCamFile;
class GENERATOR_DEF_s;
class GamePhysic;
class MEFile;
class PhysicsGroupArray;
class VarLink;
class VariableLink;
class pjjVec4f;
struct ANIM_ARRAY_DEF_s;
struct ANIM_DEF_s;
struct ARENA_PARTICLE_SOUND;
struct ASYNC_FILEDEF_tag;
struct ASYNC_FILE_DEF_tag;
struct BEAM_ARRAY_DEF_s;
struct BEAM_OBJECT_DEF_s;
struct BOUNDS_STRUCT;
struct BOX__3D_STRUCT;
struct Cell;    // defined nowhere in the records
struct DIRECTIONAL_LIGHT_STRUCT;
struct DustParticleInfo;
struct EFFECT_ARRAY_DEF_s;
struct EFFECT_OBJECT_DEF_s;
struct EFFECT_PTRARRAY_DEF_s;
struct EFFECT_PTR_DEF_s;
struct FLAGS_STRUCT;
struct FONT2DVERTEX;
struct FONT3DVERTEX;
struct Fog_Struct;
struct GENERATOR_ARRAY_DEF_s;
struct GS_OBJECT_STRUCT;
struct G_Flags2_tag;
struct G_OBJECT_STRUCT;
struct GsIMAGE_s;
struct Helpbar_Pos_Info;
struct HitFX;
struct HitFXArrayHead;
struct HitFXMember;
struct INITIALIZED_INFO_STRUCT;
struct MEChunkDummyData;
struct MEChunkHavokRBC;
struct MEChunkHierarchyDummyData;
struct MEChunkLightVolumeData;
struct MEChunkStringTable;
struct MEPosVertex;
struct MESplinePnt;
struct MODEL_HIERARCHY_STRUCT;
struct MODEL_LOAD_INFO;
struct MODEL_SECTION_STRUCT;
struct MODEL_STRUCT;
struct MODEL_TEXTURES_STRUCT;
struct MODEL_TWEEN_STRUCT;
struct OBJECT_ANIMATION_INFO_STRUCT;
struct OMNI_LIGHT_STRUCT;
struct PANEL_INFO;
struct PARTICLECOMMAND_s;
struct PARTICLE_ARRAY_DEF_s;
struct PARTICLE_DEF_s;
struct PHYSICS_MODEL;
struct PHYSIC_BITFLGS;
struct PHYSIC_BITS;
struct PHYSIC_GROUP_NODE;
struct PHYSIC_INFO;
struct PNG_CHUNK_IHDR_s;
struct PNG_CHUNK_PLTE_s;
struct PNG_CHUNK_TOP_FIRST_s;
struct PNG_CHUNK_TOP_s;
struct PS2N_s;
struct PSX3d_file_header;
struct PxChunkInfo;
struct PxHavokMesh;
struct PxHavokPlane;
struct PxHavokRigidBodyDef;
struct PxHavokTriangle;
struct PxHavokVertex;
struct SOBJECT_ANIMATION_INFO_STRUCT;
struct SPOTLIGHT_STRUCT;
struct SPRITEINFO_ARRAY_DEF_s;
struct SPRITEINFO_DEF_s;
struct SPRITE_ARRAY_DEF_s;
struct SPRITE_DEF_s;
struct STRUCT_RENDER_OBJECT;
struct STR_INFO;
struct S_MCUtilInfo;
struct S_Option;
struct S_Option_Menu_Pos;
struct S_VersOptionInfo;
struct SemaParam;
struct ShadeTexInfo;
struct SubArenaInfo;
struct TEXT_BUF;
struct TIMCLUT_s;
struct TIMfile_s;
struct TIMflag_s;
struct TIMid_s;
struct TIMimage_s;
struct T_InGameMenuInfo;
struct T_InGame_Menu;
struct T_Menu;
struct ThreadParam;
struct Yong_Camera_Header_tag;
struct _AI_DIFF_MENU;
struct _AI_LEARN;
struct _ARCADE_MATCHES;
struct _ARCADE_MATCH_LIST;
struct _ARENA_PARTICLE_GEN;
struct _ARENA_PARTICLE_INFO;
struct _BAMF;
struct _BISHOP_CHARGE_DISPLAY;
struct _BIS_CHARGE;
struct _BORDER_POSITIONS;
struct _BOSS_MATCH;
struct _BastionFX;
struct _BeastFX;
struct _Bigint;
struct _BishopFX;
struct _BlobFX;
struct _BpsylockeFX;
struct _CHARACTER_FX_FILE;
struct _COMBO_DISPLAY_VALUES;
struct _CONTINUE;
struct _CON_OBJECT;
struct _CameraAnim;
struct _CameraAnimContainer;
struct _CharGSObjectFX;
struct _CharGSObjectFXContainer;
struct _CharLightFX;
struct _CharParticleFX;
struct _CharParticleFXContainer;
struct _CloakLoad;
struct _CyclopsFX;
struct _DANGER_TRANS;
struct _DEATH_REC;
struct _DarkphoenixFX;
struct _EXTRAS;
struct _EXTRAS_FILES;
struct _EXTRAS_INSTANCES;
struct _FE_MENU_MESHES;
struct _FE_MESH_INFO;
struct _FORGE_SUPER_STANCE;
struct _FX_CHARACTER;
struct _ForgeFX;
struct _GAME_CHUNK_CAMERA;
struct _GAME_CHUNK_CONTAINER;
struct _GAME_CHUNK_LIGHT;
struct _GAME_CHUNK_MESH;
struct _GAME_CHUNK_MESH_INSTANCE;
struct _GAME_CHUNK_SPLINE;
struct _GS1;
struct _GS1_DATA;
struct _GambitFX;
struct _GameEvent;
struct _GameEventBitFlgs;
struct _GameEventGameChunk;
struct _GamePhysicBitFlags;
struct _GameTask;
struct _GameTaskBits;
struct _HavokFX;
struct _IGM_PRACTICE_MENU;
struct _IGM_TEXT_HOR_ID;
struct _IGM_TEXT_MENU;
struct _JuggernautFX;
struct _KEY_DISPLAY;
struct _LadydeathFX;
struct _MEBinaryHeader;
struct _MEBinaryHeader_V2;
struct _MEChunkAnimInfo;
struct _MEChunkAssignedVariable;
struct _MEChunkBBox;
struct _MEChunkBoneData;
struct _MEChunkCBox;
struct _MEChunkCameraData;
struct _MEChunkCameraDataExpanded;
struct _MEChunkGroup;
struct _MEChunkInstanceData;
struct _MEChunkLightData;
struct _MEChunkLightDataExpanded;
struct _MEChunkMaterial;
struct _MEChunkPhysiqueData;
struct _MEChunkSkinData;
struct _MEChunkSphere;
struct _MEChunkSpline;
struct _MEChunkStripData;
struct _MEChunkTranFrame;
struct _MEChunkTriMeshData;
struct _MEChunkUserData;
struct _MEChunkVBox;
struct _MEChunkVariable;
struct _MEColor;
struct _MEFileBitFlgs;
struct _MELightFlags;
struct _MELitVertex;
struct _MELitVertex_Short;
struct _MEMaterialFlags;
struct _MESkinnedVertex;
struct _MESkinnedVertex_Short;
struct _MESplinePntBits;
struct _METranFlags;
struct _MEVector;
struct _MEVector_Short;
struct _ME_USERDATA_FOUND;
struct _ME_USERDATA_VAR_TABLE;
struct _MOVE_LIST;
struct _MagnetoFX;
struct _MystiqueFX;
struct _NIG_LEVEL4;
struct _NightcrawlerFX;
struct _OBJPROCINFO;
struct _PANEL_NUMBERS;
struct _PANEL_POSITIONS;
struct _PANEL_SLIDE;
struct _PAUSE_OPTIONS;
struct _PHYSICS_MENU_DEF;
struct _PHYSICS_MODEL_BITFLGS;
struct _PHYSIC_PARTICLE_INFO;
struct _PHYSIC_SOUND_INFO;
struct _PMEVar_AI;
struct _PMEVar_CameraFlags;
struct _PMEVar_CharacterStart;
struct _PMEVar_EventEffects;
struct _PMEVar_EventGroup;
struct _PMEVar_EventObjectFlags;
struct _PMEVar_EventSplineFlags;
struct _PMEVar_EventTriggerFlags;
struct _PMEVar_Lights;
struct _PMEVar_ObjectMat;
struct _PMEVar_ObjectPickup;
struct _PMEVar_Particles;
struct _PMEVar_PhysicParticles;
struct _PMEVar_PhysicSounds;
struct _PMEVar_Physics;
struct _PMEVar_PlatformFlags;
struct _PMEVar_RenderFlags;
struct _PMEVar_SeeThruGroup2;
struct _PMEVar_SeeThruGroup3;
struct _PMEVar_SeeThruGroup4;
struct _PMEVar_SeeThruGroup;
struct _PMEVar_SpawnPoint;
struct _PMEVar_SpawnTrigger;
struct _PMEVar_SplineFlags;
struct _PMEVar_Surface;
struct _PMEVar_SurfaceDust;
struct _PMEVar_Texture;
struct _PMEVar_Visible;
struct _PMEVariables;
struct _PM_RGB;
struct _PRESS_START_TAUNT;
struct _PRES_CHAR_LOOKUP;
struct _PRES_MODEL_LOOKUP;
struct _PROFHDR;
struct _PROFSAMPLE;
struct _PhoenixFX;
struct _PsylockeFX;
struct _PyroFX;
struct _RogueFX;
struct _SCREEN_FLASH;
struct _SCS_CHAR_INFO;
struct _SCS_MAP_INFO;
struct _SCS_PART_INFO;
struct _SCS_STORY_CHAR_SELECT;
struct _SL_SPRITE;
struct _SPRITE_FLASH;
struct _SS_TIMER_POS;
struct _STORY_CONTINUE;
struct _STUNS;
struct _ST_RAND_OPPONENT;
struct _SUPER_NUMER;
struct _SURVIVAL_RANDOM_ARENA;
struct _SURVIVAL_RANDOM_OPP;
struct _SV_GAME_OVER;
struct _SabretoothFX;
struct _ScreenTransInfo;
struct _Sentinel_aFX;
struct _Sentinel_bFX;
struct _SharedFX;
struct _SplineBits;
struct _SplineController;
struct _StormFX;
struct _StoryFMVData;
struct _StoryMapData;
struct _StoryMatchData;
struct _StoryProgData;
struct _SubObjAnimInfo;
struct _SubObjCtrlInMenu;
struct _SubObjCtrlInfo;
struct _SubObjInitInfo;
struct _TGAFile;
struct _TR_Trail;
struct _TR_Trail_Data;
struct _TR_Verts;
struct _ToadFX;
struct _UnLockDlg;
struct _VarList_CameraFlags;
struct _VarList_CharStart;
struct _VarList_Dummy;
struct _VarList_EventEffects;
struct _VarList_EventGroup;
struct _VarList_EventObjectFlags;
struct _VarList_EventSplineFlags;
struct _VarList_EventTriggerFlags;
struct _VarList_ObjectMat;
struct _VarList_Particles;
struct _VarList_PhysicParticles;
struct _VarList_PhysicSounds;
struct _VarList_Physics;
struct _VarList_PickUpFlags;
struct _VarList_PlatformFlags;
struct _VarList_RenderFlags;
struct _VarList_SeeThruGroup;
struct _VarList_SpawnPoint;
struct _VarList_SpawnTrigger;
struct _VarList_SplineFlags;
struct _VarList_SurfaceDust;
struct _VarList_Texture;
struct _VarList_Visible;
struct _WORD_SLIDE;
struct _WS_MOVE;
struct _WS_START_DEF;
struct _WolverineFX;
struct __exception;
struct __sFILE;
struct __sbuf;
struct _atexit;
struct _deflector;
struct _devDir;
struct _gBackground_Sections;
struct _gBurrEffect;
struct _gStream;
struct _glue;
struct _reent;
struct _sceDmaTag;
struct _sceGifPackAd;
struct _sceGifPackFog;
struct _sceGifPackNop;
struct _sceGifPackRgbaq;
struct _sceGifPackSt;
struct _sceGifPackUv;
struct _sceGifPackXyz;
struct _sceGifPackXyzf;
struct _sif_client_data;
struct _sif_queue_data;
struct _sif_receive_data;
struct _sif_rpc_data;
struct _sif_serve_data;
struct _types_fd_set;
struct ai_combo_struct;
struct anim_info_struct;
struct anim_struct;
struct animcommand_s;
struct beamdesc_s;
struct button_node_struct;
struct character_base_tag;
struct cparticle_s;
struct effectdesc_s;
struct event_tag;
struct hide_type;
struct jump_info_tag;
struct keyoffset_s;
struct mallinfo;
struct meshaniminfo_s;
struct meshanimkey_s;
struct mesheader_s;
struct meshinstance_s;
struct meshvertex_s;
struct my_AI_Container;
struct my_AI_Difficulty;
struct my_AI_Record;
struct my_Cloth_Hair;
struct my_Event_Container;
struct my_Filter_Container;
struct my_Prev_Sequence_Container;
struct my_Sequence_Container;
struct my_Sequence_Track_Container;
struct my_Set_Sequence;
struct my_Set_Sequence_Nodes;
struct param_player_info_tag;
struct param_tag;
struct particle_globals_s;
struct particledesc_s;
struct particleflag_s;
struct reaction_tag;
struct sAudioSetting;
struct sCtrlConfig;
struct sGameOption;
struct sPadInputDlg;
struct sXYZWf;
struct sXYZf;
struct s_MenuObjInfo;
struct s_time;
struct sce_dirent;
struct sce_stat;
struct smallvertex_s;
struct sphere_tag;
struct spriteinfo_s;
struct stCharInfo;
struct structDirEntry;
struct structMC_Message;
struct structPXRect;
struct struct_G_Flag;
struct struct_light;
struct struct_natural;
struct tBlockSoundInfo;
struct tagBMPFILE;
struct tagCARRIER_WIND;
struct tagCHARACTER_PANEL_INFO;
struct tagCOMBO_COUNTER;
struct tagCOMBO_RATING;
struct tagCOUNTER_METER_INFO;
struct tagENERGY_METER_ANIM;
struct tagENERGY_METER_INFO;
struct tagGENERAL_PANEL_INFO;
struct tagNAME_INFO;
struct tagPANEL_POS;
struct tagPIC_INFO;
struct tagPLAYER_PANEL_INFO;
struct tagPLAYER_PANEL_POS;
struct tagPRACTICE_INFO;
struct tagROUNDS_INFO;
struct tagROUND_END_INFO;
struct tagSUPER_BAR_ANIM;
struct tagSUPER_METER_INFO;
struct tagTIMER_INFO;
struct tagXMETER_ANIM;
struct tagX_METER_INFO;
struct tag_load_info;
struct tag_sprite_info;
struct texturecontainer_s;
struct tm;
struct type_info;    // defined nowhere in the records
struct valuepair_s;
struct zoom_struct;
template <typename T> class PxRect;
template <typename T> class PxRectWH;
union _FX_CHARACTER_SPECIFIC;
union __dmath;

enum ANIM_ENUM {
    GAME_ANIMS_START = 0,
    GAME_ANIMS_START_RESET = -1,
    SHARED_ANIM_START = 0,
    SHARED_ANIM_START_RESET = -1,
    SHARED_A00_BAS_ANIM = 0,
    SHARED_A00_BEA_ANIM = 1,
    SHARED_A00_BIS_ANIM = 2,
    SHARED_A00_BLO_ANIM = 3,
    SHARED_A00_CYC_ANIM = 4,
    SHARED_A00_FOR_ANIM = 5,
    SHARED_A00_GAM_ANIM = 6,
    SHARED_A00_HAV_ANIM = 7,
    SHARED_A00_JUG_ANIM = 8,
    SHARED_A00_LAD_ANIM = 9,
    SHARED_A00_MAG_ANIM = 10,
    SHARED_A00_MYS_ANIM = 11,
    SHARED_A00_NIG_ANIM = 12,
    SHARED_A00_PHO_ANIM = 13,
    SHARED_A00_PSA_ANIM = 14,
    SHARED_A00_PSB_ANIM = 15,
    SHARED_A00_PYR_ANIM = 16,
    SHARED_A00_ROG_ANIM = 17,
    SHARED_A00_SAB_ANIM = 18,
    SHARED_A00_SEA_ANIM = 19,
    SHARED_A00_SEB_ANIM = 20,
    SHARED_A00_STO_ANIM = 21,
    SHARED_A00_TOA_ANIM = 22,
    SHARED_A00_WOL_ANIM = 23,
    SHARED_A01_HAND_ANIM = 24,    // guess
    SHARED_A02_FACE_ANIM = 25,    // guess
    SHARED_A__STRT_ANIM = 26,    // guess
    SHARED_SA00_END_ANIM = 29,
    SHARED_SA01_END_ANIM = 30,
    SHARED_SA02_END_ANIM = 31,
    SHARED_SA03_END_ANIM = 32,
    SHARED_SA10_LOS_ANIM = 33,
    SHARED_SA11_LOS_ANIM = 34,
    SHARED_SA20_THW_ANIM = 38,
    SHARED_SA30_REC_ANIM = 40,
    SHARED_SA40_WAL_ANIM = 41,
    SHARED_SA41_WAL_ANIM = 42,
    SHARED_SA50_DZY_ANIM = 43,
    SHARED_SA60_BAS_ANIM = 44,
    SHARED_SA60_RLL_ANIM = 45,
    SHARED_SA70_RLR_ANIM = 46,
    SHARED_SA80_EOR_ANIM = 47,
    SHARED_SA90_AIR_ANIM = 48,
    SHARED_SAA0_SLD_ANIM = 49,
    SHARED_SAB0_LIE_ANIM = 50,
    SHARED_SB00_BNC_ANIM = 51,
    SHARED_SB10_BNC_ANIM = 52,
    SHARED_SB20_BNC_ANIM = 53,
    SHARED_SB21_BNC_ANIM = 54,
    SHARED_SB30_BNC_ANIM = 55,
    SHARED_SB40_GUP_ANIM = 57,
    SHARED_SB50_GUP_ANIM = 58,
    SHARED_SB51_GUP_ANIM = 59,
    SHARED_SB60_GUP_ANIM = 60,
    SHARED_SB61_GUP_ANIM = 61,
    SHARED_SC00_FLT_ANIM = 62,
    SHARED_SC10_FLT_ANIM = 63,
    SHARED_SC20_FLT_ANIM = 65,
    SHARED_SC30_FLT_ANIM = 66,
    SHARED_SC42_FLT_ANIM = 67,
    SHARED_SC50_FLT_ANIM = 68,
    SHARED_SC52_FLT_ANIM = 69,
    SHARED_SC54_FLT_ANIM = 70,
    SHARED_SC56_FLT_ANIM = 71,
    SHARED_SC62_FLT_ANIM = 72,
    SHARED_SD00_FKN_ANIM = 73,
    SHARED_SD10_FKN_ANIM = 74,
    SHARED_SD30_FKN_ANIM = 75,
    SHARED_SD31_FKN_ANIM = 76,
    SHARED_SD32_FKN_ANIM = 77,
    SHARED_SD33_FKN_ANIM = 78,
    SHARED_SD50_FKN_ANIM = 79,
    SHARED_SE10_FBS_ANIM = 80,
    SHARED_SF00_FML_ANIM = 81,
    SHARED_SF10_FML_ANIM = 82,
    SHARED_SG00_SST_ANIM = 83,
    SHARED_SG01_SST_ANIM = 84,
    SHARED_SG02_SST_ANIM = 85,
    SHARED_SG03_SST_ANIM = 86,
    SHARED_SG10_SST_ANIM = 87,
    SHARED_SG11_SST_ANIM = 88,
    SHARED_SG20_SST_ANIM = 89,
    SHARED_SG30_SST_ANIM = 90,
    SHARED_SG31_SST_ANIM = 91,
    SHARED_SG32_SST_ANIM = 92,
    SHARED_SG33_SST_ANIM = 93,
    SHARED_SG40_SST_ANIM = 94,
    SHARED_SG41_SST_ANIM = 95,
    SHARED_SG42_SST_ANIM = 96,
    SHARED_SG50_SST_ANIM = 97,
    SHARED_SG51_SST_ANIM = 98,    // guess
    SHARED_SG52_SST_ANIM = 99,    // guess
    SHARED_SG53_SST_ANIM = 100,    // guess
    SHARED_SG60_SST_ANIM = 102,
    SHARED_SG61_SST_ANIM = 103,
    SHARED_SH00_SKN_ANIM = 104,    // guess
    SHARED_SH01_SKN_ANIM = 105,    // guess
    SHARED_SH10_SKN_ANIM = 106,    // guess
    SHARED_SH11_SKN_ANIM = 107,    // guess
    SHARED_SH20_SKN_ANIM = 108,    // guess
    SHARED_SH21_SKN_ANIM = 109,    // guess
    SHARED_SH22_SKN_ANIM = 110,    // guess
    SHARED_SH23_SKN_ANIM = 111,    // guess
    SHARED_SI00_SBC_ANIM = 112,    // guess
    SHARED_SI01_SBC_ANIM = 113,    // guess
    SHARED_SI10_STP_ANIM = 115,
    SHARED_SI11_STP_ANIM = 116,
    SHARED_SJ00_NEW_ANIM = 117,    // guess
    SHARED_SJ10_NEW_ANIM = 118,    // guess
    SHARED_SJ20_NEW_ANIM = 119,    // guess
    SHARED_SJ30_NEW_ANIM = 120,    // guess
    SHARED_SJ40_NEW_ANIM = 122,
    SHARED_SJ41_NEW_ANIM = 123,
    SHARED_SJ42_NEW_ANIM = 124,
    SHARED_SJ43_NEW_ANIM = 125,
    SHARED_SJ50_NEW_ANIM = 126,
    SHARED_SJ60_NEW_ANIM = 127,
    SHARED_SJ70_NEW_ANIM = 128,
    SHARED_SK00_NEW_ANIM = 129,    // guess
    SHARED_SK10_NEW_ANIM = 130,    // guess
    SHARED_SL00_CNT_ANIM = 132,
    SHARED_SL01_CNT_ANIM = 133,
    SHARED_SL10_CNT_ANIM = 134,
    SHARED_SL11_CNT_ANIM = 135,
    SHARED_SL20_CNT_ANIM = 136,
    SHARED_SL21_CNT_ANIM = 137,
    SHARED_SL30_CNT_ANIM = 138,
    SHARED_SL31_CNT_ANIM = 139,
    SHARED_SL40_CNT_ANIM = 140,
    SHARED_SL41_CNT_ANIM = 141,
    SHARED_SL50_CNT_ANIM = 142,
    SHARED_SL51_CNT_ANIM = 143,
    SHARED_SL60_CNT_ANIM = 144,
    SHARED_SL61_CNT_ANIM = 145,
    SHARED_SL70_CNT_ANIM = 146,
    SHARED_SL71_CNT_ANIM = 147,
    SHARED_SL80_CNT_ANIM = 148,
    SHARED_SL81_CNT_ANIM = 149,
    SHARED_SL90_CNT_ANIM = 150,
    SHARED_SL91_CNT_ANIM = 151,
    SHARED_SLA0_CNT_ANIM = 152,
    SHARED_SLA1_CNT_ANIM = 153,
    SHARED_SLB0_CNT_ANIM = 154,
    SHARED_SLB1_CNT_ANIM = 155,
    SHARED_SLC0_CNT_ANIM = 156,
    SHARED_SLC1_CNT_ANIM = 157,
    SHARED_SLD0_CNT_ANIM = 158,
    SHARED_SLD1_CNT_ANIM = 159,    // guess
    SHARED_SLE0_CNT_ANIM = 160,    // guess
    SHARED_SLE1_CNT_ANIM = 161,    // guess
    SHARED_SM00_SEQ_ANIM = 162,    // guess
    SHARED_SM01_SEQ_ANIM = 162,    // guess
    SHARED_SM10_SEQ_ANIM = 162,    // guess
    SHARED_SM11_SEQ_ANIM = 162,    // guess
    SHARED_SM30_SEQ_ANIM = 162,    // guess
    SHARED_SM31_SEQ_ANIM = 162,    // guess
    SHARED_SM40_SEQ_ANIM = 162,    // guess
    SHARED_SM41_SEQ_ANIM = 162,    // guess
    SHARED_SM50_SEQ_ANIM = 162,    // guess
    SHARED_SM51_SEQ_ANIM = 162,    // guess
    SHARED_SM60_SEQ_ANIM = 162,    // guess
    SHARED_SM61_SEQ_ANIM = 162,    // guess
    SHARED_SM70_SEQ_ANIM = 162,    // guess
    SHARED_SM71_SEQ_ANIM = 162,    // guess
    SHARED_SM80_SEQ_ANIM = 162,    // guess
    SHARED_SM81_SEQ_ANIM = 162,    // guess
    SHARED_SMA0_SEQ_ANIM = 162,    // guess
    SHARED_SMA1_SEQ_ANIM = 162,    // guess
    SHARED_SMB0_SEQ_ANIM = 162,    // guess
    SHARED_SMB1_SEQ_ANIM = 162,    // guess
    SHARED_SN00_WAL_ANIM = 163,
    SHARED_SN10_WAL_ANIM = 164,
    SHARED_SN11_WAL_ANIM = 165,
    SHARED_SN20_WAL_ANIM = 166,
    SHARED_ZOLD_001_ANIM = 167,
    SHARED_ZOLD_002_ANIM = 168,
    SHARED_ZOLD_003_ANIM = 169,
    SHARED_ZOLD_004_ANIM = 170,
    SHARED_ZOLD_005_ANIM = 171,
    SHARED_ZOLD_006_ANIM = 172,
    SHARED_ZOLD_007_ANIM = 173,
    SHARED_ZOLD_008_ANIM = 174,
    SHARED_ZOLD_009_ANIM = 175,
    SHARED_ANIM_END = 176,
    SHARED_ANIM_END_RESET = 175,
    CYCLOPS_ANIM_START = 176,
    CYCLOPS_ANIM_START_RESET = 175,
    CYCLOPS_A00_FACE_ANIM = 176,
    CYCLOPS_A00_HAND_ANIM = 177,
    CYCLOPS_A00_STND_ANIM = 178,
    CYCLOPS_A01_STND_ANIM = 179,
    CYCLOPS_A02_STND_ANIM = 180,
    CYCLOPS_A03_STND_ANIM = 181,
    CYCLOPS_A10_CRCH_ANIM = 182,
    CYCLOPS_A20_WALK_ANIM = 183,    // guess
    CYCLOPS_A21_WALK_ANIM = 184,    // guess
    CYCLOPS_A22_WALK_ANIM = 185,    // guess
    CYCLOPS_A23_WALK_ANIM = 186,    // guess
    CYCLOPS_A24_WALK_ANIM = 187,    // guess
    CYCLOPS_A25_WALK_ANIM = 188,    // guess
    CYCLOPS_A26_WALK_ANIM = 189,    // guess
    CYCLOPS_A27_WALK_ANIM = 190,    // guess
    CYCLOPS_A30_WLKB_ANIM = 191,    // guess
    CYCLOPS_A40_DSHF_ANIM = 192,    // guess
    CYCLOPS_A50_DSHB_ANIM = 193,    // guess
    CYCLOPS_A60_STPR_ANIM = 194,    // guess
    CYCLOPS_A70_STPL_ANIM = 194,    // guess
    CYCLOPS_A80_SRUN_ANIM = 195,
    CYCLOPS_AG0_CRDF_ANIM = 195,    // guess
    CYCLOPS_AH0_CRDB_ANIM = 195,    // guess
    CYCLOPS_B00_SRCF_ANIM = 196,
    CYCLOPS_B10_SRCF_ANIM = 197,
    CYCLOPS_B20_SRCF_ANIM = 198,
    CYCLOPS_B30_SRCF_ANIM = 199,
    CYCLOPS_B40_SRCB_ANIM = 200,
    CYCLOPS_B50_SRCL_ANIM = 201,
    CYCLOPS_B60_SRCL_ANIM = 202,
    CYCLOPS_B70_SRCL_ANIM = 203,
    CYCLOPS_B80_SRCR_ANIM = 204,
    CYCLOPS_C00_CRCF_ANIM = 205,
    CYCLOPS_C10_CRCF_ANIM = 206,
    CYCLOPS_C20_CRCL_ANIM = 207,
    CYCLOPS_C30_CRCL_ANIM = 208,
    CYCLOPS_D00_SBLK_ANIM = 209,
    CYCLOPS_D10_SBLK_ANIM = 210,
    CYCLOPS_D20_ABLK_ANIM = 211,
    CYCLOPS_E00_CBLK_ANIM = 212,
    CYCLOPS_F00_JMPU_ANIM = 213,
    CYCLOPS_F10_JMPF_ANIM = 214,
    CYCLOPS_F20_JMPB_ANIM = 215,
    CYCLOPS_F30_JMPL_ANIM = 216,
    CYCLOPS_G00_A0_S_ANIM = 217,    // guess
    CYCLOPS_G01_A0_S_ANIM = 218,    // guess
    CYCLOPS_G02_A0_S_ANIM = 219,    // guess
    CYCLOPS_G02_A1_S_ANIM = 220,    // guess
    CYCLOPS_G02_A2_S_ANIM = 221,    // guess
    CYCLOPS_G02_A3_S_ANIM = 222,    // guess
    CYCLOPS_G02_A4_S_ANIM = 223,    // guess
    CYCLOPS_G02_A5_S_ANIM = 224,    // guess
    CYCLOPS_G02_A6_S_ANIM = 225,    // guess
    CYCLOPS_G10_A0_S_ANIM = 226,    // guess
    CYCLOPS_G10_A1_S_ANIM = 227,    // guess
    CYCLOPS_G10_A2_S_ANIM = 228,    // guess
    CYCLOPS_G11_A0_S_ANIM = 229,    // guess
    CYCLOPS_G11_A1_S_ANIM = 230,    // guess
    CYCLOPS_G12_A0_S_ANIM = 231,    // guess
    CYCLOPS_G13_A0_S_ANIM = 232,    // guess
    CYCLOPS_G20_A0_S_ANIM = 233,    // guess
    CYCLOPS_G21_A0_S_ANIM = 234,    // guess
    CYCLOPS_G21_A1_S_ANIM = 235,    // guess
    CYCLOPS_G21_A2_S_ANIM = 236,    // guess
    CYCLOPS_G21_A3_S_ANIM = 237,    // guess
    CYCLOPS_G21_A4_S_ANIM = 238,    // guess
    CYCLOPS_G21_A5_S_ANIM = 239,    // guess
    CYCLOPS_G30_A0_S_ANIM = 240,    // guess
    CYCLOPS_G30_A1_S_ANIM = 241,    // guess
    CYCLOPS_G31_A0_S_ANIM = 242,    // guess
    CYCLOPS_G31_A1_S_ANIM = 243,    // guess
    CYCLOPS_G33_A0_S_ANIM = 244,    // guess
    CYCLOPS_G34_A0_S_ANIM = 245,    // guess
    CYCLOPS_G35_A0_S_ANIM = 246,    // guess
    CYCLOPS_H00_A0_C_ANIM = 247,    // guess
    CYCLOPS_H00_A1_C_ANIM = 248,    // guess
    CYCLOPS_H10_A0_C_ANIM = 249,    // guess
    CYCLOPS_H11_A0_C_ANIM = 250,    // guess
    CYCLOPS_H20_A0_C_ANIM = 251,    // guess
    CYCLOPS_H21_A0_C_ANIM = 252,    // guess
    CYCLOPS_H30_A0_C_ANIM = 253,    // guess
    CYCLOPS_H40_A0_C_ANIM = 254,    // guess
    CYCLOPS_H41_A0_C_ANIM = 255,    // guess
    CYCLOPS_H41_A1_S_ANIM = 256,    // guess
    CYCLOPS_H41_A2_S_ANIM = 257,    // guess
    CYCLOPS_H41_A3_S_ANIM = 258,    // guess
    CYCLOPS_I00_A0_J_ANIM = 259,    // guess
    CYCLOPS_I00_A1_J_ANIM = 260,    // guess
    CYCLOPS_I10_A0_J_ANIM = 261,    // guess
    CYCLOPS_I11_A0_J_ANIM = 261,    // guess
    CYCLOPS_I20_A0_J_ANIM = 261,    // guess
    CYCLOPS_I20_A1_J_ANIM = 261,    // guess
    CYCLOPS_I30_A0_J_ANIM = 261,    // guess
    CYCLOPS_J00_GRND_ANIM = 261,    // guess
    CYCLOPS_J10_GRND_ANIM = 262,
    CYCLOPS_K00_MISC_ANIM = 263,    // guess
    CYCLOPS_K01_MISC_ANIM = 264,    // guess
    CYCLOPS_K02_MISC_ANIM = 265,    // guess
    CYCLOPS_K10_MISC_ANIM = 266,    // guess
    CYCLOPS_K20_MISC_ANIM = 267,    // guess
    CYCLOPS_K30_MISC_ANIM = 268,    // guess
    CYCLOPS_K31_MISC_ANIM = 269,    // guess
    CYCLOPS_K40_MISC_ANIM = 270,    // guess
    CYCLOPS_K41_MISC_ANIM = 271,    // guess
    CYCLOPS_K50_MISC_ANIM = 272,    // guess
    CYCLOPS_L00_SPCL_ANIM = 273,    // guess
    CYCLOPS_L01_SPCL_ANIM = 274,    // guess
    CYCLOPS_L10_SPCL_ANIM = 275,    // guess
    CYCLOPS_L20_SPCL_ANIM = 276,    // guess
    CYCLOPS_L30_SPCL_ANIM = 277,    // guess
    CYCLOPS_L40_SPCL_ANIM = 278,    // guess
    CYCLOPS_L50_SPCL_ANIM = 279,    // guess
    CYCLOPS_L60_SPCL_ANIM = 280,    // guess
    CYCLOPS_L70_SPCL_ANIM = 280,    // guess
    CYCLOPS_M00_SUPR_ANIM = 280,    // guess
    CYCLOPS_M01_SUPR_ANIM = 280,    // guess
    CYCLOPS_M02_SUPR_ANIM = 280,    // guess
    CYCLOPS_M10_SUPR_ANIM = 281,
    CYCLOPS_M11_SUPR_ANIM = 282,    // guess
    CYCLOPS_M12_SUPR_ANIM = 283,    // guess
    CYCLOPS_M13_SUPR_ANIM = 284,    // guess
    CYCLOPS_M20_SUPR_ANIM = 285,    // guess
    CYCLOPS_M30_SUPR_ANIM = 286,    // guess
    CYCLOPS_N00_ASPC_ANIM = 287,    // guess
    CYCLOPS_N10_ASPC_ANIM = 288,    // guess
    CYCLOPS_O00_ASUP_ANIM = 289,    // guess
    CYCLOPS_P00_CNTR_ANIM = 289,    // guess
    CYCLOPS_P01_CNTR_ANIM = 290,
    CYCLOPS_P02_CNTR_ANIM = 291,
    CYCLOPS_P10_ACNT_ANIM = 292,
    CYCLOPS_P11_ACNT_ANIM = 293,
    CYCLOPS_P20_CNTR_ANIM = 294,
    CYCLOPS_P30_CNTR_ANIM = 295,
    CYCLOPS_P40_CNTR_ANIM = 296,
    CYCLOPS_Q00_TANT_ANIM = 297,
    CYCLOPS_Q10_TANT_ANIM = 298,
    CYCLOPS_R00_THRW_ANIM = 299,
    CYCLOPS_R01_ATHW_ANIM = 300,
    CYCLOPS_R10_THRW_ANIM = 301,    // guess
    CYCLOPS_R11_THRW_ANIM = 302,    // guess
    CYCLOPS_R20_THRW_ANIM = 303,    // guess
    CYCLOPS_R21_THRW_ANIM = 304,    // guess
    CYCLOPS_R30_ATHW_ANIM = 305,    // guess
    CYCLOPS_R31_ATHW_ANIM = 306,    // guess
    CYCLOPS_R40_THRW_ANIM = 307,    // guess
    CYCLOPS_R41_THRW_ANIM = 308,    // guess
    CYCLOPS_S00_INTR_ANIM = 308,    // guess
    CYCLOPS_S01_INTR_ANIM = 308,    // guess
    CYCLOPS_T00_NTRO_ANIM = 309,
    CYCLOPS_FX_ANIM_START = 311,
    CYCLOPS_FX_ANIM_START_RESET = 310,
    CYCLOPS_ANIM_END = 311,
    CYCLOPS_ANIM_END_RESET = 309,
    WOLVERI_ANIM_START = 311,
    WOLVERI_ANIM_START_RESET = 310,
    WOLVERI_A00_STND_ANIM = 311,
    WOLVERI_A10_CRCH_ANIM = 312,
    WOLVERI_A20_WALK_ANIM = 313,
    WOLVERI_A21_WALK_ANIM = 314,
    WOLVERI_A22_WALK_ANIM = 315,
    WOLVERI_A23_WALK_ANIM = 316,
    WOLVERI_A24_WALK_ANIM = 317,
    WOLVERI_A25_WALK_ANIM = 318,
    WOLVERI_A26_WALK_ANIM = 319,
    WOLVERI_A27_WALK_ANIM = 320,
    WOLVERI_A40_DSHF_ANIM = 321,
    WOLVERI_A50_DSHB_ANIM = 322,
    WOLVERI_A60_STPR_ANIM = 323,
    WOLVERI_A70_STPL_ANIM = 324,
    WOLVERI_A80_SRUN_ANIM = 325,
    WOLVERI_B00_SRCF_ANIM = 326,
    WOLVERI_B10_SRCF_ANIM = 327,
    WOLVERI_B20_SRCF_ANIM = 328,
    WOLVERI_B30_SRCF_ANIM = 329,
    WOLVERI_B40_SRCB_ANIM = 330,
    WOLVERI_B50_SRCL_ANIM = 331,
    WOLVERI_B60_SRCL_ANIM = 332,
    WOLVERI_B70_SRCL_ANIM = 333,
    WOLVERI_B80_SRCR_ANIM = 334,
    WOLVERI_C00_CRCF_ANIM = 335,
    WOLVERI_C10_CRCF_ANIM = 336,
    WOLVERI_C20_CRCL_ANIM = 337,
    WOLVERI_C30_CRCL_ANIM = 338,
    WOLVERI_D00_SBLK_ANIM = 339,
    WOLVERI_D10_SBLK_ANIM = 340,
    WOLVERI_D20_ABLK_ANIM = 341,
    WOLVERI_E00_CBLK_ANIM = 342,
    WOLVERI_F00_JMPU_ANIM = 343,
    WOLVERI_F10_JMPF_ANIM = 344,
    WOLVERI_F20_JMPB_ANIM = 345,
    WOLVERI_F30_JMPL_ANIM = 346,
    WOLVERI_G00_A0_S_ANIM = 347,    // guess
    WOLVERI_G01_A0_S_ANIM = 348,    // guess
    WOLVERI_G01_A1_S_ANIM = 349,    // guess
    WOLVERI_G01_A2_S_ANIM = 350,    // guess
    WOLVERI_G10_A0_S_ANIM = 351,    // guess
    WOLVERI_G10_A1_S_ANIM = 352,    // guess
    WOLVERI_G11_A0_S_ANIM = 353,    // guess
    WOLVERI_G11_A1_S_ANIM = 354,    // guess
    WOLVERI_G11_A2_S_ANIM = 355,    // guess
    WOLVERI_G11_A3_S_ANIM = 356,    // guess
    WOLVERI_G11_A4_S_ANIM = 357,    // guess
    WOLVERI_G11_A5_S_ANIM = 358,    // guess
    WOLVERI_G11_A6_S_ANIM = 359,    // guess
    WOLVERI_G12_A0_S_ANIM = 360,    // guess
    WOLVERI_G13_A0_S_ANIM = 361,    // guess
    WOLVERI_G14_A0_S_ANIM = 362,    // guess
    WOLVERI_G15_A0_S_ANIM = 363,    // guess
    WOLVERI_G16_A0_S_ANIM = 364,    // guess
    WOLVERI_G20_A0_S_ANIM = 365,    // guess
    WOLVERI_G21_A0_S_ANIM = 366,    // guess
    WOLVERI_G21_A1_S_ANIM = 367,    // guess
    WOLVERI_G21_A2_S_ANIM = 368,    // guess
    WOLVERI_G21_A3_S_ANIM = 369,    // guess
    WOLVERI_G21_A4_S_ANIM = 370,    // guess
    WOLVERI_G21_A5_S_ANIM = 371,    // guess
    WOLVERI_G22_A0_S_ANIM = 372,    // guess
    WOLVERI_G23_A0_S_ANIM = 373,    // guess
    WOLVERI_G24_A0_S_ANIM = 374,    // guess
    WOLVERI_G30_A0_S_ANIM = 375,    // guess
    WOLVERI_G30_A1_S_ANIM = 376,    // guess
    WOLVERI_G30_A2_S_ANIM = 377,    // guess
    WOLVERI_G31_A0_S_ANIM = 378,    // guess
    WOLVERI_H00_A1_C_ANIM = 379,    // guess
    WOLVERI_H10_A0_C_ANIM = 380,    // guess
    WOLVERI_H10_A1_C_ANIM = 381,    // guess
    WOLVERI_H30_A0_C_ANIM = 382,    // guess
    WOLVERI_H30_A1_C_ANIM = 383,    // guess
    WOLVERI_I00_A2_J_ANIM = 384,    // guess
    WOLVERI_I10_A0_J_ANIM = 385,    // guess
    WOLVERI_I11_A0_J_ANIM = 386,    // guess
    WOLVERI_I20_A2_J_ANIM = 387,    // guess
    WOLVERI_I30_A0_J_ANIM = 388,    // guess
    WOLVERI_I31_A0_J_ANIM = 389,    // guess
    WOLVERI_I42_A0_J_ANIM = 390,    // guess
    WOLVERI_I44_A0_J_ANIM = 390,    // guess
    WOLVERI_J00_GRND_ANIM = 391,
    WOLVERI_K00_MISC_ANIM = 392,    // guess
    WOLVERI_K22_MISC_ANIM = 393,    // guess
    WOLVERI_L00_SPCL_ANIM = 394,    // guess
    WOLVERI_L10_SPCL_ANIM = 395,    // guess
    WOLVERI_L21_SPCL_ANIM = 396,    // guess
    WOLVERI_L31_SPCL_ANIM = 397,    // guess
    WOLVERI_L51_SPCL_ANIM = 398,    // guess
    WOLVERI_L60_SPCL_ANIM = 399,    // guess
    WOLVERI_L70_SPCL_ANIM = 400,    // guess
    WOLVERI_L80_SPCL_ANIM = 401,    // guess
    WOLVERI_L81_SPCL_ANIM = 402,    // guess
    WOLVERI_M00_SUPR_ANIM = 403,    // guess
    WOLVERI_M10_SUPR_ANIM = 410,
    WOLVERI_M11_SUPR_ANIM = 411,
    WOLVERI_M12_SUPR_ANIM = 412,
    WOLVERI_M20_SUPR_ANIM = 413,
    WOLVERI_M30_SUPR_ANIM = 414,
    WOLVERI_M31_SUPR_ANIM = 415,
    WOLVERI_M32_SUPR_ANIM = 416,
    WOLVERI_N00_ASPC_ANIM = 417,
    WOLVERI_O00_ASUP_ANIM = 418,
    WOLVERI_P00_CNTR_ANIM = 419,
    WOLVERI_P01_CNTR_ANIM = 420,
    WOLVERI_P02_CNTR_ANIM = 421,
    WOLVERI_P10_ACNT_ANIM = 422,
    WOLVERI_P11_ACNT_ANIM = 423,
    WOLVERI_P20_CNTR_ANIM = 424,
    WOLVERI_P30_CNTR_ANIM = 425,
    WOLVERI_P40_CNTR_ANIM = 426,
    WOLVERI_Q00_TANT_ANIM = 427,
    WOLVERI_Q10_TANT_ANIM = 428,
    WOLVERI_R00_THRW_ANIM = 429,
    WOLVERI_R01_THRW_ANIM = 430,
    WOLVERI_R10_THRW_ANIM = 431,
    WOLVERI_R11_THRW_ANIM = 432,
    WOLVERI_R20_THRW_ANIM = 433,
    WOLVERI_R21_THRW_ANIM = 434,
    WOLVERI_R30_STHW_ANIM = 435,
    WOLVERI_R31_STHW_ANIM = 436,
    WOLVERI_R40_ATHW_ANIM = 437,
    WOLVERI_R41_ATHW_ANIM = 438,
    WOLVERI_T00_NTRO_ANIM = 439,
    WOLVERI_FX_ANIM_START = 440,
    WOLVERI_FX_ANIM_START_RESET = 439,
    WOLVERI_ANIM_END = 440,
    WOLVERI_ANIM_END_RESET = 439,
    GAMBIT_ANIM_START = 440,
    GAMBIT_ANIM_START_RESET = 439,
    GAMBIT_A00_STND_ANIM = 440,
    GAMBIT_A01_STND_ANIM = 441,
    GAMBIT_A02_STND_ANIM = 442,
    GAMBIT_A10_CRCH_ANIM = 443,
    GAMBIT_A20_WALK_ANIM = 444,
    GAMBIT_A21_WALK_ANIM = 445,
    GAMBIT_A22_WALK_ANIM = 446,
    GAMBIT_A23_WALK_ANIM = 447,
    GAMBIT_A24_WALK_ANIM = 448,
    GAMBIT_A25_WALK_ANIM = 449,
    GAMBIT_A26_WALK_ANIM = 450,
    GAMBIT_A27_WALK_ANIM = 451,
    GAMBIT_A40_DSHF_ANIM = 452,
    GAMBIT_A50_DSHB_ANIM = 453,
    GAMBIT_A60_STPR_ANIM = 454,
    GAMBIT_A70_STPL_ANIM = 455,
    GAMBIT_A80_SRUN_ANIM = 456,
    GAMBIT_AB0_ALST_ANIM = 457,
    GAMBIT_AB1_ALST_ANIM = 458,
    GAMBIT_AB2_ALST_ANIM = 459,
    GAMBIT_AB3_ALST_ANIM = 460,
    GAMBIT_B00_SRCF_ANIM = 461,
    GAMBIT_B10_SRCF_ANIM = 462,
    GAMBIT_B20_SRCF_ANIM = 463,
    GAMBIT_B30_SRCF_ANIM = 464,
    GAMBIT_B40_SRCB_ANIM = 465,
    GAMBIT_B50_SRCL_ANIM = 466,
    GAMBIT_B60_SRCL_ANIM = 467,
    GAMBIT_B70_SRCL_ANIM = 468,
    GAMBIT_B80_SRCR_ANIM = 469,
    GAMBIT_C00_CRCF_ANIM = 470,
    GAMBIT_C10_CRCF_ANIM = 471,
    GAMBIT_C20_CRCL_ANIM = 472,
    GAMBIT_C30_CRCL_ANIM = 473,
    GAMBIT_D00_SBLK_ANIM = 474,
    GAMBIT_D10_SBLK_ANIM = 475,
    GAMBIT_D20_ABLK_ANIM = 476,
    GAMBIT_E00_CBLK_ANIM = 477,
    GAMBIT_F00_JMPU_ANIM = 478,
    GAMBIT_F10_JMPF_ANIM = 479,
    GAMBIT_F20_JMPB_ANIM = 480,
    GAMBIT_F30_JMPL_ANIM = 481,
    GAMBIT_G00_A0_S_ANIM = 482,
    GAMBIT_G00_A1_S_ANIM = 483,
    GAMBIT_G01_A0_S_ANIM = 484,
    GAMBIT_G01_A1_S_ANIM = 485,    // guess
    GAMBIT_G01_A2_S_ANIM = 486,    // guess
    GAMBIT_G01_A3_S_ANIM = 487,    // guess
    GAMBIT_G01_A4_S_ANIM = 488,    // guess
    GAMBIT_G01_A5_S_ANIM = 489,    // guess
    GAMBIT_G01_A6_S_ANIM = 490,    // guess
    GAMBIT_G01_A7_S_ANIM = 491,    // guess
    GAMBIT_G01_A8_S_ANIM = 492,    // guess
    GAMBIT_G10_A0_S_ANIM = 493,    // guess
    GAMBIT_G10_A1_S_ANIM = 494,    // guess
    GAMBIT_G11_A0_S_ANIM = 495,    // guess
    GAMBIT_G11_A1_S_ANIM = 496,    // guess
    GAMBIT_G11_A2_S_ANIM = 497,    // guess
    GAMBIT_G12_A0_S_ANIM = 498,    // guess
    GAMBIT_G20_A0_S_ANIM = 499,    // guess
    GAMBIT_G20_A1_S_ANIM = 500,    // guess
    GAMBIT_G21_A0_S_ANIM = 501,    // guess
    GAMBIT_G21_A1_S_ANIM = 502,    // guess
    GAMBIT_G21_A2_S_ANIM = 503,    // guess
    GAMBIT_G21_A3_S_ANIM = 504,    // guess
    GAMBIT_G21_A4_S_ANIM = 505,    // guess
    GAMBIT_G21_A5_S_ANIM = 506,    // guess
    GAMBIT_G30_A0_S_ANIM = 507,    // guess
    GAMBIT_G30_A1_S_ANIM = 508,    // guess
    GAMBIT_G31_A0_S_ANIM = 509,    // guess
    GAMBIT_G31_A1_S_ANIM = 510,    // guess
    GAMBIT_H00_A0_C_ANIM = 511,    // guess
    GAMBIT_H10_A0_C_ANIM = 512,    // guess
    GAMBIT_H10_A1_C_ANIM = 513,    // guess
    GAMBIT_H20_A0_C_ANIM = 514,    // guess
    GAMBIT_H20_A1_C_ANIM = 515,    // guess
    GAMBIT_H30_A0_C_ANIM = 516,    // guess
    GAMBIT_H40_A0_C_ANIM = 517,    // guess
    GAMBIT_H50_A0_C_ANIM = 518,    // guess
    GAMBIT_I00_A0_J_ANIM = 519,    // guess
    GAMBIT_I00_A1_J_ANIM = 520,    // guess
    GAMBIT_I00_A2_J_ANIM = 521,    // guess
    GAMBIT_I10_A0_J_ANIM = 522,    // guess
    GAMBIT_I10_A1_J_ANIM = 522,    // guess
    GAMBIT_I11_A0_J_ANIM = 522,    // guess
    GAMBIT_I20_A0_J_ANIM = 522,    // guess
    GAMBIT_I30_A0_J_ANIM = 522,    // guess
    GAMBIT_I30_A1_J_ANIM = 522,    // guess
    GAMBIT_J00_GRND_ANIM = 523,
    GAMBIT_K00_MISC_ANIM = 524,    // guess
    GAMBIT_K01_MISC_ANIM = 525,    // guess
    GAMBIT_K02_MISC_ANIM = 526,    // guess
    GAMBIT_K10_MISC_ANIM = 527,    // guess
    GAMBIT_K20_MISC_ANIM = 528,    // guess
    GAMBIT_K30_MISC_ANIM = 529,    // guess
    GAMBIT_K40_MISC_ANIM = 530,    // guess
    GAMBIT_K50_MISC_ANIM = 531,    // guess
    GAMBIT_K60_MISC_ANIM = 532,    // guess
    GAMBIT_K61_MISC_ANIM = 533,    // guess
    GAMBIT_K70_MISC_ANIM = 534,    // guess
    GAMBIT_K71_MISC_ANIM = 535,    // guess
    GAMBIT_K80_MISC_ANIM = 536,    // guess
    GAMBIT_L00_SPCL_ANIM = 537,    // guess
    GAMBIT_L10_SPCL_ANIM = 538,    // guess
    GAMBIT_L20_SPCL_ANIM = 539,    // guess
    GAMBIT_L30_SPCL_ANIM = 540,    // guess
    GAMBIT_L40_SPCL_ANIM = 541,    // guess
    GAMBIT_L50_SPCL_ANIM = 542,    // guess
    GAMBIT_L60_SPCL_ANIM = 542,    // guess
    GAMBIT_L70_SPCL_ANIM = 542,    // guess
    GAMBIT_L80_SPCL_ANIM = 542,    // guess
    GAMBIT_L90_SPCL_ANIM = 542,    // guess
    GAMBIT_M00_SUPR_ANIM = 543,
    GAMBIT_M01_SUPR_ANIM = 544,    // guess
    GAMBIT_M02_SUPR_ANIM = 545,    // guess
    GAMBIT_M10_SUPR_ANIM = 546,    // guess
    GAMBIT_M11_SUPR_ANIM = 547,    // guess
    GAMBIT_M20_SUPR_ANIM = 548,    // guess
    GAMBIT_M30_SUPR_ANIM = 550,
    GAMBIT_N00_ASPC_ANIM = 551,    // guess
    GAMBIT_N10_ASPC_ANIM = 552,    // guess
    GAMBIT_P00_CNTR_ANIM = 553,    // guess
    GAMBIT_P01_CNTR_ANIM = 555,
    GAMBIT_P02_CNTR_ANIM = 556,
    GAMBIT_P10_ACNT_ANIM = 557,
    GAMBIT_P11_ACNT_ANIM = 558,
    GAMBIT_P20_CNTR_ANIM = 559,
    GAMBIT_P30_CNTR_ANIM = 560,
    GAMBIT_P40_CNTR_ANIM = 561,
    GAMBIT_Q00_TANT_ANIM = 562,
    GAMBIT_Q10_TANT_ANIM = 563,
    GAMBIT_R00_THRW_ANIM = 564,
    GAMBIT_R10_THRW_ANIM = 565,    // guess
    GAMBIT_R11_THRW_ANIM = 566,    // guess
    GAMBIT_R20_THRW_ANIM = 567,    // guess
    GAMBIT_R21_THRW_ANIM = 568,    // guess
    GAMBIT_R30_THRW_ANIM = 569,    // guess
    GAMBIT_R31_THRW_ANIM = 570,    // guess
    GAMBIT_T00_NTRO_ANIM = 574,
    GAMBIT_ZZZHANDS_ANIM = 574,    // guess
    GAMBIT_FX_ANIM_START = 575,
    GAMBIT_FX_ANIM_START_RESET = 574,
    GAMBIT_ANIM_END = 575,
    GAMBIT_ANIM_END_RESET = 574,    // guess
    STORM_ANIM_START = 575,
    STORM_ANIM_START_RESET = 574,
    STORM_A00_STND_ANIM = 575,
    STORM_A01_STND_ANIM = 576,
    STORM_A10_CRCH_ANIM = 577,
    STORM_A20_WALK_ANIM = 578,
    STORM_A21_WALK_ANIM = 579,
    STORM_A22_WALK_ANIM = 580,
    STORM_A23_WALK_ANIM = 581,
    STORM_A24_WALK_ANIM = 582,
    STORM_A25_WALK_ANIM = 583,
    STORM_A26_WALK_ANIM = 584,
    STORM_A27_WALK_ANIM = 585,
    STORM_A40_DSHF_ANIM = 586,
    STORM_A50_DSHB_ANIM = 587,
    STORM_A60_STPR_ANIM = 588,
    STORM_A70_STPL_ANIM = 589,
    STORM_A80_SRUN_ANIM = 590,
    STORM_B00_SRCF_ANIM = 591,
    STORM_B10_SRCF_ANIM = 592,
    STORM_B20_SRCF_ANIM = 593,
    STORM_B30_SRCF_ANIM = 594,
    STORM_B40_SRCB_ANIM = 595,
    STORM_B50_SRCL_ANIM = 596,
    STORM_B60_SRCL_ANIM = 597,
    STORM_B70_SRCL_ANIM = 598,
    STORM_B80_SRCR_ANIM = 599,
    STORM_C00_CRCF_ANIM = 600,
    STORM_C10_CRCF_ANIM = 601,
    STORM_C20_CRCL_ANIM = 602,
    STORM_C30_CRCL_ANIM = 603,
    STORM_D00_SBLK_ANIM = 604,
    STORM_D10_SBLK_ANIM = 605,
    STORM_D20_ABLK_ANIM = 606,
    STORM_E00_CBLK_ANIM = 607,
    STORM_F00_JMPU_ANIM = 608,
    STORM_F10_JMPF_ANIM = 609,
    STORM_F20_JMPB_ANIM = 610,
    STORM_F30_JMPL_ANIM = 611,
    STORM_G00_A0_S_ANIM = 612,
    STORM_G01_A0_S_ANIM = 613,
    STORM_G01_A1_S_ANIM = 614,
    STORM_G01_A2_S_ANIM = 615,
    STORM_G01_A3_S_ANIM = 616,
    STORM_G01_A4_S_ANIM = 617,
    STORM_G10_A0_S_ANIM = 618,
    STORM_G10_A1_S_ANIM = 619,
    STORM_G10_A2_S_ANIM = 620,
    STORM_G11_A0_S_ANIM = 621,
    STORM_G11_A1_S_ANIM = 622,
    STORM_G20_A0_S_ANIM = 623,
    STORM_G20_A1_S_ANIM = 624,
    STORM_G20_A2_S_ANIM = 625,
    STORM_G21_A0_S_ANIM = 626,
    STORM_G21_A1_S_ANIM = 627,
    STORM_G21_A2_S_ANIM = 628,
    STORM_G21_A3_S_ANIM = 629,
    STORM_G21_A4_S_ANIM = 630,
    STORM_G21_A5_S_ANIM = 631,
    STORM_G21_A6_S_ANIM = 632,
    STORM_G21_A7_S_ANIM = 633,
    STORM_G30_A0_S_ANIM = 634,
    STORM_G30_A1_S_ANIM = 635,
    STORM_G31_A0_S_ANIM = 636,
    STORM_G31_A1_S_ANIM = 637,
    STORM_G32_A0_S_ANIM = 638,
    STORM_H00_A0_C_ANIM = 639,
    STORM_H10_A0_C_ANIM = 640,
    STORM_H10_A1_C_ANIM = 641,
    STORM_H20_A0_C_ANIM = 642,
    STORM_H20_A1_C_ANIM = 643,
    STORM_H30_A0_C_ANIM = 644,
    STORM_H40_A0_C_ANIM = 645,
    STORM_I00_A0_J_ANIM = 646,
    STORM_I10_A0_J_ANIM = 647,
    STORM_I11_A0_J_ANIM = 648,
    STORM_I20_A0_J_ANIM = 649,
    STORM_I20_A1_J_ANIM = 650,
    STORM_I30_A0_J_ANIM = 651,
    STORM_J00_GRND_ANIM = 652,
    STORM_K00_MISC_ANIM = 653,    // guess
    STORM_K05_MISC_ANIM = 654,    // guess
    STORM_K10_MISC_ANIM = 655,    // guess
    STORM_K11_MISC_ANIM = 656,    // guess
    STORM_K12_MISC_ANIM = 657,    // guess
    STORM_K20_MISC_ANIM = 658,    // guess
    STORM_K30_MISC_ANIM = 659,    // guess
    STORM_K31_MISC_ANIM = 660,    // guess
    STORM_K40_MISC_ANIM = 661,    // guess
    STORM_L00_SPCL_ANIM = 662,    // guess
    STORM_L01_SPCL_ANIM = 663,    // guess
    STORM_L10_SPCL_ANIM = 664,    // guess
    STORM_L20_SPCL_ANIM = 665,    // guess
    STORM_L30_SPCL_ANIM = 666,    // guess
    STORM_L40_SPCL_ANIM = 667,    // guess
    STORM_M00_SUPR_ANIM = 668,    // guess
    STORM_M10_SUPR_ANIM = 669,    // guess
    STORM_M11_SUPR_ANIM = 670,    // guess
    STORM_M12_SUPR_ANIM = 671,    // guess
    STORM_M20_SUPR_ANIM = 672,    // guess
    STORM_M21_SUPR_ANIM = 673,    // guess
    STORM_M22_SUPR_ANIM = 674,    // guess
    STORM_M30_SUPR_ANIM = 675,    // guess
    STORM_M31_SUPR_ANIM = 676,    // guess
    STORM_N00_ASPC_ANIM = 677,    // guess
    STORM_N10_ASPC_ANIM = 678,    // guess
    STORM_N20_ASPC_ANIM = 679,    // guess
    STORM_N30_ASPC_ANIM = 680,    // guess
    STORM_O00_ASUP_ANIM = 680,    // guess
    STORM_O10_ASUP_ANIM = 680,    // guess
    STORM_P00_CNTR_ANIM = 680,    // guess
    STORM_P01_CNTR_ANIM = 681,
    STORM_P02_CNTR_ANIM = 682,
    STORM_P10_ACNT_ANIM = 683,
    STORM_P11_ACNT_ANIM = 684,
    STORM_P20_CNTR_ANIM = 685,
    STORM_P30_CNTR_ANIM = 686,
    STORM_P40_CNTR_ANIM = 687,
    STORM_Q00_TANT_ANIM = 688,
    STORM_Q10_TANT_ANIM = 689,
    STORM_R00_THRW_ANIM = 690,
    STORM_R10_THRW_ANIM = 691,    // guess
    STORM_R11_THRW_ANIM = 692,    // guess
    STORM_R20_THRW_ANIM = 693,    // guess
    STORM_R21_THRW_ANIM = 694,    // guess
    STORM_R30_THRW_ANIM = 695,    // guess
    STORM_R31_THRW_ANIM = 696,    // guess
    STORM_T00_NTRO_ANIM = 702,
    STORM_FX_ANIM_START = 703,
    STORM_FX_ANIM_START_RESET = 702,
    STORM_ANIM_END = 703,
    STORM_ANIM_END_RESET = 702,
    BEAST_ANIM_START = 703,
    BEAST_ANIM_START_RESET = 702,
    BEAST_A00_STND_ANIM = 703,
    BEAST_A01_STND_ANIM = 704,
    BEAST_A10_CRCH_ANIM = 705,
    BEAST_A20_WALK_ANIM = 706,    // guess
    BEAST_A21_WALK_ANIM = 707,    // guess
    BEAST_A22_WALK_ANIM = 708,    // guess
    BEAST_A23_WALK_ANIM = 709,    // guess
    BEAST_A24_WALK_ANIM = 710,    // guess
    BEAST_A25_WALK_ANIM = 711,    // guess
    BEAST_A26_WALK_ANIM = 712,    // guess
    BEAST_A27_WALK_ANIM = 713,    // guess
    BEAST_A30_WLKB_ANIM = 714,    // guess
    BEAST_A40_DSHF_ANIM = 715,    // guess
    BEAST_A50_DSHB_ANIM = 716,    // guess
    BEAST_A60_STPR_ANIM = 717,    // guess
    BEAST_A70_STPL_ANIM = 717,    // guess
    BEAST_A80_SRUN_ANIM = 718,
    BEAST_AB0_DBCR_ANIM = 719,
    BEAST_AB1_DBCR_ANIM = 720,
    BEAST_AB2_DBCR_ANIM = 721,
    BEAST_AB3_DBCR_ANIM = 722,
    BEAST_AC0_ALST_ANIM = 723,
    BEAST_AC1_ALST_ANIM = 724,
    BEAST_AC2_ALST_ANIM = 725,
    BEAST_AC3_ALST_ANIM = 726,
    BEAST_B00_SRCF_ANIM = 727,
    BEAST_B10_SRCF_ANIM = 728,
    BEAST_B20_SRCF_ANIM = 729,
    BEAST_B30_SRCF_ANIM = 730,
    BEAST_B40_SRCB_ANIM = 731,
    BEAST_B50_SRCL_ANIM = 732,
    BEAST_B60_SRCL_ANIM = 733,
    BEAST_B70_SRCL_ANIM = 734,
    BEAST_B80_SRCR_ANIM = 735,
    BEAST_C00_CRCF_ANIM = 736,
    BEAST_C10_CRCF_ANIM = 737,
    BEAST_C20_CRCL_ANIM = 738,
    BEAST_C30_CRCL_ANIM = 739,
    BEAST_D00_SBLK_ANIM = 740,
    BEAST_D10_SBLK_ANIM = 741,
    BEAST_D20_ABLK_ANIM = 742,
    BEAST_E00_CBLK_ANIM = 743,
    BEAST_F00_JMPU_ANIM = 744,
    BEAST_F10_JMPF_ANIM = 745,
    BEAST_F20_JMPB_ANIM = 746,
    BEAST_F30_JMPL_ANIM = 747,
    BEAST_G00_A0_S_ANIM = 748,
    BEAST_G01_A0_S_ANIM = 749,
    BEAST_G01_A1_S_ANIM = 750,
    BEAST_G01_A2_S_ANIM = 751,
    BEAST_G01_A3_S_ANIM = 752,
    BEAST_G01_A4_S_ANIM = 753,
    BEAST_G01_A5_S_ANIM = 754,
    BEAST_G10_A0_S_ANIM = 755,
    BEAST_G10_A1_S_ANIM = 756,
    BEAST_G10_A2_S_ANIM = 757,
    BEAST_G11_A0_S_ANIM = 758,
    BEAST_G11_A1_S_ANIM = 759,
    BEAST_G11_A2_S_ANIM = 760,
    BEAST_G12_A0_S_ANIM = 761,
    BEAST_G20_A0_S_ANIM = 762,
    BEAST_G21_A0_S_ANIM = 763,
    BEAST_G21_A1_S_ANIM = 764,
    BEAST_G21_A2_S_ANIM = 765,
    BEAST_G21_A3_S_ANIM = 766,
    BEAST_G21_A4_S_ANIM = 767,
    BEAST_G21_A5_S_ANIM = 768,
    BEAST_G21_A6_S_ANIM = 769,
    BEAST_G30_A0_S_ANIM = 770,
    BEAST_G30_A1_S_ANIM = 771,
    BEAST_G31_A0_S_ANIM = 772,
    BEAST_G31_A1_S_ANIM = 773,
    BEAST_G31_A2_S_ANIM = 774,
    BEAST_H00_A0_C_ANIM = 775,
    BEAST_H10_A0_C_ANIM = 776,
    BEAST_H10_A1_C_ANIM = 777,
    BEAST_H20_A0_C_ANIM = 778,
    BEAST_H20_A1_C_ANIM = 779,
    BEAST_H30_A0_C_ANIM = 780,
    BEAST_H40_A0_C_ANIM = 781,
    BEAST_H50_A0_C_ANIM = 782,
    BEAST_I00_A0_J_ANIM = 783,
    BEAST_I00_A1_J_ANIM = 784,
    BEAST_I10_A0_J_ANIM = 785,
    BEAST_I11_A0_J_ANIM = 786,
    BEAST_I20_A0_J_ANIM = 787,
    BEAST_I30_A0_J_ANIM = 788,
    BEAST_I30_A1_J_ANIM = 789,
    BEAST_J00_GRND_ANIM = 790,
    BEAST_J10_GRND_ANIM = 791,
    BEAST_K00_MISC_ANIM = 792,    // guess
    BEAST_K01_MISC_ANIM = 793,    // guess
    BEAST_K05_MISC_ANIM = 794,    // guess
    BEAST_K10_MISC_ANIM = 795,    // guess
    BEAST_K11_MISC_ANIM = 796,    // guess
    BEAST_K12_MISC_ANIM = 797,    // guess
    BEAST_K20_MISC_ANIM = 798,    // guess
    BEAST_K21_MISC_ANIM = 799,    // guess
    BEAST_K30_MISC_ANIM = 800,    // guess
    BEAST_K40_MISC_ANIM = 801,    // guess
    BEAST_K50_MISC_ANIM = 802,    // guess
    BEAST_K60_MISC_ANIM = 803,    // guess
    BEAST_K61_MISC_ANIM = 804,    // guess
    BEAST_K70_MISC_ANIM = 805,    // guess
    BEAST_K71_MISC_ANIM = 806,    // guess
    BEAST_K80_MISC_ANIM = 807,    // guess
    BEAST_K99_MISC_ANIM = 808,    // guess
    BEAST_L00_SPCL_ANIM = 809,    // guess
    BEAST_L10_SPCL_ANIM = 810,    // guess
    BEAST_L30_SPCL_ANIM = 811,    // guess
    BEAST_L40_SPCL_ANIM = 812,    // guess
    BEAST_L50_SPCL_ANIM = 813,    // guess
    BEAST_L60_SPCL_ANIM = 814,    // guess
    BEAST_L70_SPCL_ANIM = 815,    // guess
    BEAST_L80_SPCL_ANIM = 816,    // guess
    BEAST_L90_SPCL_ANIM = 817,    // guess
    BEAST_M00_SUPR_ANIM = 818,    // guess
    BEAST_M01_SUPR_ANIM = 818,    // guess
    BEAST_M02_SUPR_ANIM = 818,    // guess
    BEAST_M10_SUPR_ANIM = 819,
    BEAST_M11_SUPR_ANIM = 820,
    BEAST_M12_SUPR_ANIM = 821,
    BEAST_M13_SUPR_ANIM = 822,
    BEAST_M14_SUPR_ANIM = 823,
    BEAST_M20_SUPR_ANIM = 824,
    BEAST_M21_SUPR_ANIM = 825,
    BEAST_M22_SUPR_ANIM = 826,
    BEAST_M30_SUPR_ANIM = 827,
    BEAST_M31_SUPR_ANIM = 828,
    BEAST_M32_SUPR_ANIM = 829,
    BEAST_O00_ASUP_ANIM = 830,
    BEAST_O01_ASUP_ANIM = 831,
    BEAST_O02_ASUP_ANIM = 832,
    BEAST_P00_CNTR_ANIM = 833,
    BEAST_P01_CNTR_ANIM = 834,
    BEAST_P02_CNTR_ANIM = 835,
    BEAST_P10_ACNT_ANIM = 836,
    BEAST_P11_ACNT_ANIM = 837,
    BEAST_P20_CNTR_ANIM = 838,
    BEAST_P30_CNTR_ANIM = 839,
    BEAST_P40_CNTR_ANIM = 840,
    BEAST_Q00_TANT_ANIM = 841,
    BEAST_Q10_TANT_ANIM = 842,
    BEAST_R00_THRW_ANIM = 843,
    BEAST_R01_ATHW_ANIM = 844,
    BEAST_R10_THRW_ANIM = 845,
    BEAST_R11_THRW_ANIM = 846,
    BEAST_R20_THRW_ANIM = 847,
    BEAST_R21_THRW_ANIM = 848,
    BEAST_R30_ATHW_ANIM = 849,
    BEAST_R31_ATHW_ANIM = 850,
    BEAST_R40_THRW_ANIM = 851,
    BEAST_R41_THRW_ANIM = 852,
    BEAST_S00_INTR_ANIM = 853,
    BEAST_S01_INTR_ANIM = 854,
    BEAST_T00_NTRO_ANIM = 855,
    BEAST_FX_ANIM_START = 856,
    BEAST_FX_ANIM_START_RESET = 855,
    BEAST_ANIM_END = 856,
    BEAST_ANIM_END_RESET = 855,
    PHOENIX_ANIM_START = 856,
    PHOENIX_ANIM_START_RESET = 855,
    PHOENIX_A00_STND_ANIM = 856,
    PHOENIX_A01_STND_ANIM = 857,
    PHOENIX_A02_STND_ANIM = 858,
    PHOENIX_A10_CRCH_ANIM = 859,
    PHOENIX_A20_WALK_ANIM = 860,
    PHOENIX_A21_WALK_ANIM = 861,
    PHOENIX_A22_WALK_ANIM = 862,
    PHOENIX_A23_WALK_ANIM = 863,
    PHOENIX_A24_WALK_ANIM = 864,
    PHOENIX_A25_WALK_ANIM = 865,
    PHOENIX_A26_WALK_ANIM = 866,
    PHOENIX_A27_WALK_ANIM = 867,
    PHOENIX_A40_DSHF_ANIM = 868,
    PHOENIX_A50_DSHB_ANIM = 869,
    PHOENIX_A60_STPR_ANIM = 870,
    PHOENIX_A70_STPL_ANIM = 871,
    PHOENIX_A80_SRUN_ANIM = 872,
    PHOENIX_B00_SRCF_ANIM = 873,
    PHOENIX_B10_SRCF_ANIM = 874,
    PHOENIX_B20_SRCF_ANIM = 875,
    PHOENIX_B30_SRCF_ANIM = 876,
    PHOENIX_B40_SRCB_ANIM = 877,
    PHOENIX_B50_SRCL_ANIM = 878,
    PHOENIX_B60_SRCL_ANIM = 879,
    PHOENIX_B70_SRCL_ANIM = 880,
    PHOENIX_B80_SRCR_ANIM = 881,
    PHOENIX_C00_CRCF_ANIM = 882,
    PHOENIX_C10_CRCF_ANIM = 883,
    PHOENIX_C20_CRCL_ANIM = 884,
    PHOENIX_C30_CRCL_ANIM = 885,
    PHOENIX_D00_SBLK_ANIM = 886,
    PHOENIX_D10_SBLK_ANIM = 887,
    PHOENIX_D20_ABLK_ANIM = 888,
    PHOENIX_E00_CBLK_ANIM = 889,
    PHOENIX_F00_JMPU_ANIM = 890,
    PHOENIX_F10_JMPF_ANIM = 891,
    PHOENIX_F20_JMPB_ANIM = 892,
    PHOENIX_F30_JMPL_ANIM = 893,
    PHOENIX_G00_A0_S_ANIM = 894,
    PHOENIX_G00_A1_S_ANIM = 895,
    PHOENIX_G01_A0_S_ANIM = 896,
    PHOENIX_G01_A1_S_ANIM = 897,
    PHOENIX_G01_A2_S_ANIM = 898,
    PHOENIX_G01_A3_S_ANIM = 899,
    PHOENIX_G01_A4_S_ANIM = 900,
    PHOENIX_G10_A0_S_ANIM = 901,
    PHOENIX_G10_A1_S_ANIM = 902,
    PHOENIX_G10_A2_S_ANIM = 903,
    PHOENIX_G10_A3_S_ANIM = 904,
    PHOENIX_G10_A4_S_ANIM = 905,
    PHOENIX_G11_A0_S_ANIM = 906,
    PHOENIX_G11_A1_S_ANIM = 907,
    PHOENIX_G11_A2_S_ANIM = 908,
    PHOENIX_G12_A0_S_ANIM = 909,
    PHOENIX_G12_A1_S_ANIM = 910,
    PHOENIX_G20_A0_S_ANIM = 911,
    PHOENIX_G20_A1_S_ANIM = 912,
    PHOENIX_G20_A2_S_ANIM = 913,
    PHOENIX_G20_A3_S_ANIM = 914,
    PHOENIX_G21_A0_S_ANIM = 915,
    PHOENIX_G21_A1_S_ANIM = 916,
    PHOENIX_G21_A2_S_ANIM = 917,
    PHOENIX_G22_A0_S_ANIM = 918,
    PHOENIX_G30_A0_S_ANIM = 919,
    PHOENIX_G30_A1_S_ANIM = 920,
    PHOENIX_G30_A2_S_ANIM = 921,
    PHOENIX_G31_A0_S_ANIM = 922,
    PHOENIX_G31_A1_S_ANIM = 923,
    PHOENIX_G31_A2_S_ANIM = 924,
    PHOENIX_G31_A3_S_ANIM = 925,
    PHOENIX_G31_A4_S_ANIM = 926,
    PHOENIX_G32_A0_S_ANIM = 927,
    PHOENIX_H00_A0_C_ANIM = 928,
    PHOENIX_H00_A1_C_ANIM = 929,
    PHOENIX_H10_A0_C_ANIM = 930,
    PHOENIX_H11_A0_C_ANIM = 931,
    PHOENIX_H20_A0_C_ANIM = 932,
    PHOENIX_H20_A1_C_ANIM = 933,
    PHOENIX_H30_A0_C_ANIM = 934,
    PHOENIX_H40_A0_C_ANIM = 935,
    PHOENIX_I00_A0_J_ANIM = 936,
    PHOENIX_I00_A1_J_ANIM = 937,
    PHOENIX_I10_A0_J_ANIM = 938,
    PHOENIX_I10_A1_J_ANIM = 939,
    PHOENIX_I11_A0_J_ANIM = 940,
    PHOENIX_I20_A0_J_ANIM = 941,
    PHOENIX_I20_A1_J_ANIM = 942,
    PHOENIX_I30_A0_J_ANIM = 943,
    PHOENIX_I30_A1_J_ANIM = 944,
    PHOENIX_J00_GRND_ANIM = 945,
    PHOENIX_K01_MISC_ANIM = 946,    // guess
    PHOENIX_K05_MISC_ANIM = 947,    // guess
    PHOENIX_K10_MISC_ANIM = 948,    // guess
    PHOENIX_K20_MISC_ANIM = 949,    // guess
    PHOENIX_K21_MISC_ANIM = 950,    // guess
    PHOENIX_K22_MISC_ANIM = 951,    // guess
    PHOENIX_K30_MISC_ANIM = 952,    // guess
    PHOENIX_K31_MISC_ANIM = 953,    // guess
    PHOENIX_L00_SPCL_ANIM = 954,    // guess
    PHOENIX_L01_SPCL_ANIM = 955,    // guess
    PHOENIX_L20_SPCL_ANIM = 956,    // guess
    PHOENIX_L30_SPCL_ANIM = 957,    // guess
    PHOENIX_L50_SPCL_ANIM = 958,    // guess
    PHOENIX_M00_SUPR_ANIM = 959,    // guess
    PHOENIX_M01_SUPR_ANIM = 959,    // guess
    PHOENIX_M10_SUPR_ANIM = 960,
    PHOENIX_M11_SUPR_ANIM = 961,
    PHOENIX_M12_SUPR_ANIM = 962,
    PHOENIX_M13_SUPR_ANIM = 963,
    PHOENIX_M14_SUPR_ANIM = 964,
    PHOENIX_M20_SUPR_ANIM = 965,
    PHOENIX_M21_SUPR_ANIM = 966,
    PHOENIX_M22_SUPR_ANIM = 967,
    PHOENIX_N00_ASPC_ANIM = 968,
    PHOENIX_N10_ASPC_ANIM = 969,
    PHOENIX_N20_ASPC_ANIM = 970,
    PHOENIX_N30_ASPC_ANIM = 971,
    PHOENIX_N40_ASPC_ANIM = 972,
    PHOENIX_N50_ASPC_ANIM = 973,
    PHOENIX_O00_ASUP_ANIM = 974,
    PHOENIX_O01_ASUP_ANIM = 975,
    PHOENIX_O10_ASUP_ANIM = 976,
    PHOENIX_P00_CNTR_ANIM = 977,
    PHOENIX_P01_CNTR_ANIM = 978,
    PHOENIX_P02_CNTR_ANIM = 979,
    PHOENIX_P10_ACNT_ANIM = 980,
    PHOENIX_P11_ACNT_ANIM = 981,
    PHOENIX_P20_CNTR_ANIM = 982,
    PHOENIX_P30_CNTR_ANIM = 983,
    PHOENIX_P40_CNTR_ANIM = 984,
    PHOENIX_Q00_TANT_ANIM = 985,
    PHOENIX_Q10_TANT_ANIM = 986,
    PHOENIX_R00_THRW_ANIM = 987,
    PHOENIX_R01_ATHW_ANIM = 988,
    PHOENIX_R10_THRW_ANIM = 989,
    PHOENIX_R11_THRW_ANIM = 990,
    PHOENIX_R20_THRW_ANIM = 991,
    PHOENIX_R21_THRW_ANIM = 992,
    PHOENIX_R30_STHW_ANIM = 993,
    PHOENIX_R31_STHW_ANIM = 994,
    PHOENIX_R40_ATHW_ANIM = 995,
    PHOENIX_R41_ATHW_ANIM = 996,
    PHOENIX_S00_INTR_ANIM = 997,
    PHOENIX_S01_INTR_ANIM = 998,
    PHOENIX_SL90_CNT_ANIM = 999,
    PHOENIX_SL91_CNT_ANIM = 1000,
    PHOENIX_T00_NTRO_ANIM = 1001,
    PHOENIX_FX_ANIM_START = 1002,
    PHOENIX_FX_ANIM_START_RESET = 1001,
    PHOENIX_ANIM_END = 1002,
    PHOENIX_ANIM_END_RESET = 1001,
    TOAD_ANIM_START = 1002,
    TOAD_ANIM_START_RESET = 1001,
    TOAD_A00_STND_ANIM = 1002,
    TOAD_A02_STND_ANIM = 1003,
    TOAD_A10_CRCH_ANIM = 1004,
    TOAD_A20_WALK_ANIM = 1005,
    TOAD_A21_WALK_ANIM = 1006,
    TOAD_A22_WALK_ANIM = 1007,
    TOAD_A23_WALK_ANIM = 1008,
    TOAD_A24_WALK_ANIM = 1009,
    TOAD_A25_WALK_ANIM = 1010,
    TOAD_A26_WALK_ANIM = 1011,
    TOAD_A27_WALK_ANIM = 1012,
    TOAD_A40_DSHF_ANIM = 1013,
    TOAD_A50_DSHB_ANIM = 1014,
    TOAD_A60_STPR_ANIM = 1015,
    TOAD_A70_STPL_ANIM = 1016,
    TOAD_A80_SRUN_ANIM = 1017,
    TOAD_A90_DBCR_ANIM = 1018,
    TOAD_A91_DBCR_ANIM = 1019,
    TOAD_A92_DBCR_ANIM = 1020,
    TOAD_A93_DBCR_ANIM = 1021,
    TOAD_A94_ALTS_ANIM = 1022,
    TOAD_B00_SRCF_ANIM = 1023,
    TOAD_B10_SRCF_ANIM = 1024,
    TOAD_B20_SRCF_ANIM = 1025,
    TOAD_B30_SRCF_ANIM = 1026,
    TOAD_B40_SRCB_ANIM = 1027,
    TOAD_B50_SRCL_ANIM = 1028,
    TOAD_B60_SRCL_ANIM = 1029,
    TOAD_B70_SRCL_ANIM = 1030,
    TOAD_B80_SRCR_ANIM = 1031,
    TOAD_C00_CRCF_ANIM = 1032,
    TOAD_C10_CRCF_ANIM = 1033,
    TOAD_C20_CRCL_ANIM = 1034,
    TOAD_C30_CRCL_ANIM = 1035,
    TOAD_D00_SBLK_ANIM = 1036,
    TOAD_D10_SBLK_ANIM = 1037,
    TOAD_D20_ABLK_ANIM = 1038,
    TOAD_E00_CBLK_ANIM = 1039,
    TOAD_F00_JMPU_ANIM = 1040,
    TOAD_F10_JMPF_ANIM = 1041,
    TOAD_F20_JMPB_ANIM = 1042,
    TOAD_F30_JMPL_ANIM = 1043,
    TOAD_G00_A0_S_ANIM = 1044,
    TOAD_G00_A1_S_ANIM = 1045,
    TOAD_G01_A0_S_ANIM = 1046,
    TOAD_G01_A1_S_ANIM = 1047,
    TOAD_G01_A2_S_ANIM = 1048,
    TOAD_G01_A3_S_ANIM = 1049,
    TOAD_G01_A4_S_ANIM = 1050,
    TOAD_G01_A5_S_ANIM = 1051,
    TOAD_G01_A6_S_ANIM = 1052,
    TOAD_G01_A7_S_ANIM = 1053,
    TOAD_G01_A8_S_ANIM = 1054,
    TOAD_G02_A0_S_ANIM = 1055,
    TOAD_G10_A0_S_ANIM = 1056,
    TOAD_G11_A0_S_ANIM = 1057,
    TOAD_G11_A1_S_ANIM = 1058,
    TOAD_G11_A2_S_ANIM = 1059,
    TOAD_G11_A3_S_ANIM = 1060,
    TOAD_G20_A0_S_ANIM = 1061,
    TOAD_G21_A0_S_ANIM = 1062,
    TOAD_G21_A1_S_ANIM = 1063,
    TOAD_G21_A2_S_ANIM = 1064,
    TOAD_G21_A3_S_ANIM = 1065,
    TOAD_G21_A4_S_ANIM = 1066,
    TOAD_G21_A5_S_ANIM = 1067,
    TOAD_G21_A6_S_ANIM = 1068,
    TOAD_G21_A7_S_ANIM = 1069,
    TOAD_G30_A0_S_ANIM = 1070,
    TOAD_G30_A1_S_ANIM = 1071,
    TOAD_G30_A2_S_ANIM = 1072,
    TOAD_G31_A0_S_ANIM = 1073,
    TOAD_G31_A1_S_ANIM = 1074,
    TOAD_G31_A2_S_ANIM = 1075,
    TOAD_G32_A0_S_ANIM = 1076,
    TOAD_H00_A0_C_ANIM = 1077,
    TOAD_H00_A1_C_ANIM = 1078,
    TOAD_H10_A0_C_ANIM = 1079,
    TOAD_H20_A0_C_ANIM = 1080,
    TOAD_H30_A0_C_ANIM = 1081,
    TOAD_H30_A1_C_ANIM = 1082,
    TOAD_H40_A0_C_ANIM = 1083,
    TOAD_I00_A0_J_ANIM = 1084,
    TOAD_I00_A1_J_ANIM = 1085,
    TOAD_I10_A0_J_ANIM = 1086,
    TOAD_I20_A0_J_ANIM = 1087,
    TOAD_I30_A0_J_ANIM = 1088,
    TOAD_I30_A1_J_ANIM = 1089,
    TOAD_J00_GRND_ANIM = 1090,
    TOAD_K00_MISC_ANIM = 1091,    // guess
    TOAD_K01_MISC_ANIM = 1092,    // guess
    TOAD_K10_MISC_ANIM = 1093,    // guess
    TOAD_K20_MISC_ANIM = 1094,    // guess
    TOAD_K21_MISC_ANIM = 1095,    // guess
    TOAD_K22_MISC_ANIM = 1096,    // guess
    TOAD_K24_MISC_ANIM = 1097,    // guess
    TOAD_K25_MISC_ANIM = 1098,    // guess
    TOAD_K30_MISC_ANIM = 1099,    // guess
    TOAD_K50_MISC_ANIM = 1100,    // guess
    TOAD_K51_MISC_ANIM = 1101,    // guess
    TOAD_K52_MISC_ANIM = 1102,    // guess
    TOAD_K60_MISC_ANIM = 1103,    // guess
    TOAD_K61_MISC_ANIM = 1104,    // guess
    TOAD_L00_SPCL_ANIM = 1105,    // guess
    TOAD_L10_SPCL_ANIM = 1106,    // guess
    TOAD_L20_SPCL_ANIM = 1107,    // guess
    TOAD_L30_SPCL_ANIM = 1108,    // guess
    TOAD_L40_SPCL_ANIM = 1109,    // guess
    TOAD_L50_SPCL_ANIM = 1110,    // guess
    TOAD_L70_SPCL_ANIM = 1111,    // guess
    TOAD_L90_SPCL_ANIM = 1112,    // guess
    TOAD_LA0_SPCL_ANIM = 1113,    // guess
    TOAD_LC0_SPCL_ANIM = 1114,    // guess
    TOAD_M00_SUPR_ANIM = 1115,    // guess
    TOAD_M01_SUPR_ANIM = 1116,    // guess
    TOAD_M02_SUPR_ANIM = 1117,    // guess
    TOAD_M10_SUPR_ANIM = 1118,    // guess
    TOAD_M11_SUPR_ANIM = 1119,    // guess
    TOAD_M20_SUPR_ANIM = 1120,    // guess
    TOAD_M21_SUPR_ANIM = 1121,    // guess
    TOAD_M22_SUPR_ANIM = 1122,    // guess
    TOAD_M30_SUPR_ANIM = 1123,    // guess
    TOAD_M31_SUPR_ANIM = 1124,    // guess
    TOAD_M32_SUPR_ANIM = 1125,    // guess
    TOAD_N00_ASPC_ANIM = 1126,    // guess
    TOAD_O00_ASUP_ANIM = 1127,    // guess
    TOAD_O01_ASUP_ANIM = 1128,    // guess
    TOAD_O02_ASUP_ANIM = 1128,    // guess
    TOAD_P00_CNTR_ANIM = 1128,    // guess
    TOAD_P01_CNTR_ANIM = 1129,
    TOAD_P02_CNTR_ANIM = 1130,
    TOAD_P10_ACNT_ANIM = 1131,
    TOAD_P11_ACNT_ANIM = 1132,
    TOAD_P20_CNTR_ANIM = 1133,
    TOAD_P30_CNTR_ANIM = 1134,
    TOAD_P40_CNTR_ANIM = 1135,
    TOAD_Q00_TANT_ANIM = 1136,
    TOAD_Q10_TANT_ANIM = 1137,
    TOAD_R00_THRW_ANIM = 1138,
    TOAD_R10_THRW_ANIM = 1139,    // guess
    TOAD_R11_THRW_ANIM = 1140,    // guess
    TOAD_R20_THRW_ANIM = 1141,    // guess
    TOAD_R21_THRW_ANIM = 1142,    // guess
    TOAD_R30_STHW_ANIM = 1143,    // guess
    TOAD_R31_STHW_ANIM = 1144,    // guess
    TOAD_S00_INTR_ANIM = 1145,    // guess
    TOAD_S01_INTR_ANIM = 1146,    // guess
    TOAD_T00_NTRO_ANIM = 1150,
    TOAD_FX_ANIM_START = 1151,
    TOAD_FX_ANIM_START_RESET = 1150,
    TOAD_ANIM_END = 1151,
    TOAD_ANIM_END_RESET = 1150,
    MYSTIQU_ANIM_START = 1151,
    MYSTIQU_ANIM_START_RESET = 1150,
    MYSTIQU_A00_STND_ANIM = 1151,
    MYSTIQU_A01_STND_ANIM = 1152,
    MYSTIQU_A02_STND_ANIM = 1153,
    MYSTIQU_A10_CRCH_ANIM = 1154,
    MYSTIQU_A20_WALK_ANIM = 1155,    // guess
    MYSTIQU_A21_WALK_ANIM = 1156,    // guess
    MYSTIQU_A22_WALK_ANIM = 1157,    // guess
    MYSTIQU_A23_WALK_ANIM = 1158,    // guess
    MYSTIQU_A24_WALK_ANIM = 1159,    // guess
    MYSTIQU_A25_WALK_ANIM = 1160,    // guess
    MYSTIQU_A26_WALK_ANIM = 1161,    // guess
    MYSTIQU_A27_WALK_ANIM = 1162,    // guess
    MYSTIQU_A30_WLKB_ANIM = 1163,    // guess
    MYSTIQU_A40_DSHF_ANIM = 1164,    // guess
    MYSTIQU_A50_DSHB_ANIM = 1165,    // guess
    MYSTIQU_A60_STPR_ANIM = 1166,    // guess
    MYSTIQU_A70_STPL_ANIM = 1166,    // guess
    MYSTIQU_A80_SRUN_ANIM = 1167,
    MYSTIQU_B00_SRCF_ANIM = 1168,
    MYSTIQU_B10_SRCF_ANIM = 1169,
    MYSTIQU_B20_SRCF_ANIM = 1170,
    MYSTIQU_B30_SRCF_ANIM = 1171,
    MYSTIQU_B40_SRCB_ANIM = 1172,
    MYSTIQU_B50_SRCL_ANIM = 1173,
    MYSTIQU_B60_SRCL_ANIM = 1174,
    MYSTIQU_B70_SRCL_ANIM = 1175,
    MYSTIQU_B80_SRCR_ANIM = 1176,
    MYSTIQU_C00_CRCF_ANIM = 1177,
    MYSTIQU_C10_CRCF_ANIM = 1178,
    MYSTIQU_C20_CRCL_ANIM = 1179,
    MYSTIQU_C30_CRCL_ANIM = 1180,
    MYSTIQU_D00_SBLK_ANIM = 1181,
    MYSTIQU_D10_SBLK_ANIM = 1182,
    MYSTIQU_D20_ABLK_ANIM = 1183,
    MYSTIQU_E00_CBLK_ANIM = 1184,
    MYSTIQU_F00_JMPU_ANIM = 1185,
    MYSTIQU_F10_JMPF_ANIM = 1186,
    MYSTIQU_F20_JMPB_ANIM = 1187,
    MYSTIQU_F30_JMPL_ANIM = 1188,
    MYSTIQU_G00_A0_S_ANIM = 1189,    // guess
    MYSTIQU_G00_A1_S_ANIM = 1190,    // guess
    MYSTIQU_G01_A0_S_ANIM = 1191,    // guess
    MYSTIQU_G01_A1_S_ANIM = 1192,    // guess
    MYSTIQU_G01_A2_S_ANIM = 1193,    // guess
    MYSTIQU_G01_A3_S_ANIM = 1194,    // guess
    MYSTIQU_G01_A4_S_ANIM = 1195,    // guess
    MYSTIQU_G01_A5_S_ANIM = 1196,    // guess
    MYSTIQU_G10_A0_S_ANIM = 1197,    // guess
    MYSTIQU_G10_A1_S_ANIM = 1198,    // guess
    MYSTIQU_G10_A2_S_ANIM = 1199,    // guess
    MYSTIQU_G11_A0_S_ANIM = 1200,    // guess
    MYSTIQU_G11_A1_S_ANIM = 1201,    // guess
    MYSTIQU_G11_A2_S_ANIM = 1202,    // guess
    MYSTIQU_G12_A0_S_ANIM = 1203,    // guess
    MYSTIQU_G20_A0_S_ANIM = 1204,    // guess
    MYSTIQU_G20_A1_S_ANIM = 1205,    // guess
    MYSTIQU_G21_A0_S_ANIM = 1206,    // guess
    MYSTIQU_G21_A1_S_ANIM = 1207,    // guess
    MYSTIQU_G21_A2_S_ANIM = 1208,    // guess
    MYSTIQU_G21_A3_S_ANIM = 1209,    // guess
    MYSTIQU_G21_A4_S_ANIM = 1210,    // guess
    MYSTIQU_G21_A5_S_ANIM = 1211,    // guess
    MYSTIQU_G22_A0_S_ANIM = 1212,    // guess
    MYSTIQU_G23_A0_S_ANIM = 1213,    // guess
    MYSTIQU_G23_A1_S_ANIM = 1214,    // guess
    MYSTIQU_G30_A0_S_ANIM = 1215,    // guess
    MYSTIQU_G30_A1_S_ANIM = 1216,    // guess
    MYSTIQU_G30_A2_S_ANIM = 1217,    // guess
    MYSTIQU_G31_A0_S_ANIM = 1218,    // guess
    MYSTIQU_G31_A1_S_ANIM = 1219,    // guess
    MYSTIQU_G31_A2_S_ANIM = 1220,    // guess
    MYSTIQU_G32_A0_S_ANIM = 1221,    // guess
    MYSTIQU_H00_A0_C_ANIM = 1222,    // guess
    MYSTIQU_H10_A0_C_ANIM = 1223,    // guess
    MYSTIQU_H10_A1_C_ANIM = 1224,    // guess
    MYSTIQU_H20_A0_C_ANIM = 1225,    // guess
    MYSTIQU_H20_A1_C_ANIM = 1226,    // guess
    MYSTIQU_H30_A0_C_ANIM = 1227,    // guess
    MYSTIQU_H40_A0_C_ANIM = 1228,    // guess
    MYSTIQU_I00_A0_J_ANIM = 1229,    // guess
    MYSTIQU_I00_A1_J_ANIM = 1230,    // guess
    MYSTIQU_I10_A0_J_ANIM = 1231,    // guess
    MYSTIQU_I10_A1_J_ANIM = 1232,    // guess
    MYSTIQU_I10_A2_J_ANIM = 1233,    // guess
    MYSTIQU_I11_A0_J_ANIM = 1233,    // guess
    MYSTIQU_I20_A0_J_ANIM = 1233,    // guess
    MYSTIQU_I20_A1_J_ANIM = 1233,    // guess
    MYSTIQU_I30_A0_J_ANIM = 1233,    // guess
    MYSTIQU_I30_A1_J_ANIM = 1233,    // guess
    MYSTIQU_J00_GRND_ANIM = 1234,
    MYSTIQU_K00_MISC_ANIM = 1235,    // guess
    MYSTIQU_K01_MISC_ANIM = 1236,    // guess
    MYSTIQU_K02_MISC_ANIM = 1237,    // guess
    MYSTIQU_K10_MISC_ANIM = 1238,    // guess
    MYSTIQU_K20_MISC_ANIM = 1239,    // guess
    MYSTIQU_K30_MISC_ANIM = 1240,    // guess
    MYSTIQU_K31_MISC_ANIM = 1241,    // guess
    MYSTIQU_K32_MISC_ANIM = 1242,    // guess
    MYSTIQU_K40_MISC_ANIM = 1243,    // guess
    MYSTIQU_K41_MISC_ANIM = 1244,    // guess
    MYSTIQU_K50_MISC_ANIM = 1245,    // guess
    MYSTIQU_K51_MISC_ANIM = 1246,    // guess
    MYSTIQU_L00_SPCL_ANIM = 1247,    // guess
    MYSTIQU_L10_SPCL_ANIM = 1248,    // guess
    MYSTIQU_L20_SPCL_ANIM = 1249,    // guess
    MYSTIQU_L30_SPCL_ANIM = 1250,    // guess
    MYSTIQU_L40_SPCL_ANIM = 1251,    // guess
    MYSTIQU_L41_SPCL_ANIM = 1252,    // guess
    MYSTIQU_L50_SPCL_ANIM = 1253,    // guess
    MYSTIQU_L51_SPCL_ANIM = 1254,    // guess
    MYSTIQU_L60_SPCL_ANIM = 1255,    // guess
    MYSTIQU_M00_SUPR_ANIM = 1256,    // guess
    MYSTIQU_M01_SUPR_ANIM = 1257,    // guess
    MYSTIQU_M02_SUPR_ANIM = 1258,    // guess
    MYSTIQU_M10_SUPR_ANIM = 1259,    // guess
    MYSTIQU_M11_SUPR_ANIM = 1260,    // guess
    MYSTIQU_M12_SUPR_ANIM = 1261,    // guess
    MYSTIQU_M20_SUPR_ANIM = 1262,    // guess
    MYSTIQU_M30_SUPR_ANIM = 1263,    // guess
    MYSTIQU_M31_SUPR_ANIM = 1264,    // guess
    MYSTIQU_M32_SUPR_ANIM = 1265,    // guess
    MYSTIQU_N00_ASPC_ANIM = 1266,    // guess
    MYSTIQU_O00_ASUP_ANIM = 1267,    // guess
    MYSTIQU_P00_CNTR_ANIM = 1268,    // guess
    MYSTIQU_P01_CNTR_ANIM = 1273,
    MYSTIQU_P02_CNTR_ANIM = 1274,
    MYSTIQU_P10_ACNT_ANIM = 1275,
    MYSTIQU_P11_ACNT_ANIM = 1276,
    MYSTIQU_P20_CNTR_ANIM = 1277,
    MYSTIQU_P30_CNTR_ANIM = 1278,
    MYSTIQU_P40_CNTR_ANIM = 1279,
    MYSTIQU_Q00_TANT_ANIM = 1280,
    MYSTIQU_Q10_TANT_ANIM = 1281,
    MYSTIQU_R00_THRW_ANIM = 1282,
    MYSTIQU_R10_THRW_ANIM = 1283,    // guess
    MYSTIQU_R11_THRW_ANIM = 1284,    // guess
    MYSTIQU_R20_THRW_ANIM = 1285,    // guess
    MYSTIQU_R21_THRW_ANIM = 1286,    // guess
    MYSTIQU_R30_STHW_ANIM = 1287,    // guess
    MYSTIQU_R31_STHW_ANIM = 1288,    // guess
    MYSTIQU_T00_NTRO_ANIM = 1292,
    MYSTIQU_FX_ANIM_START = 1293,
    MYSTIQU_FX_ANIM_START_RESET = 1292,
    MYSTIQU_ANIM_END = 1293,
    MYSTIQU_ANIM_END_RESET = 1292,
    SABRETO_ANIM_START = 1293,
    SABRETO_ANIM_START_RESET = 1292,
    SABRETO_A00_STND_ANIM = 1293,
    SABRETO_A01_STND_ANIM = 1294,
    SABRETO_A02_STND_ANIM = 1295,
    SABRETO_A10_CRCH_ANIM = 1296,
    SABRETO_A20_WALK_ANIM = 1297,    // guess
    SABRETO_A21_WALK_ANIM = 1298,    // guess
    SABRETO_A22_WALK_ANIM = 1299,    // guess
    SABRETO_A23_WALK_ANIM = 1300,    // guess
    SABRETO_A24_WALK_ANIM = 1301,    // guess
    SABRETO_A25_WALK_ANIM = 1302,    // guess
    SABRETO_A26_WALK_ANIM = 1303,    // guess
    SABRETO_A27_WALK_ANIM = 1304,    // guess
    SABRETO_A28_WALK_ANIM = 1305,    // guess
    SABRETO_A40_DSHF_ANIM = 1306,    // guess
    SABRETO_A50_DSHB_ANIM = 1307,    // guess
    SABRETO_A60_STPR_ANIM = 1308,    // guess
    SABRETO_A70_STPL_ANIM = 1308,    // guess
    SABRETO_A80_SRUN_ANIM = 1309,
    SABRETO_B00_SRCF_ANIM = 1310,
    SABRETO_B10_SRCF_ANIM = 1311,
    SABRETO_B20_SRCF_ANIM = 1312,
    SABRETO_B30_SRCF_ANIM = 1313,
    SABRETO_B40_SRCB_ANIM = 1314,
    SABRETO_B50_SRCL_ANIM = 1315,
    SABRETO_B60_SRCL_ANIM = 1316,
    SABRETO_B70_SRCL_ANIM = 1317,
    SABRETO_B80_SRCR_ANIM = 1318,
    SABRETO_C00_CRCF_ANIM = 1319,
    SABRETO_C10_CRCF_ANIM = 1320,
    SABRETO_C20_CRCL_ANIM = 1321,
    SABRETO_C30_CRCL_ANIM = 1322,
    SABRETO_D00_SBLK_ANIM = 1323,
    SABRETO_D10_SBLK_ANIM = 1324,
    SABRETO_D20_ABLK_ANIM = 1325,
    SABRETO_E00_CBLK_ANIM = 1326,
    SABRETO_F00_JMPU_ANIM = 1327,
    SABRETO_F10_JMPF_ANIM = 1328,
    SABRETO_F20_JMPB_ANIM = 1329,
    SABRETO_F30_JMPL_ANIM = 1330,
    SABRETO_G00_A0_S_ANIM = 1331,
    SABRETO_G00_A1_S_ANIM = 1332,
    SABRETO_G01_A0_S_ANIM = 1333,
    SABRETO_G01_A1_S_ANIM = 1334,
    SABRETO_G01_A2_S_ANIM = 1335,
    SABRETO_G01_A3_S_ANIM = 1336,
    SABRETO_G01_A4_S_ANIM = 1337,
    SABRETO_G10_A0_S_ANIM = 1338,
    SABRETO_G10_A1_S_ANIM = 1339,
    SABRETO_G10_A2_S_ANIM = 1340,
    SABRETO_G10_A3_S_ANIM = 1341,
    SABRETO_G11_A0_S_ANIM = 1342,
    SABRETO_G11_A1_S_ANIM = 1343,
    SABRETO_G11_A2_S_ANIM = 1344,
    SABRETO_G20_A0_S_ANIM = 1345,
    SABRETO_G21_A0_S_ANIM = 1346,
    SABRETO_G21_A1_S_ANIM = 1347,
    SABRETO_G21_A2_S_ANIM = 1348,
    SABRETO_G21_A3_S_ANIM = 1349,
    SABRETO_G21_A4_S_ANIM = 1350,
    SABRETO_G30_A0_S_ANIM = 1351,
    SABRETO_G30_A1_S_ANIM = 1352,
    SABRETO_G31_A0_S_ANIM = 1353,
    SABRETO_G31_A1_S_ANIM = 1354,
    SABRETO_G32_A0_S_ANIM = 1355,
    SABRETO_G32_A1_S_ANIM = 1356,
    SABRETO_H00_A0_C_ANIM = 1357,
    SABRETO_H00_A1_C_ANIM = 1358,
    SABRETO_H10_A0_C_ANIM = 1359,
    SABRETO_H20_A0_C_ANIM = 1360,
    SABRETO_H20_A1_C_ANIM = 1361,
    SABRETO_H30_A0_C_ANIM = 1362,
    SABRETO_H40_A0_C_ANIM = 1363,
    SABRETO_I00_A0_J_ANIM = 1364,
    SABRETO_I00_A1_J_ANIM = 1365,
    SABRETO_I01_A0_J_ANIM = 1366,
    SABRETO_I10_A0_J_ANIM = 1367,
    SABRETO_I11_A0_J_ANIM = 1368,
    SABRETO_I20_A0_J_ANIM = 1369,
    SABRETO_I20_A1_J_ANIM = 1370,
    SABRETO_I30_A0_J_ANIM = 1371,
    SABRETO_I31_A0_J_ANIM = 1372,
    SABRETO_J00_GRND_ANIM = 1373,
    SABRETO_K00_MISC_ANIM = 1374,    // guess
    SABRETO_K01_MISC_ANIM = 1375,    // guess
    SABRETO_K10_MISC_ANIM = 1376,    // guess
    SABRETO_K20_MISC_ANIM = 1377,    // guess
    SABRETO_K21_MISC_ANIM = 1378,    // guess
    SABRETO_K22_MISC_ANIM = 1379,    // guess
    SABRETO_K30_MISC_ANIM = 1380,    // guess
    SABRETO_K31_MISC_ANIM = 1381,    // guess
    SABRETO_K32_MISC_ANIM = 1382,    // guess
    SABRETO_K33_MISC_ANIM = 1383,    // guess
    SABRETO_K34_MISC_ANIM = 1384,    // guess
    SABRETO_K35_MISC_ANIM = 1385,    // guess
    SABRETO_K40_MISC_ANIM = 1386,    // guess
    SABRETO_K41_MISC_ANIM = 1387,    // guess
    SABRETO_K42_MISC_ANIM = 1388,    // guess
    SABRETO_K43_MISC_ANIM = 1389,    // guess
    SABRETO_K44_MISC_ANIM = 1390,    // guess
    SABRETO_K45_MISC_ANIM = 1391,    // guess
    SABRETO_L00_SPCL_ANIM = 1392,    // guess
    SABRETO_L10_SPCL_ANIM = 1393,    // guess
    SABRETO_L20_SPCL_ANIM = 1394,    // guess
    SABRETO_L30_SPCL_ANIM = 1395,    // guess
    SABRETO_L31_SPCL_ANIM = 1396,    // guess
    SABRETO_L40_SPCL_ANIM = 1397,    // guess
    SABRETO_L50_SPCL_ANIM = 1398,    // guess
    SABRETO_L60_SPCL_ANIM = 1399,    // guess
    SABRETO_L61_SPCL_ANIM = 1400,    // guess
    SABRETO_M00_SUPR_ANIM = 1401,    // guess
    SABRETO_M01_SUPR_ANIM = 1402,    // guess
    SABRETO_M02_SUPR_ANIM = 1403,    // guess
    SABRETO_M03_SUPR_ANIM = 1404,    // guess
    SABRETO_M10_SUPR_ANIM = 1405,    // guess
    SABRETO_M11_SUPR_ANIM = 1406,    // guess
    SABRETO_M20_SUPR_ANIM = 1407,    // guess
    SABRETO_M30_SUPR_ANIM = 1408,    // guess
    SABRETO_M31_SUPR_ANIM = 1409,    // guess
    SABRETO_M32_SUPR_ANIM = 1410,    // guess
    SABRETO_N00_ASPC_ANIM = 1411,    // guess
    SABRETO_O00_ASUP_ANIM = 1412,    // guess
    SABRETO_P00_CNTR_ANIM = 1413,    // guess
    SABRETO_P01_CNTR_ANIM = 1418,
    SABRETO_P02_CNTR_ANIM = 1419,
    SABRETO_P10_ACNT_ANIM = 1420,
    SABRETO_P11_ACNT_ANIM = 1421,
    SABRETO_P20_CNTR_ANIM = 1422,
    SABRETO_P30_CNTR_ANIM = 1423,
    SABRETO_P40_CNTR_ANIM = 1424,
    SABRETO_Q00_TANT_ANIM = 1425,
    SABRETO_Q01_TANT_ANIM = 1426,
    SABRETO_Q10_TANT_ANIM = 1427,
    SABRETO_R00_THRW_ANIM = 1428,
    SABRETO_R01_ATHW_ANIM = 1429,
    SABRETO_R10_THRW_ANIM = 1430,
    SABRETO_R11_THRW_ANIM = 1431,
    SABRETO_R20_THRW_ANIM = 1432,
    SABRETO_R21_THRW_ANIM = 1433,
    SABRETO_R30_ATHW_ANIM = 1434,
    SABRETO_R31_ATHW_ANIM = 1435,
    SABRETO_R32_ATHW_ANIM = 1436,
    SABRETO_R33_ATHW_ANIM = 1437,
    SABRETO_T00_NTRO_ANIM = 1438,
    SABRETO_FX_ANIM_START = 1439,
    SABRETO_FX_ANIM_START_RESET = 1438,
    SABRETO_ANIM_END = 1439,
    SABRETO_ANIM_END_RESET = 1438,
    MAGNETO_ANIM_START = 1439,
    MAGNETO_ANIM_START_RESET = 1438,
    MAGNETO_A00_STND_ANIM = 1439,
    MAGNETO_A01_STND_ANIM = 1440,
    MAGNETO_A10_CRCH_ANIM = 1441,
    MAGNETO_A20_WALK_ANIM = 1442,
    MAGNETO_A21_WALK_ANIM = 1443,
    MAGNETO_A22_WALK_ANIM = 1444,
    MAGNETO_A23_WALK_ANIM = 1445,
    MAGNETO_A24_WALK_ANIM = 1446,
    MAGNETO_A25_WALK_ANIM = 1447,
    MAGNETO_A26_WALK_ANIM = 1448,
    MAGNETO_A27_WALK_ANIM = 1449,
    MAGNETO_A40_DSHF_ANIM = 1450,
    MAGNETO_A50_DSHB_ANIM = 1451,
    MAGNETO_A60_STPR_ANIM = 1452,
    MAGNETO_A70_STPL_ANIM = 1453,
    MAGNETO_A80_SRUN_ANIM = 1454,
    MAGNETO_B00_SRCF_ANIM = 1455,
    MAGNETO_B10_SRCF_ANIM = 1456,
    MAGNETO_B20_SRCF_ANIM = 1457,
    MAGNETO_B30_SRCF_ANIM = 1458,
    MAGNETO_B40_SRCB_ANIM = 1459,
    MAGNETO_B50_SRCL_ANIM = 1460,
    MAGNETO_B60_SRCL_ANIM = 1461,
    MAGNETO_B70_SRCL_ANIM = 1462,
    MAGNETO_B80_SRCR_ANIM = 1463,
    MAGNETO_C00_CRCF_ANIM = 1464,
    MAGNETO_C10_CRCF_ANIM = 1465,
    MAGNETO_C20_CRCL_ANIM = 1466,
    MAGNETO_C30_CRCL_ANIM = 1467,
    MAGNETO_D00_SBLK_ANIM = 1468,
    MAGNETO_D10_SBLK_ANIM = 1469,
    MAGNETO_D20_ABLK_ANIM = 1470,
    MAGNETO_E00_CBLK_ANIM = 1471,
    MAGNETO_F00_JMPU_ANIM = 1472,
    MAGNETO_F10_JMPF_ANIM = 1473,
    MAGNETO_F20_JMPB_ANIM = 1474,
    MAGNETO_F30_JMPL_ANIM = 1475,
    MAGNETO_G00_A0_S_ANIM = 1476,
    MAGNETO_G01_A0_S_ANIM = 1477,
    MAGNETO_G01_A1_S_ANIM = 1478,
    MAGNETO_G01_A2_S_ANIM = 1479,
    MAGNETO_G01_A3_S_ANIM = 1480,
    MAGNETO_G01_A4_S_ANIM = 1481,
    MAGNETO_G01_A5_S_ANIM = 1482,
    MAGNETO_G10_A0_S_ANIM = 1483,
    MAGNETO_G10_A1_S_ANIM = 1484,
    MAGNETO_G10_A2_S_ANIM = 1485,
    MAGNETO_G10_A3_S_ANIM = 1486,
    MAGNETO_G10_A4_S_ANIM = 1487,
    MAGNETO_G11_A0_S_ANIM = 1488,
    MAGNETO_G11_A1_S_ANIM = 1489,
    MAGNETO_G11_A2_S_ANIM = 1490,
    MAGNETO_G12_A0_S_ANIM = 1491,
    MAGNETO_G20_A0_S_ANIM = 1492,
    MAGNETO_G21_A0_S_ANIM = 1493,
    MAGNETO_G21_A1_S_ANIM = 1494,
    MAGNETO_G21_A2_S_ANIM = 1495,
    MAGNETO_G21_A3_S_ANIM = 1496,
    MAGNETO_G21_A4_S_ANIM = 1497,
    MAGNETO_G21_A5_S_ANIM = 1498,
    MAGNETO_G21_A6_S_ANIM = 1499,
    MAGNETO_G30_A0_S_ANIM = 1500,
    MAGNETO_G30_A1_S_ANIM = 1501,
    MAGNETO_G30_A2_S_ANIM = 1502,
    MAGNETO_G32_A0_S_ANIM = 1503,
    MAGNETO_H00_A1_C_ANIM = 1504,
    MAGNETO_H00_A2_C_ANIM = 1505,
    MAGNETO_H10_A0_C_ANIM = 1506,
    MAGNETO_H30_A0_C_ANIM = 1507,
    MAGNETO_H30_A1_C_ANIM = 1508,
    MAGNETO_H40_A0_C_ANIM = 1509,
    MAGNETO_I00_A0_J_ANIM = 1510,
    MAGNETO_I00_A1_J_ANIM = 1511,
    MAGNETO_I01_A0_J_ANIM = 1512,
    MAGNETO_I10_A0_J_ANIM = 1513,
    MAGNETO_I11_A0_J_ANIM = 1514,
    MAGNETO_I20_A0_J_ANIM = 1515,
    MAGNETO_I30_A0_J_ANIM = 1516,
    MAGNETO_I30_A1_J_ANIM = 1517,
    MAGNETO_J00_GRND_ANIM = 1518,
    MAGNETO_K00_MISC_ANIM = 1519,    // guess
    MAGNETO_K10_MISC_ANIM = 1520,    // guess
    MAGNETO_K20_MISC_ANIM = 1521,    // guess
    MAGNETO_K21_MISC_ANIM = 1522,    // guess
    MAGNETO_K30_MISC_ANIM = 1523,    // guess
    MAGNETO_K31_MISC_ANIM = 1524,    // guess
    MAGNETO_K32_MISC_ANIM = 1525,    // guess
    MAGNETO_K50_MISC_ANIM = 1526,    // guess
    MAGNETO_K51_MISC_ANIM = 1527,    // guess
    MAGNETO_K60_MISC_ANIM = 1528,    // guess
    MAGNETO_L30_SPCL_ANIM = 1529,    // guess
    MAGNETO_L40_SPCL_ANIM = 1530,    // guess
    MAGNETO_L50_SPCL_ANIM = 1531,    // guess
    MAGNETO_L60_SPCL_ANIM = 1532,    // guess
    MAGNETO_L70_SPCL_ANIM = 1533,    // guess
    MAGNETO_L80_SPCL_ANIM = 1534,    // guess
    MAGNETO_L90_SPCL_ANIM = 1535,    // guess
    MAGNETO_M00_SUPR_ANIM = 1536,    // guess
    MAGNETO_M10_SUPR_ANIM = 1537,    // guess
    MAGNETO_M20_SUPR_ANIM = 1538,    // guess
    MAGNETO_M21_SUPR_ANIM = 1539,    // guess
    MAGNETO_M22_SUPR_ANIM = 1540,    // guess
    MAGNETO_M30_SUPR_ANIM = 1541,    // guess
    MAGNETO_O00_ASUP_ANIM = 1542,    // guess
    MAGNETO_P00_CNTR_ANIM = 1542,    // guess
    MAGNETO_P01_CNTR_ANIM = 1543,
    MAGNETO_P02_CNTR_ANIM = 1544,
    MAGNETO_P10_ACNT_ANIM = 1545,
    MAGNETO_P11_ACNT_ANIM = 1546,
    MAGNETO_P20_CNTR_ANIM = 1547,
    MAGNETO_P30_CNTR_ANIM = 1548,
    MAGNETO_P40_CNTR_ANIM = 1549,
    MAGNETO_Q00_TANT_ANIM = 1550,
    MAGNETO_Q10_TANT_ANIM = 1551,
    MAGNETO_R00_THRW_ANIM = 1552,
    MAGNETO_R10_THRW_ANIM = 1553,    // guess
    MAGNETO_R11_THRW_ANIM = 1554,    // guess
    MAGNETO_R20_THRW_ANIM = 1555,    // guess
    MAGNETO_R21_THRW_ANIM = 1556,    // guess
    MAGNETO_R30_STHW_ANIM = 1557,    // guess
    MAGNETO_R31_STHW_ANIM = 1558,    // guess
    MAGNETO_T00_NTRO_ANIM = 1562,
    MAGNETO_FX_ANIM_START = 1563,
    MAGNETO_FX_ANIM_START_RESET = 1562,
    MAGNETO_ANIM_END = 1563,
    MAGNETO_ANIM_END_RESET = 1562,
    NIGHTCR_ANIM_START = 1563,
    NIGHTCR_ANIM_START_RESET = 1562,
    NIGHTCR_A00_STND_ANIM = 1563,
    NIGHTCR_A10_CRCH_ANIM = 1564,
    NIGHTCR_A20_WALK_ANIM = 1565,
    NIGHTCR_A21_WALK_ANIM = 1566,
    NIGHTCR_A22_WALK_ANIM = 1567,
    NIGHTCR_A23_WALK_ANIM = 1568,
    NIGHTCR_A24_WALK_ANIM = 1569,
    NIGHTCR_A25_WALK_ANIM = 1570,
    NIGHTCR_A26_WALK_ANIM = 1571,
    NIGHTCR_A27_WALK_ANIM = 1572,
    NIGHTCR_A40_DSHF_ANIM = 1573,
    NIGHTCR_A50_DSHB_ANIM = 1574,
    NIGHTCR_A60_STPR_ANIM = 1575,
    NIGHTCR_A70_STPL_ANIM = 1576,
    NIGHTCR_A80_SRUN_ANIM = 1577,
    NIGHTCR_B00_SRCF_ANIM = 1578,
    NIGHTCR_B10_SRCF_ANIM = 1579,
    NIGHTCR_B20_SRCF_ANIM = 1580,
    NIGHTCR_B30_SRCF_ANIM = 1581,
    NIGHTCR_B40_SRCB_ANIM = 1582,
    NIGHTCR_B50_SRCL_ANIM = 1583,
    NIGHTCR_B60_SRCL_ANIM = 1584,
    NIGHTCR_B70_SRCL_ANIM = 1585,
    NIGHTCR_B80_SRCR_ANIM = 1586,
    NIGHTCR_C00_CRCF_ANIM = 1587,
    NIGHTCR_C10_CRCF_ANIM = 1588,
    NIGHTCR_C20_CRCL_ANIM = 1589,
    NIGHTCR_C30_CRCL_ANIM = 1590,
    NIGHTCR_D00_SBLK_ANIM = 1591,
    NIGHTCR_D10_SBLK_ANIM = 1592,
    NIGHTCR_D20_ABLK_ANIM = 1593,
    NIGHTCR_E00_CBLK_ANIM = 1594,
    NIGHTCR_F00_JMPU_ANIM = 1595,
    NIGHTCR_F10_JMPF_ANIM = 1596,
    NIGHTCR_F20_JMPB_ANIM = 1597,
    NIGHTCR_F30_JMPL_ANIM = 1598,
    NIGHTCR_G00_A0_S_ANIM = 1599,
    NIGHTCR_G00_A1_S_ANIM = 1600,
    NIGHTCR_G10_A0_S_ANIM = 1601,
    NIGHTCR_G10_A1_S_ANIM = 1602,
    NIGHTCR_G10_A2_S_ANIM = 1603,
    NIGHTCR_G20_A0_S_ANIM = 1604,
    NIGHTCR_G21_A0_S_ANIM = 1605,
    NIGHTCR_G30_A0_S_ANIM = 1606,
    NIGHTCR_G31_A0_S_ANIM = 1607,
    NIGHTCR_G40_A0_S_ANIM = 1608,
    NIGHTCR_G40_A1_S_ANIM = 1609,
    NIGHTCR_G40_A2_S_ANIM = 1610,
    NIGHTCR_G50_A0_S_ANIM = 1611,
    NIGHTCR_G50_A1_S_ANIM = 1612,
    NIGHTCR_G60_A0_S_ANIM = 1613,
    NIGHTCR_G70_A0_S_ANIM = 1614,
    NIGHTCR_G70_A1_S_ANIM = 1615,
    NIGHTCR_G70_A2_S_ANIM = 1616,
    NIGHTCR_G70_A3_S_ANIM = 1617,
    NIGHTCR_H00_A0_C_ANIM = 1618,
    NIGHTCR_H01_A0_C_ANIM = 1619,
    NIGHTCR_H10_A0_C_ANIM = 1620,
    NIGHTCR_H20_A0_C_ANIM = 1621,
    NIGHTCR_H21_A0_C_ANIM = 1622,
    NIGHTCR_H30_A0_C_ANIM = 1623,
    NIGHTCR_H40_A0_C_ANIM = 1624,
    NIGHTCR_I00_A0_J_ANIM = 1625,
    NIGHTCR_I01_A0_J_ANIM = 1626,
    NIGHTCR_I10_A0_J_ANIM = 1627,
    NIGHTCR_I11_A0_J_ANIM = 1628,
    NIGHTCR_I20_A0_J_ANIM = 1629,
    NIGHTCR_I30_A0_J_ANIM = 1630,
    NIGHTCR_I31_A0_J_ANIM = 1631,
    NIGHTCR_I40_A0_J_ANIM = 1632,
    NIGHTCR_J00_GRND_ANIM = 1633,
    NIGHTCR_K10_MISC_ANIM = 1634,
    NIGHTCR_K20_MISC_ANIM = 1635,
    NIGHTCR_K30_MISC_ANIM = 1636,
    NIGHTCR_L00_SPCL_ANIM = 1637,
    NIGHTCR_L01_SPCL_ANIM = 1638,
    NIGHTCR_L10_SPCL_ANIM = 1639,
    NIGHTCR_L11_SPCL_ANIM = 1640,
    NIGHTCR_L20_SPCL_ANIM = 1641,
    NIGHTCR_L21_SPCL_ANIM = 1642,
    NIGHTCR_L40_SPCL_ANIM = 1643,
    NIGHTCR_L50_SPCL_ANIM = 1644,
    NIGHTCR_L60_SPCL_ANIM = 1645,
    NIGHTCR_L70_SPCL_ANIM = 1646,
    NIGHTCR_M00_SUPR_ANIM = 1647,
    NIGHTCR_M01_SUPR_ANIM = 1648,
    NIGHTCR_M02_SUPR_ANIM = 1649,
    NIGHTCR_M10_SUPR_ANIM = 1650,
    NIGHTCR_M11_SUPR_ANIM = 1651,
    NIGHTCR_M12_SUPR_ANIM = 1652,
    NIGHTCR_M20_SUPR_ANIM = 1653,
    NIGHTCR_M21_SUPR_ANIM = 1654,
    NIGHTCR_M22_SUPR_ANIM = 1655,
    NIGHTCR_M30_SUPR_ANIM = 1656,
    NIGHTCR_M31_SUPR_ANIM = 1657,
    NIGHTCR_M32_SUPR_ANIM = 1658,
    NIGHTCR_M33_SUPR_ANIM = 1659,
    NIGHTCR_M34_SUPR_ANIM = 1660,
    NIGHTCR_P00_CNTR_ANIM = 1661,
    NIGHTCR_P01_CNTR_ANIM = 1662,
    NIGHTCR_P02_CNTR_ANIM = 1663,
    NIGHTCR_P10_ACNT_ANIM = 1664,
    NIGHTCR_P11_ACNT_ANIM = 1665,
    NIGHTCR_P20_CNTR_ANIM = 1666,
    NIGHTCR_P30_CNTR_ANIM = 1667,
    NIGHTCR_P40_CNTR_ANIM = 1668,
    NIGHTCR_Q00_TANT_ANIM = 1669,
    NIGHTCR_Q10_TANT_ANIM = 1670,
    NIGHTCR_R00_THRW_ANIM = 1671,
    NIGHTCR_R01_ATHW_ANIM = 1672,
    NIGHTCR_R10_THRW_ANIM = 1673,
    NIGHTCR_R11_THRW_ANIM = 1674,
    NIGHTCR_R20_THRW_ANIM = 1675,
    NIGHTCR_R21_THRW_ANIM = 1676,
    NIGHTCR_R30_THRW_ANIM = 1677,
    NIGHTCR_R31_THRW_ANIM = 1678,
    NIGHTCR_R40_ATHW_ANIM = 1679,
    NIGHTCR_R41_ATHW_ANIM = 1680,
    NIGHTCR_T00_NTRO_ANIM = 1681,
    NIGHTCR_FX_ANIM_START = 1682,
    NIGHTCR_FX_ANIM_START_RESET = 1681,
    NIGHTCR_ANIM_END = 1682,
    NIGHTCR_ANIM_END_RESET = 1681,
    ROGUE_ANIM_START = 1682,
    ROGUE_ANIM_START_RESET = 1681,
    ROGUE_A00_STND_ANIM = 1682,
    ROGUE_A10_CRCH_ANIM = 1683,
    ROGUE_A20_WALK_ANIM = 1684,
    ROGUE_A21_WALK_ANIM = 1685,
    ROGUE_A22_WALK_ANIM = 1686,
    ROGUE_A23_WALK_ANIM = 1687,
    ROGUE_A24_WALK_ANIM = 1688,
    ROGUE_A25_WALK_ANIM = 1689,
    ROGUE_A26_WALK_ANIM = 1690,
    ROGUE_A27_WALK_ANIM = 1691,
    ROGUE_A40_DSHF_ANIM = 1692,
    ROGUE_A50_DSHB_ANIM = 1693,
    ROGUE_A60_STPR_ANIM = 1694,
    ROGUE_A70_STPL_ANIM = 1695,
    ROGUE_A80_SRUN_ANIM = 1696,
    ROGUE_B00_SRCF_ANIM = 1697,
    ROGUE_B10_SRCF_ANIM = 1698,
    ROGUE_B20_SRCF_ANIM = 1699,
    ROGUE_B30_SRCF_ANIM = 1700,
    ROGUE_B40_SRCB_ANIM = 1701,
    ROGUE_B50_SRCL_ANIM = 1702,
    ROGUE_B60_SRCL_ANIM = 1703,
    ROGUE_B70_SRCL_ANIM = 1704,
    ROGUE_B80_SRCR_ANIM = 1705,
    ROGUE_BLK0_STH_ANIM = 1705,    // guess
    ROGUE_BLK2_STM_ANIM = 1705,    // guess
    ROGUE_BLK4_CRL_ANIM = 1705,    // guess
    ROGUE_C00_CRCF_ANIM = 1706,
    ROGUE_C10_CRCF_ANIM = 1707,
    ROGUE_C20_CRCL_ANIM = 1708,
    ROGUE_C30_CRCL_ANIM = 1709,
    ROGUE_D00_SBLK_ANIM = 1710,
    ROGUE_D10_SBLK_ANIM = 1711,
    ROGUE_D20_ABLK_ANIM = 1712,
    ROGUE_E00_CBLK_ANIM = 1713,
    ROGUE_F00_JMPU_ANIM = 1714,
    ROGUE_F10_JMPF_ANIM = 1715,
    ROGUE_F20_JMPB_ANIM = 1716,
    ROGUE_F30_JMPL_ANIM = 1717,
    ROGUE_G00_A0_S_ANIM = 1718,
    ROGUE_G00_A1_S_ANIM = 1719,
    ROGUE_G01_A0_S_ANIM = 1720,
    ROGUE_G01_A1_S_ANIM = 1721,    // guess
    ROGUE_G01_A2_S_ANIM = 1722,    // guess
    ROGUE_G01_A3_S_ANIM = 1723,    // guess
    ROGUE_G01_A4_S_ANIM = 1724,    // guess
    ROGUE_G10_A0_S_ANIM = 1725,    // guess
    ROGUE_G10_A1_S_ANIM = 1726,    // guess
    ROGUE_G11_A0_S_ANIM = 1727,    // guess
    ROGUE_G11_A1_S_ANIM = 1728,    // guess
    ROGUE_G12_A0_S_ANIM = 1729,    // guess
    ROGUE_G20_A0_S_ANIM = 1730,    // guess
    ROGUE_G20_A1_S_ANIM = 1731,    // guess
    ROGUE_G21_A0_S_ANIM = 1732,    // guess
    ROGUE_G30_A0_S_ANIM = 1733,    // guess
    ROGUE_G30_A1_S_ANIM = 1734,    // guess
    ROGUE_G30_A2_S_ANIM = 1735,    // guess
    ROGUE_G30_A3_S_ANIM = 1736,    // guess
    ROGUE_G31_A0_S_ANIM = 1737,    // guess
    ROGUE_G31_A1_S_ANIM = 1738,    // guess
    ROGUE_H00_A0_C_ANIM = 1739,    // guess
    ROGUE_H00_A1_C_ANIM = 1740,    // guess
    ROGUE_H10_A0_C_ANIM = 1741,    // guess
    ROGUE_H11_A0_C_ANIM = 1742,    // guess
    ROGUE_H20_A0_C_ANIM = 1743,    // guess
    ROGUE_H20_A1_C_ANIM = 1744,    // guess
    ROGUE_H30_A0_C_ANIM = 1745,    // guess
    ROGUE_H31_A0_C_ANIM = 1746,    // guess
    ROGUE_H40_A0_C_ANIM = 1747,    // guess
    ROGUE_I00_A0_J_ANIM = 1748,    // guess
    ROGUE_I10_A0_J_ANIM = 1749,    // guess
    ROGUE_I20_A0_J_ANIM = 1750,    // guess
    ROGUE_I20_A1_J_ANIM = 1751,    // guess
    ROGUE_I30_A0_J_ANIM = 1751,    // guess
    ROGUE_I31_A0_J_ANIM = 1751,    // guess
    ROGUE_J00_GRND_ANIM = 1752,
    ROGUE_K00_MISC_ANIM = 1753,    // guess
    ROGUE_K01_MISC_ANIM = 1754,    // guess
    ROGUE_K10_MISC_ANIM = 1755,    // guess
    ROGUE_K11_MISC_ANIM = 1756,    // guess
    ROGUE_KBE_MISC_ANIM = 1757,    // guess
    ROGUE_KBI_MISC_ANIM = 1758,    // guess
    ROGUE_KBL_MISC_ANIM = 1758,    // guess
    ROGUE_KCY_MISC_ANIM = 1759,
    ROGUE_KDP_MISC_ANIM = 1760,
    ROGUE_KFO_MISC_ANIM = 1761,
    ROGUE_KGA_MISC_ANIM = 1762,
    ROGUE_KHA_MISC_ANIM = 1763,
    ROGUE_KJU_MISC_ANIM = 1764,
    ROGUE_KM1_MISC_ANIM = 1766,
    ROGUE_KM2_MISC_ANIM = 1767,
    ROGUE_KMA_MISC_ANIM = 1768,
    ROGUE_KN1_MISC_ANIM = 1769,
    ROGUE_KN2_MISC_ANIM = 1770,
    ROGUE_KP1_MISC_ANIM = 1771,
    ROGUE_KP2_MISC_ANIM = 1772,
    ROGUE_KPA_MISC_ANIM = 1773,
    ROGUE_KPH_MISC_ANIM = 1774,
    ROGUE_KSA_MISC_ANIM = 1776,
    ROGUE_KST_MISC_ANIM = 1779,
    ROGUE_KTO_MISC_ANIM = 1780,
    ROGUE_KWO_MISC_ANIM = 1781,
    ROGUE_L00_SPCL_ANIM = 1782,
    ROGUE_L01_SPCL_ANIM = 1783,
    ROGUE_L02_SPCL_ANIM = 1784,
    ROGUE_L10_SPCL_ANIM = 1785,
    ROGUE_L20_SPCL_ANIM = 1786,
    ROGUE_L30_SPCL_ANIM = 1787,
    ROGUE_L40_SPCL_ANIM = 1788,
    ROGUE_L50_SPCL_ANIM = 1789,
    ROGUE_M00_SUPR_ANIM = 1790,
    ROGUE_M01_SUPR_ANIM = 1791,
    ROGUE_M02_SUPR_ANIM = 1792,
    ROGUE_M10_SUPR_ANIM = 1793,
    ROGUE_M11_SUPR_ANIM = 1794,
    ROGUE_M12_SUPR_ANIM = 1795,
    ROGUE_M20_SUPR_ANIM = 1796,
    ROGUE_M21_SUPR_ANIM = 1797,
    ROGUE_M30_SUPR_ANIM = 1798,
    ROGUE_M31_SUPR_ANIM = 1799,
    ROGUE_M32_SUPR_ANIM = 1800,
    ROGUE_N00_ASPC_ANIM = 1801,
    ROGUE_N10_ASPC_ANIM = 1802,
    ROGUE_N20_ASPC_ANIM = 1803,
    ROGUE_N21_ASPC_ANIM = 1804,
    ROGUE_N22_ASPC_ANIM = 1805,
    ROGUE_N30_ASPC_ANIM = 1806,
    ROGUE_O00_ASUP_ANIM = 1807,
    ROGUE_P00_CNTR_ANIM = 1808,
    ROGUE_P01_CNTR_ANIM = 1809,
    ROGUE_P02_CNTR_ANIM = 1810,
    ROGUE_P10_ACNT_ANIM = 1811,
    ROGUE_P11_ACNT_ANIM = 1812,
    ROGUE_P20_CNTR_ANIM = 1813,
    ROGUE_P30_CNTR_ANIM = 1814,
    ROGUE_P40_CNTR_ANIM = 1815,
    ROGUE_Q00_TANT_ANIM = 1816,
    ROGUE_Q10_TANT_ANIM = 1817,
    ROGUE_R00_THRW_ANIM = 1818,
    ROGUE_R01_ATHW_ANIM = 1819,
    ROGUE_R10_THRW_ANIM = 1820,    // guess
    ROGUE_R11_THRW_ANIM = 1821,    // guess
    ROGUE_R20_THRW_ANIM = 1822,    // guess
    ROGUE_R21_THRW_ANIM = 1823,    // guess
    ROGUE_R30_THRW_ANIM = 1824,    // guess
    ROGUE_R31_THRW_ANIM = 1825,    // guess
    ROGUE_SL70_CNT_ANIM = 1825,    // guess
    ROGUE_SL71_CNT_ANIM = 1825,    // guess
    ROGUE_T00_NTRO_ANIM = 1826,
    ROGUE_FX_ANIM_START = 1827,
    ROGUE_FX_ANIM_START_RESET = 1826,
    ROGUE_ANIM_END = 1827,
    ROGUE_ANIM_END_RESET = 1826,
    FORGE_ANIM_START = 1827,
    FORGE_ANIM_START_RESET = 1826,
    FORGE_A00_STND_ANIM = 1827,
    FORGE_A10_CRCH_ANIM = 1828,
    FORGE_A20_WALK_ANIM = 1829,
    FORGE_A21_WALK_ANIM = 1830,
    FORGE_A22_WALK_ANIM = 1831,
    FORGE_A23_WALK_ANIM = 1832,
    FORGE_A24_WALK_ANIM = 1833,
    FORGE_A25_WALK_ANIM = 1834,
    FORGE_A26_WALK_ANIM = 1835,
    FORGE_A27_WALK_ANIM = 1836,
    FORGE_A28_WALK_ANIM = 1837,
    FORGE_A40_DSHF_ANIM = 1838,
    FORGE_A50_DSHB_ANIM = 1839,
    FORGE_A60_STPR_ANIM = 1840,
    FORGE_A70_STPL_ANIM = 1841,
    FORGE_A80_SRUN_ANIM = 1842,
    FORGE_AB0_ALST_ANIM = 1843,
    FORGE_AB1_ALST_ANIM = 1844,
    FORGE_AB2_ALST_ANIM = 1845,
    FORGE_AB3_ALST_ANIM = 1846,
    FORGE_AB4_ALST_ANIM = 1847,
    FORGE_B00_SRCF_ANIM = 1848,
    FORGE_B10_SRCF_ANIM = 1849,
    FORGE_B20_SRCF_ANIM = 1850,
    FORGE_B30_SRCF_ANIM = 1851,
    FORGE_B40_SRCB_ANIM = 1852,
    FORGE_B50_SRCL_ANIM = 1853,
    FORGE_B60_SRCL_ANIM = 1854,
    FORGE_B70_SRCL_ANIM = 1855,
    FORGE_B80_SRCR_ANIM = 1856,
    FORGE_C00_CRCF_ANIM = 1857,
    FORGE_C10_CRCF_ANIM = 1858,
    FORGE_C20_CRCL_ANIM = 1859,
    FORGE_C30_CRCL_ANIM = 1860,
    FORGE_D00_SBLK_ANIM = 1861,
    FORGE_D10_SBLK_ANIM = 1862,
    FORGE_D20_ABLK_ANIM = 1863,
    FORGE_E00_CBLK_ANIM = 1864,
    FORGE_F00_JMPU_ANIM = 1865,
    FORGE_F10_JMPF_ANIM = 1866,
    FORGE_F20_JMPB_ANIM = 1867,
    FORGE_F30_JMPL_ANIM = 1868,
    FORGE_G00_A0_S_ANIM = 1869,
    FORGE_G01_A0_S_ANIM = 1870,
    FORGE_G01_A1_S_ANIM = 1871,
    FORGE_G01_A2_S_ANIM = 1872,
    FORGE_G01_A3_S_ANIM = 1873,
    FORGE_G01_A4_S_ANIM = 1874,
    FORGE_G10_A0_S_ANIM = 1875,
    FORGE_G10_A1_S_ANIM = 1876,
    FORGE_G11_A0_S_ANIM = 1877,
    FORGE_G20_A0_S_ANIM = 1878,
    FORGE_G21_A0_S_ANIM = 1879,
    FORGE_G21_A1_S_ANIM = 1880,
    FORGE_G21_A2_S_ANIM = 1881,
    FORGE_G22_A0_S_ANIM = 1882,
    FORGE_G22_A1_S_ANIM = 1883,
    FORGE_G22_A2_S_ANIM = 1884,
    FORGE_G30_A0_S_ANIM = 1885,
    FORGE_G31_A0_S_ANIM = 1886,
    FORGE_G31_A1_S_ANIM = 1887,
    FORGE_G31_A2_S_ANIM = 1888,
    FORGE_G40_A0_S_ANIM = 1889,
    FORGE_H00_A0_C_ANIM = 1890,
    FORGE_H00_A1_C_ANIM = 1891,
    FORGE_H10_A0_C_ANIM = 1892,
    FORGE_H20_A0_C_ANIM = 1893,
    FORGE_H20_A1_C_ANIM = 1894,
    FORGE_H30_A0_C_ANIM = 1895,
    FORGE_H40_A0_C_ANIM = 1896,
    FORGE_I00_A0_J_ANIM = 1897,
    FORGE_I00_A1_J_ANIM = 1898,
    FORGE_I10_A0_J_ANIM = 1899,
    FORGE_I11_A0_J_ANIM = 1900,
    FORGE_I20_A1_J_ANIM = 1901,
    FORGE_I30_A0_J_ANIM = 1902,
    FORGE_J00_GRND_ANIM = 1903,
    FORGE_K00_MISC_ANIM = 1904,    // guess
    FORGE_L00_SPCL_ANIM = 1905,    // guess
    FORGE_L02_SPCL_ANIM = 1906,    // guess
    FORGE_L03_SPCL_ANIM = 1907,    // guess
    FORGE_L04_SPCL_ANIM = 1908,    // guess
    FORGE_L05_SPCL_ANIM = 1909,    // guess
    FORGE_L10_SPCL_ANIM = 1910,    // guess
    FORGE_L40_SPCL_ANIM = 1911,    // guess
    FORGE_L60_SPCL_ANIM = 1912,    // guess
    FORGE_L61_SPCL_ANIM = 1913,    // guess
    FORGE_L62_SPCL_ANIM = 1914,    // guess
    FORGE_L63_SPCL_ANIM = 1915,    // guess
    FORGE_L64_SPCL_ANIM = 1916,    // guess
    FORGE_L65_SPCL_ANIM = 1917,    // guess
    FORGE_L66_SPCL_ANIM = 1918,    // guess
    FORGE_L67_SPCL_ANIM = 1919,    // guess
    FORGE_L68_SPCL_ANIM = 1920,    // guess
    FORGE_L70_SPCL_ANIM = 1921,    // guess
    FORGE_L71_SPCL_ANIM = 1922,    // guess
    FORGE_L80_MISC_ANIM = 1923,    // guess
    FORGE_L80_SPCL_ANIM = 1924,    // guess
    FORGE_L81_SPCL_ANIM = 1925,    // guess
    FORGE_M00_SUPR_ANIM = 1926,    // guess
    FORGE_M01_SUPR_ANIM = 1927,    // guess
    FORGE_M10_SUPR_ANIM = 1928,    // guess
    FORGE_M20_SUPR_ANIM = 1929,    // guess
    FORGE_M30_SUPR_ANIM = 1930,    // guess
    FORGE_N00_ASPC_ANIM = 1931,    // guess
    FORGE_O00_ASUP_ANIM = 1932,    // guess
    FORGE_P00_CNTR_ANIM = 1932,    // guess
    FORGE_P01_CNTR_ANIM = 1933,
    FORGE_P02_CNTR_ANIM = 1934,
    FORGE_P10_ACNT_ANIM = 1935,
    FORGE_P11_ACNT_ANIM = 1936,
    FORGE_P20_CNTR_ANIM = 1937,
    FORGE_P30_CNTR_ANIM = 1938,
    FORGE_P40_CNTR_ANIM = 1939,
    FORGE_Q00_TANT_ANIM = 1940,
    FORGE_Q10_TANT_ANIM = 1941,
    FORGE_R00_THRW_ANIM = 1942,
    FORGE_R01_ATHW_ANIM = 1943,
    FORGE_R01_THRW_ANIM = 1944,    // guess
    FORGE_R10_THRW_ANIM = 1945,    // guess
    FORGE_R11_THRW_ANIM = 1946,    // guess
    FORGE_R20_THRW_ANIM = 1947,    // guess
    FORGE_R21_THRW_ANIM = 1948,    // guess
    FORGE_R30_THRW_ANIM = 1949,    // guess
    FORGE_R31_THRW_ANIM = 1950,    // guess
    FORGE_R40_ATHW_ANIM = 1951,    // guess
    FORGE_R40_THRW_ANIM = 1952,    // guess
    FORGE_R41_ATHW_ANIM = 1952,    // guess
    FORGE_R50_THRW_ANIM = 1952,    // guess
    FORGE_R51_ATHW_ANIM = 1952,    // guess
    FORGE_R51_THRW_ANIM = 1952,    // guess
    FORGE_T00_NTRO_ANIM = 1953,
    FORGE_FX_ANIM_START = 1954,
    FORGE_FX_ANIM_START_RESET = 1953,
    FORGE_ANIM_END = 1954,
    FORGE_ANIM_END_RESET = 1953,
    JUGGERN_ANIM_START = 1954,
    JUGGERN_ANIM_START_RESET = 1953,
    JUGGERN_A00_STND_ANIM = 1954,
    JUGGERN_A10_CRCH_ANIM = 1955,
    JUGGERN_A20_WALK_ANIM = 1956,
    JUGGERN_A21_WALK_ANIM = 1957,
    JUGGERN_A22_WALK_ANIM = 1958,
    JUGGERN_A23_WALK_ANIM = 1959,
    JUGGERN_A24_WALK_ANIM = 1960,
    JUGGERN_A25_WALK_ANIM = 1961,
    JUGGERN_A26_WALK_ANIM = 1962,
    JUGGERN_A27_WALK_ANIM = 1963,
    JUGGERN_A40_DSHF_ANIM = 1964,
    JUGGERN_A50_DSHB_ANIM = 1965,
    JUGGERN_A60_STPR_ANIM = 1966,
    JUGGERN_A70_STPL_ANIM = 1967,
    JUGGERN_A80_SRUN_ANIM = 1968,
    JUGGERN_B00_SRCF_ANIM = 1969,
    JUGGERN_B10_SRCF_ANIM = 1970,
    JUGGERN_B20_SRCF_ANIM = 1971,
    JUGGERN_B30_SRCF_ANIM = 1972,
    JUGGERN_B40_SRCB_ANIM = 1973,
    JUGGERN_B50_SRCL_ANIM = 1974,
    JUGGERN_B60_SRCL_ANIM = 1975,
    JUGGERN_B70_SRCL_ANIM = 1976,
    JUGGERN_B80_SRCR_ANIM = 1977,
    JUGGERN_C00_CRCF_ANIM = 1978,
    JUGGERN_C10_CRCF_ANIM = 1979,
    JUGGERN_C20_CRCL_ANIM = 1980,
    JUGGERN_C30_CRCL_ANIM = 1981,
    JUGGERN_D00_SBLK_ANIM = 1982,
    JUGGERN_D10_SBLK_ANIM = 1983,
    JUGGERN_D20_ABLK_ANIM = 1984,
    JUGGERN_E00_CBLK_ANIM = 1985,
    JUGGERN_F00_JMPU_ANIM = 1986,
    JUGGERN_F10_JMPF_ANIM = 1987,
    JUGGERN_F20_JMPB_ANIM = 1988,
    JUGGERN_F30_JMPL_ANIM = 1989,
    JUGGERN_G00_A0_S_ANIM = 1990,
    JUGGERN_G00_A1_S_ANIM = 1991,
    JUGGERN_G01_A0_S_ANIM = 1992,
    JUGGERN_G01_A1_S_ANIM = 1993,
    JUGGERN_G01_A2_S_ANIM = 1994,
    JUGGERN_G01_A3_S_ANIM = 1995,
    JUGGERN_G01_A4_S_ANIM = 1996,
    JUGGERN_G10_A0_S_ANIM = 1997,
    JUGGERN_G10_A1_S_ANIM = 1998,
    JUGGERN_G11_A0_S_ANIM = 1999,
    JUGGERN_G20_A0_S_ANIM = 2000,
    JUGGERN_G21_A0_S_ANIM = 2001,
    JUGGERN_G21_A1_S_ANIM = 2002,
    JUGGERN_G21_A2_S_ANIM = 2003,
    JUGGERN_G30_A0_S_ANIM = 2004,
    JUGGERN_G30_A1_S_ANIM = 2005,
    JUGGERN_H00_A0_C_ANIM = 2006,
    JUGGERN_H10_A0_C_ANIM = 2007,
    JUGGERN_H10_A1_C_ANIM = 2008,
    JUGGERN_H20_A0_C_ANIM = 2009,
    JUGGERN_H20_A1_C_ANIM = 2010,
    JUGGERN_H30_A0_C_ANIM = 2011,
    JUGGERN_H40_A0_C_ANIM = 2012,
    JUGGERN_I00_A0_J_ANIM = 2013,
    JUGGERN_I00_A1_J_ANIM = 2014,
    JUGGERN_I10_A0_J_ANIM = 2015,
    JUGGERN_I11_A0_J_ANIM = 2016,
    JUGGERN_I20_A0_J_ANIM = 2017,
    JUGGERN_I20_A1_J_ANIM = 2018,
    JUGGERN_I30_A0_J_ANIM = 2019,
    JUGGERN_J00_GRND_ANIM = 2020,
    JUGGERN_L00_SPCL_ANIM = 2021,    // guess
    JUGGERN_L10_SPCL_ANIM = 2022,    // guess
    JUGGERN_L11_SPCL_ANIM = 2023,    // guess
    JUGGERN_L20_SPCL_ANIM = 2024,    // guess
    JUGGERN_L30_SPCL_ANIM = 2025,    // guess
    JUGGERN_L40_SPCL_ANIM = 2026,    // guess
    JUGGERN_L41_SPCL_ANIM = 2027,    // guess
    JUGGERN_L50_SPCL_ANIM = 2028,    // guess
    JUGGERN_L51_SPCL_ANIM = 2029,    // guess
    JUGGERN_L52_SPCL_ANIM = 2030,    // guess
    JUGGERN_L60_SPCL_ANIM = 2031,    // guess
    JUGGERN_L61_SPCL_ANIM = 2032,    // guess
    JUGGERN_L62_SPCL_ANIM = 2033,    // guess
    JUGGERN_M00_SUPR_ANIM = 2034,    // guess
    JUGGERN_M01_SUPR_ANIM = 2035,    // guess
    JUGGERN_M10_SUPR_ANIM = 2036,    // guess
    JUGGERN_M20_SUPR_ANIM = 2037,    // guess
    JUGGERN_M30_SUPR_ANIM = 2038,    // guess
    JUGGERN_M40_SUPR_ANIM = 2039,    // guess
    JUGGERN_M41_SUPR_ANIM = 2040,    // guess
    JUGGERN_M42_SUPR_ANIM = 2041,    // guess
    JUGGERN_M43_SUPR_ANIM = 2042,    // guess
    JUGGERN_M44_SUPR_ANIM = 2043,    // guess
    JUGGERN_M45_SUPR_ANIM = 2044,    // guess
    JUGGERN_N00_ASPC_ANIM = 2045,    // guess
    JUGGERN_O00_ASUP_ANIM = 2046,    // guess
    JUGGERN_P00_CNTR_ANIM = 2047,    // guess
    JUGGERN_P01_CNTR_ANIM = 2049,
    JUGGERN_P02_CNTR_ANIM = 2050,
    JUGGERN_P10_ACNT_ANIM = 2051,
    JUGGERN_P11_ACNT_ANIM = 2052,
    JUGGERN_P20_CNTR_ANIM = 2053,
    JUGGERN_P30_CNTR_ANIM = 2054,
    JUGGERN_P40_CNTR_ANIM = 2055,
    JUGGERN_Q00_TANT_ANIM = 2056,
    JUGGERN_Q10_TANT_ANIM = 2057,
    JUGGERN_R00_THRW_ANIM = 2058,
    JUGGERN_R01_ATHW_ANIM = 2059,
    JUGGERN_R10_THRW_ANIM = 2060,
    JUGGERN_R11_THRW_ANIM = 2061,
    JUGGERN_R20_THRW_ANIM = 2062,
    JUGGERN_R21_THRW_ANIM = 2063,
    JUGGERN_R30_ATHW_ANIM = 2064,
    JUGGERN_R31_ATHW_ANIM = 2065,
    JUGGERN_SLA0_CNT_ANIM = 2066,
    JUGGERN_SLA1_CNT_ANIM = 2067,
    JUGGERN_SLB0_CNT_ANIM = 2068,
    JUGGERN_SLB1_CNT_ANIM = 2069,
    JUGGERN_T00_NTRO_ANIM = 2070,
    JUGGERN_FX_ANIM_START = 2071,
    JUGGERN_FX_ANIM_START_RESET = 2070,
    JUGGERN_ANIM_END = 2071,
    JUGGERN_ANIM_END_RESET = 2070,
    PSYLOCK_ANIM_START = 2071,
    PSYLOCK_ANIM_START_RESET = 2070,
    PSYLOCK_A00_STND_ANIM = 2071,
    PSYLOCK_A10_CRCH_ANIM = 2072,
    PSYLOCK_A20_WALK_ANIM = 2073,
    PSYLOCK_A21_WALK_ANIM = 2074,
    PSYLOCK_A22_WALK_ANIM = 2075,
    PSYLOCK_A23_WALK_ANIM = 2076,
    PSYLOCK_A24_WALK_ANIM = 2077,
    PSYLOCK_A25_WALK_ANIM = 2078,
    PSYLOCK_A26_WALK_ANIM = 2079,
    PSYLOCK_A27_WALK_ANIM = 2080,
    PSYLOCK_A40_DSHF_ANIM = 2081,
    PSYLOCK_A50_DSHB_ANIM = 2082,
    PSYLOCK_A60_STPR_ANIM = 2083,
    PSYLOCK_A70_STPL_ANIM = 2084,
    PSYLOCK_A80_SRUN_ANIM = 2085,
    PSYLOCK_B00_SRCF_ANIM = 2086,
    PSYLOCK_B10_SRCF_ANIM = 2087,
    PSYLOCK_B20_SRCF_ANIM = 2088,
    PSYLOCK_B30_SRCF_ANIM = 2089,
    PSYLOCK_B40_SRCB_ANIM = 2090,
    PSYLOCK_B50_SRCL_ANIM = 2091,
    PSYLOCK_B60_SRCL_ANIM = 2092,
    PSYLOCK_B70_SRCL_ANIM = 2093,
    PSYLOCK_B80_SRCR_ANIM = 2094,
    PSYLOCK_C00_CRCF_ANIM = 2095,
    PSYLOCK_C10_CRCF_ANIM = 2096,
    PSYLOCK_C20_CRCL_ANIM = 2097,
    PSYLOCK_C30_CRCL_ANIM = 2098,
    PSYLOCK_D00_SBLK_ANIM = 2099,
    PSYLOCK_D10_SBLK_ANIM = 2100,
    PSYLOCK_D20_ABLK_ANIM = 2101,
    PSYLOCK_E00_CBLK_ANIM = 2102,
    PSYLOCK_F00_JMPU_ANIM = 2103,
    PSYLOCK_F10_JMPF_ANIM = 2104,
    PSYLOCK_F20_JMPB_ANIM = 2105,
    PSYLOCK_F30_JMPL_ANIM = 2106,
    PSYLOCK_G00_A0_S_ANIM = 2107,
    PSYLOCK_G01_A0_S_ANIM = 2108,
    PSYLOCK_G02_A0_S_ANIM = 2109,
    PSYLOCK_G03_A0_S_ANIM = 2110,
    PSYLOCK_G10_A0_S_ANIM = 2111,
    PSYLOCK_G10_A1_S_ANIM = 2112,
    PSYLOCK_G10_A2_S_ANIM = 2113,
    PSYLOCK_G11_A0_S_ANIM = 2114,
    PSYLOCK_G11_A1_S_ANIM = 2115,
    PSYLOCK_G11_A2_S_ANIM = 2116,
    PSYLOCK_G11_A3_S_ANIM = 2117,
    PSYLOCK_G12_A0_S_ANIM = 2118,
    PSYLOCK_G12_A1_S_ANIM = 2119,
    PSYLOCK_G12_A2_S_ANIM = 2120,
    PSYLOCK_G12_A3_S_ANIM = 2121,
    PSYLOCK_G12_A4_S_ANIM = 2122,
    PSYLOCK_G13_A0_S_ANIM = 2123,
    PSYLOCK_G13_A1_S_ANIM = 2124,
    PSYLOCK_G13_A2_S_ANIM = 2125,
    PSYLOCK_G13_A3_S_ANIM = 2126,
    PSYLOCK_G20_A0_S_ANIM = 2127,
    PSYLOCK_G21_A0_S_ANIM = 2128,
    PSYLOCK_G30_A0_S_ANIM = 2129,
    PSYLOCK_G31_A0_S_ANIM = 2130,
    PSYLOCK_G40_A0_S_ANIM = 2131,
    PSYLOCK_H00_A0_C_ANIM = 2132,
    PSYLOCK_H00_A1_C_ANIM = 2133,
    PSYLOCK_H01_A0_C_ANIM = 2134,
    PSYLOCK_H10_A0_C_ANIM = 2135,
    PSYLOCK_H20_A0_C_ANIM = 2136,
    PSYLOCK_H20_A1_C_ANIM = 2137,
    PSYLOCK_H30_A0_C_ANIM = 2138,
    PSYLOCK_H40_A0_C_ANIM = 2139,
    PSYLOCK_I00_A0_J_ANIM = 2140,
    PSYLOCK_I00_A1_J_ANIM = 2141,
    PSYLOCK_I01_A0_J_ANIM = 2142,
    PSYLOCK_I10_A0_J_ANIM = 2143,
    PSYLOCK_I11_A0_J_ANIM = 2144,
    PSYLOCK_I20_A0_J_ANIM = 2145,
    PSYLOCK_I20_A1_J_ANIM = 2146,
    PSYLOCK_I30_A0_J_ANIM = 2147,
    PSYLOCK_I31_A0_J_ANIM = 2148,
    PSYLOCK_J00_GRND_ANIM = 2149,
    PSYLOCK_K10_MISC_ANIM = 2150,    // guess
    PSYLOCK_K20_MISC_ANIM = 2151,    // guess
    PSYLOCK_K21_MISC_ANIM = 2152,    // guess
    PSYLOCK_K30_MISC_ANIM = 2153,    // guess
    PSYLOCK_K40_MISC_ANIM = 2154,    // guess
    PSYLOCK_L10_SPCL_ANIM = 2155,    // guess
    PSYLOCK_L14_SPCL_ANIM = 2156,    // guess
    PSYLOCK_L15_SPCL_ANIM = 2157,    // guess
    PSYLOCK_L20_SPCL_ANIM = 2158,    // guess
    PSYLOCK_L21_SPCL_ANIM = 2159,    // guess
    PSYLOCK_L22_SPCL_ANIM = 2160,    // guess
    PSYLOCK_L30_SPCL_ANIM = 2161,    // guess
    PSYLOCK_L40_SPCL_ANIM = 2162,    // guess
    PSYLOCK_L41_SPCL_ANIM = 2163,    // guess
    PSYLOCK_L50_SPCL_ANIM = 2164,    // guess
    PSYLOCK_M00_SUPR_ANIM = 2165,    // guess
    PSYLOCK_M01_SUPR_ANIM = 2166,    // guess
    PSYLOCK_M10_SUPR_ANIM = 2167,    // guess
    PSYLOCK_M11_SUPR_ANIM = 2168,    // guess
    PSYLOCK_M30_SUPR_ANIM = 2169,    // guess
    PSYLOCK_M31_SUPR_ANIM = 2170,    // guess
    PSYLOCK_M32_SUPR_ANIM = 2171,    // guess
    PSYLOCK_M40_SUPR_ANIM = 2172,    // guess
    PSYLOCK_N00_ASPC_ANIM = 2173,    // guess
    PSYLOCK_O00_ASUP_ANIM = 2174,    // guess
    PSYLOCK_P00_CNTR_ANIM = 2175,    // guess
    PSYLOCK_P01_CNTR_ANIM = 2177,
    PSYLOCK_P02_CNTR_ANIM = 2178,
    PSYLOCK_P10_ACNT_ANIM = 2179,
    PSYLOCK_P11_ACNT_ANIM = 2180,
    PSYLOCK_P20_CNTR_ANIM = 2181,
    PSYLOCK_P30_CNTR_ANIM = 2182,
    PSYLOCK_P40_CNTR_ANIM = 2183,
    PSYLOCK_Q00_TANT_ANIM = 2184,
    PSYLOCK_Q10_TANT_ANIM = 2185,
    PSYLOCK_R00_THRW_ANIM = 2186,
    PSYLOCK_R01_ATHW_ANIM = 2187,
    PSYLOCK_R20_THRW_ANIM = 2188,
    PSYLOCK_R21_THRW_ANIM = 2189,
    PSYLOCK_R30_ATHW_ANIM = 2190,
    PSYLOCK_R31_ATHW_ANIM = 2191,
    PSYLOCK_R40_THRW_ANIM = 2192,
    PSYLOCK_R41_THRW_ANIM = 2193,
    PSYLOCK_T00_NTRO_ANIM = 2194,
    PSYLOCK_FX_ANIM_START = 2195,
    PSYLOCK_FX_ANIM_START_RESET = 2194,
    PSYLOCK_ANIM_END = 2195,
    PSYLOCK_ANIM_END_RESET = 2194,
    HAVOK_ANIM_START = 2195,
    HAVOK_ANIM_START_RESET = 2194,
    HAVOK_A00_STND_ANIM = 2195,
    HAVOK_A01_STND_ANIM = 2196,
    HAVOK_A02_STND_ANIM = 2197,
    HAVOK_A03_STND_ANIM = 2198,
    HAVOK_A10_CRCH_ANIM = 2199,
    HAVOK_A20_WALK_ANIM = 2200,    // guess
    HAVOK_A21_WALK_ANIM = 2201,    // guess
    HAVOK_A22_WALK_ANIM = 2202,    // guess
    HAVOK_A23_WALK_ANIM = 2203,    // guess
    HAVOK_A24_WALK_ANIM = 2204,    // guess
    HAVOK_A25_WALK_ANIM = 2205,    // guess
    HAVOK_A26_WALK_ANIM = 2206,    // guess
    HAVOK_A27_WALK_ANIM = 2207,    // guess
    HAVOK_A30_WLKB_ANIM = 2208,    // guess
    HAVOK_A40_DSHF_ANIM = 2209,    // guess
    HAVOK_A50_DSHB_ANIM = 2210,    // guess
    HAVOK_A60_STPR_ANIM = 2211,    // guess
    HAVOK_A70_STPL_ANIM = 2211,    // guess
    HAVOK_A80_SRUN_ANIM = 2212,
    HAVOK_AG0_CRDF_ANIM = 2212,    // guess
    HAVOK_AH0_CRDB_ANIM = 2212,    // guess
    HAVOK_B00_SRCF_ANIM = 2213,
    HAVOK_B10_SRCF_ANIM = 2214,
    HAVOK_B20_SRCF_ANIM = 2215,
    HAVOK_B30_SRCF_ANIM = 2216,
    HAVOK_B40_SRCB_ANIM = 2217,
    HAVOK_B50_SRCL_ANIM = 2218,
    HAVOK_B60_SRCL_ANIM = 2219,
    HAVOK_B70_SRCL_ANIM = 2220,
    HAVOK_B80_SRCR_ANIM = 2221,
    HAVOK_C00_CRCF_ANIM = 2222,
    HAVOK_C10_CRCF_ANIM = 2223,
    HAVOK_C20_CRCL_ANIM = 2224,
    HAVOK_C30_CRCL_ANIM = 2225,
    HAVOK_D00_SBLK_ANIM = 2226,
    HAVOK_D10_SBLK_ANIM = 2227,
    HAVOK_D20_ABLK_ANIM = 2228,
    HAVOK_E00_CBLK_ANIM = 2229,
    HAVOK_F00_JMPU_ANIM = 2230,
    HAVOK_F10_JMPF_ANIM = 2231,
    HAVOK_F20_JMPB_ANIM = 2232,
    HAVOK_F30_JMPL_ANIM = 2233,
    HAVOK_G00_A0_S_ANIM = 2234,    // guess
    HAVOK_G01_A0_S_ANIM = 2235,    // guess
    HAVOK_G02_A0_S_ANIM = 2236,    // guess
    HAVOK_G02_A1_S_ANIM = 2237,    // guess
    HAVOK_G02_A2_S_ANIM = 2238,    // guess
    HAVOK_G02_A3_S_ANIM = 2239,    // guess
    HAVOK_G02_A5_S_ANIM = 2240,    // guess
    HAVOK_G02_A6_S_ANIM = 2241,    // guess
    HAVOK_G10_A0_S_ANIM = 2242,    // guess
    HAVOK_G10_A1_S_ANIM = 2243,    // guess
    HAVOK_G10_A2_S_ANIM = 2244,    // guess
    HAVOK_G11_A0_S_ANIM = 2245,    // guess
    HAVOK_G11_A1_S_ANIM = 2246,    // guess
    HAVOK_G12_A0_S_ANIM = 2247,    // guess
    HAVOK_G20_A0_S_ANIM = 2248,    // guess
    HAVOK_G21_A0_S_ANIM = 2249,    // guess
    HAVOK_G21_A1_S_ANIM = 2250,    // guess
    HAVOK_G30_A0_S_ANIM = 2251,    // guess
    HAVOK_G30_A1_S_ANIM = 2252,    // guess
    HAVOK_G31_A0_S_ANIM = 2253,    // guess
    HAVOK_G31_A1_S_ANIM = 2254,    // guess
    HAVOK_G33_A0_S_ANIM = 2255,    // guess
    HAVOK_G34_A0_S_ANIM = 2256,    // guess
    HAVOK_G35_A0_S_ANIM = 2257,    // guess
    HAVOK_G35_A1_S_ANIM = 2258,    // guess
    HAVOK_G35_A2_S_ANIM = 2259,    // guess
    HAVOK_H00_A0_C_ANIM = 2260,    // guess
    HAVOK_H00_A1_C_ANIM = 2261,    // guess
    HAVOK_H10_A0_C_ANIM = 2262,    // guess
    HAVOK_H11_A0_C_ANIM = 2263,    // guess
    HAVOK_H20_A0_C_ANIM = 2264,    // guess
    HAVOK_H21_A0_C_ANIM = 2265,    // guess
    HAVOK_H30_A0_C_ANIM = 2266,    // guess
    HAVOK_H40_A0_C_ANIM = 2267,    // guess
    HAVOK_H41_A0_C_ANIM = 2268,    // guess
    HAVOK_H41_A1_S_ANIM = 2269,    // guess
    HAVOK_H41_A2_S_ANIM = 2270,    // guess
    HAVOK_H41_A3_S_ANIM = 2271,    // guess
    HAVOK_I00_A0_J_ANIM = 2272,    // guess
    HAVOK_I00_A1_J_ANIM = 2273,    // guess
    HAVOK_I10_A0_J_ANIM = 2274,    // guess
    HAVOK_I11_A0_J_ANIM = 2275,    // guess
    HAVOK_I20_A0_J_ANIM = 2275,    // guess
    HAVOK_I20_A1_J_ANIM = 2275,    // guess
    HAVOK_I30_A0_J_ANIM = 2275,    // guess
    HAVOK_I31_A0_J_ANIM = 2275,    // guess
    HAVOK_J00_GRND_ANIM = 2276,
    HAVOK_K00_MISC_ANIM = 2277,    // guess
    HAVOK_K01_MISC_ANIM = 2278,    // guess
    HAVOK_K02_MISC_ANIM = 2279,    // guess
    HAVOK_K10_MISC_ANIM = 2280,    // guess
    HAVOK_K20_MISC_ANIM = 2281,    // guess
    HAVOK_K30_MISC_ANIM = 2282,    // guess
    HAVOK_K31_MISC_ANIM = 2283,    // guess
    HAVOK_K40_MISC_ANIM = 2284,    // guess
    HAVOK_K41_MISC_ANIM = 2285,    // guess
    HAVOK_K50_MISC_ANIM = 2286,    // guess
    HAVOK_K60_MISC_ANIM = 2287,    // guess
    HAVOK_K61_MISC_ANIM = 2288,    // guess
    HAVOK_L00_SPCL_ANIM = 2289,    // guess
    HAVOK_L10_SPCL_ANIM = 2290,    // guess
    HAVOK_L20_SPCL_ANIM = 2291,    // guess
    HAVOK_L30_SPCL_ANIM = 2292,    // guess
    HAVOK_L40_SPCL_ANIM = 2293,    // guess
    HAVOK_L50_SPCL_ANIM = 2294,    // guess
    HAVOK_M00_SUPR_ANIM = 2295,    // guess
    HAVOK_M10_SUPR_ANIM = 2296,    // guess
    HAVOK_M11_SUPR_ANIM = 2297,    // guess
    HAVOK_M20_SUPR_ANIM = 2298,    // guess
    HAVOK_M30_SUPR_ANIM = 2299,    // guess
    HAVOK_M31_SUPR_ANIM = 2300,    // guess
    HAVOK_N00_ASPC_ANIM = 2300,    // guess
    HAVOK_N10_ASPC_ANIM = 2300,    // guess
    HAVOK_O00_ASUP_ANIM = 2300,    // guess
    HAVOK_P00_CNTR_ANIM = 2300,    // guess
    HAVOK_P01_CNTR_ANIM = 2301,
    HAVOK_P02_CNTR_ANIM = 2302,
    HAVOK_P10_ACNT_ANIM = 2303,
    HAVOK_P11_ACNT_ANIM = 2304,
    HAVOK_P20_CNTR_ANIM = 2305,
    HAVOK_P30_CNTR_ANIM = 2306,
    HAVOK_P40_CNTR_ANIM = 2307,
    HAVOK_Q00_TANT_ANIM = 2308,
    HAVOK_Q10_TANT_ANIM = 2309,
    HAVOK_R00_THRW_ANIM = 2310,
    HAVOK_R01_ATHW_ANIM = 2311,
    HAVOK_R10_THRW_ANIM = 2312,    // guess
    HAVOK_R11_THRW_ANIM = 2313,    // guess
    HAVOK_R20_THRW_ANIM = 2314,    // guess
    HAVOK_R21_THRW_ANIM = 2315,    // guess
    HAVOK_R30_ATHW_ANIM = 2316,    // guess
    HAVOK_R31_ATHW_ANIM = 2317,    // guess
    HAVOK_R40_THRW_ANIM = 2318,    // guess
    HAVOK_R41_THRW_ANIM = 2319,    // guess
    HAVOK_S00_INTR_ANIM = 2319,    // guess
    HAVOK_S01_INTR_ANIM = 2319,    // guess
    HAVOK_SC20_FLT_ANIM = 2319,    // guess
    HAVOK_T00_NTRO_ANIM = 2320,
    HAVOK_FX_ANIM_START = 2321,
    HAVOK_FX_ANIM_START_RESET = 2320,
    HAVOK_ANIM_END = 2321,
    HAVOK_ANIM_END_RESET = 2320,
    LADYDEA_ANIM_START = 2321,
    LADYDEA_ANIM_START_RESET = 2320,
    LADYDEA_A00_STND_ANIM = 2321,
    LADYDEA_A10_CRCH_ANIM = 2322,
    LADYDEA_A20_WALK_ANIM = 2323,
    LADYDEA_A21_WALK_ANIM = 2324,
    LADYDEA_A22_WALK_ANIM = 2325,
    LADYDEA_A23_WALK_ANIM = 2326,
    LADYDEA_A24_WALK_ANIM = 2327,
    LADYDEA_A25_WALK_ANIM = 2328,
    LADYDEA_A26_WALK_ANIM = 2329,
    LADYDEA_A27_WALK_ANIM = 2330,
    LADYDEA_A40_DSHF_ANIM = 2331,
    LADYDEA_A50_DSHB_ANIM = 2332,
    LADYDEA_A60_STPR_ANIM = 2333,
    LADYDEA_A70_STPL_ANIM = 2334,
    LADYDEA_A80_SRUN_ANIM = 2335,
    LADYDEA_B00_SRCF_ANIM = 2336,
    LADYDEA_B10_SRCF_ANIM = 2337,
    LADYDEA_B20_SRCF_ANIM = 2338,
    LADYDEA_B30_SRCF_ANIM = 2339,
    LADYDEA_B40_SRCB_ANIM = 2340,
    LADYDEA_B50_SRCL_ANIM = 2341,
    LADYDEA_B60_SRCL_ANIM = 2342,
    LADYDEA_B70_SRCL_ANIM = 2343,
    LADYDEA_B80_SRCR_ANIM = 2344,
    LADYDEA_C00_CRCF_ANIM = 2345,
    LADYDEA_C10_CRCF_ANIM = 2346,
    LADYDEA_C20_CRCL_ANIM = 2347,
    LADYDEA_C30_CRCL_ANIM = 2348,
    LADYDEA_D00_SBLK_ANIM = 2349,
    LADYDEA_D10_SBLK_ANIM = 2350,
    LADYDEA_D20_ABLK_ANIM = 2351,
    LADYDEA_E00_CBLK_ANIM = 2352,
    LADYDEA_F00_JMPU_ANIM = 2353,
    LADYDEA_F10_JMPF_ANIM = 2354,
    LADYDEA_F20_JMPB_ANIM = 2355,
    LADYDEA_F30_JMPL_ANIM = 2356,
    LADYDEA_G00_A0_S_ANIM = 2357,
    LADYDEA_G00_A1_S_ANIM = 2358,
    LADYDEA_G00_A2_S_ANIM = 2359,
    LADYDEA_G00_A3_S_ANIM = 2360,
    LADYDEA_G00_A4_S_ANIM = 2361,
    LADYDEA_G01_A0_S_ANIM = 2362,
    LADYDEA_G01_A1_S_ANIM = 2363,
    LADYDEA_G01_A2_S_ANIM = 2364,
    LADYDEA_G10_A0_S_ANIM = 2365,
    LADYDEA_G10_A1_S_ANIM = 2366,
    LADYDEA_G11_A0_S_ANIM = 2367,
    LADYDEA_G11_A1_S_ANIM = 2368,
    LADYDEA_G11_A2_S_ANIM = 2369,
    LADYDEA_G12_A0_S_ANIM = 2370,
    LADYDEA_G20_A0_S_ANIM = 2371,
    LADYDEA_G20_A1_S_ANIM = 2372,
    LADYDEA_G21_A0_S_ANIM = 2373,
    LADYDEA_G21_A1_S_ANIM = 2374,
    LADYDEA_G21_A2_S_ANIM = 2375,
    LADYDEA_G21_A3_S_ANIM = 2376,
    LADYDEA_G22_A0_S_ANIM = 2377,
    LADYDEA_G30_A0_S_ANIM = 2378,
    LADYDEA_G30_A1_S_ANIM = 2379,
    LADYDEA_G30_A2_S_ANIM = 2380,
    LADYDEA_G31_A0_S_ANIM = 2381,
    LADYDEA_G31_A1_S_ANIM = 2382,
    LADYDEA_G32_A0_S_ANIM = 2383,
    LADYDEA_G33_A0_S_ANIM = 2384,
    LADYDEA_H00_A0_C_ANIM = 2385,
    LADYDEA_H10_A0_C_ANIM = 2386,
    LADYDEA_H10_A1_C_ANIM = 2387,
    LADYDEA_H20_A0_C_ANIM = 2388,
    LADYDEA_H30_A0_C_ANIM = 2389,
    LADYDEA_H40_A0_C_ANIM = 2390,
    LADYDEA_H50_A0_C_ANIM = 2391,
    LADYDEA_I00_A0_J_ANIM = 2392,
    LADYDEA_I01_A0_J_ANIM = 2393,
    LADYDEA_I10_A0_J_ANIM = 2394,
    LADYDEA_I10_A1_J_ANIM = 2395,
    LADYDEA_I11_A0_J_ANIM = 2396,
    LADYDEA_I12_A0_J_ANIM = 2397,
    LADYDEA_I20_A0_J_ANIM = 2398,
    LADYDEA_I21_A0_J_ANIM = 2399,
    LADYDEA_I30_A0_J_ANIM = 2400,
    LADYDEA_I31_A0_J_ANIM = 2401,
    LADYDEA_J00_GRND_ANIM = 2402,
    LADYDEA_K00_MISC_ANIM = 2403,    // guess
    LADYDEA_K10_MISC_ANIM = 2404,    // guess
    LADYDEA_K20_MISC_ANIM = 2405,    // guess
    LADYDEA_K30_MISC_ANIM = 2406,    // guess
    LADYDEA_K40_MISC_ANIM = 2407,    // guess
    LADYDEA_K41_MISC_ANIM = 2408,    // guess
    LADYDEA_K45_MISC_ANIM = 2409,    // guess
    LADYDEA_K51_MISC_ANIM = 2410,    // guess
    LADYDEA_L00_SPCL_ANIM = 2411,    // guess
    LADYDEA_L10_SPCL_ANIM = 2412,    // guess
    LADYDEA_L11_SPCL_ANIM = 2413,    // guess
    LADYDEA_L20_SPCL_ANIM = 2414,    // guess
    LADYDEA_L30_SPCL_ANIM = 2415,    // guess
    LADYDEA_L31_SPCL_ANIM = 2416,    // guess
    LADYDEA_L32_SPCL_ANIM = 2417,    // guess
    LADYDEA_L40_SPCL_ANIM = 2418,    // guess
    LADYDEA_L50_SPCL_ANIM = 2419,    // guess
    LADYDEA_L60_SPCL_ANIM = 2420,    // guess
    LADYDEA_L70_SPCL_ANIM = 2421,    // guess
    LADYDEA_M00_SUPR_ANIM = 2422,    // guess
    LADYDEA_M01_SUPR_ANIM = 2423,    // guess
    LADYDEA_M10_SUPR_ANIM = 2424,    // guess
    LADYDEA_M11_SUPR_ANIM = 2425,    // guess
    LADYDEA_M20_SUPR_ANIM = 2426,    // guess
    LADYDEA_M21_SUPR_ANIM = 2427,    // guess
    LADYDEA_M22_SUPR_ANIM = 2428,    // guess
    LADYDEA_M30_SUPR_ANIM = 2429,    // guess
    LADYDEA_M31_SUPR_ANIM = 2430,    // guess
    LADYDEA_M32_SUPR_ANIM = 2431,    // guess
    LADYDEA_N00_ASPC_ANIM = 2431,    // guess
    LADYDEA_P00_CNTR_ANIM = 2431,    // guess
    LADYDEA_P01_CNTR_ANIM = 2432,
    LADYDEA_P02_CNTR_ANIM = 2433,
    LADYDEA_P10_ACNT_ANIM = 2434,
    LADYDEA_P11_ACNT_ANIM = 2435,
    LADYDEA_P20_CNTR_ANIM = 2436,
    LADYDEA_P30_CNTR_ANIM = 2437,
    LADYDEA_P40_CNTR_ANIM = 2438,
    LADYDEA_Q00_TANT_ANIM = 2439,
    LADYDEA_Q10_TANT_ANIM = 2440,
    LADYDEA_R00_THRW_ANIM = 2441,
    LADYDEA_R01_ATHW_ANIM = 2442,
    LADYDEA_R10_THRW_ANIM = 2443,
    LADYDEA_R11_THRW_ANIM = 2444,
    LADYDEA_R20_THRW_ANIM = 2445,
    LADYDEA_R21_THRW_ANIM = 2446,
    LADYDEA_R40_ATHW_ANIM = 2447,
    LADYDEA_R41_ATHW_ANIM = 2448,
    LADYDEA_T00_NTRO_ANIM = 2449,
    LADYDEA_FX_ANIM_START = 2450,
    LADYDEA_FX_ANIM_START_RESET = 2449,
    LADYDEA_ANIM_END = 2450,
    LADYDEA_ANIM_END_RESET = 2449,
    BPSYLOC_ANIM_START = 2450,
    BPSYLOC_ANIM_START_RESET = 2449,
    BPSYLOC_A00_STND_ANIM = 2450,
    BPSYLOC_A10_CRCH_ANIM = 2451,
    BPSYLOC_A20_WALK_ANIM = 2452,
    BPSYLOC_A21_WALK_ANIM = 2453,
    BPSYLOC_A22_WALK_ANIM = 2454,
    BPSYLOC_A23_WALK_ANIM = 2455,
    BPSYLOC_A24_WALK_ANIM = 2456,
    BPSYLOC_A25_WALK_ANIM = 2457,
    BPSYLOC_A26_WALK_ANIM = 2458,
    BPSYLOC_A27_WALK_ANIM = 2459,
    BPSYLOC_A40_DSHF_ANIM = 2460,
    BPSYLOC_A50_DSHB_ANIM = 2461,
    BPSYLOC_A60_STPR_ANIM = 2462,
    BPSYLOC_A70_STPL_ANIM = 2463,
    BPSYLOC_A80_SRUN_ANIM = 2464,
    BPSYLOC_B00_SRCF_ANIM = 2465,
    BPSYLOC_B10_SRCF_ANIM = 2466,
    BPSYLOC_B20_SRCF_ANIM = 2467,
    BPSYLOC_B30_SRCF_ANIM = 2468,
    BPSYLOC_B40_SRCB_ANIM = 2469,
    BPSYLOC_B50_SRCL_ANIM = 2470,
    BPSYLOC_B60_SRCL_ANIM = 2471,
    BPSYLOC_B70_SRCL_ANIM = 2472,
    BPSYLOC_B80_SRCR_ANIM = 2473,
    BPSYLOC_C00_CRCF_ANIM = 2474,
    BPSYLOC_C10_CRCF_ANIM = 2475,
    BPSYLOC_C20_CRCL_ANIM = 2476,
    BPSYLOC_C30_CRCL_ANIM = 2477,
    BPSYLOC_D00_SBLK_ANIM = 2478,
    BPSYLOC_D10_SBLK_ANIM = 2479,
    BPSYLOC_D20_ABLK_ANIM = 2480,
    BPSYLOC_E00_CBLK_ANIM = 2481,
    BPSYLOC_F00_JMPU_ANIM = 2482,
    BPSYLOC_F10_JMPF_ANIM = 2483,
    BPSYLOC_F20_JMPB_ANIM = 2484,
    BPSYLOC_F30_JMPL_ANIM = 2485,
    BPSYLOC_G00_A0_S_ANIM = 2486,    // guess
    BPSYLOC_G10_A0_S_ANIM = 2487,    // guess
    BPSYLOC_G10_A1_S_ANIM = 2488,    // guess
    BPSYLOC_G10_A2_S_ANIM = 2489,    // guess
    BPSYLOC_G11_A0_S_ANIM = 2490,    // guess
    BPSYLOC_G11_A1_S_ANIM = 2491,    // guess
    BPSYLOC_G11_A2_S_ANIM = 2492,    // guess
    BPSYLOC_G11_A3_S_ANIM = 2493,    // guess
    BPSYLOC_G12_A0_S_ANIM = 2494,    // guess
    BPSYLOC_G12_A1_S_ANIM = 2495,    // guess
    BPSYLOC_G12_A2_S_ANIM = 2496,    // guess
    BPSYLOC_G12_A3_S_ANIM = 2497,    // guess
    BPSYLOC_G12_A4_S_ANIM = 2498,    // guess
    BPSYLOC_G13_A0_S_ANIM = 2499,    // guess
    BPSYLOC_G13_A1_S_ANIM = 2500,    // guess
    BPSYLOC_G13_A2_S_ANIM = 2501,    // guess
    BPSYLOC_G13_A3_S_ANIM = 2502,    // guess
    BPSYLOC_G20_A0_S_ANIM = 2503,    // guess
    BPSYLOC_G21_A0_S_ANIM = 2504,    // guess
    BPSYLOC_G30_A0_S_ANIM = 2505,    // guess
    BPSYLOC_G31_A0_S_ANIM = 2506,    // guess
    BPSYLOC_G40_A0_S_ANIM = 2507,    // guess
    BPSYLOC_H00_A0_C_ANIM = 2508,    // guess
    BPSYLOC_H00_A1_C_ANIM = 2509,    // guess
    BPSYLOC_H10_A0_C_ANIM = 2510,    // guess
    BPSYLOC_H20_A0_C_ANIM = 2511,    // guess
    BPSYLOC_H20_A1_C_ANIM = 2512,    // guess
    BPSYLOC_H30_A0_C_ANIM = 2513,    // guess
    BPSYLOC_H40_A0_C_ANIM = 2514,    // guess
    BPSYLOC_I00_A0_J_ANIM = 2515,    // guess
    BPSYLOC_I00_A1_J_ANIM = 2516,    // guess
    BPSYLOC_I10_A0_J_ANIM = 2516,    // guess
    BPSYLOC_I20_A0_J_ANIM = 2516,    // guess
    BPSYLOC_I20_A1_J_ANIM = 2516,    // guess
    BPSYLOC_I30_A0_J_ANIM = 2516,    // guess
    BPSYLOC_I31_A0_J_ANIM = 2516,    // guess
    BPSYLOC_J00_GRND_ANIM = 2517,
    BPSYLOC_K10_MISC_ANIM = 2518,    // guess
    BPSYLOC_K20_MISC_ANIM = 2519,    // guess
    BPSYLOC_K30_MISC_ANIM = 2520,    // guess
    BPSYLOC_K40_MISC_ANIM = 2521,    // guess
    BPSYLOC_L00_SPCL_ANIM = 2522,    // guess
    BPSYLOC_L10_SPCL_ANIM = 2523,    // guess
    BPSYLOC_L21_SPCL_ANIM = 2524,    // guess
    BPSYLOC_L50_SPCL_ANIM = 2525,    // guess
    BPSYLOC_L60_SPCL_ANIM = 2526,    // guess
    BPSYLOC_L70_SPCL_ANIM = 2527,    // guess
    BPSYLOC_M00_SUPR_ANIM = 2528,    // guess
    BPSYLOC_M01_SUPR_ANIM = 2529,    // guess
    BPSYLOC_M10_SUPR_ANIM = 2530,    // guess
    BPSYLOC_M11_SUPR_ANIM = 2531,    // guess
    BPSYLOC_M20_SUPR_ANIM = 2532,    // guess
    BPSYLOC_M21_SUPR_ANIM = 2533,    // guess
    BPSYLOC_M22_SUPR_ANIM = 2534,    // guess
    BPSYLOC_M30_SUPR_ANIM = 2535,    // guess
    BPSYLOC_M31_SUPR_ANIM = 2536,    // guess
    BPSYLOC_M32_SUPR_ANIM = 2537,    // guess
    BPSYLOC_P00_CNTR_ANIM = 2538,    // guess
    BPSYLOC_P01_CNTR_ANIM = 2540,
    BPSYLOC_P02_CNTR_ANIM = 2541,
    BPSYLOC_P10_ACNT_ANIM = 2542,
    BPSYLOC_P11_ACNT_ANIM = 2543,
    BPSYLOC_P20_CNTR_ANIM = 2544,
    BPSYLOC_P30_CNTR_ANIM = 2545,
    BPSYLOC_P40_CNTR_ANIM = 2546,
    BPSYLOC_Q00_TANT_ANIM = 2547,
    BPSYLOC_Q10_TANT_ANIM = 2548,
    BPSYLOC_R00_THRW_ANIM = 2549,
    BPSYLOC_R10_THRW_ANIM = 2550,    // guess
    BPSYLOC_R11_THRW_ANIM = 2551,    // guess
    BPSYLOC_T00_NTRO_ANIM = 2557,
    BPSYLOC_ZZPETE_ANIM = 2558,
    BPSYLOC_FX_ANIM_START = 2559,
    BPSYLOC_FX_ANIM_START_RESET = 2558,
    BPSYLOC_ANIM_END = 2559,
    BPSYLOC_ANIM_END_RESET = 2558,
    BISHOP_ANIM_START = 2559,
    BISHOP_ANIM_START_RESET = 2558,
    BISHOP_A00_STND_ANIM = 2559,
    BISHOP_A10_CRCH_ANIM = 2560,
    BISHOP_A20_WALK_ANIM = 2561,
    BISHOP_A21_WALK_ANIM = 2562,
    BISHOP_A22_WALK_ANIM = 2563,
    BISHOP_A23_WALK_ANIM = 2564,
    BISHOP_A24_WALK_ANIM = 2565,
    BISHOP_A25_WALK_ANIM = 2566,
    BISHOP_A26_WALK_ANIM = 2567,
    BISHOP_A27_WALK_ANIM = 2568,
    BISHOP_A40_DSHF_ANIM = 2569,
    BISHOP_A50_DSHB_ANIM = 2570,
    BISHOP_A60_STPR_ANIM = 2571,
    BISHOP_A70_STPL_ANIM = 2572,
    BISHOP_A80_SRUN_ANIM = 2573,
    BISHOP_B00_SRCF_ANIM = 2574,
    BISHOP_B10_SRCF_ANIM = 2575,
    BISHOP_B20_SRCF_ANIM = 2576,
    BISHOP_B30_SRCF_ANIM = 2577,
    BISHOP_B40_SRCB_ANIM = 2578,
    BISHOP_B50_SRCL_ANIM = 2579,
    BISHOP_B60_SRCL_ANIM = 2580,
    BISHOP_B70_SRCL_ANIM = 2581,
    BISHOP_B80_SRCR_ANIM = 2582,
    BISHOP_C00_CRCF_ANIM = 2583,
    BISHOP_C10_CRCF_ANIM = 2584,
    BISHOP_C20_CRCL_ANIM = 2585,
    BISHOP_C30_CRCL_ANIM = 2586,
    BISHOP_D00_SBLK_ANIM = 2587,
    BISHOP_D10_SBLK_ANIM = 2588,
    BISHOP_D20_ABLK_ANIM = 2589,
    BISHOP_E00_CBLK_ANIM = 2590,
    BISHOP_F00_JMPU_ANIM = 2591,
    BISHOP_F10_JMPF_ANIM = 2592,
    BISHOP_F20_JMPB_ANIM = 2593,
    BISHOP_F30_JMPL_ANIM = 2594,
    BISHOP_G00_A0_S_ANIM = 2595,    // guess
    BISHOP_G00_A1_S_ANIM = 2596,    // guess
    BISHOP_G00_A2_S_ANIM = 2597,    // guess
    BISHOP_G00_A3_S_ANIM = 2598,    // guess
    BISHOP_G01_A0_S_ANIM = 2599,    // guess
    BISHOP_G01_A1_S_ANIM = 2600,    // guess
    BISHOP_G10_A0_S_ANIM = 2601,    // guess
    BISHOP_G10_A1_S_ANIM = 2602,    // guess
    BISHOP_G11_A0_S_ANIM = 2603,    // guess
    BISHOP_G11_A1_S_ANIM = 2604,    // guess
    BISHOP_G11_A2_S_ANIM = 2605,    // guess
    BISHOP_G11_A3_S_ANIM = 2606,    // guess
    BISHOP_G11_A4_S_ANIM = 2607,    // guess
    BISHOP_G12_A0_S_ANIM = 2608,    // guess
    BISHOP_G20_A0_S_ANIM = 2609,    // guess
    BISHOP_G20_A1_S_ANIM = 2610,    // guess
    BISHOP_G20_A2_S_ANIM = 2611,    // guess
    BISHOP_G30_A0_S_ANIM = 2612,    // guess
    BISHOP_G30_A1_S_ANIM = 2613,    // guess
    BISHOP_G30_A2_S_ANIM = 2614,    // guess
    BISHOP_G31_A0_S_ANIM = 2615,    // guess
    BISHOP_G31_A1_S_ANIM = 2616,    // guess
    BISHOP_G31_A2_S_ANIM = 2617,    // guess
    BISHOP_G31_A3_S_ANIM = 2618,    // guess
    BISHOP_G31_A4_S_ANIM = 2619,    // guess
    BISHOP_H00_A0_C_ANIM = 2620,    // guess
    BISHOP_H10_A0_C_ANIM = 2621,    // guess
    BISHOP_H20_A0_C_ANIM = 2622,    // guess
    BISHOP_H30_A0_C_ANIM = 2623,    // guess
    BISHOP_I00_A0_J_ANIM = 2624,    // guess
    BISHOP_I00_A1_J_ANIM = 2625,    // guess
    BISHOP_I10_A0_J_ANIM = 2626,    // guess
    BISHOP_I20_A0_J_ANIM = 2627,    // guess
    BISHOP_I30_A0_J_ANIM = 2627,    // guess
    BISHOP_J00_GRND_ANIM = 2628,
    BISHOP_K10_MISC_ANIM = 2629,
    BISHOP_K20_MISC_ANIM = 2630,
    BISHOP_K30_MISC_ANIM = 2631,
    BISHOP_K40_MISC_ANIM = 2632,
    BISHOP_L00_SPCL_ANIM = 2633,
    BISHOP_L01_SPCL_ANIM = 2634,
    BISHOP_L02_SPCL_ANIM = 2635,
    BISHOP_L03_SPCL_ANIM = 2636,
    BISHOP_L10_SPCL_ANIM = 2637,
    BISHOP_L20_SPCL_ANIM = 2638,
    BISHOP_L21_SPCL_ANIM = 2639,
    BISHOP_L30_SPCL_ANIM = 2640,
    BISHOP_L40_SPCL_ANIM = 2641,
    BISHOP_M00_SUPR_ANIM = 2642,
    BISHOP_M01_SUPR_ANIM = 2643,
    BISHOP_M02_SUPR_ANIM = 2644,
    BISHOP_M10_SUPR_ANIM = 2645,
    BISHOP_M11_SUPR_ANIM = 2646,
    BISHOP_M12_SUPR_ANIM = 2647,
    BISHOP_M20_SUPR_ANIM = 2648,
    BISHOP_M21_SUPR_ANIM = 2649,
    BISHOP_M22_SUPR_ANIM = 2650,
    BISHOP_M30_SUPR_ANIM = 2651,
    BISHOP_M31_SUPR_ANIM = 2652,
    BISHOP_M32_SUPR_ANIM = 2653,
    BISHOP_M40_SUPR_ANIM = 2654,
    BISHOP_M41_SUPR_ANIM = 2655,
    BISHOP_M42_SUPR_ANIM = 2656,
    BISHOP_M43_SUPR_ANIM = 2657,
    BISHOP_M44_SUPR_ANIM = 2658,
    BISHOP_M45_SUPR_ANIM = 2659,
    BISHOP_M46_SUPR_ANIM = 2660,
    BISHOP_N00_ASPC_ANIM = 2661,
    BISHOP_P00_CNTR_ANIM = 2662,
    BISHOP_P01_CNTR_ANIM = 2663,
    BISHOP_P02_CNTR_ANIM = 2664,
    BISHOP_P10_ACNT_ANIM = 2665,
    BISHOP_P11_ACNT_ANIM = 2666,
    BISHOP_P20_CNTR_ANIM = 2667,
    BISHOP_P30_CNTR_ANIM = 2668,
    BISHOP_P40_CNTR_ANIM = 2669,
    BISHOP_Q00_TANT_ANIM = 2670,
    BISHOP_Q10_TANT_ANIM = 2671,
    BISHOP_R00_THRW_ANIM = 2672,
    BISHOP_R01_ATHW_ANIM = 2673,
    BISHOP_R10_THRW_ANIM = 2674,
    BISHOP_R11_THRW_ANIM = 2675,
    BISHOP_R20_THRW_ANIM = 2676,
    BISHOP_R21_THRW_ANIM = 2677,
    BISHOP_R22_THRW_ANIM = 2678,
    BISHOP_R30_ATHW_ANIM = 2679,
    BISHOP_R31_ATHW_ANIM = 2680,
    BISHOP_R40_THRW_ANIM = 2681,
    BISHOP_R41_THRW_ANIM = 2682,
    BISHOP_T00_NTRO_ANIM = 2683,
    BISHOP_FX_ANIM_START = 2684,
    BISHOP_FX_ANIM_START_RESET = 2683,
    BISHOP_ANIM_END = 2684,
    BISHOP_ANIM_END_RESET = 2683,
    DARKPHO_ANIM_START = 2684,
    DARKPHO_ANIM_START_RESET = 2683,
    DARKPHO_A00_STND_ANIM = 2684,
    DARKPHO_A01_STND_ANIM = 2685,
    DARKPHO_A02_STND_ANIM = 2686,
    DARKPHO_A10_CRCH_ANIM = 2687,
    DARKPHO_A20_WALK_ANIM = 2688,
    DARKPHO_A21_WALK_ANIM = 2689,
    DARKPHO_A22_WALK_ANIM = 2690,
    DARKPHO_A23_WALK_ANIM = 2691,
    DARKPHO_A24_WALK_ANIM = 2692,
    DARKPHO_A25_WALK_ANIM = 2693,
    DARKPHO_A26_WALK_ANIM = 2694,
    DARKPHO_A27_WALK_ANIM = 2695,
    DARKPHO_A40_DSHF_ANIM = 2696,
    DARKPHO_A50_DSHB_ANIM = 2697,
    DARKPHO_A60_STPR_ANIM = 2698,
    DARKPHO_A70_STPL_ANIM = 2699,
    DARKPHO_A80_SRUN_ANIM = 2700,
    DARKPHO_B00_SRCF_ANIM = 2701,
    DARKPHO_B10_SRCF_ANIM = 2702,
    DARKPHO_B20_SRCF_ANIM = 2703,
    DARKPHO_B30_SRCF_ANIM = 2704,
    DARKPHO_B40_SRCB_ANIM = 2705,
    DARKPHO_B50_SRCL_ANIM = 2706,
    DARKPHO_B60_SRCL_ANIM = 2707,
    DARKPHO_B70_SRCL_ANIM = 2708,
    DARKPHO_B80_SRCR_ANIM = 2709,
    DARKPHO_C00_CRCF_ANIM = 2710,
    DARKPHO_C10_CRCF_ANIM = 2711,
    DARKPHO_C20_CRCL_ANIM = 2712,
    DARKPHO_C30_CRCL_ANIM = 2713,
    DARKPHO_D00_SBLK_ANIM = 2714,
    DARKPHO_D10_SBLK_ANIM = 2715,
    DARKPHO_D20_ABLK_ANIM = 2716,
    DARKPHO_E00_CBLK_ANIM = 2717,
    DARKPHO_F00_JMPU_ANIM = 2718,
    DARKPHO_F10_JMPF_ANIM = 2719,
    DARKPHO_F20_JMPB_ANIM = 2720,
    DARKPHO_F30_JMPL_ANIM = 2721,
    DARKPHO_G00_A0_S_ANIM = 2722,
    DARKPHO_G00_A1_S_ANIM = 2723,
    DARKPHO_G01_A0_S_ANIM = 2724,
    DARKPHO_G01_A1_S_ANIM = 2725,
    DARKPHO_G01_A2_S_ANIM = 2726,
    DARKPHO_G01_A3_S_ANIM = 2727,
    DARKPHO_G01_A4_S_ANIM = 2728,
    DARKPHO_G10_A0_S_ANIM = 2729,
    DARKPHO_G10_A1_S_ANIM = 2730,
    DARKPHO_G10_A2_S_ANIM = 2731,
    DARKPHO_G10_A3_S_ANIM = 2732,
    DARKPHO_G10_A4_S_ANIM = 2733,
    DARKPHO_G11_A0_S_ANIM = 2734,
    DARKPHO_G11_A1_S_ANIM = 2735,
    DARKPHO_G11_A2_S_ANIM = 2736,
    DARKPHO_G12_A0_S_ANIM = 2737,
    DARKPHO_G12_A1_S_ANIM = 2738,
    DARKPHO_G20_A0_S_ANIM = 2739,
    DARKPHO_G20_A1_S_ANIM = 2740,
    DARKPHO_G20_A2_S_ANIM = 2741,
    DARKPHO_G20_A3_S_ANIM = 2742,
    DARKPHO_G21_A0_S_ANIM = 2743,
    DARKPHO_G21_A1_S_ANIM = 2744,
    DARKPHO_G21_A2_S_ANIM = 2745,
    DARKPHO_G22_A0_S_ANIM = 2746,
    DARKPHO_G30_A0_S_ANIM = 2747,
    DARKPHO_G30_A1_S_ANIM = 2748,
    DARKPHO_G30_A2_S_ANIM = 2749,
    DARKPHO_G31_A0_S_ANIM = 2750,
    DARKPHO_G31_A1_S_ANIM = 2751,
    DARKPHO_G31_A2_S_ANIM = 2752,
    DARKPHO_G31_A3_S_ANIM = 2753,
    DARKPHO_G31_A4_S_ANIM = 2754,
    DARKPHO_G32_A0_S_ANIM = 2755,
    DARKPHO_H00_A0_C_ANIM = 2756,
    DARKPHO_H00_A1_C_ANIM = 2757,
    DARKPHO_H10_A0_C_ANIM = 2758,
    DARKPHO_H11_A0_C_ANIM = 2759,
    DARKPHO_H20_A0_C_ANIM = 2760,
    DARKPHO_H20_A1_C_ANIM = 2761,
    DARKPHO_H30_A0_C_ANIM = 2762,
    DARKPHO_H40_A0_C_ANIM = 2763,
    DARKPHO_I00_A0_J_ANIM = 2764,
    DARKPHO_I00_A1_J_ANIM = 2765,
    DARKPHO_I10_A0_J_ANIM = 2766,
    DARKPHO_I10_A1_J_ANIM = 2767,
    DARKPHO_I11_A0_J_ANIM = 2768,
    DARKPHO_I20_A0_J_ANIM = 2769,
    DARKPHO_I20_A1_J_ANIM = 2770,
    DARKPHO_I30_A0_J_ANIM = 2771,
    DARKPHO_I30_A1_J_ANIM = 2772,
    DARKPHO_J00_GRND_ANIM = 2773,
    DARKPHO_K00_MISC_ANIM = 2774,    // guess
    DARKPHO_K01_MISC_ANIM = 2775,    // guess
    DARKPHO_K05_MISC_ANIM = 2776,    // guess
    DARKPHO_K10_MISC_ANIM = 2777,    // guess
    DARKPHO_K20_MISC_ANIM = 2778,    // guess
    DARKPHO_K21_MISC_ANIM = 2779,    // guess
    DARKPHO_K22_MISC_ANIM = 2780,    // guess
    DARKPHO_K30_MISC_ANIM = 2781,    // guess
    DARKPHO_K31_MISC_ANIM = 2782,    // guess
    DARKPHO_K40_MISC_ANIM = 2783,    // guess
    DARKPHO_L00_SPCL_ANIM = 2784,    // guess
    DARKPHO_L01_SPCL_ANIM = 2785,    // guess
    DARKPHO_L02_SPCL_ANIM = 2786,    // guess
    DARKPHO_L03_SPCL_ANIM = 2787,    // guess
    DARKPHO_L04_SPCL_ANIM = 2788,    // guess
    DARKPHO_L10_SPCL_ANIM = 2789,    // guess
    DARKPHO_L20_SPCL_ANIM = 2790,    // guess
    DARKPHO_L30_SPCL_ANIM = 2791,    // guess
    DARKPHO_L40_SPCL_ANIM = 2792,    // guess
    DARKPHO_L50_SPCL_ANIM = 2793,    // guess
    DARKPHO_M00_SUPR_ANIM = 2794,    // guess
    DARKPHO_M01_SUPR_ANIM = 2795,    // guess
    DARKPHO_M10_SUPR_ANIM = 2796,    // guess
    DARKPHO_M11_SUPR_ANIM = 2797,    // guess
    DARKPHO_M12_SUPR_ANIM = 2798,    // guess
    DARKPHO_M20_SUPR_ANIM = 2799,    // guess
    DARKPHO_M30_SUPR_ANIM = 2800,    // guess
    DARKPHO_M40_SUPR_ANIM = 2801,    // guess
    DARKPHO_M41_SUPR_ANIM = 2802,    // guess
    DARKPHO_N00_ASPC_ANIM = 2803,    // guess
    DARKPHO_N10_ASPC_ANIM = 2804,    // guess
    DARKPHO_N20_ASPC_ANIM = 2805,    // guess
    DARKPHO_N30_ASPC_ANIM = 2806,    // guess
    DARKPHO_N40_ASPC_ANIM = 2807,    // guess
    DARKPHO_N50_ASPC_ANIM = 2808,    // guess
    DARKPHO_O00_ASUP_ANIM = 2809,    // guess
    DARKPHO_O01_ASUP_ANIM = 2809,    // guess
    DARKPHO_O10_ASUP_ANIM = 2809,    // guess
    DARKPHO_P00_CNTR_ANIM = 2809,    // guess
    DARKPHO_P01_CNTR_ANIM = 2810,
    DARKPHO_P02_CNTR_ANIM = 2811,
    DARKPHO_P10_ACNT_ANIM = 2812,
    DARKPHO_P11_ACNT_ANIM = 2813,
    DARKPHO_P20_CNTR_ANIM = 2814,
    DARKPHO_P30_CNTR_ANIM = 2815,
    DARKPHO_P40_CNTR_ANIM = 2816,
    DARKPHO_Q00_TANT_ANIM = 2817,
    DARKPHO_Q10_TANT_ANIM = 2818,
    DARKPHO_R00_THRW_ANIM = 2819,
    DARKPHO_R01_ATHW_ANIM = 2820,
    DARKPHO_R10_THRW_ANIM = 2821,
    DARKPHO_R11_THRW_ANIM = 2822,
    DARKPHO_R20_THRW_ANIM = 2823,
    DARKPHO_R21_THRW_ANIM = 2824,
    DARKPHO_R30_STHW_ANIM = 2825,
    DARKPHO_R31_STHW_ANIM = 2826,
    DARKPHO_R40_ATHW_ANIM = 2827,
    DARKPHO_R41_ATHW_ANIM = 2828,
    DARKPHO_S00_INTR_ANIM = 2829,
    DARKPHO_S01_INTR_ANIM = 2830,
    DARKPHO_SL90_CNT_ANIM = 2831,
    DARKPHO_SL91_CNT_ANIM = 2832,
    DARKPHO_T00_NTRO_ANIM = 2833,
    DARKPHO_FX_ANIM_START = 2834,
    DARKPHO_FX_ANIM_START_RESET = 2833,
    DARKPHO_ANIM_END = 2834,
    DARKPHO_ANIM_END_RESET = 2833,
    SENTINA_ANIM_START = 2834,
    SENTINA_ANIM_START_RESET = 2833,
    SENTINA_A00_STND_ANIM = 2834,
    SENTINA_A10_CRCH_ANIM = 2835,
    SENTINA_A20_WALK_ANIM = 2836,
    SENTINA_A21_WALK_ANIM = 2837,
    SENTINA_A22_WALK_ANIM = 2838,
    SENTINA_A23_WALK_ANIM = 2839,
    SENTINA_A24_WALK_ANIM = 2840,
    SENTINA_A25_WALK_ANIM = 2841,
    SENTINA_A26_WALK_ANIM = 2842,
    SENTINA_A27_WALK_ANIM = 2843,
    SENTINA_A40_DSHF_ANIM = 2844,
    SENTINA_A50_DSHB_ANIM = 2845,
    SENTINA_A60_STPR_ANIM = 2846,
    SENTINA_A70_STPL_ANIM = 2847,
    SENTINA_A80_SRUN_ANIM = 2848,
    SENTINA_B00_SRCF_ANIM = 2849,
    SENTINA_B10_SRCF_ANIM = 2850,
    SENTINA_B20_SRCF_ANIM = 2851,
    SENTINA_B30_SRCF_ANIM = 2852,
    SENTINA_B40_SRCB_ANIM = 2853,
    SENTINA_B50_SRCL_ANIM = 2854,
    SENTINA_B60_SRCL_ANIM = 2855,
    SENTINA_B70_SRCL_ANIM = 2856,
    SENTINA_B80_SRCR_ANIM = 2857,
    SENTINA_C00_CRCF_ANIM = 2858,
    SENTINA_C10_CRCF_ANIM = 2859,
    SENTINA_C20_CRCL_ANIM = 2860,
    SENTINA_C30_CRCL_ANIM = 2861,
    SENTINA_D00_SBLK_ANIM = 2862,
    SENTINA_D10_SBLK_ANIM = 2863,
    SENTINA_D20_ABLK_ANIM = 2864,
    SENTINA_E00_CBLK_ANIM = 2865,
    SENTINA_F00_JMPU_ANIM = 2866,
    SENTINA_F10_JMPF_ANIM = 2867,
    SENTINA_F20_JMPB_ANIM = 2868,
    SENTINA_F30_JMPL_ANIM = 2869,
    SENTINA_G00_A0_S_ANIM = 2870,    // guess
    SENTINA_G00_A1_S_ANIM = 2871,    // guess
    SENTINA_G01_A0_S_ANIM = 2872,    // guess
    SENTINA_G01_A1_S_ANIM = 2873,    // guess
    SENTINA_G01_A2_S_ANIM = 2874,    // guess
    SENTINA_G10_A0_S_ANIM = 2875,    // guess
    SENTINA_G10_A1_S_ANIM = 2876,    // guess
    SENTINA_G11_A0_S_ANIM = 2877,    // guess
    SENTINA_G11_A1_S_ANIM = 2878,    // guess
    SENTINA_G20_A0_S_ANIM = 2879,    // guess
    SENTINA_G20_A1_S_ANIM = 2880,    // guess
    SENTINA_G21_A0_S_ANIM = 2881,    // guess
    SENTINA_G21_A1_S_ANIM = 2882,    // guess
    SENTINA_G30_A0_S_ANIM = 2883,    // guess
    SENTINA_G30_A1_S_ANIM = 2884,    // guess
    SENTINA_G30_A2_S_ANIM = 2885,    // guess
    SENTINA_G31_A0_S_ANIM = 2886,    // guess
    SENTINA_H00_A0_C_ANIM = 2887,    // guess
    SENTINA_H10_A0_C_ANIM = 2888,    // guess
    SENTINA_H20_A0_C_ANIM = 2889,    // guess
    SENTINA_H30_A0_C_ANIM = 2890,    // guess
    SENTINA_H40_A0_C_ANIM = 2891,    // guess
    SENTINA_I00_A0_J_ANIM = 2892,    // guess
    SENTINA_I10_A0_J_ANIM = 2893,    // guess
    SENTINA_I20_A0_J_ANIM = 2894,    // guess
    SENTINA_I20_A1_J_ANIM = 2895,    // guess
    SENTINA_I30_A0_J_ANIM = 2896,    // guess
    SENTINA_J00_GRND_ANIM = 2902,
    SENTINA_K00_MISC_ANIM = 2903,    // guess
    SENTINA_K01_MISC_ANIM = 2904,    // guess
    SENTINA_K10_MISC_ANIM = 2905,    // guess
    SENTINA_L00_SPCL_ANIM = 2906,    // guess
    SENTINA_L10_SPCL_ANIM = 2907,    // guess
    SENTINA_L20_SPCL_ANIM = 2908,    // guess
    SENTINA_L21_SPCL_ANIM = 2909,    // guess
    SENTINA_L30_SPCL_ANIM = 2910,    // guess
    SENTINA_L40_SPCL_ANIM = 2911,    // guess
    SENTINA_L50_SPCL_ANIM = 2912,    // guess
    SENTINA_L51_SPCL_ANIM = 2913,    // guess
    SENTINA_L52_SPCL_ANIM = 2914,    // guess
    SENTINA_L60_SPCL_ANIM = 2915,    // guess
    SENTINA_M00_SUPR_ANIM = 2916,    // guess
    SENTINA_M01_SUPR_ANIM = 2917,    // guess
    SENTINA_M10_SUPR_ANIM = 2918,    // guess
    SENTINA_M11_SUPR_ANIM = 2919,    // guess
    SENTINA_M12_SUPR_ANIM = 2920,    // guess
    SENTINA_M20_SUPR_ANIM = 2921,    // guess
    SENTINA_M30_SUPR_ANIM = 2922,    // guess
    SENTINA_M31_SUPR_ANIM = 2923,    // guess
    SENTINA_M32_SUPR_ANIM = 2924,    // guess
    SENTINA_O00_ASUP_ANIM = 2925,    // guess
    SENTINA_P00_CNTR_ANIM = 2926,    // guess
    SENTINA_P01_CNTR_ANIM = 2929,
    SENTINA_P02_CNTR_ANIM = 2930,
    SENTINA_P10_ACNT_ANIM = 2932,
    SENTINA_P11_ACNT_ANIM = 2933,    // guess
    SENTINA_P20_CNTR_ANIM = 2934,    // guess
    SENTINA_P30_CNTR_ANIM = 2935,    // guess
    SENTINA_P40_CNTR_ANIM = 2936,    // guess
    SENTINA_Q00_TANT_ANIM = 2936,    // guess
    SENTINA_Q10_TANT_ANIM = 2937,
    SENTINA_R00_THRW_ANIM = 2938,
    SENTINA_R01_ATHW_ANIM = 2939,
    SENTINA_R10_THRW_ANIM = 2940,
    SENTINA_R11_THRW_ANIM = 2941,
    SENTINA_R20_THRW_ANIM = 2942,
    SENTINA_R21_THRW_ANIM = 2943,
    SENTINA_R30_ATHW_ANIM = 2944,
    SENTINA_R31_ATHW_ANIM = 2945,
    SENTINA_SLA0_CNT_ANIM = 2946,
    SENTINA_SLA1_CNT_ANIM = 2947,
    SENTINA_SLB0_CNT_ANIM = 2948,
    SENTINA_SLB1_CNT_ANIM = 2949,
    SENTINA_T00_NTRO_ANIM = 2950,
    SENTINA_Z00_STND_ANIM = 2950,    // guess
    SENTINA_Z01_STND_ANIM = 2950,    // guess
    SENTINA_FX_ANIM_START = 2951,
    SENTINA_FX_ANIM_START_RESET = 2950,
    SENTINA_ANIM_END = 2951,
    SENTINA_ANIM_END_RESET = 2950,    // guess
    SENTINB_ANIM_START = 2951,
    SENTINB_ANIM_START_RESET = 2950,
    SENTINB_A00_STND_ANIM = 2951,
    SENTINB_A10_CRCH_ANIM = 2952,
    SENTINB_A20_WALK_ANIM = 2953,
    SENTINB_A21_WALK_ANIM = 2954,
    SENTINB_A22_WALK_ANIM = 2955,
    SENTINB_A23_WALK_ANIM = 2956,
    SENTINB_A24_WALK_ANIM = 2957,
    SENTINB_A25_WALK_ANIM = 2958,
    SENTINB_A26_WALK_ANIM = 2959,
    SENTINB_A27_WALK_ANIM = 2960,
    SENTINB_A40_DSHF_ANIM = 2961,
    SENTINB_A50_DSHB_ANIM = 2962,
    SENTINB_A60_STPR_ANIM = 2963,
    SENTINB_A70_STPL_ANIM = 2964,
    SENTINB_A80_SRUN_ANIM = 2965,
    SENTINB_B00_SRCF_ANIM = 2966,
    SENTINB_B10_SRCF_ANIM = 2967,
    SENTINB_B20_SRCF_ANIM = 2968,
    SENTINB_B30_SRCF_ANIM = 2969,
    SENTINB_B40_SRCB_ANIM = 2970,
    SENTINB_B50_SRCL_ANIM = 2971,
    SENTINB_B60_SRCL_ANIM = 2972,
    SENTINB_B70_SRCL_ANIM = 2973,
    SENTINB_B80_SRCR_ANIM = 2974,
    SENTINB_C00_CRCF_ANIM = 2975,
    SENTINB_C10_CRCF_ANIM = 2976,
    SENTINB_C20_CRCL_ANIM = 2977,
    SENTINB_C30_CRCL_ANIM = 2978,
    SENTINB_D00_SBLK_ANIM = 2979,
    SENTINB_D10_SBLK_ANIM = 2980,
    SENTINB_D20_ABLK_ANIM = 2981,
    SENTINB_E00_CBLK_ANIM = 2982,
    SENTINB_F00_JMPU_ANIM = 2983,
    SENTINB_F10_JMPF_ANIM = 2984,
    SENTINB_F20_JMPB_ANIM = 2985,
    SENTINB_F30_JMPL_ANIM = 2986,
    SENTINB_G00_A0_S_ANIM = 2987,
    SENTINB_G00_A1_S_ANIM = 2988,
    SENTINB_G00_A2_S_ANIM = 2989,
    SENTINB_G01_A0_S_ANIM = 2990,
    SENTINB_G01_A1_S_ANIM = 2991,
    SENTINB_G01_A2_S_ANIM = 2992,
    SENTINB_G10_A0_S_ANIM = 2993,
    SENTINB_G10_A1_S_ANIM = 2994,
    SENTINB_G11_A0_S_ANIM = 2995,
    SENTINB_G11_A1_S_ANIM = 2996,
    SENTINB_G11_A2_S_ANIM = 2997,
    SENTINB_G11_A3_S_ANIM = 2998,
    SENTINB_G12_A0_S_ANIM = 2999,
    SENTINB_G12_A1_S_ANIM = 3000,
    SENTINB_G20_A0_S_ANIM = 3001,
    SENTINB_G20_A1_S_ANIM = 3002,
    SENTINB_G21_A0_S_ANIM = 3003,
    SENTINB_G21_A1_S_ANIM = 3004,
    SENTINB_G30_A0_S_ANIM = 3005,
    SENTINB_G30_A1_S_ANIM = 3006,
    SENTINB_G31_A0_S_ANIM = 3007,
    SENTINB_G31_A1_S_ANIM = 3008,
    SENTINB_H00_A0_C_ANIM = 3009,
    SENTINB_H00_A1_C_ANIM = 3010,
    SENTINB_H10_A0_C_ANIM = 3011,
    SENTINB_H20_A0_C_ANIM = 3012,
    SENTINB_H20_A1_C_ANIM = 3013,
    SENTINB_H30_A0_C_ANIM = 3014,
    SENTINB_I00_A0_J_ANIM = 3015,
    SENTINB_I01_A0_J_ANIM = 3016,
    SENTINB_I10_A0_J_ANIM = 3017,
    SENTINB_I11_A0_J_ANIM = 3018,
    SENTINB_I20_A0_J_ANIM = 3019,
    SENTINB_I21_A0_J_ANIM = 3020,
    SENTINB_I30_A0_J_ANIM = 3021,
    SENTINB_I31_A0_J_ANIM = 3022,
    SENTINB_J00_GRND_ANIM = 3023,
    SENTINB_K00_MISC_ANIM = 3024,
    SENTINB_K10_MISC_ANIM = 3025,
    SENTINB_K11_MISC_ANIM = 3026,
    SENTINB_K20_MISC_ANIM = 3027,
    SENTINB_K30_MISC_ANIM = 3028,
    SENTINB_L00_SPCL_ANIM = 3029,
    SENTINB_L10_SPCL_ANIM = 3030,
    SENTINB_L20_SPCL_ANIM = 3031,
    SENTINB_L30_SPCL_ANIM = 3032,
    SENTINB_L40_SPCL_ANIM = 3033,
    SENTINB_L50_SPCL_ANIM = 3034,
    SENTINB_M00_SUPR_ANIM = 3035,
    SENTINB_M01_SUPR_ANIM = 3036,
    SENTINB_M02_SUPR_ANIM = 3037,
    SENTINB_M10_SUPR_ANIM = 3038,
    SENTINB_M20_SUPR_ANIM = 3039,
    SENTINB_M30_SUPR_ANIM = 3040,
    SENTINB_M31_SUPR_ANIM = 3041,
    SENTINB_N00_ASPC_ANIM = 3042,
    SENTINB_N10_ASPC_ANIM = 3043,
    SENTINB_N20_ASPC_ANIM = 3044,
    SENTINB_N21_ASPC_ANIM = 3045,
    SENTINB_N22_ASPC_ANIM = 3046,
    SENTINB_O00_ASUP_ANIM = 3047,
    SENTINB_O10_ASUP_ANIM = 3048,
    SENTINB_P00_CNTR_ANIM = 3049,
    SENTINB_P01_CNTR_ANIM = 3050,
    SENTINB_P02_CNTR_ANIM = 3051,
    SENTINB_P10_ACNT_ANIM = 3052,
    SENTINB_P11_ACNT_ANIM = 3053,
    SENTINB_P20_CNTR_ANIM = 3054,
    SENTINB_P30_CNTR_ANIM = 3055,
    SENTINB_P40_CNTR_ANIM = 3056,
    SENTINB_Q00_TANT_ANIM = 3057,
    SENTINB_Q10_TANT_ANIM = 3058,
    SENTINB_R00_THRW_ANIM = 3059,
    SENTINB_R01_ATHW_ANIM = 3060,
    SENTINB_R10_THRW_ANIM = 3061,
    SENTINB_R11_THRW_ANIM = 3062,
    SENTINB_R20_THRW_ANIM = 3063,
    SENTINB_R21_THRW_ANIM = 3064,
    SENTINB_R30_THRW_ANIM = 3065,
    SENTINB_R31_THRW_ANIM = 3066,
    SENTINB_R40_ATHW_ANIM = 3067,
    SENTINB_R41_ATHW_ANIM = 3068,
    SENTINB_T00_NTRO_ANIM = 3069,
    SENTINB_FX_ANIM_START = 3070,
    SENTINB_FX_ANIM_START_RESET = 3069,
    SENTINB_ANIM_END = 3070,
    SENTINB_ANIM_END_RESET = 3069,
    BASTION_ANIM_START = 3070,
    BASTION_ANIM_START_RESET = 3069,
    BASTION_A00_STND_ANIM = 3070,
    BASTION_A10_CRCH_ANIM = 3071,
    BASTION_A20_WALK_ANIM = 3072,
    BASTION_A21_WALK_ANIM = 3073,
    BASTION_A22_WALK_ANIM = 3074,
    BASTION_A23_WALK_ANIM = 3075,
    BASTION_A24_WALK_ANIM = 3076,
    BASTION_A25_WALK_ANIM = 3077,
    BASTION_A26_WALK_ANIM = 3078,
    BASTION_A27_WALK_ANIM = 3079,
    BASTION_A40_DSHF_ANIM = 3080,
    BASTION_A50_DSHB_ANIM = 3081,
    BASTION_A60_STPR_ANIM = 3082,
    BASTION_A70_STPL_ANIM = 3083,
    BASTION_A80_SRUN_ANIM = 3084,
    BASTION_AG0_CRDF_ANIM = 3085,
    BASTION_AH0_CRDB_ANIM = 3086,
    BASTION_B00_SRCF_ANIM = 3087,
    BASTION_B10_SRCF_ANIM = 3088,
    BASTION_B20_SRCF_ANIM = 3089,
    BASTION_B30_SRCF_ANIM = 3090,
    BASTION_B40_SRCB_ANIM = 3091,
    BASTION_B50_SRCL_ANIM = 3092,
    BASTION_B60_SRCL_ANIM = 3093,
    BASTION_B70_SRCL_ANIM = 3094,
    BASTION_B80_SRCR_ANIM = 3095,
    BASTION_C00_CRCF_ANIM = 3096,
    BASTION_C10_CRCF_ANIM = 3097,
    BASTION_C20_CRCL_ANIM = 3098,
    BASTION_C30_CRCL_ANIM = 3099,
    BASTION_D00_SBLK_ANIM = 3100,
    BASTION_D10_SBLK_ANIM = 3101,
    BASTION_D20_ABLK_ANIM = 3102,
    BASTION_E00_CBLK_ANIM = 3103,
    BASTION_F00_JMPU_ANIM = 3104,
    BASTION_F10_JMPF_ANIM = 3105,
    BASTION_F20_JMPB_ANIM = 3106,
    BASTION_F30_JMPL_ANIM = 3107,
    BASTION_G00_A0_S_ANIM = 3108,
    BASTION_G10_A0_S_ANIM = 3109,
    BASTION_G11_A0_S_ANIM = 3110,
    BASTION_G11_A1_S_ANIM = 3111,
    BASTION_G11_A2_S_ANIM = 3112,
    BASTION_G20_A0_S_ANIM = 3113,
    BASTION_G20_A1_S_ANIM = 3114,
    BASTION_G20_A2_S_ANIM = 3115,
    BASTION_G30_A0_S_ANIM = 3116,
    BASTION_G30_A1_S_ANIM = 3117,
    BASTION_G40_A0_S_ANIM = 3118,
    BASTION_G40_A1_S_ANIM = 3119,
    BASTION_G50_A0_S_ANIM = 3120,
    BASTION_G60_A0_S_ANIM = 3121,
    BASTION_G70_A0_S_ANIM = 3122,
    BASTION_G70_A1_S_ANIM = 3123,
    BASTION_G80_A0_S_ANIM = 3124,
    BASTION_G80_A1_S_ANIM = 3125,
    BASTION_G90_A0_S_ANIM = 3126,
    BASTION_G90_A1_S_ANIM = 3127,
    BASTION_H00_A0_C_ANIM = 3128,
    BASTION_H10_A0_C_ANIM = 3129,
    BASTION_H20_A0_C_ANIM = 3130,
    BASTION_H30_A0_C_ANIM = 3131,
    BASTION_H40_A0_C_ANIM = 3132,
    BASTION_H50_A0_C_ANIM = 3133,
    BASTION_H60_A0_C_ANIM = 3134,
    BASTION_H60_A1_S_ANIM = 3135,
    BASTION_H60_A2_S_ANIM = 3136,
    BASTION_H60_A3_S_ANIM = 3137,
    BASTION_H70_A0_C_ANIM = 3138,
    BASTION_I00_A0_J_ANIM = 3139,
    BASTION_I00_A1_J_ANIM = 3140,
    BASTION_I10_A0_J_ANIM = 3141,
    BASTION_I11_A0_J_ANIM = 3142,
    BASTION_I11_A1_J_ANIM = 3143,
    BASTION_I20_A0_J_ANIM = 3144,
    BASTION_I20_A1_J_ANIM = 3145,
    BASTION_I30_A0_J_ANIM = 3146,
    BASTION_J00_GRND_ANIM = 3147,
    BASTION_K00_MISC_ANIM = 3148,    // guess
    BASTION_K10_MISC_ANIM = 3149,    // guess
    BASTION_K20_MISC_ANIM = 3150,    // guess
    BASTION_L00_SPCL_ANIM = 3151,    // guess
    BASTION_L10_SPCL_ANIM = 3152,    // guess
    BASTION_L20_SPCL_ANIM = 3153,    // guess
    BASTION_L30_SPCL_ANIM = 3154,    // guess
    BASTION_L40_SPCL_ANIM = 3155,    // guess
    BASTION_L50_SPCL_ANIM = 3156,    // guess
    BASTION_L60_SPCL_ANIM = 3157,    // guess
    BASTION_L70_SPCL_ANIM = 3158,    // guess
    BASTION_M00_SUPR_ANIM = 3159,    // guess
    BASTION_M10_SUPR_ANIM = 3160,    // guess
    BASTION_M20_SUPR_ANIM = 3161,    // guess
    BASTION_M30_SUPR_ANIM = 3162,    // guess
    BASTION_M40_SUPR_ANIM = 3163,    // guess
    BASTION_N00_ASPC_ANIM = 3164,    // guess
    BASTION_N10_ASPC_ANIM = 3165,    // guess
    BASTION_O00_ASUP_ANIM = 3166,    // guess
    BASTION_P00_CNTR_ANIM = 3167,    // guess
    BASTION_P01_CNTR_ANIM = 3169,
    BASTION_P02_CNTR_ANIM = 3170,
    BASTION_P10_ACNT_ANIM = 3171,
    BASTION_P11_ACNT_ANIM = 3172,
    BASTION_P20_CNTR_ANIM = 3173,
    BASTION_P30_CNTR_ANIM = 3174,
    BASTION_P40_CNTR_ANIM = 3175,
    BASTION_Q00_TANT_ANIM = 3176,
    BASTION_Q10_TANT_ANIM = 3177,
    BASTION_R00_THRW_ANIM = 3178,
    BASTION_R01_ATHW_ANIM = 3179,
    BASTION_R10_THRW_ANIM = 3180,
    BASTION_R11_THRW_ANIM = 3181,
    BASTION_R20_ATHW_ANIM = 3182,
    BASTION_R21_ATHW_ANIM = 3183,
    BASTION_R30_THRW_ANIM = 3184,
    BASTION_R31_THRW_ANIM = 3185,
    BASTION_R40_THRW_ANIM = 3186,
    BASTION_R41_THRW_ANIM = 3187,
    BASTION_T00_NTRO_ANIM = 3188,
    BASTION_FX_ANIM_START = 3189,
    BASTION_FX_ANIM_START_RESET = 3188,
    BASTION_ANIM_END = 3189,
    BASTION_ANIM_END_RESET = 3188,
    BLOB_ANIM_START = 3189,
    BLOB_ANIM_START_RESET = 3188,
    BLOB_A00_STND_ANIM = 3189,
    BLOB_A10_CRCH_ANIM = 3190,
    BLOB_A20_WALK_ANIM = 3191,
    BLOB_A21_WALK_ANIM = 3192,
    BLOB_A22_WALK_ANIM = 3193,
    BLOB_A23_WALK_ANIM = 3194,
    BLOB_A24_WALK_ANIM = 3195,
    BLOB_A25_WALK_ANIM = 3196,
    BLOB_A26_WALK_ANIM = 3197,
    BLOB_A27_WALK_ANIM = 3198,
    BLOB_A40_DSHF_ANIM = 3199,
    BLOB_A50_DSHB_ANIM = 3200,
    BLOB_A60_STPR_ANIM = 3201,
    BLOB_A70_STPL_ANIM = 3202,
    BLOB_A80_SRUN_ANIM = 3203,
    BLOB_B00_SRCF_ANIM = 3204,
    BLOB_B10_SRCF_ANIM = 3205,
    BLOB_B20_SRCF_ANIM = 3206,
    BLOB_B30_SRCF_ANIM = 3207,
    BLOB_B40_SRCB_ANIM = 3208,
    BLOB_B50_SRCL_ANIM = 3209,
    BLOB_B60_SRCL_ANIM = 3210,
    BLOB_B70_SRCL_ANIM = 3211,
    BLOB_B80_SRCR_ANIM = 3212,
    BLOB_C00_CRCF_ANIM = 3219,
    BLOB_C10_CRCF_ANIM = 3220,
    BLOB_C20_CRCL_ANIM = 3221,
    BLOB_C30_CRCL_ANIM = 3222,
    BLOB_D00_SBLK_ANIM = 3223,
    BLOB_D10_SBLK_ANIM = 3224,
    BLOB_D20_ABLK_ANIM = 3225,
    BLOB_E00_CBLK_ANIM = 3226,
    BLOB_F00_JMPU_ANIM = 3227,
    BLOB_F10_JMPF_ANIM = 3228,
    BLOB_F20_JMPB_ANIM = 3229,
    BLOB_F30_JMPL_ANIM = 3230,
    BLOB_G00_A0_S_ANIM = 3231,
    BLOB_G00_A1_S_ANIM = 3232,
    BLOB_G00_A2_S_ANIM = 3233,
    BLOB_G01_A0_S_ANIM = 3234,
    BLOB_G01_A1_S_ANIM = 3235,
    BLOB_G10_A0_S_ANIM = 3236,
    BLOB_G10_A1_S_ANIM = 3237,
    BLOB_G11_A0_S_ANIM = 3238,
    BLOB_G11_A1_S_ANIM = 3239,
    BLOB_G12_A0_S_ANIM = 3240,
    BLOB_G20_A0_S_ANIM = 3241,
    BLOB_G20_A1_S_ANIM = 3242,
    BLOB_G21_A0_S_ANIM = 3243,
    BLOB_G21_A1_S_ANIM = 3244,
    BLOB_G21_A2_S_ANIM = 3245,
    BLOB_G30_A0_S_ANIM = 3246,
    BLOB_G30_A1_S_ANIM = 3247,
    BLOB_G30_A2_S_ANIM = 3248,
    BLOB_G31_A0_S_ANIM = 3249,
    BLOB_H00_A0_C_ANIM = 3250,
    BLOB_H10_A0_C_ANIM = 3251,
    BLOB_H20_A0_C_ANIM = 3252,
    BLOB_H30_A0_C_ANIM = 3253,
    BLOB_H40_A0_C_ANIM = 3254,
    BLOB_I00_A0_J_ANIM = 3255,
    BLOB_I10_A0_J_ANIM = 3256,
    BLOB_I11_A0_J_ANIM = 3257,
    BLOB_I20_A0_J_ANIM = 3258,
    BLOB_I30_A0_J_ANIM = 3259,
    BLOB_I30_A1_J_ANIM = 3260,
    BLOB_J00_GRND_ANIM = 3261,
    BLOB_J01_GRND_ANIM = 3262,
    BLOB_K00_MISC_ANIM = 3263,
    BLOB_K01_MISC_ANIM = 3264,
    BLOB_K10_MISC_ANIM = 3265,
    BLOB_L01_SPCL_ANIM = 3266,
    BLOB_L10_SPCL_ANIM = 3267,
    BLOB_L11_SPCL_ANIM = 3268,
    BLOB_L20_SPCL_ANIM = 3269,
    BLOB_L21_SPCL_ANIM = 3270,
    BLOB_L22_SPCL_ANIM = 3271,
    BLOB_L30_SPCL_ANIM = 3272,
    BLOB_L31_SPCL_ANIM = 3273,
    BLOB_L40_SPCL_ANIM = 3274,
    BLOB_M00_SUPR_ANIM = 3275,
    BLOB_M01_SUPR_ANIM = 3276,
    BLOB_M02_SUPR_ANIM = 3277,
    BLOB_M10_SUPR_ANIM = 3278,
    BLOB_M11_SUPR_ANIM = 3279,
    BLOB_M12_SUPR_ANIM = 3280,
    BLOB_M20_SUPR_ANIM = 3281,
    BLOB_M30_SUPR_ANIM = 3282,
    BLOB_N00_ASPC_ANIM = 3283,
    BLOB_P00_CNTR_ANIM = 3284,
    BLOB_P01_CNTR_ANIM = 3285,
    BLOB_P02_CNTR_ANIM = 3286,
    BLOB_P10_ACNT_ANIM = 3287,
    BLOB_P11_ACNT_ANIM = 3288,
    BLOB_P20_CNTR_ANIM = 3289,
    BLOB_P30_CNTR_ANIM = 3290,
    BLOB_P40_CNTR_ANIM = 3291,
    BLOB_Q00_TANT_ANIM = 3292,
    BLOB_Q10_TANT_ANIM = 3293,
    BLOB_R00_THRW_ANIM = 3294,
    BLOB_R01_ATHW_ANIM = 3295,
    BLOB_R10_THRW_ANIM = 3296,
    BLOB_R11_THRW_ANIM = 3297,
    BLOB_R20_THRW_ANIM = 3298,
    BLOB_R21_THRW_ANIM = 3299,
    BLOB_R30_THRW_ANIM = 3300,
    BLOB_R31_THRW_ANIM = 3301,
    BLOB_SB10_BNC_ANIM = 3302,
    BLOB_SLA0_CNT_ANIM = 3303,
    BLOB_SLA1_CNT_ANIM = 3304,
    BLOB_SLB0_CNT_ANIM = 3305,
    BLOB_SLB1_CNT_ANIM = 3306,
    BLOB_T00_NTRO_ANIM = 3307,
    BLOB_FX_ANIM_START = 3308,
    BLOB_FX_ANIM_START_RESET = 3307,
    BLOB_ANIM_END = 3308,
    BLOB_ANIM_END_RESET = 3307,
    PYRO_ANIM_START = 3308,
    PYRO_ANIM_START_RESET = 3307,
    PYRO_A00_STND_ANIM = 3308,
    PYRO_A10_CRCH_ANIM = 3309,
    PYRO_A20_WALK_ANIM = 3310,
    PYRO_A21_WALK_ANIM = 3311,
    PYRO_A22_WALK_ANIM = 3312,
    PYRO_A23_WALK_ANIM = 3313,
    PYRO_A24_WALK_ANIM = 3314,
    PYRO_A25_WALK_ANIM = 3315,
    PYRO_A26_WALK_ANIM = 3316,
    PYRO_A27_WALK_ANIM = 3317,
    PYRO_A40_DSHF_ANIM = 3318,
    PYRO_A50_DSHB_ANIM = 3319,
    PYRO_A60_STPR_ANIM = 3320,
    PYRO_A70_STPL_ANIM = 3321,
    PYRO_A80_SRUN_ANIM = 3322,
    PYRO_B00_SRCF_ANIM = 3323,
    PYRO_B10_SRCF_ANIM = 3324,
    PYRO_B20_SRCF_ANIM = 3325,
    PYRO_B30_SRCF_ANIM = 3326,
    PYRO_B40_SRCB_ANIM = 3327,
    PYRO_B50_SRCL_ANIM = 3328,
    PYRO_B60_SRCL_ANIM = 3329,
    PYRO_B70_SRCL_ANIM = 3330,
    PYRO_B80_SRCR_ANIM = 3331,
    PYRO_C00_CRCF_ANIM = 3332,
    PYRO_C10_CRCF_ANIM = 3333,
    PYRO_C20_CRCL_ANIM = 3334,
    PYRO_C30_CRCL_ANIM = 3335,
    PYRO_D00_SBLK_ANIM = 3336,
    PYRO_D10_SBLK_ANIM = 3337,
    PYRO_D20_ABLK_ANIM = 3338,
    PYRO_E00_CBLK_ANIM = 3339,
    PYRO_F00_JMPU_ANIM = 3340,
    PYRO_F10_JMPF_ANIM = 3341,
    PYRO_F20_JMPB_ANIM = 3342,
    PYRO_F30_JMPL_ANIM = 3343,
    PYRO_G00_A0_S_ANIM = 3344,    // guess
    PYRO_G00_A1_S_ANIM = 3345,    // guess
    PYRO_G01_A0_S_ANIM = 3346,    // guess
    PYRO_G01_A1_S_ANIM = 3347,    // guess
    PYRO_G10_A0_S_ANIM = 3348,    // guess
    PYRO_G10_A1_S_ANIM = 3349,    // guess
    PYRO_G11_A0_S_ANIM = 3350,    // guess
    PYRO_G12_A0_S_ANIM = 3351,    // guess
    PYRO_G20_A0_S_ANIM = 3352,    // guess
    PYRO_G21_A0_S_ANIM = 3353,    // guess
    PYRO_G21_A1_S_ANIM = 3354,    // guess
    PYRO_G21_A2_S_ANIM = 3355,    // guess
    PYRO_G22_A0_S_ANIM = 3356,    // guess
    PYRO_G30_A0_S_ANIM = 3357,    // guess
    PYRO_G30_A1_S_ANIM = 3358,    // guess
    PYRO_G30_A2_S_ANIM = 3359,    // guess
    PYRO_G31_A0_S_ANIM = 3360,    // guess
    PYRO_G32_A0_S_ANIM = 3361,    // guess
    PYRO_H00_A0_C_ANIM = 3362,    // guess
    PYRO_H01_A0_C_ANIM = 3363,    // guess
    PYRO_H10_A0_C_ANIM = 3364,    // guess
    PYRO_H20_A0_C_ANIM = 3365,    // guess
    PYRO_H21_A0_C_ANIM = 3366,    // guess
    PYRO_H30_A0_C_ANIM = 3367,    // guess
    PYRO_H40_A0_C_ANIM = 3368,    // guess
    PYRO_I00_A0_J_ANIM = 3369,    // guess
    PYRO_I01_A0_J_ANIM = 3370,    // guess
    PYRO_I10_A0_J_ANIM = 3371,    // guess
    PYRO_I11_A0_J_ANIM = 3372,    // guess
    PYRO_I20_A0_J_ANIM = 3373,    // guess
    PYRO_I21_A0_J_ANIM = 3374,    // guess
    PYRO_I30_A0_J_ANIM = 3375,    // guess
    PYRO_I31_A0_J_ANIM = 3376,    // guess
    PYRO_I32_A0_J_ANIM = 3377,    // guess
    PYRO_I33_A0_J_ANIM = 3378,    // guess
    PYRO_J00_GRND_ANIM = 3380,
    PYRO_K00_MISC_ANIM = 3381,    // guess
    PYRO_K01_MISC_ANIM = 3382,    // guess
    PYRO_K10_MISC_ANIM = 3383,    // guess
    PYRO_L00_SPCL_ANIM = 3384,    // guess
    PYRO_L10_SPCL_ANIM = 3385,    // guess
    PYRO_L20_SPCL_ANIM = 3386,    // guess
    PYRO_L30_SPCL_ANIM = 3387,    // guess
    PYRO_L40_SPCL_ANIM = 3388,    // guess
    PYRO_L50_SPCL_ANIM = 3389,    // guess
    PYRO_L60_SPCL_ANIM = 3390,    // guess
    PYRO_L70_SPCL_ANIM = 3391,    // guess
    PYRO_M00_SUPR_ANIM = 3392,    // guess
    PYRO_M10_SUPR_ANIM = 3393,    // guess
    PYRO_M20_SUPR_ANIM = 3394,    // guess
    PYRO_M30_SUPR_ANIM = 3395,    // guess
    PYRO_M31_SUPR_ANIM = 3396,    // guess
    PYRO_M32_SUPR_ANIM = 3397,    // guess
    PYRO_N00_ASPC_ANIM = 3398,    // guess
    PYRO_N10_ASPC_ANIM = 3399,    // guess
    PYRO_O00_ASUP_ANIM = 3400,    // guess
    PYRO_P00_CNTR_ANIM = 3401,    // guess
    PYRO_P01_CNTR_ANIM = 3406,
    PYRO_P02_CNTR_ANIM = 3407,
    PYRO_P10_ACNT_ANIM = 3408,
    PYRO_P11_ACNT_ANIM = 3409,
    PYRO_P20_CNTR_ANIM = 3410,
    PYRO_P30_CNTR_ANIM = 3411,
    PYRO_P40_CNTR_ANIM = 3412,
    PYRO_Q00_TANT_ANIM = 3413,
    PYRO_Q10_TANT_ANIM = 3414,
    PYRO_R00_THRW_ANIM = 3415,
    PYRO_R01_ATHW_ANIM = 3416,
    PYRO_R10_THRW_ANIM = 3417,
    PYRO_R11_THRW_ANIM = 3418,
    PYRO_R20_THRW_ANIM = 3419,
    PYRO_R21_THRW_ANIM = 3420,
    PYRO_R30_THRW_ANIM = 3421,
    PYRO_R31_THRW_ANIM = 3422,
    PYRO_R40_ATHW_ANIM = 3423,
    PYRO_R41_ATHW_ANIM = 3424,
    PYRO_T00_NTRO_ANIM = 3425,
    PYRO_FX_ANIM_START = 3426,
    PYRO_FX_ANIM_START_RESET = 3425,
    PYRO_ANIM_END = 3426,
    PYRO_ANIM_END_RESET = 3425,
    MANHATTAN_ANIM_START = 3426,
    MANHATTAN_ANIM_START_RESET = 3425,
    MANHATTAN_HELIC_00_ANIM = 3426,
    MANHATTAN_SJ00_TNZ_ANIM = 3427,
    MANHATTAN_SJ01_TNZ_ANIM = 3428,
    MANHATTAN_SJ10_TNZ_ANIM = 3429,
    MANHATTAN_SJ11_TNZ_ANIM = 3430,
    MANHATTAN_SJ12_TNZ_ANIM = 3431,    // guess
    MANHATTAN_SJ13_TNZ_ANIM = 3432,    // guess
    MANHATTAN_SJ14_TNZ_ANIM = 3433,    // guess
    MANHATTAN_SJ15_TNZ_ANIM = 3434,    // guess
    MANHATTAN_SJ16_TNZ_ANIM = 3435,    // guess
    MANHATTAN_SJ17_TNZ_ANIM = 3436,    // guess
    MANHATTAN_SJ18_TNZ_ANIM = 3437,    // guess
    MANHATTAN_SJ19_TNZ_ANIM = 3438,    // guess
    MANHATTAN_SJ20_TNZ_ANIM = 3439,    // guess
    MANHATTAN_SJ30_TNZ_ANIM = 3440,    // guess
    MANHATTAN_SJ31_TNZ_ANIM = 3441,    // guess
    MANHATTAN_SJ40_TNZ_ANIM = 3442,    // guess
    MANHATTAN_SJ41_TNZ_ANIM = 3443,    // guess
    MANHATTAN_SJ50_TNZ_ANIM = 3444,    // guess
    MANHATTAN_SJ51_TNZ_ANIM = 3445,    // guess
    MANHATTAN_SJ60_TNZ_ANIM = 3446,    // guess
    MANHATTAN_SJ61_TNZ_ANIM = 3447,    // guess
    MANHATTAN_SJ70_TNZ_ANIM = 3448,    // guess
    MANHATTAN_SJ71_TNZ_ANIM = 3449,    // guess
    MANHATTAN_SK00_BUM_ANIM = 3450,    // guess
    MANHATTAN_SK01_BUM_ANIM = 3451,    // guess
    MANHATTAN_SK10_RAT_ANIM = 3452,    // guess
    MANHATTAN_SM00_SEQ_ANIM = 3453,    // guess
    MANHATTAN_SM01_SEQ_ANIM = 3454,    // guess
    MANHATTAN_SM10_SEQ_ANIM = 3455,    // guess
    MANHATTAN_SM11_SEQ_ANIM = 3456,    // guess
    MANHATTAN_SM30_SEQ_ANIM = 3457,    // guess
    MANHATTAN_SM31_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SM40_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SM41_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SM50_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SM51_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SM60_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SM61_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SM80_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SM81_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SMB0_SEQ_ANIM = 3458,    // guess
    MANHATTAN_SMB1_SEQ_ANIM = 3458,    // guess
    MANHATTAN_FX_ANIM_START = 3458,    // guess
    MANHATTAN_ANIM_END = 3459,
    MANHATTAN_ANIM_END_RESET = 3458,    // guess
    SAVAGE_ANIM_START = 3459,
    SAVAGE_ANIM_START_RESET = 3458,
    SAVAGE_PTERA_00_ANIM = 3459,
    SAVAGE_SJ00_TNZ_ANIM = 3460,    // guess
    SAVAGE_SJ01_TNZ_ANIM = 3461,    // guess
    SAVAGE_SJ10_TNZ_ANIM = 3462,    // guess
    SAVAGE_SJ11_TNZ_ANIM = 3463,    // guess
    SAVAGE_SJ20_TNZ_ANIM = 3464,    // guess
    SAVAGE_SJ21_TNZ_ANIM = 3465,    // guess
    SAVAGE_SJ30_TNZ_ANIM = 3466,    // guess
    SAVAGE_SJ31_TNZ_ANIM = 3467,    // guess
    SAVAGE_SJ40_TNZ_ANIM = 3468,    // guess
    SAVAGE_SJ41_TNZ_ANIM = 3469,    // guess
    SAVAGE_SM00_SEQ_ANIM = 3470,    // guess
    SAVAGE_SM01_SEQ_ANIM = 3471,    // guess
    SAVAGE_SM10_SEQ_ANIM = 3472,    // guess
    SAVAGE_SM11_SEQ_ANIM = 3473,    // guess
    SAVAGE_SM30_SEQ_ANIM = 3474,    // guess
    SAVAGE_SM31_SEQ_ANIM = 3475,    // guess
    SAVAGE_SM40_SEQ_ANIM = 3476,    // guess
    SAVAGE_SM41_SEQ_ANIM = 3477,    // guess
    SAVAGE_SM50_SEQ_ANIM = 3478,    // guess
    SAVAGE_SM51_SEQ_ANIM = 3479,    // guess
    SAVAGE_SM60_SEQ_ANIM = 3480,    // guess
    SAVAGE_SM61_SEQ_ANIM = 3481,    // guess
    SAVAGE_SM70_SEQ_ANIM = 3482,    // guess
    SAVAGE_SM71_SEQ_ANIM = 3483,    // guess
    SAVAGE_SM80_SEQ_ANIM = 3484,    // guess
    SAVAGE_SM81_SEQ_ANIM = 3485,    // guess
    SAVAGE_SMB0_SEQ_ANIM = 3486,    // guess
    SAVAGE_SMB1_SEQ_ANIM = 3486,    // guess
    SAVAGE_FX_ANIM_START = 3486,    // guess
    SAVAGE_ANIM_END = 3487,
    SAVAGE_ANIM_END_RESET = 3486,    // guess
    XMANSION_ANIM_START = 3487,
    XMANSION_ANIM_START_RESET = 3486,
    XMANSION_SGRLA_01_ANIM = 3487,
    XMANSION_SGRLA_02_ANIM = 3488,
    XMANSION_SGRLA_03_ANIM = 3489,
    XMANSION_SGRLA_04_ANIM = 3490,
    XMANSION_SGRLB_01_ANIM = 3491,
    XMANSION_SGRLB_02_ANIM = 3492,
    XMANSION_SJ00_TNZ_ANIM = 3493,    // guess
    XMANSION_SJ01_TNZ_ANIM = 3494,    // guess
    XMANSION_SJ50_TNZ_ANIM = 3495,    // guess
    XMANSION_SJ51_TNZ_ANIM = 3496,    // guess
    XMANSION_SJ60_TNZ_ANIM = 3497,    // guess
    XMANSION_SJ61_TNZ_ANIM = 3498,    // guess
    XMANSION_SJ70_TNZ_ANIM = 3499,    // guess
    XMANSION_SJ71_TNZ_ANIM = 3500,    // guess
    XMANSION_SJ80_TNZ_ANIM = 3501,    // guess
    XMANSION_SJ81_TNZ_ANIM = 3502,    // guess
    XMANSION_SJA0_TNZ_ANIM = 3503,    // guess
    XMANSION_SJA1_TNZ_ANIM = 3504,    // guess
    XMANSION_SJB0_TNZ_ANIM = 3505,    // guess
    XMANSION_SJB1_TNZ_ANIM = 3506,    // guess
    XMANSION_SM00_SEQ_ANIM = 3507,    // guess
    XMANSION_SM01_SEQ_ANIM = 3508,    // guess
    XMANSION_SM10_SEQ_ANIM = 3509,    // guess
    XMANSION_SM11_SEQ_ANIM = 3510,    // guess
    XMANSION_SM30_SEQ_ANIM = 3511,    // guess
    XMANSION_SM31_SEQ_ANIM = 3512,    // guess
    XMANSION_SM40_SEQ_ANIM = 3513,    // guess
    XMANSION_SM41_SEQ_ANIM = 3514,    // guess
    XMANSION_SM50_SEQ_ANIM = 3515,    // guess
    XMANSION_SM51_SEQ_ANIM = 3516,    // guess
    XMANSION_SM60_SEQ_ANIM = 3517,    // guess
    XMANSION_SM61_SEQ_ANIM = 3518,    // guess
    XMANSION_SM80_SEQ_ANIM = 3519,    // guess
    XMANSION_SM81_SEQ_ANIM = 3520,    // guess
    XMANSION_SMB0_SEQ_ANIM = 3521,    // guess
    XMANSION_SMB1_SEQ_ANIM = 3521,    // guess
    XMANSION_FX_ANIM_START = 3521,    // guess
    XMANSION_ANIM_END = 3522,
    XMANSION_ANIM_END_RESET = 3521,    // guess
    DANGER_ANIM_START = 3522,
    DANGER_ANIM_START_RESET = 3521,
    DANGER_CHARI_00_ANIM = 3522,
    DANGER_SK01_BUM_ANIM = 3523,
    DANGER_SM00_SEQ_ANIM = 3524,
    DANGER_SM01_SEQ_ANIM = 3525,
    DANGER_SM10_SEQ_ANIM = 3526,
    DANGER_SM11_SEQ_ANIM = 3527,
    DANGER_SM30_SEQ_ANIM = 3528,
    DANGER_SM31_SEQ_ANIM = 3529,
    DANGER_SM40_SEQ_ANIM = 3530,
    DANGER_SM41_SEQ_ANIM = 3531,
    DANGER_SM50_SEQ_ANIM = 3532,
    DANGER_SM51_SEQ_ANIM = 3533,
    DANGER_SM60_SEQ_ANIM = 3534,
    DANGER_SM61_SEQ_ANIM = 3535,
    DANGER_SM80_SEQ_ANIM = 3536,
    DANGER_SM81_SEQ_ANIM = 3537,
    DANGER_SMB0_SEQ_ANIM = 3538,
    DANGER_SMB1_SEQ_ANIM = 3539,
    DANGER_FX_ANIM_START = 3540,
    DANGER_ANIM_END = 3541,
    DANGER_ANIM_END_RESET = 3540,
    SPACE_ANIM_START = 3541,
    SPACE_ANIM_START_RESET = 3540,
    SPACE_BOT01_00_ANIM = 3541,
    SPACE_BOT02_00_ANIM = 3542,
    SPACE_BOT03_00_ANIM = 3543,
    SPACE_SJ00_TNZ_ANIM = 3544,
    SPACE_SJ01_TNZ_ANIM = 3545,
    SPACE_SJ10_TNZ_ANIM = 3546,
    SPACE_SJ11_TNZ_ANIM = 3547,
    SPACE_SK01_BUM_ANIM = 3548,
    SPACE_SM00_SEQ_ANIM = 3549,
    SPACE_SM01_SEQ_ANIM = 3550,
    SPACE_SM10_SEQ_ANIM = 3551,
    SPACE_SM11_SEQ_ANIM = 3552,
    SPACE_SM30_SEQ_ANIM = 3553,
    SPACE_SM31_SEQ_ANIM = 3554,
    SPACE_SM40_SEQ_ANIM = 3555,
    SPACE_SM41_SEQ_ANIM = 3556,
    SPACE_SM50_SEQ_ANIM = 3557,
    SPACE_SM51_SEQ_ANIM = 3558,
    SPACE_SM60_SEQ_ANIM = 3559,
    SPACE_SM61_SEQ_ANIM = 3560,
    SPACE_SM80_SEQ_ANIM = 3561,
    SPACE_SM81_SEQ_ANIM = 3562,
    SPACE_SMB0_SEQ_ANIM = 3563,
    SPACE_SMB1_SEQ_ANIM = 3564,
    SPACE_FX_ANIM_START = 3565,
    SPACE_ANIM_END = 3566,
    SPACE_ANIM_END_RESET = 3565,
    MORLOCK_ANIM_START = 3566,
    MORLOCK_ANIM_START_RESET = 3565,
    MORLOCK_MORLO_00_ANIM = 3566,
    MORLOCK_RAT_00_ANIM = 3567,
    MORLOCK_SJ00_TNZ_ANIM = 3568,
    MORLOCK_SJ01_TNZ_ANIM = 3569,
    MORLOCK_SJ10_TNZ_ANIM = 3570,
    MORLOCK_SJ11_TNZ_ANIM = 3571,
    MORLOCK_SJ20_TNZ_ANIM = 3572,
    MORLOCK_SJ21_TNZ_ANIM = 3573,
    MORLOCK_SK01_BUM_ANIM = 3574,
    MORLOCK_SM00_SEQ_ANIM = 3575,
    MORLOCK_SM01_SEQ_ANIM = 3576,
    MORLOCK_SM10_SEQ_ANIM = 3577,
    MORLOCK_SM11_SEQ_ANIM = 3578,
    MORLOCK_SM30_SEQ_ANIM = 3579,
    MORLOCK_SM31_SEQ_ANIM = 3580,
    MORLOCK_SM40_SEQ_ANIM = 3581,
    MORLOCK_SM41_SEQ_ANIM = 3582,
    MORLOCK_SM50_SEQ_ANIM = 3583,
    MORLOCK_SM51_SEQ_ANIM = 3584,
    MORLOCK_SM60_SEQ_ANIM = 3585,
    MORLOCK_SM61_SEQ_ANIM = 3586,
    MORLOCK_SM80_SEQ_ANIM = 3587,
    MORLOCK_SM81_SEQ_ANIM = 3588,
    MORLOCK_SMB0_SEQ_ANIM = 3589,
    MORLOCK_SMB1_SEQ_ANIM = 3590,
    MORLOCK_FX_ANIM_START = 3591,
    MORLOCK_ANIM_END = 3592,
    MORLOCK_ANIM_END_RESET = 3591,
    CITADEL_ANIM_START = 3592,
    CITADEL_ANIM_START_RESET = 3591,
    CITADEL_PTERA_00_ANIM = 3592,
    CITADEL_SJ00_TNZ_ANIM = 3593,
    CITADEL_SJ01_TNZ_ANIM = 3594,
    CITADEL_SK01_BUM_ANIM = 3595,
    CITADEL_SM00_SEQ_ANIM = 3596,
    CITADEL_SM01_SEQ_ANIM = 3597,
    CITADEL_SM10_SEQ_ANIM = 3598,
    CITADEL_SM11_SEQ_ANIM = 3599,
    CITADEL_SM30_SEQ_ANIM = 3600,
    CITADEL_SM31_SEQ_ANIM = 3601,
    CITADEL_SM40_SEQ_ANIM = 3602,
    CITADEL_SM41_SEQ_ANIM = 3603,
    CITADEL_SM50_SEQ_ANIM = 3604,
    CITADEL_SM51_SEQ_ANIM = 3605,
    CITADEL_SM60_SEQ_ANIM = 3606,
    CITADEL_SM61_SEQ_ANIM = 3607,
    CITADEL_SM80_SEQ_ANIM = 3608,
    CITADEL_SM81_SEQ_ANIM = 3609,
    CITADEL_SMB0_SEQ_ANIM = 3610,
    CITADEL_SMB1_SEQ_ANIM = 3611,
    CITADEL_FX_ANIM_START = 3612,
    CITADEL_ANIM_END = 3613,
    CITADEL_ANIM_END_RESET = 3612,
    EGYPT_ANIM_START = 3613,
    EGYPT_ANIM_START_RESET = 3612,
    EGYPT_APOCA_00_ANIM = 3613,
    EGYPT_SJ00_TNZ_ANIM = 3614,    // guess
    EGYPT_SJ01_TNZ_ANIM = 3615,    // guess
    EGYPT_SJ10_TNZ_ANIM = 3616,    // guess
    EGYPT_SJ11_TNZ_ANIM = 3617,    // guess
    EGYPT_SJ40_TNZ_ANIM = 3618,    // guess
    EGYPT_SJ41_TNZ_ANIM = 3619,    // guess
    EGYPT_SJ50_TNZ_ANIM = 3620,    // guess
    EGYPT_SJ51_TNZ_ANIM = 3621,    // guess
    EGYPT_SJ60_TNZ_ANIM = 3622,    // guess
    EGYPT_SJ61_TNZ_ANIM = 3623,    // guess
    EGYPT_SK01_BUM_ANIM = 3624,    // guess
    EGYPT_SM00_SEQ_ANIM = 3625,    // guess
    EGYPT_SM01_SEQ_ANIM = 3626,    // guess
    EGYPT_SM10_SEQ_ANIM = 3627,    // guess
    EGYPT_SM11_SEQ_ANIM = 3628,    // guess
    EGYPT_SM30_SEQ_ANIM = 3629,    // guess
    EGYPT_SM31_SEQ_ANIM = 3630,    // guess
    EGYPT_SM40_SEQ_ANIM = 3631,    // guess
    EGYPT_SM41_SEQ_ANIM = 3632,    // guess
    EGYPT_SM50_SEQ_ANIM = 3633,    // guess
    EGYPT_SM51_SEQ_ANIM = 3634,    // guess
    EGYPT_SM60_SEQ_ANIM = 3635,    // guess
    EGYPT_SM61_SEQ_ANIM = 3636,    // guess
    EGYPT_SM80_SEQ_ANIM = 3637,    // guess
    EGYPT_SM81_SEQ_ANIM = 3638,    // guess
    EGYPT_SMB0_SEQ_ANIM = 3639,    // guess
    EGYPT_SMB1_SEQ_ANIM = 3640,    // guess
    EGYPT_FX_ANIM_START = 3641,    // guess
    EGYPT_ANIM_END = 3642,    // guess
    EGYPT_ANIM_END_RESET = 3641,    // guess
    BAR_ANIM_START = 3642,    // guess
    BAR_ANIM_START_RESET = 3641,    // guess
    BAR_SJ00_TNZ_ANIM = 3642,    // guess
    BAR_SJ01_TNZ_ANIM = 3643,    // guess
    BAR_SJ10_TNZ_ANIM = 3644,    // guess
    BAR_SJ11_TNZ_ANIM = 3645,    // guess
    BAR_SK01_BUM_ANIM = 3646,    // guess
    BAR_SM00_SEQ_ANIM = 3647,    // guess
    BAR_SM01_SEQ_ANIM = 3648,    // guess
    BAR_SM10_SEQ_ANIM = 3649,    // guess
    BAR_SM11_SEQ_ANIM = 3650,    // guess
    BAR_SM30_SEQ_ANIM = 3651,    // guess
    BAR_SM31_SEQ_ANIM = 3652,    // guess
    BAR_SM40_SEQ_ANIM = 3653,    // guess
    BAR_SM41_SEQ_ANIM = 3654,    // guess
    BAR_SM50_SEQ_ANIM = 3655,    // guess
    BAR_SM51_SEQ_ANIM = 3656,    // guess
    BAR_SM60_SEQ_ANIM = 3657,    // guess
    BAR_SM61_SEQ_ANIM = 3658,    // guess
    BAR_SM80_SEQ_ANIM = 3659,    // guess
    BAR_SM81_SEQ_ANIM = 3659,    // guess
    BAR_SMB0_SEQ_ANIM = 3659,    // guess
    BAR_SMB1_SEQ_ANIM = 3659,    // guess
    BAR_FX_ANIM_START = 3659,    // guess
    BAR_ANIM_END = 3660,
    BAR_ANIM_END_RESET = 3659,    // guess
    GAME_ANIMS_END = 3660
};
enum ASYNC_FLAGS {
    ASYNC_RESIDENT_FLAG = 1,
    ASYNC_DECOMPRESS_FLAG = 2
};
enum FILEIO_CD_STATE {
    CD_NULL_STATE = 0,
    CD_SEEK_STATE = 1,
    CD_WAIT_1_STATE = 2,
    CD_READ_STATE = 3,
    CD_WAIT_2_STATE = 4
};
enum FILE_ENUM {
    CDFILE_PSXDATA_MOVIES_PAL_MARVEL_STR = 0,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ACTIVISN_STR = 1,
    CDFILE_PSXDATA_MOVIES_PAL_PXLOGO_STR = 2,
    CDFILE_PSXDATA_MOVIES_PAL_INTRO_STR = 3,
    CDFILE_PSXDATA_MOVIES_PAL_CREDITS_STR = 4,
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY01_STR = 5,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY02_STR = 6,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY03_STR = 7,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY04_STR = 8,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY05_STR = 9,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY06_STR = 10,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY07_STR = 11,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY08_STR = 12,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY09_STR = 13,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY10_STR = 14,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY11A_STR = 15,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY11B_STR = 16,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY12_STR = 17,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY13_STR = 18,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY14_STR = 19,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY14B_STR = 20,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY15_STR = 21,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_STORY_STORY16_STR = 22,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_CYC_STR = 23,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_WOL_STR = 24,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_GAM_STR = 25,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_STO_STR = 26,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_BEA_STR = 27,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_PHO_STR = 28,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_TOA_STR = 29,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_MYS_STR = 30,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_SAB_STR = 31,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_MAG_STR = 32,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_NIG_STR = 33,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_ROG_STR = 34,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE00_ARC_FOR_STR = 35,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_JUG_STR = 36,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_PSY_STR = 37,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_HAV_STR = 38,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_LAD_STR = 39,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_BET_STR = 40,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_BIS_STR = 41,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_DAR_STR = 42,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_SNA_STR = 43,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_SNB_STR = 44,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_BAS_STR = 45,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_BLO_STR = 46,    // new in this release
    CDFILE_PSXDATA_MOVIES_PAL_ARCADE01_ARC_PYR_STR = 47,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_MARVEL_STR = 48,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ACTIVISN_STR = 49,
    CDFILE_PSXDATA_MOVIES_NTSC_PXLOGO_STR = 50,
    CDFILE_PSXDATA_MOVIES_NTSC_INTRO_STR = 51,
    CDFILE_PSXDATA_MOVIES_NTSC_CREDITS_STR = 52,
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY01_STR = 53,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY02_STR = 54,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY03_STR = 55,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY04_STR = 56,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY05_STR = 57,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY06_STR = 58,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY07_STR = 59,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY08_STR = 60,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY09_STR = 61,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY10_STR = 62,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY11A_STR = 63,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY11B_STR = 64,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY12_STR = 65,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY13_STR = 66,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY14_STR = 67,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY14B_STR = 68,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY15_STR = 69,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_STORY_STORY16_STR = 70,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_CYC_STR = 71,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_WOL_STR = 72,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_GAM_STR = 73,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_STO_STR = 74,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_BEA_STR = 75,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_PHO_STR = 76,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_TOA_STR = 77,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_MYS_STR = 78,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_SAB_STR = 79,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_MAG_STR = 80,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_NIG_STR = 81,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_ROG_STR = 82,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE00_ARC_FOR_STR = 83,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_JUG_STR = 84,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_PSY_STR = 85,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_HAV_STR = 86,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_LAD_STR = 87,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_BET_STR = 88,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_BIS_STR = 89,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_DAR_STR = 90,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_SNA_STR = 91,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_SNB_STR = 92,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_BAS_STR = 93,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_BLO_STR = 94,    // new in this release
    CDFILE_PSXDATA_MOVIES_NTSC_ARCADE01_ARC_PYR_STR = 95,    // new in this release
    FILE_IOP_IOP_IMG = 96,
    FILE_IOP_PADMAN_IRX = 97,
    FILE_IOP_SIO2MAN_IRX = 98,
    FILE_IOP_SDRDRV_IRX = 99,
    FILE_IOP_LIBSD_IRX = 100,
    FILE_IOP_MEM2MB_IRX = 101,
    FILE_IOP_SNPROFIL_IRX = 102,
    FILE_IOP_MCSERV_IRX = 103,
    FILE_IOP_MCMEM_IRX = 104,
    FILE_IOP_PXAUDIO_IRX = 105,
    FILE_GAMEDATA_WAD = 106,
    FILE_ARCADE_BEAST_RAW = 107,    // new in this release
    FILE_ARCADE_BETSY_RAW = 108,    // new in this release
    FILE_ARCADE_BISHOP_RAW = 109,    // new in this release
    FILE_ARCADE_BLOB_RAW = 110,    // new in this release
    FILE_ARCADE_CYCLOPS_RAW = 111,    // new in this release
    FILE_ARCADE_DARKPHOENIX_RAW = 112,    // new in this release
    FILE_ARCADE_FORGE_RAW = 113,    // new in this release
    FILE_ARCADE_GAMBIT_RAW = 114,    // new in this release
    FILE_ARCADE_HAVOK_RAW = 115,    // new in this release
    FILE_ARCADE_JUGGERNAUT_RAW = 116,    // new in this release
    FILE_ARCADE_LADYDEATHSTRIKE_RAW = 117,    // new in this release
    FILE_ARCADE_MAGNETO_RAW = 118,    // new in this release
    FILE_ARCADE_MYSTIQUE_RAW = 119,    // new in this release
    FILE_ARCADE_NIGHTCRAWLER_RAW = 120,    // new in this release
    FILE_ARCADE_PHOENIX_RAW = 121,    // new in this release
    FILE_ARCADE_PSYLOCKE_RAW = 122,    // new in this release
    FILE_ARCADE_ROGUE_RAW = 123,    // new in this release
    FILE_ARCADE_SABRETOOTH_RAW = 124,    // new in this release
    FILE_ARCADE_STORM_RAW = 125,    // new in this release
    FILE_ARCADE_TOAD_RAW = 126,    // new in this release
    FILE_ARCADE_WOLVERINE_RAW = 127,    // new in this release
    FILE_ARCADE_FRENCH_BEAST_RAW = 128,    // new in this release
    FILE_ARCADE_FRENCH_BETSY_RAW = 129,    // new in this release
    FILE_ARCADE_FRENCH_BISHOP_RAW = 130,    // new in this release
    FILE_ARCADE_FRENCH_BLOB_RAW = 131,    // new in this release
    FILE_ARCADE_FRENCH_CYCLOPS_RAW = 132,    // new in this release
    FILE_ARCADE_FRENCH_DARKPHOENIX_RAW = 133,    // new in this release
    FILE_ARCADE_FRENCH_FORGE_RAW = 134,    // new in this release
    FILE_ARCADE_FRENCH_GAMBIT_RAW = 135,    // new in this release
    FILE_ARCADE_FRENCH_HAVOK_RAW = 136,    // new in this release
    FILE_ARCADE_FRENCH_JUGGERNAUT_RAW = 137,    // new in this release
    FILE_ARCADE_FRENCH_LADYDEATHSTRIKE_RAW = 138,    // new in this release
    FILE_ARCADE_FRENCH_MAGNETO_RAW = 139,    // new in this release
    FILE_ARCADE_FRENCH_MYSTIQUE_RAW = 140,    // new in this release
    FILE_ARCADE_FRENCH_NIGHTCRAWLER_RAW = 141,    // new in this release
    FILE_ARCADE_FRENCH_PHOENIX_RAW = 142,    // new in this release
    FILE_ARCADE_FRENCH_PSYLOCKE_RAW = 143,    // new in this release
    FILE_ARCADE_FRENCH_ROGUE_RAW = 144,    // new in this release
    FILE_ARCADE_FRENCH_SABERTOOTH_RAW = 145,    // new in this release
    FILE_ARCADE_FRENCH_STORM_RAW = 146,    // new in this release
    FILE_ARCADE_FRENCH_TOAD_RAW = 147,    // new in this release
    FILE_ARCADE_FRENCH_WOLVERINE_RAW = 148,    // new in this release
    FILE_ARCADE_GERMAN_BEAST_RAW = 149,    // new in this release
    FILE_ARCADE_GERMAN_BETSY_RAW = 150,    // new in this release
    FILE_ARCADE_GERMAN_BISHOP_RAW = 151,    // new in this release
    FILE_ARCADE_GERMAN_BLOB_RAW = 152,    // new in this release
    FILE_ARCADE_GERMAN_CYCLOPS_RAW = 153,    // new in this release
    FILE_ARCADE_GERMAN_DARKPHOENIX_RAW = 154,    // new in this release
    FILE_ARCADE_GERMAN_FORGE_RAW = 155,    // new in this release
    FILE_ARCADE_GERMAN_GAMBIT_RAW = 156,    // new in this release
    FILE_ARCADE_GERMAN_HAVOK_RAW = 157,    // new in this release
    FILE_ARCADE_GERMAN_JUGGERNAUT_RAW = 158,    // new in this release
    FILE_ARCADE_GERMAN_LADYDEATHSTRIKE_RAW = 159,    // new in this release
    FILE_ARCADE_GERMAN_MAGNETO_RAW = 160,    // new in this release
    FILE_ARCADE_GERMAN_MYSTIQUE_RAW = 161,    // new in this release
    FILE_ARCADE_GERMAN_NIGHTCRAWLER_RAW = 162,    // new in this release
    FILE_ARCADE_GERMAN_PHOENIX_RAW = 163,    // new in this release
    FILE_ARCADE_GERMAN_PYSLOCKE_RAW = 164,    // new in this release
    FILE_ARCADE_GERMAN_ROGUE_RAW = 165,    // new in this release
    FILE_ARCADE_GERMAN_SABERTOOTH_RAW = 166,    // new in this release
    FILE_ARCADE_GERMAN_STORM_RAW = 167,    // new in this release
    FILE_ARCADE_GERMAN_TOAD_RAW = 168,    // new in this release
    FILE_ARCADE_GERMAN_WOLVERINE_RAW = 169,    // new in this release
    FILE_ARENAS_BAR_BAR_ANIM_RTT = 170,
    FILE_ARENAS_BAR_BAR_P_PS2_BIN = 171,
    FILE_ARENAS_BAR_BAR_SETS_DTA = 172,
    FILE_ARENAS_BAR_EV_BAR_DTA = 173,
    FILE_ARENAS_BAR_EV_BAR_P_DTA = 174,
    FILE_ARENAS_BAR_FSOUND_WAD = 175,    // new in this release
    FILE_ARENAS_BAR_GSOUND_WAD = 176,    // new in this release
    FILE_ARENAS_BAR_SOUND_WAD = 177,
    FILE_ARENAS_BAR_TEXTURES_WAD = 178,
    FILE_ARENAS_CITADEL_CIT_ANIM_RTT = 179,
    FILE_ARENAS_CITADEL_CIT_P_PS2_BIN = 180,
    FILE_ARENAS_CITADEL_CIT_SETS_DTA = 181,
    FILE_ARENAS_CITADEL_EV_CIT_DTA = 182,
    FILE_ARENAS_CITADEL_EV_CIT_P_DTA = 183,
    FILE_ARENAS_CITADEL_FSOUND_WAD = 184,    // new in this release
    FILE_ARENAS_CITADEL_GSOUND_WAD = 185,    // new in this release
    FILE_ARENAS_CITADEL_SOUND_WAD = 186,
    FILE_ARENAS_CITADEL_TEXTURES_WAD = 187,
    FILE_ARENAS_DANGER_DAN_ANIM_RTT = 188,
    FILE_ARENAS_DANGER_DAN_P_PS2_BIN = 189,
    FILE_ARENAS_DANGER_DAN_SETS_DTA = 190,
    FILE_ARENAS_DANGER_EV_DAN_DTA = 191,
    FILE_ARENAS_DANGER_EV_DAN_P_DTA = 192,
    FILE_ARENAS_DANGER_EXTRAS_ROMANCHARIOT_CHARIOT_N_PS2_BIN = 193,
    FILE_ARENAS_DANGER_EXTRAS_ROMANCHARIOT_TEXTURES_WAD = 194,
    FILE_ARENAS_DANGER_FSOUND_WAD = 195,    // new in this release
    FILE_ARENAS_DANGER_GSOUND_WAD = 196,    // new in this release
    FILE_ARENAS_DANGER_SOUND_WAD = 197,
    FILE_ARENAS_DANGER_TEXTURES_WAD = 198,
    FILE_ARENAS_EGYPT_EGY_ANIM_RTT = 199,
    FILE_ARENAS_EGYPT_EGY_P_PS2_BIN = 200,
    FILE_ARENAS_EGYPT_EGY_SETS_DTA = 201,
    FILE_ARENAS_EGYPT_EV_EGY_DTA = 202,
    FILE_ARENAS_EGYPT_EV_EGY_P_DTA = 203,
    FILE_ARENAS_EGYPT_EXTRAS_APOC_APOC_N_PS2_BIN = 204,
    FILE_ARENAS_EGYPT_EXTRAS_APOC_TEXTURES_WAD = 205,
    FILE_ARENAS_EGYPT_FSOUND_WAD = 206,    // new in this release
    FILE_ARENAS_EGYPT_GSOUND_WAD = 207,    // new in this release
    FILE_ARENAS_EGYPT_SOUND_WAD = 208,
    FILE_ARENAS_EGYPT_TEXTURES_WAD = 209,
    FILE_ARENAS_MANHATTAN_EV_MAN_DTA = 210,
    FILE_ARENAS_MANHATTAN_EV_MAN_P_DTA = 211,
    FILE_ARENAS_MANHATTAN_EXTRAS_HELICOPTER_HELICOPTER_N_PS2_BIN = 212,
    FILE_ARENAS_MANHATTAN_EXTRAS_HELICOPTER_TEXTURES_WAD = 213,
    FILE_ARENAS_MANHATTAN_EXTRAS_RAT_RAT_N_PS2_BIN = 214,
    FILE_ARENAS_MANHATTAN_EXTRAS_RAT_TEXTURES_WAD = 215,
    FILE_ARENAS_MANHATTAN_FSOUND_WAD = 216,    // new in this release
    FILE_ARENAS_MANHATTAN_GSOUND_WAD = 217,    // new in this release
    FILE_ARENAS_MANHATTAN_MAN_ANIM_RTT = 218,
    FILE_ARENAS_MANHATTAN_MAN_P_PS2_BIN = 219,
    FILE_ARENAS_MANHATTAN_MAN_SETS_DTA = 220,
    FILE_ARENAS_MANHATTAN_SOUND_WAD = 221,
    FILE_ARENAS_MANHATTAN_TEXTURES_WAD = 222,
    FILE_ARENAS_MORLOCK_EV_MOR_DTA = 223,
    FILE_ARENAS_MORLOCK_EV_MOR_P_DTA = 224,
    FILE_ARENAS_MORLOCK_EXTRAS_RAT_RAT_N_PS2_BIN = 225,
    FILE_ARENAS_MORLOCK_EXTRAS_RAT_TEXTURES_WAD = 226,
    FILE_ARENAS_MORLOCK_FSOUND_WAD = 227,    // new in this release
    FILE_ARENAS_MORLOCK_GSOUND_WAD = 228,    // new in this release
    FILE_ARENAS_MORLOCK_MOR_ANIM_RTT = 229,
    FILE_ARENAS_MORLOCK_MOR_P_PS2_BIN = 230,
    FILE_ARENAS_MORLOCK_MOR_SETS_DTA = 231,
    FILE_ARENAS_MORLOCK_SOUND_WAD = 232,
    FILE_ARENAS_MORLOCK_TEXTURES_WAD = 233,
    FILE_ARENAS_SAVAGE_EV_SAV_DTA = 234,
    FILE_ARENAS_SAVAGE_EV_SAV_P_DTA = 235,
    FILE_ARENAS_SAVAGE_EXTRAS_PTERA_PTERA_N_PS2_BIN = 236,
    FILE_ARENAS_SAVAGE_EXTRAS_PTERA_TEXTURES_WAD = 237,
    FILE_ARENAS_SAVAGE_FSOUND_WAD = 238,    // new in this release
    FILE_ARENAS_SAVAGE_GSOUND_WAD = 239,    // new in this release
    FILE_ARENAS_SAVAGE_SAV_ANIM_RTT = 240,
    FILE_ARENAS_SAVAGE_SAV_P_PS2_BIN = 241,
    FILE_ARENAS_SAVAGE_SAV_SETS_DTA = 242,
    FILE_ARENAS_SAVAGE_SOUND_WAD = 243,
    FILE_ARENAS_SAVAGE_TEXTURES_WAD = 244,
    FILE_ARENAS_SPACE_EV_SPA_DTA = 245,
    FILE_ARENAS_SPACE_EV_SPA_P_DTA = 246,
    FILE_ARENAS_SPACE_EXTRAS_BOT1_BOT1_N_PS2_BIN = 247,
    FILE_ARENAS_SPACE_EXTRAS_BOT1_TEXTURES_WAD = 248,
    FILE_ARENAS_SPACE_EXTRAS_BOT2_BOT2_N_PS2_BIN = 249,
    FILE_ARENAS_SPACE_EXTRAS_BOT2_TEXTURES_WAD = 250,
    FILE_ARENAS_SPACE_EXTRAS_BOT3_BOT3_N_PS2_BIN = 251,
    FILE_ARENAS_SPACE_EXTRAS_BOT3_TEXTURES_WAD = 252,
    FILE_ARENAS_SPACE_FSOUND_WAD = 253,    // new in this release
    FILE_ARENAS_SPACE_GSOUND_WAD = 254,    // new in this release
    FILE_ARENAS_SPACE_SOUND_WAD = 255,
    FILE_ARENAS_SPACE_SPA_ANIM_RTT = 256,
    FILE_ARENAS_SPACE_SPA_P_PS2_BIN = 257,
    FILE_ARENAS_SPACE_SPA_SETS_DTA = 258,
    FILE_ARENAS_SPACE_TEXTURES_WAD = 259,
    FILE_ARENAS_XMANSION_EV_XMA_DTA = 260,
    FILE_ARENAS_XMANSION_EV_XMA_P_DTA = 261,
    FILE_ARENAS_XMANSION_EXTRAS_SCHOOLGIRLA_SCHOOLGIRLA_N_PS2_BIN = 262,
    FILE_ARENAS_XMANSION_EXTRAS_SCHOOLGIRLA_TEXTURES_WAD = 263,
    FILE_ARENAS_XMANSION_EXTRAS_SCHOOLGIRLB_SCHOOLGIRLB_N_PS2_BIN = 264,
    FILE_ARENAS_XMANSION_EXTRAS_SCHOOLGIRLB_TEXTURES_WAD = 265,
    FILE_ARENAS_XMANSION_FSOUND_WAD = 266,    // new in this release
    FILE_ARENAS_XMANSION_GSOUND_WAD = 267,    // new in this release
    FILE_ARENAS_XMANSION_SOUND_WAD = 268,
    FILE_ARENAS_XMANSION_TEXTURES_WAD = 269,
    FILE_ARENAS_XMANSION_XMA_ANIM_RTT = 270,
    FILE_ARENAS_XMANSION_XMA_P_PS2_BIN = 271,
    FILE_ARENAS_XMANSION_XMA_SETS_DTA = 272,
    FILE_CAMERAS_BAR_BA_INT01_CAM = 273,
    FILE_CAMERAS_CITADEL_CI_INT01_CAM = 274,
    FILE_CAMERAS_DANGER_DA_INT01_CAM = 275,
    FILE_CAMERAS_EGYPT_EG_INT01_CAM = 276,
    FILE_CAMERAS_MANHATTAN_MA_INT01_CAM = 277,
    FILE_CAMERAS_MORLOCK_MO_INT01_CAM = 278,
    FILE_CAMERAS_SAVAGE_SA_INT01_CAM = 279,
    FILE_CAMERAS_SPACE_SP_INT01_CAM = 280,
    FILE_CAMERAS_XMANSION_XM_CRT01_CAM = 281,
    FILE_CAMERAS_XMANSION_XM_INT01_CAM = 282,
    FILE_CHARACTERS_BASTION_BAS_MERG_DAT = 283,
    FILE_CHARACTERS_BASTION_BAS_MERG_DT2 = 284,
    FILE_CHARACTERS_BASTION_BAS_N_PS2_BIN = 285,
    FILE_CHARACTERS_BASTION_BAS1_DTA = 286,
    FILE_CHARACTERS_BASTION_FSOUND_WAD = 287,    // new in this release
    FILE_CHARACTERS_BASTION_GSOUND_WAD = 288,    // new in this release
    FILE_CHARACTERS_BASTION_SOUND_WAD = 289,
    FILE_CHARACTERS_BASTION_TEXTURES_WAD = 290,
    FILE_CHARACTERS_BASTION10_BAS_N_PS2_BIN = 291,
    FILE_CHARACTERS_BASTION10_TEXTURES_WAD = 292,
    FILE_CHARACTERS_BASTION2_BAS_N_PS2_BIN = 293,
    FILE_CHARACTERS_BASTION2_TEXTURES_WAD = 294,
    FILE_CHARACTERS_BASTION3_BAS_N_PS2_BIN = 295,
    FILE_CHARACTERS_BASTION3_TEXTURES_WAD = 296,
    FILE_CHARACTERS_BASTION4_BAS_N_PS2_BIN = 297,
    FILE_CHARACTERS_BASTION4_TEXTURES_WAD = 298,
    FILE_CHARACTERS_BASTION5_BAS_N_PS2_BIN = 299,
    FILE_CHARACTERS_BASTION5_TEXTURES_WAD = 300,
    FILE_CHARACTERS_BASTION6_BAS_N_PS2_BIN = 301,
    FILE_CHARACTERS_BASTION6_TEXTURES_WAD = 302,
    FILE_CHARACTERS_BASTION7_BAS_N_PS2_BIN = 303,
    FILE_CHARACTERS_BASTION7_TEXTURES_WAD = 304,
    FILE_CHARACTERS_BASTION8_BAS_N_PS2_BIN = 305,
    FILE_CHARACTERS_BASTION8_TEXTURES_WAD = 306,
    FILE_CHARACTERS_BASTION9_BAS_N_PS2_BIN = 307,
    FILE_CHARACTERS_BASTION9_TEXTURES_WAD = 308,
    FILE_CHARACTERS_BEAST_BEA_MERG_DAT = 309,
    FILE_CHARACTERS_BEAST_BEA_MERG_DT2 = 310,
    FILE_CHARACTERS_BEAST_BEA_N_PS2_BIN = 311,
    FILE_CHARACTERS_BEAST_BEA1_DTA = 312,
    FILE_CHARACTERS_BEAST_FSOUND_WAD = 313,    // new in this release
    FILE_CHARACTERS_BEAST_GSOUND_WAD = 314,    // new in this release
    FILE_CHARACTERS_BEAST_SOUND_WAD = 315,
    FILE_CHARACTERS_BEAST_TEXTURES_WAD = 316,
    FILE_CHARACTERS_BEAST10_BEA_N_PS2_BIN = 317,
    FILE_CHARACTERS_BEAST10_TEXTURES_WAD = 318,
    FILE_CHARACTERS_BEAST2_BEA_N_PS2_BIN = 319,
    FILE_CHARACTERS_BEAST2_TEXTURES_WAD = 320,
    FILE_CHARACTERS_BEAST3_BEA_N_PS2_BIN = 321,
    FILE_CHARACTERS_BEAST3_TEXTURES_WAD = 322,
    FILE_CHARACTERS_BEAST4_BEA_N_PS2_BIN = 323,
    FILE_CHARACTERS_BEAST4_TEXTURES_WAD = 324,
    FILE_CHARACTERS_BEAST5_BEA_N_PS2_BIN = 325,
    FILE_CHARACTERS_BEAST5_TEXTURES_WAD = 326,
    FILE_CHARACTERS_BEAST6_BEA_N_PS2_BIN = 327,
    FILE_CHARACTERS_BEAST6_TEXTURES_WAD = 328,
    FILE_CHARACTERS_BEAST7_BEA_N_PS2_BIN = 329,
    FILE_CHARACTERS_BEAST7_TEXTURES_WAD = 330,
    FILE_CHARACTERS_BEAST8_BEA_N_PS2_BIN = 331,
    FILE_CHARACTERS_BEAST8_TEXTURES_WAD = 332,
    FILE_CHARACTERS_BEAST9_BEA_N_PS2_BIN = 333,
    FILE_CHARACTERS_BEAST9_TEXTURES_WAD = 334,
    FILE_CHARACTERS_BISHOP_BIS_MERG_DAT = 335,
    FILE_CHARACTERS_BISHOP_BIS_MERG_DT2 = 336,
    FILE_CHARACTERS_BISHOP_BIS_N_PS2_BIN = 337,
    FILE_CHARACTERS_BISHOP_BIS1_DTA = 338,
    FILE_CHARACTERS_BISHOP_FSOUND_WAD = 339,    // new in this release
    FILE_CHARACTERS_BISHOP_GSOUND_WAD = 340,    // new in this release
    FILE_CHARACTERS_BISHOP_SOUND_WAD = 341,
    FILE_CHARACTERS_BISHOP_TEXTURES_WAD = 342,
    FILE_CHARACTERS_BISHOP10_BIS_N_PS2_BIN = 343,
    FILE_CHARACTERS_BISHOP10_TEXTURES_WAD = 344,
    FILE_CHARACTERS_BISHOP2_BIS_N_PS2_BIN = 345,
    FILE_CHARACTERS_BISHOP2_TEXTURES_WAD = 346,
    FILE_CHARACTERS_BISHOP3_BIS_N_PS2_BIN = 347,
    FILE_CHARACTERS_BISHOP3_TEXTURES_WAD = 348,
    FILE_CHARACTERS_BISHOP4_BIS_N_PS2_BIN = 349,
    FILE_CHARACTERS_BISHOP4_TEXTURES_WAD = 350,
    FILE_CHARACTERS_BISHOP5_BIS_N_PS2_BIN = 351,
    FILE_CHARACTERS_BISHOP5_TEXTURES_WAD = 352,
    FILE_CHARACTERS_BISHOP6_BIS_N_PS2_BIN = 353,
    FILE_CHARACTERS_BISHOP6_TEXTURES_WAD = 354,
    FILE_CHARACTERS_BISHOP7_BIS_N_PS2_BIN = 355,
    FILE_CHARACTERS_BISHOP7_TEXTURES_WAD = 356,
    FILE_CHARACTERS_BISHOP8_BIS_N_PS2_BIN = 357,
    FILE_CHARACTERS_BISHOP8_TEXTURES_WAD = 358,
    FILE_CHARACTERS_BISHOP9_BIS_N_PS2_BIN = 359,
    FILE_CHARACTERS_BISHOP9_TEXTURES_WAD = 360,
    FILE_CHARACTERS_BLOB_BLO_MERG_DAT = 361,
    FILE_CHARACTERS_BLOB_BLO_MERG_DT2 = 362,
    FILE_CHARACTERS_BLOB_BLO_N_PS2_BIN = 363,
    FILE_CHARACTERS_BLOB_BLO1_DTA = 364,
    FILE_CHARACTERS_BLOB_FSOUND_WAD = 365,    // new in this release
    FILE_CHARACTERS_BLOB_GSOUND_WAD = 366,    // new in this release
    FILE_CHARACTERS_BLOB_SOUND_WAD = 367,
    FILE_CHARACTERS_BLOB_TEXTURES_WAD = 368,
    FILE_CHARACTERS_BLOB10_BLO_N_PS2_BIN = 369,
    FILE_CHARACTERS_BLOB10_TEXTURES_WAD = 370,
    FILE_CHARACTERS_BLOB2_BLO_N_PS2_BIN = 371,
    FILE_CHARACTERS_BLOB2_TEXTURES_WAD = 372,
    FILE_CHARACTERS_BLOB3_BLO_N_PS2_BIN = 373,
    FILE_CHARACTERS_BLOB3_TEXTURES_WAD = 374,
    FILE_CHARACTERS_BLOB4_BLO_N_PS2_BIN = 375,
    FILE_CHARACTERS_BLOB4_TEXTURES_WAD = 376,
    FILE_CHARACTERS_BLOB5_BLO_N_PS2_BIN = 377,
    FILE_CHARACTERS_BLOB5_TEXTURES_WAD = 378,
    FILE_CHARACTERS_BLOB6_BLO_N_PS2_BIN = 379,
    FILE_CHARACTERS_BLOB6_TEXTURES_WAD = 380,
    FILE_CHARACTERS_BLOB7_BLO_N_PS2_BIN = 381,
    FILE_CHARACTERS_BLOB7_TEXTURES_WAD = 382,
    FILE_CHARACTERS_BLOB8_BLO_N_PS2_BIN = 383,
    FILE_CHARACTERS_BLOB8_TEXTURES_WAD = 384,
    FILE_CHARACTERS_BLOB9_BLO_N_PS2_BIN = 385,
    FILE_CHARACTERS_BLOB9_TEXTURES_WAD = 386,
    FILE_CHARACTERS_BPSYLOC_BPS_MERG_DAT = 387,
    FILE_CHARACTERS_BPSYLOC_BPS_MERG_DT2 = 388,
    FILE_CHARACTERS_BPSYLOC_BPS_N_PS2_BIN = 389,
    FILE_CHARACTERS_BPSYLOC_BPS1_DTA = 390,
    FILE_CHARACTERS_BPSYLOC_FSOUND_WAD = 391,    // new in this release
    FILE_CHARACTERS_BPSYLOC_GSOUND_WAD = 392,    // new in this release
    FILE_CHARACTERS_BPSYLOC_SOUND_WAD = 393,
    FILE_CHARACTERS_BPSYLOC_TEXTURES_WAD = 394,
    FILE_CHARACTERS_BPSYLOC10_BPS_N_PS2_BIN = 395,
    FILE_CHARACTERS_BPSYLOC10_TEXTURES_WAD = 396,
    FILE_CHARACTERS_BPSYLOC2_BPS_N_PS2_BIN = 397,
    FILE_CHARACTERS_BPSYLOC2_TEXTURES_WAD = 398,
    FILE_CHARACTERS_BPSYLOC3_BPS_N_PS2_BIN = 399,
    FILE_CHARACTERS_BPSYLOC3_TEXTURES_WAD = 400,
    FILE_CHARACTERS_BPSYLOC4_BPS_N_PS2_BIN = 401,
    FILE_CHARACTERS_BPSYLOC4_TEXTURES_WAD = 402,
    FILE_CHARACTERS_BPSYLOC5_BPS_N_PS2_BIN = 403,
    FILE_CHARACTERS_BPSYLOC5_TEXTURES_WAD = 404,
    FILE_CHARACTERS_BPSYLOC6_BPS_N_PS2_BIN = 405,
    FILE_CHARACTERS_BPSYLOC6_TEXTURES_WAD = 406,
    FILE_CHARACTERS_BPSYLOC7_BPS_N_PS2_BIN = 407,
    FILE_CHARACTERS_BPSYLOC7_TEXTURES_WAD = 408,
    FILE_CHARACTERS_BPSYLOC8_BPS_N_PS2_BIN = 409,
    FILE_CHARACTERS_BPSYLOC8_TEXTURES_WAD = 410,
    FILE_CHARACTERS_BPSYLOC9_BPS_N_PS2_BIN = 411,
    FILE_CHARACTERS_BPSYLOC9_TEXTURES_WAD = 412,
    FILE_CHARACTERS_CYCLOPS_CYC_MERG_DAT = 413,
    FILE_CHARACTERS_CYCLOPS_CYC_MERG_DT2 = 414,
    FILE_CHARACTERS_CYCLOPS_CYC_N_PS2_BIN = 415,
    FILE_CHARACTERS_CYCLOPS_CYC1_DTA = 416,
    FILE_CHARACTERS_CYCLOPS_FSOUND_WAD = 417,    // new in this release
    FILE_CHARACTERS_CYCLOPS_GSOUND_WAD = 418,    // new in this release
    FILE_CHARACTERS_CYCLOPS_SOUND_WAD = 419,
    FILE_CHARACTERS_CYCLOPS_TEXTURES_WAD = 420,
    FILE_CHARACTERS_CYCLOPS10_CYC_N_PS2_BIN = 421,
    FILE_CHARACTERS_CYCLOPS10_TEXTURES_WAD = 422,
    FILE_CHARACTERS_CYCLOPS2_CYC_N_PS2_BIN = 423,
    FILE_CHARACTERS_CYCLOPS2_TEXTURES_WAD = 424,
    FILE_CHARACTERS_CYCLOPS3_CYC_N_PS2_BIN = 425,
    FILE_CHARACTERS_CYCLOPS3_TEXTURES_WAD = 426,
    FILE_CHARACTERS_CYCLOPS4_CYC_N_PS2_BIN = 427,
    FILE_CHARACTERS_CYCLOPS4_TEXTURES_WAD = 428,
    FILE_CHARACTERS_CYCLOPS5_CYC_N_PS2_BIN = 429,
    FILE_CHARACTERS_CYCLOPS5_TEXTURES_WAD = 430,
    FILE_CHARACTERS_CYCLOPS6_CYC_N_PS2_BIN = 431,
    FILE_CHARACTERS_CYCLOPS6_TEXTURES_WAD = 432,
    FILE_CHARACTERS_CYCLOPS7_CYC_N_PS2_BIN = 433,
    FILE_CHARACTERS_CYCLOPS7_TEXTURES_WAD = 434,
    FILE_CHARACTERS_CYCLOPS8_CYC_N_PS2_BIN = 435,
    FILE_CHARACTERS_CYCLOPS8_TEXTURES_WAD = 436,
    FILE_CHARACTERS_CYCLOPS9_CYC_N_PS2_BIN = 437,
    FILE_CHARACTERS_CYCLOPS9_TEXTURES_WAD = 438,
    FILE_CHARACTERS_DARKPHO_DAR_MERG_DAT = 439,
    FILE_CHARACTERS_DARKPHO_DAR_MERG_DT2 = 440,
    FILE_CHARACTERS_DARKPHO_DAR_N_PS2_BIN = 441,
    FILE_CHARACTERS_DARKPHO_DAR1_DTA = 442,
    FILE_CHARACTERS_DARKPHO_FSOUND_WAD = 443,    // new in this release
    FILE_CHARACTERS_DARKPHO_GSOUND_WAD = 444,    // new in this release
    FILE_CHARACTERS_DARKPHO_SOUND_WAD = 445,
    FILE_CHARACTERS_DARKPHO_TEXTURES_WAD = 446,
    FILE_CHARACTERS_DARKPHO10_DAR_N_PS2_BIN = 447,
    FILE_CHARACTERS_DARKPHO10_TEXTURES_WAD = 448,
    FILE_CHARACTERS_DARKPHO2_DAR_N_PS2_BIN = 449,
    FILE_CHARACTERS_DARKPHO2_TEXTURES_WAD = 450,
    FILE_CHARACTERS_DARKPHO3_DAR_N_PS2_BIN = 451,
    FILE_CHARACTERS_DARKPHO3_TEXTURES_WAD = 452,
    FILE_CHARACTERS_DARKPHO4_DAR_N_PS2_BIN = 453,
    FILE_CHARACTERS_DARKPHO4_TEXTURES_WAD = 454,
    FILE_CHARACTERS_DARKPHO5_DAR_N_PS2_BIN = 455,
    FILE_CHARACTERS_DARKPHO5_TEXTURES_WAD = 456,
    FILE_CHARACTERS_DARKPHO6_DAR_N_PS2_BIN = 457,
    FILE_CHARACTERS_DARKPHO6_TEXTURES_WAD = 458,
    FILE_CHARACTERS_DARKPHO7_DAR_N_PS2_BIN = 459,
    FILE_CHARACTERS_DARKPHO7_TEXTURES_WAD = 460,
    FILE_CHARACTERS_DARKPHO8_DAR_N_PS2_BIN = 461,
    FILE_CHARACTERS_DARKPHO8_TEXTURES_WAD = 462,
    FILE_CHARACTERS_DARKPHO9_DAR_N_PS2_BIN = 463,
    FILE_CHARACTERS_DARKPHO9_TEXTURES_WAD = 464,
    FILE_CHARACTERS_FORGE_FOR_MERG_DAT = 465,
    FILE_CHARACTERS_FORGE_FOR_MERG_DT2 = 466,
    FILE_CHARACTERS_FORGE_FOR_N_PS2_BIN = 467,
    FILE_CHARACTERS_FORGE_FOR1_DTA = 468,
    FILE_CHARACTERS_FORGE_FSOUND_WAD = 469,    // new in this release
    FILE_CHARACTERS_FORGE_GSOUND_WAD = 470,    // new in this release
    FILE_CHARACTERS_FORGE_SOUND_WAD = 471,
    FILE_CHARACTERS_FORGE_TEXTURES_WAD = 472,
    FILE_CHARACTERS_FORGE10_FOR_N_PS2_BIN = 473,
    FILE_CHARACTERS_FORGE10_TEXTURES_WAD = 474,
    FILE_CHARACTERS_FORGE2_FOR_N_PS2_BIN = 475,
    FILE_CHARACTERS_FORGE2_TEXTURES_WAD = 476,
    FILE_CHARACTERS_FORGE3_FOR_N_PS2_BIN = 477,
    FILE_CHARACTERS_FORGE3_TEXTURES_WAD = 478,
    FILE_CHARACTERS_FORGE4_FOR_N_PS2_BIN = 479,
    FILE_CHARACTERS_FORGE4_TEXTURES_WAD = 480,
    FILE_CHARACTERS_FORGE5_FOR_N_PS2_BIN = 481,
    FILE_CHARACTERS_FORGE5_TEXTURES_WAD = 482,
    FILE_CHARACTERS_FORGE6_FOR_N_PS2_BIN = 483,
    FILE_CHARACTERS_FORGE6_TEXTURES_WAD = 484,
    FILE_CHARACTERS_FORGE7_FOR_N_PS2_BIN = 485,
    FILE_CHARACTERS_FORGE7_TEXTURES_WAD = 486,
    FILE_CHARACTERS_FORGE8_FOR_N_PS2_BIN = 487,
    FILE_CHARACTERS_FORGE8_TEXTURES_WAD = 488,
    FILE_CHARACTERS_FORGE9_FOR_N_PS2_BIN = 489,
    FILE_CHARACTERS_FORGE9_TEXTURES_WAD = 490,
    FILE_CHARACTERS_GAMBIT_FSOUND_WAD = 491,    // new in this release
    FILE_CHARACTERS_GAMBIT_GAM_MERG_DAT = 492,
    FILE_CHARACTERS_GAMBIT_GAM_MERG_DT2 = 493,
    FILE_CHARACTERS_GAMBIT_GAM_N_PS2_BIN = 494,
    FILE_CHARACTERS_GAMBIT_GAM1_DTA = 495,
    FILE_CHARACTERS_GAMBIT_GSOUND_WAD = 496,    // new in this release
    FILE_CHARACTERS_GAMBIT_SOUND_WAD = 497,
    FILE_CHARACTERS_GAMBIT_TEXTURES_WAD = 498,
    FILE_CHARACTERS_GAMBIT10_GAM_N_PS2_BIN = 499,
    FILE_CHARACTERS_GAMBIT10_TEXTURES_WAD = 500,
    FILE_CHARACTERS_GAMBIT2_GAM_N_PS2_BIN = 501,
    FILE_CHARACTERS_GAMBIT2_TEXTURES_WAD = 502,
    FILE_CHARACTERS_GAMBIT3_GAM_N_PS2_BIN = 503,
    FILE_CHARACTERS_GAMBIT3_TEXTURES_WAD = 504,
    FILE_CHARACTERS_GAMBIT4_GAM_N_PS2_BIN = 505,
    FILE_CHARACTERS_GAMBIT4_TEXTURES_WAD = 506,
    FILE_CHARACTERS_GAMBIT5_GAM_N_PS2_BIN = 507,
    FILE_CHARACTERS_GAMBIT5_TEXTURES_WAD = 508,
    FILE_CHARACTERS_GAMBIT6_GAM_N_PS2_BIN = 509,
    FILE_CHARACTERS_GAMBIT6_TEXTURES_WAD = 510,
    FILE_CHARACTERS_GAMBIT7_GAM_N_PS2_BIN = 511,
    FILE_CHARACTERS_GAMBIT7_TEXTURES_WAD = 512,
    FILE_CHARACTERS_GAMBIT8_GAM_N_PS2_BIN = 513,
    FILE_CHARACTERS_GAMBIT8_TEXTURES_WAD = 514,
    FILE_CHARACTERS_GAMBIT9_GAM_N_PS2_BIN = 515,
    FILE_CHARACTERS_GAMBIT9_TEXTURES_WAD = 516,
    FILE_CHARACTERS_HAVOK_FSOUND_WAD = 517,    // new in this release
    FILE_CHARACTERS_HAVOK_GSOUND_WAD = 518,    // new in this release
    FILE_CHARACTERS_HAVOK_HAV_MERG_DAT = 519,
    FILE_CHARACTERS_HAVOK_HAV_MERG_DT2 = 520,
    FILE_CHARACTERS_HAVOK_HAV_N_PS2_BIN = 521,
    FILE_CHARACTERS_HAVOK_HAV1_DTA = 522,
    FILE_CHARACTERS_HAVOK_SOUND_WAD = 523,
    FILE_CHARACTERS_HAVOK_TEXTURES_WAD = 524,
    FILE_CHARACTERS_HAVOK10_HAV_N_PS2_BIN = 525,
    FILE_CHARACTERS_HAVOK10_TEXTURES_WAD = 526,
    FILE_CHARACTERS_HAVOK2_HAV_N_PS2_BIN = 527,
    FILE_CHARACTERS_HAVOK2_TEXTURES_WAD = 528,
    FILE_CHARACTERS_HAVOK3_HAV_N_PS2_BIN = 529,
    FILE_CHARACTERS_HAVOK3_TEXTURES_WAD = 530,
    FILE_CHARACTERS_HAVOK4_HAV_N_PS2_BIN = 531,
    FILE_CHARACTERS_HAVOK4_TEXTURES_WAD = 532,
    FILE_CHARACTERS_HAVOK5_HAV_N_PS2_BIN = 533,
    FILE_CHARACTERS_HAVOK5_TEXTURES_WAD = 534,
    FILE_CHARACTERS_HAVOK6_HAV_N_PS2_BIN = 535,
    FILE_CHARACTERS_HAVOK6_TEXTURES_WAD = 536,
    FILE_CHARACTERS_HAVOK7_HAV_N_PS2_BIN = 537,
    FILE_CHARACTERS_HAVOK7_TEXTURES_WAD = 538,
    FILE_CHARACTERS_HAVOK8_HAV_N_PS2_BIN = 539,
    FILE_CHARACTERS_HAVOK8_TEXTURES_WAD = 540,
    FILE_CHARACTERS_HAVOK9_HAV_N_PS2_BIN = 541,
    FILE_CHARACTERS_HAVOK9_TEXTURES_WAD = 542,
    FILE_CHARACTERS_JUGGERN_FSOUND_WAD = 543,    // new in this release
    FILE_CHARACTERS_JUGGERN_GSOUND_WAD = 544,    // new in this release
    FILE_CHARACTERS_JUGGERN_JUG_MERG_DAT = 545,
    FILE_CHARACTERS_JUGGERN_JUG_MERG_DT2 = 546,
    FILE_CHARACTERS_JUGGERN_JUG_N_PS2_BIN = 547,
    FILE_CHARACTERS_JUGGERN_JUG1_DTA = 548,
    FILE_CHARACTERS_JUGGERN_SOUND_WAD = 549,
    FILE_CHARACTERS_JUGGERN_TEXTURES_WAD = 550,
    FILE_CHARACTERS_JUGGERN10_JUG_N_PS2_BIN = 551,
    FILE_CHARACTERS_JUGGERN10_TEXTURES_WAD = 552,
    FILE_CHARACTERS_JUGGERN2_JUG_N_PS2_BIN = 553,
    FILE_CHARACTERS_JUGGERN2_TEXTURES_WAD = 554,
    FILE_CHARACTERS_JUGGERN3_JUG_N_PS2_BIN = 555,
    FILE_CHARACTERS_JUGGERN3_TEXTURES_WAD = 556,
    FILE_CHARACTERS_JUGGERN4_JUG_N_PS2_BIN = 557,
    FILE_CHARACTERS_JUGGERN4_TEXTURES_WAD = 558,
    FILE_CHARACTERS_JUGGERN5_JUG_N_PS2_BIN = 559,
    FILE_CHARACTERS_JUGGERN5_TEXTURES_WAD = 560,
    FILE_CHARACTERS_JUGGERN6_JUG_N_PS2_BIN = 561,
    FILE_CHARACTERS_JUGGERN6_TEXTURES_WAD = 562,
    FILE_CHARACTERS_JUGGERN7_JUG_N_PS2_BIN = 563,
    FILE_CHARACTERS_JUGGERN7_TEXTURES_WAD = 564,
    FILE_CHARACTERS_JUGGERN8_JUG_N_PS2_BIN = 565,
    FILE_CHARACTERS_JUGGERN8_TEXTURES_WAD = 566,
    FILE_CHARACTERS_JUGGERN9_JUG_N_PS2_BIN = 567,
    FILE_CHARACTERS_JUGGERN9_TEXTURES_WAD = 568,
    FILE_CHARACTERS_LADYDEA_FSOUND_WAD = 569,    // new in this release
    FILE_CHARACTERS_LADYDEA_GSOUND_WAD = 570,    // new in this release
    FILE_CHARACTERS_LADYDEA_LAD_MERG_DAT = 571,
    FILE_CHARACTERS_LADYDEA_LAD_MERG_DT2 = 572,
    FILE_CHARACTERS_LADYDEA_LAD_N_PS2_BIN = 573,
    FILE_CHARACTERS_LADYDEA_LAD1_DTA = 574,
    FILE_CHARACTERS_LADYDEA_SOUND_WAD = 575,
    FILE_CHARACTERS_LADYDEA_TEXTURES_WAD = 576,
    FILE_CHARACTERS_LADYDEA10_LAD_N_PS2_BIN = 577,
    FILE_CHARACTERS_LADYDEA10_TEXTURES_WAD = 578,
    FILE_CHARACTERS_LADYDEA2_LAD_N_PS2_BIN = 579,
    FILE_CHARACTERS_LADYDEA2_TEXTURES_WAD = 580,
    FILE_CHARACTERS_LADYDEA3_LAD_N_PS2_BIN = 581,
    FILE_CHARACTERS_LADYDEA3_TEXTURES_WAD = 582,
    FILE_CHARACTERS_LADYDEA4_LAD_N_PS2_BIN = 583,
    FILE_CHARACTERS_LADYDEA4_TEXTURES_WAD = 584,
    FILE_CHARACTERS_LADYDEA5_LAD_N_PS2_BIN = 585,
    FILE_CHARACTERS_LADYDEA5_TEXTURES_WAD = 586,
    FILE_CHARACTERS_LADYDEA6_LAD_N_PS2_BIN = 587,
    FILE_CHARACTERS_LADYDEA6_TEXTURES_WAD = 588,
    FILE_CHARACTERS_LADYDEA7_LAD_N_PS2_BIN = 589,
    FILE_CHARACTERS_LADYDEA7_TEXTURES_WAD = 590,
    FILE_CHARACTERS_LADYDEA8_LAD_N_PS2_BIN = 591,
    FILE_CHARACTERS_LADYDEA8_TEXTURES_WAD = 592,
    FILE_CHARACTERS_LADYDEA9_LAD_N_PS2_BIN = 593,
    FILE_CHARACTERS_LADYDEA9_TEXTURES_WAD = 594,
    FILE_CHARACTERS_MAGNETO_FSOUND_WAD = 595,    // new in this release
    FILE_CHARACTERS_MAGNETO_GSOUND_WAD = 596,    // new in this release
    FILE_CHARACTERS_MAGNETO_MAG_MERG_DAT = 597,
    FILE_CHARACTERS_MAGNETO_MAG_MERG_DT2 = 598,
    FILE_CHARACTERS_MAGNETO_MAG_N_PS2_BIN = 599,
    FILE_CHARACTERS_MAGNETO_MAG1_DTA = 600,
    FILE_CHARACTERS_MAGNETO_SOUND_WAD = 601,
    FILE_CHARACTERS_MAGNETO_TEXTURES_WAD = 602,
    FILE_CHARACTERS_MAGNETO10_MAG_N_PS2_BIN = 603,
    FILE_CHARACTERS_MAGNETO10_TEXTURES_WAD = 604,
    FILE_CHARACTERS_MAGNETO2_MAG_N_PS2_BIN = 605,
    FILE_CHARACTERS_MAGNETO2_TEXTURES_WAD = 606,
    FILE_CHARACTERS_MAGNETO3_MAG_N_PS2_BIN = 607,
    FILE_CHARACTERS_MAGNETO3_TEXTURES_WAD = 608,
    FILE_CHARACTERS_MAGNETO4_MAG_N_PS2_BIN = 609,
    FILE_CHARACTERS_MAGNETO4_TEXTURES_WAD = 610,
    FILE_CHARACTERS_MAGNETO5_MAG_N_PS2_BIN = 611,
    FILE_CHARACTERS_MAGNETO5_TEXTURES_WAD = 612,
    FILE_CHARACTERS_MAGNETO6_MAG_N_PS2_BIN = 613,
    FILE_CHARACTERS_MAGNETO6_TEXTURES_WAD = 614,
    FILE_CHARACTERS_MAGNETO7_MAG_N_PS2_BIN = 615,
    FILE_CHARACTERS_MAGNETO7_TEXTURES_WAD = 616,
    FILE_CHARACTERS_MAGNETO8_MAG_N_PS2_BIN = 617,
    FILE_CHARACTERS_MAGNETO8_TEXTURES_WAD = 618,
    FILE_CHARACTERS_MAGNETO9_MAG_N_PS2_BIN = 619,
    FILE_CHARACTERS_MAGNETO9_TEXTURES_WAD = 620,
    FILE_CHARACTERS_MYSTIQU_FSOUND_WAD = 621,    // new in this release
    FILE_CHARACTERS_MYSTIQU_GSOUND_WAD = 622,    // new in this release
    FILE_CHARACTERS_MYSTIQU_MYS_MERG_DAT = 623,
    FILE_CHARACTERS_MYSTIQU_MYS_MERG_DT2 = 624,
    FILE_CHARACTERS_MYSTIQU_MYS_N_PS2_BIN = 625,
    FILE_CHARACTERS_MYSTIQU_MYS1_DTA = 626,
    FILE_CHARACTERS_MYSTIQU_SOUND_WAD = 627,
    FILE_CHARACTERS_MYSTIQU_TEXTURES_WAD = 628,
    FILE_CHARACTERS_MYSTIQU10_MYS_N_PS2_BIN = 629,
    FILE_CHARACTERS_MYSTIQU10_TEXTURES_WAD = 630,
    FILE_CHARACTERS_MYSTIQU2_MYS_N_PS2_BIN = 631,
    FILE_CHARACTERS_MYSTIQU2_TEXTURES_WAD = 632,
    FILE_CHARACTERS_MYSTIQU3_MYS_N_PS2_BIN = 633,
    FILE_CHARACTERS_MYSTIQU3_TEXTURES_WAD = 634,
    FILE_CHARACTERS_MYSTIQU4_MYS_N_PS2_BIN = 635,
    FILE_CHARACTERS_MYSTIQU4_TEXTURES_WAD = 636,
    FILE_CHARACTERS_MYSTIQU5_MYS_N_PS2_BIN = 637,
    FILE_CHARACTERS_MYSTIQU5_TEXTURES_WAD = 638,
    FILE_CHARACTERS_MYSTIQU6_MYS_N_PS2_BIN = 639,
    FILE_CHARACTERS_MYSTIQU6_TEXTURES_WAD = 640,
    FILE_CHARACTERS_MYSTIQU7_MYS_N_PS2_BIN = 641,
    FILE_CHARACTERS_MYSTIQU7_TEXTURES_WAD = 642,
    FILE_CHARACTERS_MYSTIQU8_MYS_N_PS2_BIN = 643,
    FILE_CHARACTERS_MYSTIQU8_TEXTURES_WAD = 644,
    FILE_CHARACTERS_MYSTIQU9_MYS_N_PS2_BIN = 645,
    FILE_CHARACTERS_MYSTIQU9_TEXTURES_WAD = 646,
    FILE_CHARACTERS_NIGHTCR_FSOUND_WAD = 647,    // new in this release
    FILE_CHARACTERS_NIGHTCR_GSOUND_WAD = 648,    // new in this release
    FILE_CHARACTERS_NIGHTCR_NIG_MERG_DAT = 649,
    FILE_CHARACTERS_NIGHTCR_NIG_MERG_DT2 = 650,
    FILE_CHARACTERS_NIGHTCR_NIG_N_PS2_BIN = 651,
    FILE_CHARACTERS_NIGHTCR_NIG1_DTA = 652,
    FILE_CHARACTERS_NIGHTCR_SOUND_WAD = 653,
    FILE_CHARACTERS_NIGHTCR_TEXTURES_WAD = 654,
    FILE_CHARACTERS_NIGHTCR10_NIG_N_PS2_BIN = 655,
    FILE_CHARACTERS_NIGHTCR10_TEXTURES_WAD = 656,
    FILE_CHARACTERS_NIGHTCR2_NIG_N_PS2_BIN = 657,
    FILE_CHARACTERS_NIGHTCR2_TEXTURES_WAD = 658,
    FILE_CHARACTERS_NIGHTCR3_NIG_N_PS2_BIN = 659,
    FILE_CHARACTERS_NIGHTCR3_TEXTURES_WAD = 660,
    FILE_CHARACTERS_NIGHTCR4_NIG_N_PS2_BIN = 661,
    FILE_CHARACTERS_NIGHTCR4_TEXTURES_WAD = 662,
    FILE_CHARACTERS_NIGHTCR5_NIG_N_PS2_BIN = 663,
    FILE_CHARACTERS_NIGHTCR5_TEXTURES_WAD = 664,
    FILE_CHARACTERS_NIGHTCR6_NIG_N_PS2_BIN = 665,
    FILE_CHARACTERS_NIGHTCR6_TEXTURES_WAD = 666,
    FILE_CHARACTERS_NIGHTCR7_NIG_N_PS2_BIN = 667,
    FILE_CHARACTERS_NIGHTCR7_TEXTURES_WAD = 668,
    FILE_CHARACTERS_NIGHTCR8_NIG_N_PS2_BIN = 669,
    FILE_CHARACTERS_NIGHTCR8_TEXTURES_WAD = 670,
    FILE_CHARACTERS_NIGHTCR9_NIG_N_PS2_BIN = 671,
    FILE_CHARACTERS_NIGHTCR9_TEXTURES_WAD = 672,
    FILE_CHARACTERS_PHOENIX_FSOUND_WAD = 673,    // new in this release
    FILE_CHARACTERS_PHOENIX_GSOUND_WAD = 674,    // new in this release
    FILE_CHARACTERS_PHOENIX_PHO_MERG_DAT = 675,
    FILE_CHARACTERS_PHOENIX_PHO_MERG_DT2 = 676,
    FILE_CHARACTERS_PHOENIX_PHO_N_PS2_BIN = 677,
    FILE_CHARACTERS_PHOENIX_PHO1_DTA = 678,
    FILE_CHARACTERS_PHOENIX_SOUND_WAD = 679,
    FILE_CHARACTERS_PHOENIX_TEXTURES_WAD = 680,
    FILE_CHARACTERS_PHOENIX10_PHO_N_PS2_BIN = 681,
    FILE_CHARACTERS_PHOENIX10_TEXTURES_WAD = 682,
    FILE_CHARACTERS_PHOENIX2_PHO_N_PS2_BIN = 683,
    FILE_CHARACTERS_PHOENIX2_TEXTURES_WAD = 684,
    FILE_CHARACTERS_PHOENIX3_PHO_N_PS2_BIN = 685,
    FILE_CHARACTERS_PHOENIX3_TEXTURES_WAD = 686,
    FILE_CHARACTERS_PHOENIX4_PHO_N_PS2_BIN = 687,
    FILE_CHARACTERS_PHOENIX4_TEXTURES_WAD = 688,
    FILE_CHARACTERS_PHOENIX5_PHO_N_PS2_BIN = 689,
    FILE_CHARACTERS_PHOENIX5_TEXTURES_WAD = 690,
    FILE_CHARACTERS_PHOENIX6_PHO_N_PS2_BIN = 691,
    FILE_CHARACTERS_PHOENIX6_TEXTURES_WAD = 692,
    FILE_CHARACTERS_PHOENIX7_PHO_N_PS2_BIN = 693,
    FILE_CHARACTERS_PHOENIX7_TEXTURES_WAD = 694,
    FILE_CHARACTERS_PHOENIX8_PHO_N_PS2_BIN = 695,
    FILE_CHARACTERS_PHOENIX8_TEXTURES_WAD = 696,
    FILE_CHARACTERS_PHOENIX9_PHO_N_PS2_BIN = 697,
    FILE_CHARACTERS_PHOENIX9_TEXTURES_WAD = 698,
    FILE_CHARACTERS_PSYLOCK_FSOUND_WAD = 699,    // new in this release
    FILE_CHARACTERS_PSYLOCK_GSOUND_WAD = 700,    // new in this release
    FILE_CHARACTERS_PSYLOCK_PSY_MERG_DAT = 701,
    FILE_CHARACTERS_PSYLOCK_PSY_MERG_DT2 = 702,
    FILE_CHARACTERS_PSYLOCK_PSY_N_PS2_BIN = 703,
    FILE_CHARACTERS_PSYLOCK_PSY1_DTA = 704,
    FILE_CHARACTERS_PSYLOCK_SOUND_WAD = 705,
    FILE_CHARACTERS_PSYLOCK_TEXTURES_WAD = 706,
    FILE_CHARACTERS_PSYLOCK10_PSY_N_PS2_BIN = 707,
    FILE_CHARACTERS_PSYLOCK10_TEXTURES_WAD = 708,
    FILE_CHARACTERS_PSYLOCK2_PSY_N_PS2_BIN = 709,
    FILE_CHARACTERS_PSYLOCK2_TEXTURES_WAD = 710,
    FILE_CHARACTERS_PSYLOCK3_PSY_N_PS2_BIN = 711,
    FILE_CHARACTERS_PSYLOCK3_TEXTURES_WAD = 712,
    FILE_CHARACTERS_PSYLOCK4_PSY_N_PS2_BIN = 713,
    FILE_CHARACTERS_PSYLOCK4_TEXTURES_WAD = 714,
    FILE_CHARACTERS_PSYLOCK5_PSY_N_PS2_BIN = 715,
    FILE_CHARACTERS_PSYLOCK5_TEXTURES_WAD = 716,
    FILE_CHARACTERS_PSYLOCK6_PSY_N_PS2_BIN = 717,
    FILE_CHARACTERS_PSYLOCK6_TEXTURES_WAD = 718,
    FILE_CHARACTERS_PSYLOCK7_PSY_N_PS2_BIN = 719,
    FILE_CHARACTERS_PSYLOCK7_TEXTURES_WAD = 720,
    FILE_CHARACTERS_PSYLOCK8_PSY_N_PS2_BIN = 721,
    FILE_CHARACTERS_PSYLOCK8_TEXTURES_WAD = 722,
    FILE_CHARACTERS_PSYLOCK9_PSY_N_PS2_BIN = 723,
    FILE_CHARACTERS_PSYLOCK9_TEXTURES_WAD = 724,
    FILE_CHARACTERS_PYRO_FSOUND_WAD = 725,    // new in this release
    FILE_CHARACTERS_PYRO_GSOUND_WAD = 726,    // new in this release
    FILE_CHARACTERS_PYRO_PYR_MERG_DAT = 727,
    FILE_CHARACTERS_PYRO_PYR_MERG_DT2 = 728,
    FILE_CHARACTERS_PYRO_PYR_N_PS2_BIN = 729,
    FILE_CHARACTERS_PYRO_PYR1_DTA = 730,
    FILE_CHARACTERS_PYRO_SOUND_WAD = 731,
    FILE_CHARACTERS_PYRO_TEXTURES_WAD = 732,
    FILE_CHARACTERS_PYRO10_PYR_N_PS2_BIN = 733,
    FILE_CHARACTERS_PYRO10_TEXTURES_WAD = 734,
    FILE_CHARACTERS_PYRO2_PYR_N_PS2_BIN = 735,
    FILE_CHARACTERS_PYRO2_TEXTURES_WAD = 736,
    FILE_CHARACTERS_PYRO3_PYR_N_PS2_BIN = 737,
    FILE_CHARACTERS_PYRO3_TEXTURES_WAD = 738,
    FILE_CHARACTERS_PYRO4_PYR_N_PS2_BIN = 739,
    FILE_CHARACTERS_PYRO4_TEXTURES_WAD = 740,
    FILE_CHARACTERS_PYRO5_PYR_N_PS2_BIN = 741,
    FILE_CHARACTERS_PYRO5_TEXTURES_WAD = 742,
    FILE_CHARACTERS_PYRO6_PYR_N_PS2_BIN = 743,
    FILE_CHARACTERS_PYRO6_TEXTURES_WAD = 744,
    FILE_CHARACTERS_PYRO7_PYR_N_PS2_BIN = 745,
    FILE_CHARACTERS_PYRO7_TEXTURES_WAD = 746,
    FILE_CHARACTERS_PYRO8_PYR_N_PS2_BIN = 747,
    FILE_CHARACTERS_PYRO8_TEXTURES_WAD = 748,
    FILE_CHARACTERS_PYRO9_PYR_N_PS2_BIN = 749,
    FILE_CHARACTERS_PYRO9_TEXTURES_WAD = 750,
    FILE_CHARACTERS_ROGUE_FSOUND_WAD = 751,    // new in this release
    FILE_CHARACTERS_ROGUE_GSOUND_WAD = 752,    // new in this release
    FILE_CHARACTERS_ROGUE_ROG_MERG_DAT = 753,
    FILE_CHARACTERS_ROGUE_ROG_MERG_DT2 = 754,
    FILE_CHARACTERS_ROGUE_ROG_N_PS2_BIN = 755,
    FILE_CHARACTERS_ROGUE_ROG1_DTA = 756,
    FILE_CHARACTERS_ROGUE_SOUND_WAD = 757,
    FILE_CHARACTERS_ROGUE_TEXTURES_WAD = 758,
    FILE_CHARACTERS_ROGUE10_ROG_N_PS2_BIN = 759,
    FILE_CHARACTERS_ROGUE10_TEXTURES_WAD = 760,
    FILE_CHARACTERS_ROGUE2_ROG_N_PS2_BIN = 761,
    FILE_CHARACTERS_ROGUE2_TEXTURES_WAD = 762,
    FILE_CHARACTERS_ROGUE3_ROG_N_PS2_BIN = 763,
    FILE_CHARACTERS_ROGUE3_TEXTURES_WAD = 764,
    FILE_CHARACTERS_ROGUE4_ROG_N_PS2_BIN = 765,
    FILE_CHARACTERS_ROGUE4_TEXTURES_WAD = 766,
    FILE_CHARACTERS_ROGUE5_ROG_N_PS2_BIN = 767,
    FILE_CHARACTERS_ROGUE5_TEXTURES_WAD = 768,
    FILE_CHARACTERS_ROGUE6_ROG_N_PS2_BIN = 769,
    FILE_CHARACTERS_ROGUE6_TEXTURES_WAD = 770,
    FILE_CHARACTERS_ROGUE7_ROG_N_PS2_BIN = 771,
    FILE_CHARACTERS_ROGUE7_TEXTURES_WAD = 772,
    FILE_CHARACTERS_ROGUE8_ROG_N_PS2_BIN = 773,
    FILE_CHARACTERS_ROGUE8_TEXTURES_WAD = 774,
    FILE_CHARACTERS_ROGUE9_ROG_N_PS2_BIN = 775,
    FILE_CHARACTERS_ROGUE9_TEXTURES_WAD = 776,
    FILE_CHARACTERS_SABRETO_FSOUND_WAD = 777,    // new in this release
    FILE_CHARACTERS_SABRETO_GSOUND_WAD = 778,    // new in this release
    FILE_CHARACTERS_SABRETO_SAB_MERG_DAT = 779,
    FILE_CHARACTERS_SABRETO_SAB_MERG_DT2 = 780,
    FILE_CHARACTERS_SABRETO_SAB_N_PS2_BIN = 781,
    FILE_CHARACTERS_SABRETO_SAB1_DTA = 782,
    FILE_CHARACTERS_SABRETO_SOUND_WAD = 783,
    FILE_CHARACTERS_SABRETO_TEXTURES_WAD = 784,
    FILE_CHARACTERS_SABRETO10_SAB_N_PS2_BIN = 785,
    FILE_CHARACTERS_SABRETO10_TEXTURES_WAD = 786,
    FILE_CHARACTERS_SABRETO2_SAB_N_PS2_BIN = 787,
    FILE_CHARACTERS_SABRETO2_TEXTURES_WAD = 788,
    FILE_CHARACTERS_SABRETO3_SAB_N_PS2_BIN = 789,
    FILE_CHARACTERS_SABRETO3_TEXTURES_WAD = 790,
    FILE_CHARACTERS_SABRETO4_SAB_N_PS2_BIN = 791,
    FILE_CHARACTERS_SABRETO4_TEXTURES_WAD = 792,
    FILE_CHARACTERS_SABRETO5_SAB_N_PS2_BIN = 793,
    FILE_CHARACTERS_SABRETO5_TEXTURES_WAD = 794,
    FILE_CHARACTERS_SABRETO6_SAB_N_PS2_BIN = 795,
    FILE_CHARACTERS_SABRETO6_TEXTURES_WAD = 796,
    FILE_CHARACTERS_SABRETO7_SAB_N_PS2_BIN = 797,
    FILE_CHARACTERS_SABRETO7_TEXTURES_WAD = 798,
    FILE_CHARACTERS_SABRETO8_SAB_N_PS2_BIN = 799,
    FILE_CHARACTERS_SABRETO8_TEXTURES_WAD = 800,
    FILE_CHARACTERS_SABRETO9_SAB_N_PS2_BIN = 801,
    FILE_CHARACTERS_SABRETO9_TEXTURES_WAD = 802,
    FILE_CHARACTERS_SENTINEL_A_FSOUND_WAD = 803,    // new in this release
    FILE_CHARACTERS_SENTINEL_A_GSOUND_WAD = 804,    // new in this release
    FILE_CHARACTERS_SENTINEL_A_SNA_MERG_DAT = 805,
    FILE_CHARACTERS_SENTINEL_A_SNA_MERG_DT2 = 806,
    FILE_CHARACTERS_SENTINEL_A_SNA_N_PS2_BIN = 807,
    FILE_CHARACTERS_SENTINEL_A_SNA1_DTA = 808,
    FILE_CHARACTERS_SENTINEL_A_SOUND_WAD = 809,
    FILE_CHARACTERS_SENTINEL_A_TEXTURES_WAD = 810,
    FILE_CHARACTERS_SENTINEL_A10_SNA_N_PS2_BIN = 811,
    FILE_CHARACTERS_SENTINEL_A10_TEXTURES_WAD = 812,
    FILE_CHARACTERS_SENTINEL_A2_SNA_N_PS2_BIN = 813,
    FILE_CHARACTERS_SENTINEL_A2_TEXTURES_WAD = 814,
    FILE_CHARACTERS_SENTINEL_A3_SNA_N_PS2_BIN = 815,
    FILE_CHARACTERS_SENTINEL_A3_TEXTURES_WAD = 816,
    FILE_CHARACTERS_SENTINEL_A4_SNA_N_PS2_BIN = 817,
    FILE_CHARACTERS_SENTINEL_A4_TEXTURES_WAD = 818,
    FILE_CHARACTERS_SENTINEL_A5_SNA_N_PS2_BIN = 819,
    FILE_CHARACTERS_SENTINEL_A5_TEXTURES_WAD = 820,
    FILE_CHARACTERS_SENTINEL_A6_SNA_N_PS2_BIN = 821,
    FILE_CHARACTERS_SENTINEL_A6_TEXTURES_WAD = 822,
    FILE_CHARACTERS_SENTINEL_A7_SNA_N_PS2_BIN = 823,
    FILE_CHARACTERS_SENTINEL_A7_TEXTURES_WAD = 824,
    FILE_CHARACTERS_SENTINEL_A8_SNA_N_PS2_BIN = 825,
    FILE_CHARACTERS_SENTINEL_A8_TEXTURES_WAD = 826,
    FILE_CHARACTERS_SENTINEL_A9_SNA_N_PS2_BIN = 827,
    FILE_CHARACTERS_SENTINEL_A9_TEXTURES_WAD = 828,
    FILE_CHARACTERS_SENTINEL_B_FSOUND_WAD = 829,    // new in this release
    FILE_CHARACTERS_SENTINEL_B_GSOUND_WAD = 830,    // new in this release
    FILE_CHARACTERS_SENTINEL_B_SNB_MERG_DAT = 831,
    FILE_CHARACTERS_SENTINEL_B_SNB_MERG_DT2 = 832,
    FILE_CHARACTERS_SENTINEL_B_SNB_N_PS2_BIN = 833,
    FILE_CHARACTERS_SENTINEL_B_SNB1_DTA = 834,
    FILE_CHARACTERS_SENTINEL_B_SOUND_WAD = 835,
    FILE_CHARACTERS_SENTINEL_B_TEXTURES_WAD = 836,
    FILE_CHARACTERS_SENTINEL_B10_SNB_N_PS2_BIN = 837,
    FILE_CHARACTERS_SENTINEL_B10_TEXTURES_WAD = 838,
    FILE_CHARACTERS_SENTINEL_B2_SNB_N_PS2_BIN = 839,
    FILE_CHARACTERS_SENTINEL_B2_TEXTURES_WAD = 840,
    FILE_CHARACTERS_SENTINEL_B3_SNB_N_PS2_BIN = 841,
    FILE_CHARACTERS_SENTINEL_B3_TEXTURES_WAD = 842,
    FILE_CHARACTERS_SENTINEL_B4_SNB_N_PS2_BIN = 843,
    FILE_CHARACTERS_SENTINEL_B4_TEXTURES_WAD = 844,
    FILE_CHARACTERS_SENTINEL_B5_SNB_N_PS2_BIN = 845,
    FILE_CHARACTERS_SENTINEL_B5_TEXTURES_WAD = 846,
    FILE_CHARACTERS_SENTINEL_B6_SNB_N_PS2_BIN = 847,
    FILE_CHARACTERS_SENTINEL_B6_TEXTURES_WAD = 848,
    FILE_CHARACTERS_SENTINEL_B7_SNB_N_PS2_BIN = 849,
    FILE_CHARACTERS_SENTINEL_B7_TEXTURES_WAD = 850,
    FILE_CHARACTERS_SENTINEL_B8_SNB_N_PS2_BIN = 851,
    FILE_CHARACTERS_SENTINEL_B8_TEXTURES_WAD = 852,
    FILE_CHARACTERS_SENTINEL_B9_SNB_N_PS2_BIN = 853,
    FILE_CHARACTERS_SENTINEL_B9_TEXTURES_WAD = 854,
    FILE_CHARACTERS_STORM_FSOUND_WAD = 855,    // new in this release
    FILE_CHARACTERS_STORM_GSOUND_WAD = 856,    // new in this release
    FILE_CHARACTERS_STORM_SOUND_WAD = 857,
    FILE_CHARACTERS_STORM_STO_MERG_DAT = 858,
    FILE_CHARACTERS_STORM_STO_MERG_DT2 = 859,
    FILE_CHARACTERS_STORM_STO_N_PS2_BIN = 860,
    FILE_CHARACTERS_STORM_STO1_DTA = 861,
    FILE_CHARACTERS_STORM_TEXTURES_WAD = 862,
    FILE_CHARACTERS_STORM10_STO_N_PS2_BIN = 863,
    FILE_CHARACTERS_STORM10_TEXTURES_WAD = 864,
    FILE_CHARACTERS_STORM2_STO_N_PS2_BIN = 865,
    FILE_CHARACTERS_STORM2_TEXTURES_WAD = 866,
    FILE_CHARACTERS_STORM3_STO_N_PS2_BIN = 867,
    FILE_CHARACTERS_STORM3_TEXTURES_WAD = 868,
    FILE_CHARACTERS_STORM4_STO_N_PS2_BIN = 869,
    FILE_CHARACTERS_STORM4_TEXTURES_WAD = 870,
    FILE_CHARACTERS_STORM5_STO_N_PS2_BIN = 871,
    FILE_CHARACTERS_STORM5_TEXTURES_WAD = 872,
    FILE_CHARACTERS_STORM6_STO_N_PS2_BIN = 873,
    FILE_CHARACTERS_STORM6_TEXTURES_WAD = 874,
    FILE_CHARACTERS_STORM7_STO_N_PS2_BIN = 875,
    FILE_CHARACTERS_STORM7_TEXTURES_WAD = 876,
    FILE_CHARACTERS_STORM8_STO_N_PS2_BIN = 877,
    FILE_CHARACTERS_STORM8_TEXTURES_WAD = 878,
    FILE_CHARACTERS_STORM9_STO_N_PS2_BIN = 879,
    FILE_CHARACTERS_STORM9_TEXTURES_WAD = 880,
    FILE_CHARACTERS_TOAD_FSOUND_WAD = 881,    // new in this release
    FILE_CHARACTERS_TOAD_GSOUND_WAD = 882,    // new in this release
    FILE_CHARACTERS_TOAD_SOUND_WAD = 883,
    FILE_CHARACTERS_TOAD_TEXTURES_WAD = 884,
    FILE_CHARACTERS_TOAD_TOA_MERG_DAT = 885,
    FILE_CHARACTERS_TOAD_TOA_MERG_DT2 = 886,
    FILE_CHARACTERS_TOAD_TOA_N_PS2_BIN = 887,
    FILE_CHARACTERS_TOAD_TOA1_DTA = 888,
    FILE_CHARACTERS_TOAD10_TEXTURES_WAD = 889,
    FILE_CHARACTERS_TOAD10_TOA_N_PS2_BIN = 890,
    FILE_CHARACTERS_TOAD2_TEXTURES_WAD = 891,
    FILE_CHARACTERS_TOAD2_TOA_N_PS2_BIN = 892,
    FILE_CHARACTERS_TOAD3_TEXTURES_WAD = 893,
    FILE_CHARACTERS_TOAD3_TOA_N_PS2_BIN = 894,
    FILE_CHARACTERS_TOAD4_TEXTURES_WAD = 895,
    FILE_CHARACTERS_TOAD4_TOA_N_PS2_BIN = 896,
    FILE_CHARACTERS_TOAD5_TEXTURES_WAD = 897,
    FILE_CHARACTERS_TOAD5_TOA_N_PS2_BIN = 898,
    FILE_CHARACTERS_TOAD6_TEXTURES_WAD = 899,
    FILE_CHARACTERS_TOAD6_TOA_N_PS2_BIN = 900,
    FILE_CHARACTERS_TOAD7_TEXTURES_WAD = 901,
    FILE_CHARACTERS_TOAD7_TOA_N_PS2_BIN = 902,
    FILE_CHARACTERS_TOAD8_TEXTURES_WAD = 903,
    FILE_CHARACTERS_TOAD8_TOA_N_PS2_BIN = 904,
    FILE_CHARACTERS_TOAD9_TEXTURES_WAD = 905,
    FILE_CHARACTERS_TOAD9_TOA_N_PS2_BIN = 906,
    FILE_CHARACTERS_WOLVERINE_FSOUND_WAD = 907,    // new in this release
    FILE_CHARACTERS_WOLVERINE_GSOUND_WAD = 908,    // new in this release
    FILE_CHARACTERS_WOLVERINE_SOUND_WAD = 909,
    FILE_CHARACTERS_WOLVERINE_TEXTURES_WAD = 910,
    FILE_CHARACTERS_WOLVERINE_WOL_MERG_DAT = 911,
    FILE_CHARACTERS_WOLVERINE_WOL_MERG_DT2 = 912,
    FILE_CHARACTERS_WOLVERINE_WOL_N_PS2_BIN = 913,
    FILE_CHARACTERS_WOLVERINE_WOL1_DTA = 914,
    FILE_CHARACTERS_WOLVERINE10_TEXTURES_WAD = 915,
    FILE_CHARACTERS_WOLVERINE10_WOL_N_PS2_BIN = 916,
    FILE_CHARACTERS_WOLVERINE2_TEXTURES_WAD = 917,
    FILE_CHARACTERS_WOLVERINE2_WOL_N_PS2_BIN = 918,
    FILE_CHARACTERS_WOLVERINE3_TEXTURES_WAD = 919,
    FILE_CHARACTERS_WOLVERINE3_WOL_N_PS2_BIN = 920,
    FILE_CHARACTERS_WOLVERINE4_TEXTURES_WAD = 921,
    FILE_CHARACTERS_WOLVERINE4_WOL_N_PS2_BIN = 922,
    FILE_CHARACTERS_WOLVERINE5_TEXTURES_WAD = 923,
    FILE_CHARACTERS_WOLVERINE5_WOL_N_PS2_BIN = 924,
    FILE_CHARACTERS_WOLVERINE6_TEXTURES_WAD = 925,
    FILE_CHARACTERS_WOLVERINE6_WOL_N_PS2_BIN = 926,
    FILE_CHARACTERS_WOLVERINE7_TEXTURES_WAD = 927,
    FILE_CHARACTERS_WOLVERINE7_WOL_N_PS2_BIN = 928,
    FILE_CHARACTERS_WOLVERINE8_TEXTURES_WAD = 929,
    FILE_CHARACTERS_WOLVERINE8_WOL_N_PS2_BIN = 930,
    FILE_CHARACTERS_WOLVERINE9_TEXTURES_WAD = 931,
    FILE_CHARACTERS_WOLVERINE9_WOL_N_PS2_BIN = 932,
    FILE_EFFECTS_BASTION_COLUMN01_P_PS2_BIN = 933,
    FILE_EFFECTS_BASTION_FLASH01_P_PS2_BIN = 934,
    FILE_EFFECTS_BASTION_PARTICLES_WAD = 935,
    FILE_EFFECTS_BASTION_ZZCOLUMN01000_P2N = 936,
    FILE_EFFECTS_BASTION_ZZFLASH01000_P2N = 937,
    FILE_EFFECTS_BEAST_PARTICLES_WAD = 938,
    FILE_EFFECTS_BISHOP_GRENADE01_P_PS2_BIN = 939,
    FILE_EFFECTS_BISHOP_PARTICLES_WAD = 940,
    FILE_EFFECTS_BISHOP_ZZGRENADE01000_P2N = 941,
    FILE_EFFECTS_BLOB_PARTICLES_WAD = 942,
    FILE_EFFECTS_BPSYLOC_KNIFE_P_PS2_BIN = 943,
    FILE_EFFECTS_BPSYLOC_PARTICLES_WAD = 944,
    FILE_EFFECTS_BPSYLOC_ZZKNIFE000_P2N = 945,
    FILE_EFFECTS_CYCLOPS_FLASH01_P_PS2_BIN = 946,
    FILE_EFFECTS_CYCLOPS_PARTICLES_WAD = 947,
    FILE_EFFECTS_CYCLOPS_ZZFLASH01000_P2N = 948,
    FILE_EFFECTS_DARKPHO_BALL_P_PS2_BIN = 949,
    FILE_EFFECTS_DARKPHO_BASE_P_PS2_BIN = 950,
    FILE_EFFECTS_DARKPHO_BIRD01_P_PS2_BIN = 951,
    FILE_EFFECTS_DARKPHO_LB_P_PS2_BIN = 952,
    FILE_EFFECTS_DARKPHO_MIDDLE_P_PS2_BIN = 953,
    FILE_EFFECTS_DARKPHO_MOONRINGS_P_PS2_BIN = 954,
    FILE_EFFECTS_DARKPHO_PARTICLES_WAD = 955,
    FILE_EFFECTS_DARKPHO_RIBBON1_P_PS2_BIN = 956,
    FILE_EFFECTS_DARKPHO_RIBBON2_P_PS2_BIN = 957,
    FILE_EFFECTS_DARKPHO_RINGS_P_PS2_BIN = 958,
    FILE_EFFECTS_DARKPHO_SHIELD_P_PS2_BIN = 959,
    FILE_EFFECTS_DARKPHO_ZZBAL000_P2N = 960,
    FILE_EFFECTS_DARKPHO_ZZBALL000_P2N = 961,
    FILE_EFFECTS_DARKPHO_ZZBASE000_P2N = 962,
    FILE_EFFECTS_DARKPHO_ZZBIRD01000_P2N = 963,
    FILE_EFFECTS_DARKPHO_ZZLB000_P2N = 964,
    FILE_EFFECTS_DARKPHO_ZZMIDDLE000_P2N = 965,
    FILE_EFFECTS_DARKPHO_ZZMOONRINGS000_P2N = 966,
    FILE_EFFECTS_DARKPHO_ZZRIBBON1000_P2N = 967,
    FILE_EFFECTS_DARKPHO_ZZRIBBON2000_P2N = 968,
    FILE_EFFECTS_DARKPHO_ZZRIN000_P2N = 969,
    FILE_EFFECTS_DARKPHO_ZZRINGS000_P2N = 970,
    FILE_EFFECTS_DARKPHO_ZZSHI000_P2N = 971,
    FILE_EFFECTS_DARKPHO_ZZSHIELD000_P2N = 972,
    FILE_EFFECTS_FORGE_BAYONET_P_PS2_BIN = 973,
    FILE_EFFECTS_FORGE_CABLE01_P_PS2_BIN = 974,
    FILE_EFFECTS_FORGE_GRENADE_P_PS2_BIN = 975,
    FILE_EFFECTS_FORGE_MISSILE_P_PS2_BIN = 976,
    FILE_EFFECTS_FORGE_PARTICLES_WAD = 977,
    FILE_EFFECTS_FORGE_SPIDER01_P_PS2_BIN = 978,
    FILE_EFFECTS_FORGE_TEARGAS_P_PS2_BIN = 979,
    FILE_EFFECTS_FORGE_TRAPSHOT_P_PS2_BIN = 980,
    FILE_EFFECTS_FORGE_ZZBAYONET000_P2N = 981,
    FILE_EFFECTS_FORGE_ZZCABLE01000_P2N = 982,
    FILE_EFFECTS_FORGE_ZZGRENADE000_P2N = 983,
    FILE_EFFECTS_FORGE_ZZHYPERBLAST000_P2N = 984,
    FILE_EFFECTS_FORGE_ZZMISSILE000_P2N = 985,
    FILE_EFFECTS_FORGE_ZZSPIDER01000_P2N = 986,
    FILE_EFFECTS_FORGE_ZZTEARGAS000_P2N = 987,
    FILE_EFFECTS_FORGE_ZZTRAPSHOT000_P2N = 988,
    FILE_EFFECTS_GAMBIT_CARD_ACE_P_PS2_BIN = 989,
    FILE_EFFECTS_GAMBIT_CARD_JACK_P_PS2_BIN = 990,
    FILE_EFFECTS_GAMBIT_CARD_JOKER_P_PS2_BIN = 991,
    FILE_EFFECTS_GAMBIT_CARD_KING_P_PS2_BIN = 992,
    FILE_EFFECTS_GAMBIT_CARD_QUEEN_P_PS2_BIN = 993,
    FILE_EFFECTS_GAMBIT_DOME01_P_PS2_BIN = 994,
    FILE_EFFECTS_GAMBIT_PARTICLES_WAD = 995,
    FILE_EFFECTS_GAMBIT_ZZCARD_ACE000_P2N = 996,
    FILE_EFFECTS_GAMBIT_ZZCARD_JACK000_P2N = 997,
    FILE_EFFECTS_GAMBIT_ZZCARD_JOKER000_P2N = 998,
    FILE_EFFECTS_GAMBIT_ZZCARD_KING000_P2N = 999,
    FILE_EFFECTS_GAMBIT_ZZCARD_QUEEN000_P2N = 1000,
    FILE_EFFECTS_GAMBIT_ZZDOME01000_P2N = 1001,
    FILE_EFFECTS_GLOBAL_PARTICLES_WAD = 1002,
    FILE_EFFECTS_HAVOK_BLAST01_P_PS2_BIN = 1003,
    FILE_EFFECTS_HAVOK_FLASH01_P_PS2_BIN = 1004,
    FILE_EFFECTS_HAVOK_PARTICLES_WAD = 1005,
    FILE_EFFECTS_HAVOK_RING_P_PS2_BIN = 1006,
    FILE_EFFECTS_HAVOK_ZZBLAST01000_P2N = 1007,
    FILE_EFFECTS_HAVOK_ZZFLASH01000_P2N = 1008,
    FILE_EFFECTS_HAVOK_ZZRING000_P2N = 1009,
    FILE_EFFECTS_JUGGERN_BASE01_P_PS2_BIN = 1010,
    FILE_EFFECTS_JUGGERN_PARTICLES_WAD = 1011,
    FILE_EFFECTS_JUGGERN_ZZBASE01000_P2N = 1012,
    FILE_EFFECTS_LADYDEA_PARTICLES_WAD = 1013,
    FILE_EFFECTS_MAGNETO_CONC_P_PS2_BIN = 1014,
    FILE_EFFECTS_MAGNETO_DOME01_P_PS2_BIN = 1015,
    FILE_EFFECTS_MAGNETO_PARTICLES_WAD = 1016,
    FILE_EFFECTS_MAGNETO_PILLAR_P_PS2_BIN = 1017,
    FILE_EFFECTS_MAGNETO_RINGS01_P_PS2_BIN = 1018,
    FILE_EFFECTS_MAGNETO_ROCK01_P_PS2_BIN = 1019,
    FILE_EFFECTS_MAGNETO_SHIELD01_P_PS2_BIN = 1020,
    FILE_EFFECTS_MAGNETO_ZZCONC000_P2N = 1021,
    FILE_EFFECTS_MAGNETO_ZZDOME01000_P2N = 1022,
    FILE_EFFECTS_MAGNETO_ZZPILLAR000_P2N = 1023,
    FILE_EFFECTS_MAGNETO_ZZRINGS01000_P2N = 1024,
    FILE_EFFECTS_MAGNETO_ZZROCK01000_P2N = 1025,
    FILE_EFFECTS_MAGNETO_ZZSHIELD01000_P2N = 1026,
    FILE_EFFECTS_MYSTIQU_PARTICLES_WAD = 1027,
    FILE_EFFECTS_MYSTIQU_ZZMYSTIQUSCOPE001_P2N = 1028,    // new in this release
    FILE_EFFECTS_NIGHTCR_PARTICLES_WAD = 1029,
    FILE_EFFECTS_PHOENIX_BALL_P_PS2_BIN = 1030,
    FILE_EFFECTS_PHOENIX_BASE_P_PS2_BIN = 1031,
    FILE_EFFECTS_PHOENIX_BIRD01_P_PS2_BIN = 1032,
    FILE_EFFECTS_PHOENIX_LB_P_PS2_BIN = 1033,
    FILE_EFFECTS_PHOENIX_MIDDLE_P_PS2_BIN = 1034,
    FILE_EFFECTS_PHOENIX_MOONRINGS_P_PS2_BIN = 1035,
    FILE_EFFECTS_PHOENIX_PARTICLES_WAD = 1036,
    FILE_EFFECTS_PHOENIX_RIBBON1_P_PS2_BIN = 1037,
    FILE_EFFECTS_PHOENIX_RIBBON2_P_PS2_BIN = 1038,
    FILE_EFFECTS_PHOENIX_RINGS_P_PS2_BIN = 1039,
    FILE_EFFECTS_PHOENIX_SHIELD_P_PS2_BIN = 1040,
    FILE_EFFECTS_PHOENIX_ZZBALL000_P2N = 1041,
    FILE_EFFECTS_PHOENIX_ZZBASE000_P2N = 1042,
    FILE_EFFECTS_PHOENIX_ZZBIRD01000_P2N = 1043,
    FILE_EFFECTS_PHOENIX_ZZLB000_P2N = 1044,
    FILE_EFFECTS_PHOENIX_ZZMIDDLE000_P2N = 1045,
    FILE_EFFECTS_PHOENIX_ZZMOONRINGS000_P2N = 1046,
    FILE_EFFECTS_PHOENIX_ZZRIBBON1000_P2N = 1047,
    FILE_EFFECTS_PHOENIX_ZZRIBBON2000_P2N = 1048,
    FILE_EFFECTS_PHOENIX_ZZRINGS000_P2N = 1049,
    FILE_EFFECTS_PHOENIX_ZZSHIELD000_P2N = 1050,
    FILE_EFFECTS_PSYLOCK_PARTICLES_WAD = 1051,
    FILE_EFFECTS_PYRO_PARTICLES_WAD = 1052,
    FILE_EFFECTS_PYRO_SKULL01_P_PS2_BIN = 1053,    // new in this release
    FILE_EFFECTS_PYRO_ZZSKULL01000_P2N = 1054,    // new in this release
    FILE_EFFECTS_ROGUE_HEART01_P_PS2_BIN = 1055,    // new in this release
    FILE_EFFECTS_ROGUE_PARTICLES_WAD = 1056,
    FILE_EFFECTS_ROGUE_ZZHEART01000_P2N = 1057,    // new in this release
    FILE_EFFECTS_SABRETO_COLUMN_P_PS2_BIN = 1058,
    FILE_EFFECTS_SABRETO_PARTICLES_WAD = 1059,
    FILE_EFFECTS_SABRETO_ZZCOLUMN000_P2N = 1060,
    FILE_EFFECTS_SENTINA_BALL01_P_PS2_BIN = 1061,    // new in this release
    FILE_EFFECTS_SENTINA_PARTICLES_WAD = 1062,
    FILE_EFFECTS_SENTINA_ZZBALL01000_P2N = 1063,    // new in this release
    FILE_EFFECTS_SENTINB_BALL01_P_PS2_BIN = 1064,
    FILE_EFFECTS_SENTINB_ORB01_P_PS2_BIN = 1065,
    FILE_EFFECTS_SENTINB_PARTICLES_WAD = 1066,
    FILE_EFFECTS_SENTINB_SHIELD01_P_PS2_BIN = 1067,
    FILE_EFFECTS_SENTINB_SPIKE01_P_PS2_BIN = 1068,
    FILE_EFFECTS_SENTINB_ZZBALL01000_P2N = 1069,
    FILE_EFFECTS_SENTINB_ZZORB01000_P2N = 1070,
    FILE_EFFECTS_SENTINB_ZZSHIELD01000_P2N = 1071,
    FILE_EFFECTS_SENTINB_ZZSPIKE01000_P2N = 1072,
    FILE_EFFECTS_STORM_LIGHTNING01_P2N = 1073,
    FILE_EFFECTS_STORM_ORB01_P_PS2_BIN = 1074,
    FILE_EFFECTS_STORM_PARTICLES_WAD = 1075,
    FILE_EFFECTS_STORM_PILLAR01_P_PS2_BIN = 1076,
    FILE_EFFECTS_STORM_TORNADO01_P_PS2_BIN = 1077,
    FILE_EFFECTS_STORM_ZZORB01000_P2N = 1078,
    FILE_EFFECTS_STORM_ZZPILLAR01000_P2N = 1079,
    FILE_EFFECTS_STORM_ZZTORNADO01000_P2N = 1080,
    FILE_EFFECTS_TOAD_PARTICLES_WAD = 1081,
    FILE_EFFECTS_TOAD_ZZTOADGLASS001_P2N = 1082,
    FILE_EFFECTS_WOLVERINE_COLUMN_P_PS2_BIN = 1083,
    FILE_EFFECTS_WOLVERINE_PARTICLES_WAD = 1084,
    FILE_EFFECTS_WOLVERINE_ZZCOLUMN000_P2N = 1085,
    FILE_FRONT_EFFECTS_SHELL_LINE03_LINE03_N_PS2_BIN = 1086,
    FILE_FRONT_EFFECTS_SHELL_LINE03_ZZLIN000_P2N = 1087,
    FILE_FRONT_EFFECTS_SHELL_LINE04_LINE04_N_PS2_BIN = 1088,
    FILE_FRONT_EFFECTS_SHELL_LINE04_ZZLIN000_P2N = 1089,
    FILE_FRONT_EFFECTS_SHELL_LINE11_LINE11_N_PS2_BIN = 1090,
    FILE_FRONT_EFFECTS_SHELL_LINE11_ZZLIN000_P2N = 1091,
    FILE_FRONT_EFFECTS_SHELL_LINE14_LINE14_N_PS2_BIN = 1092,
    FILE_FRONT_EFFECTS_SHELL_LINE14_ZZLIN000_P2N = 1093,
    FILE_FRONT_EFFECTS_SHELL_LINE36_LINE36_N_PS2_BIN = 1094,
    FILE_FRONT_EFFECTS_SHELL_LINE36_ZZLIN000_P2N = 1095,
    FILE_FRONT_EFFECTS_SHELL_LINE37_LINE37_N_PS2_BIN = 1096,
    FILE_FRONT_EFFECTS_SHELL_LINE37_ZZLIN000_P2N = 1097,
    FILE_FRONT_EFFECTS_SHELL_LINE81_LINE81_N_PS2_BIN = 1098,
    FILE_FRONT_EFFECTS_SHELL_LINE81_ZZLIN000_P2N = 1099,
    FILE_FRONT_EFFECTS_SHELL_LINE82_LINE82_N_PS2_BIN = 1100,
    FILE_FRONT_EFFECTS_SHELL_LINE82_ZZLIN000_P2N = 1101,
    FILE_FRONT_EFFECTS_SHELL_LINE83_LINE83_N_PS2_BIN = 1102,
    FILE_FRONT_EFFECTS_SHELL_LINE83_ZZLIN000_P2N = 1103,
    FILE_FRONT_EFFECTS_SHELL_XCIRCLE_XCIRCLE_P_PS2_BIN = 1104,
    FILE_FRONT_EFFECTS_SHELL_XCIRCLE_ZZXCI000_P2N = 1105,
    FILE_FRONT_FSOUND_WAD = 1106,    // new in this release
    FILE_FRONT_GSOUND_WAD = 1107,    // new in this release
    FILE_FRONT_ICON_XMENICON_ICO = 1108,
    FILE_FRONT_IPU_CER_BG_A_IPU = 1109,
    FILE_FRONT_IPU_CER_BG_B_IPU = 1110,
    FILE_FRONT_IPU_CER_BG_C_IPU = 1111,
    FILE_FRONT_IPU_CER_BG_D_IPU = 1112,
    FILE_FRONT_LOADINGSCREEN_ASTEROIDM_P2N = 1113,    // new in this release
    FILE_FRONT_LOADINGSCREEN_ASTEROIDMCONTROLROOM_P2N = 1114,    // new in this release
    FILE_FRONT_LOADINGSCREEN_ASTEROIDMGENERATOR_P2N = 1115,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BACKSTREET_P2N = 1116,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BAR_P2N = 1117,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BAS_P2N = 1118,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BASTION_P2N = 1119,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BEA_P2N = 1120,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BEAST_P2N = 1121,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BET_P2N = 1122,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BETSY_P2N = 1123,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BIS_P2N = 1124,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BISHOP_P2N = 1125,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BLO_P2N = 1126,    // new in this release
    FILE_FRONT_LOADINGSCREEN_BLOB_P2N = 1127,    // new in this release
    FILE_FRONT_LOADINGSCREEN_CYC_P2N = 1128,    // new in this release
    FILE_FRONT_LOADINGSCREEN_CYCLOPS_P2N = 1129,    // new in this release
    FILE_FRONT_LOADINGSCREEN_DANGERROOMCOLLESIUM_P2N = 1130,    // new in this release
    FILE_FRONT_LOADINGSCREEN_DANGERROOMMATRIX_P2N = 1131,    // new in this release
    FILE_FRONT_LOADINGSCREEN_DANGERROOMWW2_P2N = 1132,    // new in this release
    FILE_FRONT_LOADINGSCREEN_DAR_P2N = 1133,    // new in this release
    FILE_FRONT_LOADINGSCREEN_DARKPHOENIX_P2N = 1134,    // new in this release
    FILE_FRONT_LOADINGSCREEN_EGYPTCRYPT_P2N = 1135,    // new in this release
    FILE_FRONT_LOADINGSCREEN_EGYPTTHRONE_P2N = 1136,    // new in this release
    FILE_FRONT_LOADINGSCREEN_EGYPTTOMB_P2N = 1137,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FOR_P2N = 1138,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FORGE_P2N = 1139,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_BAS_P2N = 1140,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_BEA_P2N = 1141,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_BET_P2N = 1142,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_BIS_P2N = 1143,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_BLO_P2N = 1144,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_CYC_P2N = 1145,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_DAR_P2N = 1146,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_FOR_P2N = 1147,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_GAM_P2N = 1148,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_HAV_P2N = 1149,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_JUG_P2N = 1150,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_LAD_P2N = 1151,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_MAG_P2N = 1152,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_MYS_P2N = 1153,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_NIG_P2N = 1154,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_PHO_P2N = 1155,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_PSY_P2N = 1156,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_PYR_P2N = 1157,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_ROG_P2N = 1158,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_SAB_P2N = 1159,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_SNA_P2N = 1160,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_SNB_P2N = 1161,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_STO_P2N = 1162,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_TOA_P2N = 1163,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FREARCADE_WOL_P2N = 1164,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_BASTION_P2N = 1165,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_BEAST_P2N = 1166,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_BETSY_P2N = 1167,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_BISHOP_P2N = 1168,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_BLOB_P2N = 1169,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_CYCLOPS_P2N = 1170,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_DARKPHOENIX_P2N = 1171,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_FORGE_P2N = 1172,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_GAMBIT_P2N = 1173,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_HAVOK_P2N = 1174,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_JUGGERNAUT_P2N = 1175,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_LADYDEATHSTRIKE_P2N = 1176,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_MAGNETO_P2N = 1177,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_MYSTIQUE_P2N = 1178,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_NIGHTCRAWLER_P2N = 1179,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_PHOENIX_P2N = 1180,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_PSYLOCKE_P2N = 1181,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_PYRO_P2N = 1182,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_ROGUE_P2N = 1183,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_SABRETOOTH_P2N = 1184,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_SENTINELA_P2N = 1185,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_SENTINELB_P2N = 1186,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_STORM_P2N = 1187,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_TOAD_P2N = 1188,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_VS_P2N = 1189,    // new in this release
    FILE_FRONT_LOADINGSCREEN_FRENAMES_WOLVERINE_P2N = 1190,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GAM_P2N = 1191,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GAMBIT_P2N = 1192,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_BAS_P2N = 1193,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_BEA_P2N = 1194,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_BET_P2N = 1195,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_BIS_P2N = 1196,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_BLO_P2N = 1197,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_CYC_P2N = 1198,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_DAR_P2N = 1199,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_FOR_P2N = 1200,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_GAM_P2N = 1201,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_HAV_P2N = 1202,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_JUG_P2N = 1203,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_LAD_P2N = 1204,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_MAG_P2N = 1205,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_MYS_P2N = 1206,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_NIG_P2N = 1207,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_PHO_P2N = 1208,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_PSY_P2N = 1209,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_PYR_P2N = 1210,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_ROG_P2N = 1211,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_SAB_P2N = 1212,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_SNA_P2N = 1213,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_SNB_P2N = 1214,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_STO_P2N = 1215,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_TOA_P2N = 1216,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERARCADE_WOL_P2N = 1217,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_BASTION_P2N = 1218,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_BEAST_P2N = 1219,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_BETSY_P2N = 1220,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_BISHOP_P2N = 1221,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_BLOB_P2N = 1222,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_CYCLOPS_P2N = 1223,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_DARKPHOENIX_P2N = 1224,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_FORGE_P2N = 1225,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_GAMBIT_P2N = 1226,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_HAVOK_P2N = 1227,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_JUGGERNAUT_P2N = 1228,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_LADYDEATHSTRIKE_P2N = 1229,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_MAGNETO_P2N = 1230,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_MYSTIQUE_P2N = 1231,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_NIGHTCRAWLER_P2N = 1232,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_PHOENIX_P2N = 1233,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_PSYLOCKE_P2N = 1234,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_PYRO_P2N = 1235,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_ROGUE_P2N = 1236,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_SABRETOOTH_P2N = 1237,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_SENTINELA_P2N = 1238,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_SENTINELB_P2N = 1239,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_STORM_P2N = 1240,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_TOAD_P2N = 1241,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_VS_P2N = 1242,    // new in this release
    FILE_FRONT_LOADINGSCREEN_GERNAMES_WOLVERINE_P2N = 1243,    // new in this release
    FILE_FRONT_LOADINGSCREEN_HAV_P2N = 1244,    // new in this release
    FILE_FRONT_LOADINGSCREEN_HAVOK_P2N = 1245,    // new in this release
    FILE_FRONT_LOADINGSCREEN_JUG_P2N = 1246,    // new in this release
    FILE_FRONT_LOADINGSCREEN_JUGGERNAUT_P2N = 1247,    // new in this release
    FILE_FRONT_LOADINGSCREEN_LAD_P2N = 1248,    // new in this release
    FILE_FRONT_LOADINGSCREEN_LADYDEATHSTRIKE_P2N = 1249,    // new in this release
    FILE_FRONT_LOADINGSCREEN_LOUNGE_P2N = 1250,    // new in this release
    FILE_FRONT_LOADINGSCREEN_MAG_P2N = 1251,    // new in this release
    FILE_FRONT_LOADINGSCREEN_MAGNETO_P2N = 1252,    // new in this release
    FILE_FRONT_LOADINGSCREEN_MANHATTANCONSTRUCTION_P2N = 1253,    // new in this release
    FILE_FRONT_LOADINGSCREEN_MANHATTANSTREET_P2N = 1254,    // new in this release
    FILE_FRONT_LOADINGSCREEN_MORLOCKSUBWAYSTATION_P2N = 1255,    // new in this release
    FILE_FRONT_LOADINGSCREEN_MORLOCKTUNNELSEWER_P2N = 1256,    // new in this release
    FILE_FRONT_LOADINGSCREEN_MYS_P2N = 1257,    // new in this release
    FILE_FRONT_LOADINGSCREEN_MYSTIQUE_P2N = 1258,    // new in this release
    FILE_FRONT_LOADINGSCREEN_NIG_P2N = 1259,    // new in this release
    FILE_FRONT_LOADINGSCREEN_NIGHTCRAWLER_P2N = 1260,    // new in this release
    FILE_FRONT_LOADINGSCREEN_PHO_P2N = 1261,    // new in this release
    FILE_FRONT_LOADINGSCREEN_PHOENIX_P2N = 1262,    // new in this release
    FILE_FRONT_LOADINGSCREEN_PSY_P2N = 1263,    // new in this release
    FILE_FRONT_LOADINGSCREEN_PSYLOCKE_P2N = 1264,    // new in this release
    FILE_FRONT_LOADINGSCREEN_PYR_P2N = 1265,    // new in this release
    FILE_FRONT_LOADINGSCREEN_PYRO_P2N = 1266,    // new in this release
    FILE_FRONT_LOADINGSCREEN_ROG_P2N = 1267,    // new in this release
    FILE_FRONT_LOADINGSCREEN_ROGUE_P2N = 1268,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SAB_P2N = 1269,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SABRETOOTH_P2N = 1270,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SAVAGECITADEL_P2N = 1271,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SAVAGELAGOON_P2N = 1272,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SAVAGELAVAPIT_P2N = 1273,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SAVAGEWATERFALL_P2N = 1274,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SENTINELA_P2N = 1275,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SENTINELB_P2N = 1276,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SNA_P2N = 1277,    // new in this release
    FILE_FRONT_LOADINGSCREEN_SNB_P2N = 1278,    // new in this release
    FILE_FRONT_LOADINGSCREEN_STO_P2N = 1279,    // new in this release
    FILE_FRONT_LOADINGSCREEN_STORM_P2N = 1280,    // new in this release
    FILE_FRONT_LOADINGSCREEN_TOA_P2N = 1281,    // new in this release
    FILE_FRONT_LOADINGSCREEN_TOAD_P2N = 1282,    // new in this release
    FILE_FRONT_LOADINGSCREEN_VS_P2N = 1283,    // new in this release
    FILE_FRONT_LOADINGSCREEN_WOL_P2N = 1284,    // new in this release
    FILE_FRONT_LOADINGSCREEN_WOLVERINE_P2N = 1285,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XMANSIONEXTERIOR_P2N = 1286,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XMANSIONHANGAR_P2N = 1287,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XMANSIONINTERIOR_P2N = 1288,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XMENTITLESCREEN_P2N = 1289,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XNDLEGALSCREEN_P2N = 1290,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XNDLEGALSCREEN4FRE_P2N = 1291,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XNDLEGALSCREEN4GER_P2N = 1292,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XNDLEGALSCREEN4ITA_P2N = 1293,    // new in this release
    FILE_FRONT_LOADINGSCREEN_XNDLEGALSCREEN4PAL_P2N = 1294,    // new in this release
    FILE_FRONT_SOUND_WAD = 1295,
    FILE_FRONT_SPRITES_ARENAS_WAD = 1296,
    FILE_FRONT_SPRITES_BACKGROUND01_TGA = 1297,
    FILE_FRONT_SPRITES_BIGCHARHEADS_WAD = 1298,    // new in this release
    FILE_FRONT_SPRITES_CERE_WAD = 1299,
    FILE_FRONT_SPRITES_CHARHEADS_WAD = 1300,
    FILE_FRONT_SPRITES_COMPUTER_WAD = 1301,
    FILE_FRONT_SPRITES_GRAPH_WAD = 1302,
    FILE_FRONT_SPRITES_HELPFONT_BMP = 1303,
    FILE_FRONT_SPRITES_HELPFONTFRE_BMP = 1304,    // new in this release
    FILE_FRONT_SPRITES_HELPFONTGER_BMP = 1305,    // new in this release
    FILE_FRONT_SPRITES_ICONS_WAD = 1306,    // new in this release
    FILE_FRONT_SPRITES_LOADING_P2N = 1307,
    FILE_FRONT_SPRITES_LOADINGA_P2N = 1308,
    FILE_FRONT_SPRITES_LOADINGB_P2N = 1309,
    FILE_FRONT_SPRITES_LOADINGC_P2N = 1310,
    FILE_FRONT_SPRITES_LOADINGD_P2N = 1311,
    FILE_FRONT_SPRITES_LOADINGFRENCH_P2N = 1312,    // new in this release
    FILE_FRONT_SPRITES_LOADINGGERMAN_P2N = 1313,    // new in this release
    FILE_FRONT_SPRITES_MAIN_WAD = 1314,    // new in this release
    FILE_FRONT_SPRITES_MAINFONT_BMP = 1315,
    FILE_FRONT_SPRITES_MAINFONTFRE_BMP = 1316,    // new in this release
    FILE_FRONT_SPRITES_MAINFONTGER_BMP = 1317,    // new in this release
    FILE_FRONT_SPRITES_MENUINSTR_P2N = 1318,
    FILE_FRONT_SPRITES_NUMERIC_WAD = 1319,
    FILE_FRONT_SPRITES_P1BG_P2N = 1320,
    FILE_FRONT_SPRITES_P2BG_P2N = 1321,
    FILE_FRONT_SPRITES_PLAYER1_P2N = 1322,
    FILE_FRONT_SPRITES_PLAYER2_P2N = 1323,
    FILE_FRONT_SPRITES_POPUPCVP_P2N = 1324,
    FILE_FRONT_SPRITES_POPUPPVC_P2N = 1325,
    FILE_FRONT_SPRITES_POPUPPVP_P2N = 1326,
    FILE_FRONT_SPRITES_PROGRAM_WAD = 1327,
    FILE_FRONT_SPRITES_SCORE_WAD = 1328,
    FILE_FRONT_SPRITES_SIDEONE_WAD = 1329,
    FILE_FRONT_SPRITES_SUBARENAS_WAD = 1330,
    FILE_MUSIC_XM3_CITADEL_RAW = 1331,
    FILE_MUSIC_XM3_DANGER_RAW = 1332,
    FILE_MUSIC_XM3_EGYPT_RAW = 1333,
    FILE_MUSIC_XM3_MANSION_RAW = 1334,
    FILE_MUSIC_XM3_MORLOCK_RAW = 1335,
    FILE_MUSIC_XM3_SAVAGE_RAW = 1336,
    FILE_MUSIC_XM3_SENTINEL_RAW = 1337,
    FILE_MUSIC_XM3_SHELL_RAW = 1338,
    FILE_MUSIC_XM3_SPACE_RAW = 1339,
    FILE_PANEL_PANEL01_P2N = 1340,
    FILE_PANEL_PANEL03_P2N = 1341,
    FILE_PANEL_PANEL04_P2N = 1342,
    FILE_PRESENT_BASTIO01_BASTION01_P_PS2_BIN = 1343,
    FILE_PRESENT_BASTIO02_BASTION02_P_PS2_BIN = 1344,
    FILE_PRESENT_BEAST01_BEAST01_P_PS2_BIN = 1345,
    FILE_PRESENT_BEAST02_BEAST02_P_PS2_BIN = 1346,
    FILE_PRESENT_BEGIN01_BEGIN01_P_PS2_BIN = 1347,
    FILE_PRESENT_BEGIN02_BEGIN02_P_PS2_BIN = 1348,
    FILE_PRESENT_BISHOP01_BISHOP01_P_PS2_BIN = 1349,
    FILE_PRESENT_BISHOP02_BISHOP02_P_PS2_BIN = 1350,
    FILE_PRESENT_BLOB01_BLOB01_P_PS2_BIN = 1351,
    FILE_PRESENT_BLOB02_BLOB02_P_PS2_BIN = 1352,
    FILE_PRESENT_BPSYLO01_PSYLOCKEB01_P_PS2_BIN = 1353,
    FILE_PRESENT_BPSYLO02_PSYLOCKEB02_P_PS2_BIN = 1354,
    FILE_PRESENT_CONTINUEOBJ1_CONTINUEOBJ1_P_PS2_BIN = 1355,
    FILE_PRESENT_CONTINUEOBJ1_ZZCON000_P2N = 1356,
    FILE_PRESENT_CONTINUEOBJ2_CONTINUEOBJ2_P_PS2_BIN = 1357,
    FILE_PRESENT_CONTINUEOBJ2_ZZCON000_P2N = 1358,
    FILE_PRESENT_CONTINUEOBJ3_CONTINUEOBJ3_P_PS2_BIN = 1359,
    FILE_PRESENT_CONTINUEOBJ3_ZZCON000_P2N = 1360,
    FILE_PRESENT_CONTINUEOBJ4_CONTINUEOBJ4_P_PS2_BIN = 1361,
    FILE_PRESENT_CONTINUEOBJ4_ZZCON000_P2N = 1362,
    FILE_PRESENT_CONTINUEOBJ5_CONTINUEOBJ5_P_PS2_BIN = 1363,
    FILE_PRESENT_CONTINUEOBJ5_ZZCON000_P2N = 1364,
    FILE_PRESENT_CONTINUEOBJ6_CONTINUEOBJ6_P_PS2_BIN = 1365,
    FILE_PRESENT_CONTINUEOBJ6_ZZCON000_P2N = 1366,
    FILE_PRESENT_CONTINUEOBJ7_CONTINUEOBJ7_P_PS2_BIN = 1367,
    FILE_PRESENT_CONTINUEOBJ7_ZZCON000_P2N = 1368,
    FILE_PRESENT_CONTINUEOBJ8_CONTINUEOBJ8_P_PS2_BIN = 1369,
    FILE_PRESENT_CONTINUEOBJ8_ZZCON000_P2N = 1370,
    FILE_PRESENT_CONTINUEOBJ9_CONTINUEOBJ9_P_PS2_BIN = 1371,
    FILE_PRESENT_CONTINUEOBJ9_ZZCON000_P2N = 1372,
    FILE_PRESENT_CONTROLBOX01_COBJ1_P_PS2_BIN = 1373,
    FILE_PRESENT_CONTROLBOX02_COBJ2_P_PS2_BIN = 1374,
    FILE_PRESENT_CYCLOP01_CYCLOP01_P_PS2_BIN = 1375,
    FILE_PRESENT_CYCLOP02_CYCLOP02_P_PS2_BIN = 1376,
    FILE_PRESENT_DARKPH01_DARKPHOENIX01_P_PS2_BIN = 1377,
    FILE_PRESENT_DARKPH02_DARKPHOENIX02_P_PS2_BIN = 1378,
    FILE_PRESENT_DRAW01_DRAW01_P_PS2_BIN = 1379,
    FILE_PRESENT_DRAW02_DRAW02_P_PS2_BIN = 1380,
    FILE_PRESENT_FIGHT01_FIGHT01_P_PS2_BIN = 1381,
    FILE_PRESENT_FIGHT02_FIGHT02_P_PS2_BIN = 1382,
    FILE_PRESENT_FORGE01_FORGE01_P_PS2_BIN = 1383,
    FILE_PRESENT_FORGE02_FORGE02_P_PS2_BIN = 1384,
    FILE_PRESENT_GAMBIT01_GAMBIT01_P_PS2_BIN = 1385,
    FILE_PRESENT_GAMBIT02_GAMBIT02_P_PS2_BIN = 1386,
    FILE_PRESENT_GAMEOV01_GAMEOVER01_P_PS2_BIN = 1387,
    FILE_PRESENT_GAMEOV02_GAMEOVER02_P_PS2_BIN = 1388,
    FILE_PRESENT_HAVOK01_HAVOK02_P_PS2_BIN = 1389,
    FILE_PRESENT_HAVOK02_HAVOK02_P_PS2_BIN = 1390,
    FILE_PRESENT_JUGGER01_JUGGER01_P_PS2_BIN = 1391,
    FILE_PRESENT_JUGGER02_JUGGER02_P_PS2_BIN = 1392,
    FILE_PRESENT_KO01_KO01_P_PS2_BIN = 1393,
    FILE_PRESENT_KO02_KO02_P_PS2_BIN = 1394,
    FILE_PRESENT_LADYDE01_LADYDEATH01_P_PS2_BIN = 1395,
    FILE_PRESENT_LADYDE02_LADYDEATH02_P_PS2_BIN = 1396,
    FILE_PRESENT_MAGNET01_MAGNETO01_P_PS2_BIN = 1397,
    FILE_PRESENT_MAGNET02_MAGNETO02_P_PS2_BIN = 1398,
    FILE_PRESENT_MYSTIQ01_MYSTIQUE01_P_PS2_BIN = 1399,
    FILE_PRESENT_MYSTIQ02_MYSTIQUE02_P_PS2_BIN = 1400,
    FILE_PRESENT_NIGHTC01_NIGHT01_P_PS2_BIN = 1401,
    FILE_PRESENT_NIGHTC02_NIGHT02_P_PS2_BIN = 1402,
    FILE_PRESENT_PERFEC01_PERFECT01_P_PS2_BIN = 1403,
    FILE_PRESENT_PERFEC02_PERFECT02_P_PS2_BIN = 1404,
    FILE_PRESENT_PHOENI01_PHOENIX01_P_PS2_BIN = 1405,
    FILE_PRESENT_PHOENI02_PHOENIX02_P_PS2_BIN = 1406,
    FILE_PRESENT_PSYLOC01_PSYLOCKE01_P_PS2_BIN = 1407,
    FILE_PRESENT_PSYLOC02_PSYLOCKE02_P_PS2_BIN = 1408,
    FILE_PRESENT_PYRO01_PYRO01_P_PS2_BIN = 1409,
    FILE_PRESENT_PYRO02_PYRO02_P_PS2_BIN = 1410,
    FILE_PRESENT_READY01_READY01_P_PS2_BIN = 1411,
    FILE_PRESENT_READY01_ZZREA000_P2N = 1412,
    FILE_PRESENT_READY02_READY02_P_PS2_BIN = 1413,
    FILE_PRESENT_READY02_ZZREA000_P2N = 1414,
    FILE_PRESENT_ROGUE01_ROGUE01_P_PS2_BIN = 1415,
    FILE_PRESENT_ROGUE02_ROGUE02_P_PS2_BIN = 1416,
    FILE_PRESENT_SABRET01_SABRE01_P_PS2_BIN = 1417,
    FILE_PRESENT_SABRET02_SABRE02_P_PS2_BIN = 1418,
    FILE_PRESENT_SENTIA01_SENTINEL01_P_PS2_BIN = 1419,
    FILE_PRESENT_SENTIA02_SENTINEL02_P_PS2_BIN = 1420,
    FILE_PRESENT_SENTIB01_SENINELB01_P_PS2_BIN = 1421,
    FILE_PRESENT_SENTIB02_SENINELB02_P_PS2_BIN = 1422,
    FILE_PRESENT_STORM01_STORM01_P_PS2_BIN = 1423,
    FILE_PRESENT_STORM02_STORM02_P_PS2_BIN = 1424,
    FILE_PRESENT_TIMEOV01_TIMEOVER01_P_PS2_BIN = 1425,
    FILE_PRESENT_TIMEOV02_TIMEOVER02_P_PS2_BIN = 1426,
    FILE_PRESENT_TOAD01_TOAD01_P_PS2_BIN = 1427,
    FILE_PRESENT_TOAD02_TOAD02_P_PS2_BIN = 1428,
    FILE_PRESENT_WINS01_WINS01_P_PS2_BIN = 1429,
    FILE_PRESENT_WINS02_WINS02_P_PS2_BIN = 1430,
    FILE_PRESENT_WOLVER01_WOLVERINE01_P_PS2_BIN = 1431,
    FILE_PRESENT_WOLVER02_WOLVERINE02_P_PS2_BIN = 1432,
    FILE_PRESENTF_BASTIO01_BASTION01_P_PS2_BIN = 1433,    // new in this release
    FILE_PRESENTF_BASTIO02_BASTION02_P_PS2_BIN = 1434,    // new in this release
    FILE_PRESENTF_BEAST01_BEAST01_P_PS2_BIN = 1435,    // new in this release
    FILE_PRESENTF_BEAST02_BEAST02_P_PS2_BIN = 1436,    // new in this release
    FILE_PRESENTF_BEGIN01_BEGIN01_P_PS2_BIN = 1437,    // new in this release
    FILE_PRESENTF_BEGIN02_BEGIN02_P_PS2_BIN = 1438,    // new in this release
    FILE_PRESENTF_BISHOP01_BISHOP01_P_PS2_BIN = 1439,    // new in this release
    FILE_PRESENTF_BISHOP02_BISHOP02_P_PS2_BIN = 1440,    // new in this release
    FILE_PRESENTF_BLOB01_BLOB01_P_PS2_BIN = 1441,    // new in this release
    FILE_PRESENTF_BLOB02_BLOB02_P_PS2_BIN = 1442,    // new in this release
    FILE_PRESENTF_BPSYLO01_PSYLOCKEB01_P_PS2_BIN = 1443,    // new in this release
    FILE_PRESENTF_BPSYLO02_PSYLOCKEB02_P_PS2_BIN = 1444,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ1_CONTINUEOBJ1_P_PS2_BIN = 1445,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ2_CONTINUEOBJ2_P_PS2_BIN = 1446,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ3_CONTINUEOBJ3_P_PS2_BIN = 1447,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ4_CONTINUEOBJ4_P_PS2_BIN = 1448,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ5_CONTINUEOBJ5_P_PS2_BIN = 1449,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ6_CONTINUEOBJ6_P_PS2_BIN = 1450,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ7_CONTINUEOBJ7_P_PS2_BIN = 1451,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ8_CONTINUEOBJ8_P_PS2_BIN = 1452,    // new in this release
    FILE_PRESENTF_CONTINUEOBJ9_CONTINUEOBJ9_P_PS2_BIN = 1453,    // new in this release
    FILE_PRESENTF_CONTROLBOX01_COBJ1_P_PS2_BIN = 1454,    // new in this release
    FILE_PRESENTF_CONTROLBOX02_COBJ2_P_PS2_BIN = 1455,    // new in this release
    FILE_PRESENTF_CYCLOP01_CYCLOP01_P_PS2_BIN = 1456,    // new in this release
    FILE_PRESENTF_CYCLOP02_CYCLOP02_P_PS2_BIN = 1457,    // new in this release
    FILE_PRESENTF_DARKPH01_DARKPHOENIX01_P_PS2_BIN = 1458,    // new in this release
    FILE_PRESENTF_DARKPH02_DARKPHOENIX02_P_PS2_BIN = 1459,    // new in this release
    FILE_PRESENTF_DRAW01_DRAW01_P_PS2_BIN = 1460,    // new in this release
    FILE_PRESENTF_DRAW02_DRAW02_P_PS2_BIN = 1461,    // new in this release
    FILE_PRESENTF_FIGHT01_FIGHT01_P_PS2_BIN = 1462,    // new in this release
    FILE_PRESENTF_FIGHT02_FIGHT02_P_PS2_BIN = 1463,    // new in this release
    FILE_PRESENTF_FORGE01_FORGE01_P_PS2_BIN = 1464,    // new in this release
    FILE_PRESENTF_FORGE02_FORGE02_P_PS2_BIN = 1465,    // new in this release
    FILE_PRESENTF_GAMBIT01_GAMBIT01_P_PS2_BIN = 1466,    // new in this release
    FILE_PRESENTF_GAMBIT02_GAMBIT02_P_PS2_BIN = 1467,    // new in this release
    FILE_PRESENTF_GAMEOV01_GAMEOVER01_P_PS2_BIN = 1468,    // new in this release
    FILE_PRESENTF_GAMEOV02_GAMEOVER02_P_PS2_BIN = 1469,    // new in this release
    FILE_PRESENTF_HAVOK01_HAVOK02_P_PS2_BIN = 1470,    // new in this release
    FILE_PRESENTF_HAVOK02_HAVOK02_P_PS2_BIN = 1471,    // new in this release
    FILE_PRESENTF_JUGGER01_JUGGER01_P_PS2_BIN = 1472,    // new in this release
    FILE_PRESENTF_JUGGER02_JUGGER02_P_PS2_BIN = 1473,    // new in this release
    FILE_PRESENTF_KO01_KO01_P_PS2_BIN = 1474,    // new in this release
    FILE_PRESENTF_KO02_KO02_P_PS2_BIN = 1475,    // new in this release
    FILE_PRESENTF_LADYDE01_LADYDEATH01_P_PS2_BIN = 1476,    // new in this release
    FILE_PRESENTF_LADYDE02_LADYDEATH02_P_PS2_BIN = 1477,    // new in this release
    FILE_PRESENTF_LOSE01_LOSES01_P_PS2_BIN = 1478,    // new in this release
    FILE_PRESENTF_LOSE02_LOSES02_P_PS2_BIN = 1479,    // new in this release
    FILE_PRESENTF_MAGNET01_MAGNETO01_P_PS2_BIN = 1480,    // new in this release
    FILE_PRESENTF_MAGNET02_MAGNETO02_P_PS2_BIN = 1481,    // new in this release
    FILE_PRESENTF_MYSTIQ01_MYSTIQUE01_P_PS2_BIN = 1482,    // new in this release
    FILE_PRESENTF_MYSTIQ01_MYSTIQUE02_P_PS2_BIN = 1483,    // new in this release
    FILE_PRESENTF_MYSTIQ02_MYSTIQUE02_P_PS2_BIN = 1484,    // new in this release
    FILE_PRESENTF_NEW_OLD_CYCLOP01_CYCLOP01_P_PS2_BIN = 1485,    // new in this release
    FILE_PRESENTF_NEW_OLD_CYCLOP02_CYCLOP02_P_PS2_BIN = 1486,    // new in this release
    FILE_PRESENTF_NIGHTC01_NIGHT01_P_PS2_BIN = 1487,    // new in this release
    FILE_PRESENTF_NIGHTC02_NIGHT02_P_PS2_BIN = 1488,    // new in this release
    FILE_PRESENTF_OLD_CYCLOP01_CYCLOP01_P_PS2_BIN = 1489,    // new in this release
    FILE_PRESENTF_OLD_CYCLOP02_CYCLOP02_P_PS2_BIN = 1490,    // new in this release
    FILE_PRESENTF_PERFEC01_PERFECT01_P_PS2_BIN = 1491,    // new in this release
    FILE_PRESENTF_PERFEC02_PERFECT02_P_PS2_BIN = 1492,    // new in this release
    FILE_PRESENTF_PHOENI01_PHOENIX01_P_PS2_BIN = 1493,    // new in this release
    FILE_PRESENTF_PHOENI02_PHOENIX02_P_PS2_BIN = 1494,    // new in this release
    FILE_PRESENTF_PSYLOC01_PSYLOCKE01_P_PS2_BIN = 1495,    // new in this release
    FILE_PRESENTF_PSYLOC02_PSYLOCKE02_P_PS2_BIN = 1496,    // new in this release
    FILE_PRESENTF_PYRO01_PYRO01_P_PS2_BIN = 1497,    // new in this release
    FILE_PRESENTF_PYRO02_PYRO02_P_PS2_BIN = 1498,    // new in this release
    FILE_PRESENTF_READY01_READY01_P_PS2_BIN = 1499,    // new in this release
    FILE_PRESENTF_READY02_READY02_P_PS2_BIN = 1500,    // new in this release
    FILE_PRESENTF_ROGUE01_ROGUE01_P_PS2_BIN = 1501,    // new in this release
    FILE_PRESENTF_ROGUE02_ROGUE02_P_PS2_BIN = 1502,    // new in this release
    FILE_PRESENTF_SABRET01_SABRE01_P_PS2_BIN = 1503,    // new in this release
    FILE_PRESENTF_SABRET02_SABRE02_P_PS2_BIN = 1504,    // new in this release
    FILE_PRESENTF_SENTIA01_SENTINEL01_P_PS2_BIN = 1505,    // new in this release
    FILE_PRESENTF_SENTIA02_SENTINEL02_P_PS2_BIN = 1506,    // new in this release
    FILE_PRESENTF_SENTIB01_SENINELB01_P_PS2_BIN = 1507,    // new in this release
    FILE_PRESENTF_SENTIB02_SENINELB02_P_PS2_BIN = 1508,    // new in this release
    FILE_PRESENTF_STORM01_STORM01_P_PS2_BIN = 1509,    // new in this release
    FILE_PRESENTF_STORM02_STORM02_P_PS2_BIN = 1510,    // new in this release
    FILE_PRESENTF_TIMEOV01_TIMEOV01_P_PS2_BIN = 1511,    // new in this release
    FILE_PRESENTF_TIMEOV01_TIMEOVER01_P_PS2_BIN = 1512,    // new in this release
    FILE_PRESENTF_TIMEOV02_TIMEOV02_P_PS2_BIN = 1513,    // new in this release
    FILE_PRESENTF_TIMEOV02_TIMEOVER02_P_PS2_BIN = 1514,    // new in this release
    FILE_PRESENTF_TOAD01_TOAD01_P_PS2_BIN = 1515,    // new in this release
    FILE_PRESENTF_TOAD02_TOAD02_P_PS2_BIN = 1516,    // new in this release
    FILE_PRESENTF_WINS01_WINS01_P_PS2_BIN = 1517,    // new in this release
    FILE_PRESENTF_WINS02_WINS02_P_PS2_BIN = 1518,    // new in this release
    FILE_PRESENTF_WOLVER01_WOLVERINE01_P_PS2_BIN = 1519,    // new in this release
    FILE_PRESENTF_WOLVER02_WOLVERINE02_P_PS2_BIN = 1520,    // new in this release
    FILE_PRESENTG_BASTIO01_BASTION01_P_PS2_BIN = 1521,    // new in this release
    FILE_PRESENTG_BASTIO02_BASTION02_P_PS2_BIN = 1522,    // new in this release
    FILE_PRESENTG_BEAST01_BEAST01_P_PS2_BIN = 1523,    // new in this release
    FILE_PRESENTG_BEAST02_BEAST02_P_PS2_BIN = 1524,    // new in this release
    FILE_PRESENTG_BEGIN01_BEGIN01_P_PS2_BIN = 1525,    // new in this release
    FILE_PRESENTG_BEGIN02_BEGIN02_P_PS2_BIN = 1526,    // new in this release
    FILE_PRESENTG_BISHOP01_BISHOP01_P_PS2_BIN = 1527,    // new in this release
    FILE_PRESENTG_BISHOP02_BISHOP02_P_PS2_BIN = 1528,    // new in this release
    FILE_PRESENTG_BLOB01_BLOB01_P_PS2_BIN = 1529,    // new in this release
    FILE_PRESENTG_BLOB02_BLOB02_P_PS2_BIN = 1530,    // new in this release
    FILE_PRESENTG_BPSYLO01_PSYLOCKEB01_P_PS2_BIN = 1531,    // new in this release
    FILE_PRESENTG_BPSYLO02_PSYLOCKEB02_P_PS2_BIN = 1532,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ1_CONTINUEOBJ1_P_PS2_BIN = 1533,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ2_CONTINUEOBJ2_P_PS2_BIN = 1534,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ3_CONTINUEOBJ3_P_PS2_BIN = 1535,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ4_CONTINUEOBJ4_P_PS2_BIN = 1536,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ5_CONTINUEOBJ5_P_PS2_BIN = 1537,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ6_CONTINUEOBJ6_P_PS2_BIN = 1538,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ7_CONTINUEOBJ7_P_PS2_BIN = 1539,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ8_CONTINUEOBJ8_P_PS2_BIN = 1540,    // new in this release
    FILE_PRESENTG_CONTINUEOBJ9_CONTINUEOBJ9_P_PS2_BIN = 1541,    // new in this release
    FILE_PRESENTG_CONTROLBOX01_COBJ1_P_PS2_BIN = 1542,    // new in this release
    FILE_PRESENTG_CONTROLBOX02_COBJ2_P_PS2_BIN = 1543,    // new in this release
    FILE_PRESENTG_CYCLOP01_CYCLOP01_P_PS2_BIN = 1544,    // new in this release
    FILE_PRESENTG_CYCLOP02_CYCLOP02_P_PS2_BIN = 1545,    // new in this release
    FILE_PRESENTG_DARKPH01_DARKPHOENIX01_P_PS2_BIN = 1546,    // new in this release
    FILE_PRESENTG_DARKPH02_DARKPHOENIX02_P_PS2_BIN = 1547,    // new in this release
    FILE_PRESENTG_DRAW01_DRAW01_P_PS2_BIN = 1548,    // new in this release
    FILE_PRESENTG_DRAW02_DRAW02_P_PS2_BIN = 1549,    // new in this release
    FILE_PRESENTG_FIGHT01_FIGHT01_P_PS2_BIN = 1550,    // new in this release
    FILE_PRESENTG_FIGHT02_FIGHT02_P_PS2_BIN = 1551,    // new in this release
    FILE_PRESENTG_FORGE01_FORGE01_P_PS2_BIN = 1552,    // new in this release
    FILE_PRESENTG_FORGE02_FORGE02_P_PS2_BIN = 1553,    // new in this release
    FILE_PRESENTG_GAMBIT01_GAMBIT01_P_PS2_BIN = 1554,    // new in this release
    FILE_PRESENTG_GAMBIT02_GAMBIT02_P_PS2_BIN = 1555,    // new in this release
    FILE_PRESENTG_GAMEOV01_GAMEOVER01_P_PS2_BIN = 1556,    // new in this release
    FILE_PRESENTG_GAMEOV02_GAMEOVER02_P_PS2_BIN = 1557,    // new in this release
    FILE_PRESENTG_HAVOK01_HAVOK02_P_PS2_BIN = 1558,    // new in this release
    FILE_PRESENTG_HAVOK02_HAVOK02_P_PS2_BIN = 1559,    // new in this release
    FILE_PRESENTG_JUGGER01_JUGGER01_P_PS2_BIN = 1560,    // new in this release
    FILE_PRESENTG_JUGGER02_JUGGER02_P_PS2_BIN = 1561,    // new in this release
    FILE_PRESENTG_KO01_KO01_P_PS2_BIN = 1562,    // new in this release
    FILE_PRESENTG_KO02_KO02_P_PS2_BIN = 1563,    // new in this release
    FILE_PRESENTG_LADYDE01_LADYDEATH01_P_PS2_BIN = 1564,    // new in this release
    FILE_PRESENTG_LADYDE02_LADYDEATH02_P_PS2_BIN = 1565,    // new in this release
    FILE_PRESENTG_LOSE01_LOSES01_P_PS2_BIN = 1566,    // new in this release
    FILE_PRESENTG_LOSE02_LOSES02_P_PS2_BIN = 1567,    // new in this release
    FILE_PRESENTG_MAGNET01_MAGNETO01_P_PS2_BIN = 1568,    // new in this release
    FILE_PRESENTG_MAGNET02_MAGNETO02_P_PS2_BIN = 1569,    // new in this release
    FILE_PRESENTG_MYSTIQ01_MYSTIQUE01_P_PS2_BIN = 1570,    // new in this release
    FILE_PRESENTG_MYSTIQ01_MYSTIQUE02_P_PS2_BIN = 1571,    // new in this release
    FILE_PRESENTG_MYSTIQ02_MYSTIQUE02_P_PS2_BIN = 1572,    // new in this release
    FILE_PRESENTG_NEW_OLD_CYCLOP01_CYCLOP01_P_PS2_BIN = 1573,    // new in this release
    FILE_PRESENTG_NEW_OLD_CYCLOP02_CYCLOP02_P_PS2_BIN = 1574,    // new in this release
    FILE_PRESENTG_NIGHTC01_NIGHT01_P_PS2_BIN = 1575,    // new in this release
    FILE_PRESENTG_NIGHTC02_NIGHT02_P_PS2_BIN = 1576,    // new in this release
    FILE_PRESENTG_OLD_CYCLOP01_CYCLOP01_P_PS2_BIN = 1577,    // new in this release
    FILE_PRESENTG_OLD_CYCLOP02_CYCLOP02_P_PS2_BIN = 1578,    // new in this release
    FILE_PRESENTG_PERFEC01_PERFECT01_P_PS2_BIN = 1579,    // new in this release
    FILE_PRESENTG_PERFEC02_PERFECT02_P_PS2_BIN = 1580,    // new in this release
    FILE_PRESENTG_PHOENI01_PHOENIX01_P_PS2_BIN = 1581,    // new in this release
    FILE_PRESENTG_PHOENI02_PHOENIX02_P_PS2_BIN = 1582,    // new in this release
    FILE_PRESENTG_PSYLOC01_PSYLOCKE01_P_PS2_BIN = 1583,    // new in this release
    FILE_PRESENTG_PSYLOC02_PSYLOCKE02_P_PS2_BIN = 1584,    // new in this release
    FILE_PRESENTG_PYRO01_PYRO01_P_PS2_BIN = 1585,    // new in this release
    FILE_PRESENTG_PYRO02_PYRO02_P_PS2_BIN = 1586,    // new in this release
    FILE_PRESENTG_READY01_READY01_P_PS2_BIN = 1587,    // new in this release
    FILE_PRESENTG_READY02_READY02_P_PS2_BIN = 1588,    // new in this release
    FILE_PRESENTG_ROGUE01_ROGUE01_P_PS2_BIN = 1589,    // new in this release
    FILE_PRESENTG_ROGUE02_ROGUE02_P_PS2_BIN = 1590,    // new in this release
    FILE_PRESENTG_SABRET01_SABRE01_P_PS2_BIN = 1591,    // new in this release
    FILE_PRESENTG_SABRET02_SABRE02_P_PS2_BIN = 1592,    // new in this release
    FILE_PRESENTG_SENTIA01_SENTINEL01_P_PS2_BIN = 1593,    // new in this release
    FILE_PRESENTG_SENTIA02_SENTINEL02_P_PS2_BIN = 1594,    // new in this release
    FILE_PRESENTG_SENTIB01_SENINELB01_P_PS2_BIN = 1595,    // new in this release
    FILE_PRESENTG_SENTIB02_SENINELB02_P_PS2_BIN = 1596,    // new in this release
    FILE_PRESENTG_STORM01_STORM01_P_PS2_BIN = 1597,    // new in this release
    FILE_PRESENTG_STORM02_STORM02_P_PS2_BIN = 1598,    // new in this release
    FILE_PRESENTG_TIMEOV01_TIMEOVER01_P_PS2_BIN = 1599,    // new in this release
    FILE_PRESENTG_TIMEOV02_TIMEOVER02_P_PS2_BIN = 1600,    // new in this release
    FILE_PRESENTG_TOAD01_TOAD01_P_PS2_BIN = 1601,    // new in this release
    FILE_PRESENTG_TOAD02_TOAD02_P_PS2_BIN = 1602,    // new in this release
    FILE_PRESENTG_WINS01_WINS01_P_PS2_BIN = 1603,    // new in this release
    FILE_PRESENTG_WINS02_WINS02_P_PS2_BIN = 1604,    // new in this release
    FILE_PRESENTG_WOLVER01_WOLVERINE01_P_PS2_BIN = 1605,    // new in this release
    FILE_PRESENTG_WOLVER02_WOLVERINE02_P_PS2_BIN = 1606,    // new in this release
    FILE_SHARED_EV_SHA_DTA = 1607,
    FILE_SHARED_EV_SHA_P_DTA = 1608,
    FILE_SHARED_FSOUND_WAD = 1609,    // new in this release
    FILE_SHARED_GSOUND_WAD = 1610,    // new in this release
    FILE_SHARED_SHA_SETS_DTA = 1611,
    FILE_SHARED_SHARED_RTT = 1612,
    FILE_SHARED_SOUND_WAD = 1613,
    FILE_SPRITES_BASTION_BEAM_P2N = 1614,
    FILE_SPRITES_BEAM02_P2N = 1615,
    FILE_SPRITES_BISHOP_BEAM_P2N = 1616,
    FILE_SPRITES_FORGE_BEAM_P2N = 1617,
    FILE_SPRITES_HAVOK_BEAM_P2N = 1618,
    FILE_SPRITES_MAG_BEAM_P2N = 1619,
    FILE_SPRITES_MYSTIQU_BEAM_P2N = 1620,
    FILE_SPRITES_PARTICLES_WAD = 1621,
    FILE_SPRITES_SENTINA_BEAM_P2N = 1622,    // new in this release
    FILE_SPRITES_SENTINB_BEAM_P2N = 1623,
    FILE_SPRITES_STORM_BEAM_P2N = 1624
};
enum MASTER_ENUM {
    UNASSIGNED_HANDLE = 0,
    START_BACKGROUND_MODEL = 1,
    RESTART_BACKGROUND_MODEL = 65536,
    MANHATTAN_MODEL = 65537,
    SAVAGE_MODEL = 65538,
    XMANSION_MODEL = 65539,
    DANGER_MODEL = 65540,
    SPACE_MODEL = 65541,
    MORLOCK_MODEL = 65542,
    CITADEL_MODEL = 65543,
    EGYPT_MODEL = 65544,
    BAR_MODEL = 65545,
    FRONTEND_MODEL = 65546,
    FAKEEND_BACKGROUND_MODEL = 65547,
    END_BACKGROUND_MODEL = 11,
    NUM_BACKGROUND_MODEL = 10,
    REEND_BACKGROUND_MODEL = 11,
    START_CHARACTER_MODEL = 12,
    RESTART_CHARACTER_MODEL = 131083,
    CYCLOPS_MODEL = 131084,
    WOLVERINE_MODEL = 131085,
    GAMBIT_MODEL = 131086,
    STORM_MODEL = 131087,
    BEAST_MODEL = 131088,
    PHOENIX_MODEL = 131089,
    TOAD_MODEL = 131090,
    MYSTIQU_MODEL = 131091,
    SABRETO_MODEL = 131092,
    MAGNETO_MODEL = 131093,
    NIGHTCR_MODEL = 131094,
    ROGUE_MODEL = 131095,
    FORGE_MODEL = 131096,
    JUGGERN_MODEL = 131097,
    PSYLOCK_MODEL = 131098,
    HAVOK_MODEL = 131099,
    LADYDEA_MODEL = 131100,
    BPSYLOC_MODEL = 131101,
    BISHOP_MODEL = 131102,
    DARKPHO_MODEL = 131103,
    SENTINA_MODEL = 131104,
    SENTINB_MODEL = 131105,
    BASTION_MODEL = 131106,
    BLOB_MODEL = 131107,
    PYRO_MODEL = 131108,
    START_BACKGROUND_MODELS = 131109,
    BACKGROUND1_MODEL = 131110,
    BACKGROUND2_MODEL = 131111,
    BACKGROUND3_MODEL = 131112,
    BACKGROUND4_MODEL = 131113,
    BACKGROUND5_MODEL = 131114,
    BACKGROUND6_MODEL = 131115,
    BACKGROUND7_MODEL = 131116,
    BACKGROUND8_MODEL = 131117,
    BACKGROUND9_MODEL = 131118,
    BACKGROUND10_MODEL = 131119,
    BACKGROUND11_MODEL = 131120,
    BACKGROUND12_MODEL = 131121,
    BACKGROUND13_MODEL = 131122,
    BACKGROUND14_MODEL = 131123,
    BACKGROUND15_MODEL = 131124,
    BACKGROUND_RAT_MODEL = 131125,
    FAKEEND_CHARACTER_MODEL = 131126,
    END_CHARACTER_MODEL = 54,
    NUM_CHARACTER_MODEL = 42,
    REEND_CHARACTER_MODEL = 54,
    START_EFFECT_MODEL = 55,
    RESTART_EFFECT_MODEL = 196662,
    FRONTEND_SHELL_OBJ01_MESH = 196663,
    FRONTEND_SHELL_OBJ02_MESH = 196664,
    SHELL_1UP = 196665,
    SHELL_2UP = 196666,
    SHELL_BDL = 196667,
    SHELL_BDR = 196668,
    SHELL_BLOP = 196669,
    SHELL_BROP = 196670,
    SHELL_LCOVER = 196671,
    SHELL_LINE14 = 196672,
    SHELL_LINE36 = 196673,
    SHELL_LINE37 = 196674,
    SHELL_LINE40 = 196675,
    SHELL_LINE81 = 196676,
    SHELL_LINE82 = 196677,
    SHELL_LINE83 = 196678,
    SHELL_LOV = 196679,
    SHELL_MCD2 = 196680,
    SHELL_MEMORYCARD01 = 196681,
    SHELL_MUSICSELECT = 196682,
    SHELL_PLTL = 196683,
    SHELL_PLTR = 196684,
    SHELL_RCOVER = 196685,
    SHELL_ROV = 196686,
    SHELL_SCREENADJUSTSELECT01 = 196687,
    SHELL_SELECT = 196688,
    SHELL_SIDEP = 196689,
    SHELL_SLCTFL = 196690,
    SHELL_SLCTFR = 196691,
    SHELL_SLCTOV1 = 196692,
    SHELL_SLRP = 196693,
    SHELL_SLV = 196694,
    SHELL_TLOP = 196695,
    SHELL_TROP = 196696,
    SHELL_XCIRCLE = 196697,
    SHELL_TRIPIECE = 196698,
    SHELL_VERTLIGHT = 196699,
    SHELL_TOP_E_BAR = 196700,
    SHELL_ANIM_GRAPH = 196701,
    SHELL_TL_02_MESH = 196702,
    SHELL_TL_01_MESH = 196703,
    SHELL_BR_MESH = 196704,
    SHELL_ANIM_PRG_OL = 196705,
    SHELL_ANIM_CIRC_OL = 196706,
    SHELL_ANIM_CERB_OL = 196707,
    SHELL_ANIM_EQU_OL = 196708,
    SHELL_ANIM_SQU_OL = 196709,
    SHELL_X_LOGO_OL = 196710,
    SHELL_MENU_BAR = 196711,
    SHELL_S_X_LOGO_OL = 196712,
    SHELL_RULER_OL = 196713,
    SHELL_BIN_OL_1 = 196714,
    SHELL_X_DIAM = 196715,
    SHELL_DIA_OL = 196716,
    SHELL_MENU_OL = 196717,
    SHELL_BOT_OL = 196718,
    SHELL_MAIN_MENU_1 = 196719,
    SHELL_RECT_OL_2 = 196720,
    SHELL_MAIN_MENU_2 = 196721,
    SHELL_BIN_OL_2 = 196722,
    SHELL_BOT_L_OL = 196723,
    SHELL_VER_LIT_OL = 196724,
    EXPLOSION_MESH = 196725,
    GAMBITDOME_MESH = 196726,
    FLASH_MESH = 196727,
    CLAW_MESH = 196728,
    CARD_MESH = 196729,
    LIGHTNINGBALL_MESH = 196730,
    WHATEVER_MESH = 196731,
    BIGLASER_MESH = 196732,
    SMALLLAER_MESH = 196733,
    FIRST_PRES_MESH = 196734,
    FIRST_GENERAL_PRES_MESH = 196734,
    READY01_PRES_MESH = 196734,
    READY02_PRES_MESH = 196735,
    BEGIN01_PRES_MESH = 196736,
    BEGIN02_PRES_MESH = 196737,
    KO01_PRES_MESH = 196738,
    KO02_PRES_MESH = 196739,
    WINS01_PRES_MESH = 196740,
    WINS02_PRES_MESH = 196741,
    LOSE01_PRES_MESH = 196742,
    LOSE02_PRES_MESH = 196743,
    DRAW01_PRES_MESH = 196744,
    DRAW02_PRES_MESH = 196745,
    PERFEC01_PRES_MESH = 196746,
    PERFEC02_PRES_MESH = 196747,
    GAMEOV01_PRES_MESH = 196748,
    GAMEOV02_PRES_MESH = 196749,
    TIMEOV01_PRES_MESH = 196750,
    TIMEOV02_PRES_MESH = 196751,
    LAST_GENERAL_PRES_MESH = 196752,
    FIRST_CHARACTER_PRES_MESH = 196752,
    CYCLOP01_PRES_MESH = 196752,
    CYCLOP02_PRES_MESH = 196753,
    WOLVER01_PRES_MESH = 196754,
    WOLVER02_PRES_MESH = 196755,
    GAMBIT01_PRES_MESH = 196756,
    GAMBIT02_PRES_MESH = 196757,
    STORM01_PRES_MESH = 196758,
    STORM02_PRES_MESH = 196759,
    BEAST01_PRES_MESH = 196760,
    BEAST02_PRES_MESH = 196761,
    PHOENI01_PRES_MESH = 196762,
    PHOENI02_PRES_MESH = 196763,
    TOAD01_PRES_MESH = 196764,
    TOAD02_PRES_MESH = 196765,
    MYSTIQ01_PRES_MESH = 196766,
    MYSTIQ02_PRES_MESH = 196767,
    SABRET01_PRES_MESH = 196768,
    SABRET02_PRES_MESH = 196769,
    MAGNET01_PRES_MESH = 196770,
    MAGNET02_PRES_MESH = 196771,
    NIGHTC01_PRES_MESH = 196772,
    NIGHTC02_PRES_MESH = 196773,
    ROGUE01_PRES_MESH = 196774,
    ROGUE02_PRES_MESH = 196775,
    FORGE01_PRES_MESH = 196776,
    FORGE02_PRES_MESH = 196777,
    JUGGER01_PRES_MESH = 196778,
    JUGGER02_PRES_MESH = 196779,
    PSYLOC01_PRES_MESH = 196780,
    PSYLOC02_PRES_MESH = 196781,
    HAVOK01_PRES_MESH = 196782,
    HAVOK02_PRES_MESH = 196783,
    LADYDE01_PRES_MESH = 196784,
    LADYDE02_PRES_MESH = 196785,
    BPSYLO01_PRES_MESH = 196786,
    BPSYLO02_PRES_MESH = 196787,
    BISHOP01_PRES_MESH = 196788,
    BISHOP02_PRES_MESH = 196789,
    DARKPH01_PRES_MESH = 196790,
    DARKPH02_PRES_MESH = 196791,
    SENTIA01_PRES_MESH = 196792,
    SENTIA02_PRES_MESH = 196793,
    SENTIB01_PRES_MESH = 196794,
    SENTIB02_PRES_MESH = 196795,
    BASTIO01_PRES_MESH = 196796,
    BASTIO02_PRES_MESH = 196797,
    BLOB01_PRES_MESH = 196798,
    BLOB02_PRES_MESH = 196799,
    PYRO01_PRES_MESH = 196800,
    PYRO02_PRES_MESH = 196801,
    LAST_CHARACTER_PRES_MESH = 196802,
    FIRST_MISC_PRES_MESH = 196802,
    CONTINUEOBJ1_PRES_MESH = 196802,
    CONTINUEOBJ2_PRES_MESH = 196803,
    CONTINUEOBJ3_PRES_MESH = 196804,
    CONTINUEOBJ4_PRES_MESH = 196805,
    CONTINUEOBJ5_PRES_MESH = 196806,
    CONTINUEOBJ6_PRES_MESH = 196807,
    CONTINUEOBJ7_PRES_MESH = 196808,
    CONTINUEOBJ8_PRES_MESH = 196809,
    CONTINUEOBJ9_PRES_MESH = 196810,
    CONTROLBOX01_PRES_MESH = 196811,
    CONTROLBOX02_PRES_MESH = 196812,
    LAST_MISC_PRES_MESH = 196813,
    LAST_PRES_MESH = 196813,
    PHYSICS_SPHERE_MESH = 196814,
    PLAYER_ONE_FX_MESH = 196815,
    PLAYER_TWO_FX_MESH = 196825,
    LAST_FX_MESH = 196835,
    FAKEEND_EFFECT_MODEL = 196836,
    END_EFFECT_MODEL = 228,
    NUM_EFFECT_MODEL = 173,
    REEND_EFFECT_MODEL = 228,
    START_SPRITE_MODEL = 229,
    RESTART_SPRITE_MODEL = 262372,
    TEST_SPRITE = 262373,
    RED_BAR_SPRITE = 262374,
    BLUE_BAR_SPRITE = 262375,
    ORANGE_BAR_SPRITE = 262376,
    FRAME_SPRITE = 262377,
    TIMER_SPRITE = 262378,
    WIN_SPRITE = 262379,
    WIN_EMPTY_SPRITE = 262380,
    S_ICON_SPRITE = 262381,
    ARROW_ICON_SPRITE = 262382,
    SS_ICON_SPRITE = 262383,
    NUM_1_SPRITE = 262384,
    NUM_2_SPRITE = 262385,
    NUM_3_SPRITE = 262386,
    SUPER_FRAME_1_SPRITE = 262387,
    SUPER_FRAME_2_SPRITE = 262388,
    SUPER_FRAME_3_SPRITE = 262389,
    SUPER_BAR_1_SPRITE = 262390,
    SUPER_BAR_2_SPRITE = 262391,
    SUPER_BAR_3_SPRITE = 262392,
    SMI_LR_ARROW_SPRITE = 262393,
    SMI_UD_ARROW_SPRITE = 262394,
    PANEL_BACKGROUND_SPRITE = 262395,
    ENERGY_BAR_SPRITE = 262396,
    REPLENISH_BAR_SPRITE = 262397,
    ROUND_SPRITE = 262398,
    ROUND_WON_SPRITE = 262399,
    COUNTER_FULL_SPRITE = 262400,
    COUNTER_EMPTY_SPRITE = 262401,
    SUPER_BACKGROUND_SPRITE = 262402,
    SUPER_1_OFF_SPRITE = 262403,
    SUPER_2_OFF_SPRITE = 262404,
    SUPER_3_OFF_SPRITE = 262405,
    SUPER_1_ON_SPRITE = 262406,
    SUPER_2_ON_SPRITE = 262407,
    SUPER_3_ON_SPRITE = 262408,
    SUPER_4_SPRITE = 262409,
    CAP_SPRITE = 262410,
    DARK_X_SPRITE = 262411,
    LIGHT_X_SPRITE = 262412,
    TIMER_BACKGROUND_SPRITE = 262413,
    BLACK_SPRITE = 262414,
    WHITE_SPRITE = 262415,
    CHAR1_SPRITE = 262416,
    CHAR2_SPRITE = 262417,
    SOUND_BAR_SPRITE = 262418,
    MUSIC_BAR_SPRITE = 262419,
    SOUND_VOL_SPRITE = 262420,
    MUSIC_VOL_SPRITE = 262421,
    LOADING_SPRITE = 262422,
    MENU_SPRITE = 262423,    // our name; new in this release
    ARENA_SPRITE = 262424,
    NFront_Piece11_MODEL = 262425,
    NFront_Piece12_MODEL = 262426,
    NFront_Piece13_MODEL = 262427,
    NFront_Piece14_MODEL = 262428,
    NFront_Piece15_MODEL = 262429,
    NFront_Piece21_MODEL = 262430,
    NFront_Piece22_MODEL = 262431,
    NFront_Piece23_MODEL = 262432,
    FAKEEND_SPRITE_MODEL = 262433,
    END_SPRITE_MODEL = 288,
    NUM_SPRITE_MODEL = 59,
    REEND_SPRITE_MODEL = 288,
    START_SPRITE25_MODEL = 289,
    RESTART_SPRITE25_MODEL = 327969,
    TEST_25SPRITE = 327970,
    FAKEEND_SPRITE25_MODEL = 327971,
    END_SPRITE25_MODEL = 290,
    NUM_SPRITE25_MODEL = 1,
    REEND_SPRITE25_MODEL = 290,
    TOTAL_MODELS_IN_GAME = 291
};
enum MECameraType {
    CAMERA_TARGET = 0,
    CAMERA_FREE = 1
};
enum MEDIA_TYPE {
    Media_CD = 0,
    Media_DVD = 1
};
enum MELightType {
    LIGHT_OMNI = 1,
    LIGHT_TSPOT = 2,
    LIGHT_DIR = 4,
    LIGHT_FSPOT = 8,
    LIGHT_SHADOW_OFF = 16,
    LIGHT_SHADOW_MAP = 32,
    LIGHT_SHADOW_RAY = 64,
    LIGHT_SHAPE_RECT = 256,
    LIGHT_SHAPE_CIRCLE = 512,
    LIGHT_POINT = 1024
};
enum MEM_BLOCKS {
    LOW_MEM = 0,
    HIGH_MEM = 1,
    IOP_MEM = 2,
    SPU1_MEM = 3,
    SPU2_MEM = 4,
    SPU3_MEM = 5,
    VRAM1_MEM = 6,
    VRAM2_MEM = 7,
    VRAM3_MEM = 8,
    VRAM4_MEM = 9,
    VRAM5_MEM = 10,
    VRAM6_MEM = 11,
    VRAM7_MEM = 12,
    VRAM8_MEM = 13,
    VRAM9_MEM = 14,
    VRAM10_MEM = 15,
    USER1_MEM = 16,
    USER2_MEM = 17,
    USER3_MEM = 18,
    NUM_MEM_BLOCKS = 19,
    PROTECTED_LOW_MEM = 19,
    MAX_MEM_BLOCKS = 32
};
enum MOVE_ENUM {
    NULL_MOVE = -1,
    IDLE_MOVE = 0,
    WALK_MOVE = 1,
    RUN_MOVE = 2,
    EVADE_MOVE = 3,
    JUMP_MOVE = 4,
    CROUCH_MOVE = 5,
    ATTACK_MOVE = 6,
    GET_UP_MOVE = 7,
    THROW_MOVE = 8,
    FALL_MOVE = 9,
    LAND_MOVE = 10,
    LIE_MOVE = 11,
    RECOIL_MOVE = 12,
    HIT_HIGHF_MOVE = 13,
    HIT_HIGHB_MOVE = 14,
    HIT_HIGHL_MOVE = 15,
    HIT_HIGHR_MOVE = 16,
    HIT_MIDF_MOVE = 17,
    HIT_MIDB_MOVE = 18,
    HIT_MIDL_MOVE = 19,
    HIT_MIDR_MOVE = 20,
    HIT_LOWF_MOVE = 21,
    HIT_LOWB_MOVE = 22,
    HIT_LOWL_MOVE = 23,
    HIT_LOWR_MOVE = 24,
    HIT_HIGH_HARDF_MOVE = 25,
    HIT_HIGH_HARDB_MOVE = 26,
    HIT_HIGH_HARDL_MOVE = 27,
    HIT_HIGH_HARDR_MOVE = 28,
    HIT_MID_HARDF_MOVE = 29,
    HIT_MID_HARDB_MOVE = 30,
    HIT_MID_HARDL_MOVE = 31,
    HIT_MID_HARDR_MOVE = 32,
    HIT_CROUCHF_MOVE = 33,
    HIT_CROUCHB_MOVE = 34,
    HIT_CROUCHL_MOVE = 35,
    HIT_CROUCHR_MOVE = 36,
    HIT_CROUCH_HARDF_MOVE = 37,
    HIT_CROUCH_HARDB_MOVE = 38,
    HIT_CROUCH_HARDL_MOVE = 39,
    HIT_CROUCH_HARDR_MOVE = 40,
    HIT_CROUCH_LOWF_MOVE = 41,
    HIT_CROUCH_LOWB_MOVE = 42,
    HIT_CROUCH_LOWL_MOVE = 43,
    HIT_CROUCH_LOWR_MOVE = 44,
    BLOCK_MOVE = 45,
    BLOCK_PRE_HIGH_MOVE = 46,
    BLOCK_PRE_LOW_MOVE = 47,
    BLOCK_STAND_MIDF_MOVE = 48,
    BLOCK_STAND_HIGHF_MOVE = 49,
    BLOCK_CROUCH_LOWF_MOVE = 50,
    BLOCK_CROUCH_MIDF_MOVE = 51,
    BLOCK_JUMPF_MOVE = 52,
    BLOCK_STAND_MIDB_MOVE = 53,
    BLOCK_STAND_HIGHB_MOVE = 54,
    BLOCK_CROUCH_LOWB_MOVE = 55,
    BLOCK_CROUCH_MIDB_MOVE = 56,
    BLOCK_JUMPB_MOVE = 57,
    BLOCK_STAND_MIDL_MOVE = 58,
    BLOCK_STAND_HIGHL_MOVE = 59,
    BLOCK_CROUCH_LOWL_MOVE = 60,
    BLOCK_CROUCH_MIDL_MOVE = 61,
    BLOCK_JUMPL_MOVE = 62,
    BLOCK_STAND_MIDR_MOVE = 63,
    BLOCK_STAND_HIGHR_MOVE = 64,
    BLOCK_CROUCH_LOWR_MOVE = 65,
    BLOCK_CROUCH_MIDR_MOVE = 66,
    BLOCK_JUMPR_MOVE = 67,
    DIZY_MOVE = 68,
    COUNTER_MOVE = 69,
    KILLMODE_MOVE = 70,
    TAUNT_MOVE = 71,
    START_JUMP_MOVE = 72,
    THROW_MISS_MOVE = 73,
    AIR_THROW_MISS_MOVE = 74,
    BLOCK_LOW_MOVE = 75,
    SWITCH_STANCE_MOVE = 76,
    KILL_MASK_MOVE = 77,
    SWAP_MOVE = 78,
    DROP_MOVE = 79,
    END_JUMP_MOVE = 80,
    START_JUMPF_MOVE = 81,
    JUMPF_MOVE = 82,
    END_JUMPF_MOVE = 83,
    START_JUMPB_MOVE = 84,
    JUMPB_MOVE = 85,
    END_JUMPB_MOVE = 86,
    INTRO_MOVE = 87,
    FLY_MOVE = 88,
    FLY_F_MOVE = 89,
    FLY_B_MOVE = 90,
    SMI_MOVE = 91,
    TECH_ROLLF_MOVE = 92,
    TECH_ROLLB_MOVE = 93,
    VICTORY_MOVE = 94,
    RISING_ATTACK_TRIANGLE = 95,
    RISING_ATTACK_CIRCLE = 96,
    RISING_ATTACK_CROSS = 97,
    RISING_ATTACK_SQUARE = 98,
    COUNTER1A_MOVE = 99,
    COUNTER1B_MOVE = 100,
    COUNTER1C_MOVE = 101,
    COUNTER2_MOVE = 102,
    COUNTER3_MOVE = 103,
    BODGE_MOVE = 104,
    NUM_MOVES = 105
};
enum MeshCollisionType {
    MCT_BOX = 0,
    MCT_SPHERE = 1,
    MCT_HULL = 2,
    MCT_CONCAVE_MESH = 3,
    MCT_CONCAVE_PROXY = 4
};
enum PlatformType {
    PLATFORM_PSX1 = 0,
    PLATFORM_PSX2 = 1,
    PLATFORM_PC = 2,
    PLATFORM_MAX = 3
};
enum RENDER_TYPE {
    RENDER_NONE = 0,
    RENDER_PRELIT_STRIP = 1,
    RENDER_SKIN1 = 2,
    RENDER_SKIN2 = 3,
    RENDER_SKIN3 = 4,
    RENDER_SKIN4 = 5,
    RENDER_CEL_SKIN1 = 6,
    RENDER_CEL_SKIN2 = 7,
    RENDER_CEL_SKIN3 = 8,
    RENDER_CEL_SKIN4 = 9,
    RENDER_PRELIT = 10,
    RENDER_CEL_MESH = 11,
    RENDER_CEL_PRELIT_MESH = 12,
    RENDER_CEL_PRELIT_STRIP = 13,
    RENDER_CEL_STRIP = 14,
    RENDER_LIGHT_VOLUME = 15,
    MAX_RENDER_TYPES = 16
};
enum SOUND_ENUM {
    NO_SOUND = -1,
    GENERAL_START_SOUND = 0,
    GENERAL_CURSOR_SOUND = 0,
    GENERAL_GEN_BF01_SOUND = 1,
    GENERAL_GEN_BF02_SOUND = 2,
    GENERAL_GEN_BF03_SOUND = 3,
    GENERAL_GEN_BL00_SOUND = 4,
    GENERAL_GEN_FT01_SOUND = 5,
    GENERAL_GEN_FT02_SOUND = 6,
    GENERAL_GEN_FT10_SOUND = 7,
    GENERAL_GEN_FT11_SOUND = 8,
    GENERAL_GEN_GRB1_SOUND = 9,
    GENERAL_GEN_HI01_SOUND = 10,
    GENERAL_GEN_HI02_SOUND = 11,
    GENERAL_GEN_HI03_SOUND = 12,
    GENERAL_GEN_SL01_SOUND = 13,
    GENERAL_GEN_SL02_SOUND = 14,
    GENERAL_GEN_SL03_SOUND = 15,
    GENERAL_GEN_SL11_SOUND = 16,
    GENERAL_GEN_SL12_SOUND = 17,
    GENERAL_GEN_SP02_SOUND = 18,
    GENERAL_GEN_SP03_SOUND = 19,
    GENERAL_GEN_SP04_SOUND = 20,
    GENERAL_GEN_SPM1_SOUND = 21,    // new in this release
    GENERAL_GEN_TU01_SOUND = 22,
    GENERAL_GEN_TU02_SOUND = 23,
    GENERAL_GEN_TU03_SOUND = 24,
    GENERAL_GEN_WS01_SOUND = 25,
    GENERAL_GEN_WS02_SOUND = 26,
    GENERAL_GEN_WS03_SOUND = 27,
    GENERAL_END_SOUND = 28,
    CYCLOPS_START_SOUND = 28,
    CYCLOPS_CYC_AT01_SOUND = 28,
    CYCLOPS_CYC_AT02_SOUND = 29,
    CYCLOPS_CYC_AT03_SOUND = 30,
    CYCLOPS_CYC_AT04_SOUND = 31,
    CYCLOPS_CYC_CH50_SOUND = 32,
    CYCLOPS_CYC_CLN1_SOUND = 33,
    CYCLOPS_CYC_ET50_SOUND = 34,
    CYCLOPS_CYC_FK80_SOUND = 35,
    CYCLOPS_CYC_HB50_SOUND = 36,
    CYCLOPS_CYC_IN03_SOUND = 37,
    CYCLOPS_CYC_IN05_SOUND = 38,
    CYCLOPS_CYC_LP03_SOUND = 39,
    CYCLOPS_CYC_OU01_SOUND = 40,
    CYCLOPS_CYC_OU02_SOUND = 41,
    CYCLOPS_CYC_PN50_SOUND = 42,
    CYCLOPS_CYC_PN52_SOUND = 43,
    CYCLOPS_CYC_TA01_SOUND = 44,
    CYCLOPS_CYC_TA02_SOUND = 45,
    CYCLOPS_CYC_TA03_SOUND = 46,
    CYCLOPS_CYC_TA04_SOUND = 47,
    CYCLOPS_CYC_TA05_SOUND = 48,
    CYCLOPS_CYC_TNT4_SOUND = 49,
    CYCLOPS_CYC_XX10_SOUND = 50,
    CYCLOPS_CYC_XX11_SOUND = 51,
    CYCLOPS_END_SOUND = 52,
    WOLVERI_START_SOUND = 52,
    WOLVERI_WOL_AT01_SOUND = 52,
    WOLVERI_WOL_AT02_SOUND = 53,
    WOLVERI_WOL_AT03_SOUND = 54,
    WOLVERI_WOL_CL01_SOUND = 55,
    WOLVERI_WOL_EN01_SOUND = 56,
    WOLVERI_WOL_HE01_SOUND = 57,
    WOLVERI_WOL_HI01_SOUND = 58,
    WOLVERI_WOL_HI02_SOUND = 59,
    WOLVERI_WOL_HI03_SOUND = 60,
    WOLVERI_WOL_LA01_SOUND = 61,
    WOLVERI_WOL_LF00_SOUND = 62,
    WOLVERI_WOL_SB01_SOUND = 63,
    WOLVERI_WOL_TA01_SOUND = 64,
    WOLVERI_WOL_TA02_SOUND = 65,
    WOLVERI_WOL_TA03_SOUND = 66,
    WOLVERI_WOL_TA04_SOUND = 67,
    WOLVERI_WOL_TA05_SOUND = 68,
    WOLVERI_WOL_TA06_SOUND = 69,
    WOLVERI_WOL_TA07_SOUND = 70,
    WOLVERI_WOL_TNT1_SOUND = 71,
    WOLVERI_END_SOUND = 72,
    GAMBIT_START_SOUND = 72,
    GAMBIT_GAM_AT01_SOUND = 72,
    GAMBIT_GAM_AT02_SOUND = 73,
    GAMBIT_GAM_CE01_SOUND = 74,    // new in this release
    GAMBIT_GAM_EG01_SOUND = 75,
    GAMBIT_GAM_EG02_SOUND = 76,
    GAMBIT_GAM_EG03_SOUND = 77,
    GAMBIT_GAM_SC01_SOUND = 78,
    GAMBIT_GAM_SH01_SOUND = 79,
    GAMBIT_GAM_SP01_SOUND = 80,    // new in this release
    GAMBIT_GAM_ST01_SOUND = 81,
    GAMBIT_GAM_TA01_SOUND = 82,
    GAMBIT_GAM_TA02_SOUND = 83,
    GAMBIT_GAM_TA03_SOUND = 84,
    GAMBIT_GAM_TA04_SOUND = 85,
    GAMBIT_GAM_TA05_SOUND = 86,
    GAMBIT_GAM_TNT1_SOUND = 87,    // new in this release
    GAMBIT_GAM_TNT2_SOUND = 88,    // new in this release
    GAMBIT_GAM_TNT3_SOUND = 89,    // new in this release
    GAMBIT_END_SOUND = 90,
    STORM_START_SOUND = 90,
    STORM_STO_AT01_SOUND = 90,
    STORM_STO_AT02_SOUND = 91,
    STORM_STO_AT03_SOUND = 92,
    STORM_STO_AT04_SOUND = 93,
    STORM_STO_CP01_SOUND = 94,
    STORM_STO_EB01_SOUND = 95,
    STORM_STO_EB02_SOUND = 96,
    STORM_STO_EL01_SOUND = 97,
    STORM_STO_EL02_SOUND = 98,
    STORM_STO_EL03_SOUND = 99,
    STORM_STO_LT01_SOUND = 100,
    STORM_STO_LT02_SOUND = 101,
    STORM_STO_LT03_SOUND = 102,
    STORM_STO_TA02_SOUND = 103,
    STORM_STO_TA03_SOUND = 104,
    STORM_STO_TA04_SOUND = 105,
    STORM_STO_TA05_SOUND = 106,
    STORM_STO_TNT1_SOUND = 107,    // new in this release
    STORM_STO_TNT2_SOUND = 108,    // new in this release
    STORM_STO_WD01_SOUND = 109,
    STORM_STO_WD02_SOUND = 110,
    STORM_STO_WD03_SOUND = 111,
    STORM_END_SOUND = 112,
    BEAST_START_SOUND = 112,
    BEAST_BEA_AT01_SOUND = 112,
    BEAST_BEA_AT02_SOUND = 113,
    BEAST_BEA_AT03_SOUND = 114,
    BEAST_BEA_AT04_SOUND = 115,
    BEAST_BEA_AT05_SOUND = 116,
    BEAST_BEA_AT06_SOUND = 117,
    BEAST_BEA_FT10_SOUND = 118,
    BEAST_BEA_FT11_SOUND = 119,
    BEAST_BEA_FT12_SOUND = 120,
    BEAST_BEA_FT13_SOUND = 121,
    BEAST_BEA_TA01_SOUND = 122,
    BEAST_BEA_TA02_SOUND = 123,
    BEAST_BEA_TA03_SOUND = 124,
    BEAST_BEA_TA04_SOUND = 125,
    BEAST_BEA_TNT1_SOUND = 126,
    BEAST_BEA_TNT2_SOUND = 127,
    BEAST_BEA_WINS_SOUND = 128,
    BEAST_END_SOUND = 129,
    PHOENIX_START_SOUND = 129,
    PHOENIX_PHO_AT01_SOUND = 129,
    PHOENIX_PHO_AT02_SOUND = 130,
    PHOENIX_PHO_AT03_SOUND = 131,
    PHOENIX_PHO_AT50_SOUND = 132,
    PHOENIX_PHO_AT51_SOUND = 133,
    PHOENIX_PHO_AT52_SOUND = 134,
    PHOENIX_PHO_BD10_SOUND = 135,
    PHOENIX_PHO_BL10_SOUND = 136,
    PHOENIX_PHO_EN10_SOUND = 137,
    PHOENIX_PHO_FR10_SOUND = 138,
    PHOENIX_PHO_FR11_SOUND = 139,
    PHOENIX_PHO_FR12_SOUND = 140,
    PHOENIX_PHO_FR50_SOUND = 141,
    PHOENIX_PHO_LH50_SOUND = 142,
    PHOENIX_PHO_PN50_SOUND = 143,
    PHOENIX_PHO_PN51_SOUND = 144,
    PHOENIX_PHO_PN52_SOUND = 145,
    PHOENIX_PHO_PN53_SOUND = 146,
    PHOENIX_PHO_TA01_SOUND = 147,
    PHOENIX_PHO_TA02_SOUND = 148,
    PHOENIX_PHO_TA03_SOUND = 149,
    PHOENIX_PHO_TA04_SOUND = 150,
    PHOENIX_PHO_TNT1_SOUND = 151,
    PHOENIX_PHO_WINS_SOUND = 152,
    PHOENIX_END_SOUND = 153,
    TOAD_START_SOUND = 153,
    TOAD_TOD_AT01_SOUND = 153,
    TOAD_TOD_AT50_SOUND = 154,
    TOAD_TOD_AT51_SOUND = 155,
    TOAD_TOD_AT52_SOUND = 156,
    TOAD_TOD_CM10_SOUND = 157,
    TOAD_TOD_EG01_SOUND = 158,
    TOAD_TOD_FK50_SOUND = 159,
    TOAD_TOD_GB01_SOUND = 160,    // new in this release
    TOAD_TOD_HP01_SOUND = 161,
    TOAD_TOD_LA01_SOUND = 162,
    TOAD_TOD_LA03_SOUND = 163,
    TOAD_TOD_LA04_SOUND = 164,
    TOAD_TOD_LA05_SOUND = 165,
    TOAD_TOD_MI51_SOUND = 166,
    TOAD_TOD_MI52_SOUND = 167,
    TOAD_TOD_MI54_SOUND = 168,
    TOAD_TOD_PN50_SOUND = 169,
    TOAD_TOD_PN51_SOUND = 170,
    TOAD_TOD_PN52_SOUND = 171,
    TOAD_TOD_SP01_SOUND = 172,
    TOAD_TOD_SP10_SOUND = 173,
    TOAD_TOD_TA01_SOUND = 174,
    TOAD_TOD_TA02_SOUND = 175,
    TOAD_TOD_TA03_SOUND = 176,
    TOAD_TOD_TG01_SOUND = 177,
    TOAD_TOD_TG02_SOUND = 178,
    TOAD_TOD_TNT1_SOUND = 179,
    TOAD_TOD_TNT2_SOUND = 180,
    TOAD_TOD_TNT4_SOUND = 181,
    TOAD_TOD_TW10_SOUND = 182,
    TOAD_TOD_TW11_SOUND = 183,
    TOAD_TOD_WP01_SOUND = 184,
    TOAD_END_SOUND = 185,
    MYSTIQU_START_SOUND = 185,
    MYSTIQU_MYS_AT01_SOUND = 185,
    MYSTIQU_MYS_AT02_SOUND = 186,
    MYSTIQU_MYS_BR01_SOUND = 187,
    MYSTIQU_MYS_BR02_SOUND = 188,
    MYSTIQU_MYS_CH01_SOUND = 189,
    MYSTIQU_MYS_GB01_SOUND = 190,    // new in this release
    MYSTIQU_MYS_LA01_SOUND = 191,
    MYSTIQU_MYS_LA02_SOUND = 192,
    MYSTIQU_MYS_SH01_SOUND = 193,
    MYSTIQU_MYS_SH02_SOUND = 194,
    MYSTIQU_MYS_TA01_SOUND = 195,
    MYSTIQU_MYS_TA02_SOUND = 196,
    MYSTIQU_MYS_TA03_SOUND = 197,
    MYSTIQU_MYS_TA05_SOUND = 198,
    MYSTIQU_MYS_TNT1_SOUND = 199,    // new in this release
    MYSTIQU_MYS_TNT2_SOUND = 200,    // new in this release
    MYSTIQU_MYS_TNT3_SOUND = 201,    // new in this release
    MYSTIQU_END_SOUND = 202,
    SABRETO_START_SOUND = 202,
    SABRETO_SAB_AT01_SOUND = 202,
    SABRETO_SAB_AT02_SOUND = 203,
    SABRETO_SAB_AT03_SOUND = 204,
    SABRETO_SAB_AT04_SOUND = 205,
    SABRETO_SAB_AT05_SOUND = 206,
    SABRETO_SAB_BR01_SOUND = 207,
    SABRETO_SAB_GR01_SOUND = 208,
    SABRETO_SAB_GR02_SOUND = 209,
    SABRETO_SAB_GR03_SOUND = 210,
    SABRETO_SAB_HE01_SOUND = 211,
    SABRETO_SAB_LA01_SOUND = 212,
    SABRETO_SAB_LA02_SOUND = 213,
    SABRETO_SAB_RA01_SOUND = 214,
    SABRETO_SAB_RH01_SOUND = 215,
    SABRETO_SAB_RH02_SOUND = 216,
    SABRETO_SAB_ST01_SOUND = 217,
    SABRETO_SAB_ST02_SOUND = 218,
    SABRETO_SAB_ST03_SOUND = 219,
    SABRETO_SAB_TA01_SOUND = 220,
    SABRETO_SAB_TA02_SOUND = 221,
    SABRETO_SAB_TA03_SOUND = 222,
    SABRETO_SAB_TA04_SOUND = 223,
    SABRETO_SAB_TA05_SOUND = 224,
    SABRETO_SAB_TNT1_SOUND = 225,    // new in this release
    SABRETO_SAB_TNT2_SOUND = 226,    // new in this release
    SABRETO_END_SOUND = 227,
    MAGNETO_START_SOUND = 227,
    MAGNETO_MAG_AM50_SOUND = 227,
    MAGNETO_MAG_AT01_SOUND = 228,
    MAGNETO_MAG_AT02_SOUND = 229,
    MAGNETO_MAG_AT03_SOUND = 230,
    MAGNETO_MAG_AT04_SOUND = 231,
    MAGNETO_MAG_AT05_SOUND = 232,
    MAGNETO_MAG_AT50_SOUND = 233,
    MAGNETO_MAG_AT51_SOUND = 234,
    MAGNETO_MAG_AT52_SOUND = 235,
    MAGNETO_MAG_AT53_SOUND = 236,
    MAGNETO_MAG_BL11_SOUND = 237,
    MAGNETO_MAG_BL12_SOUND = 238,
    MAGNETO_MAG_CR50_SOUND = 239,
    MAGNETO_MAG_EL50_SOUND = 240,
    MAGNETO_MAG_EW50_SOUND = 241,
    MAGNETO_MAG_LA01_SOUND = 242,
    MAGNETO_MAG_LA02_SOUND = 243,
    MAGNETO_MAG_LA03_SOUND = 244,
    MAGNETO_MAG_LA04_SOUND = 245,
    MAGNETO_MAG_LT50_SOUND = 246,
    MAGNETO_MAG_MG10_SOUND = 247,
    MAGNETO_MAG_MG11_SOUND = 248,
    MAGNETO_MAG_MG12_SOUND = 249,
    MAGNETO_MAG_ML50_SOUND = 250,
    MAGNETO_MAG_PC10_SOUND = 251,
    MAGNETO_MAG_PN50_SOUND = 252,
    MAGNETO_MAG_PN51_SOUND = 253,
    MAGNETO_MAG_TA01_SOUND = 254,
    MAGNETO_MAG_TA02_SOUND = 255,
    MAGNETO_MAG_TA03_SOUND = 256,
    MAGNETO_MAG_TA04_SOUND = 257,
    MAGNETO_MAG_TNT3_SOUND = 258,    // new in this release
    MAGNETO_END_SOUND = 259,
    NIGHTCR_START_SOUND = 259,
    NIGHTCR_NIG_BA01_SOUND = 259,
    NIGHTCR_NIG_BA02_SOUND = 260,
    NIGHTCR_NIG_DM01_SOUND = 261,
    NIGHTCR_NIG_DM02_SOUND = 262,
    NIGHTCR_NIG_DM03_SOUND = 263,
    NIGHTCR_NIG_DM04_SOUND = 264,
    NIGHTCR_NIG_DM05_SOUND = 265,
    NIGHTCR_NIG_GR01_SOUND = 266,
    NIGHTCR_NIG_GR02_SOUND = 267,
    NIGHTCR_NIG_GR03_SOUND = 268,
    NIGHTCR_NIG_LA01_SOUND = 269,
    NIGHTCR_NIG_SG01_SOUND = 270,
    NIGHTCR_NIG_SW01_SOUND = 271,
    NIGHTCR_NIG_SW02_SOUND = 272,
    NIGHTCR_NIG_SW03_SOUND = 273,
    NIGHTCR_NIG_SW04_SOUND = 274,
    NIGHTCR_NIG_TA01_SOUND = 275,
    NIGHTCR_NIG_TA03_SOUND = 276,
    NIGHTCR_NIG_TA04_SOUND = 277,
    NIGHTCR_NIG_TNT1_SOUND = 278,
    NIGHTCR_NIG_TNT2_SOUND = 279,
    NIGHTCR_NIG_TNT3_SOUND = 280,
    NIGHTCR_NIG_TNT4_SOUND = 281,
    NIGHTCR_END_SOUND = 282,
    ROGUE_START_SOUND = 282,
    ROGUE_ROG_AT01_SOUND = 282,
    ROGUE_ROG_AT02_SOUND = 283,
    ROGUE_ROG_AT03_SOUND = 284,
    ROGUE_ROG_CH01_SOUND = 285,
    ROGUE_ROG_DR01_SOUND = 286,
    ROGUE_ROG_DR02_SOUND = 287,
    ROGUE_ROG_FL01_SOUND = 288,
    ROGUE_ROG_FL02_SOUND = 289,
    ROGUE_ROG_FL03_SOUND = 290,
    ROGUE_ROG_FL05_SOUND = 291,
    ROGUE_ROG_GR01_SOUND = 292,
    ROGUE_ROG_GR02_SOUND = 293,
    ROGUE_ROG_GS01_SOUND = 294,
    ROGUE_ROG_TA01_SOUND = 295,
    ROGUE_ROG_TA02_SOUND = 296,
    ROGUE_ROG_TA03_SOUND = 297,
    ROGUE_ROG_TA04_SOUND = 298,
    ROGUE_ROG_TA05_SOUND = 299,
    ROGUE_ROG_TA06_SOUND = 300,
    ROGUE_ROG_TNT1_SOUND = 301,    // new in this release
    ROGUE_END_SOUND = 302,
    FORGE_START_SOUND = 302,
    FORGE_FOR_AT01_SOUND = 302,
    FORGE_FOR_AT02_SOUND = 303,
    FORGE_FOR_AT03_SOUND = 304,
    FORGE_FOR_BL01_SOUND = 305,
    FORGE_FOR_BL02_SOUND = 306,
    FORGE_FOR_BL03_SOUND = 307,
    FORGE_FOR_BL04_SOUND = 308,
    FORGE_FOR_BN01_SOUND = 309,
    FORGE_FOR_BN02_SOUND = 310,
    FORGE_FOR_BN03_SOUND = 311,
    FORGE_FOR_BY01_SOUND = 312,
    FORGE_FOR_BY02_SOUND = 313,
    FORGE_FOR_CH01_SOUND = 314,
    FORGE_FOR_CH02_SOUND = 315,
    FORGE_FOR_CH03_SOUND = 316,
    FORGE_FOR_CH04_SOUND = 317,
    FORGE_FOR_FR01_SOUND = 318,
    FORGE_FOR_FR02_SOUND = 319,
    FORGE_FOR_GN01_SOUND = 320,
    FORGE_FOR_GN02_SOUND = 321,
    FORGE_FOR_GN03_SOUND = 322,
    FORGE_FOR_GN04_SOUND = 323,
    FORGE_FOR_SP01_SOUND = 324,
    FORGE_FOR_SP02_SOUND = 325,
    FORGE_FOR_TA01_SOUND = 326,
    FORGE_FOR_TA02_SOUND = 327,
    FORGE_FOR_TA03_SOUND = 328,
    FORGE_FOR_TA04_SOUND = 329,
    FORGE_FOR_TA05_SOUND = 330,
    FORGE_FOR_VO01_SOUND = 331,
    FORGE_END_SOUND = 332,
    JUGGERN_START_SOUND = 332,
    JUGGERN_JUG_AT01_SOUND = 332,
    JUGGERN_JUG_AT03_SOUND = 333,
    JUGGERN_JUG_AT05_SOUND = 334,
    JUGGERN_JUG_ATK1_SOUND = 335,
    JUGGERN_JUG_ATK2_SOUND = 336,
    JUGGERN_JUG_FT01_SOUND = 337,
    JUGGERN_JUG_FT02_SOUND = 338,
    JUGGERN_JUG_HT02_SOUND = 339,
    JUGGERN_JUG_HT03_SOUND = 340,
    JUGGERN_JUG_LA01_SOUND = 341,
    JUGGERN_JUG_LA02_SOUND = 342,
    JUGGERN_JUG_RP01_SOUND = 343,
    JUGGERN_JUG_RP02_SOUND = 344,
    JUGGERN_JUG_TA01_SOUND = 345,
    JUGGERN_JUG_TA02_SOUND = 346,
    JUGGERN_JUG_TA03_SOUND = 347,
    JUGGERN_JUG_TA04_SOUND = 348,
    JUGGERN_JUG_TA05_SOUND = 349,
    JUGGERN_JUG_TA06_SOUND = 350,
    JUGGERN_END_SOUND = 351,
    PSYLOCK_START_SOUND = 351,
    PSYLOCK_PSY_AT01_SOUND = 351,
    PSYLOCK_PSY_AT02_SOUND = 352,
    PSYLOCK_PSY_AT03_SOUND = 353,
    PSYLOCK_PSY_AT04_SOUND = 354,
    PSYLOCK_PSY_AT05_SOUND = 355,
    PSYLOCK_PSY_ET01_SOUND = 356,
    PSYLOCK_PSY_KD01_SOUND = 357,
    PSYLOCK_PSY_KS01_SOUND = 358,
    PSYLOCK_PSY_KT01_SOUND = 359,
    PSYLOCK_PSY_KT02_SOUND = 360,
    PSYLOCK_PSY_KT03_SOUND = 361,
    PSYLOCK_PSY_PS01_SOUND = 362,
    PSYLOCK_PSY_TA01_SOUND = 363,
    PSYLOCK_PSY_TA02_SOUND = 364,
    PSYLOCK_PSY_TA03_SOUND = 365,
    PSYLOCK_PSY_TA04_SOUND = 366,
    PSYLOCK_PSY_TA05_SOUND = 367,
    PSYLOCK_PSY_TA06_SOUND = 368,
    PSYLOCK_PSY_TNT3_SOUND = 369,    // new in this release
    PSYLOCK_PSY_TNT4_SOUND = 370,    // new in this release
    PSYLOCK_PSY_WH01_SOUND = 371,
    PSYLOCK_END_SOUND = 372,
    HAVOK_START_SOUND = 372,
    HAVOK_HAV_AT01_SOUND = 372,
    HAVOK_HAV_AT02_SOUND = 373,
    HAVOK_HAV_AT03_SOUND = 374,
    HAVOK_HAV_CH01_SOUND = 375,
    HAVOK_HAV_CH02_SOUND = 376,
    HAVOK_HAV_CH03_SOUND = 377,
    HAVOK_HAV_EB01_SOUND = 378,
    HAVOK_HAV_FK80_SOUND = 379,
    HAVOK_HAV_LA01_SOUND = 380,
    HAVOK_HAV_LA02_SOUND = 381,
    HAVOK_HAV_PR01_SOUND = 382,
    HAVOK_HAV_PR02_SOUND = 383,
    HAVOK_HAV_PR03_SOUND = 384,
    HAVOK_HAV_PR04_SOUND = 385,
    HAVOK_HAV_TA01_SOUND = 386,
    HAVOK_HAV_TA02_SOUND = 387,
    HAVOK_HAV_TA03_SOUND = 388,
    HAVOK_HAV_TA04_SOUND = 389,
    HAVOK_HAV_TNT1_SOUND = 390,
    HAVOK_HAV_TNT2_SOUND = 391,
    HAVOK_HAV_TNT3_SOUND = 392,
    HAVOK_END_SOUND = 393,
    LADYDEA_START_SOUND = 393,
    LADYDEA_LAD_AS01_SOUND = 393,
    LADYDEA_LAD_IN01_SOUND = 394,
    LADYDEA_LAD_IN03_SOUND = 395,
    LADYDEA_LAD_IN04_SOUND = 396,
    LADYDEA_LAD_OU01_SOUND = 397,
    LADYDEA_LAD_PK01_SOUND = 398,
    LADYDEA_LAD_PK04_SOUND = 399,
    LADYDEA_LAD_PK06_SOUND = 400,
    LADYDEA_LAD_PK07_SOUND = 401,
    LADYDEA_LAD_SC01_SOUND = 402,
    LADYDEA_LAD_TA01_SOUND = 403,
    LADYDEA_LAD_TA02_SOUND = 404,
    LADYDEA_LAD_TA03_SOUND = 405,
    LADYDEA_LAD_TNT1_SOUND = 406,    // new in this release
    LADYDEA_LAD_WR01_SOUND = 407,
    LADYDEA_LAD_WR02_SOUND = 408,
    LADYDEA_LAD_WR04_SOUND = 409,
    LADYDEA_END_SOUND = 410,
    BPSYLOC_START_SOUND = 410,
    BPSYLOC_PSY_AT01_SOUND = 410,
    BPSYLOC_PSY_AT02_SOUND = 411,
    BPSYLOC_PSY_AT03_SOUND = 412,
    BPSYLOC_PSY_AT04_SOUND = 413,
    BPSYLOC_PSY_AT05_SOUND = 414,
    BPSYLOC_PSY_ET01_SOUND = 415,
    BPSYLOC_PSY_KD01_SOUND = 416,
    BPSYLOC_PSY_KS01_SOUND = 417,
    BPSYLOC_PSY_KT03_SOUND = 418,
    BPSYLOC_PSY_PS01_SOUND = 419,
    BPSYLOC_PSY_TA01_SOUND = 420,
    BPSYLOC_PSY_TA02_SOUND = 421,
    BPSYLOC_PSY_TA03_SOUND = 422,
    BPSYLOC_PSY_TA04_SOUND = 423,
    BPSYLOC_PSY_TA05_SOUND = 424,
    BPSYLOC_PSY_TA06_SOUND = 425,
    BPSYLOC_PSY_TNT1_SOUND = 426,    // new in this release
    BPSYLOC_PSY_TNT2_SOUND = 427,    // new in this release
    BPSYLOC_PSY_WH01_SOUND = 428,
    BPSYLOC_END_SOUND = 429,
    BISHOP_START_SOUND = 429,
    BISHOP_BIS_AB01_SOUND = 429,
    BISHOP_BIS_AT01_SOUND = 430,
    BISHOP_BIS_AT02_SOUND = 431,
    BISHOP_BIS_AT03_SOUND = 432,
    BISHOP_BIS_AT04_SOUND = 433,
    BISHOP_BIS_AT05_SOUND = 434,
    BISHOP_BIS_BE01_SOUND = 435,
    BISHOP_BIS_CH01_SOUND = 436,
    BISHOP_BIS_GH01_SOUND = 437,
    BISHOP_BIS_GN01_SOUND = 438,
    BISHOP_BIS_GN02_SOUND = 439,
    BISHOP_BIS_TNT1_SOUND = 440,    // new in this release
    BISHOP_BIS_TNT2_SOUND = 441,    // new in this release
    BISHOP_BIS_TNT3_SOUND = 442,    // new in this release
    BISHOP_BIS_TNT4_SOUND = 443,    // new in this release
    BISHOP_BIS_VO01_SOUND = 444,
    BISHOP_BIS_VO02_SOUND = 445,
    BISHOP_BIS_WH02_SOUND = 446,
    BISHOP_END_SOUND = 447,
    DARKPHO_START_SOUND = 447,
    DARKPHO_PHO_AT01_SOUND = 447,
    DARKPHO_PHO_AT02_SOUND = 448,
    DARKPHO_PHO_AT03_SOUND = 449,
    DARKPHO_PHO_AT50_SOUND = 450,
    DARKPHO_PHO_AT51_SOUND = 451,
    DARKPHO_PHO_AT52_SOUND = 452,
    DARKPHO_PHO_BD10_SOUND = 453,
    DARKPHO_PHO_BL10_SOUND = 454,
    DARKPHO_PHO_EN10_SOUND = 455,
    DARKPHO_PHO_FR10_SOUND = 456,
    DARKPHO_PHO_FR11_SOUND = 457,
    DARKPHO_PHO_FR12_SOUND = 458,
    DARKPHO_PHO_FR50_SOUND = 459,
    DARKPHO_PHO_IN01_SOUND = 460,
    DARKPHO_PHO_LA01_SOUND = 461,
    DARKPHO_PHO_LA02_SOUND = 462,
    DARKPHO_PHO_LH50_SOUND = 463,
    DARKPHO_PHO_PN50_SOUND = 464,
    DARKPHO_PHO_PN51_SOUND = 465,
    DARKPHO_PHO_PN52_SOUND = 466,
    DARKPHO_PHO_PN53_SOUND = 467,
    DARKPHO_PHO_TA05_SOUND = 468,
    DARKPHO_END_SOUND = 469,
    SENTINA_START_SOUND = 469,
    SENTINA_SNA_AT01_SOUND = 469,    // new in this release
    SENTINA_SNA_AT02_SOUND = 470,    // new in this release
    SENTINA_SNA_AT03_SOUND = 471,    // new in this release
    SENTINA_SNA_EL01_SOUND = 472,
    SENTINA_SNA_EL02_SOUND = 473,
    SENTINA_SNA_FT01_SOUND = 474,
    SENTINA_SNA_GB01_SOUND = 475,    // new in this release
    SENTINA_SNA_GR01_SOUND = 476,    // new in this release
    SENTINA_SNA_GR02_SOUND = 477,    // new in this release
    SENTINA_SNA_GR03_SOUND = 478,    // new in this release
    SENTINA_SNA_HT01_SOUND = 479,
    SENTINA_SNA_HT02_SOUND = 480,
    SENTINA_SNA_HT03_SOUND = 481,
    SENTINA_SNA_HT04_SOUND = 482,
    SENTINA_SNA_HT05_SOUND = 483,
    SENTINA_SNA_LD01_SOUND = 484,
    SENTINA_SNA_TA01_SOUND = 485,
    SENTINA_SNA_TA02_SOUND = 486,
    SENTINA_SNA_TA03_SOUND = 487,
    SENTINA_SNA_TA04_SOUND = 488,
    SENTINA_SNA_WV01_SOUND = 489,
    SENTINA_SNA_WV02_SOUND = 490,
    SENTINA_END_SOUND = 491,
    SENTINB_START_SOUND = 491,
    SENTINB_SNB_AT01_SOUND = 491,    // new in this release
    SENTINB_SNB_AT02_SOUND = 492,    // new in this release
    SENTINB_SNB_AT03_SOUND = 493,    // new in this release
    SENTINB_SNB_BS01_SOUND = 494,
    SENTINB_SNB_EL01_SOUND = 495,
    SENTINB_SNB_EL02_SOUND = 496,
    SENTINB_SNB_EL03_SOUND = 497,
    SENTINB_SNB_EN01_SOUND = 498,
    SENTINB_SNB_EN02_SOUND = 499,
    SENTINB_SNB_FL01_SOUND = 500,
    SENTINB_SNB_GR01_SOUND = 501,    // new in this release
    SENTINB_SNB_GR02_SOUND = 502,    // new in this release
    SENTINB_SNB_GR03_SOUND = 503,    // new in this release
    SENTINB_SNB_HT01_SOUND = 504,
    SENTINB_SNB_HT02_SOUND = 505,
    SENTINB_SNB_SH01_SOUND = 506,
    SENTINB_SNB_SH02_SOUND = 507,
    SENTINB_SNB_WS01_SOUND = 508,
    SENTINB_SNB_WS02_SOUND = 509,
    SENTINB_SNB_WV01_SOUND = 510,
    SENTINB_SNB_WV02_SOUND = 511,
    SENTINB_SNB_WV03_SOUND = 512,
    SENTINB_SNB_WV04_SOUND = 513,
    SENTINB_END_SOUND = 514,
    BASTION_START_SOUND = 514,
    BASTION_BAS_AT01_SOUND = 514,
    BASTION_BAS_AT02_SOUND = 515,
    BASTION_BAS_AT03_SOUND = 516,
    BASTION_BAS_AT04_SOUND = 517,
    BASTION_BAS_AT05_SOUND = 518,
    BASTION_BAS_EX01_SOUND = 519,
    BASTION_BAS_EX02_SOUND = 520,
    BASTION_BAS_EX03_SOUND = 521,
    BASTION_BAS_IN02_SOUND = 522,
    BASTION_BAS_LA01_SOUND = 523,
    BASTION_BAS_LA02_SOUND = 524,    // new in this release
    BASTION_BAS_SH01_SOUND = 525,
    BASTION_BAS_SH02_SOUND = 526,
    BASTION_BAS_TA04_SOUND = 527,
    BASTION_BAS_TNT1_SOUND = 528,    // new in this release
    BASTION_BAS_WS01_SOUND = 529,
    BASTION_BAS_WV01_SOUND = 530,
    BASTION_BAS_WV02_SOUND = 531,
    BASTION_END_SOUND = 532,
    BLOB_START_SOUND = 532,
    BLOB_BLO_FT01_SOUND = 532,
    BLOB_BLO_HT03_SOUND = 533,
    BLOB_BLO_HT04_SOUND = 534,
    BLOB_BLO_LA01_SOUND = 535,
    BLOB_BLO_LD01_SOUND = 536,
    BLOB_BLO_TA01_SOUND = 537,
    BLOB_BLO_TA02_SOUND = 538,
    BLOB_BLO_TA03_SOUND = 539,
    BLOB_BLO_TA04_SOUND = 540,
    BLOB_BLO_TA05_SOUND = 541,
    BLOB_BLO_TA06_SOUND = 542,
    BLOB_BLO_TNT1_SOUND = 543,
    BLOB_BLO_TNT2_SOUND = 544,
    BLOB_BLO_WB01_SOUND = 545,
    BLOB_BLO_WB02_SOUND = 546,
    BLOB_BLO_WB03_SOUND = 547,
    BLOB_BLO_WB04_SOUND = 548,
    BLOB_END_SOUND = 549,
    PYRO_START_SOUND = 549,
    PYRO_PYR_FR01_SOUND = 549,    // new in this release
    PYRO_PYR_FR02_SOUND = 550,    // new in this release
    PYRO_PYR_FR03_SOUND = 551,    // new in this release
    PYRO_PYR_FR04_SOUND = 552,    // new in this release
    PYRO_PYR_FR05_SOUND = 553,    // new in this release
    PYRO_PYR_FS01_SOUND = 554,    // new in this release
    PYRO_PYR_TNT1_SOUND = 555,    // new in this release
    PYRO_PYR_TNT2_SOUND = 556,    // new in this release
    PYRO_PYR_TNT3_SOUND = 557,    // new in this release
    PYRO_PYR_TNT4_SOUND = 558,    // new in this release
    PYRO_PYR_TNT5_SOUND = 559,    // new in this release
    PYRO_PYR_TNT6_SOUND = 560,    // new in this release
    PYRO_PYR_TNT7_SOUND = 561,    // new in this release
    PYRO_END_SOUND = 562,
    MANHATTAN_START_SOUND = 562,
    MANHATTAN_STR_BE01_SOUND = 562,
    MANHATTAN_STR_BG01_SOUND = 563,
    MANHATTAN_STR_BG02_SOUND = 564,
    MANHATTAN_STR_BG03_SOUND = 565,
    MANHATTAN_STR_BR01_SOUND = 566,
    MANHATTAN_STR_BR02_SOUND = 567,
    MANHATTAN_STR_CM01_SOUND = 568,
    MANHATTAN_STR_EL01_SOUND = 569,
    MANHATTAN_STR_EL02_SOUND = 570,
    MANHATTAN_STR_EL03_SOUND = 571,
    MANHATTAN_STR_HB01_SOUND = 572,
    MANHATTAN_STR_MB01_SOUND = 573,
    MANHATTAN_STR_RF01_SOUND = 574,
    MANHATTAN_STR_SI01_SOUND = 575,
    MANHATTAN_STR_SI02_SOUND = 576,
    MANHATTAN_STR_TB01_SOUND = 577,
    MANHATTAN_STR_TB02_SOUND = 578,
    MANHATTAN_END_SOUND = 579,
    SAVAGE_START_SOUND = 579,
    SAVAGE_SAV_BN01_SOUND = 579,
    SAVAGE_SAV_DF01_SOUND = 580,
    SAVAGE_SAV_DI01_SOUND = 581,
    SAVAGE_SAV_FT01_SOUND = 582,
    SAVAGE_SAV_JN01_SOUND = 583,
    SAVAGE_SAV_PT01_SOUND = 584,
    SAVAGE_SAV_RO01_SOUND = 585,
    SAVAGE_SAV_SP01_SOUND = 586,
    SAVAGE_SAV_TR01_SOUND = 587,
    SAVAGE_SAV_TR02_SOUND = 588,
    SAVAGE_SAV_WA01_SOUND = 589,
    SAVAGE_SAV_WA02_SOUND = 590,
    SAVAGE_SAV_WF02_SOUND = 591,
    SAVAGE_SAV_WF03_SOUND = 592,
    SAVAGE_END_SOUND = 593,
    XMANSION_START_SOUND = 593,
    XMANSION_MAN_BB01_SOUND = 593,
    XMANSION_MAN_BB02_SOUND = 594,
    XMANSION_MAN_BG01_SOUND = 595,
    XMANSION_MAN_CB01_SOUND = 596,
    XMANSION_MAN_CF01_SOUND = 597,
    XMANSION_MAN_CH01_SOUND = 598,
    XMANSION_MAN_CL01_SOUND = 599,
    XMANSION_MAN_DB01B_SOUND = 600,
    XMANSION_MAN_EL01_SOUND = 601,
    XMANSION_MAN_ES01_SOUND = 602,
    XMANSION_MAN_FR01_SOUND = 603,
    XMANSION_MAN_GE01_SOUND = 604,
    XMANSION_MAN_GN01_SOUND = 605,
    XMANSION_MAN_SP01_SOUND = 606,
    XMANSION_MAN_SP02_SOUND = 607,
    XMANSION_MAN_ST01_SOUND = 608,
    XMANSION_MAN_TB01FF_SOUND = 609,
    XMANSION_MAN_VB01_SOUND = 610,
    XMANSION_END_SOUND = 611,
    DANGER_START_SOUND = 611,
    DANGER_DAN_CB01_SOUND = 611,
    DANGER_DAN_CH01_SOUND = 612,
    DANGER_DAN_CH02_SOUND = 613,
    DANGER_DAN_CT01_SOUND = 614,
    DANGER_DAN_EX01_SOUND = 615,
    DANGER_DAN_EX02_SOUND = 616,
    DANGER_DAN_EX03_SOUND = 617,
    DANGER_DAN_EX04_SOUND = 618,
    DANGER_DAN_EX05_SOUND = 619,
    DANGER_DAN_GF01_SOUND = 620,
    DANGER_DAN_GF02_SOUND = 621,
    DANGER_DAN_GF03_SOUND = 622,
    DANGER_DAN_GF04_SOUND = 623,
    DANGER_DAN_PL01_SOUND = 624,
    DANGER_DAN_PL02_SOUND = 625,
    DANGER_DAN_PW01_SOUND = 626,
    DANGER_DAN_RA01_SOUND = 627,
    DANGER_DAN_RI01_SOUND = 628,
    DANGER_DAN_SH01_SOUND = 629,
    DANGER_DAN_SH02_SOUND = 630,
    DANGER_DAN_TE01_SOUND = 631,
    DANGER_DAN_TE02_SOUND = 632,
    DANGER_END_SOUND = 633,
    SPACE_START_SOUND = 633,
    SPACE_SPC_CB01_SOUND = 633,
    SPACE_SPC_CB02_SOUND = 634,
    SPACE_SPC_CP01_SOUND = 635,
    SPACE_SPC_EL02_SOUND = 636,
    SPACE_SPC_FD01_SOUND = 637,
    SPACE_SPC_GB01_SOUND = 638,
    SPACE_SPC_GN01_SOUND = 639,
    SPACE_SPC_MO01_SOUND = 640,
    SPACE_SPC_PF01_SOUND = 641,
    SPACE_END_SOUND = 642,
    MORLOCK_START_SOUND = 642,
    MORLOCK_MOR_BR01_SOUND = 642,
    MORLOCK_MOR_EL01_SOUND = 643,
    MORLOCK_MOR_EL02_SOUND = 644,
    MORLOCK_MOR_FT01_SOUND = 645,
    MORLOCK_MOR_HRN1_SOUND = 646,
    MORLOCK_MOR_MH01_SOUND = 647,
    MORLOCK_MOR_PH01_SOUND = 648,
    MORLOCK_MOR_RA01_SOUND = 649,
    MORLOCK_MOR_RF01_SOUND = 650,
    MORLOCK_MOR_SC01_SOUND = 651,
    MORLOCK_MOR_SP01_SOUND = 652,
    MORLOCK_MOR_ST01_SOUND = 653,
    MORLOCK_MOR_TB01_SOUND = 654,
    MORLOCK_MOR_TC01_SOUND = 655,
    MORLOCK_MOR_TR01_SOUND = 656,
    MORLOCK_MOR_WA01_SOUND = 657,
    MORLOCK_MOR_WT01_SOUND = 658,
    MORLOCK_MOR_WT02_SOUND = 659,
    MORLOCK_END_SOUND = 660,
    CITADEL_START_SOUND = 660,
    CITADEL_CIT_CB01_SOUND = 660,
    CITADEL_CIT_CP01_SOUND = 661,
    CITADEL_CIT_EL01_SOUND = 662,
    CITADEL_CIT_EL02_SOUND = 663,
    CITADEL_CIT_JN01_SOUND = 664,
    CITADEL_CIT_LV01_SOUND = 665,
    CITADEL_CIT_LV02_SOUND = 666,
    CITADEL_CIT_MO01_SOUND = 667,
    CITADEL_CIT_PT01_SOUND = 668,
    CITADEL_CIT_RB01_SOUND = 669,
    CITADEL_CIT_RO01_SOUND = 670,
    CITADEL_CIT_WD01_SOUND = 671,
    CITADEL_END_SOUND = 672,
    EGYPT_START_SOUND = 672,
    EGYPT_APO_LF00_SOUND = 672,
    EGYPT_TMB_BB01_SOUND = 673,
    EGYPT_TMB_BB02_SOUND = 674,
    EGYPT_TMB_BF01_SOUND = 675,
    EGYPT_TMB_BR01_SOUND = 676,
    EGYPT_TMB_BR02_SOUND = 677,
    EGYPT_TMB_BR04_SOUND = 678,
    EGYPT_TMB_DS01_SOUND = 679,
    EGYPT_TMB_FR01_SOUND = 680,
    EGYPT_TMB_FR02_SOUND = 681,
    EGYPT_TMB_PL01_SOUND = 682,
    EGYPT_TMB_SB01_SOUND = 683,
    EGYPT_TMB_SD01_SOUND = 684,
    EGYPT_TMB_SP01_SOUND = 685,
    EGYPT_TMB_TB01_SOUND = 686,
    EGYPT_TMB_TP01_SOUND = 687,
    EGYPT_TMB_TP02_SOUND = 688,
    EGYPT_TMB_TP03_SOUND = 689,
    EGYPT_END_SOUND = 690,
    BAR_START_SOUND = 690,
    BAR_BAR_BG01_SOUND = 690,    // new in this release
    BAR_BAR_BR01_SOUND = 691,    // new in this release
    BAR_BAR_BR02_SOUND = 692,    // new in this release
    BAR_BAR_CR01_SOUND = 693,    // new in this release
    BAR_BAR_CT01_SOUND = 694,    // new in this release
    BAR_BAR_EB01_SOUND = 695,    // new in this release
    BAR_BAR_PB01_SOUND = 696,    // new in this release
    BAR_BAR_TB01_SOUND = 697,    // new in this release
    BAR_BAR_TB03_SOUND = 698,    // new in this release
    BAR_BAR_TE01_SOUND = 699,    // new in this release
    BAR_END_SOUND = 700
};
enum SOUND_MODE {
    Sound_Mono = 0,
    Sound_Stereo = 1,
    Sound_Prologic = 2,
    Sound_Digital = 3,
    Available_Sound_Count = 3,
    Sound_Count = 3
};
enum SPLINE_COLLISION_RESULT {
    NO_COLLISION = 0,
    COLLISION_FOUND = 1,
    RETEST_COLLISION = 2
};
enum SetLightFunction {
    SET_LIGHT_VECTORS = 0,
    SET_LIGHT_CEL_SHADING_VECTORS = 1,
    SET_LIGHT_CEL_SHADING_POSITIONS = 2
};
enum TIM2_gattr_type {
    TIM2_NONE = 0,
    TIM2_RGB16 = 1,
    TIM2_RGB24 = 2,
    TIM2_RGB32 = 3,
    TIM2_IDTEX4 = 4,
    TIM2_IDTEX8 = 5
};
enum TRANSITION_ENUM {
    SHARED_INTERACTION_1 = 0,
    SHARED_INTERACTION_2 = 1,
    SHARED_INTERACTION_3 = 2,
    SHARED_INTERACTION_4 = 3,
    SHARED_INTERACTION_5 = 4,
    SHARED_INTERACTION_6 = 5,
    SHARED_INTERACTION_7 = 6,
    SHARED_INTERACTION_8 = 7,
    CYCLOPS_INTERACTION = 8,
    BEAST_INTERACTION = 9,
    PHOENIX_INTERACTION = 10,
    TOAD_INTERACTION = 11,
    MAGNETO_INTERACTION = 12,
    FORGE_INTERACTION = 13,
    HAVOK_INTERACTION = 14,
    DARKPHO_INTERACTION = 15,
    MANHATTAN_TRANSITION_START = 16,
    MANHATTAN_TRANSITION_1 = 16,
    MANHATTAN_TRANSITION_2 = 17,
    MANHATTAN_TRANSITION_3 = 18,
    MANHATTAN_TRANSITION_4 = 19,
    MANHATTAN_TRANSITION_5 = 20,
    MANHATTAN_TRANSITION_6 = 21,
    MANHATTAN_TRANSITION_7 = 22,
    MANHATTAN_TRANSITION_8 = 23,
    MANHATTAN_TRANSITION_9 = 24,
    MANHATTAN_TRANSITION_10 = 25,
    MANHATTAN_TRANSITION_11 = 26,
    MANHATTAN_TRANSITION_12 = 27,
    MANHATTAN_TRANSITION_13 = 28,
    MANHATTAN_TRANSITION_14 = 29,
    MANHATTAN_TRANSITION_15 = 30,
    MANHATTAN_TRANSITION_16 = 31,
    MANHATTAN_TRANSITION_END = 32,
    SAVAGE_TRANSITION_START = 32,
    SAVAGE_TRANSITION_1 = 32,
    SAVAGE_TRANSITION_2 = 33,
    SAVAGE_TRANSITION_3 = 34,
    SAVAGE_TRANSITION_4 = 35,
    SAVAGE_TRANSITION_5 = 36,
    SAVAGE_TRANSITION_6 = 37,
    SAVAGE_TRANSITION_7 = 38,
    SAVAGE_TRANSITION_8 = 39,
    SAVAGE_TRANSITION_9 = 40,
    SAVAGE_TRANSITION_10 = 41,
    SAVAGE_TRANSITION_11 = 42,
    SAVAGE_TRANSITION_12 = 43,
    SAVAGE_TRANSITION_13 = 44,
    SAVAGE_TRANSITION_14 = 45,
    SAVAGE_TRANSITION_15 = 46,
    SAVAGE_TRANSITION_16 = 47,
    SAVAGE_TRANSITION_END = 48,
    XMANSION_TRANSITION_START = 48,
    XMANSION_TRANSITION_1 = 48,
    XMANSION_TRANSITION_2 = 49,
    XMANSION_TRANSITION_3 = 50,
    XMANSION_TRANSITION_4 = 51,
    XMANSION_TRANSITION_5 = 52,
    XMANSION_TRANSITION_6 = 53,
    XMANSION_TRANSITION_7 = 54,
    XMANSION_TRANSITION_8 = 55,
    XMANSION_TRANSITION_9 = 56,
    XMANSION_TRANSITION_10 = 57,
    XMANSION_TRANSITION_11 = 58,
    XMANSION_TRANSITION_12 = 59,
    XMANSION_TRANSITION_13 = 60,
    XMANSION_TRANSITION_14 = 61,
    XMANSION_TRANSITION_15 = 62,
    XMANSION_TRANSITION_16 = 63,
    XMANSION_TRANSITION_END = 64,
    DANGER_TRANSITION_START = 64,
    DANGER_TRANSITION_1 = 64,
    DANGER_TRANSITION_2 = 65,
    DANGER_TRANSITION_3 = 66,
    DANGER_TRANSITION_4 = 67,
    DANGER_TRANSITION_5 = 68,
    DANGER_TRANSITION_6 = 69,
    DANGER_TRANSITION_7 = 70,
    DANGER_TRANSITION_8 = 71,
    DANGER_TRANSITION_9 = 72,
    DANGER_TRANSITION_10 = 73,
    DANGER_TRANSITION_11 = 74,
    DANGER_TRANSITION_12 = 75,
    DANGER_TRANSITION_13 = 76,
    DANGER_TRANSITION_14 = 77,
    DANGER_TRANSITION_15 = 78,
    DANGER_TRANSITION_16 = 79,
    DANGER_TRANSITION_END = 80,
    SPACE_TRANSITION_START = 80,
    SPACE_TRANSITION_1 = 80,
    SPACE_TRANSITION_2 = 81,
    SPACE_TRANSITION_3 = 82,
    SPACE_TRANSITION_4 = 83,
    SPACE_TRANSITION_5 = 84,
    SPACE_TRANSITION_6 = 85,
    SPACE_TRANSITION_7 = 86,
    SPACE_TRANSITION_8 = 87,
    SPACE_TRANSITION_9 = 88,
    SPACE_TRANSITION_10 = 89,
    SPACE_TRANSITION_11 = 90,
    SPACE_TRANSITION_12 = 91,
    SPACE_TRANSITION_13 = 92,
    SPACE_TRANSITION_14 = 93,
    SPACE_TRANSITION_15 = 94,
    SPACE_TRANSITION_16 = 95,
    SPACE_TRANSITION_END = 96,
    MORLOCK_TRANSITION_START = 96,
    MORLOCK_TRANSITION_1 = 96,
    MORLOCK_TRANSITION_2 = 97,
    MORLOCK_TRANSITION_3 = 98,
    MORLOCK_TRANSITION_4 = 99,
    MORLOCK_TRANSITION_5 = 100,
    MORLOCK_TRANSITION_6 = 101,
    MORLOCK_TRANSITION_7 = 102,
    MORLOCK_TRANSITION_8 = 103,
    MORLOCK_TRANSITION_9 = 104,
    MORLOCK_TRANSITION_10 = 105,
    MORLOCK_TRANSITION_11 = 106,
    MORLOCK_TRANSITION_12 = 107,
    MORLOCK_TRANSITION_13 = 108,
    MORLOCK_TRANSITION_14 = 109,
    MORLOCK_TRANSITION_15 = 110,
    MORLOCK_TRANSITION_16 = 111,
    MORLOCK_TRANSITION_END = 112,
    CITADEL_TRANSITION_START = 112,
    CITADEL_TRANSITION_1 = 112,
    CITADEL_TRANSITION_2 = 113,
    CITADEL_TRANSITION_3 = 114,
    CITADEL_TRANSITION_4 = 115,
    CITADEL_TRANSITION_5 = 116,
    CITADEL_TRANSITION_6 = 117,
    CITADEL_TRANSITION_7 = 118,
    CITADEL_TRANSITION_8 = 119,
    CITADEL_TRANSITION_9 = 120,
    CITADEL_TRANSITION_10 = 121,
    CITADEL_TRANSITION_11 = 122,
    CITADEL_TRANSITION_12 = 123,
    CITADEL_TRANSITION_13 = 124,
    CITADEL_TRANSITION_14 = 125,
    CITADEL_TRANSITION_15 = 126,
    CITADEL_TRANSITION_16 = 127,
    CITADEL_TRANSITION_END = 128,
    EGYPT_TRANSITION_START = 128,
    EGYPT_TRANSITION_1 = 128,
    EGYPT_TRANSITION_2 = 129,
    EGYPT_TRANSITION_3 = 130,
    EGYPT_TRANSITION_4 = 131,
    EGYPT_TRANSITION_5 = 132,
    EGYPT_TRANSITION_6 = 133,
    EGYPT_TRANSITION_7 = 134,
    EGYPT_TRANSITION_8 = 135,
    EGYPT_TRANSITION_9 = 136,
    EGYPT_TRANSITION_10 = 137,
    EGYPT_TRANSITION_11 = 138,
    EGYPT_TRANSITION_12 = 139,
    EGYPT_TRANSITION_13 = 140,
    EGYPT_TRANSITION_14 = 141,
    EGYPT_TRANSITION_15 = 142,
    EGYPT_TRANSITION_16 = 143,
    EGYPT_TRANSITION_END = 144,
    BAR_TRANSITION_START = 144,
    BAR_TRANSITION_1 = 144,
    BAR_TRANSITION_2 = 145,
    BAR_TRANSITION_3 = 146,
    BAR_TRANSITION_4 = 147,
    BAR_TRANSITION_5 = 148,
    BAR_TRANSITION_6 = 149,
    BAR_TRANSITION_7 = 150,
    BAR_TRANSITION_8 = 151,
    BAR_TRANSITION_9 = 152,
    BAR_TRANSITION_10 = 153,
    BAR_TRANSITION_11 = 154,
    BAR_TRANSITION_12 = 155,
    BAR_TRANSITION_13 = 156,
    BAR_TRANSITION_14 = 157,
    BAR_TRANSITION_15 = 158,
    BAR_TRANSITION_16 = 159,
    BAR_TRANSITION_END = 160
};
enum TRANSITION_SPLINE_ENUM {
    NULL_TRANSITION_SPLINE = -1,
    TRANSITION_SPLINE_1 = 0,
    TRANSITION_SPLINE_2 = 1,
    TRANSITION_SPLINE_3 = 2,
    TRANSITION_SPLINE_4 = 3,
    MAX_SPLINES = 4
};
enum TRANSITION_TYPE_ENUM {
    NULL_TRANSITION = -1,
    CHARACTER_INTERACTION = 0,
    TRANSITION_TYPE_1 = 1,
    TRANSITION_TYPE_2 = 2,
    TRANSITION_TYPE_3 = 3,
    TRANSITION_TYPE_4 = 4
};
enum UserBBoxType {
    USER_NO_BBOX = 0,
    USER_BBOX = 1
};
enum UserBreakableType {
    USER_UNBREAKABLE = 0,
    USER_BREAKABLE = 1
};
enum UserCollideType {
    USER_COLLIDE_NONE = 0,
    USER_COLLIDE_BOX = 1,
    USER_COLLIDE_SPHERE = 2
};
enum UserHiddenType {
    USER_NOT_HIDDEN = 0,
    USER_IS_HIDDEN = 1
};
enum UserInstanceType {
    USER_NOT_INSTANCE = 0,
    USER_IS_INSTANCE = 1
};
enum UserVBoxType {
    USER_NO_VBOX = 0,
    USER_VBOX = 1
};
enum VertexBitFlags {
    VERTEX_BITFLG_NONE = 0,
    VERTEX_BITFLG_NEWSTRIP = 1,
    VERTEX_BITFLG_DUPLICATE = 2,
    VERTEX_BITFLG_INFLUENCE_1 = 4,
    VERTEX_BITFLG_INFLUENCE_2 = 8,
    VERTEX_BITFLG_INFLUENCE_3 = 16,
    VERTEX_BITFLG_INFLUENCE_4 = 32,
    VERTEX_BITFLG_REASSIGN_BONE = 64
};
enum VertexType {
    LIT_VERTEX = 0,
    LIT_VERTEX_SHORT = 1,
    SKINNED_VERTEX_SHORT = 2,
    SKINNED_VERTEX = 3
};
enum _ARENA_PARTICLE_EFFECT {
    ARENA_PARTICLE_1 = 0,
    ARENA_PARTICLE_2 = 1,
    ARENA_PARTICLE_3 = 2,
    ARENA_PARTICLE_4 = 3,
    ARENA_PARTICLE_5 = 4,
    ARENA_PARTICLE_6 = 5,
    ARENA_PARTICLE_7 = 6,
    ARENA_PARTICLE_8 = 7,
    ARENA_PARTICLE_9 = 8,
    ARENA_PARTICLE_10 = 9,
    ARENA_PARTICLE_11 = 10,
    ARENA_PARTICLE_12 = 11,
    ARENA_PARTICLE_13 = 12,
    ARENA_PARTICLE_14 = 13,
    ARENA_PARTICLE_15 = 14,
    ARENA_PARTICLE_16 = 15,
    ARENA_PARTICLE_17 = 16,
    ARENA_PARTICLE_18 = 17,
    ARENA_PARTICLE_19 = 18,
    ARENA_PARTICLE_20 = 19,
    ARENA_PARTICLE_21 = 20,
    ARENA_PARTICLE_22 = 21,
    ARENA_PARTICLE_23 = 22,
    ARENA_PARTICLE_24 = 23,
    ARENA_PARTICLE_25 = 24,
    ARENA_PARTICLE_26 = 25,
    ARENA_PARTICLE_27 = 26,
    ARENA_PARTICLE_TOTAL_COUNT = 27
};
enum _BAR_PARTICLE_EFFECT {
    BAR_PARTICLE_TOTAL_COUNT = 0
};
enum _BASTION_FX {
    BASTION_FX_BLAR = 38
};
enum _BEAST_FX {
    BEAST_FX_BLAR = 38
};
enum _BISHOP_FX {
    BISHOP_FX_BLAR = 38
};
enum _BLOB_FX {
    BLOB_FX_BLAR = 38
};
enum _BPSYLOCKE_FX {
    BPSYLOCKE_FX_BLAR = 38
};
enum _BastionFXMeshes {
    BASTION_MESH_FLASH = 0,
    BASTION_MESH_COLUMN = 1,
    BASTION_MESH_MAX = 2
};
enum _BastionParticles {
    BASTION_PARTICLE_A = 1,
    BASTION_PARTICLE_SPARK_EMIT = 2,
    BASTION_PARTICLE_DRAW_ENERGY_UP = 3,
    BASTION_PARTICLE_PROJECTILE_HIT = 4,
    BASTION_PARTICLE_BEAM_SOURCE = 5,
    BASTION_PARTICLE_F = 6,
    BASTION_PARTICLE_G = 7,
    BASTION_PARTICLE_H = 8,
    BASTION_PARTICLE_I = 9,
    BASTION_PARTICLE_J = 10
};
enum _BeastFXMeshes {
    BEAST_MESH_MAX = 0
};
enum _BeastParticles {
    BEAST_PARTICLE_A = 1,
    BEAST_PARTICLE_B = 2,
    BEAST_PARTICLE_C = 3,
    BEAST_PARTICLE_D = 4,
    BEAST_PARTICLE_E = 5,
    BEAST_PARTICLE_F = 6,
    BEAST_PARTICLE_G = 7,
    BEAST_PARTICLE_H = 8,
    BEAST_PARTICLE_I = 9,
    BEAST_PARTICLE_J = 10
};
enum _BishopFXMeshes {
    BISHOP_MESH_GRENADE = 0,
    BISHOP_MESH_MAX = 1
};
enum _BishopParticles {
    BISHOP_PARTICLE_GUNSHOT = 1,
    BISHOP_PARTICLE_MUZZLE_FLASH = 2,
    BISHOP_PARTICLE_PROJ_HIT = 3,
    BISHOP_PARTICLE_BEAM_HIT = 4,
    BISHOP_PARTICLE_BEAM_SOURCE = 5,
    BISHOP_PARTICLE_F = 6,
    BISHOP_PARTICLE_G = 7,
    BISHOP_PARTICLE_H = 8,
    BISHOP_PARTICLE_I = 9,
    BISHOP_PARTICLE_J = 10
};
enum _BlobFXMeshes {
    BLOB_MESH_MAX = 0
};
enum _BlobParticles {
    BLOB_PARTICLE_DUST = 1,
    BLOB_PARTICLE_DEBRIS = 2,
    BLOB_PARTICLE_LARGE_DUST = 3,
    BLOB_PARTICLE_SMALL_DEBRIS = 4,
    BLOB_PARTICLE_SUPER_DUST = 5,
    BLOB_PARTICLE_SUPER_ROCKS = 6,
    BLOB_PARTICLE_G = 7,
    BLOB_PARTICLE_H = 8,
    BLOB_PARTICLE_I = 9,
    BLOB_PARTICLE_J = 10
};
enum _BpsylockeFXMeshes {
    BPSYLOC_MESH_KNIFE = 0,
    BPSYLOCKE_MESH_MAX = 1
};
enum _BpsylockeParticles {
    BPSYLOCKE_PARTICLE_KNIFE_TRAIL = 1,
    BPSYLOCKE_PARTICLE_KNIFE_GLOW = 2,
    BPSYLOCKE_PARTICLE_BUTTERFLY = 3,
    BPSYLOCKE_PARTICLE_PSY_CLOUDS = 4,
    BPSYLOCKE_PARTICLE_E = 5,
    BPSYLOCKE_PARTICLE_F = 6,
    BPSYLOCKE_PARTICLE_G = 7,
    BPSYLOCKE_PARTICLE_H = 8,
    BPSYLOCKE_PARTICLE_I = 9,
    BPSYLOCKE_PARTICLE_J = 10
};
enum _CHARACTER_FX_COMMANDS {
    CHARACTER_FX_OFF = 0,
    CHARACTER_FX_KILL_PARTICLES = 1,
    CHARACTER_FX_KILL_PARTICLES_INSTANT = 2,
    CHARACTER_FX_LIMB_PARTICLE = 3,
    CHARACTER_FX_LIMB_MODEL = 4,
    CHARACTER_FX_SET_MODEL_PARAMS = 5,
    CHARACTER_FX_SET_MODEL_OFFSET = 6,
    CHARACTER_FX_SET_PARTICLE_OFFSET = 7,
    CHARACTER_FX_SET_PROJECTILE = 8,
    CHARACTER_FX_SET_PROJECTILE_DIR = 9,
    CHARACTER_FX_START_PROJECTILE = 10,
    CHARACTER_FX_SET_PARTICLE_DIR = 11,
    CHARACTER_FX_SET_MODEL_ANGLES = 12,
    CHARACTER_FX_SET_PARTICLE_LIFETIME = 13,
    CHARACTER_FX_HIT_LIMB_PARTICLE = 14,
    CHARACTER_FX_HIT_OFF = 15,
    CHARACTER_FX_SET_MODEL_ROT = 16,
    CHARACTER_FX_SET_MODEL_FADE = 17,
    CHARACTER_FX_SET_MODEL_FLEX_UP = 18,
    CHARACTER_FX_SET_MODEL_FLEX_DOWN = 19,
    CHARACTER_FX_SET_MODEL_SCALE = 20,
    CHARACTER_FX_SET_LIGHT = 21,
    CHARACTER_FX_BREAKGROUP = 22,
    CHARACTER_FX_LIMB_GPARTICLE = 23,
    CHARACTER_FX_TIMEBOMB = 24,
    CHARACTER_FX_MIND_CONTROL = 25,
    CHARACTER_FX_SETUP_PROJECTILE_WAVELENGTH = 26,
    CHARACTER_FX_SETUP_PROJECTILE_HOMING = 27,
    CHARACTER_FX_SET_BEAM_COLOR1 = 28,
    CHARACTER_FX_SET_BEAM_COLOR2 = 29,
    CHARACTER_FX_SET_BEAM_OFFSET = 30,
    CHARACTER_FX_SET_BEAM_FADE_FLAGS = 31,
    CHARACTER_FX_SET_BEAM_SIZE_SIZELIMIT_SCALE = 32,
    CHARACTER_FX_START_BEAM = 33,
    CHARACTER_FX_SET_BEAM_DIRECTION = 34,
    CHARACTER_FX_FLOOR_BOMB = 35,
    CHARACTER_FX_SET_PARTICLE_COLLISION = 36,
    CHARACTER_FX_SET_BEAM_HIT_PARTICLE = 37,
    CHARACTER_FX_COMMAND_MAX = 38
};
enum _CITADEL_PARTICLE_EFFECT {
    CITADEL_PARTICLE_LAVA_BURSTS = 0,
    CITADEL_PARTICLE_LAVA_STEAM = 1,
    CITADEL_PARTICLE_ROCK_BITS = 2,
    CITADEL_PARTICLE_FOREST_MIST = 3,
    CITADEL_PARTICLE_LAVA_BUBBLES = 4,
    CITADEL_PARTICLE_COMPUTER_BREAK = 5,
    CITADEL_PARTICLE_LEDGE_BREAK = 6,
    CITADEL_PARTICLE_VERY_SMALL_DUST = 7,
    CITADEL_PARTICLE_SMALL_DUST = 8,
    CITADEL_PARTICLE_TOTAL_COUNT = 9
};
enum _CYCLOPS_FX {
    CYCLOPS_FX_BLAR = 38
};
enum _CyclopsFXMeshes {
    CYCLOPS_MESH_FLASH = 0,
    CYCLOPS_MESH_TEST = 1,
    CYCLOPS_MESH_MAX = 2
};
enum _CyclopsParticles {
    CYCLOPS_PARTICLE_BROKE = 0,
    CYCLOPS_PARTICLE_BLANK = 1,
    CYCLOPS_PARTICLE_EYE_FLASH = 2,
    CYCLOPS_PARTICLE_HIT = 3,
    CYCLOPS_PARTICLE_GROUND_EXPLOSION = 4,
    CYCLOPS_PARTICLE_GROUND_DUST = 5,
    CYCLOPS_PARTICLE_OPTIC_BLAST = 6,
    CYCLOPS_PARTICLE_OPTIC_BLAST_HIT_SPRITE = 7
};
enum _DANGER_PARTICLE_EFFECT {
    DANGER_PARTICLE_CLOUDS = 0,
    DANGER_PARTICLE_TRACER_FIRE = 1,
    DANGER_PARTICLE_RAIN = 2,
    DANGER_PARTICLE_EXPLOSIONS = 3,
    DANGER_PARTICLE_MUZZLE_FLASHES = 4,
    DANGER_PARTICLE_GUN_TURRET = 5,
    DANGER_PARTICLE_MIST = 6,
    DANGER_PARTICLE_RAIN_SPLASH = 7,
    DANGER_PARTICLE_BARRELL_BREAK = 8,
    DANGER_PARTICLE_AMMO_BOX_BREAK = 9,
    DANGER_PARTICLE_WEAPONS_BREAK = 10,
    DANGER_PARTICLE_CHARIOT = 11,
    DANGER_PARTICLE_VERY_SMALL_DUST = 12,
    DANGER_PARTICLE_SMALL_DUST = 13,
    DANGER_PARTICLE_SMALL_WATER_SPLASH = 14,
    DANGER_PARTICLE_LARGE_WATER_SPLASH = 15,
    DANGER_PARTICLE_DUST_BURST = 16,
    DANGER_PARTICLE_MUD_SPLASH = 17,
    DANGER_PARTICLE_ARENA_DUST = 18,
    DANGER_PARTICLE_CRATER_EXPLOSION = 19,
    DANGER_PARTICLE_TOTAL_COUNT = 20
};
enum _DARKPHOENIX_FX {
    DARKPHOENIX_FX_BLAR = 38
};
enum _DarkphoenixFXMeshes {
    DARKPHO_MESH_BALL = 0,
    DARKPHO_MESH_RINGS = 1,
    DARKPHO_MESH_SHIELD = 2,
    DARKPHO_MESH_BIRD = 3,
    DARKPHO_MESH_FIRE_BASE = 4,
    DARKPHO_MESH_FIRE_MIDDLE = 5,
    DARKPHO_MESH_RIBBON_1 = 6,
    DARKPHO_MESH_RIBBON_2 = 7,
    DARKPHO_MESH_MOON_RING = 8,
    DARKPHO_MESH_BIG_BIRD = 9,
    DARKPHOENIX_MESH_MAX = 10
};
enum _DarkphoenixParticles {
    DARKPHOENIX_PARTICLE_INVISO_COLLISION = 0,
    DARKPHOENIX_PARTICLE_BLANK = 1,
    DARKPHOENIX_PARTICLE_FLAME_THROWER = 2,
    DARKPHOENIX_PARTICLE_FLAME_GROUND = 3,
    DARKPHOENIX_PARTICLE_TRANS_ENGULF = 4,
    DARKPHOENIX_PARTICLE_COSMIC_ORB = 5,
    DARKPHOENIX_PARTICLE_TRANS_ENGULF_SMALL = 6,
    DARKPHOENIX_PARTICLE_TRANS_ENGULF_HOT = 7,
    DARKPHOENIX_PARTICLE_SMOKE = 8,
    DARKPHOENIX_PARTICLE_ENERGY_GLOBE = 9,
    DARKPHOENIX_PARTICLE_COSMIC_SPHERE = 10,
    DARKPHOENIX_PARTICLE_SHIELD_BUBBLE = 11,
    DARKPHOENIX_PARTICLE_CONFUSION = 12,
    DARKPHOENIX_PARTICLE_BIG_BIRD_FLAME = 13,
    DARKPHOENIX_PARTICLE_COMET = 14,
    DARKPHOENIX_PARTICLE_BURST = 15,
    DARKPHOENIX_PARTICLE_SUCK = 16,
    DARKPHOENIX_PARTICLE_ENGULF = 17,
    DARKPHOENIX_PARTICLE_PSY_CONE = 18,
    DARKPHOENIX_PARTICLE_BIRD_FLAME = 19,
    DARKPHOENIX_PARTICLE_ENGULF_MED = 20,
    DARKPHOENIX_PARTICLE_ENGULF_SMALL = 21,
    DARKPHOENIX_PARTICLE_FIREBALL = 22,
    DARKPHOENIX_PARTICLE_EXPLOSION = 23
};
enum _EGYPT_PARTICLE_EFFECT {
    EGYPT_PARTICLE_SMALL_DUST = 0,
    EGYPT_PARTICLE_VERY_SMALL_DUST = 1,
    EGYPT_PARTICLE_COFFIN_BITS = 2,
    EGYPT_PARTICLE_TORCH = 3,
    EGYPT_PARTICLE_HUGE_TORCH = 4,
    EGYPT_PARTICLE_BLUE_FLAME = 5,
    EGYPT_PARTICLE_FIREPLACE_FIRE = 6,
    EGYPT_PARTICLE_SMOKE = 7,
    EGYPT_PARTICLE_BOX_BREAK = 8,
    EGYPT_PARTICLE_GOLD_BOX_BREAK = 9,
    EGYPT_PARTICLE_BIRD_STATUE_BREAK = 10,
    EGYPT_PARTICLE_EGYPT_TABLE = 11,
    EGYPT_PARTICLE_BIG_STATUE_BREAK = 12,
    EGYPT_PARTICLE_TOTAL_COUNT = 13
};
enum _FORGE_FX {
    FORGE_FX_BLAR = 38
};
enum _ForgeFXMeshes {
    FORGE_MESH_GRENADE = 0,
    FORGE_MESH_MISSILE = 1,
    FORGE_MESH_TEARGAS = 2,
    FORGE_MESH_TRAPSHOT = 3,
    FORGE_MESH_BAYONET = 4,
    FORGE_MESH_CABLE = 5,
    FORGE_MESH_SPIDER = 6,
    FORGE_MESH_MAX = 7
};
enum _ForgeParticles {
    FORGE_PARTICLE_GREEN_SHOT = 1,
    FORGE_PARTICLE_MUZZLE_SPARK = 2,
    FORGE_PARTICLE_MUZZLE_FLASH = 3,
    FORGE_PARTICLE_PLASMA_FLAME = 4,
    FORGE_PARTICLE_LAUNCHER_BALL = 5,
    FORGE_PARTICLE_LAUNCHER_BALL_FLASH = 6,
    FORGE_PARTICLE_TRAPSHOT_GLOW = 7,
    FORGE_PARTICLE_SMOKE_BLAST = 8,
    FORGE_PARTICLE_HYPERBLAST = 9,
    FORGE_PARTICLE_HYPERMUZZLE = 10,
    FORGE_PARTICLE_BOUNCEMUZZLE = 11,
    FORGE_PARTICLE_BOUNCESHOT = 12,
    FORGE_PARTICLE_TEST_GHOSTS = 13,
    FORGE_PARTICLE_TEST_GHOSTS2 = 14,
    FORGE_PARTICLE_HOLY_LIGHT = 15,
    FORGE_PARTICLE_PROJ_HIT2 = 16,
    FORGE_PARTICLE_TEST_EXPLOSION = 17,
    FORGE_PARTICLE_TEST_BIG_EXPLOSION = 18,
    FORGE_PARTICLE_TEST_GROUND_GHOSTS = 19,
    FORGE_PARTICLE_TEST_TELEPORT_BLUE = 20,
    FORGE_PARTICLE_SMOKE_TRAIL = 21
};
enum _GAMBIT_FX {
    GAMBIT_FX_1ST = 38
};
enum _GAME_GLOBAL_PARTICLES {
    GLOBAL_PARTICLE_HIT_SPRITE = 0,
    GLOBAL_PARTICLE_BLOCK_SPRITE = 1,
    GLOBAL_PARTICLE_ELECTRIC_FLASH = 2,
    GLOBAL_PARTICLE_SPARK_CORE = 3,
    GLOBAL_PARTICLE_ELECTRIC_FIELD = 4,
    GLOBAL_PARTICLE_EXPLOSIVE_FLASH = 5,
    GLOBAL_PARTICLE_HIGH_COUNTER = 6,
    GLOBAL_PARTICLE_LOW_COUNTER = 7,
    GLOBAL_PARTICLE_AIR_COUNTER = 8,
    GLOBAL_PARTICLE_PUNCH_COUNTER = 9,
    GLOBAL_PARTICLE_KICK_COUNTER = 10,
    GLOBAL_PARTICLE_COFFIN_BITS = 11,
    GLOBAL_PARTICLE_DUST_BURST = 12,
    GLOBAL_PARTICLE_MORE_GRASS = 13,
    GLOBAL_PARTICLE_WHITE_DUST_BURST = 14,
    GLOBAL_PARTICLE_LVL1_CENTER = 15,
    GLOBAL_PARTICLE_LVL2_CENTER = 16,
    GLOBAL_PARTICLE_LVL3_CENTER = 17,
    GLOBAL_PARTICLE_LVL4_CENTER = 18,
    GLOBAL_PARTICLE_TELEPORTER = 19,
    GLOBAL_PARTICLE_LARGE_TORCH = 20,
    GLOBAL_PARTICLE_BLUE_FLAME = 21,
    GLOBAL_PARTICLE_HUGE_TORCH = 22,
    GLOBAL_PARTICLE_BIG_EXPLOSION = 23,
    GLOBAL_PARTICLE_ELECTRIC_SPARKS = 24,
    GLOBAL_PARTICLE_FIREPLACE_FIRE = 25,
    GLOBAL_PARTICLE_WOOD_SPLINTERS = 26,
    GLOBAL_PARTICLE_LARGE_GLASS_BREAK = 27,
    GLOBAL_PARTICLE_SMALL_GLASS_BREAK = 28,
    GLOBAL_PARTICLE_CERAMIC_BREAK = 29,
    GLOBAL_PARTICLE_LARGE_ROOF_DEBRIS = 30,
    GLOBAL_PARTICLE_SMALL_ROOF_DEBRIS = 31,
    GLOBAL_PARTICLE_SMALL_DUST = 32,
    GLOBAL_PARTICLE_GRASS = 33,
    GLOBAL_PARTICLE_LEAVES_GREEN = 34,
    GLOBAL_PARTICLE_RAILING_BREAK = 35,
    GLOBAL_PARTICLE_LEAVES_BROWN = 36,
    GLOBAL_PARTICLE_SMALL_ROCK_BITS = 37,
    GLOBAL_PARTICLE_VERY_SMALL_DUST = 38,
    GLOBAL_PARTICLE_SAVAGE_MIST = 39,
    GLOBAL_PARTICLE_SAVAGE_WATER = 40,
    GLOBAL_PARTICLE_WATER_SPRAY = 41,
    GLOBAL_PARTICLE_FALLING_LEAVES = 42,
    GLOBAL_PARTICLE_WATER_SPOUT = 43,
    GLOBAL_PARTICLE_WATER_SPLASH = 44,
    GLOBAL_PARTICLE_WATER_SPLASH_BASE = 45,
    GLOBAL_PARTICLE_WATER_FALL_MIST = 46,
    GLOBAL_PARTICLE_SENTINEL_SPARK = 47,
    GLOBAL_PARTICLE_FIRE = 48,
    GLOBAL_PARTICLE_BIG_FIRE = 49,
    GLOBAL_PARTICLE_SMOKE = 50,
    GLOBAL_PARTICLE_STEAM = 51,
    GLOBAL_PARTICLE_SIGN_SPARK = 52,
    GLOBAL_PARTICLE_DIRTY_WATER_MIST = 53,
    GLOBAL_PARTICLE_DIRTY_WATER_SPLASH = 54,
    GLOBAL_PARTICLE_TORCH = 55,
    GLOBAL_PARTICLE_LVL1_LINES = 56,
    GLOBAL_PARTICLE_LVL1_SPHERES = 57,
    GLOBAL_PARTICLE_LVL2_LINES = 58,
    GLOBAL_PARTICLE_LVL2_SPHERES = 59,
    GLOBAL_PARTICLE_LVL3_LINES = 60,
    GLOBAL_PARTICLE_LVL3_SPHERES = 61,
    GLOBAL_PARTICLE_LVL4_LINES = 62,
    GLOBAL_PARTICLE_LVL4_SPHERES = 63,
    GLOBAL_PARTICLE_CLOUDS = 64,
    GLOBAL_PARTICLE_TRACER_FIRE = 65,
    GLOBAL_PARTICLE_RAIN = 66,
    GLOBAL_PARTICLE_EXPLOSIONS = 67,
    GLOBAL_PARTICLE_MUZZLE_FLASHES = 68,
    GLOBAL_PARTICLE_GUN_TURRET = 69,
    GLOBAL_PARTICLE_JET_STEAM = 70,
    GLOBAL_PARTICLE_FOUNTAIN_SPLASH = 71,
    GLOBAL_PARTICLE_BENCH_SPLINTERS = 72,
    GLOBAL_PARTICLE_FOUNTAIN_SPLASH2 = 73,
    GLOBAL_PARTICLE_BOX_BREAK = 74,
    GLOBAL_PARTICLE_GOLD_BOX_BREAK = 75,
    GLOBAL_PARTICLE_BIRD_STATUE_BREAK = 76,
    GLOBAL_PARTICLE_EGYPT_TABLE = 77,
    GLOBAL_PARTICLE_BIG_STATUE_BREAK = 78,
    GLOBAL_PARTICLE_CANDLE_FLAME = 79,
    GLOBAL_PARTICLE_RED_BENCH_SPLINTERS = 80,
    GLOBAL_PARTICLE_LARGE_WATER_SPLASH = 81,
    GLOBAL_PARTICLE_SMALL_WATER_SPLASH = 82,
    GLOBAL_PARTICLE_RAIL_SPARKS = 83,
    GLOBAL_PARTICLE_FAST_DRIP_WATER = 84,
    GLOBAL_PARTICLE_DRIPPING_WATER = 85,
    GLOBAL_PARTICLE_TRAIN_FIRE = 86,
    GLOBAL_PARTICLE_PHONE_BREAK = 87,
    GLOBAL_PARTICLE_CRATE_BREAK = 88,
    GLOBAL_PARTICLE_CEILING_DEBRIS = 89,
    GLOBAL_PARTICLE_MIST = 90,
    GLOBAL_PARTICLE_RAIN_SPLASH = 91,
    GLOBAL_PARTICLE_LAVA_BURSTS = 92,
    GLOBAL_PARTICLE_ROCK_BITS = 93,
    GLOBAL_PARTICLE_LAVA_BUBBLES = 94,
    GLOBAL_PARTICLE_LAVA_STEAM = 95,
    GLOBAL_PARTICLE_FOREST_MIST = 96,
    GLOBAL_PARTICLE_BRICK_BREAK = 97,
    GLOBAL_PARTICLE_DARK_WOOD_SPLINTERS = 98,
    GLOBAL_PARTICLE_MUD_SPLASH = 99,
    GLOBAL_PARTICLE_ARENA_DUST = 100,
    GLOBAL_PARTICLE_CRATER_EXPLOSION = 101,
    GLOBAL_PARTICLE_PIPE_STEAM = 102,
    GLOBAL_PARTICLE_GROUND_MIST = 103,
    GLOBAL_PARTICLE_GAS_TUBE_BREAK = 104,
    GLOBAL_PARTICLE_TUBE_SPARKS = 105,
    GLOBAL_PARTICLE_CONSOLE_BREAK = 106,
    GLOBAL_PARTICLE_GAS_TUBE_POOF = 107,
    GLOBAL_PARTICLE_VASE = 108,
    GLOBAL_PARTICLE_LEAVES_CONSTANT = 109,
    GLOBAL_PARTICLE_ROCK_BREAK = 110,
    GLOBAL_PARTICLE_BONES_BREAK = 111,
    GLOBAL_PARTICLE_SAVAGE_DUST = 112,
    GLOBAL_PARTICLE_CAR_SMOKE = 113,
    GLOBAL_PARTICLE_LAMP_SPARK = 114
};
enum _GambitFXMeshes {
    GAMBIT_MESH_CARD_ACE = 0,
    GAMBIT_MESH_CARD_JACK = 1,
    GAMBIT_MESH_CARD_JOKER = 2,
    GAMBIT_MESH_CARD_KING = 3,
    GAMBIT_MESH_CARD_QUEEN = 4,
    GAMBIT_MESH_DOME = 5,
    GAMBIT_MESH_MAX = 6
};
enum _GambitParticles {
    GAMBIT_PARTICLE_POS_GLOW = 1,
    GAMBIT_PARTICLE_NEG_GLOW = 2,
    GAMBIT_PARTICLE_CARD_TRAIL = 3,
    GAMBIT_PARTICLE_TEST_EXPLODE = 4,
    GAMBIT_PARTICLE_CHARGE2 = 5,
    GAMBIT_PARTICLE_CARD_HIT = 6,
    GAMBIT_PARTICLE_TEST_SMALL_EXPLODE = 7,
    GAMBIT_PARTICLE_TEST_GROUND_CARD = 8
};
enum _GameEventTrigger {
    GAME_EVENT_TRIGGER_NONE = 0,
    GAME_EVENT_TRIGGER_PLAYER_ANY_BOUND = 1,
    GAME_EVENT_TRIGGER_PLAYER_BOTH_BOUND = 2,
    GAME_EVENT_TRIGGER_PARENT_OBJECT = 3
};
enum _HAVOK_FX {
    HAVOK_FX_BLAR = 38
};
enum _HavokFXMeshes {
    HAVOK_MESH_FLASH = 0,
    HAVOK_MESH_RING = 1,
    HAVOK_MESH_BLAST = 2,
    HAVOK_MESH_MAX = 3
};
enum _HavokParticles {
    HAVOK_PARTICLE_PLASMA_BALL = 1,
    HAVOK_PARTICLE_PLASMA_RING = 2,
    HAVOK_PARTICLE_PLASMA_PULSE = 3,
    HAVOK_PARTICLE_PLASMA_CLOUD = 4,
    HAVOK_PARTICLE_PLASMA_HIT = 5
};
enum _JUGGERNAUT_FX {
    JUGGERNAUT_FX_BLAR = 38
};
enum _JuggernautFXMeshes {
    JUGGERN_MESH_BASE = 0,
    JUGGERNAUT_MESH_MAX = 1
};
enum _JuggernautParticles {
    JUGGERNAUT_PARTICLE_SPARK_CORE = 1,
    JUGGERNAUT_PARTICLE_SPARK_LINES = 2,
    JUGGERNAUT_PARTICLE_ROCK_BITS = 3,
    JUGGERNAUT_PARTICLE_BIG_SPARK_CORE = 4,
    JUGGERNAUT_PARTICLE_BIG_SPARK_LINES = 5,
    JUGGERNAUT_PARTICLE_BIG_ROCK_BITS = 6,
    JUGGERNAUT_PARTICLE_G = 7,
    JUGGERNAUT_PARTICLE_H = 8,
    JUGGERNAUT_PARTICLE_I = 9,
    JUGGERNAUT_PARTICLE_J = 10
};
enum _LADYDEATH_FX {
    LADYDEATH_FX_BLAR = 38
};
enum _LadydeathFXMeshes {
    LADYDEATH_MESH_MAX = 0
};
enum _LadydeathParticles {
    LADYDEATH_PARTICLE_A = 1,
    LADYDEATH_PARTICLE_B = 2,
    LADYDEATH_PARTICLE_C = 3,
    LADYDEATH_PARTICLE_D = 4,
    LADYDEATH_PARTICLE_E = 5,
    LADYDEATH_PARTICLE_F = 6,
    LADYDEATH_PARTICLE_G = 7,
    LADYDEATH_PARTICLE_H = 8,
    LADYDEATH_PARTICLE_I = 9,
    LADYDEATH_PARTICLE_J = 10
};
enum _MAGNETO_FX {
    MAGNETO_FX_ = 38
};
enum _MANHATTAN_PARTICLE_EFFECT {
    MANHATTAN_PARTICLE_CEMENT_BITS = 0,
    MANHATTAN_PARTICLE_CAR_EXPLOSION = 1,
    MANHATTAN_PARTICLE_METER_BREAK = 2,
    MANHATTAN_PARTICLE_SENTINEL_SPARKS = 3,
    MANHATTAN_PARTICLE_CAR_SMOKE = 4,
    MANHATTAN_PARTICLE_SIGN_SPARKS = 5,
    MANHATTAN_PARTICLE_WOOD_BREAK = 6,
    MANHATTAN_PARTICLE_VENT_BREAK = 7,
    MANHATTAN_PARTICLE_VENT_BREAK2 = 8,
    MANHATTAN_PARTICLE_DOOR_BREAK = 9,
    MANHATTAN_PARTICLE_TRASH_BREAK = 10,
    MANHATTAN_PARTICLE_NEWS_BREAK = 11,
    MANHATTAN_PARTICLE_GLASS = 12,
    MANHATTAN_PARTICLE_LAMP_SPARK = 13,
    MANHATTAN_PARTICLE_SMALL_DUST = 14,
    MANHATTAN_PARTICLE_VERY_SMALL_DUST = 15,
    MANHATTAN_PARTICLE_TOTAL_COUNT = 16
};
enum _ME_CHUNK_TYPE {
    ME_CHUNK_ERR = 0,
    ME_CHUNK_HIDDEN = 1,
    ME_CHUNK_HELPER = 2,
    ME_CHUNK_TRI_MESH = 3,
    ME_CHUNK_INSTANCE = 4,
    ME_CHUNK_PHYSIQUE = 5,
    ME_CHUNK_LIGHT = 6,
    ME_CHUNK_CBOX = 7,
    ME_CHUNK_BBOX = 8,
    ME_CHUNK_VBOX = 9,
    ME_CHUNK_BONE = 10,
    ME_CHUNK_SKIN = 11,
    ME_CHUNK_SPHERE = 12,
    ME_CHUNK_CAMERA = 13,
    ME_CHUNK_VARIABLE = 14,
    ME_CHUNK_ASSIGNED_VAR = 15,
    ME_CHUNK_STRIP = 16,
    ME_CHUNK_SPLINE = 17,
    ME_CHUNK_TRANFRAME = 18,
    ME_CHUNK_USERDATA = 19,
    ME_CHUNK_GROUP = 20,
    ME_CHUNK_LIGHT_EXPANDED = 21,
    ME_CHUNK_MATERIAL = 22,
    ME_CHUNK_CAMERA_EXPANDED = 23,
    ME_CHUNK_LIGHT_VOLUME = 24,
    ME_CHUNK_PX_NAME_TABLE = 25,
    ME_CHUNK_HAVOK_RBC = 26,
    ME_CHUNK_27 = 27,    // our name; new in this release
    ME_CHUNK_MAX = 28
};
enum _ME_ERROR {
    ME_SUCCESS = 0,
    ME_LOAD_FAILURE = 1,
    ME_NOT_MODX_FILE = 2,
    ME_OLD_FILE_FORMAT = 3,
    ME_CHUNK_INIT_FAILURE = 4,
    ME_EXPORTED_VARIABLE_MISMATCH = 5
};
enum _ME_USERDATA_TYPE {
    ME_USERDATA_FLOAT = 0,
    ME_USERDATA_SINT = 1,
    ME_USERDATA_UINT = 2,
    ME_USERDATA_SINT_HEX = 3,
    ME_USERDATA_UINT_HEX = 4,
    ME_USERDATA_STRING = 5
};
enum _MODEL_FLGS {
    MODEL_ALPHA_ON = 1,
    MODEL_ALPHA_SUB = 2,
    MODEL_INVIS_FLG = 4,
    MODEL_FACE_CAMERA = 8,
    MODEL_USE_OFFSET = 16,
    MODEL_USE_SCALE = 32,
    MODEL_USE_ANGLES = 64,
    MODEL_USE_ROTATE = 128,
    MODEL_USE_FADE = 256,
    MODEL_USE_FLEX = 512
};
enum _MODEL_LIMB_FLGS {
    MODEL_LIMB_FLG_ID_MASK = 31,
    MODEL_LIMB_FLG_OPPONENT = 32,
    MODEL_LIMB_FLG_DISTANCE = 64,
    MODEL_LIMB_FLG_UNLINK = 128,
    MODEL_LIMB_FLG_MOVE = 256,
    MODEL_LIMB_FLG_GROUND = 512,
    MODEL_LIMB_FLG_USE_LIGHT = 1024,
    MODEL_LIMB_FLG_TRACK_POS = 2048
};
enum _MORLOCK_PARTICLE_EFFECT {
    MORLOCK_PARTICLE_CAN_BREAK = 0,
    MORLOCK_PARTICLE_METAL_BREAK = 1,
    MORLOCK_PARTICLE_RED_BENCH_SPLINTERS = 2,
    MORLOCK_PARTICLE_RAIL_SPARKS = 3,
    MORLOCK_PARTICLE_VERY_SMALL_DUST = 4,
    MORLOCK_PARTICLE_SMALL_DUST = 5,
    MORLOCK_PARTICLE_DIRTY_WATER_MIST = 6,
    MORLOCK_PARTICLE_DIRTY_WATER_SPLASH = 7,
    MORLOCK_PARTICLE_CRATE_BREAK = 8,
    MORLOCK_PARTICLE_PHONE_BREAK = 9,
    MORLOCK_PARTICLE_NEWSP_BREAK = 10,
    MORLOCK_PARTICLE_STEAM = 11,
    MORLOCK_PARTICLE_TRAIN_FIRE = 12,
    MORLOCK_PARTICLE_DRIPPING_WATER = 13,
    MORLOCK_PARTICLE_ELECTRIC_SPARKS = 14,
    MORLOCK_PARTICLE_FAST_DRIP_WATER = 15,
    MORLOCK_PARTICLE_SUBWCAR_BREAK = 16,
    MORLOCK_PARTICLE_VENDING_MACHINE = 17,
    MORLOCK_PARTICLE_BRICK_BREAK = 18,
    MORLOCK_PARTICLE_PIPE_BREAK = 19,
    MORLOCK_PARTICLE_PIPE_STEAM = 20,
    MORLOCK_PARTICLE_GROUND_MIST = 21,
    MORLOCK_PARTICLE_TOTAL_COUNT = 22
};
enum _MYSTIQUE_FX {
    MYSTIQUE_FX_MUZZLE_FLASH = 38
};
enum _MagnetoFXMeshes {
    MAGNETO_MESH_DOME = 0,
    MAGNETO_MESH_RING = 1,
    MAGNETO_MESH_PILLAR = 2,
    MAGNETO_MESH_CONC = 3,
    MAGNETO_MESH_SHIELD = 4,
    MAGNETO_MESH_ROCK = 5,
    MAGNETO_MESH_DISK = 6,
    MAGNETO_MESH_MAX = 7
};
enum _MagnetoParticles {
    MAGNETO_PARTICLE_HAND_GLOW = 1,
    MAGNETO_PARTICLE_HAND_SPARK = 2,
    MAGNETO_PARTICLE_GP_EXPLOSION = 3,
    MAGNETO_PARTICLE_BEAM_SOURCE = 4,
    MAGNETO_PARTICLE_ELECTRON = 5,
    MAGNETO_PARTICLE_PROJ_HIT = 6,
    MAGNETO_PARTICLE_LARGE_SOURCE = 7,
    MAGNETO_PARTICLE_MAGNETIC_EXPLOSION = 8,
    MAGNETO_PARTICLE_BLANK8 = 9,
    MAGNETO_PARTICLE_BLANK9 = 10
};
enum _MystiqueFXMeshes {
    MYSTIQUE_MESH_MAX = 0
};
enum _MystiqueParticles {
    MYSTIQUE_PARTICLE_BLANK = 1,
    MYSTIQUE_PARTICLE_MUZZLE_FLASH_2 = 2,
    MYSTIQUE_PARTICLE_ENERGY_DRAW = 3,
    MYSTIQUE_PARTICLE_SMOKE = 4,
    MYSTIQUE_PARTICLE_FAKE_BEAM = 5,
    MYSTIQUE_PARTICLE_MUZZLE_FLASH_1 = 6,
    MYSTIQUE_PARTICLE_FAKE_BEAM_RED = 7
};
enum _NIGHTCRAWLER_FX {
    NIGHTCRAWLER_FX_BLAR = 38
};
enum _NightcrawlerFXMeshes {
    NIGHTCRAWLER_MESH_MAX = 0
};
enum _NightcrawlerParticles {
    NIGHTCRAWLER_PARTICLE_BAMF_BG_SMOKE = 1,
    NIGHTCRAWLER_PARTICLE_BAMF_PURPLE_FLASH = 2,
    NIGHTCRAWLER_PARTICLE_SUPER_BAMF = 3,
    NIGHTCRAWLER_PARTICLE_LVL4_EFFECT1 = 4,
    NIGHTCRAWLER_PARTICLE_BAMF_SMALL_SMOKE = 5,
    NIGHTCRAWLER_PARTICLE_BAMF_SMALL_FLASH = 6,
    NIGHTCRAWLER_PARTICLE_G = 7,
    NIGHTCRAWLER_PARTICLE_H = 8,
    NIGHTCRAWLER_PARTICLE_I = 9,
    NIGHTCRAWLER_PARTICLE_J = 10
};
enum _PARTICLE2_FLGS {
    PART2_FLG_COLLISION_OPPONENT = 1,
    PART2_FLG_COLLISION_PARTICLE = 2,
    PART2_FLG_USE_COLLISION_HEIGHT = 4
};
enum _PARTICLE_FLGS {
    PART_FLG_ID_MASK = 63,
    PART_FLG_OFFSET = 64,
    PART_FLG_ROT_OFFSET = 128,
    PART_FLG_OPPONENT = 256,
    PART_FLG_UNLINK = 512,
    PART_FLG_SORT_INFRONT = 1024,
    PART_FLG_TRANSLATE = 2048,
    PART_FLG_FORWARD_DIR = 4096,
    PART_FLG_TRACK_POS_ONLY = 8192,
    PART_FLG_DIRECTION = 16384,
    PART_FLG_SORT_BEHIND = 32768
};
enum _PHOENIX_FX {
    PHOENIX_FX_L40_SPCL = 38,
    PHOENIX_FX_L50_SPCL = 39,
    PHOENIX_FX_M00_SUPA = 40,
    PHOENIX_FX_M01_SUPA = 41
};
enum _PHYSICS_BEHAVIOUR {
    PB_NONE = 0,
    PB_MOVE = 1,
    PB_SHAKE = 2,
    PB_PATTERN_1 = 3,
    PB_PATTERN_2 = 4,
    PB_PATTERN_3 = 5,
    PB_PATTERN_4 = 6
};
enum _PHYSIC_BODY_PARTS {
    PHYSIC_BODY_PART_PELVIS = 0,
    PHYSIC_BODY_PART_TORSO = 1,
    PHYSIC_BODY_PART_HEAD = 2,
    PHYSIC_BODY_PART_LF_HAND = 3,
    PHYSIC_BODY_PART_LF_ELBOW = 4,
    PHYSIC_BODY_PART_LF_KNEE = 5,
    PHYSIC_BODY_PART_LF_SHOULDER = 6,
    PHYSIC_BODY_PART_LF_FOOT = 7,
    PHYSIC_BODY_PART_RT_HAND = 8,
    PHYSIC_BODY_PART_RT_ELBOW = 9,
    PHYSIC_BODY_PART_RT_KNEE = 10,
    PHYSIC_BODY_PART_RT_SHOULDER = 11,
    PHYSIC_BODY_PART_RT_FOOT = 12,
    PHYSIC_BODY_PARTS_MAX = 13
};
enum _PHYSIC_GROUP_TYPE {
    GROUP_BREAK_TYPE = 0,
    GROUP_WALL_TYPE = 1
};
enum _PHYSIC_PARTICLE_EVENT {
    PHYSIC_PARTICLE_EVENT_BREAKING_OBJECT = 0,
    PHYSIC_PARTICLE_EVENT_MOVING_OBJECT = 1,
    PHYSIC_PARTICLE_EVENT_FALLING_OBJECT = 2,
    PHYSIC_PARTICLE_EVENT_BREAKING_GROUP = 3,
    PHYSIC_PARTICLE_EVENT_MOVING_GROUP = 4
};
enum _PHYSIC_SOUND_EVENT {
    PHYSIC_SOUND_EVENT_BREAKING_OBJECT = 0,
    PHYSIC_SOUND_EVENT_MOVING_OBJECT = 1,
    PHYSIC_SOUND_EVENT_FALLING_OBJECT = 2,
    PHYSIC_SOUND_EVENT_BREAKING_GROUP = 3,
    PHYSIC_SOUND_EVENT_MOVING_GROUP = 4
};
enum _PMEVAR_DEFINE {
    PMEVARD_VISIBLE_AREA1 = 1,
    PMEVARD_VISIBLE_AREA2 = 2,
    PMEVARD_VISIBLE_AREA3 = 4,
    PMEVARD_VISIBLE_AREA4 = 8,
    PMEVARD_VISIBLE_AREA5 = 16,
    PMEVARD_VISIBLE_AREA6 = 32,
    PMEVARD_VISIBLE_AREA7 = 64,
    PMEVARD_VISIBLE_AREA8 = 128,
    PMEVARD_VISIBLE_AREA9 = 256,
    PMEVARD_VISIBLE_PARENT = 512,
    PMEVARD_VISIBLE_SEETHRU = 1024,
    PMEVARD_VISIBLE_HIDDEN = 2048,
    PMEVARD_VISIBLE_FOGAREA3 = 4096,
    PMEVARD_VISIBLE_FOGAREA4 = 8192,
    PMEVARD_VISIBLE_CULLLOW = 16384,
    PMEVARD_VISIBLE_CULLHIGH = 32768,
    PMEVARD_VISIBLE_WALL = 65536,
    PMEVARD_VISIBLE_SEEINVIS = 131072,
    PMEVARD_VISIBLE_VISIBLE = 262144,
    PMEVARD_VISIBLE_COLLISION = 524288,
    PMEVARD_VISIBLE_COLLISIONVISIBLE = 1048576,
    PMEVARD_VISIBLE_COLLISIONMERGE1 = 2097152,
    PMEVARD_VISIBLE_COLLISIONMERGE2 = 4194304,
    PMEVARD_VISIBLE_COLLISIONMERGE3 = 8388608,
    PMEVARD_VISIBLE_COLLISIONMERGE4 = 16777216,
    PMEVARD_VISIBLE_COLLISIONMERGE5 = 33554432,
    PMEVARD_VISIBLE_COLLISIONMERGE6 = 67108864,
    PMEVARD_VISIBLE_CEILING = 134217728,
    PMEVARD_PHYSICS_MOVABLE = 1,
    PMEVARD_PHYSICS_BREAK1 = 2,
    PMEVARD_PHYSICS_BREAK2 = 4,
    PMEVARD_PHYSICS_BREAK3 = 8,
    PMEVARD_PHYSICS_BREAK4 = 16,
    PMEVARD_PHYSICS_DEPEND = 32,
    PMEVARD_PHYSICS_WEIGHT1 = 64,
    PMEVARD_PHYSICS_WEIGHT2 = 128,
    PMEVARD_PHYSICS_WEIGHT3 = 256,
    PMEVARD_PHYSICS_WEIGHT4 = 512,
    PMEVARD_PHYSICS_WALL = 1024,
    PMEVARD_PHYSICS_TRANSITIONBREAK = 2048,
    PMEVARD_PHYSICS_INTERACTIONBREAK = 4096,
    PMEVARD_PHYSICS_COLLIDE = 8192,
    PMEVARD_PHYSICS_BOXCOLLIDE = 16384,
    PMEVARD_PHYSICS_PCOLLIDE = 32768,
    PMEVARD_PHYSICS_HANGING = 65536,
    PMEVARD_PHYSICS_THROW = 131072,
    PMEVARD_PHYSICS_IGNOREIMPACTPOS = 262144,
    PMEVARD_PHYSICS_HIDDENCOLLIDE = 524288,
    PMEVARD_PHYSICS_BREAKCOLLIDE = 1048576,
    PMEVARD_PHYSICS_HIDEONBREAK = 2097152,
    PMEVARD_PHYSICS_SHOWONBREAK = 4194304,
    PMEVARD_PHYSICS_HIDEAFTERBREAK = 8388608,
    PMEVARD_PHYSICS_SHOWAFTERBREAK = 16777216,
    PMEVARD_PHYSICS_BREAKCOLLISIONBX = 33554432,
    PMEVARD_PHYSICS_BREAKCOLLISIONSP = 67108864,
    PMEVARD_PHYSICS_FADEAFTERBREAK = 134217728,
    PMEVARD_PHYSICS_NOIMPACTVEL = 268435456,
    PMEVARD_PHYSICS_COLAFTERBREAK = 536870912,
    PMEVARD_PHYSICS_SHADOW = 1073741824,
    PMEVARD_PARTICLES_STARTSON = 1,
    PMEVARD_PARTICLES_ANIMATE = 2,
    PMEVARD_PARTICLES_PART1 = 4,
    PMEVARD_PARTICLES_PART2 = 8,
    PMEVARD_PARTICLES_PART3 = 16,
    PMEVARD_PARTICLES_PART4 = 32,
    PMEVARD_PARTICLES_PART5 = 64,
    PMEVARD_PARTICLES_PART6 = 128,
    PMEVARD_PARTICLES_PART7 = 256,
    PMEVARD_PARTICLES_PART8 = 512,
    PMEVARD_PARTICLES_PART9 = 1024,
    PMEVARD_PARTICLES_PART10 = 2048,
    PMEVARD_PARTICLES_PART11 = 4096,
    PMEVARD_PARTICLES_PART12 = 8192,
    PMEVARD_PARTICLES_PART13 = 16384,
    PMEVARD_PARTICLES_PART14 = 32768,
    PMEVARD_PARTICLES_PART15 = 65536,
    PMEVARD_PARTICLES_PART16 = 131072,
    PMEVARD_PARTICLES_PART17 = 262144,
    PMEVARD_PARTICLES_PART18 = 524288,
    PMEVARD_PARTICLES_PART19 = 1048576,
    PMEVARD_PARTICLES_PART20 = 2097152,
    PMEVARD_PARTICLES_PART21 = 4194304,
    PMEVARD_PARTICLES_PART22 = 8388608,
    PMEVARD_PARTICLES_PART23 = 16777216,
    PMEVARD_PARTICLES_PART24 = 33554432,
    PMEVARD_PARTICLES_PART25 = 67108864,
    PMEVARD_PARTICLES_PART26 = 134217728,
    PMEVARD_PARTICLES_PART27 = 268435456,
    PMEVARD_PARTICLES_PART28 = 536870912,
    PMEVARD_PARTICLES_PART29 = 1073741824,
    PMEVARD_PARTICLES_PART30 = 2147483648,
    PMEVARD_PHYSICPARTICLES_ONBREAK = 1,
    PMEVARD_PHYSICPARTICLES_ONMOVE = 2,
    PMEVARD_PHYSICPARTICLES_ONFALL = 4,
    PMEVARD_PHYSICPARTICLES_GROUPBRK = 8,
    PMEVARD_PHYSICPARTICLES_GROUPMOV = 16,
    PMEVARD_PHYSICPARTICLES_PART1 = 32,
    PMEVARD_PHYSICPARTICLES_PART2 = 64,
    PMEVARD_PHYSICPARTICLES_PART3 = 128,
    PMEVARD_PHYSICPARTICLES_PART4 = 256,
    PMEVARD_PHYSICPARTICLES_PART5 = 512,
    PMEVARD_PHYSICPARTICLES_PART6 = 1024,
    PMEVARD_PHYSICPARTICLES_PART7 = 2048,
    PMEVARD_PHYSICPARTICLES_PART8 = 4096,
    PMEVARD_PHYSICPARTICLES_PART9 = 8192,
    PMEVARD_PHYSICPARTICLES_PART10 = 16384,
    PMEVARD_PHYSICPARTICLES_PART11 = 32768,
    PMEVARD_PHYSICPARTICLES_PART12 = 65536,
    PMEVARD_PHYSICPARTICLES_PART13 = 131072,
    PMEVARD_PHYSICPARTICLES_PART14 = 262144,
    PMEVARD_PHYSICPARTICLES_PART15 = 524288,
    PMEVARD_PHYSICPARTICLES_PART16 = 1048576,
    PMEVARD_PHYSICPARTICLES_PART17 = 2097152,
    PMEVARD_PHYSICPARTICLES_PART18 = 4194304,
    PMEVARD_PHYSICPARTICLES_PART19 = 8388608,
    PMEVARD_PHYSICPARTICLES_PART20 = 16777216,
    PMEVARD_PHYSICPARTICLES_PART21 = 33554432,
    PMEVARD_PHYSICPARTICLES_PART22 = 67108864,
    PMEVARD_PHYSICPARTICLES_PART23 = 134217728,
    PMEVARD_PHYSICPARTICLES_PART24 = 268435456,
    PMEVARD_PHYSICPARTICLES_PART25 = 536870912,
    PMEVARD_PHYSICPARTICLES_PART26 = 1073741824,
    PMEVARD_LIGHTS_STARTSON = 1,
    PMEVARD_LIGHTS_HALO1 = 2,
    PMEVARD_LIGHTS_HALO2 = 4,
    PMEVARD_LIGHTS_HALO3 = 8,
    PMEVARD_LIGHTS_ARENA = 16,
    PMEVARD_LIGHTS_CHAR = 32,
    PMEVARD_LIGHTS_STENCIL = 64,
    PMEVARD_LIGHTS_PSHADOW = 128,
    PMEVARD_LIGHTS_DSHADOW = 256,
    PMEVARD_LIGHTS_CONE = 512,
    PMEVARD_LIGHTS_GLOBAL = 1024,
    PMEVARD_SURFACE_METAL = 1,
    PMEVARD_SURFACE_WATER = 2,
    PMEVARD_SURFACE_GLASS = 4,
    PMEVARD_SURFACE_LAVA1 = 8,
    PMEVARD_SURFACE_LAVA2 = 16,
    PMEVARD_SURFACEDUST_DUST1 = 1,
    PMEVARD_SURFACEDUST_DUST2 = 2,
    PMEVARD_SURFACEDUST_DUST3 = 4,
    PMEVARD_SURFACEDUST_DUST4 = 8,
    PMEVARD_SURFACEDUST_DUST5 = 16,
    PMEVARD_SURFACEDUST_WATER1 = 32,
    PMEVARD_SURFACEDUST_WATER2 = 64,
    PMEVARD_SURFACEDUST_WATER3 = 128,
    PMEVARD_SURFACEDUST_WATER4 = 256,
    PMEVARD_SURFACEDUST_WATER5 = 512,
    PMEVARD_SURFACEDUST_LEAVES1 = 1024,
    PMEVARD_SURFACEDUST_LEAVES2 = 2048,
    PMEVARD_SURFACEDUST_GRASS1 = 4096,
    PMEVARD_SURFACEDUST_GRASS2 = 8192,
    PMEVARD_SURFACEDUST_GRASS3 = 16384,
    PMEVARD_SURFACEDUST_SAND1 = 32768,
    PMEVARD_SURFACEDUST_SAND2 = 65536,
    PMEVARD_SURFACEDUST_SAND3 = 131072,
    PMEVARD_SURFACEDUST_IGNORE = 262144,
    PMEVARD_AI_STARTSON = 1,
    PMEVARD_AI_AI1 = 2,
    PMEVARD_AI_AI2 = 4,
    PMEVARD_AI_AI3 = 8,
    PMEVARD_AI_AI4 = 16,
    PMEVARD_AI_AI5 = 32,
    PMEVARD_AI_AI6 = 64,
    PMEVARD_AI_AI7 = 128,
    PMEVARD_AI_AI8 = 256,
    PMEVARD_AI_AI9 = 512,
    PMEVARD_AI_AI10 = 1024,
    PMEVARD_AI_AI11 = 2048,
    PMEVARD_AI_AI12 = 4096,
    PMEVARD_AI_AI13 = 8192,
    PMEVARD_AI_AI14 = 16384,
    PMEVARD_AI_AI15 = 32768,
    PMEVARD_AI_AI16 = 65536,
    PMEVARD_AI_AI17 = 131072,
    PMEVARD_AI_AI18 = 262144,
    PMEVARD_AI_AI19 = 524288,
    PMEVARD_AI_AI20 = 1048576,
    PMEVARD_AI_AI21 = 2097152,
    PMEVARD_AI_AI22 = 4194304,
    PMEVARD_AI_AI23 = 8388608,
    PMEVARD_AI_AI24 = 16777216,
    PMEVARD_AI_AI25 = 33554432,
    PMEVARD_AI_AI26 = 67108864,
    PMEVARD_AI_AI27 = 134217728,
    PMEVARD_AI_AI28 = 268435456,
    PMEVARD_AI_AI29 = 536870912,
    PMEVARD_AI_AI30 = 1073741824,
    PMEVARD_AI_AI31 = 2147483648,
    PMEVARD_CHARACTERSTART_AREA1_P1 = 1,
    PMEVARD_CHARACTERSTART_AREA1_P2 = 2,
    PMEVARD_CHARACTERSTART_AREA2_P1 = 4,
    PMEVARD_CHARACTERSTART_AREA2_P2 = 8,
    PMEVARD_CHARACTERSTART_AREA3_P1 = 16,
    PMEVARD_CHARACTERSTART_AREA3_P2 = 32,
    PMEVARD_CHARACTERSTART_AREA4_P1 = 64,
    PMEVARD_CHARACTERSTART_AREA4_P2 = 128,
    PMEVARD_CHARACTERSTART_AREA5_P1 = 256,
    PMEVARD_CHARACTERSTART_AREA5_P2 = 512,
    PMEVARD_CHARACTERSTART_AREA6_P1 = 1024,
    PMEVARD_CHARACTERSTART_AREA6_P2 = 2048,
    PMEVARD_CHARACTERSTART_AREA7_P1 = 4096,
    PMEVARD_CHARACTERSTART_AREA7_P2 = 8192,
    PMEVARD_CHARACTERSTART_AREA8_P1 = 16384,
    PMEVARD_CHARACTERSTART_AREA8_P2 = 32768,
    PMEVARD_CHARACTERSTART_AREA9_P1 = 65536,
    PMEVARD_CHARACTERSTART_AREA9_P2 = 131072,
    PMEVARD_TEXTURE_NONEPERS = 1,
    PMEVARD_TEXTURE_DECAL = 2,
    PMEVARD_TEXTURE_DLIGHT = 4,
    PMEVARD_TEXTURE_BLUR = 8,
    PMEVARD_TEXTURE_NOMIP = 16,
    PMEVARD_TEXTURE_ADDITIVE = 32,
    PMEVARD_TEXTURE_SUBTRACT = 64,
    PMEVARD_TEXTURE_CAMINC = 128,
    PMEVARD_PHYSICSOUNDS_ONBREAK = 1,
    PMEVARD_PHYSICSOUNDS_ONMOVE = 2,
    PMEVARD_PHYSICSOUNDS_ONFALL = 4,
    PMEVARD_PHYSICSOUNDS_GROUPBRK = 8,
    PMEVARD_PHYSICSOUNDS_GROUPMOV = 16,
    PMEVARD_PHYSICSOUNDS_SOUND1 = 32,
    PMEVARD_PHYSICSOUNDS_SOUND2 = 64,
    PMEVARD_PHYSICSOUNDS_SOUND3 = 128,
    PMEVARD_PHYSICSOUNDS_SOUND4 = 256,
    PMEVARD_PHYSICSOUNDS_SOUND5 = 512,
    PMEVARD_PHYSICSOUNDS_SOUND6 = 1024,
    PMEVARD_PHYSICSOUNDS_SOUND7 = 2048,
    PMEVARD_PHYSICSOUNDS_SOUND8 = 4096,
    PMEVARD_PHYSICSOUNDS_SOUND9 = 8192,
    PMEVARD_PHYSICSOUNDS_SOUND10 = 16384,
    PMEVARD_PHYSICSOUNDS_SOUND11 = 32768,
    PMEVARD_PHYSICSOUNDS_SOUND12 = 65536,
    PMEVARD_PHYSICSOUNDS_SOUND13 = 131072,
    PMEVARD_PHYSICSOUNDS_SOUND14 = 262144,
    PMEVARD_PHYSICSOUNDS_SOUND15 = 524288,
    PMEVARD_PHYSICSOUNDS_SOUND16 = 1048576,
    PMEVARD_PHYSICSOUNDS_SOUND17 = 2097152,
    PMEVARD_PHYSICSOUNDS_SOUND18 = 4194304,
    PMEVARD_PHYSICSOUNDS_SOUND19 = 8388608,
    PMEVARD_PHYSICSOUNDS_SOUND20 = 16777216,
    PMEVARD_EVENTGROUP_STARTSON = 1,
    PMEVARD_EVENTGROUP_GROUP1 = 2,
    PMEVARD_EVENTGROUP_GROUP2 = 4,
    PMEVARD_EVENTGROUP_GROUP3 = 8,
    PMEVARD_EVENTGROUP_GROUP4 = 16,
    PMEVARD_EVENTGROUP_GROUP5 = 32,
    PMEVARD_EVENTGROUP_GROUP6 = 64,
    PMEVARD_EVENTGROUP_GROUP7 = 128,
    PMEVARD_EVENTGROUP_GROUP8 = 256,
    PMEVARD_EVENTGROUP_GROUP9 = 512,
    PMEVARD_EVENTGROUP_GROUP10 = 1024,
    PMEVARD_EVENTGROUP_GROUP11 = 2048,
    PMEVARD_EVENTGROUP_GROUP12 = 4096,
    PMEVARD_EVENTGROUP_GROUP13 = 8192,
    PMEVARD_EVENTGROUP_GROUP14 = 16384,
    PMEVARD_EVENTGROUP_GROUP15 = 32768,
    PMEVARD_EVENTGROUP_GROUP16 = 65536,
    PMEVARD_EVENTGROUP_GROUP17 = 131072,
    PMEVARD_EVENTGROUP_GROUP18 = 262144,
    PMEVARD_EVENTGROUP_GROUP19 = 524288,
    PMEVARD_EVENTGROUP_GROUP20 = 1048576,
    PMEVARD_EVENTGROUP_GROUP21 = 2097152,
    PMEVARD_EVENTGROUP_GROUP22 = 4194304,
    PMEVARD_EVENTGROUP_GROUP23 = 8388608,
    PMEVARD_EVENTGROUP_GROUP24 = 16777216,
    PMEVARD_EVENTGROUP_GROUP25 = 33554432,
    PMEVARD_EVENTGROUP_GROUP26 = 67108864,
    PMEVARD_EVENTGROUP_GROUP27 = 134217728,
    PMEVARD_EVENTGROUP_GROUP28 = 268435456,
    PMEVARD_EVENTGROUP_GROUP29 = 536870912,
    PMEVARD_EVENTGROUP_GROUP30 = 1073741824,
    PMEVARD_EVENTGROUP_GROUP31 = 2147483648,
    PMEVARD_EVENTTRIGGERFLAGS_ENABLED = 1,
    PMEVARD_EVENTTRIGGERFLAGS_ONP1 = 2,
    PMEVARD_EVENTTRIGGERFLAGS_ONP2 = 4,
    PMEVARD_EVENTTRIGGERFLAGS_ONP1OR2 = 8,
    PMEVARD_EVENTTRIGGERFLAGS_ONSPCANY = 16,
    PMEVARD_EVENTTRIGGERFLAGS_STARTSON = 32,
    PMEVARD_EVENTTRIGGERFLAGS_CAMERAZONE = 64,
    PMEVARD_EVENTTRIGGERFLAGS_RESETONEXIT = 128,
    PMEVARD_EVENTOBJECTFLAGS_SHOW = 1,
    PMEVARD_EVENTOBJECTFLAGS_HIDE = 2,
    PMEVARD_EVENTOBJECTFLAGS_ROTX = 4,
    PMEVARD_EVENTOBJECTFLAGS_ROTY = 8,
    PMEVARD_EVENTOBJECTFLAGS_ROTZ = 16,
    PMEVARD_EVENTOBJECTFLAGS_VELTIED = 32,
    PMEVARD_EVENTOBJECTFLAGS_VEL1 = 64,
    PMEVARD_EVENTOBJECTFLAGS_VEL2 = 128,
    PMEVARD_EVENTOBJECTFLAGS_VEL3 = 256,
    PMEVARD_EVENTOBJECTFLAGS_VEL4 = 512,
    PMEVARD_EVENTOBJECTFLAGS_ANIMSWCH = 1024,
    PMEVARD_EVENTOBJECTFLAGS_ANIMLOOP = 2048,
    PMEVARD_EVENTSPLINEFLAGS_TRANS = 1,
    PMEVARD_EVENTSPLINEFLAGS_LOOKAT = 2,
    PMEVARD_EVENTSPLINEFLAGS_ROLL = 4,
    PMEVARD_EVENTSPLINEFLAGS_LOOP = 8,
    PMEVARD_EVENTSPLINEFLAGS_DEBOUNCE = 16,
    PMEVARD_EVENTSPLINEFLAGS_ENDHIDE = 32,
    PMEVARD_EVENTSPLINEFLAGS_REACTIVE = 64,
    PMEVARD_EVENTSPLINEFLAGS_ENDSWTCH = 128,
    PMEVARD_EVENTSPLINEFLAGS_DELAY1 = 256,
    PMEVARD_EVENTSPLINEFLAGS_DELAY2 = 512,
    PMEVARD_EVENTSPLINEFLAGS_DELAY3 = 1024,
    PMEVARD_EVENTSPLINEFLAGS_DELAY4 = 2048,
    PMEVARD_EVENTSPLINEFLAGS_SPCOBJ1 = 4096,
    PMEVARD_EVENTSPLINEFLAGS_SPCOBJ2 = 8192,
    PMEVARD_EVENTSPLINEFLAGS_SPCOBJ3 = 16384,
    PMEVARD_EVENTSPLINEFLAGS_SPCOBJ4 = 32768,
    PMEVARD_EVENTSPLINEFLAGS_SPCOBJ5 = 65536,
    PMEVARD_EVENTSPLINEFLAGS_SPCOBJ6 = 131072,
    PMEVARD_EVENTSPLINEFLAGS_TIME1 = 262144,
    PMEVARD_EVENTSPLINEFLAGS_TIME2 = 524288,
    PMEVARD_EVENTSPLINEFLAGS_TIME3 = 1048576,
    PMEVARD_EVENTSPLINEFLAGS_TIME4 = 2097152,
    PMEVARD_EVENTSPLINEFLAGS_TIME5 = 4194304,
    PMEVARD_EVENTSPLINEFLAGS_TIME6 = 8388608,
    PMEVARD_EVENTSPLINEFLAGS_TIME7 = 16777216,
    PMEVARD_EVENTSPLINEFLAGS_TIME8 = 33554432,
    PMEVARD_EVENTSPLINEFLAGS_TIME9 = 67108864,
    PMEVARD_EVENTSPLINEFLAGS_TIME10 = 134217728,
    PMEVARD_EVENTSPLINEFLAGS_ROTY = 268435456,
    PMEVARD_EVENTEFFECTS_EFFECT1 = 1,
    PMEVARD_EVENTEFFECTS_EFFECT2 = 2,
    PMEVARD_EVENTEFFECTS_EFFECT3 = 4,
    PMEVARD_EVENTEFFECTS_EFFECT4 = 8,
    PMEVARD_EVENTEFFECTS_EFFECT5 = 16,
    PMEVARD_EVENTEFFECTS_EFFECT6 = 32,
    PMEVARD_EVENTEFFECTS_EFFECT7 = 64,
    PMEVARD_EVENTEFFECTS_EFFECT8 = 128,
    PMEVARD_SEETHRUGROUP_GROUP00 = 1,
    PMEVARD_SEETHRUGROUP_GROUP01 = 2,
    PMEVARD_SEETHRUGROUP_GROUP02 = 4,
    PMEVARD_SEETHRUGROUP_GROUP03 = 8,
    PMEVARD_SEETHRUGROUP_GROUP04 = 16,
    PMEVARD_SEETHRUGROUP_GROUP05 = 32,
    PMEVARD_SEETHRUGROUP_GROUP06 = 64,
    PMEVARD_SEETHRUGROUP_GROUP07 = 128,
    PMEVARD_SEETHRUGROUP_GROUP08 = 256,
    PMEVARD_SEETHRUGROUP_GROUP09 = 512,
    PMEVARD_SEETHRUGROUP_GROUP10 = 1024,
    PMEVARD_SEETHRUGROUP_GROUP11 = 2048,
    PMEVARD_SEETHRUGROUP_GROUP12 = 4096,
    PMEVARD_SEETHRUGROUP_GROUP13 = 8192,
    PMEVARD_SEETHRUGROUP_GROUP14 = 16384,
    PMEVARD_SEETHRUGROUP_GROUP15 = 32768,
    PMEVARD_SEETHRUGROUP_GROUP16 = 65536,
    PMEVARD_SEETHRUGROUP_GROUP17 = 131072,
    PMEVARD_SEETHRUGROUP_GROUP18 = 262144,
    PMEVARD_SEETHRUGROUP_GROUP19 = 524288,
    PMEVARD_SEETHRUGROUP_GROUP20 = 1048576,
    PMEVARD_SEETHRUGROUP_GROUP21 = 2097152,
    PMEVARD_SEETHRUGROUP_GROUP22 = 4194304,
    PMEVARD_SEETHRUGROUP_GROUP23 = 8388608,
    PMEVARD_SEETHRUGROUP_GROUP24 = 16777216,
    PMEVARD_SEETHRUGROUP_GROUP25 = 33554432,
    PMEVARD_SEETHRUGROUP_GROUP26 = 67108864,
    PMEVARD_SEETHRUGROUP_GROUP27 = 134217728,
    PMEVARD_SEETHRUGROUP_GROUP28 = 268435456,
    PMEVARD_SEETHRUGROUP_GROUP29 = 536870912,
    PMEVARD_SEETHRUGROUP_GROUP30 = 1073741824,
    PMEVARD_SEETHRUGROUP_GROUP31 = 2147483648,
    PMEVARD_OBJECTMAT_WOOD = 1,
    PMEVARD_OBJECTMAT_STONE = 2,
    PMEVARD_OBJECTMAT_CONCRETE = 4,
    PMEVARD_OBJECTMAT_METAL = 8,
    PMEVARD_OBJECTMAT_GLASS = 16,
    PMEVARD_OBJECTMAT_FOLIAGE = 32,
    PMEVARD_OBJECTMAT_PAPER = 64,
    PMEVARD_OBJECTMAT_GARBAGE = 128,
    PMEVARD_OBJECTMAT_CLOTH = 256,
    PMEVARD_SEETHRUGROUP2_GROUP32 = 1,
    PMEVARD_SEETHRUGROUP2_GROUP33 = 2,
    PMEVARD_SEETHRUGROUP2_GROUP34 = 4,
    PMEVARD_SEETHRUGROUP2_GROUP35 = 8,
    PMEVARD_SEETHRUGROUP2_GROUP36 = 16,
    PMEVARD_SEETHRUGROUP2_GROUP37 = 32,
    PMEVARD_SEETHRUGROUP2_GROUP38 = 64,
    PMEVARD_SEETHRUGROUP2_GROUP39 = 128,
    PMEVARD_SEETHRUGROUP2_GROUP40 = 256,
    PMEVARD_SEETHRUGROUP2_GROUP41 = 512,
    PMEVARD_SEETHRUGROUP2_GROUP42 = 1024,
    PMEVARD_SEETHRUGROUP2_GROUP43 = 2048,
    PMEVARD_SEETHRUGROUP2_GROUP44 = 4096,
    PMEVARD_SEETHRUGROUP2_GROUP45 = 8192,
    PMEVARD_SEETHRUGROUP2_GROUP46 = 16384,
    PMEVARD_SEETHRUGROUP2_GROUP47 = 32768,
    PMEVARD_SEETHRUGROUP2_GROUP48 = 65536,
    PMEVARD_SEETHRUGROUP2_GROUP49 = 131072,
    PMEVARD_SEETHRUGROUP2_GROUP50 = 262144,
    PMEVARD_SEETHRUGROUP2_GROUP51 = 524288,
    PMEVARD_SEETHRUGROUP2_GROUP52 = 1048576,
    PMEVARD_SEETHRUGROUP2_GROUP53 = 2097152,
    PMEVARD_SEETHRUGROUP2_GROUP54 = 4194304,
    PMEVARD_SEETHRUGROUP2_GROUP55 = 8388608,
    PMEVARD_SEETHRUGROUP2_GROUP56 = 16777216,
    PMEVARD_SEETHRUGROUP2_GROUP57 = 33554432,
    PMEVARD_SEETHRUGROUP2_GROUP58 = 67108864,
    PMEVARD_SEETHRUGROUP2_GROUP59 = 134217728,
    PMEVARD_SEETHRUGROUP2_GROUP60 = 268435456,
    PMEVARD_SEETHRUGROUP2_GROUP61 = 536870912,
    PMEVARD_SEETHRUGROUP2_GROUP62 = 1073741824,
    PMEVARD_SEETHRUGROUP2_GROUP63 = 2147483648,
    PMEVARD_SEETHRUGROUP3_GROUP64 = 1,
    PMEVARD_SEETHRUGROUP3_GROUP65 = 2,
    PMEVARD_SEETHRUGROUP3_GROUP66 = 4,
    PMEVARD_SEETHRUGROUP3_GROUP67 = 8,
    PMEVARD_SEETHRUGROUP3_GROUP68 = 16,
    PMEVARD_SEETHRUGROUP3_GROUP69 = 32,
    PMEVARD_SEETHRUGROUP3_GROUP70 = 64,
    PMEVARD_SEETHRUGROUP3_GROUP71 = 128,
    PMEVARD_SEETHRUGROUP3_GROUP72 = 256,
    PMEVARD_SEETHRUGROUP3_GROUP73 = 512,
    PMEVARD_SEETHRUGROUP3_GROUP74 = 1024,
    PMEVARD_SEETHRUGROUP3_GROUP75 = 2048,
    PMEVARD_SEETHRUGROUP3_GROUP76 = 4096,
    PMEVARD_SEETHRUGROUP3_GROUP77 = 8192,
    PMEVARD_SEETHRUGROUP3_GROUP78 = 16384,
    PMEVARD_SEETHRUGROUP3_GROUP79 = 32768,
    PMEVARD_SEETHRUGROUP3_GROUP80 = 65536,
    PMEVARD_SEETHRUGROUP3_GROUP81 = 131072,
    PMEVARD_SEETHRUGROUP3_GROUP82 = 262144,
    PMEVARD_SEETHRUGROUP3_GROUP83 = 524288,
    PMEVARD_SEETHRUGROUP3_GROUP84 = 1048576,
    PMEVARD_SEETHRUGROUP3_GROUP85 = 2097152,
    PMEVARD_SEETHRUGROUP3_GROUP86 = 4194304,
    PMEVARD_SEETHRUGROUP3_GROUP87 = 8388608,
    PMEVARD_SEETHRUGROUP3_GROUP88 = 16777216,
    PMEVARD_SEETHRUGROUP3_GROUP89 = 33554432,
    PMEVARD_SEETHRUGROUP3_GROUP90 = 67108864,
    PMEVARD_SEETHRUGROUP3_GROUP91 = 134217728,
    PMEVARD_SEETHRUGROUP3_GROUP92 = 268435456,
    PMEVARD_SEETHRUGROUP3_GROUP93 = 536870912,
    PMEVARD_SEETHRUGROUP3_GROUP94 = 1073741824,
    PMEVARD_SEETHRUGROUP3_GROUP95 = 2147483648,
    PMEVARD_RENDERFLAGS_CELSHADE = 1,
    PMEVARD_RENDERFLAGS_OUTLINE = 2,
    PMEVARD_RENDERFLAGS_FASTDYNAMICLIGHT = 4,
    PMEVARD_RENDERFLAGS_BESTDYNAMICLIGHT = 8,
    PMEVARD_RENDERFLAGS_SKYBOX = 16,
    PMEVARD_PLATFORMFLAGS_GENERAL = 1,
    PMEVARD_PLATFORMFLAGS_TRIANGLE = 2,
    PMEVARD_PLATFORMFLAGS_HANGABLE = 4,
    PMEVARD_PLATFORMFLAGS_BJUMP = 8,
    PMEVARD_PLATFORMFLAGS_TIGHTROPE = 16,
    PMEVARD_PLATFORMFLAGS_WALLRUN = 32,
    PMEVARD_CAMERAFLAGS_NOROTATION = 1,
    PMEVARD_CAMERAFLAGS_NOZROTATION = 2,
    PMEVARD_SPLINEFLAGS_BOUNDARY = 1,
    PMEVARD_SEETHRUGROUP4_GROUP96 = 1,
    PMEVARD_SEETHRUGROUP4_GROUP97 = 2,
    PMEVARD_SEETHRUGROUP4_GROUP98 = 4,
    PMEVARD_SEETHRUGROUP4_GROUP99 = 8,
    PMEVARD_SEETHRUGROUP4_GROUP100 = 16,
    PMEVARD_SEETHRUGROUP4_GROUP101 = 32,
    PMEVARD_SEETHRUGROUP4_GROUP102 = 64,
    PMEVARD_SEETHRUGROUP4_GROUP103 = 128,
    PMEVARD_SEETHRUGROUP4_GROUP104 = 256,
    PMEVARD_SEETHRUGROUP4_GROUP105 = 512,
    PMEVARD_SEETHRUGROUP4_GROUP106 = 1024,
    PMEVARD_SEETHRUGROUP4_GROUP107 = 2048,
    PMEVARD_SEETHRUGROUP4_GROUP108 = 4096,
    PMEVARD_SEETHRUGROUP4_GROUP109 = 8192,
    PMEVARD_SEETHRUGROUP4_GROUP110 = 16384,
    PMEVARD_SEETHRUGROUP4_GROUP111 = 32768,
    PMEVARD_SEETHRUGROUP4_GROUP112 = 65536,
    PMEVARD_SEETHRUGROUP4_GROUP113 = 131072,
    PMEVARD_SEETHRUGROUP4_GROUP114 = 262144,
    PMEVARD_SEETHRUGROUP4_GROUP115 = 524288,
    PMEVARD_SEETHRUGROUP4_GROUP116 = 1048576,
    PMEVARD_SEETHRUGROUP4_GROUP117 = 2097152,
    PMEVARD_SEETHRUGROUP4_GROUP118 = 4194304,
    PMEVARD_SEETHRUGROUP4_GROUP119 = 8388608,
    PMEVARD_SEETHRUGROUP4_GROUP120 = 16777216,
    PMEVARD_SEETHRUGROUP4_GROUP121 = 33554432,
    PMEVARD_SEETHRUGROUP4_GROUP122 = 67108864,
    PMEVARD_SEETHRUGROUP4_GROUP123 = 134217728,
    PMEVARD_SEETHRUGROUP4_GROUP124 = 268435456,
    PMEVARD_SEETHRUGROUP4_GROUP125 = 536870912,
    PMEVARD_SEETHRUGROUP4_GROUP126 = 1073741824,
    PMEVARD_SEETHRUGROUP4_GROUP127 = 2147483648,
    PMEVARD_OBJECTPICKUP_ONEHANDED = 1,
    PMEVARD_OBJECTPICKUP_TWOHANDED = 2,
    PMEVARD_SPAWNPOINT_BEHIND_OBJECT = 1,
    PMEVARD_SPAWNPOINT_FROM_WATER = 2,
    PMEVARD_SPAWNPOINT_BAMF = 4,
    PMEVARD_SPAWNPOINT_FROM_SKY = 8,
    PMEVARD_SPAWNPOINT_CLIMBING = 16,
    PMEVARD_SPAWNPOINT_FROM_GROUND = 32,
    PMEVARD_SPAWNPOINT_SPAWN_AND_WAIT = 64,
    PMEVARD_SPAWNPOINT_SPAWN_POINT = 128,
    PMEVARD_SPAWNTRIGGER_SPAWN_TRIGGER = 1
};
enum _PMEVAR_LABEL {
    PMEVAR_VISIBLE = 0,
    PMEVAR_PHYSICS = 1,
    PMEVAR_PARTICLES = 2,
    PMEVAR_PHYSICPARTICLES = 3,
    PMEVAR_LIGHTS = 4,
    PMEVAR_SURFACE = 5,
    PMEVAR_SURFACEDUST = 6,
    PMEVAR_AI = 7,
    PMEVAR_CHARACTERSTART = 8,
    PMEVAR_TEXTURE = 9,
    PMEVAR_PHYSICSOUNDS = 10,
    PMEVAR_EVENTGROUP = 11,
    PMEVAR_EVENTTRIGGERFLAGS = 12,
    PMEVAR_EVENTOBJECTFLAGS = 13,
    PMEVAR_EVENTSPLINEFLAGS = 14,
    PMEVAR_EVENTEFFECTS = 15,
    PMEVAR_SEETHRUGROUP = 16,
    PMEVAR_OBJECTMAT = 17,
    PMEVAR_SEETHRUGROUP2 = 18,
    PMEVAR_SEETHRUGROUP3 = 19,
    PMEVAR_RENDERFLAGS = 20,
    PMEVAR_PLATFORMFLAGS = 21,
    PMEVAR_CAMERAFLAGS = 22,
    PMEVAR_SPLINEFLAGS = 23,
    PMEVAR_SEETHRUGROUP4 = 24,
    PMEVAR_OBJECTPICKUP = 25,
    PMEVAR_SPAWNPOINT = 26,
    PMEVAR_SPAWNTRIGGER = 27,
    PMEVAR_TOTAL = 28
};
enum _PROJ_CTRL_FLGS {
    PROJ_CTRL_FLG_COLLISION = 1,
    PROJ_CTRL_FLG_XYZ_DIR = 2,
    PROJ_CTRL_FLG_XZ_DIR = 4,
    PROJ_CTRL_FLG_Y_DIR = 8,
    PROJ_CTRL_TRANSLATE = 16,
    PROJ_CTRL_TRANSLATE_OFF = 32,
    PROJ_CTRL_DESTROY_ON_COLLIDE = 64,
    PROJ_CTRL_CORRECT_GRAVITY = 128,
    PROJ_CTRL_COLLIDE_FLOOR = 256,
    PROJ_CTRL_PAD_Y = 512,
    PROJ_CTRL_PAD_Z = 1024,
    PROJ_CTRL_NO_DESTROY = 2048,
    PROJ_CTRL_DELAY_5_FRAMES = 4096
};
enum _PROJ_SPECIFIC_FLGS {
    PROJ_MODEL_ON = 1,
    PROJ_PARTICLES_ON = 2,
    PROJ_PARTICLES_OFFSET = 4,
    PROJ_PARTICLES_LIFETIME = 8,
    PROJ_USE_LIGHT = 16
};
enum _PSYLOCKE_FX {
    PSYLOCKE_FX_BLAR = 38
};
enum _PYRO_FX {
    PYRO_FX_BLAR = 38
};
enum _PhoenixFXMeshes {
    PHOENIX_MESH_BALL = 0,
    PHOENIX_MESH_RINGS = 1,
    PHOENIX_MESH_SHIELD = 2,
    PHOENIX_MESH_BIRD = 3,
    PHOENIX_MESH_FIRE_BASE = 4,
    PHOENIX_MESH_FIRE_MIDDLE = 5,
    PHOENIX_MESH_RIBBON_1 = 6,
    PHOENIX_MESH_RIBBON_2 = 7,
    PHOENIX_MESH_MOON_RING = 8,
    PHOENIX_MESH_BIG_BIRD = 9,
    PHOENIX_MESH_MAX = 10
};
enum _PhoenixParticles {
    PHOENIX_PARTICLE_INVISO_COLLISION = 0,
    PHOENIX_PARTICLE_BLANK = 1,
    PHOENIX_PARTICLE_FLAME_THROWER = 2,
    PHOENIX_PARTICLE_FLAME_GROUND = 3,
    PHOENIX_PARTICLE_TRANS_ENGULF = 4,
    PHOENIX_PARTICLE_COSMIC_ORB = 5,
    PHOENIX_PARTICLE_TRANS_ENGULF_SMALL = 6,
    PHOENIX_PARTICLE_TRANS_ENGULF_HOT = 7,
    PHOENIX_PARTICLE_SMOKE = 8,
    PHOENIX_PARTICLE_ENERGY_GLOBE = 9,
    PHOENIX_PARTICLE_COSMIC_SPHERE = 10,
    PHOENIX_PARTICLE_SHIELD_BUBBLE = 11,
    PHOENIX_PARTICLE_CONFUSION = 12,
    PHOENIX_PARTICLE_BIG_BIRD_FLAME = 13,
    PHOENIX_PARTICLE_COMET = 14,
    PHOENIX_PARTICLE_BURST = 15,
    PHOENIX_PARTICLE_SUCK = 16,
    PHOENIX_PARTICLE_ENGULF = 17,
    PHOENIX_PARTICLE_PSY_CONE = 18,
    PHOENIX_PARTICLE_BIRD_FLAME = 19,
    PHOENIX_PARTICLE_ENGULF_MED = 20,
    PHOENIX_PARTICLE_ENGULF_SMALL = 21,
    PHOENIX_PARTICLE_FIREBALL = 22,
    PHOENIX_PARTICLE_EXPLOSION = 23
};
enum _PsylockeFXMeshes {
    PSYLOCKE_MESH_MAX = 0
};
enum _PsylockeParticles {
    PSYLOCKE_PARTICLE_TEST_PSYCHIC_BURST = 1,
    PSYLOCKE_PARTICLE_TEST_PSYCHIC_SOURCE = 2,
    PSYLOCKE_PARTICLE_TEST_PSYCHIC_BURSTB = 3,
    PSYLOCKE_PARTICLE_TEST_SPARKS = 4,
    PSYLOCKE_PARTICLE_TEST_SPARKS_PINK = 5,
    PSYLOCKE_PARTICLE_TEST_PSYCHIC_SOURCEB = 6,
    PSYLOCKE_PARTICLE_G = 7,
    PSYLOCKE_PARTICLE_H = 8,
    PSYLOCKE_PARTICLE_I = 9,
    PSYLOCKE_PARTICLE_J = 10
};
enum _PyroFXMeshes {
    PYRO_MESH_MAX = 0
};
enum _PyroParticles {
    PYRO_PARTICLE_A = 1,
    PYRO_PARTICLE_B = 2,
    PYRO_PARTICLE_C = 3,
    PYRO_PARTICLE_D = 4,
    PYRO_PARTICLE_E = 5,
    PYRO_PARTICLE_F = 6,
    PYRO_PARTICLE_G = 7,
    PYRO_PARTICLE_H = 8,
    PYRO_PARTICLE_I = 9,
    PYRO_PARTICLE_J = 10
};
enum _ROGUE_FX {
    ROGUE_FX_BLAR = 38
};
enum _RogueFXMeshes {
    ROGUE_MESH_MAX = 0
};
enum _RogueParticles {
    ROGUE_PARTICLE_A = 1,
    ROGUE_PARTICLE_B = 2,
    ROGUE_PARTICLE_C = 3,
    ROGUE_PARTICLE_D = 4,
    ROGUE_PARTICLE_E = 5,
    ROGUE_PARTICLE_F = 6,
    ROGUE_PARTICLE_G = 7,
    ROGUE_PARTICLE_H = 8,
    ROGUE_PARTICLE_I = 9,
    ROGUE_PARTICLE_J = 10
};
enum _SABRETOOTH_FX {
    SABRETOOTH_FX_BLAR = 38
};
enum _SAVAGE_PARTICLE_EFFECT {
    SAVAGE_PARTICLE_WATERFALL_MIST = 0,
    SAVAGE_PARTICLE_WATER_SPLASH = 1,
    SAVAGE_PARTICLE_MIST = 2,
    SAVAGE_PARTICLE_WOOD_SPLINTERS = 3,
    SAVAGE_PARTICLE_LARGE_WATER_SPLASH = 4,
    SAVAGE_PARTICLE_SMALL_WATER_SPLASH = 5,
    SAVAGE_PARTICLE_SMALL_DUST = 6,
    SAVAGE_PARTICLE_VERY_SMALL_DUST = 7,
    SAVAGE_PARTICLE_BONES_BREAK = 8,
    SAVAGE_PARTICLE_FOG = 9,
    SAVAGE_PARTICLE_ROCK_BREAK = 10,
    SAVAGE_PARTICLE_TOTAL_COUNT = 11
};
enum _SENTINEL_A_FX {
    SENTINEL_A_FX_BLAR = 38
};
enum _SENTINEL_B_FX {
    SENTINEL_B_FX_BLAR = 38
};
enum _SHARED_FX {
    SHARED_FX_1ST = 38
};
enum _SPACE_PARTICLE_EFFECT {
    SPACE_PARTICLE_CONSOLE_BREAK = 0,
    SPACE_PARTICLE_CHAIR_BREAK = 1,
    SPACE_PARTICLE_GAS_TUBE_BREAK = 2,
    SPACE_PARTICLE_TUBE_SPARKS = 3,
    SPACE_PARTICLE_CONSOLE_SPARKS = 4,
    SPACE_PARTICLE_GAS_TUBE_POOF = 5,
    SPACE_PARTICLE_TOTAL_COUNT = 6
};
enum _SPECIAL_OBJ_TYPE {
    SPECIAL_OBJ_INVALID = 0,
    SPECIAL_OBJ_PED_1 = 1,
    SPECIAL_OBJ_PED_2 = 2,
    SPECIAL_OBJ_PED_3 = 3
};
enum _STORM_FX {
    STORM_FX_BLAR = 38
};
enum _SabretoothFXMeshes {
    SABRETO_MESH_COLUMN = 0,
    SABRETOOTH_MESH_MAX = 1
};
enum _SabretoothParticles {
    SABRETOOTH_PARTICLE_DUST_BALL = 1,
    SABRETOOTH_PARTICLE_DUST_CLOUD = 2,
    SABRETOOTH_PARTICLE_FLOOR_SUCK = 3,
    SABRETOOTH_PARTICLE_VERTICLE_SUCK = 4,
    SABRETOOTH_PARTICLE_GROUND_POUND = 5,
    SABRETOOTH_PARTICLE_MONK_SNOW = 6,
    SABRETOOTH_PARTICLE_MONK_ICE = 7,
    SABRETOOTH_PARTICLE_MONK_LARGE_ICE = 8,
    SABRETOOTH_PARTICLE_MONK_ICE_BLOCK = 9
};
enum _Sentinel_aFXMeshes {
    SENTINEL_A_MESH_MAX = 0
};
enum _Sentinel_aParticles {
    SENTINEL_A_PARTICLE_PHOTON_CORE = 1,
    SENTINEL_A_PARTICLE_PHOTON_TRAIL = 2,
    SENTINEL_A_PARTICLE_HIT_SPRITE = 3,
    SENTINEL_A_PARTICLE_D = 4,
    SENTINEL_A_PARTICLE_E = 5,
    SENTINEL_A_PARTICLE_F = 6,
    SENTINEL_A_PARTICLE_G = 7,
    SENTINEL_A_PARTICLE_H = 8,
    SENTINEL_A_PARTICLE_I = 9,
    SENTINEL_A_PARTICLE_J = 10
};
enum _Sentinel_bFXMeshes {
    SENTINB_MESH_BALL = 0,
    SENTINB_MESH_ORB = 1,
    SENTINB_MESH_SPIKE = 2,
    SENTINB_MESH_SHIELD = 3,
    SENTINEL_B_MESH_MAX = 4
};
enum _Sentinel_bParticles {
    SENTINEL_B_PARTICLE_INVISO_COLLISION = 0,
    SENTINEL_B_PARTICLE_PHOTON_CORE = 1,
    SENTINEL_B_PARTICLE_BEAM_CORE = 2,
    SENTINEL_B_PARTICLE_HIT_SPRITE = 3,
    SENTINEL_B_PARTICLE_SPARK_CORE = 4,
    SENTINEL_B_PARTICLE_PHOTON_BURN = 5,
    SENTINEL_B_PARTICLE_PHOTON_EXPLOSION = 6,
    SENTINEL_B_PARTICLE_PHOTON_BURST = 7,
    SENTINEL_B_PARTICLE_H = 8,
    SENTINEL_B_PARTICLE_I = 9,
    SENTINEL_B_PARTICLE_SWIRL_CORE = 10
};
enum _SharedParticles {
    SHARED_PARTICLE_1ST = 19
};
enum _SplineControllerResult {
    SPLINE_INVALID = -1,
    SPLINE_ACTIVE = 0,
    SPLINE_DEBOUNCED = 1,
    SPLINE_HIDDEN = 2,
    SPLINE_RESTARTED = 3,
    SPLINE_COMPLETE = 4
};
enum _StormFXMeshes {
    STORM_MESH_ORB = 0,
    STORM_MESH_PILLAR = 1,
    STORM_MESH_TORNADO = 2,
    STORM_MESH_MAX = 3
};
enum _StormParticles {
    STORM_PARTICLE_INVISO_COLLISION = 0,
    STORM_PARTICLE_HAND_GLOW = 1,
    STORM_PARTICLE_BEAM_SOURCE = 2,
    STORM_PARTICLE_LIGHTNING_FLARE = 3,
    STORM_PARTICLE_HIT_SPARK = 4,
    STORM_PARTICLE_DUST = 5,
    STORM_PARTICLE_BEAM_CORE = 6,
    STORM_PARTICLE_CLOUD = 7,
    STORM_PARTICLE_ORB_CORE = 8,
    STORM_PARTICLE_WIND_BLAST = 9,
    STORM_PARTICLE_WIND_SWIRL = 10,
    STORM_PARTICLE_HAIL_STORM = 11,
    STORM_PARTICLE_HIT_PARTICLE = 12
};
enum _TOAD_FX {
    TOAD_FX_LENSE_CRACK = 38
};
enum _ToadParticles {
    TOAD_PARTICLE_BLANK = 1,
    TOAD_PARTICLE_SPIT = 2,
    TOAD_PARTICLE_SALIVA = 3,
    TOAD_PARTICLE_FOOT_GLOW = 4,
    TOAD_PARTICLE_SPIT_HIT = 5,
    TOAD_PARTICLE_DUST_CLOUD = 6,
    TOAD_PARTICLE_SUPER_GLOW = 7,
    TOAD_PARTICLE_SUPER_CHARGE = 8,
    TOAD_PARTICLE_HIT_SPRITE_CENTER = 9,
    TOAD_PARTICLE_FOOT_GLOW2 = 10,
    TOAD_PARTICLE_STUN_SPIT = 11
};
enum _WOLVERINE_FX {
    WOLVERINE_FX_BLAR = 38
};
enum _WolverineFXMeshes {
    WOLVERINE_MESH_COLUMN = 0,
    WOLVERINE_MESH_MAX = 1
};
enum _WolverineParticles {
    WOLVERINE_PARTICLE_A = 1,
    WOLVERINE_PARTICLE_B = 2,
    WOLVERINE_PARTICLE_TEST_SPARKS = 3,
    WOLVERINE_PARTICLE_D = 4,
    WOLVERINE_PARTICLE_E = 5,
    WOLVERINE_PARTICLE_F = 6,
    WOLVERINE_PARTICLE_G = 7,
    WOLVERINE_PARTICLE_H = 8,
    WOLVERINE_PARTICLE_I = 9,
    WOLVERINE_PARTICLE_J = 10
};
enum _XMANSION_PARTICLE_EFFECT {
    XMANSION_PARTICLE_SMALL_DUST = 0,
    XMANSION_PARTICLE_BROWN_SPLINTERS = 1,
    XMANSION_PARTICLE_BENCH_SPLINTERS = 2,
    XMANSION_PARTICLE_CONSOLE_SPARKS = 3,
    XMANSION_PARTICLE_FIREPLACE_FIRE = 4,
    XMANSION_PARTICLE_GRASS = 5,
    XMANSION_PARTICLE_CANDLE_FLAME = 6,
    XMANSION_PARTICLE_FOUNTAIN_SPLASH = 7,
    XMANSION_PARTICLE_JET_STEAM = 8,
    XMANSION_PARTICLE_LEAVES_GREEN = 9,
    XMANSION_PARTICLE_EXPLOSION = 10,
    XMANSION_PARTICLE_VERY_SMALL_DUST = 11,
    XMANSION_PARTICLE_CHAIRS = 12,
    XMANSION_PARTICLE_VASE = 13,
    XMANSION_PARTICLE_LARGE_GLASS_BREAK = 14,
    XMANSION_PARTICLE_FOUNTAIN_SPLASH2 = 15,
    XMANSION_PARTICLE_CHALKBOARD_BREAK = 16,
    XMANSION_PARTICLE_LEAVES_CONSTANT = 17,
    XMANSION_PARTICLE_PLATFORM_STEAM = 18,
    XMANSION_PARTICLE_TOTAL_COUNT = 19
};
enum _X_PARTICLE_TYPE {
    PARTICLE_STANDARD = 0,
    PARTICLE_GLOBAL = 1,
    PARTICLE_HITSPRITE = 2
};
enum __fdlibm_version {
    __fdlibm_ieee = -1,
    __fdlibm_svid = 0,
    __fdlibm_xopen = 1,
    __fdlibm_posix = 2
};
enum eMcProcStatus {
    McCreateNone = 0,
    McCreateDir = 1,
    McCreateDefault = 2,
    McCreateGame = 3,
    McCreateWait = 4,
    McCreateDone = 5,
    McReadNone = 6,
    McReadChDir = 7,
    McReadOpen = 8,
    McReadData = 9,
    McReadDone = 10,
    McSaveNone = 11,
    McSaveChDir = 12,
    McSaveOpen = 13,
    McSaveData = 14,
    McSaveDone = 15,
    McSaveDefNone = 16,
    McOpenIconSys = 17,
    McWriteIconSys = 18,
    McCloseIconSys = 19,
    McOpenIcon = 20,
    McOpenIconSync = 21,
    McWriteIcon = 22,
    McCloseIcon = 23
};
enum eSPRITE_FLAG {
    NOTHING_SET = 0,
    POST_CHARACTER = 1,
    DONT_CHECK_ACTIVE = 2
};
enum eTexTypes_t {
    BMP_FILE = 0,
    TGA_FILE = 1,
    TIM_FILE = 2,
    TIM2_FILE = 3,
    PNG_FILE = 4,
    P2N_FILE = 5,
    WAD_FILE = 6
};
enum eTextureFlags {
    TEXTURE_RESIDENT = 0,
    TEXTURE_REMOVE = 1,
    TEXTURE_ESCHERSORT = 4
};
enum enBIS_CHARGE_TYPE {
    BIS_BLOCK = 0,
    BIS_HIT = 1,
    BIS_TAUNT = 2
};
enum enCON_HIDE {
    CON_UNHIDDEN = 0,
    CON_HIDDEN = 1
};
enum enEXIT_ASAP {
    IGM_EXIT_ASAP_NULL = 0,
    IGM_EXIT_ASAP_CHANGE_PLAYER = 1,
    IGM_EXIT_ASAP_CHANGE_OPPONENT = 2,
    IGM_EXIT_ASAP_CHANGE_ARENA = 3,
    IGM_EXIT_ASAP_RECORD_PLAYER = 4,
    IGM_EXIT_ASAP_RECORD_OPPONENT = 5,
    IGM_EXIT_ASAP_RECORD_PLAY_NORMAL = 6,
    IGM_EXIT_ASAP_RECORD_PLAY_REPEAT = 7,
    IGM_EXIT_ASAP_TO_MAIN_MENU = 8
};
enum enEX_POSITION_TYPE {
    EX_SPLINE = 0,
    EX_MAP_OBJECT = 1
};
enum enFLASH_TYPE {
    FL_128 = 128,
    FL_255 = 256
};
enum enIGM_LAST_PL_REC {
    IGM_LAST_PL_REC_NULL = 0,
    IGM_LAST_PL_REC_HUMAN = 1,
    IGM_LAST_PL_REC_DUMMY = 2
};
enum enIGM_PRACTICE_MENU {
    IGM_PRACTICE_MENU_NULL = -1,
    IGM_PRACTICE_MENU_MAIN = 0,
    IGM_PRACTICE_MENU_MOVES = 1,
    IGM_PRACTICE_MENU_OPTIONS = 2,
    IGM_PRACTICE_MENU_TOGGLE_MAIN = 3,
    IGM_PRACTICE_MENU_TOGGLE_PLAYER = 4,
    IGM_PRACTICE_MENU_TOGGLE_OPPONENT = 5,
    IGM_PRACTICE_MENU_TOGGLE_ARENA = 6,
    IGM_PRACTICE_MENU_TOGGLE_PLAYER_CONFIRM = 7,
    IGM_PRACTICE_MENU_TOGGLE_OPPONENT_CONFIRM = 8,
    IGM_PRACTICE_MENU_TOGGLE_ARENA_CONFIRM = 9,
    IGM_PRACTICE_MENU_RECORD = 10,
    IGM_LAST_PRACTICE_MENU = 11
};
enum enSCS_AVAILABLE {
    SCS_NOT_AVAILABLE = 0,
    SCS_AVAILABLE = 1
};
enum enSCS_PARTS {
    SCS_MAIN_PLATE = 0,
    SCS_SELECT_BOX = 1,
    SCS_FLASH = 2,
    SCS_MAX_PARTS = 3
};
enum enSCS_STEPS {
    SCS_NULL = 0,
    SCS_START = 1,
    SCS_SLIDE_IN = 2,
    SCS_SELECT = 3,
    SCS_CONFIRM = 4,
    SCS_SLIDE_OUT = 5,
    SCS_END = 6
};
enum enSTUN_REACTION {
    STUN_CHECK_FLOAT = 0,
    STUN_CHECK_COUNTER = 1,
    STUN_CLEAR_COUNTER = 2,
    STUN_CLEAR_STATE = 3
};
enum enWS_SIDE {
    WS_RIGHT = 0,
    WS_LEFT = 1,
    WS_CENTER = 2
};
enum enumMCForceFlags {
    MCFORCE_None = 0,
    MCFORCE_Overwrite = 1,
    MCFORCE_Format = 2
};
enum enumMCINI {
    MCINI_NoShareCtl = 0,
    MCINI_ShareCtl = 1
};
enum enumMCPORT {
    MCPORT_A = 0,
    MCPORT_B = 16
};
enum enumMCSYNC {
    MCSYNC_Wait = 0,
    MCSYNC_Check = 1
};
enum enumProcessTask {
    TASK_IDLE = -1,
    TASK_ACCEPT = 0,
    TASK_FORMAT = 1,
    TASK_DELETE = 2,
    TASK_GETHEADER = 3,
    TASK_CREATEFILE = 4,
    TASK_SAVEFILE = 5,
    TASK_READFILE = 6,
    TASK_EXIST = 7
};
enum land_tag {
    LAND_ON_FEET = 1,
    LAND_ON_BACK = 2,
    LAND_BOUNCE = 4,
    LAND_ROLL = 8,
    LAND_ROCKS = 16,
    LAND_SHOCKWAVE = 32,
    LAND_RIPPLE = 64
};
enum sceMpegCbType {
    sceMpegCbError = 0,
    sceMpegCbNodata = 1,
    sceMpegCbStopDMA = 2,
    sceMpegCbRestartDMA = 3,
    sceMpegCbBackground = 4,
    sceMpegCbTimeStamp = 5,
    sceMpegCbStr = 6
};
enum sceMpegStrType {
    sceMpegStrM2V = 0,
    sceMpegStrIPU = 1,
    sceMpegStrPCM = 2,
    sceMpegStrADPCM = 3,
    sceMpegStrDATA = 4
};
enum text_type {
    PTEXT_CHANGE_CHARACTERS = 1,
    PTEXT_CHANGE_CURRENT_MOVE = 2,
    PTEXT_OPPONENT_ACTION = 3,
    PTEXT_RESET_POSITION = 4,
    PTEXT_INFORMATION_DISPLAY = 5,
    PTEXT_RESUME = 6,
    PTEXT_QUIT = 7,
    PTEXT_HITS = 8,
    PTEXT_DAMAGE = 9,
    PTEXT_TOTAL = 10,
    PTEXT_ATTACK = 11,
    PTEXT_OFF = 12,
    PTEXT_PARTIAL = 13,
    PTEXT_FULL = 14,
    PTEXT_LOADING = 15,
    PTEXT_MAIN_HEADING = 16,
    PTEXT_SELECT_PLAYER_HEADING = 17,
    PTEXT_SELECT_OPPONENT_HEADING = 18,
    PTEXT_CHANGE_MOVE_HEADING = 19,
    PTEXT_OPPONENT_ACTION_HEADING = 20,
    PTEXT_INFORMATION_HEADING = 21,
    PTEXT_STATE = 22,
    PTEXT_BLOCK = 23,
    PTEXT_SDAMAGE = 24,
    PTEXT_FACING = 25,
    PTEXT_STANDING = 26,
    PTEXT_CROUCHING = 27,
    PTEXT_LYING = 28,
    PTEXT_CONTROLLER2 = 29,
    PTEXT_ATTACKING = 30,
    PTEXT_NO = 31,
    PTEXT_YES = 32,
    PTEXT_NON_COMBO = 33,
    PTEXT_NO_OPEN = 34,
    PTEXT_NORMAL = 35,
    PTEXT_DOUBLE = 36,
    PTEXT_HELP = 37,
    PTEXT_HELP2 = 38,
    PTEXT_HELP3 = 39,
    PTEXT_HELP_LEFT_RIGHT = 40
};
enum triggers {
    UNSET_TRIGGER = 0,
    ADSR_SOUND_TRIGGER = 1,
    AIR_COMBO_STARTER_TRIGGER = 2,
    ALTERNATE_NAVIGATION_TRIGGER = 3,
    ALTERNATE_STANCE_TRIGGER = 4,
    ALTERNATE_STANCE_MOVE_TRIGGER = 5,
    ARMOR_TRIGGER = 6,
    ATTACKER_FREEZE_TRIGGER = 7,
    BACK_HIT_TRIGGER = 8,
    BACKGROUND_TRIGGER = 9,
    BLOCK_TRIGGER = 10,
    BLOCK_DELAY_TRIGGER = 11,
    BLOCK_SHAKE_TRIGGER = 12,
    BLOCK_SOUND_TRIGGER = 13,
    BLOCK_TO_THROW_DELAY_TRIGGER = 14,
    BLUR_EFFECT_TRIGGER = 15,
    BREAK_GROUP_TRIGGER = 16,    // new in this release
    BREAK_OUT_TRIGGER = 17,
    CANNED_CAMERA_MIN_OFFSET_TRIGGER = 18,    // new in this release
    CANNED_CAMERA_MAX_OFFSET_TRIGGER = 19,    // new in this release
    CARD_THROW_TRIGGER = 20,
    COLLISION_ENABLE_TRIGGER = 21,    // new in this release
    COUNTER_STATE_TRIGGER = 22,
    COUNTER_ATTACKER_FREEZE_TRIGGER = 23,
    COUNTER_OPPONENT_FREEZE_TRIGGER = 24,
    COUNTER_UNINTERUPTABLE_TRIGGER = 25,
    COLLISION_RANGE_TRIGGER = 26,
    COLLISION_Y_RANGE_TRIGGER = 27,
    COUNTERHITABLE_TRIGGER2 = 28,
    DAMAGE_MULTIPLIER_TRIGGER = 29,
    DISABLE_BOUNDARY_TRIGGER = 30,
    DIZZY_DAMAGE_TRIGGER = 31,
    EFFECTS_SYSTEM_TRIGGER = 32,
    EMPATHY_TRIGGER = 33,
    END_OF_ROUND_FRAME_HOLD_TRIGGER = 34,
    FREEZE_MOVE_TRIGGER = 35,
    GEN_INTERRUPT_COUNT_TRIGGER = 36,
    GEN_INTERRUPT_DIST_TRIGGER = 37,
    GEN_INTERRUPT_GRAVITY_INIT_TRIGGER = 38,
    GEN_INTERRUPT_GRAVITY_STEP_TRIGGER = 39,
    GEN_INTERRUPT_GRAVITY_MAX_TRIGGER = 40,
    GEN_INTERRUPT_HEIGHT_TRIGGER = 41,
    GEN_INTERRUPT_HEIGHT_BODGE_TRIGGER = 42,
    GEN_INTERRUPT_STEPS_TRIGGER = 43,
    GEN_ATTACK_ANGLE_TRIGGER = 44,
    GEN_ATTACK_ANGLE_REACTION_ONLY_TRIGGER = 45,
    GEN_DISTANCE_TRIGGER = 46,
    GEN_FRAME_SKIP_TRIGGER = 47,
    GEN_GET_UP_TRIGGER = 48,
    GEN_GRAVITY_TRIGGER = 49,
    GEN_HITTEE_FREEZE_TRIGGER = 50,
    GEN_HITTER_FREEZE_TRIGGER = 51,
    GEN_LANDING_TRIGGER = 52,
    GEN_LINEAR_FRAME_SKIP_TRIGGER = 53,
    GEN_LINEAR_OPPONENT_FRAME_SKIP_TRIGGER = 54,
    GEN_LINEAR_OPPONENT_FRAME_SKIP2_TRIGGER = 55,
    GEN_OPPONENT_FRAME_SKIP_TRIGGER = 56,
    GEN_POSITION_RELATIVE_TRIGGER = 57,
    GEN_REACTION_TRIGGER = 58,
    GEN_SKIP_POST_ATTACK_TRIGGER = 59,
    GEN_SLIDE_TRIGGER = 60,
    GEN_SLIDE_STEPS_TRIGGER = 61,
    GEN_SLIDE_FRICTION_TRIGGER = 62,
    GEN_SNAP_TO_FACE_TRIGGER = 63,
    GEN_VY_TRIGGER = 64,
    GEN_Y_TRIGGER = 65,
    GEN_FLOAT_RECOVERY_TRIGGER = 66,
    GUARD_DAMAGE_TRIGGER = 67,
    GUARD_DAMAGE256_TRIGGER = 68,
    HAND_TRIGGER = 69,
    HARD_LINE_TRIGGER = 70,
    HARD_LINE_REACTION_TRIGGER = 71,
    HEALTH_TRIGGER = 72,
    HIDE_CHARACTER_TRIGGER = 73,    // new in this release
    HIDE_OPPONENT_TRIGGER = 74,
    HIDE_PART_TRIGGER = 75,
    HIT_CAMERA_TRIGGER = 76,
    NO_ADDED_GRAVITY_TRIGGER = 77,
    CAMERA_OFFSET_TRIGGER = 78,
    HIT_ON_TRIGGER = 79,
    HIT_OFF_TRIGGER = 80,
    HIT_POWER_TRIGGER = 81,
    HIT_POWER256_TRIGGER = 82,
    HIT_RANGE_TRIGGER = 83,
    HIT_RANGE_Y_TRIGGER = 84,
    HIT_RANGE_Z_TRIGGER = 85,
    HIT_SHAKE_TRIGGER = 86,
    HIT_SOUND_TRIGGER = 87,
    HIT_SPRITE_TRIGGER = 88,
    HIT_SPRITE_TYPE_TRIGGER = 89,
    HIT_TRANSITION_TRIGGER = 90,
    IDLE_BASE_TRIGGER = 91,
    IDLE_ALT_TRIGGER = 92,
    IDLE_LOOP_TRIGGER = 93,
    IN_AIR_TRIGGER = 94,
    INTERRUPT_WITH_JUMP_TRIGGER = 95,
    INTERACTION_TRIGGER = 96,
    JOY_SHOCK_TRIGGER = 97,
    JUMP_TRIGGER = 98,
    KILL_EMPATHY_TRIGGER = 99,    // new in this release
    KILL_PROJECTILE_SHIELD_TRIGGER = 100,    // new in this release
    KILL_MODEL_TRIGGER = 101,    // new in this release
    LAUNCH_TRIGGER = 102,
    LINK_TO_TRIGGER = 103,
    LANDING_TRIGGER = 104,
    LINE_OF_SIGHT_TRIGGER = 105,
    LOCK_HIT_SPRITE_TO_ATTACK_HEIGHT_TRIGGER = 106,
    LOOPED_SOUND_TRIGGER = 107,
    MAKE_GAME_FASTER_TRIGGER = 108,
    NIGHTCRAWLER_TRIGGER = 109,    // new in this release
    NO_DAMAGE_SCALING_TRIGGER = 110,    // new in this release
    NO_DEFAULT_HIT_SPRITE_TRIGGER = 111,
    NO_REACTION_COUNTER_TRIGGER = 112,
    NON_POSITIONAL_SOUND_TRIGGER = 113,    // new in this release
    ONLY_HIT_IN_AIR_TRIGGER = 114,    // new in this release
    OPPONENT_BREAK_OUT_TRIGGER = 115,
    OPPONENT_FREEZE_TRIGGER = 116,
    OPPONENT_HIT_SPRITE_TRIGGER = 117,
    PARTICLE_HIT_TRIGGER = 118,
    POSITION_PART_TRIGGER = 119,
    RANDOM_SOUND_TRIGGER = 120,
    RANDOM_VOICE_SOUND_TRIGGER = 121,    // new in this release
    REACTION_ROTATE_TRIGGER = 122,
    REVERSE_CONTROLS_TRIGGER = 123,
    SEX_SOUND_TRIGGER = 124,
    SHAKE_TRIGGER = 125,
    SKIP_TRIGGER = 126,
    SKIP_POST_ATTACK_TRIGGER = 127,
    SKIP_POST_ATTACK_TRIGGER2 = 128,
    SOUND_TRIGGER = 129,
    STD_HARD_HIT_TRIGGER = 130,
    STD_RAY_HIT_TRIGGER = 131,
    STD_REACTION_TWEEN_TRIGGER2 = 132,
    SUPER_DAMAGE_TRIGGER = 133,
    SUPERMETER_TRIGGER = 134,
    SUPERMETER256_TRIGGER = 135,
    SWAP_WEAPON_VISIBILITY_TRIGGER = 136,
    THROW_POWER_TRIGGER = 137,
    TWEEN_TRIGGER = 138,
    UNCOLLIDEABLE_TRIGGER = 139,
    UNINTERUPTABLE_TRIGGER = 140,
    UNINTERRUPTABLE_OVERRIDE_TRIGGER = 141,
    UNLINK_TRIGGER = 142,
    UNTHROWABLE_TRIGGER = 143,
    USE_CAMERA2_ON_FLIP_TRIGGER = 144,    // new in this release
    UNBLOCKABLE_TRIGGER = 145,    // new in this release
    VOICE_SOUND_TRIGGER = 146,    // new in this release
    XA_SOUND_TRIGGER = 147,
    Y_OFFSET_TRIGGER = 148,
    Y_OFFSET_ADJUST_TRIGGER = 149,
    CHARACTER_HEIGHT_OFFSET_TRIGGER = 150,
    CHARACTER_HEIGHT_THROW_OFFSET_TRIGGER = 151,    // new in this release
    SWAP_ANIMATION_TRIGGER = 152,
    ZOOM_IN_TRIGGER = 153,
    ZOOM_OUT_TRIGGER = 154,
    ENTER_FLY_TRIGGER = 155,
    EXIT_FLY_TRIGGER = 156,
    PROJECTILE_SHIELD_TRIGGER = 157,
    SUPER_LOCK_TRIGGER = 158,
    COMBO_HITS_TRIGGER = 159,
    DANGER_TRANSITION_TRIGGER = 160,
    FRAME_TRANSITION_TRIGGER = 161,
    ROTATE_ON_FRAME_TRIGGER = 162,
    ROGUE_STOLEN_POWER_TRIGGER = 163,
    GROUND_STATE_TRIGGER = 164,
    TECH_ROLL_TRIGGER = 165,
    RISING_ATTACK_TRIGGER = 166,
    NO_OPP_WALL_REACT_TRIGGER = 167,
    USE_OPPONENT_EFFECT_DATA_TRIGGER = 168,
    TR_BODY_PART_TRIGGER = 169,
    TR_BODY_PART_FLIP_TRIGGER = 170,
    TR_OFFSET_X_OUT_TRIGGER = 171,
    TR_OFFSET_Y_OUT_TRIGGER = 172,
    TR_OFFSET_Z_OUT_TRIGGER = 173,
    TR_OFFSET_X_INN_TRIGGER = 174,
    TR_OFFSET_Y_INN_TRIGGER = 175,
    TR_OFFSET_Z_INN_TRIGGER = 176,
    TR_ON_OFF_TRIGGER = 177,
    TR_DECAY_TRIGGER = 178,
    TR_TEXTURE_ID_TRIGGER = 179,
    TR_TEXTURE_STRETCH_TRIGGER = 180,
    TR_RGB_OUT_TRIGGER = 181,
    TR_RGB_INN_TRIGGER = 182,
    TR_SUB_CHAR_RGB_OUT_TRIGGER = 183,    // new in this release
    TR_SUB_CHAR_RGB_INN_TRIGGER = 184,    // new in this release
    PARTICLE_CREATE_TRIGGER = 185,
    PARTICLE_START_TRIGGER = 186,
    PARTICLE_STOP_TRIGGER = 187,
    PARTICLE_LINK_TRIGGER = 188,
    PARTICLE_KILL_TRIGGER = 189,
    PARTICLE_TARGET_TRIGGER = 190,
    PARTICLE_LABEL_TRIGGER = 191,
    PARTICLE_GETLABEL_TRIGGER = 192,
    PARTICLE_RESET_TRIGGER = 193,
    PARTICLE_DEFAULT_TRIGGER = 194,
    PARTICLE_LOADCHARACTER_TRIGGER = 195,
    PARTICLE_LOADMAP_TRIGGER = 196,
    PARTICLE_LOADGLOBAL_TRIGGER = 197,
    PARTICLE_ATTRIB_TEXTURE_TRIGGER = 198,
    PARTICLE_ATTRIB_LIFE_TRIGGER = 199,
    PARTICLE_ATTRIB_DELAY_TRIGGER = 200,
    PARTICLE_ATTRIB_MAX_TRIGGER = 201,
    PARTICLE_ATTRIB_MULTIPLE_TRIGGER = 202,
    PARTICLE_ATTRIB_STARTSIZE_TRIGGER = 203,
    PARTICLE_ATTRIB_ENDSIZE_TRIGGER = 204,
    PARTICLE_ATTRIB_SPEED_TRIGGER = 205,
    PARTICLE_ATTRIB_ROTSPEED_TRIGGER = 206,
    PARTICLE_ATTRIB_DEVANGLE_TRIGGER = 207,
    PARTICLE_ATTRIB_DEVFADE_TRIGGER = 208,
    PARTICLE_ATTRIB_DEVORIGIN_TRIGGER = 209,
    PARTICLE_ATTRIB_DEVSCALE_TRIGGER = 210,
    PARTICLE_ATTRIB_DEVSIZE_TRIGGER = 211,
    PARTICLE_ATTRIB_DEVSPEED_TRIGGER = 212,
    PARTICLE_ATTRIB_DEVLIFE_TRIGGER = 213,
    PARTICLE_ATTRIB_DEVROT_TRIGGER = 214,
    PARTICLE_ATTRIB_COLOR1_TRIGGER = 215,
    PARTICLE_ATTRIB_COLOR2_TRIGGER = 216,
    PARTICLE_ATTRIB_DEVDELAY_TRIGGER = 217,
    PARTICLE_ATTRIB_TEXEND_TRIGGER = 218,
    PARTICLE_ATTRIB_TEXANIM_TRIGGER = 219,
    PARTICLE_ATTRIB_FLAGS_TRIGGER = 220,
    PARTICLE_ATTRIB_ADDFLAGS_TRIGGER = 221,
    PARTICLE_ATTRIB_REMOVEFLAGS_TRIGGER = 222,
    PARTICLE_ATTRIB_GENFLAGS_TRIGGER = 223,
    PARTICLE_ATTRIB_ADDGENFLAGS_TRIGGER = 224,
    PARTICLE_ATTRIB_REMOVEGENFLAGS_TRIGGER = 225,
    PARTICLE_ATTRIB_LERPDELAY_TRIGGER = 226,
    PARTICLE_ATTRIB_EASEIN_TRIGGER = 227,
    PARTICLE_ATTRIB_WEIGHT_TRIGGER = 228,
    LAST_TRIGGER = 229
};
typedef int __int32_t;
typedef unsigned int __uint32_t;
typedef unsigned int size_t;
typedef unsigned long clock_t;
typedef long time_t;
struct tm {
    int tm_sec;                                     // 0x0
    int tm_min;                                     // 0x4
    int tm_hour;                                    // 0x8
    int tm_mday;                                    // 0xC
    int tm_mon;                                     // 0x10
    int tm_year;                                    // 0x14
    int tm_wday;                                    // 0x18
    int tm_yday;                                    // 0x1C
    int tm_isdst;                                   // 0x20
};    // 0x24 bytes
typedef __uint32_t ULong;
struct _glue {
    _glue *_next;                                   // 0x0
    int _niobs;                                     // 0x4
    __sFILE *_iobs;                                 // 0x8
};    // 0xC bytes
struct _Bigint {
    _Bigint *_next;                                 // 0x0
    int _k;                                         // 0x4
    int _maxwds;                                    // 0x8
    int _sign;                                      // 0xC
    int _wds;                                       // 0x10
    unsigned int _x[1];                             // 0x14
};    // 0x18 bytes
struct _atexit {
    _atexit *_next;                                 // 0x0
    int _ind;                                       // 0x4
    void (*_fns[32])();                             // 0x8
};    // 0x88 bytes
struct __sbuf {
    unsigned char *_base;                           // 0x0
    int _size;                                      // 0x4
};    // 0x8 bytes
typedef long _fpos_t;
struct __sFILE {
    unsigned char *_p;                              // 0x0
    int _r;                                         // 0x4
    int _w;                                         // 0x8
    short _flags;                                   // 0xC
    short _file;                                    // 0xE
    __sbuf _bf;                                     // 0x10
    int _lbfsize;                                   // 0x18
    void *_cookie;                                  // 0x1C
    int (*_read)();                                 // 0x20
    int (*_write)();                                // 0x24
    _fpos_t (*_seek)();                             // 0x28
    int (*_close)();                                // 0x2C
    __sbuf _ub;                                     // 0x30
    unsigned char *_up;                             // 0x38
    int _ur;                                        // 0x3C
    unsigned char _ubuf[3];                         // 0x40
    unsigned char _nbuf[1];                         // 0x43
    __sbuf _lb;                                     // 0x44
    int _blksize;                                   // 0x4C
    int _offset;                                    // 0x50
    _reent *_data;                                  // 0x54
};    // 0x58 bytes
struct _reent {
    int _errno;                                     // 0x0
    __sFILE *_stdin;                                // 0x4
    __sFILE *_stdout;                               // 0x8
    __sFILE *_stderr;                               // 0xC
    int _inc;                                       // 0x10
    char _emergency[25];                            // 0x14
    int _current_category;                          // 0x30
    char *_current_locale;                          // 0x34
    int __sdidinit;                                 // 0x38
    void (*__cleanup)();                            // 0x3C
    _Bigint *_result;                               // 0x40
    int _result_k;                                  // 0x44
    _Bigint *_p5s;                                  // 0x48
    _Bigint **_freelist;                            // 0x4C
    int _cvtlen;                                    // 0x50
    char *_cvtbuf;                                  // 0x54
    union {
        struct {
            unsigned int _rand_next;
            char *_strtok_last;
            char _asctime_buf[26];
            tm _localtime_buf;
            int _gamma_signgam;
        } _reent;
        struct {
            unsigned char *_nextf[30];
            unsigned int _nmalloc[30];
        } _unused;
    } _new;// 0x58
    struct _atexit *_atexit;                        // 0x148
    struct _atexit _atexit0;                        // 0x14C
    void (**_sig_func)();                           // 0x1D4
    _glue __sglue;                                  // 0x1D8
    __sFILE __sf[3];                                // 0x1E4
};    // 0x2EC bytes
typedef _fpos_t fpos_t;
typedef __sFILE FILE;
typedef unsigned char u_char;
typedef unsigned char uchar;
typedef unsigned short u_short;
typedef unsigned short ushort;
typedef unsigned int u_int;
typedef unsigned int uint;
typedef unsigned long u_long;
typedef unsigned long ulong;
struct sXYZf {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
};    // 0xC bytes
typedef sXYZf pxVecXYZf;
struct sXYZWf {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
    float w;                                        // 0xC
};    // 0x10 bytes
typedef sXYZWf pxVecXYZWf;
typedef struct {
    float vx;                                       // 0x0
    float vy;                                       // 0x4
    float vz;                                       // 0x8
    float v;                                        // 0xC
} FVECTOR;    // 0x10 bytes
typedef struct {
    float vx;                                       // 0x0
    float vy;                                       // 0x4
    float vz;                                       // 0x8
} FSVECTOR;    // 0xC bytes
struct structPXRect {
    short x;                                        // 0x0
    short y;                                        // 0x2
    short w;                                        // 0x4
    short h;                                        // 0x6
};    // 0x8 bytes
typedef structPXRect pxRect;
typedef int pxVec4i[4] __attribute__((aligned(16)));
typedef float pxVec4f[4] __attribute__((aligned(16)));
typedef float pxMatrix44[4][4] __attribute__((aligned(16)));
typedef float pxVector[4];
struct sce_stat {
    unsigned int st_mode;                           // 0x0
    unsigned int st_attr;                           // 0x4
    unsigned int st_size;                           // 0x8
    unsigned char st_ctime[8];                      // 0xC
    unsigned char st_atime[8];                      // 0x14
    unsigned char st_mtime[8];                      // 0x1C
    unsigned int st_hisize;                         // 0x24
    unsigned int st_private[6];                     // 0x28
};    // 0x40 bytes
struct sce_dirent {
    sce_stat d_stat;                                // 0x0
    char d_name[256];                               // 0x40
    void *d_private;                                // 0x140
};    // 0x144 bytes
typedef struct {
    unsigned int epc;                               // 0x0
    unsigned int gp;                                // 0x4
    unsigned int sp;                                // 0x8
    unsigned int dummy;                             // 0xC
} sceExecData;    // 0x10 bytes
typedef struct {
    int quot;                                       // 0x0
    int rem;                                        // 0x4
} div_t;    // 0x8 bytes
typedef struct {
    long quot;                                      // 0x0
    long rem;                                       // 0x8
} ldiv_t;    // 0x10 bytes
union __dmath {
    unsigned int i[2];
    double d;
};    // 0x8 bytes
struct __exception {
    int type;                                       // 0x0
    char *name;                                     // 0x4
    double arg1;                                    // 0x8
    double arg2;                                    // 0x10
    double retval;                                  // 0x18
    int err;                                        // 0x20
};    // 0x28 bytes
struct event_tag {
    short frame;                                    // 0x0
    short event;                                    // 0x2
    int pad;                                        // 0x4
    long value;                                     // 0x8
};    // 0x10 bytes
typedef event_tag event_type;
struct ai_combo_struct {
    short button;                                   // 0x0
    short delay;                                    // 0x2
};    // 0x4 bytes
struct anim_info_struct {
    int animation_number;                           // 0x0
    char hip_move;                                  // 0x4
    char flip;                                      // 0x5
    char start_flipped;                             // 0x6
    char inherit_flip_from_attack;                  // 0x7
    char uninteruptable;                            // 0x8
    char unthrowable;                               // 0x9
    char wall_to_fall;                              // 0xA
    char throw_guarantee;                           // 0xB
    char re_effect_block;                           // 0xC
    char down_time;                                 // 0xD
    char ai_temp;                                   // 0xE
    unsigned char pad;                              // 0xF
    char owner;                                     // 0x10
    char landing;                                   // 0x11
    char throw_tween_steps;                         // 0x12
    unsigned char shared_end_frame;                 // 0x13
    char shared_end_steps;                          // 0x14
    signed char shared_end_lock;                    // 0x15
    char shared_end_crouch_frame;                   // 0x16
    char shared_end_crouch_steps;                   // 0x17
    signed char shared_end_crouch_lock;             // 0x18
    signed char remultihit_delay;                   // 0x19
    char shared_end_flipped;                        // 0x1A
    char hit_on_frame;                              // 0x1B
    char hit_off_frame;                             // 0x1C
    unsigned char shared_end_fly_frame;             // 0x1D
    char shared_end_fly_steps;                      // 0x1E
    signed char shared_end_fly_lock;                // 0x1F
    char shared_end_fly_flipped;                    // 0x20
    char reaction_length;                           // 0x21
    short back_throw_anim;                          // 0x22
    short move_state;                               // 0x24
    short throw_rec_anim;                           // 0x26
    short natural_offset;                           // 0x28
    short natural_num;                              // 0x2A
    short throw_dist;                               // 0x2C
    short throw_frame;                              // 0x2E
    short throw_anim;                               // 0x30
    short throw_to_frame;                           // 0x32
    short self_down_time;                           // 0x34
    unsigned char world_anim;                       // 0x36
    unsigned char throw_no_tween;                   // 0x37
    short rotate;                                   // 0x38
    short height;                                   // 0x3A
    short range;                                    // 0x3C
    short turn_frame;                               // 0x3E
    short unblockable;                              // 0x40
    unsigned short flags;                           // 0x42
    char smi_level;                                 // 0x44
    unsigned char forge_info;                       // 0x45
    short power;                                    // 0x46
    short hard_line_f;                              // 0x48
    short attacking_part;                           // 0x4A
    short counter_high;                             // 0x4C
    short counter_low;                              // 0x4E
    short counter_punch;                            // 0x50
    short counter_kick;                             // 0x52
    short throw_dist2;                              // 0x54
    short throw_type;                               // 0x56
    short iY_Offset_f;                              // 0x58
    short iY_Offset_Adjust_f;                       // 0x5A
    char iNo_Added_Gravity_f;                       // 0x5C
    char interrupt_with_jump_f;    // our name      // 0x5D
    short attacker_freeze;    // our name           // 0x5E
};    // 0x60 bytes
struct struct_natural {
    short natural_from_frame1;                      // 0x0
    short natural_from_frame2;                      // 0x2
    short natural_to_anim;                          // 0x4
    char natural_delay;                             // 0x6
    char natural_continue_if_hit;                   // 0x7
    char natural_to_frame;                          // 0x8
    char natural_tween_steps;                       // 0x9
    char natural_flip;                              // 0xA
    signed char natural_locked_part;                // 0xB
};    // 0xC bytes
struct button_node_struct {
    short animation;                                // 0x0
    char cut_to_frame;                              // 0x2
    char tween_steps;                               // 0x3
    signed char foot;                               // 0x4
    unsigned char start_frame;                      // 0x5
    short flag;                                     // 0x6
    short end_frame;                                // 0x8
    short buffer_time;                              // 0xA
    unsigned int buttons;                           // 0xC
    unsigned short release_buttons;                 // 0x10
    unsigned short ignore_buttons;                  // 0x12
    short slide_distance;                           // 0x14
    short parent_p;                                 // 0x16
    button_node_struct *child_p;                    // 0x18
    button_node_struct *sibling_p;                  // 0x1C
};    // 0x20 bytes
typedef button_node_struct button_node_tag;
typedef struct {
    short dash_bk;                                  // 0x0
    short dash_ft;                                  // 0x2
    short walk_bk;                                  // 0x4
    short walk_ft;                                  // 0x6
    short step_lf;                                  // 0x8
    short step_rt;                                  // 0xA
    short walk_8_l;                                 // 0xC
    short walk_8_r;                                 // 0xE
    short walk_8_fr;                                // 0x10
    short walk_8_br;                                // 0x12
    short walk_8_fl;                                // 0x14
    short walk_8_bl;                                // 0x16
} NAVANIMS;    // 0x18 bytes
struct INITIALIZED_INFO_STRUCT {
    int number_of_animations;                       // 0x0
    int number_of_models;                           // 0x4
    int current_animation;                          // 0x8
    int new_animation;                              // 0xC
    int last_animations_size;                       // 0x10
};    // 0x14 bytes
typedef struct {
    short trigger;                                  // 0x0
    short frame;                                    // 0x2
    int pad;                                        // 0x4
    long value;                                     // 0x8
} TRIGGER_INFO;    // 0x10 bytes
typedef struct {
    unsigned short anim;                            // 0x0
    unsigned short chance;                          // 0x2
    unsigned short repeat;                          // 0x4
    unsigned short random;                          // 0x6
} IDLE_INFO_DEF;    // 0x8 bytes
struct sphere_tag {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
    float radius;                                   // 0xC
};    // 0x10 bytes
typedef struct {
    void *mem_ptr;                                  // 0x0
    int total_size;                                 // 0x4
    void *free;                                     // 0x8
    void *used;                                     // 0xC
    void *current;                                  // 0x10
    short size;                                     // 0x14
    short flags;                                    // 0x16
    int free_count;                                 // 0x18
    int used_count;                                 // 0x1C
    void (*destructor)(void *);                     // 0x20
} ARRAY_HEADER;    // 0x24 bytes
typedef struct {
    void *next;                                     // 0x0
    int free;                                       // 0x4
    int priority;                                   // 0x8
    void (*destructor)(void *);                     // 0xC
    int time;                                       // 0x10
} MEMBER_HEADER;    // 0x14 bytes
struct meshaniminfo_s {
    char nID;                                       // 0x0
    char nNumAnims;                                 // 0x1
    char nNumKeys;                                  // 0x2
    int nNumMatrixFrames;                           // 0x4
    int nNumVertexFrames;                           // 0x8
    short nFlags;                                   // 0xC
    meshanimkey_s *pMatrixKeys;                     // 0x10
};    // 0x14 bytes
typedef meshaniminfo_s meshaniminfo_t;
struct animcommand_s {
    unsigned char nFlags;                           // 0x0
    unsigned char nIndex;                           // 0x1
    void (*pCallback)();                            // 0x4
};    // 0x8 bytes
typedef animcommand_s animcommand_t;
struct meshanimkey_s {
    short nFrameNum;                                // 0x0
    u_short nFlags;                                 // 0x2
    float fTime;                                    // 0x4
    float vecPos[4];                                // 0x8
    float vecRot[4];                                // 0x18
    float vecScale[4];                              // 0x28
};    // 0x38 bytes
typedef meshanimkey_s meshanimkey_t;
struct ANIM_DEF_s {
    MEMBER_HEADER header;                           // 0x0
    meshaniminfo_t animinfo;                        // 0x14
};    // 0x28 bytes
typedef ANIM_DEF_s ANIM_DEF_t;
struct ANIM_ARRAY_DEF_s {
    ARRAY_HEADER header;                            // 0x0
    ANIM_DEF_t *anims;                              // 0x24
};    // 0x28 bytes
typedef ANIM_ARRAY_DEF_s ANIM_ARRAY_DEF_t;
typedef float spriteuv_t[2];
struct spriteinfo_s {
    char type;                                      // 0x0
    char used;                                      // 0x1
    short flags;                                    // 0x2
    short width;                                    // 0x4
    short height;                                   // 0x6
    short numframes;                                // 0x8
    int texnum;                                     // 0xC
    void *animdata_p;                               // 0x10
    short sSkew_Corner[4];                          // 0x14
    unsigned int pnColors[4];                       // 0x1C
    float pfSTs[4][2];                              // 0x2C
};    // 0x4C bytes
typedef spriteinfo_s spriteinfo_t;
struct OBJECT_ANIMATION_INFO_STRUCT {
    int animate_f;                                  // 0x0
    int frame;                                      // 0x4
    int current_animation;                          // 0x8
    int locked;                                     // 0xC
    int tween_f;                                    // 0x10
    int tween_steps_count;                          // 0x14
    int tween_step;                                 // 0x18
    int tween_current;                              // 0x1C
    int tween_to_frame;                             // 0x20
    int tween_to_animation;                         // 0x24
    int tween_to_flip;                              // 0x28
    int tween_start_f;                              // 0x2C
    int tween_from_current;                         // 0x30
    int newanim_f;                                  // 0x34
    int tween_to_move;                              // 0x38
    int foreign_anim_f;    // our name: the animation belongs to another character    // 0x3C
};    // 0x40 bytes
typedef struct {
    MEMBER_HEADER header;                           // 0x0
    int object_number;                              // 0x14
    int model_number;                               // 0x18
    char hidden_f;                                  // 0x1C
    char light_f;                                   // 0x1D
    char flipped_f;                                 // 0x1E
    unsigned int flags;                             // 0x20
    float x;                                        // 0x24
    float y;                                        // 0x28
    float z;                                        // 0x2C
    float prevx;                                    // 0x30
    float prevy;                                    // 0x34
    float prevz;                                    // 0x38
    short obj_gridx;                                // 0x3C
    short obj_gridz;                                // 0x3E
    float floor_height;                             // 0x40
    spriteinfo_t *spr_info;                         // 0x44
    float minbounds[4];                             // 0x48
    float maxbounds[4];                             // 0x58
    G_OBJECT_STRUCT *pLinkmain;                     // 0x68
    int linksub;                                    // 0x6C
    short lerptrack;                                // 0x70
    ANIM_DEF_t *pAnimTable;                         // 0x74
    float lerp;                                     // 0x78
    int lockFocusFrame;                             // 0x7C
    int focuslocked_f;                              // 0x80
    float lfx;                                      // 0x84
    float lfy;                                      // 0x88
    float lfz;                                      // 0x8C
    int nTex;                                       // 0x90
    int nTex2;                                      // 0x94
    void *pHitEffect;                               // 0x98
    void *pEffect;                                  // 0x9C
    float xr;                                       // 0xA0
    float yr;                                       // 0xA4
    float zr;                                       // 0xA8
    float xr2;                                      // 0xAC
    float yr2;                                      // 0xB0
    float zr2;                                      // 0xB4
    float xs;                                       // 0xB8
    float ys;                                       // 0xBC
    float zs;                                       // 0xC0
    float x_scn;                                    // 0xC4
    float y_scn;                                    // 0xC8
    float z_scn;                                    // 0xCC
    short width;                                    // 0xD0
    short height;                                   // 0xD2
    short sort_adjust;                              // 0xD4
    short alpha_type;                               // 0xD6
    float vx;                                       // 0xD8
    float vy;                                       // 0xDC
    float vz;                                       // 0xE0
    short red;                                      // 0xE4
    short green;                                    // 0xE6
    short blue;                                     // 0xE8
    short alpha;                                    // 0xEA
    OBJECT_ANIMATION_INFO_STRUCT animation_info;    // 0xEC
    float vxr;                                      // 0x12C
    float vyr;                                      // 0x130
    float vzr;                                      // 0x134
    float weight;                                   // 0x138
    float skid_mark;                                // 0x13C
    float gravity;                                  // 0x140
    float bounciness;                               // 0x144
    float weighted_side;                            // 0x148
    int timer;                                      // 0x14C
    char stable_f;                                  // 0x150
    char pinned_f;                                  // 0x151
    char grounded_f;                                // 0x152
    char immovable_f;                               // 0x153
    short gridsize;                                 // 0x154
    short sFlash_Active_f;                          // 0x156
    char collision_shape;                           // 0x158
    float sphereradius;                             // 0x15C
    char arena_sub_obj_f;                           // 0x160
    int arena_sub_obj_num;                          // 0x164
    short identifier;                               // 0x168
    void (*UpdateRoutine)();                        // 0x16C
    char warp_bg_f;                                 // 0x170
    char end_if_hit_f;                              // 0x171
    char face_camera_f;                             // 0x172
    char pad;                                       // 0x173
    float trans_offset[3];                          // 0x174
} tgt_Object_Type;    // 0x180 bytes
typedef _PHYSIC_BODY_PARTS PHYSIC_BODY_PARTS;
typedef _PHYSIC_PARTICLE_EVENT PHYSIC_PARTICLE_EVENT;
typedef _PHYSIC_SOUND_EVENT PHYSIC_SOUND_EVENT;
struct struct_light {
    int n_light_num;                                // 0x0
    int light_num;                                  // 0x4
    int n_ra;                                       // 0x8
    int ra;                                         // 0xC
    int n_ga;                                       // 0x10
    int ga;                                         // 0x14
    int n_ba;                                       // 0x18
    int ba;                                         // 0x1C
    int n_x1;                                       // 0x20
    int x1;                                         // 0x24
    int n_y1;                                       // 0x28
    int y1;                                         // 0x2C
    int n_z1;                                       // 0x30
    int z1;                                         // 0x34
    int n_r1;                                       // 0x38
    int r1;                                         // 0x3C
    int n_g1;                                       // 0x40
    int g1;                                         // 0x44
    int n_b1;                                       // 0x48
    int b1;                                         // 0x4C
    int n_x2;                                       // 0x50
    int x2;                                         // 0x54
    int n_y2;                                       // 0x58
    int y2;                                         // 0x5C
    int n_z2;                                       // 0x60
    int z2;                                         // 0x64
    int n_r2;                                       // 0x68
    int r2;                                         // 0x6C
    int n_g2;                                       // 0x70
    int g2;                                         // 0x74
    int n_b2;                                       // 0x78
    int b2;                                         // 0x7C
    int n_x3;                                       // 0x80
    int x3;                                         // 0x84
    int n_y3;                                       // 0x88
    int y3;                                         // 0x8C
    int n_z3;                                       // 0x90
    int z3;                                         // 0x94
    int n_r3;                                       // 0x98
    int r3;                                         // 0x9C
    int n_g3;                                       // 0xA0
    int g3;                                         // 0xA4
    int n_b3;                                       // 0xA8
    int b3;                                         // 0xAC
    int n_rfloor;                                   // 0xB0
    int rfloor;                                     // 0xB4
    int n_gfloor;                                   // 0xB8
    int gfloor;                                     // 0xBC
    int n_bfloor;                                   // 0xC0
    int bfloor;                                     // 0xC4
    int n_rsky;                                     // 0xC8
    int rsky;                                       // 0xCC
    int n_gsky;                                     // 0xD0
    int gsky;                                       // 0xD4
    int n_bsky;                                     // 0xD8
    int bsky;                                       // 0xDC
};    // 0xE0 bytes
struct struct_G_Flag {
    int resolution;                                 // 0x0
    int lock;                                       // 0x4
    int show_profile;                               // 0x8
    int NoRender;                                   // 0xC
    int Only_Render;                                // 0x10
    int Visibility;                                 // 0x14
    int UpdateHierarchy;                            // 0x18
    float sort_adjust;                              // 0x1C
    int TextureStream;                              // 0x20
    int StreamSelective;                            // 0x24
    int anti_alias;                                 // 0x28
    int inc_mip_l;                                  // 0x2C
    int inc_mip_log_k;                              // 0x30
    int mip_l;                                      // 0x34
    int mip_log_k;                                  // 0x38
    int level1_depth;                               // 0x3C
    int level2_depth;                               // 0x40
    int alpha_off;                                  // 0x44
    int visibility_freeze;                          // 0x48
    int turbo;                                      // 0x4C
    int Blur;                                       // 0x50
    struct {
        int on;
        int background;
        int find_nearest;
        int self;
        int special;
        int show;
        int stencil_clear;
        float sort_adjust;
        float stencil_sort_adjust;
        float special_sort_adjust;
    } Shadows;// 0x54
    struct {
        int SmallClip;
        int CompleteBoundsClip;
        int CompleteClips;
        int BlockingClipUpdate;
        int BlockingClipUse;
        int BlockingClipExtend;
        int PolyClip;
        int InBuildingClip;
        int Unclipped;
        int Polyclipped;
        int CharClip;
    } Clip;// 0x7C
    int fog_on;                                     // 0xA8
    int PrepareMatrixes;                            // 0xAC
    int UpdatePositions;                            // 0xB0
    int NonBlockVif;                                // 0xB4
    float Highlight;                                // 0xB8
    float Highlight2;                               // 0xBC
};    // 0xC0 bytes
struct SOBJECT_ANIMATION_INFO_STRUCT {
    int animate_f;                                  // 0x0
    int frame;                                      // 0x4
};    // 0x8 bytes
struct FLAGS_STRUCT {
    char flag1;                                     // 0x0
    char flag2;                                     // 0x1
    char flag3;                                     // 0x2
};    // 0x3 bytes
struct GS_OBJECT_STRUCT {
    MEMBER_HEADER header;                           // 0x0
    int object_number;                              // 0x14
    int model_number;                               // 0x18
    char hidden_f;                                  // 0x1C
    char light_f;                                   // 0x1D
    char flipped_f;                                 // 0x1E
    unsigned int flags;                             // 0x20
    float x;                                        // 0x24
    float y;                                        // 0x28
    float z;                                        // 0x2C
    float prevx;                                    // 0x30
    float prevy;                                    // 0x34
    float prevz;                                    // 0x38
    short obj_gridx;                                // 0x3C
    short obj_gridz;                                // 0x3E
    float floor_height;                             // 0x40
    spriteinfo_t *spr_info;                         // 0x44
    float minbounds[4];                             // 0x48
    float maxbounds[4];                             // 0x58
    G_OBJECT_STRUCT *pLinkmain;                     // 0x68
    int linksub;                                    // 0x6C
    short lerptrack;                                // 0x70
    ANIM_DEF_t *pAnimTable;                         // 0x74
    float lerp;                                     // 0x78
    int lockFocusFrame;                             // 0x7C
    int focuslocked_f;                              // 0x80
    float lfx;                                      // 0x84
    float lfy;                                      // 0x88
    float lfz;                                      // 0x8C
    int nTex;                                       // 0x90
    int nTex2;                                      // 0x94
    void *pHitEffect;                               // 0x98
    void *pEffect;                                  // 0x9C
    float xr;                                       // 0xA0
    float yr;                                       // 0xA4
    float zr;                                       // 0xA8
    float xr2;                                      // 0xAC
    float yr2;                                      // 0xB0
    float zr2;                                      // 0xB4
    float xs;                                       // 0xB8
    float ys;                                       // 0xBC
    float zs;                                       // 0xC0
    float x_scn;                                    // 0xC4
    float y_scn;                                    // 0xC8
    float z_scn;                                    // 0xCC
    short width;                                    // 0xD0
    short height;                                   // 0xD2
    short sort_adjust;                              // 0xD4
    short alpha_type;                               // 0xD6
    float vx;                                       // 0xD8
    float vy;                                       // 0xDC
    float vz;                                       // 0xE0
    short red;                                      // 0xE4
    short green;                                    // 0xE6
    short blue;                                     // 0xE8
    short alpha;                                    // 0xEA
    OBJECT_ANIMATION_INFO_STRUCT animation_info;    // 0xEC
    float vxr;                                      // 0x12C
    float vyr;                                      // 0x130
    float vzr;                                      // 0x134
    float weight;                                   // 0x138
    float skid_mark;                                // 0x13C
    float gravity;                                  // 0x140
    float bounciness;                               // 0x144
    float weighted_side;                            // 0x148
    int timer;                                      // 0x14C
    char stable_f;                                  // 0x150
    char pinned_f;                                  // 0x151
    char grounded_f;                                // 0x152
    char immovable_f;                               // 0x153
    short gridsize;                                 // 0x154
    short sFlash_Active_f;                          // 0x156
    char collision_shape;                           // 0x158
    float sphereradius;                             // 0x15C
    char arena_sub_obj_f;                           // 0x160
    int arena_sub_obj_num;                          // 0x164
    short identifier;                               // 0x168
    void (*UpdateRoutine)(GS_OBJECT_STRUCT *);      // 0x16C
    char warp_bg_f;                                 // 0x170
    char end_if_hit_f;                              // 0x171
    char face_camera_f;                             // 0x172
    char pad;                                       // 0x173
    float trans_offset[3];                          // 0x174
};    // 0x180 bytes
typedef GS_OBJECT_STRUCT GS_Object_Type;
struct G_OBJECT_STRUCT {
    MEMBER_HEADER header;                           // 0x0
    int object_number;                              // 0x14
    int model_number;                               // 0x18
    char hidden_f;                                  // 0x1C
    char light_f;                                   // 0x1D
    char flipped_f;                                 // 0x1E
    unsigned int flags;                             // 0x20
    float x;                                        // 0x24
    float y;                                        // 0x28
    float z;                                        // 0x2C
    float prevx;                                    // 0x30
    float prevy;                                    // 0x34
    float prevz;                                    // 0x38
    short obj_gridx;                                // 0x3C
    short obj_gridz;                                // 0x3E
    float floor_height;                             // 0x40
    spriteinfo_t *spr_info;                         // 0x44
    float minbounds[4];                             // 0x48
    float maxbounds[4];                             // 0x58
    G_OBJECT_STRUCT *pLinkmain;                     // 0x68
    int linksub;                                    // 0x6C
    short lerptrack;                                // 0x70
    ANIM_DEF_t *pAnimTable;                         // 0x74
    float lerp;                                     // 0x78
    int lockFocusFrame;                             // 0x7C
    int focuslocked_f;                              // 0x80
    float lfx;                                      // 0x84
    float lfy;                                      // 0x88
    float lfz;                                      // 0x8C
    int nTex;                                       // 0x90
    int nTex2;                                      // 0x94
    void *pHitEffect;                               // 0x98
    void *pEffect;                                  // 0x9C
    float xr;                                       // 0xA0
    float yr;                                       // 0xA4
    float zr;                                       // 0xA8
    float xr2;                                      // 0xAC
    float yr2;                                      // 0xB0
    float zr2;                                      // 0xB4
    float xs;                                       // 0xB8
    float ys;                                       // 0xBC
    float zs;                                       // 0xC0
    float x_scn;                                    // 0xC4
    float y_scn;                                    // 0xC8
    float z_scn;                                    // 0xCC
    short width;                                    // 0xD0
    short height;                                   // 0xD2
    short sort_adjust;                              // 0xD4
    short alpha_type;                               // 0xD6
    float vx;                                       // 0xD8
    float vy;                                       // 0xDC
    float vz;                                       // 0xE0
    short red;                                      // 0xE4
    short green;                                    // 0xE6
    short blue;                                     // 0xE8
    short alpha;                                    // 0xEA
    OBJECT_ANIMATION_INFO_STRUCT animation_info;    // 0xEC
    float vxr;                                      // 0x12C
    float vyr;                                      // 0x130
    float vzr;                                      // 0x134
    float weight;                                   // 0x138
    float skid_mark;                                // 0x13C
    float gravity;                                  // 0x140
    float bounciness;                               // 0x144
    float weighted_side;                            // 0x148
    int timer;                                      // 0x14C
    char stable_f;                                  // 0x150
    char pinned_f;                                  // 0x151
    char grounded_f;                                // 0x152
    char immovable_f;                               // 0x153
    short gridsize;                                 // 0x154
    short sFlash_Active_f;                          // 0x156
    char collision_shape;                           // 0x158
    float sphereradius;                             // 0x15C
    char arena_sub_obj_f;                           // 0x160
    int arena_sub_obj_num;                          // 0x164
    short identifier;                               // 0x168
    void (*UpdateRoutine)();                        // 0x16C
    char warp_bg_f;                                 // 0x170
    char end_if_hit_f;                              // 0x171
    char face_camera_f;                             // 0x172
    char pad;                                       // 0x173
    float trans_offset[3];                          // 0x174
    int button_match_count;                         // 0x180
    int button_play_count;                          // 0x184
    int time_of_last_endwalk;                       // 0x188
    int time_of_last_walk;                          // 0x18C
    int time_of_previous_walk;                      // 0x190
    int time_of_nonwalk;                            // 0x194
    int time_of_last_nonwalk;                       // 0x198
    int state;                                      // 0x19C
    int stored_state;                               // 0x1A0
    int pre_hit_state;                              // 0x1A4
    int pre_hit_move;                               // 0x1A8
    int current_animation_state;                    // 0x1AC
    int body_part_attacking;                        // 0x1B0
    button_node_tag *base_button_node_p;            // 0x1B4
    button_node_tag *current_button_node_p;         // 0x1B8
    button_node_tag *crouch_button_node_p;          // 0x1BC
    button_node_tag *run_button_node_p;             // 0x1C0
    button_node_tag *jump_button_node_p;            // 0x1C4
    button_node_tag *ground_button_node_p;          // 0x1C8
    button_node_tag *stored_node_p;                 // 0x1CC
    button_node_tag *stored_cnode_p;                // 0x1D0
    struct_natural *natural_p;                      // 0x1D4
    int changed_buttons;                            // 0x1D8
    int current_buttons_down;                       // 0x1DC
    int current_buttons_up;                         // 0x1E0
    int current_buttons_still;                      // 0x1E4
    int padd;                                       // 0x1E8
    int last_all_buttons;                           // 0x1EC
    int last_abs_buttons;                           // 0x1F0
    int last_buttons;                               // 0x1F4
    int last_block_padd;                            // 0x1F8
    int last_default_padd;                          // 0x1FC
    int stored_animation;                           // 0x200
    int stored_last_buttons;                        // 0x204
    int padd_down_time;                             // 0x208
    int padd_backward_l_time;                       // 0x20C
    int padd_backward_time;                         // 0x210
    int last_padd_down_time;                        // 0x214
    int last_padd_backward_l_time;                  // 0x218
    int last_padd_backward_time;                    // 0x21C
    int learn_throw;                                // 0x220
    int learn_counter;                              // 0x224
    int learn_crouch;                               // 0x228
    int learn_uncrouch;                             // 0x22C
    int learn_dash;                                 // 0x230
    int learn_attack;                               // 0x234
    int learn_timed_attack;                         // 0x238
    int intelligence_throw;                         // 0x23C
    int intelligence_counter;                       // 0x240
    int intelligence_crouch;                        // 0x244
    int test_state;                                 // 0x248
    int human_f;                                    // 0x24C
    int difficulty;                                 // 0x250
    int intelligence;                               // 0x254
    int learning;                                   // 0x258
    int aggression;                                 // 0x25C
    int personality;                                // 0x260
    int speed;                                      // 0x264
    int last_was_blocked_count;                     // 0x268
    short yr_requested;                             // 0x26C
    short last_abs_dir;                             // 0x26E
    short last_dash_yr;                             // 0x270
    short last_walk_yr;                             // 0x272
    short last_b_f_l_r_dir;                         // 0x274
    short last_tap_dir;                             // 0x276
    short last_dir_requested;                       // 0x278
    short reaction_rotate;                          // 0x27A
    short tween_to_throw_reaction;                  // 0x27C
    short throw_anim;                               // 0x27E
    short gen_distance[8][17];                      // 0x280
    short gen_position_relative_f[8][17];           // 0x390
    short gen_fly_h[8][17];                         // 0x4A0
    short gen_fly_v[8][17];                         // 0x5B0
    short gen_fly_g[8][17];                         // 0x6C0
    short gen_hardhit[8][17];                       // 0x7D0
    short gen_rayhit[8][17];                        // 0x8E0
    int gen_reaction_required[8][17];               // 0x9F0
    short gen_reaction_tween1[8][17];               // 0xC10
    short gen_reaction_tween2[8][17];               // 0xD20
    short gen_slide[8][17];                         // 0xE30
    short gen_slide_friction[8][17];                // 0xF40
    short gen_slide_steps[8][17];                   // 0x1050
    short gen_float_recovery[8][17];                // 0x1160
    char gen_attack_angle_reaction_only[8][17];     // 0x1270
    short gen_attack_angle[8][17];                  // 0x12F8
    long gen_hitter_freeze[8][17];                  // 0x1408
    long gen_hittee_freeze[8][17];                  // 0x1848
    short gen_landing_required[8][17];              // 0x1C88
    short gen_get_up_required[8][17];               // 0x1D98
    short gen_transition_required[8][17];           // 0x1EA8
    char gen_snap_to_face[8][17];                   // 0x1FB8
    int gen_end;                                    // 0x2040
    char in_air_f;                                  // 0x2044
    char std_hardhit;                               // 0x2045
    short std_rayhit;                               // 0x2046
    short std_reaction_tween1;                      // 0x2048
    short std_reaction_tween2;                      // 0x204A
    short std_reaction_required;                    // 0x204C
    short std_reaction_opp_continuation;            // 0x204E
    short std_reaction_continuation;                // 0x2050
    short slide_friction;                           // 0x2052
    short tween_accel;                              // 0x2054
    short has_hit;                                  // 0x2056
    short has_blocked;                              // 0x2058
    short has_been_hit_times;                       // 0x205A
    short recent_hits;                              // 0x205C
    short skin_fade;                                // 0x205E
    short tween_lock_part;                          // 0x2060
    short facing_lock_f;                            // 0x2062
    short character_type;                           // 0x2064
    short character_sub_type;                       // 0x2066
    short last_nearest_player;                      // 0x2068
    short last_nearest_count;                       // 0x206A
    short last_time_active_padd;                    // 0x206C
    short trail;                                    // 0x206E
    short trail_depth;                              // 0x2070
    MOVE_ENUM current_move;                         // 0x2074
    MOVE_ENUM current_move2;                        // 0x2078
    short trigger_index;                            // 0x207C
    short thrower;                                  // 0x207E
    short throwee;                                  // 0x2080
    short attempt_throwee;                          // 0x2082
    short throw_hld_hitee;                          // 0x2084
    short throw_hld_hitter;                         // 0x2086
    short rol_count;                                // 0x2088
    short combo_ind_record;                         // 0x208A
    short combo_ind_play;                           // 0x208C
    short combo_record_ahead;                       // 0x208E
    short current_buttons_level;                    // 0x2090
    short stored_node_level;                        // 0x2092
    short stored_animation_count;                   // 0x2094
    short Number_of_Lmbs;                           // 0x2096
    unsigned char counter_f;                        // 0x2098
    unsigned char counter_count;                    // 0x2099
    char after_counter_count;                       // 0x209A
    char block_counter_count;                       // 0x209B
    char attack_to_block_delay;                     // 0x209C
    char no_counter_anim_f;                         // 0x209D
    short killer_f;                                 // 0x209E
    short has_been_hit_cnt;                         // 0x20A0
    short hld_hit;                                  // 0x20A2
    short hold_frame_cnt;                           // 0x20A4
    short fall_gravity;                             // 0x20A6
    short fall_grav_bodge;                          // 0x20A8
    short last_hit_opp_count;                       // 0x20AA
    short last_hittee;                              // 0x20AC
    MOVE_ENUM last_hittee_move;                     // 0x20B0
    short last_hit_by;                              // 0x20B4
    short last_hit_count;                           // 0x20B6
    short last_hit_with;                            // 0x20B8
    short exit_hold_cnt;                            // 0x20BA
    short jump_reaction_len;                        // 0x20BC
    MOVE_ENUM reaction_move2;                       // 0x20C0
    short reaction_tween1;                          // 0x20C4
    short reaction_tween2;                          // 0x20C6
    short reaction_delay;                           // 0x20C8
    short no_move_slide_reset;                      // 0x20CA
    MOVE_ENUM previous_move;                        // 0x20CC
    short guard_damage;                             // 0x20D0
    short hit_damage;                               // 0x20D2
    int hitter_freeze;                              // 0x20D4
    int hitter_freeze2;                             // 0x20D8
    int hittee_freeze;                              // 0x20DC
    int hittee_freeze2;                             // 0x20E0
    short slide_delay;                              // 0x20E4
    short fall_delay;                               // 0x20E6
    short sPause_Controller_f;                      // 0x20E8
    short slide_steps;                              // 0x20EA
    short floating;                                 // 0x20EC
    short ai_chase_count;                           // 0x20EE
    short ai_retreat_delay;                         // 0x20F0
    short ai_dist;                                  // 0x20F2
    short ai_dist_lie;                              // 0x20F4
    float fCeiling_Height;                          // 0x20F8
    short sDef_Landing_f;                           // 0x20FC
    short sDef_Get_Up_f;                            // 0x20FE
    short sSuper_Lock_Value;                        // 0x2100
    short sSuper_Lock_Timer;                        // 0x2102
    short sPS_Count;                                // 0x2104
    short sPS_Anim_Count;    // our name: how long the animation shows the shield    // 0x2106
    short Transition_On_Frame_f;                    // 0x2108
    short sRotate_On_Frame;                         // 0x210A
    unsigned char iGround_React_f;                  // 0x210C
    unsigned char opp_ground_react_f;    // our name: the opponent's iGround_React_f when they were hit    // 0x210D
    bool bTech_Roll_f;                              // 0x2110
    bool bRising_Attack_f;                          // 0x2114
    bool bNo_Opp_Wall_React_f;                      // 0x2118
    short sUse_Opp_Effect_Data;                     // 0x211C
    int cont_anim_f;                                // 0x2120
    int combo_anim_f;                               // 0x2124
    short warp_f;                                   // 0x2128
    short hit_sound_count;                          // 0x212A
    float y_offset_adjust;                          // 0x212C
    int iPelvis_Height_Offset;    // our name: AdjustYOffsets moves the pelvis by it    // 0x2130
    unsigned short uiCharacter_Height_Offset;       // 0x2134
    unsigned short uiSwap_Animation;                // 0x2136
    int hit_sound[10];                              // 0x2138
    int block_sound[10];                            // 0x2160
    int sound_mask;                                 // 0x2188
    unsigned short energy_meter;                    // 0x218C
    unsigned short recoverable_meter;               // 0x218E
    unsigned short energy_loss_count;    // our name: runs for 120 frames when energy is lost    // 0x2190
    char lives;                                     // 0x2192
    char slow_turn_f;                               // 0x2193
    int last_tocrouch_time;                         // 0x2194
    char trigger_active;                            // 0x2198
    char trigger_count;                             // 0x2199
    char trigger_pointer;                           // 0x219A
    char trigger_ref_frame;                         // 0x219B
    TRIGGER_INFO trigger_list[32];                  // 0x21A0
    char linear_hit;                                // 0x23A0
    char linear_hit_flag;                           // 0x23A1
    unsigned char linear_tween;                     // 0x23A2
    unsigned char linear_tween_delay;               // 0x23A3
    short linear_tween_value;                       // 0x23A4
    short face_angle;                               // 0x23A6
    short land_anim;                                // 0x23A8
    short get_up_anim;                              // 0x23AA
    short head_yr;                                  // 0x23AC
    short torso_yr;                                 // 0x23AE
    short head_xr;                                  // 0x23B0
    unsigned char idle_timer;                       // 0x23B2
    unsigned char idle_loop;                        // 0x23B3
    unsigned short alternate_stance;                // 0x23B4
    unsigned short alternate_forward;               // 0x23B6
    unsigned short alternate_backward;              // 0x23B8
    short alternate_left;                           // 0x23BA
    short alternate_right;                          // 0x23BC
    unsigned char alternate_idle_start_frame;       // 0x23BE
    unsigned char alternate_idle_end_frame;         // 0x23BF
    unsigned char alternate_idle_node;              // 0x23C0
    unsigned char alternate_idle_change;            // 0x23C1
    unsigned char disable_boundary_f;               // 0x23C2
    unsigned char node_flip_f;                      // 0x23C3
    unsigned char idle_start_frame;                 // 0x23C4
    unsigned char idle_end_frame;                   // 0x23C5
    unsigned char idle_move_start;                  // 0x23C6
    unsigned char idle_move_end;                    // 0x23C7
    float idle_move_dist;                           // 0x23C8
    IDLE_INFO_DEF idle_info[4];                     // 0x23CC
    unsigned short speed_scale;                     // 0x23EC
    int time_of_forward;                            // 0x23F0
    int time_of_last_forward;                       // 0x23F4
    int time_of_direction;                          // 0x23F8
    int time_of_last_direction;                     // 0x23FC
    unsigned char short_dash_f;                     // 0x2400
    unsigned char idle_type;                        // 0x2401
    unsigned char movement_state;                   // 0x2402
    unsigned char short_dash_dir;                   // 0x2403
    char walk_dir;                                  // 0x2404
    char last_walk_dir;                             // 0x2405
    unsigned char buffer_allowed;                   // 0x2406
    unsigned char transition_time;                  // 0x2407
    unsigned char transition_f;                     // 0x2408
    signed char interaction_f;                      // 0x2409
    unsigned short transition_att_anim;             // 0x240A
    unsigned short transition_opp_anim;             // 0x240C
    short transition_used;                          // 0x240E
    unsigned char move_direction;                   // 0x2410
    unsigned char collision_this_frame;             // 0x2411
    signed char hit_transition_state;               // 0x2412
    unsigned char hit_transition_count;             // 0x2413
    short hit_transition_anim;                      // 0x2414
    unsigned short hit_transitions[87];             // 0x2416
    short last_abs_walk_yr;                         // 0x24C4
    short short_dash_yr;                            // 0x24C6
    short abs_walk_yr;                              // 0x24C8
    short initial_dash_yr;                          // 0x24CA
    char iFace_Relative_f;                          // 0x24CC
    char super_blur_f;                              // 0x24CD
    char hard_line_f;                               // 0x24CE
    char last_hard_line_f;                          // 0x24CF
    unsigned short end_round_frame_hold;            // 0x24D0
    float hard_object_angle;                        // 0x24D4
    float hard_movement_angle;                      // 0x24D8
    unsigned int last_land_time;                    // 0x24DC
    unsigned int time_of_last_toggle;               // 0x24E0
    unsigned int time_of_toggle;                    // 0x24E4
    unsigned short anim_backup;                     // 0x24E8
    unsigned char camera_control;                   // 0x24EA
    signed char landing_state;                      // 0x24EB
    short land_anims[2];                            // 0x24EC
    short break_out_frame;                          // 0x24F0
    unsigned short gun_anim;                        // 0x24F2
    MOVE_ENUM reaction_counter_move;                // 0x24F4
    unsigned char iNo_Reaction_Counter_f;           // 0x24F8
    unsigned char reaction_counter_timer;           // 0x24F9
    unsigned char back_hit_f;                       // 0x24FA
    unsigned char move_update_f;                    // 0x24FB
    unsigned char line_of_sight_f;                  // 0x24FC
    unsigned char at_wall_f;    // our name: check_perimeter has found a wall and pushed the fighter away in this frame    // 0x24FD
    unsigned char armor_start_frame;                // 0x24FE
    unsigned char armor_end_frame;                  // 0x24FF
    short armor_strength;                           // 0x2500
    unsigned char armor_delay;                      // 0x2502
    unsigned char no_damage_scaling_f;    // our name    // 0x2503
    unsigned char doing_throw_reaction_f;           // 0x2504
    unsigned short damage_multiplier;               // 0x2506
    unsigned short damage_timer;                    // 0x2508
    short hit_sprite_group;                         // 0x250A
    short hit_sprite_type;                          // 0x250C
    int sound_voice;    // our name                 // 0x2510
    short remulti_delay;                            // 0x2514
    short remulti_delay_storm;                      // 0x2516
    short old_hit_height;                           // 0x2518
    short old_hit_height_count;                     // 0x251A
    short combo_hits;                               // 0x251C
    short combo_hits_timer;                         // 0x251E
    short combo_last_hit_timer;                     // 0x2520
    short last_hit_animation;                       // 0x2522
    short multi_hits;    // our name: the hits of animations that hit several times, beside combo_hits    // 0x2524
    short multi_hit_anims;    // our name: how many such animations there were in this combo    // 0x2526
    short multi_hit_new_f;    // our name: a new one of them has begun    // 0x2528
    short natural_counter;                          // 0x252A
    short invunerable_count;                        // 0x252C
    short hit_range;                                // 0x252E
    short hit_y_range;                              // 0x2530
    short hit_z_range;                              // 0x2532
    short opp_turn_count;                           // 0x2534
    short opp_turn_dir;                             // 0x2536
    short last_counter_padd;                        // 0x2538
    unsigned char hits_this_frame;                  // 0x253A
    unsigned char blocks_this_frame;                // 0x253B
    unsigned char hits_this_anim;                   // 0x253C
    unsigned char blocks_this_anim;                 // 0x253D
    short direction;                                // 0x253E
    char block_delay;                               // 0x2540
    char blocking_count;                            // 0x2541
    char block_to_throw_delay;                      // 0x2542
    char blocking_to_throw_count;                   // 0x2543
    short block_stage;                              // 0x2544
    short unblockable_height;                       // 0x2546
    short block_reaction_height;                    // 0x2548
    short priority;                                 // 0x254A
    short collision_range;                          // 0x254C
    short collision_yh_range;                       // 0x254E
    short collision_yl_range;                       // 0x2550
    short ground_from_fall_count;                   // 0x2552
    short hit_attacker_count;                       // 0x2554
    short tech_roll;                                // 0x2556
    short block_sound_count;                        // 0x2558
    short last_attack_anim;                         // 0x255A
    short last_attack_type;                         // 0x255C
    short fly_h;                                    // 0x255E
    short fly_v;                                    // 0x2560
    short fly_g;                                    // 0x2562
    short afly_h;                                   // 0x2564
    short afly_v;                                   // 0x2566
    short afly_g;                                   // 0x2568
    short fly_count;                                // 0x256A
    char post_attack_f;                             // 0x256C
    char walk_flag;                                 // 0x256D
    char uninteruptable_f;                          // 0x256E
    char uncollideable_f;                           // 0x256F
    char unthrowable_f;                             // 0x2570
    char No_Hit_Sprite_f;                           // 0x2571
    char Hit_Sprite_Height_f;                       // 0x2572
    char chain_toflip_f;                            // 0x2573
    char chain_flip_f;                              // 0x2574
    char start_jump_f;                              // 0x2575
    char possible_combo_f;                          // 0x2576
    char ending_combo_f;                            // 0x2577
    char hide_chain_f;                              // 0x2578
    char hide_shadow_f;                             // 0x2579
    char ending_throw_f;                            // 0x257A
    char invisible_f;                               // 0x257B
    char dead_f;                                    // 0x257C
    char down_time;                                 // 0x257D
    char delay_to_ground2;                          // 0x257E
    char floated_from_ground_count;                 // 0x257F
    char button_out_f;                              // 0x2580
    char button_out_steps;                          // 0x2581
    char float_counter_debounce_f;                  // 0x2582
    char last_wall_hit_count;                       // 0x2583
    char started_ai_combo_count;                    // 0x2584
    char ai_counter_delay;                          // 0x2585
    char ai_last_move;                              // 0x2586
    char ai_last_dash_dir;                          // 0x2587
    char last_success_counter;                      // 0x2588
    char end_counters_count;                        // 0x2589
    char ai_crouch_debounce;                        // 0x258A
    char doing_counter_f;                           // 0x258B
    char ai_last_hold;                              // 0x258C
    char counterhitable;                            // 0x258D
    char air_combo_starter_f;                       // 0x258E
    char freeze_move_f;                             // 0x258F
    short flying_dir;                               // 0x2590
    short flying_anim;                              // 0x2592
    short flying_count;                             // 0x2594
    short flying_speed;                             // 0x2596
    short sFlying_Enter_f;                          // 0x2598
    short sFlying_Exit_f;                           // 0x259A
    short override_count;                           // 0x259C
    short override_class;                           // 0x259E
    short override_max_f;                           // 0x25A0
    char class_info[5];                             // 0x25A2
    unsigned char last_hit_frame;                   // 0x25A7
    char interrupt_f;                               // 0x25A8
    unsigned char interrupt_after_hit_frame;        // 0x25A9
    char interrupt_jump_f;                          // 0x25AA
    char interrupt_jump_step;                       // 0x25AB
    char interrupt_jump_count;                      // 0x25AC
    unsigned char interrupt_steps_trigger;          // 0x25AD
    unsigned char interrupt_steps_count;            // 0x25AE
    unsigned char interrupt_gravity_init;           // 0x25AF
    unsigned char interrupt_gravity_step;           // 0x25B0
    unsigned char interrupt_gravity_max;            // 0x25B1
    short interrupt_dist;                           // 0x25B2
    float interrupt_height;                         // 0x25B4
    float interrupt_bodge_height;                   // 0x25B8
    char disable_flaps_f;                           // 0x25BC
    char nolight_f;                                 // 0x25BD
    short combo_frames_to_do;                       // 0x25BE
    char dying_f;                                   // 0x25C0
    char respawning_f;                              // 0x25C1
    char no_energy_f;                               // 0x25C2
    char wall_stick;                                // 0x25C3
    char hit_wall_f;                                // 0x25C4
    char flyback_f;                                 // 0x25C5
    char reaction_stage;                            // 0x25C6
    char jump_past_apex_f;                          // 0x25C7
    char last_wall_stick;                           // 0x25C8
    char attempt_crouch_throw_f;                    // 0x25C9
    char attempt_back_throw_f;                      // 0x25CA
    signed char hit_shake;                          // 0x25CB
    signed char block_shake;                        // 0x25CC
    char node_hold_f;                               // 0x25CD
    char break_out_f;                               // 0x25CE
    char interaction_count;                         // 0x25CF
    int interaction_list[87];                       // 0x25D0
    short wins;                                     // 0x272C
    short ai_moving_f;                              // 0x272E
    short gambit_staff_charge_count;                // 0x2730
    bool bRogue_Steal_f;                            // 0x2734
    unsigned short empathy_timer;                   // 0x2738
    unsigned short empathy_anim_timer;    // our name: how long the animation shows it    // 0x273A
    short extreme_count;                            // 0x273C
    char cross_down_f;                              // 0x273E
    char hit_sprite_object;                         // 0x273F
    short super1;                                   // 0x2740
    short super2;                                   // 0x2742
    short super3;                                   // 0x2744
    short inc_supers_on_hit;                        // 0x2746
    char dizzy_damage_f;                            // 0x2748
    char super_damage_f;                            // 0x2749
    short reverse_controls_count;                   // 0x274A
    short sLarge_Rotate;                            // 0x274C
    int iReaction_Direction;                        // 0x2750
    int iCamera_Offset;                             // 0x2754
    short sSwitch_Sides_Counter;                    // 0x2758
    float fLast_Character_Face_Yr;                  // 0x275C
    int iCurrent_Character_Seperation;              // 0x2760
    short sTurn_To_Face_f;                          // 0x2764
    short switch_sides_timer;    // our name: runs when the fighters have changed places on the screen    // 0x2766
    short sCombo_Valid_f;                           // 0x2768
    short sFirst_Hit_Of_Attack_f;                   // 0x276A
    short sStop_Infinite_f;                         // 0x276C
    int iIncrease_Grav_Count;                       // 0x2770
    int iAnimation_Combo_Counter;                   // 0x2774
    short powered_up_count;                         // 0x2778
    short iIdle_Loop_Count;                         // 0x277A
    GS_Object_Type *projectile_sprite[10];          // 0x277C
    short projectile_animation[10];                 // 0x27A4
    float fDash_Friction;                           // 0x27B8
    float fDash_Friction_Adj;                       // 0x27BC
    char air_seek_f;    // our name: has jumped after the opponent in this combo    // 0x27C0
    char hits_air_only_f;    // our name: the attack hits only somebody in the air    // 0x27C1
    short kill_model;    // our name: the model of an effect that has to go    // 0x27C2
    short break_group;    // our name: the group of parts that a transition breaks    // 0x27C4
    char use_camera2_on_flip_f;    // our name      // 0x27C6
    char dash_direction;                            // 0x27C7
    char smi_level;                                 // 0x27C8
    char cIdle_Step_Direction;                      // 0x27C9
    short sDash_Delay;                              // 0x27CA
    short sAnim_Combo_Level;                        // 0x27CC
    char unblockable_f;    // our name              // 0x27CE
    char no_tech_roll_f;    // our name             // 0x27CF
    int tail_anim_f;    // our name: the animation moves Nightcrawler's tail    // 0x27D0
    pxVec4f fPartPos[13];                           // 0x27E0
    pxVec4f fPartPrevPos[13];                       // 0x28B0
    EFFECT_PTRARRAY_DEF_s *pEffectsArray;           // 0x2980
};    // 0x2990 bytes
typedef G_OBJECT_STRUCT G_Object_Type;
struct reaction_tag {
    short gen_distance[8][17];                      // 0x0
    short gen_position_relative_f[8][17];           // 0x110
    short gen_fly_h[8][17];                         // 0x220
    short gen_fly_v[8][17];                         // 0x330
    short gen_fly_g[8][17];                         // 0x440
    short gen_hardhit[8][17];                       // 0x550
    short gen_rayhit[8][17];                        // 0x660
    int gen_reaction_required[8][17];               // 0x770
    short gen_reaction_tween1[8][17];               // 0x990
    short gen_reaction_tween2[8][17];               // 0xAA0
    short gen_slide[8][17];                         // 0xBB0
    short gen_slide_friction[8][17];                // 0xCC0
    short gen_slide_steps[8][17];                   // 0xDD0
    short gen_wall_distance[8][17];                 // 0xEE0
    short gen_wall_friction[8][17];                 // 0xFF0
    short gen_wall_lock[8][17];                     // 0x1100
    short gen_wall_slide[8][17];                    // 0x1210
    short gen_wall_steps[8][17];                    // 0x1320
    long gen_hitter_freeze[8][17];                  // 0x1430
    long gen_hittee_freeze[8][17];                  // 0x1870
    short gen_landing_required[8][17];              // 0x1CB0
    short gen_get_up_required[8][17];               // 0x1DC0
    short gen_transition_required[8][17];           // 0x1ED0
    char gen_snap_to_face[8][17];                   // 0x1FE0
};    // 0x2068 bytes
typedef struct {
    short vx;                                       // 0x0
    short vy;                                       // 0x2
    short vz;                                       // 0x4
    short pad;                                      // 0x6
} PJ_SVECTOR;    // 0x8 bytes
struct param_player_info_tag {
    int character_type;                             // 0x0
    int subtype;                                    // 0x4
    int control_conf;                               // 0x8
    int computer_f;                                 // 0xC
    int vibration_f;                                // 0x10
    int health;                                     // 0x14
    int versus_consecutive_wins;                    // 0x18
};    // 0x1C bytes
typedef struct {
    int rank;                                       // 0x0
    int score;                                      // 0x4
} SCOREDEF;    // 0x8 bytes
typedef struct {
    int arcade_attempts;                            // 0x0
    int arcade_levels_beaten;                       // 0x4
    int survival_attempts;                          // 0x8
    int survival_best_scores;                       // 0xC
    int versus_wins;                                // 0x10
    int versus_losses;                              // 0x14
    int versus_matches;                             // 0x18
} SCOREDEF2;    // 0x1C bytes
typedef struct {
    short punch1;                                   // 0x0
    short punch2;                                   // 0x2
    short kick1;                                    // 0x4
    short kick2;                                    // 0x6
    short b_throw;                                  // 0x8
    short counter;                                  // 0xA
    short meter_transfer;    // our name            // 0xC
    short eight_way_walk;    // our name            // 0xE
} JOYPADDEF;    // 0x10 bytes
struct jump_info_tag {
    int high_y;                                     // 0x0
    int high_vx;                                    // 0x4
    int high_vy;                                    // 0x8
    int high_gravity;                               // 0xC
    int high_gravity_fly;                           // 0x10
    int high_steps;                                 // 0x14
    int fly_time;                                   // 0x18
    int norm_y;                                     // 0x1C
    int norm_vx;                                    // 0x20
    int norm_vy;                                    // 0x24
    int norm_gravity;                               // 0x28
    int norm_steps;                                 // 0x2C
};    // 0x30 bytes
struct hide_type {
    int back;                                       // 0x0
    int control;                                    // 0x4
    int control2;                                   // 0x8
    int uncollide;                                  // 0xC
    int update;                                     // 0x10
    int animate1;                                   // 0x14
    int animate2;                                   // 0x18
    int animate3;                                   // 0x1C
    int panel;                                      // 0x20
    int chain;                                      // 0x24
    int spheres;                                    // 0x28
    int draw_chars;                                 // 0x2C
    int draw_arena;                                 // 0x30
    int draw_sprites;                               // 0x34
    int pcamera;                                    // 0x38
    int icamera;                                    // 0x3C
    int opponents;                                  // 0x40
    int lighting;                                   // 0x44
    int wizzs;                                      // 0x48
    int effects;                                    // 0x4C
    int static_sprites;                             // 0x50
    int dynamic_sprites;                            // 0x54
    int vsync;                                      // 0x58
    int total;                                      // 0x5C
    int start;                                      // 0x60
};    // 0x64 bytes
struct character_base_tag {
    char *address;                                  // 0x0
    int anims_index;                                // 0x4
    int sub_objects_index;                          // 0x8
    button_node_tag *node_p;                        // 0xC
};    // 0x10 bytes
typedef void (*ANIMPROCDEF)();
struct PSX3d_file_header {
    char *base_p;                                   // 0x0
    u_long *tod_p;                                  // 0x4
    u_long *tmd_p;                                  // 0x8
    u_long *animation_p;                            // 0xC
    u_long *sprite_p;                               // 0x10
    short *reference_p;                             // 0x14
    char *free_space_p;                             // 0x18
    u_long *tim_p;                                  // 0x1C
};    // 0x20 bytes
typedef struct {
    short count;                                    // 0x0
    unsigned char pitch;                            // 0x2
    unsigned char pitch_mod;                        // 0x3
    unsigned char volume;                           // 0x4
    unsigned char volume_mod;                       // 0x5
    short *sounds;                                  // 0x8
} HITDEF;    // 0xC bytes
struct my_Set_Sequence_Nodes {
    int iSequence;                                  // 0x0
    int iEvent;                                     // 0x4
    int iRand;                                      // 0x8
    int iMove_Type;                                 // 0xC
    int iDiff;                                      // 0x10
};    // 0x14 bytes
typedef my_Set_Sequence_Nodes SET_SEQUENCE_NODES;
struct my_Sequence_Container {
    int iSize;                                      // 0x0
    int *pSequence;                                 // 0x4
    int iActive;                                    // 0x8
    int iCount;                                     // 0xC
    int iSub_Count;                                 // 0x10
};    // 0x14 bytes
typedef my_Sequence_Container SEQUENCE;
struct my_AI_Difficulty {
    int iDefen_Block;                               // 0x0
    int iDefen_Counter;                             // 0x4
    int iDefen_Sp_counter;                          // 0x8
    int iThrow_Basic;                               // 0xC
    int iNavig_Jump;                                // 0x10
    int iNavig_Walk;                                // 0x14
    int iNavig_Dash;                                // 0x18
    int iNavig_Step;                                // 0x1C
    int iNavig_Fly;                                 // 0x20
    int iNavig_Fly_Ex;                              // 0x24
    int iAttac_Basic;                               // 0x28
    int iAttac_Misc;                                // 0x2C
    int iAttac_Special1;                            // 0x30
    int iAttac_Special2;                            // 0x34
    int iSuper1;                                    // 0x38
    int iSuper2;                                    // 0x3C
    int iSuper3;                                    // 0x40
    int iSuper4;                                    // 0x44
    int iCombo_Two;                                 // 0x48
    int iCombo_Three;                               // 0x4C
    int iCombo_Four_Plus;                           // 0x50
    int iCombo_One_Air;                             // 0x54
    int iCombo_Two_Plus_Air;                        // 0x58
};    // 0x5C bytes
typedef my_AI_Difficulty AI_DIFF;
struct my_Set_Sequence {
    int Sp_Size;                                    // 0x0
    SET_SEQUENCE_NODES *Specific;                   // 0x4
    int Gn_Size;                                    // 0x8
    SET_SEQUENCE_NODES *General;                    // 0xC
};    // 0x10 bytes
typedef my_Set_Sequence SET_SEQUENCE;
struct my_Event_Container {
    int Event_f[40];                                // 0x0
    int Active_Count;                               // 0xA0
};    // 0xA4 bytes
typedef my_Event_Container EVENT;
struct my_Filter_Container {
    int iId;                                        // 0x0
    int iType;                                      // 0x4
    int *pContainer;                                // 0x8
};    // 0xC bytes
typedef my_Filter_Container FILTER;
struct my_Prev_Sequence_Container {
    int iSeq_Id;                                    // 0x0
    int iSeq_Type;                                  // 0x4
    int iActive;                                    // 0x8
    int iCount;                                     // 0xC
    int iSub_Count;                                 // 0x10
};    // 0x14 bytes
typedef my_Prev_Sequence_Container PREV_SEQUENCE;
struct my_Sequence_Track_Container {
    int iSeq_Id;                                    // 0x0
    int iSeq_Type;                                  // 0x4
};    // 0x8 bytes
typedef my_Sequence_Track_Container SEQUENCE_TRACK;
struct my_AI_Record {
    int iRecord_AI_Sequence_f;                      // 0x0
    int iFirst_Key_f;                               // 0x4
    int iRecord_Delay;                              // 0x8
    int iCounter;                                   // 0xC
    int iSeq_Index;                                 // 0x10
    int iSeq_Write_Index;                           // 0x14
    int pTemp_Sequence[1000];                       // 0x18
    int iTemp_Sequence_f;                           // 0xFB8
    int iTemp_Seq_Counter;                          // 0xFBC
    int iTest_Rec;                                  // 0xFC0
};    // 0xFC4 bytes
typedef my_AI_Record AI_RECORD;
struct _AI_DIFF_MENU {
    int iDefen_Menu;                                // 0x0
    int iThrow_Menu;                                // 0x4
    int iNavig_Menu;                                // 0x8
    int iAttac_Menu;                                // 0xC
    int iSuper_Menu;                                // 0x10
    int iCombo_Menu;                                // 0x14
};    // 0x18 bytes
typedef _AI_DIFF_MENU AI_DIFF_MENU;
struct _AI_LEARN {
    int iFar_Attack_f;    // our name: was hit from afar    // 0x0
    float fAttack;                                  // 0x4
    int iBlock_Count;    // our name: for how many frames it has been blocking    // 0x8
    int iThrow_Value;    // our name: -3 to 2; above 0 it throws somebody who stands near    // 0xC
    int iThrow_Broken_f;    // our name             // 0x10
    int iAttack_Count;    // our name: for how many frames the opponent has been attacking    // 0x14
    int iCounter_Count;    // our name: how many blocks it has turned into counters    // 0x18
    int iAir_Count;    // our name: for how many frames it still minds what the opponent does in the air    // 0x1C
    int unknown_20;    // our name                  // 0x20
};    // 0x24 bytes
typedef _AI_LEARN AI_LEARN;
struct my_AI_Container {
    int iAI_On;                                     // 0x0
    AI_RECORD Record;                               // 0x4
    EVENT Event;                                    // 0xFC8
    SET_SEQUENCE Set_Seq;                           // 0x106C
    my_Sequence_Container Sequence[20];             // 0x107C
    PREV_SEQUENCE Prev_Seq;                         // 0x120C
    SEQUENCE_TRACK Current_Seq;                     // 0x1220
    SEQUENCE_TRACK Last_Comp_Seq;                   // 0x1228
    AI_LEARN Learn;                                 // 0x1230
    int iDiff_Menu;                                 // 0x1254
    int iActive_Diff;                               // 0x1258
    int iActive_Level;                              // 0x125C
    int iCounter_Anim;    // our name: the counter that do_block is to start, or 0    // 0x1260
    int iHas_Hit_f;    // our name: the blow of the animation that runs has hit    // 0x1264
    my_AI_Difficulty Diff[13];                      // 0x1268
    AI_DIFF_MENU Diff_Tune_Menu;                    // 0x1714
    int iTest;                                      // 0x172C
};    // 0x1730 bytes
typedef my_AI_Container AI_CONTAINER;
typedef struct {
    unsigned char shock[6];                         // 0x0
    unsigned short time;                            // 0x6
} ACTUATORDEF;    // 0x8 bytes
typedef struct {
    unsigned short l2_button;                       // 0x0
    unsigned short r2_button;                       // 0x2
    unsigned short l1_button;                       // 0x4
    unsigned short r1_button;                       // 0x6
    unsigned short triangle_button;                 // 0x8
    unsigned short circle_button;                   // 0xA
    unsigned short cross_button;                    // 0xC
    unsigned short square_button;                   // 0xE
    unsigned short select_button;                   // 0x10
    unsigned short l3_button;                       // 0x12
    unsigned short r3_button;                       // 0x14
    unsigned short start_button;                    // 0x16
    unsigned short up;                              // 0x18
    unsigned short right;                           // 0x1A
    unsigned short down;                            // 0x1C
    unsigned short left;                            // 0x1E
} PAD_CONFIG_INFO;    // 0x20 bytes
typedef struct {
    unsigned short button_enabled;                  // 0x0
    unsigned char analog_enabled;    // our name    // 0x2
    unsigned char vibration_enabled;                // 0x3
    unsigned short button_return;                   // 0x4
    unsigned char L_Analog_X;                       // 0x6
    unsigned char L_Analog_Y;                       // 0x7
    unsigned char R_Analog_X;                       // 0x8
    unsigned char R_Analog_Y;                       // 0x9
    void *machine_data;                             // 0xC
} PLATFORM_PAD_DEF;    // 0x10 bytes
typedef struct {
    unsigned short raw;                             // 0x0
    unsigned short debounced;                       // 0x2
    unsigned char timeout;                          // 0x4
    unsigned char connected;                        // 0x5
    unsigned char vibration;                        // 0x6
} PAD_GENERAL_DATA;    // 0x8 bytes
typedef struct {
    unsigned short raw;                             // 0x0
    unsigned short debounced;                       // 0x2
    unsigned short repeat;                          // 0x4
    unsigned char timeout;                          // 0x6
    unsigned char repeat_val;                       // 0x7
    unsigned char repeat_timer;                     // 0x8
    unsigned char L_Analog_X;                       // 0x9
    unsigned char L_Analog_Y;                       // 0xA
    unsigned char R_Analog_X;                       // 0xB
    unsigned char R_Analog_Y;                       // 0xC
    unsigned char analog_enabled;    // our name    // 0xD
    unsigned char vibration_enabled;    // our name // 0xE
    int vibration_init;                             // 0x10
    ACTUATORDEF vibration_info;                     // 0x14
    PAD_CONFIG_INFO config;                         // 0x1C
    PLATFORM_PAD_DEF platform;                      // 0x3C
} PAD_CONTROL_DATA;    // 0x4C bytes
typedef struct {
    PAD_GENERAL_DATA general;                       // 0x0
    PAD_CONTROL_DATA pad[2];                        // 0x8
} PAD_INFO;    // 0xA0 bytes
struct zoom_struct {
    float min_z;                                    // 0x0
    float max_z;                                    // 0x4
    int pullback_active_dist;                       // 0x8
    int xz_offset;                                  // 0xC
    int xz_factor;                                  // 0x10
    int y_offset;                                   // 0x14
    int angle_offset;                               // 0x18
    int angle;                                      // 0x1C
    int angle_cf;                                   // 0x20
    int Target_y_Active_Dist;                       // 0x24
    int Target_y_Factor;                            // 0x28
    int Camera_Limit;                               // 0x2C
    int focus_f;                                    // 0x30
};    // 0x34 bytes
typedef struct {
    float min_dist;                                 // 0x0
    float max_dist;                                 // 0x4
    float view_angle;                               // 0x8
    float move_limit;                               // 0xC
    float height_offset;                            // 0x10
    float focus_height_offset;                      // 0x14
    float yr_step;                                  // 0x18
    float yr_limit;                                 // 0x1C
    float fMax_Height;                              // 0x20
    float height;                                   // 0x24
    float focus_height;                             // 0x28
    float dist;                                     // 0x2C
    float yr_movement;                              // 0x30
    pxVec4f vecRight;                               // 0x40
    pxVec4f vecDown;                                // 0x50
    pxVec4f vecFwd;                                 // 0x60
} GAME_CAM_DEF;    // 0x70 bytes
typedef struct {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
    float yr;                                       // 0xC
} CAMERA_INTERACTION_DEF;    // 0x10 bytes
typedef struct {
    float vx;                                       // 0x0
    float vy;                                       // 0x4
    float vz;                                       // 0x8
    float tx;                                       // 0xC
    float ty;                                       // 0x10
    float tz;                                       // 0x14
} CAMINFO;    // 0x18 bytes
struct _DEATH_REC {
    int iDirection;                                 // 0x0
    int iReact;                                     // 0x4
    int iAnim;                                      // 0x8
};    // 0xC bytes
typedef _DEATH_REC DEATH_REC;
struct _STUNS {
    int iAnim[17];                                  // 0x0
    int iCount[2][17];                              // 0x44
};    // 0xCC bytes
typedef _STUNS STUNS;
struct tagCARRIER_WIND {
    short x;                                        // 0x0
    short y;                                        // 0x2
    short z;                                        // 0x4
    short speed;                                    // 0x6
    short length;                                   // 0x8
};    // 0xA bytes
typedef tagCARRIER_WIND CARRIER_WIND;
typedef struct {
    ARRAY_HEADER header;                            // 0x0
    GS_Object_Type *gs_objects;                     // 0x24
} NEW_GS_OBJECTS_DEF;    // 0x28 bytes
struct _MEVector {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
};    // 0xC bytes
typedef _MEVector MEVector;
struct _MEVector_Short {
    short x;                                        // 0x0
    short y;                                        // 0x2
    short z;                                        // 0x4
};    // 0x6 bytes
typedef _MEVector_Short MEVector_Short;
struct _MEColor {
    unsigned char r;                                // 0x0
    unsigned char g;                                // 0x1
    unsigned char b;                                // 0x2
    unsigned char pad;                              // 0x3
};    // 0x4 bytes
typedef _MEColor MEColor;
struct _MESplinePntBits {
    unsigned int closed : 1;                        // 0x0
    unsigned int event : 7;                         // 0x0
    unsigned int knot : 1;                          // 0x1
    unsigned int interp : 1;                        // 0x1
    unsigned int smooth : 1;                        // 0x1
    unsigned int start : 1;                         // 0x1
    unsigned int keyframe : 1;                      // 0x1
    unsigned int special1 : 1;                      // 0x1
    unsigned int special2 : 1;                      // 0x1
    unsigned int special3 : 1;                      // 0x1
    unsigned int : 16;                              // 0x2
};    // 0x4 bytes
typedef _MESplinePntBits MESplinePntBits;
struct _MEMaterialFlags {
    unsigned int u_wrap : 1;                        // 0x0
    unsigned int v_wrap : 1;                        // 0x0
    unsigned int u_mirror : 1;                      // 0x0
    unsigned int v_mirror : 1;                      // 0x0
    unsigned int : 28;                              // 0x0
};    // 0x4 bytes
typedef _MEMaterialFlags MEMaterialFlags;
struct _MELightFlags {
    unsigned int lightOn : 1;                       // 0x0
    unsigned int nearAttenuation : 1;               // 0x0
    unsigned int farAttenuation : 1;                // 0x0
    unsigned int inverseDecay : 1;                  // 0x0
    unsigned int inverseDecaySq : 1;                // 0x0
    unsigned int overshoot : 1;                     // 0x0
    unsigned int shadow : 1;                        // 0x0
    unsigned int affectDiffuse : 1;                 // 0x0
    unsigned int affectSpecular : 1;                // 0x1
    unsigned int usesTarget : 1;                    // 0x1
    unsigned int : 22;                              // 0x1
};    // 0x4 bytes
typedef _MELightFlags MELightFlags;
struct MESplinePnt {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
    MESplinePntBits bitFlgs;                        // 0xC
};    // 0x10 bytes
struct _METranFlags {
    unsigned int hasPositionKey : 1;                // 0x0
    unsigned int hasRotationKey : 1;                // 0x0
    unsigned int hasScaleKey : 1;                   // 0x0
    unsigned int : 29;                              // 0x0
};    // 0x4 bytes
typedef _METranFlags METranFlags;
typedef _ME_CHUNK_TYPE ME_CHUNK_TYPE;
struct PxChunkInfo {
    char *m_pChunkName;                             // 0x0
    char *m_pChunkDescription;                      // 0x4
    unsigned int m_ChunkFlags;                      // 0x8
};    // 0xC bytes
struct MEChunkDummyData {
    void *pNext;                                    // 0x0
    ME_CHUNK_TYPE eChunkType;                       // 0x4
};    // 0x8 bytes
struct MEChunkHierarchyDummyData {
    void *pNext;                                    // 0x0
    ME_CHUNK_TYPE eChunkType;                       // 0x4
    MEVector m_Position;                            // 0x8
    MEVector m_Rotation;                            // 0x14
    int m_NameChunkOffset;                          // 0x20
    int m_ParentBoneID;                             // 0x24
};    // 0x28 bytes
struct MEChunkStringTable {
    MEChunkDummyData m_Header;                      // 0x0
    unsigned int iStringCount;                      // 0x8
    unsigned int iDataSize;                         // 0xC
};    // 0x10 bytes
struct MEChunkHavokRBC {
    MEChunkDummyData m_Header;                      // 0x0
    void *m_pExtraData;                             // 0x8
    int m_RigidBodyCount;                           // 0xC
    unsigned int m_Flags;                           // 0x10
    float m_CollisionTolerance;                     // 0x14
    float m_MetersToGameScale;                      // 0x18
    float m_LinearDrag;                             // 0x1C
    float m_AngularDrag;                            // 0x20
    float m_UnusedParams[32];                       // 0x24
    int m_PlaneCount;                               // 0xA4
    int m_MeshCount;                                // 0xA8
    int m_UnusedCounts[8];                          // 0xAC
    int m_VertexCount;                              // 0xCC
    int m_TriangleCount;                            // 0xD0
};    // 0xD4 bytes
struct PxHavokRigidBodyDef {
    float m_Mass;                                   // 0x0
    float m_Friction;                               // 0x4
    unsigned int m_Flags;                           // 0x8
    int m_CollisionGroup;                           // 0xC
    MEVector m_Position;                            // 0x10
    MEVector m_Rotation;                            // 0x1C
};    // 0x28 bytes
struct PxHavokPlane {
    PxHavokRigidBodyDef m_PhysicsDef;               // 0x0
    MEVector m_Normal;                              // 0x28
    float m_Distance;                               // 0x34
};    // 0x38 bytes
struct PxHavokMesh {
    PxHavokRigidBodyDef m_PhysicsDef;               // 0x0
    MeshCollisionType m_CollisionType;              // 0x28
    int m_DisplayChunkID;                           // 0x2C
    int m_TriangleCount;                            // 0x30
    int m_VertexCount;                              // 0x34
    int m_FirstTriangle;                            // 0x38
    int m_FirstVertex;                              // 0x3C
    float m_SphereRadius;                           // 0x40
    MEVector m_BoxDimensions;                       // 0x44
};    // 0x50 bytes
struct PxHavokVertex {
    MEVector m_Pos;                                 // 0x0
};    // 0xC bytes
struct PxHavokTriangle {
    unsigned int m_VertexIDs[3];                    // 0x0
};    // 0xC bytes
struct _MEChunkTriMeshData {
    MEChunkDummyData m_Header;                      // 0x0
    VertexType eVertexType;                         // 0x8
    unsigned int iFaceCount;                        // 0xC
    unsigned int iVertexCount;                      // 0x10
    int iParentBoneID;                              // 0x14
    MEVector pos;                                   // 0x18
    MEVector rot;                                   // 0x24
    float fRadius;                                  // 0x30
    MEVector center;                                // 0x34
    void *pVertexData;                              // 0x40
    void *pExtraData;                               // 0x44
    void *pMaxParent;                               // 0x48
    void *pNextFrame;                               // 0x4C
    char name[16];                                  // 0x50
    int iFrame;                                     // 0x60
};    // 0x64 bytes
typedef _MEChunkTriMeshData MEChunkTriMeshData;
struct MEChunkLightVolumeData {
    MEChunkDummyData m_Header;                      // 0x0
    unsigned int iFaceCount;                        // 0x8
    unsigned int iVertexCount;                      // 0xC
    int iParentBoneID;                              // 0x10
    MEVector pos;                                   // 0x14
    MEVector rot;                                   // 0x20
    float fRadius;                                  // 0x2C
    MEVector center;                                // 0x30
    void *pVertexData;                              // 0x3C
    void *pExtraData;                               // 0x40
    void *pMaxParent;                               // 0x44
    void *pNextFrame;                               // 0x48
    char name[16];                                  // 0x4C
    int iFrame;                                     // 0x5C
    unsigned char diffuseColor[4];                  // 0x60
    float fUnused[15];                              // 0x64
};    // 0xA0 bytes
struct _MEChunkInstanceData {
    MEChunkDummyData m_Header;                      // 0x0
    ME_CHUNK_TYPE eParentChunkType;                 // 0x8
    MEVector pos;                                   // 0xC
    MEVector rot;                                   // 0x18
    void *pParent;                                  // 0x24
    void *pExtraData;                               // 0x28
    void *pMaxParent;                               // 0x2C
};    // 0x30 bytes
typedef _MEChunkInstanceData MEChunkInstanceData;
struct _MEChunkCameraData {
    MEChunkDummyData m_Header;                      // 0x0
    MECameraType eCameraType;                       // 0x8
    MEVector eye_pos;                               // 0xC
    MEVector eye_rot;                               // 0x18
    MEVector lookat_pos;                            // 0x24
    void *pNextFrame;                               // 0x30
};    // 0x34 bytes
typedef _MEChunkCameraData MEChunkCameraData;
struct _MEChunkCameraDataExpanded {
    MEChunkDummyData m_Header;                      // 0x0
    MECameraType eCameraType;                       // 0x8
    MEVector eye_pos;                               // 0xC
    MEVector eye_rot;                               // 0x18
    MEVector lookat_pos;                            // 0x24
    void *pNextFrame;                               // 0x30
    void *pExtraData;                               // 0x34
    float fUnused[24];                              // 0x38
};    // 0x98 bytes
typedef _MEChunkCameraDataExpanded MEChunkCameraDataExpanded;
struct _MEChunkLightData {
    MEChunkDummyData m_Header;                      // 0x0
    MELightType eLightType;                         // 0x8
    MEVector pos;                                   // 0xC
    MEVector rot;                                   // 0x18
    MEVector target;                                // 0x24
    MEColor color;                                  // 0x30
    float fStartFallOff;                            // 0x34
    float fEndFallOff;                              // 0x38
};    // 0x3C bytes
typedef _MEChunkLightData MEChunkLightData;
struct _MEChunkLightDataExpanded {
    MEChunkDummyData m_Header;                      // 0x0
    MELightType eLightType;                         // 0x8
    MELightFlags iLightFlags;                       // 0xC
    MEVector pos;                                   // 0x10
    MEVector rot;                                   // 0x1C
    MEVector target;                                // 0x28
    MEColor color;                                  // 0x34
    float fColourIntensity;                         // 0x38
    float fAspectRatio;                             // 0x3C
    float fHotspotSize;                             // 0x40
    float fHotspotFalloffSize;                      // 0x44
    float fNearAttenuationStart;                    // 0x48
    float fNearAttenuationEnd;                      // 0x4C
    float fFarAttenuationStart;                     // 0x50
    float fFarAttenuationEnd;                       // 0x54
    float fDecay;                                   // 0x58
    void *pExtraData;                               // 0x5C
    float fUnused[23];                              // 0x60
};    // 0xBC bytes
typedef _MEChunkLightDataExpanded MEChunkLightDataExpanded;
struct _MEChunkSkinData {
    MEChunkDummyData m_Header;                      // 0x0
    VertexType eVertexType;                         // 0x8
    unsigned int iFaceCount;                        // 0xC
    unsigned int iVertexCount;                      // 0x10
    unsigned int iBoneCount;                        // 0x14
    unsigned int iBoneID[4];                        // 0x18
    void *pParent;                                  // 0x28
    void *pVertexData;                              // 0x2C
    void *pExtraData;                               // 0x30
};    // 0x34 bytes
typedef _MEChunkSkinData MEChunkSkinData;
struct _MEChunkBoneData {
    MEChunkDummyData m_Header;                      // 0x0
    int iParentBoneID;                              // 0x8
    char name[32];                                  // 0xC
    MEVector pos;                                   // 0x2C
    MEVector rot;                                   // 0x38
    void *pParent;                                  // 0x44
    void *pExtraData;                               // 0x48
};    // 0x4C bytes
typedef _MEChunkBoneData MEChunkBoneData;
struct _MEChunkPhysiqueData {
    MEChunkDummyData m_Header;                      // 0x0
    int iBoneCount;                                 // 0x8
    int iSkinCount;                                 // 0xC
    MEChunkBoneData *pFirstBone;                    // 0x10
    MEChunkSkinData *pFirstSkin;                    // 0x14
};    // 0x18 bytes
typedef _MEChunkPhysiqueData MEChunkPhysiqueData;
struct _MEChunkSpline {
    MEChunkDummyData m_Header;                      // 0x0
    int iVertexCount;                               // 0x8
    MESplinePnt *pPoints;                           // 0xC
    void *pParent;                                  // 0x10
    void *pExtraData;                               // 0x14
};    // 0x18 bytes
typedef _MEChunkSpline MEChunkSpline;
struct _MEChunkCBox {
    MEChunkDummyData m_Header;                      // 0x0
    float radius;                                   // 0x8
    MEVector min;                                   // 0xC
    MEVector max;                                   // 0x18
};    // 0x24 bytes
typedef _MEChunkCBox MEChunkCBox;
struct _MEChunkBBox {
    MEChunkDummyData m_Header;                      // 0x0
    float radius;                                   // 0x8
    MEVector min;                                   // 0xC
    MEVector max;                                   // 0x18
};    // 0x24 bytes
typedef _MEChunkBBox MEChunkBBox;
struct _MEChunkVBox {
    MEChunkDummyData m_Header;                      // 0x0
    MEVector min;                                   // 0x8
    MEVector max;                                   // 0x14
};    // 0x20 bytes
typedef _MEChunkVBox MEChunkVBox;
struct _MEChunkSphere {
    MEChunkDummyData m_Header;                      // 0x0
    float radius;                                   // 0x8
};    // 0xC bytes
typedef _MEChunkSphere MEChunkSphere;
struct _MEChunkAssignedVariable {
    MEChunkDummyData m_Header;                      // 0x0
    int iVariableCount;                             // 0x8
    int iUsedVarFlgs;                               // 0xC
    void *pVariables;                               // 0x10
};    // 0x14 bytes
typedef _MEChunkAssignedVariable MEChunkAssignedVariable;
struct _MEChunkVariable {
    MEChunkDummyData m_Header;                      // 0x0
    int iVarElements;                               // 0x8
    char varName[18];                               // 0xC
};    // 0x20 bytes
typedef _MEChunkVariable MEChunkVariable;
struct _MEChunkStripData {
    MEChunkDummyData m_Header;                      // 0x0
    int iStripCount;                                // 0x8
    int iVertexCount;                               // 0xC
    void *pVertexIDs;                               // 0x10
};    // 0x14 bytes
typedef _MEChunkStripData MEChunkStripData;
struct _MEChunkAnimInfo {
    MEChunkDummyData m_Header;                      // 0x0
    int iRate;                                      // 0x8
    int iFrameCount;                                // 0xC
    int iKeyFrameCount;                             // 0x10
    int *piKeyFrames;                               // 0x14
};    // 0x18 bytes
typedef _MEChunkAnimInfo MEChunkAnimInfo;
struct _MEChunkTranFrame {
    MEChunkDummyData m_Header;                      // 0x0
    int iFrameID;                                   // 0x8
    METranFlags flags;                              // 0xC
    MEVector pos;                                   // 0x10
    MEVector rot;                                   // 0x1C
    MEVector scale;                                 // 0x28
};    // 0x34 bytes
typedef _MEChunkTranFrame MEChunkTranFrame;
struct _MEChunkUserData {
    MEChunkDummyData m_Header;                      // 0x0
    char varName[16];                               // 0x8
    char varData[16];                               // 0x18
};    // 0x28 bytes
typedef _MEChunkUserData MEChunkUserData;
struct _MEChunkGroup {
    MEChunkDummyData m_Header;                      // 0x0
    int iElements;                                  // 0x8
    char pName[32];                                 // 0xC
    void *pChunkList[1];                            // 0x2C
};    // 0x30 bytes
typedef _MEChunkGroup MEChunkGroup;
struct _MEChunkMaterial {
    MEChunkDummyData m_Header;                      // 0x0
    int iVersionID;                                 // 0x8
    int iMaterialID;                                // 0xC
    int iTextureID;                                 // 0x10
    MEColor specularColor;                          // 0x14
    float fShininess;                               // 0x18
    float fStrength;                                // 0x1C
    MEMaterialFlags iMatFlags;                      // 0x20
    float fUOffset;                                 // 0x24
    float fVOffset;                                 // 0x28
    float fUTiling;                                 // 0x2C
    float fVTiling;                                 // 0x30
    int iBumpMapTextureID;                          // 0x34
    float fUnused[18];                              // 0x38
};    // 0x80 bytes
typedef _MEChunkMaterial MEChunkMaterial;
struct _MEFileBitFlgs {
    VertexType vertexType : 2;                      // 0x0
    PlatformType platformType : 2;                  // 0x0
    unsigned int strippedBit : 1;                   // 0x0
    unsigned int strippedPack : 1;                  // 0x0
    unsigned int pxEngine : 1;                      // 0x0
    unsigned int havok : 1;                         // 0x0
    unsigned int : 21;                              // 0x1
};    // 0x4 bytes
typedef _MEFileBitFlgs MEFileBitFlgs;
struct _MELitVertex {
    MEVector pos;                                   // 0x0
    MEVector norm;                                  // 0xC
    unsigned int matID;                             // 0x18
    float S;                                        // 0x1C
    float T;                                        // 0x20
    MEColor col;                                    // 0x24
    unsigned int bitFlgs;                           // 0x28
};    // 0x2C bytes
typedef _MELitVertex MELitVertex;
struct MEPosVertex {
    MEVector pos;                                   // 0x0
};    // 0xC bytes
struct _MELitVertex_Short {
    MEVector_Short pos;                             // 0x0
    MEVector_Short norm;                            // 0x6
    short matID;                                    // 0xC
    short S;                                        // 0xE
    short T;                                        // 0x10
    MEColor col;                                    // 0x12
    unsigned int bitFlgs;                           // 0x18
};    // 0x1C bytes
typedef _MELitVertex_Short MELitVertex_Short;
struct _MESkinnedVertex {
    MEVector pos;                                   // 0x0
    MEVector norm;                                  // 0xC
    unsigned int matID;                             // 0x18
    float S;                                        // 0x1C
    float T;                                        // 0x20
    float weight[4];                                // 0x24
    unsigned int boneID[4];                         // 0x34
    _MEVector offset[4];                            // 0x44
    MEColor col;                                    // 0x74
    unsigned int bitFlgs;                           // 0x78
};    // 0x7C bytes
typedef _MESkinnedVertex MESkinnedVertex;
struct _MESkinnedVertex_Short {
    MEVector_Short pos;                             // 0x0
    MEVector_Short norm;                            // 0x6
    short matID;                                    // 0xC
    short S;                                        // 0xE
    short T;                                        // 0x10
    short weight[4];                                // 0x12
    unsigned char boneID[4];                        // 0x1A
    _MEVector_Short offset[4];                      // 0x1E
    MEColor col;                                    // 0x36
    unsigned int bitFlgs;                           // 0x3C
};    // 0x40 bytes
typedef _MESkinnedVertex_Short MESkinnedVertex_Short;
struct _MEBinaryHeader {
    char identifier[4];                             // 0x0
    float versionID;                                // 0x4
    MEFileBitFlgs bitFlgs;                          // 0x8
    int iChunkCount;                                // 0xC
    int iFrameCount;                                // 0x10
    int iTextureCount;                              // 0x14
    void *pChunkData;                               // 0x18
    int iVarCount;                                  // 0x1C
    MEChunkVariable *pVariable;                     // 0x20
    MEVector vWorldMin;                             // 0x24
    MEVector vWorldMax;                             // 0x30
};    // 0x3C bytes
typedef _MEBinaryHeader MEBinaryHeader;
struct _MEBinaryHeader_V2 {
    char identifier[4];                             // 0x0
    float versionID;                                // 0x4
    MEFileBitFlgs bitFlgs;                          // 0x8
    int iChunkCount;                                // 0xC
    int iFrameCount;                                // 0x10
    int iTextureCount;                              // 0x14
    void *pChunkData;                               // 0x18
    int iVarCount;                                  // 0x1C
    MEChunkVariable *pVariable;                     // 0x20
    int iBinaryHeaderVersionID;                     // 0x24
    MEChunkMaterial *pMaterialChunks;               // 0x28
    float iVertexKeys;                              // 0x2C
    float fUnusedData[3];                           // 0x30
};    // 0x3C bytes
typedef _MEBinaryHeader_V2 MEBinaryHeader_V2;
typedef _PMEVAR_LABEL PMEVAR_LABEL;
typedef _PMEVAR_DEFINE PMEVAR_DEFINE;
struct _PMEVar_Visible {
    unsigned int bitArea1 : 1;                      // 0x0
    unsigned int bitArea2 : 1;                      // 0x0
    unsigned int bitArea3 : 1;                      // 0x0
    unsigned int bitArea4 : 1;                      // 0x0
    unsigned int bitArea5 : 1;                      // 0x0
    unsigned int bitArea6 : 1;                      // 0x0
    unsigned int bitArea7 : 1;                      // 0x0
    unsigned int bitArea8 : 1;                      // 0x0
    unsigned int bitArea9 : 1;                      // 0x1
    unsigned int bitParent : 1;                     // 0x1
    unsigned int bitSeeThru : 1;                    // 0x1
    unsigned int bitHidden : 1;                     // 0x1
    unsigned int bitFogArea3 : 1;                   // 0x1
    unsigned int bitFogArea4 : 1;                   // 0x1
    unsigned int bitCullLow : 1;                    // 0x1
    unsigned int bitCullHigh : 1;                   // 0x1
    unsigned int bitWall : 1;                       // 0x2
    unsigned int bitSeeInvis : 1;                   // 0x2
    unsigned int bitVisible : 1;                    // 0x2
    unsigned int bitCollision : 1;                  // 0x2
    unsigned int bitCollisionVisible : 1;           // 0x2
    unsigned int bitCollisionMerge1 : 1;            // 0x2
    unsigned int bitCollisionMerge2 : 1;            // 0x2
    unsigned int bitCollisionMerge3 : 1;            // 0x2
    unsigned int bitCollisionMerge4 : 1;            // 0x3
    unsigned int bitCollisionMerge5 : 1;            // 0x3
    unsigned int bitCollisionMerge6 : 1;            // 0x3
    unsigned int bitceiling : 1;                    // 0x3
    unsigned int : 4;                               // 0x3
};    // 0x4 bytes
typedef _PMEVar_Visible PMEVar_Visible;
struct _PMEVar_Physics {
    unsigned int bitMovable : 1;                    // 0x0
    unsigned int bitBreak1 : 1;                     // 0x0
    unsigned int bitBreak2 : 1;                     // 0x0
    unsigned int bitBreak3 : 1;                     // 0x0
    unsigned int bitBreak4 : 1;                     // 0x0
    unsigned int bitDepend : 1;                     // 0x0
    unsigned int bitWeight1 : 1;                    // 0x0
    unsigned int bitWeight2 : 1;                    // 0x0
    unsigned int bitWeight3 : 1;                    // 0x1
    unsigned int bitWeight4 : 1;                    // 0x1
    unsigned int bitWall : 1;                       // 0x1
    unsigned int bitTransitionBreak : 1;            // 0x1
    unsigned int bitInteractionBreak : 1;           // 0x1
    unsigned int bitCollide : 1;                    // 0x1
    unsigned int bitBoxCollide : 1;                 // 0x1
    unsigned int bitPCollide : 1;                   // 0x1
    unsigned int bitHanging : 1;                    // 0x2
    unsigned int bitThrow : 1;                      // 0x2
    unsigned int bitIgnoreImpactPos : 1;            // 0x2
    unsigned int bitHiddenCollide : 1;              // 0x2
    unsigned int bitBreakCollide : 1;               // 0x2
    unsigned int bitHideOnBreak : 1;                // 0x2
    unsigned int bitShowOnBreak : 1;                // 0x2
    unsigned int bitHideAfterBreak : 1;             // 0x2
    unsigned int bitShowAfterBreak : 1;             // 0x3
    unsigned int bitBreakCollisionBX : 1;           // 0x3
    unsigned int bitBreakCollisionSP : 1;           // 0x3
    unsigned int bitFadeAfterBreak : 1;             // 0x3
    unsigned int bitNoImpactVel : 1;                // 0x3
    unsigned int bitColAfterBreak : 1;              // 0x3
    unsigned int bitshadow : 1;                     // 0x3
    unsigned int : 1;                               // 0x3
};    // 0x4 bytes
typedef _PMEVar_Physics PMEVar_Physics;
struct _PMEVar_Particles {
    unsigned int bitStartsOn : 1;                   // 0x0
    unsigned int bitAnimate : 1;                    // 0x0
    unsigned int bitPart1 : 1;                      // 0x0
    unsigned int bitPart2 : 1;                      // 0x0
    unsigned int bitPart3 : 1;                      // 0x0
    unsigned int bitPart4 : 1;                      // 0x0
    unsigned int bitPart5 : 1;                      // 0x0
    unsigned int bitPart6 : 1;                      // 0x0
    unsigned int bitPart7 : 1;                      // 0x1
    unsigned int bitPart8 : 1;                      // 0x1
    unsigned int bitPart9 : 1;                      // 0x1
    unsigned int bitPart10 : 1;                     // 0x1
    unsigned int bitPart11 : 1;                     // 0x1
    unsigned int bitPart12 : 1;                     // 0x1
    unsigned int bitPart13 : 1;                     // 0x1
    unsigned int bitPart14 : 1;                     // 0x1
    unsigned int bitPart15 : 1;                     // 0x2
    unsigned int bitPart16 : 1;                     // 0x2
    unsigned int bitPart17 : 1;                     // 0x2
    unsigned int bitPart18 : 1;                     // 0x2
    unsigned int bitPart19 : 1;                     // 0x2
    unsigned int bitPart20 : 1;                     // 0x2
    unsigned int bitPart21 : 1;                     // 0x2
    unsigned int bitPart22 : 1;                     // 0x2
    unsigned int bitPart23 : 1;                     // 0x3
    unsigned int bitPart24 : 1;                     // 0x3
    unsigned int bitPart25 : 1;                     // 0x3
    unsigned int bitPart26 : 1;                     // 0x3
    unsigned int bitPart27 : 1;                     // 0x3
    unsigned int bitPart28 : 1;                     // 0x3
    unsigned int bitPart29 : 1;                     // 0x3
    unsigned int bitPart30 : 1;                     // 0x3
};    // 0x4 bytes
typedef _PMEVar_Particles PMEVar_Particles;
struct _PMEVar_PhysicParticles {
    unsigned int bitOnBreak : 1;                    // 0x0
    unsigned int bitOnMove : 1;                     // 0x0
    unsigned int bitOnFall : 1;                     // 0x0
    unsigned int bitGroupBrk : 1;                   // 0x0
    unsigned int bitGroupMov : 1;                   // 0x0
    unsigned int bitPart1 : 1;                      // 0x0
    unsigned int bitPart2 : 1;                      // 0x0
    unsigned int bitPart3 : 1;                      // 0x0
    unsigned int bitPart4 : 1;                      // 0x1
    unsigned int bitPart5 : 1;                      // 0x1
    unsigned int bitPart6 : 1;                      // 0x1
    unsigned int bitPart7 : 1;                      // 0x1
    unsigned int bitPart8 : 1;                      // 0x1
    unsigned int bitPart9 : 1;                      // 0x1
    unsigned int bitPart10 : 1;                     // 0x1
    unsigned int bitPart11 : 1;                     // 0x1
    unsigned int bitPart12 : 1;                     // 0x2
    unsigned int bitPart13 : 1;                     // 0x2
    unsigned int bitPart14 : 1;                     // 0x2
    unsigned int bitPart15 : 1;                     // 0x2
    unsigned int bitPart16 : 1;                     // 0x2
    unsigned int bitPart17 : 1;                     // 0x2
    unsigned int bitPart18 : 1;                     // 0x2
    unsigned int bitPart19 : 1;                     // 0x2
    unsigned int bitPart20 : 1;                     // 0x3
    unsigned int bitPart21 : 1;                     // 0x3
    unsigned int bitPart22 : 1;                     // 0x3
    unsigned int bitPart23 : 1;                     // 0x3
    unsigned int bitPart24 : 1;                     // 0x3
    unsigned int bitPart25 : 1;                     // 0x3
    unsigned int bitPart26 : 1;                     // 0x3
    unsigned int : 1;                               // 0x3
};    // 0x4 bytes
typedef _PMEVar_PhysicParticles PMEVar_PhysicParticles;
struct _PMEVar_Lights {
    unsigned int bitStartsOn : 1;                   // 0x0
    unsigned int bitHalo1 : 1;                      // 0x0
    unsigned int bitHalo2 : 1;                      // 0x0
    unsigned int bitHalo3 : 1;                      // 0x0
    unsigned int bitArena : 1;                      // 0x0
    unsigned int bitChar : 1;                       // 0x0
    unsigned int bitStencil : 1;                    // 0x0
    unsigned int bitPShadow : 1;                    // 0x0
    unsigned int bitDShadow : 1;                    // 0x1
    unsigned int bitCone : 1;                       // 0x1
    unsigned int bitGlobal : 1;                     // 0x1
    unsigned int : 21;                              // 0x1
};    // 0x4 bytes
typedef _PMEVar_Lights PMEVar_Lights;
struct _PMEVar_Surface {
    unsigned int bitMetal : 1;                      // 0x0
    unsigned int bitWater : 1;                      // 0x0
    unsigned int bitGlass : 1;                      // 0x0
    unsigned int bitLava1 : 1;                      // 0x0
    unsigned int bitLava2 : 1;                      // 0x0
    unsigned int : 27;                              // 0x0
};    // 0x4 bytes
typedef _PMEVar_Surface PMEVar_Surface;
struct _PMEVar_SurfaceDust {
    unsigned int bitDust1 : 1;                      // 0x0
    unsigned int bitDust2 : 1;                      // 0x0
    unsigned int bitDust3 : 1;                      // 0x0
    unsigned int bitDust4 : 1;                      // 0x0
    unsigned int bitDust5 : 1;                      // 0x0
    unsigned int bitWater1 : 1;                     // 0x0
    unsigned int bitWater2 : 1;                     // 0x0
    unsigned int bitWater3 : 1;                     // 0x0
    unsigned int bitWater4 : 1;                     // 0x1
    unsigned int bitWater5 : 1;                     // 0x1
    unsigned int bitLeaves1 : 1;                    // 0x1
    unsigned int bitLeaves2 : 1;                    // 0x1
    unsigned int bitGrass1 : 1;                     // 0x1
    unsigned int bitGrass2 : 1;                     // 0x1
    unsigned int bitGrass3 : 1;                     // 0x1
    unsigned int bitSand1 : 1;                      // 0x1
    unsigned int bitSand2 : 1;                      // 0x2
    unsigned int bitSand3 : 1;                      // 0x2
    unsigned int bitIgnore : 1;                     // 0x2
    unsigned int : 13;                              // 0x2
};    // 0x4 bytes
typedef _PMEVar_SurfaceDust PMEVar_SurfaceDust;
struct _PMEVar_AI {
    unsigned int bitStartsOn : 1;                   // 0x0
    unsigned int bitAI1 : 1;                        // 0x0
    unsigned int bitAI2 : 1;                        // 0x0
    unsigned int bitAI3 : 1;                        // 0x0
    unsigned int bitAI4 : 1;                        // 0x0
    unsigned int bitAI5 : 1;                        // 0x0
    unsigned int bitAI6 : 1;                        // 0x0
    unsigned int bitAI7 : 1;                        // 0x0
    unsigned int bitAI8 : 1;                        // 0x1
    unsigned int bitAI9 : 1;                        // 0x1
    unsigned int bitAI10 : 1;                       // 0x1
    unsigned int bitAI11 : 1;                       // 0x1
    unsigned int bitAI12 : 1;                       // 0x1
    unsigned int bitAI13 : 1;                       // 0x1
    unsigned int bitAI14 : 1;                       // 0x1
    unsigned int bitAI15 : 1;                       // 0x1
    unsigned int bitAI16 : 1;                       // 0x2
    unsigned int bitAI17 : 1;                       // 0x2
    unsigned int bitAI18 : 1;                       // 0x2
    unsigned int bitAI19 : 1;                       // 0x2
    unsigned int bitAI20 : 1;                       // 0x2
    unsigned int bitAI21 : 1;                       // 0x2
    unsigned int bitAI22 : 1;                       // 0x2
    unsigned int bitAI23 : 1;                       // 0x2
    unsigned int bitAI24 : 1;                       // 0x3
    unsigned int bitAI25 : 1;                       // 0x3
    unsigned int bitAI26 : 1;                       // 0x3
    unsigned int bitAI27 : 1;                       // 0x3
    unsigned int bitAI28 : 1;                       // 0x3
    unsigned int bitAI29 : 1;                       // 0x3
    unsigned int bitAI30 : 1;                       // 0x3
    unsigned int bitAI31 : 1;                       // 0x3
};    // 0x4 bytes
typedef _PMEVar_AI PMEVar_AI;
struct _PMEVar_CharacterStart {
    unsigned int bitArea1_P1 : 1;                   // 0x0
    unsigned int bitArea1_P2 : 1;                   // 0x0
    unsigned int bitArea2_P1 : 1;                   // 0x0
    unsigned int bitArea2_P2 : 1;                   // 0x0
    unsigned int bitArea3_P1 : 1;                   // 0x0
    unsigned int bitArea3_P2 : 1;                   // 0x0
    unsigned int bitArea4_P1 : 1;                   // 0x0
    unsigned int bitArea4_P2 : 1;                   // 0x0
    unsigned int bitArea5_P1 : 1;                   // 0x1
    unsigned int bitArea5_P2 : 1;                   // 0x1
    unsigned int bitArea6_P1 : 1;                   // 0x1
    unsigned int bitArea6_P2 : 1;                   // 0x1
    unsigned int bitArea7_P1 : 1;                   // 0x1
    unsigned int bitArea7_P2 : 1;                   // 0x1
    unsigned int bitArea8_P1 : 1;                   // 0x1
    unsigned int bitArea8_P2 : 1;                   // 0x1
    unsigned int bitArea9_P1 : 1;                   // 0x2
    unsigned int bitArea9_P2 : 1;                   // 0x2
    unsigned int : 14;                              // 0x2
};    // 0x4 bytes
typedef _PMEVar_CharacterStart PMEVar_CharacterStart;
struct _PMEVar_Texture {
    unsigned int bitNonePers : 1;                   // 0x0
    unsigned int bitDecal : 1;                      // 0x0
    unsigned int bitDLight : 1;                     // 0x0
    unsigned int bitBlur : 1;                       // 0x0
    unsigned int bitNoMIP : 1;                      // 0x0
    unsigned int bitAdditive : 1;                   // 0x0
    unsigned int bitSubtract : 1;                   // 0x0
    unsigned int bitCamInc : 1;                     // 0x0
    unsigned int : 24;                              // 0x1
};    // 0x4 bytes
typedef _PMEVar_Texture PMEVar_Texture;
struct _PMEVar_PhysicSounds {
    unsigned int bitOnBreak : 1;                    // 0x0
    unsigned int bitOnMove : 1;                     // 0x0
    unsigned int bitOnFall : 1;                     // 0x0
    unsigned int bitGroupBrk : 1;                   // 0x0
    unsigned int bitGroupMov : 1;                   // 0x0
    unsigned int bitSound1 : 1;                     // 0x0
    unsigned int bitSound2 : 1;                     // 0x0
    unsigned int bitSound3 : 1;                     // 0x0
    unsigned int bitSound4 : 1;                     // 0x1
    unsigned int bitSound5 : 1;                     // 0x1
    unsigned int bitSound6 : 1;                     // 0x1
    unsigned int bitSound7 : 1;                     // 0x1
    unsigned int bitSound8 : 1;                     // 0x1
    unsigned int bitSound9 : 1;                     // 0x1
    unsigned int bitSound10 : 1;                    // 0x1
    unsigned int bitSound11 : 1;                    // 0x1
    unsigned int bitSound12 : 1;                    // 0x2
    unsigned int bitSound13 : 1;                    // 0x2
    unsigned int bitSound14 : 1;                    // 0x2
    unsigned int bitSound15 : 1;                    // 0x2
    unsigned int bitSound16 : 1;                    // 0x2
    unsigned int bitSound17 : 1;                    // 0x2
    unsigned int bitSound18 : 1;                    // 0x2
    unsigned int bitSound19 : 1;                    // 0x2
    unsigned int bitSound20 : 1;                    // 0x3
    unsigned int : 7;                               // 0x3
};    // 0x4 bytes
typedef _PMEVar_PhysicSounds PMEVar_PhysicSounds;
struct _PMEVar_EventGroup {
    unsigned int bitStartsOn : 1;                   // 0x0
    unsigned int bitGroup1 : 1;                     // 0x0
    unsigned int bitGroup2 : 1;                     // 0x0
    unsigned int bitGroup3 : 1;                     // 0x0
    unsigned int bitGroup4 : 1;                     // 0x0
    unsigned int bitGroup5 : 1;                     // 0x0
    unsigned int bitGroup6 : 1;                     // 0x0
    unsigned int bitGroup7 : 1;                     // 0x0
    unsigned int bitGroup8 : 1;                     // 0x1
    unsigned int bitGroup9 : 1;                     // 0x1
    unsigned int bitGroup10 : 1;                    // 0x1
    unsigned int bitGroup11 : 1;                    // 0x1
    unsigned int bitGroup12 : 1;                    // 0x1
    unsigned int bitGroup13 : 1;                    // 0x1
    unsigned int bitGroup14 : 1;                    // 0x1
    unsigned int bitGroup15 : 1;                    // 0x1
    unsigned int bitGroup16 : 1;                    // 0x2
    unsigned int bitGroup17 : 1;                    // 0x2
    unsigned int bitGroup18 : 1;                    // 0x2
    unsigned int bitGroup19 : 1;                    // 0x2
    unsigned int bitGroup20 : 1;                    // 0x2
    unsigned int bitGroup21 : 1;                    // 0x2
    unsigned int bitGroup22 : 1;                    // 0x2
    unsigned int bitGroup23 : 1;                    // 0x2
    unsigned int bitGroup24 : 1;                    // 0x3
    unsigned int bitGroup25 : 1;                    // 0x3
    unsigned int bitGroup26 : 1;                    // 0x3
    unsigned int bitGroup27 : 1;                    // 0x3
    unsigned int bitGroup28 : 1;                    // 0x3
    unsigned int bitGroup29 : 1;                    // 0x3
    unsigned int bitGroup30 : 1;                    // 0x3
    unsigned int bitGroup31 : 1;                    // 0x3
};    // 0x4 bytes
typedef _PMEVar_EventGroup PMEVar_EventGroup;
struct _PMEVar_EventTriggerFlags {
    unsigned int bitEnabled : 1;                    // 0x0
    unsigned int bitOnP1 : 1;                       // 0x0
    unsigned int bitOnP2 : 1;                       // 0x0
    unsigned int bitOnP1or2 : 1;                    // 0x0
    unsigned int bitOnSpcAny : 1;                   // 0x0
    unsigned int bitStartsOn : 1;                   // 0x0
    unsigned int bitCameraZone : 1;                 // 0x0
    unsigned int bitResetOnExit : 1;                // 0x0
    unsigned int : 24;                              // 0x1
};    // 0x4 bytes
typedef _PMEVar_EventTriggerFlags PMEVar_EventTriggerFlags;
struct _PMEVar_EventObjectFlags {
    unsigned int bitShow : 1;                       // 0x0
    unsigned int bitHide : 1;                       // 0x0
    unsigned int bitRotX : 1;                       // 0x0
    unsigned int bitRotY : 1;                       // 0x0
    unsigned int bitRotZ : 1;                       // 0x0
    unsigned int bitVelTied : 1;                    // 0x0
    unsigned int bitVel1 : 1;                       // 0x0
    unsigned int bitVel2 : 1;                       // 0x0
    unsigned int bitVel3 : 1;                       // 0x1
    unsigned int bitVel4 : 1;                       // 0x1
    unsigned int bitAnimSwch : 1;                   // 0x1
    unsigned int bitAnimLoop : 1;                   // 0x1
    unsigned int : 20;                              // 0x1
};    // 0x4 bytes
typedef _PMEVar_EventObjectFlags PMEVar_EventObjectFlags;
struct _PMEVar_EventSplineFlags {
    unsigned int bitTrans : 1;                      // 0x0
    unsigned int bitLookAt : 1;                     // 0x0
    unsigned int bitRoll : 1;                       // 0x0
    unsigned int bitLoop : 1;                       // 0x0
    unsigned int bitDebounce : 1;                   // 0x0
    unsigned int bitEndHide : 1;                    // 0x0
    unsigned int bitReActive : 1;                   // 0x0
    unsigned int bitEndSwtch : 1;                   // 0x0
    unsigned int bitDelay1 : 1;                     // 0x1
    unsigned int bitDelay2 : 1;                     // 0x1
    unsigned int bitDelay3 : 1;                     // 0x1
    unsigned int bitDelay4 : 1;                     // 0x1
    unsigned int bitSpcObj1 : 1;                    // 0x1
    unsigned int bitSpcObj2 : 1;                    // 0x1
    unsigned int bitSpcObj3 : 1;                    // 0x1
    unsigned int bitSpcObj4 : 1;                    // 0x1
    unsigned int bitSpcObj5 : 1;                    // 0x2
    unsigned int bitSpcObj6 : 1;                    // 0x2
    unsigned int bitTime1 : 1;                      // 0x2
    unsigned int bitTime2 : 1;                      // 0x2
    unsigned int bitTime3 : 1;                      // 0x2
    unsigned int bitTime4 : 1;                      // 0x2
    unsigned int bitTime5 : 1;                      // 0x2
    unsigned int bitTime6 : 1;                      // 0x2
    unsigned int bitTime7 : 1;                      // 0x3
    unsigned int bitTime8 : 1;                      // 0x3
    unsigned int bitTime9 : 1;                      // 0x3
    unsigned int bitTime10 : 1;                     // 0x3
    unsigned int bitROTY : 1;                       // 0x3
    unsigned int : 3;                               // 0x3
};    // 0x4 bytes
typedef _PMEVar_EventSplineFlags PMEVar_EventSplineFlags;
struct _PMEVar_EventEffects {
    unsigned int bitEffect1 : 1;                    // 0x0
    unsigned int bitEffect2 : 1;                    // 0x0
    unsigned int bitEffect3 : 1;                    // 0x0
    unsigned int bitEffect4 : 1;                    // 0x0
    unsigned int bitEffect5 : 1;                    // 0x0
    unsigned int bitEffect6 : 1;                    // 0x0
    unsigned int bitEffect7 : 1;                    // 0x0
    unsigned int bitEffect8 : 1;                    // 0x0
    unsigned int : 24;                              // 0x1
};    // 0x4 bytes
typedef _PMEVar_EventEffects PMEVar_EventEffects;
struct _PMEVar_SeeThruGroup {
    unsigned int bitGroup00 : 1;                    // 0x0
    unsigned int bitGroup01 : 1;                    // 0x0
    unsigned int bitGroup02 : 1;                    // 0x0
    unsigned int bitGroup03 : 1;                    // 0x0
    unsigned int bitGroup04 : 1;                    // 0x0
    unsigned int bitGroup05 : 1;                    // 0x0
    unsigned int bitGroup06 : 1;                    // 0x0
    unsigned int bitGroup07 : 1;                    // 0x0
    unsigned int bitGroup08 : 1;                    // 0x1
    unsigned int bitGroup09 : 1;                    // 0x1
    unsigned int bitGroup10 : 1;                    // 0x1
    unsigned int bitGroup11 : 1;                    // 0x1
    unsigned int bitGroup12 : 1;                    // 0x1
    unsigned int bitGroup13 : 1;                    // 0x1
    unsigned int bitGroup14 : 1;                    // 0x1
    unsigned int bitGroup15 : 1;                    // 0x1
    unsigned int bitGroup16 : 1;                    // 0x2
    unsigned int bitGroup17 : 1;                    // 0x2
    unsigned int bitGroup18 : 1;                    // 0x2
    unsigned int bitGroup19 : 1;                    // 0x2
    unsigned int bitGroup20 : 1;                    // 0x2
    unsigned int bitGroup21 : 1;                    // 0x2
    unsigned int bitGroup22 : 1;                    // 0x2
    unsigned int bitGroup23 : 1;                    // 0x2
    unsigned int bitGroup24 : 1;                    // 0x3
    unsigned int bitGroup25 : 1;                    // 0x3
    unsigned int bitGroup26 : 1;                    // 0x3
    unsigned int bitGroup27 : 1;                    // 0x3
    unsigned int bitGroup28 : 1;                    // 0x3
    unsigned int bitGroup29 : 1;                    // 0x3
    unsigned int bitGroup30 : 1;                    // 0x3
    unsigned int bitGroup31 : 1;                    // 0x3
};    // 0x4 bytes
typedef _PMEVar_SeeThruGroup PMEVar_SeeThruGroup;
struct _PMEVar_ObjectMat {
    unsigned int bitwood : 1;                       // 0x0
    unsigned int bitstone : 1;                      // 0x0
    unsigned int bitconcrete : 1;                   // 0x0
    unsigned int bitmetal : 1;                      // 0x0
    unsigned int bitglass : 1;                      // 0x0
    unsigned int bitfoliage : 1;                    // 0x0
    unsigned int bitpaper : 1;                      // 0x0
    unsigned int bitgarbage : 1;                    // 0x0
    unsigned int bitcloth : 1;                      // 0x1
    unsigned int : 23;                              // 0x1
};    // 0x4 bytes
typedef _PMEVar_ObjectMat PMEVar_ObjectMat;
struct _PMEVar_SeeThruGroup2 {
    unsigned int bitGroup32 : 1;                    // 0x0
    unsigned int bitGroup33 : 1;                    // 0x0
    unsigned int bitGroup34 : 1;                    // 0x0
    unsigned int bitGroup35 : 1;                    // 0x0
    unsigned int bitGroup36 : 1;                    // 0x0
    unsigned int bitGroup37 : 1;                    // 0x0
    unsigned int bitGroup38 : 1;                    // 0x0
    unsigned int bitGroup39 : 1;                    // 0x0
    unsigned int bitGroup40 : 1;                    // 0x1
    unsigned int bitGroup41 : 1;                    // 0x1
    unsigned int bitGroup42 : 1;                    // 0x1
    unsigned int bitGroup43 : 1;                    // 0x1
    unsigned int bitGroup44 : 1;                    // 0x1
    unsigned int bitGroup45 : 1;                    // 0x1
    unsigned int bitGroup46 : 1;                    // 0x1
    unsigned int bitGroup47 : 1;                    // 0x1
    unsigned int bitGroup48 : 1;                    // 0x2
    unsigned int bitGroup49 : 1;                    // 0x2
    unsigned int bitGroup50 : 1;                    // 0x2
    unsigned int bitGroup51 : 1;                    // 0x2
    unsigned int bitGroup52 : 1;                    // 0x2
    unsigned int bitGroup53 : 1;                    // 0x2
    unsigned int bitGroup54 : 1;                    // 0x2
    unsigned int bitGroup55 : 1;                    // 0x2
    unsigned int bitGroup56 : 1;                    // 0x3
    unsigned int bitGroup57 : 1;                    // 0x3
    unsigned int bitGroup58 : 1;                    // 0x3
    unsigned int bitGroup59 : 1;                    // 0x3
    unsigned int bitGroup60 : 1;                    // 0x3
    unsigned int bitGroup61 : 1;                    // 0x3
    unsigned int bitGroup62 : 1;                    // 0x3
    unsigned int bitGroup63 : 1;                    // 0x3
};    // 0x4 bytes
typedef _PMEVar_SeeThruGroup2 PMEVar_SeeThruGroup2;
struct _PMEVar_SeeThruGroup3 {
    unsigned int bitGroup64 : 1;                    // 0x0
    unsigned int bitGroup65 : 1;                    // 0x0
    unsigned int bitGroup66 : 1;                    // 0x0
    unsigned int bitGroup67 : 1;                    // 0x0
    unsigned int bitGroup68 : 1;                    // 0x0
    unsigned int bitGroup69 : 1;                    // 0x0
    unsigned int bitGroup70 : 1;                    // 0x0
    unsigned int bitGroup71 : 1;                    // 0x0
    unsigned int bitGroup72 : 1;                    // 0x1
    unsigned int bitGroup73 : 1;                    // 0x1
    unsigned int bitGroup74 : 1;                    // 0x1
    unsigned int bitGroup75 : 1;                    // 0x1
    unsigned int bitGroup76 : 1;                    // 0x1
    unsigned int bitGroup77 : 1;                    // 0x1
    unsigned int bitGroup78 : 1;                    // 0x1
    unsigned int bitGroup79 : 1;                    // 0x1
    unsigned int bitGroup80 : 1;                    // 0x2
    unsigned int bitGroup81 : 1;                    // 0x2
    unsigned int bitGroup82 : 1;                    // 0x2
    unsigned int bitGroup83 : 1;                    // 0x2
    unsigned int bitGroup84 : 1;                    // 0x2
    unsigned int bitGroup85 : 1;                    // 0x2
    unsigned int bitGroup86 : 1;                    // 0x2
    unsigned int bitGroup87 : 1;                    // 0x2
    unsigned int bitGroup88 : 1;                    // 0x3
    unsigned int bitGroup89 : 1;                    // 0x3
    unsigned int bitGroup90 : 1;                    // 0x3
    unsigned int bitGroup91 : 1;                    // 0x3
    unsigned int bitGroup92 : 1;                    // 0x3
    unsigned int bitGroup93 : 1;                    // 0x3
    unsigned int bitGroup94 : 1;                    // 0x3
    unsigned int bitGroup95 : 1;                    // 0x3
};    // 0x4 bytes
typedef _PMEVar_SeeThruGroup3 PMEVar_SeeThruGroup3;
struct _PMEVar_RenderFlags {
    unsigned int bitCelShade : 1;                   // 0x0
    unsigned int bitOutline : 1;                    // 0x0
    unsigned int bitFastDynamicLight : 1;           // 0x0
    unsigned int bitBestDynamicLight : 1;           // 0x0
    unsigned int bitSkyBox : 1;                     // 0x0
    unsigned int : 27;                              // 0x0
};    // 0x4 bytes
typedef _PMEVar_RenderFlags PMEVar_RenderFlags;
struct _PMEVar_PlatformFlags {
    unsigned int bitGeneral : 1;                    // 0x0
    unsigned int bitTriangle : 1;                   // 0x0
    unsigned int bitHangable : 1;                   // 0x0
    unsigned int bitBJump : 1;                      // 0x0
    unsigned int bitTightRope : 1;                  // 0x0
    unsigned int bitWallRun : 1;                    // 0x0
    unsigned int : 26;                              // 0x0
};    // 0x4 bytes
typedef _PMEVar_PlatformFlags PMEVar_PlatformFlags;
struct _PMEVar_CameraFlags {
    unsigned int bitNoRotation : 1;                 // 0x0
    unsigned int bitNoZRotation : 1;                // 0x0
    unsigned int : 30;                              // 0x0
};    // 0x4 bytes
typedef _PMEVar_CameraFlags PMEVar_CameraFlags;
struct _PMEVar_SplineFlags {
    unsigned int bitBoundary : 1;                   // 0x0
    unsigned int : 31;                              // 0x0
};    // 0x4 bytes
typedef _PMEVar_SplineFlags PMEVar_SplineFlags;
struct _PMEVar_SeeThruGroup4 {
    unsigned int bitGroup96 : 1;                    // 0x0
    unsigned int bitGroup97 : 1;                    // 0x0
    unsigned int bitGroup98 : 1;                    // 0x0
    unsigned int bitGroup99 : 1;                    // 0x0
    unsigned int bitGroup100 : 1;                   // 0x0
    unsigned int bitGroup101 : 1;                   // 0x0
    unsigned int bitGroup102 : 1;                   // 0x0
    unsigned int bitGroup103 : 1;                   // 0x0
    unsigned int bitGroup104 : 1;                   // 0x1
    unsigned int bitGroup105 : 1;                   // 0x1
    unsigned int bitGroup106 : 1;                   // 0x1
    unsigned int bitGroup107 : 1;                   // 0x1
    unsigned int bitGroup108 : 1;                   // 0x1
    unsigned int bitGroup109 : 1;                   // 0x1
    unsigned int bitGroup110 : 1;                   // 0x1
    unsigned int bitGroup111 : 1;                   // 0x1
    unsigned int bitGroup112 : 1;                   // 0x2
    unsigned int bitGroup113 : 1;                   // 0x2
    unsigned int bitGroup114 : 1;                   // 0x2
    unsigned int bitGroup115 : 1;                   // 0x2
    unsigned int bitGroup116 : 1;                   // 0x2
    unsigned int bitGroup117 : 1;                   // 0x2
    unsigned int bitGroup118 : 1;                   // 0x2
    unsigned int bitGroup119 : 1;                   // 0x2
    unsigned int bitGroup120 : 1;                   // 0x3
    unsigned int bitGroup121 : 1;                   // 0x3
    unsigned int bitGroup122 : 1;                   // 0x3
    unsigned int bitGroup123 : 1;                   // 0x3
    unsigned int bitGroup124 : 1;                   // 0x3
    unsigned int bitGroup125 : 1;                   // 0x3
    unsigned int bitGroup126 : 1;                   // 0x3
    unsigned int bitGroup127 : 1;                   // 0x3
};    // 0x4 bytes
typedef _PMEVar_SeeThruGroup4 PMEVar_SeeThruGroup4;
struct _PMEVar_ObjectPickup {
    unsigned int bitOneHanded : 1;                  // 0x0
    unsigned int bitTwoHanded : 1;                  // 0x0
    unsigned int : 30;                              // 0x0
};    // 0x4 bytes
typedef _PMEVar_ObjectPickup PMEVar_ObjectPickup;
struct _PMEVar_SpawnPoint {
    unsigned int bitbehind_object : 1;              // 0x0
    unsigned int bitfrom_water : 1;                 // 0x0
    unsigned int bitbamf : 1;                       // 0x0
    unsigned int bitfrom_sky : 1;                   // 0x0
    unsigned int bitclimbing : 1;                   // 0x0
    unsigned int bitfrom_ground : 1;                // 0x0
    unsigned int bitspawn_and_wait : 1;             // 0x0
    unsigned int bitspawn_point : 1;                // 0x0
    unsigned int : 24;                              // 0x1
};    // 0x4 bytes
typedef _PMEVar_SpawnPoint PMEVar_SpawnPoint;
struct _PMEVar_SpawnTrigger {
    unsigned int bitspawn_trigger : 1;              // 0x0
    unsigned int : 31;                              // 0x0
};    // 0x4 bytes
typedef _PMEVar_SpawnTrigger PMEVar_SpawnTrigger;
struct _PMEVariables {
    unsigned int iUsedFlgs;                         // 0x0
    PMEVar_Visible iVisible;                        // 0x4
    PMEVar_Physics iPhysics;                        // 0x8
    PMEVar_Particles iParticles;                    // 0xC
    PMEVar_PhysicParticles iPhysicParticles;        // 0x10
    PMEVar_Lights iLights;                          // 0x14
    PMEVar_Surface iSurface;                        // 0x18
    PMEVar_SurfaceDust iSurfaceDust;                // 0x1C
    PMEVar_AI iAI;                                  // 0x20
    PMEVar_CharacterStart iCharacterStart;          // 0x24
    PMEVar_Texture iTexture;                        // 0x28
    PMEVar_PhysicSounds iPhysicSounds;              // 0x2C
    PMEVar_EventGroup iEventGroup;                  // 0x30
    PMEVar_EventTriggerFlags iEventTriggerFlags;    // 0x34
    PMEVar_EventObjectFlags iEventObjectFlags;      // 0x38
    PMEVar_EventSplineFlags iEventSplineFlags;      // 0x3C
    PMEVar_EventEffects iEventEffects;              // 0x40
    PMEVar_SeeThruGroup iSeeThruGroup;              // 0x44
    PMEVar_ObjectMat iObjectMat;                    // 0x48
    PMEVar_SeeThruGroup2 iSeeThruGroup2;            // 0x4C
    PMEVar_SeeThruGroup3 iSeeThruGroup3;            // 0x50
    PMEVar_RenderFlags iRenderFlags;                // 0x54
    PMEVar_PlatformFlags iPlatformFlags;            // 0x58
    PMEVar_CameraFlags iCameraFlags;                // 0x5C
    PMEVar_SplineFlags iSplineFlags;                // 0x60
    PMEVar_SeeThruGroup4 iSeeThruGroup4;            // 0x64
    PMEVar_ObjectPickup iObjectPickup;              // 0x68
    PMEVar_SpawnPoint iSpawnPoint;                  // 0x6C
    PMEVar_SpawnTrigger iSpawnTrigger;              // 0x70
};    // 0x74 bytes
typedef _PMEVariables PMEVariables;
typedef _ME_ERROR ME_ERROR;
typedef _ME_USERDATA_TYPE ME_USERDATA_TYPE;
struct _ME_USERDATA_VAR_TABLE {
    char varName[16];                               // 0x0
    ME_USERDATA_TYPE eUserDataType;                 // 0x10
};    // 0x14 bytes
typedef _ME_USERDATA_VAR_TABLE ME_USERDATA_VAR_TABLE;
struct _ME_USERDATA_FOUND {
    int iElementID;                                 // 0x0
    ME_USERDATA_TYPE eUserDataType;                 // 0x4
    char *pVarData;                                 // 0x8
    MEChunkDummyData *pChunk;                       // 0xC
};    // 0x10 bytes
typedef _ME_USERDATA_FOUND ME_USERDATA_FOUND;
class MEFile {
public:
    MEBinaryHeader_V2 *m_pBH;                       // 0x0
    int m_iBinaryHeaderVersionID;                   // 0x4
    int m_iChunkCount;                              // 0x8
    int m_iChunkTypeCount[28];                      // 0xC
    ME_ERROR m_eError;                              // 0x7C
private:
    bool m_bDoAssert;                               // 0x80
    MEChunkDummyData *m_pSearchNext;                // 0x84
    ME_CHUNK_TYPE m_eSearchChunkType;               // 0x88
    bool m_bSrchVertex;                             // 0x8C
    bool m_bSrchVertexIsLightVolume;                // 0x90
    int m_iSrchVertexCount;                         // 0x94
    int m_iSrchVertexMax;                           // 0x98
    VertexType m_eSrchVertexType;                   // 0x9C
    void *m_pSrchVertexBase;                        // 0xA0
    MEChunkStripData *m_pSrchVertexStripData;       // 0xA4
    int m_iMaterialIDCached;                        // 0xA8
    int m_iTextureIDCached;                         // 0xAC
public:
    MEFile();
    virtual ~MEFile();
    bool Initialise(void *pBase, bool bDoAssert);
    void *ChunkSearchFirst(ME_CHUNK_TYPE eChunkType, void *pvChunk);
    int GetChunkTypeCount(ME_CHUNK_TYPE eChunkType);
    void *ChunkSearchNext();
    void *GetVertex(void *pvChunk, bool *pbStripStart, bool bIgnoreStrips);
    void *GetVertex(bool *pbStripStart, bool bIgnoreStrips);
    int GetVertexStripIndex();
    void SetVertexStripIndex(int index);
    int GetVertexCount();
    VertexType GetVertexType();
    virtual bool LoadFile(char *pFilename);
    virtual void ReleaseFile();
    int SetVariableStruct(void *pvChunk, PMEVariables *pPMEVariables);
    int ExpandVariableData(MEChunkAssignedVariable *pChunk, PMEVariables *pPMEVariables);
    unsigned int GetVariable(PMEVAR_LABEL eVariable, PMEVariables *pPMEVariables);
    unsigned int GetVariableState(long liPMEVarEncoded, PMEVariables *pPMEVariables);
    char *GetUserDataFromChunk(char *pVarName, MEChunkDummyData *pDummy);
    int GetUserDataCount(MEChunkDummyData *pDummy);
    char *GetUserDataString(char *pVarString, MEChunkDummyData *pDummy, int iUserDataID);
    void PullUserData(ME_USERDATA_VAR_TABLE *pUVT, void (*pFunction)(_ME_USERDATA_VAR_TABLE *, MEChunkDummyData *, char *));
    int GetChunkIDFromChunkPtr(MEChunkDummyData *pSearchChunk);
    void *GetChunkPtrFromChunkID(int ID);
    int GetTextureIDFromMaterialID(int iMaterialID);
private:
    bool InitialiseChunk(MEChunkDummyData *pMDD);
    bool InitAllNextChunks(void *pvChunk);
    bool InitTriMeshChunk(void *pvChunk);
    bool InitInstanceChunk(void *pvChunk);
    bool InitPhysiqueChunk(void *pvChunk);
    bool InitBoneChunk(void *pvChunk);
    bool InitSkinChunk(void *pvChunk);
    bool InitCameraChunk(void *pvChunk);
    bool InitStripChunk(void *pvChunk);
    bool InitAssignedVarChunk(void *pvChunk);
    bool InitSplineChunk(void *pvChunk);
    bool InitLightVolumeChunk(void *pvChunk);
    void FixPointer(void *pElement, void *pBase);
};    // 0xB4 bytes
struct _VarList_Dummy {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    int iVariable;                                  // 0x8
};    // 0xC bytes
typedef _VarList_Dummy VarList_Dummy;
struct _VarList_Physics {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_Physics iPhysics;                        // 0x8
};    // 0xC bytes
typedef _VarList_Physics VarList_Physics;
struct _VarList_Visible {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_Visible iVisible;                        // 0x8
};    // 0xC bytes
typedef _VarList_Visible VarList_Visible;
struct _VarList_Particles {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_Particles iParticles;                    // 0x8
};    // 0xC bytes
typedef _VarList_Particles VarList_Particles;
struct _VarList_PhysicParticles {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_PhysicParticles iPhysicParticles;        // 0x8
};    // 0xC bytes
typedef _VarList_PhysicParticles VarList_PhysicParticles;
struct _VarList_SurfaceDust {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_SurfaceDust iSurfDust;                   // 0x8
};    // 0xC bytes
typedef _VarList_SurfaceDust VarList_SurfaceDust;
struct _VarList_PhysicSounds {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_PhysicSounds iPhysicSounds;              // 0x8
};    // 0xC bytes
typedef _VarList_PhysicSounds VarList_PhysicSounds;
struct _VarList_EventSplineFlags {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_EventSplineFlags iSplineFlags;           // 0x8
};    // 0xC bytes
typedef _VarList_EventSplineFlags VarList_EventSplineFlags;
struct _VarList_EventTriggerFlags {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_EventTriggerFlags iTriggerFlags;         // 0x8
};    // 0xC bytes
typedef _VarList_EventTriggerFlags VarList_EventTriggerFlags;
struct _VarList_EventObjectFlags {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_EventObjectFlags iObjectFlags;           // 0x8
};    // 0xC bytes
typedef _VarList_EventObjectFlags VarList_EventObjectFlags;
struct _VarList_EventGroup {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_EventGroup iGroup;                       // 0x8
};    // 0xC bytes
typedef _VarList_EventGroup VarList_EventGroup;
struct _VarList_EventEffects {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_EventEffects iEffects;                   // 0x8
};    // 0xC bytes
typedef _VarList_EventEffects VarList_EventEffects;
struct _VarList_CharStart {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_CharacterStart iStartFlags;              // 0x8
};    // 0xC bytes
typedef _VarList_CharStart VarList_CharStart;
struct _VarList_Texture {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_Texture iTextureFlags;                   // 0x8
};    // 0xC bytes
typedef _VarList_Texture VarList_Texture;
struct _VarList_SeeThruGroup {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_SeeThruGroup iSeeThruGroup;              // 0x8
};    // 0xC bytes
typedef _VarList_SeeThruGroup VarList_SeeThruGroup;
struct _VarList_ObjectMat {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_ObjectMat iMatFlags;                     // 0x8
};    // 0xC bytes
typedef _VarList_ObjectMat VarList_ObjectMat;
struct _VarList_RenderFlags {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_RenderFlags iRenderFlags;                // 0x8
};    // 0xC bytes
typedef _VarList_RenderFlags VarList_RenderFlags;
struct _VarList_PlatformFlags {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_PlatformFlags iPlatformFlags;            // 0x8
};    // 0xC bytes
typedef _VarList_PlatformFlags VarList_PlatformFlags;
struct _VarList_CameraFlags {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_CameraFlags iCameraFlags;                // 0x8
};    // 0xC bytes
typedef _VarList_CameraFlags VarList_CameraFlags;
struct _VarList_SplineFlags {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_SplineFlags iSplineFlags;                // 0x8
};    // 0xC bytes
typedef _VarList_SplineFlags VarList_SplineFlags;
struct _VarList_PickUpFlags {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_ObjectPickup iPickUpFlags;               // 0x8
};    // 0xC bytes
typedef _VarList_PickUpFlags VarList_PickUpFlags;
struct _VarList_SpawnTrigger {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_SpawnTrigger iSpawnTrigger;              // 0x8
};    // 0xC bytes
typedef _VarList_SpawnTrigger VarList_SpawnTrigger;
struct _VarList_SpawnPoint {
    int iRenderedObjectIndex;                       // 0x0
    int iChunkIndex;                                // 0x4
    PMEVar_SpawnPoint iSpawnPoint;                  // 0x8
};    // 0xC bytes
typedef _VarList_SpawnPoint VarList_SpawnPoint;
class VariableLink {
public:
    bool m_bInitialised;                            // 0x0
    MEFile *m_pMEFile;                              // 0x4
    int m_iVarCount[28];                            // 0x8
    void *m_pVarLists[28];                          // 0x78
    VariableLink();
    virtual ~VariableLink();
    void Initialise(MEFile *);
    void New_Initialise(MEFile *pMEFile);
    bool RenderedChunk(void *pvChunk);
    bool CountVariables();
    void New_BuildVarLists();
    virtual void DistributeVarLists(int object_number);
    virtual void PreCreateDistributeVarLists(int object_number);
};    // 0xEC bytes
class VarLink : public VariableLink {
public:
    VarLink();
    virtual ~VarLink();
    virtual void DistributeVarLists(int object_number);
    virtual void PreCreateDistributeVarLists(int object_number);
};    // 0xEC bytes
struct PARTICLECOMMAND_s {
    unsigned char nTextureID;                       // 0x0
    unsigned char nMultiple;                        // 0x1
    unsigned char nEndFrame;                        // 0x2
    unsigned char nAnimSpeed;                       // 0x3
    unsigned char nLerpDelay;                       // 0x4
    unsigned char nEaseIn;                          // 0x5
    unsigned short nDelay;                          // 0x6
    unsigned short nMaxParticles;                   // 0x8
    unsigned short nUID;                            // 0xA
    short nSubObj;                                  // 0xC
    unsigned short nSpeed;                          // 0xE
    unsigned short nWeight;                         // 0x10
    float fLifetime;                                // 0x14
    float fStartSize;                               // 0x18
    float fEndSize;                                 // 0x1C
    float fScale;                                   // 0x20
    u_int nEffectFlags;                             // 0x24
    u_int nGenFlags;                                // 0x28
    pxVec4i pnColor1;                               // 0x30
    pxVec4i pnColor2;                               // 0x40
    pxVec4f pfOffset;                               // 0x50
    G_OBJECT_STRUCT *pGObj;                         // 0x60
    bool bPaused;                                   // 0x64
    float fRotationSpeed;                           // 0x68
    float fDevSize;                                 // 0x6C
    float fDevFade;                                 // 0x70
    float fDevScale;                                // 0x74
    float fDevOrg;                                  // 0x78
    float fDevAngle;                                // 0x7C
    float fDevSpeed;                                // 0x80
    float fDevRotate;                               // 0x84
    float fDevLife;                                 // 0x88
    float fDevDelay;                                // 0x8C
    unsigned short iAnim;                           // 0x90
    unsigned short iCollisionRange;                 // 0x92
    CParticleGenerator *pGen;                       // 0x94
};    // 0xA0 bytes
typedef PARTICLECOMMAND_s PARTICLECOMMAND_t;
struct particledesc_s {
    pxVec4f pfVel;                                  // 0x0
    pxVec4f pfOrigin;                               // 0x10
    pxVec4i pnColor;                                // 0x20
    pxVec4i pnColor2;                               // 0x30
    pxVec4i pnColor1;                               // 0x40
    unsigned char nTextureID;                       // 0x50
    unsigned char nStartFrame;                      // 0x51
    unsigned char nEndFrame;                        // 0x52
    unsigned char nCurFrame;                        // 0x53
    unsigned char nAnimSpeed;                       // 0x54
    unsigned char nFlip;                            // 0x55
    unsigned char nLerpHold;                        // 0x56
    unsigned char nEaseIn;                          // 0x57
    unsigned short nSpeed;                          // 0x58
    unsigned short nWeight;                         // 0x5A
    unsigned int nEffectFlags;                      // 0x5C
    float fTimestamp;                               // 0x60
    float fTimestamp2;                              // 0x64
    float fLifetime;                                // 0x68
    float fSize;                                    // 0x6C
    float fStartSize;                               // 0x70
    float fEndSize;                                 // 0x74
    float fRotationSpeed;                           // 0x78
    float fAngle;                                   // 0x7C
    CParticleGenerator *pGen;                       // 0x80
};    // 0x90 bytes
typedef particledesc_s particledesc_t;
struct cparticle_s {
    particledesc_t particleDesc;                    // 0x0
    CParticleGenerator *pGen;                       // 0x90
    cparticle_s *pNext;                             // 0x94
};    // 0xA0 bytes
typedef cparticle_s particle_t;
class CParticleGenerator {
public:
    unsigned short m_nTextureID;                    // 0x0
    unsigned short m_nEndFrame;                     // 0x2
    unsigned short m_nAnimSpeed;                    // 0x4
    short m_nSubObj;                                // 0x6
    unsigned short m_nUID;                          // 0x8
    short m_nMultiple;                              // 0xA
    short m_nDelay;                                 // 0xC
    short m_nRealDelay;                             // 0xE
    short m_nSpeed;                                 // 0x10
    short m_nWeight;                                // 0x12
    int m_nNumParticles;                            // 0x14
    int m_nLerpDelay;                               // 0x18
    int m_nEaseIn;                                  // 0x1C
    G_OBJECT_STRUCT *m_pGObj;                       // 0x20
    u_int m_nEffectsFlags;                          // 0x24
    u_int m_nGenFlags;                              // 0x28
    u_int m_nLastEmission;                          // 0x2C
    int m_nMaxParticles;                            // 0x30
    pxVec4f m_pfFwd;                                // 0x40
    pxVec4f m_pfOffset;                             // 0x50
    pxVec4f m_pfAngles;                             // 0x60
    pxVec4f m_pfScale;                              // 0x70
    pxVec4i m_pnColor1;                             // 0x80
    pxVec4i m_pnColor2;                             // 0x90
    float m_fLifetime;                              // 0xA0
    float m_fStartSize;                             // 0xA4
    float m_fEndSize;                               // 0xA8
    float m_fRotationSpeed;                         // 0xAC
    float m_fDevSize;                               // 0xB0
    float m_fDevFade;                               // 0xB4
    float m_fDevScale;                              // 0xB8
    float m_fDevOrg;                                // 0xBC
    float m_fDevAngle;                              // 0xC0
    float m_fDevSpeed;                              // 0xC4
    float m_fDevRotate;                             // 0xC8
    float m_fDevLife;                               // 0xCC
    float m_fDevDelay;                              // 0xD0
    float m_fActiveTime;                            // 0xD4
    float m_fGenLife;                               // 0xD8
    bool m_bPaused;                                 // 0xDC
    bool m_bOverridePause;                          // 0xE0
    int m_nVisibleFlags;    // our name             // 0xE4
    bool m_bArenaParticle;                          // 0xE8
    bool m_bHidden;    // our name                  // 0xEC
    int m_nActiveParticles;                         // 0xF0
    bool m_bStopEmitting;                           // 0xF4
    effectdesc_s *m_pEffect;                        // 0xF8
    unsigned short m_nAnim;                         // 0xFC
    unsigned short m_nCollisionRange;               // 0xFE
protected:
    pxVec4f m_pfLocation;                           // 0x100
    pxVec4f m_pfOldLocation;                        // 0x110
public:
    CParticleGenerator();
    ~CParticleGenerator();
    void Constructor();
    void CreateParticle(particledesc_t *pParticle, int nNum);
    bool IsReadyToEmit();
    u_int GetEffectsFlags();
    void Initialize();
    void Initialize(PARTICLECOMMAND_t *pDesc);
    void GetAttribs(PARTICLECOMMAND_t *pDesc);
    void Update();
    void SetPause(bool bPaused);
    void SetOrigin(float *vecOrg);
    void SetDir(float *vecDir);
    void GetLocation(float *vecPos);
    void SetLocation(float *vecLoc, float *vecAngs);
    void SetLocation(float fX, float fY, float fZ);
    void SetAngles(float, float, float);
    void Set_Position(particledesc_t *pParticle);
    void IncrementLocation(float fX, float fY, float fZ);
    void ParticleReleased();
    void ParticleAdded();
    friend class CParticleSystem;                   // not recorded: its methods read a protected member
};    // 0x120 bytes
class GENERATOR_DEF_s {
public:
    MEMBER_HEADER header;                           // 0x0
    CParticleGenerator generator;                   // 0x20
    ~GENERATOR_DEF_s();
};    // 0x140 bytes
typedef GENERATOR_DEF_s GENERATOR_DEF_t;
struct GENERATOR_ARRAY_DEF_s {
    ARRAY_HEADER header;                            // 0x0
    GENERATOR_DEF_t *generators;                    // 0x24
};    // 0x28 bytes
typedef GENERATOR_ARRAY_DEF_s GENERATOR_ARRAY_DEF_t;
struct PARTICLE_DEF_s {
    MEMBER_HEADER header;                           // 0x0
    particledesc_t particle;                        // 0x20
};    // 0xB0 bytes
typedef PARTICLE_DEF_s PARTICLE_DEF_t;
struct PARTICLE_ARRAY_DEF_s {
    ARRAY_HEADER header;                            // 0x0
    PARTICLE_DEF_t *particles;                      // 0x24
};    // 0x28 bytes
typedef PARTICLE_ARRAY_DEF_s PARTICLE_ARRAY_DEF_t;
struct particle_globals_s {
    short nStartGlobal;                             // 0x0
    short nEndGlobal;                               // 0x2
    short nStartMap;                                // 0x4
    short nEndMap;                                  // 0x6
    short nStartChar1;                              // 0x8
    short nEndChar1;                                // 0xA
    short nStartChar2;                              // 0xC
    short nEndChar2;                                // 0xE
    short nNumEffects[4];                           // 0x10
    short nFlags;                                   // 0x18
};    // 0x1A bytes
typedef particle_globals_s particle_globals_t;
struct keyoffset_s {
    char pszKey[64];                                // 0x0
    int nType;                                      // 0x40
    unsigned int nOFS;                              // 0x44
};    // 0x48 bytes
typedef keyoffset_s keyoffset_t;
typedef _GAME_GLOBAL_PARTICLES GAME_GLOBAL_PARTICLES;
struct _GameTaskBits {
    unsigned int bitPaused : 1;                     // 0x0
    unsigned int bitDestroy : 1;                    // 0x0
    unsigned int : 30;                              // 0x0
};    // 0x4 bytes
typedef _GameTaskBits GameTaskBits;
struct _GameTask {
    _GameTask *pNext;                               // 0x0
    _GameTask *pPrev;                               // 0x4
    int iTaskID;                                    // 0x8
    int iActiveTime;                                // 0xC
    int iKillTime;                                  // 0x10
    GameTaskBits iBitFlgs;                          // 0x14
    void *pUserData;                                // 0x18
    void (*fnUpdateHandler)(_GameTask *);           // 0x1C
    void (*fnDestroyHandler)(_GameTask *);          // 0x20
};    // 0x24 bytes
typedef _GameTask GameTask;
typedef _ARENA_PARTICLE_EFFECT ARENA_PARTICLE_EFFECT;
typedef _MANHATTAN_PARTICLE_EFFECT MANHATTAN_PARTICLE_EFFECT;
typedef _SAVAGE_PARTICLE_EFFECT SAVAGE_PARTICLE_EFFECT;
typedef _XMANSION_PARTICLE_EFFECT XMANSION_PARTICLE_EFFECT;
typedef _DANGER_PARTICLE_EFFECT DANGER_PARTICLE_EFFECT;
typedef _SPACE_PARTICLE_EFFECT SPACE_PARTICLE_EFFECT;
typedef _MORLOCK_PARTICLE_EFFECT MORLOCK_PARTICLE_EFFECT;
typedef _CITADEL_PARTICLE_EFFECT CITADEL_PARTICLE_EFFECT;
typedef _EGYPT_PARTICLE_EFFECT EGYPT_PARTICLE_EFFECT;
typedef _BAR_PARTICLE_EFFECT BAR_PARTICLE_EFFECT;
struct _ARENA_PARTICLE_INFO {
    ARENA_PARTICLE_EFFECT eArenaParticleEffect;     // 0x0
    GAME_GLOBAL_PARTICLES eGlobalParticleID;        // 0x4
    int iFrameLifeTime;                             // 0x8
    int iSoundEffectID;                             // 0xC
    int iSoundFrameInterval;                        // 0x10
    int iSoundVolume;                               // 0x14
    int iSoundPitch;                                // 0x18
    int iSoundMinDist;                              // 0x1C
    int iSoundMaxDist;                              // 0x20
};    // 0x24 bytes
typedef _ARENA_PARTICLE_INFO ARENA_PARTICLE_INFO;
struct _ARENA_PARTICLE_GEN {
    bool bAlive;                                    // 0x0
    unsigned int iLifeTimer;                        // 0x4
    int iVisibleFlags;                              // 0x8
    int iArenaParticleEffect;                       // 0xC
    ARENA_PARTICLE_INFO *pArenaParticleInfo;        // 0x10
    pxVec4f vecPosition;                            // 0x20
    GENERATOR_DEF_t *pGenerator;                    // 0x30
    void *pUserData;                                // 0x34
    void (*fnUpdateHandler)(_ARENA_PARTICLE_GEN *); // 0x38
    void (*fnRemoveHandler)(_ARENA_PARTICLE_GEN *); // 0x3C
};    // 0x40 bytes
typedef _ARENA_PARTICLE_GEN ARENA_PARTICLE_GEN;
struct ARENA_PARTICLE_SOUND {
    bool bActive;                                   // 0x0
    int iSoundEffectID;                             // 0x4
    int iSoundFrameInterval;                        // 0x8
    int iSoundVolume;                               // 0xC
    int iSoundPitch;                                // 0x10
    int iSoundMinDist;                              // 0x14
    int iSoundMaxDist;                              // 0x18
    int iSoundFrameIntervalCurrent;                 // 0x1C
    pxVec4f vecPosition;                            // 0x20
};    // 0x30 bytes
struct PHYSIC_BITS {
    unsigned int iIgnorePlayerCollision : 1;        // 0x0
    unsigned int iIgnoreObjectCollision : 1;        // 0x0
    unsigned int iBreakGroup : 1;                   // 0x0
    unsigned int iWallGroup : 1;                    // 0x0
    unsigned int iDetached : 1;                     // 0x0
    unsigned int iImmovable : 1;                    // 0x0
    unsigned int iMoving : 1;                       // 0x0
    unsigned int iRotating : 1;                     // 0x0
    unsigned int iTmpFlg : 1;                       // 0x1
    unsigned int iPlayerCollided : 1;               // 0x1
    unsigned int iObjectCollided : 1;               // 0x1
    unsigned int iBreaking : 2;                     // 0x1
    unsigned int iFalling : 1;                      // 0x1
    unsigned int iFallen : 1;                       // 0x1
    unsigned int iActiveParticles : 1;              // 0x1
    unsigned int iActiveSound : 1;                  // 0x2
    unsigned int iMindControlTgt : 1;               // 0x2
    unsigned int iMindControl : 2;                  // 0x2
    unsigned int iExcludedBox : 1;                  // 0x2
    unsigned int iEasyBreak : 1;                    // 0x2
    unsigned int iRandomRot : 4;                    // 0x2
    unsigned int iLockXAxis : 1;                    // 0x3
    unsigned int iLockYAxis : 1;                    // 0x3
    unsigned int iLockZAxis : 1;                    // 0x3
    unsigned int iStrictBreak : 1;                  // 0x3
    unsigned int : 3;                               // 0x4
};    // 0x8 bytes
struct PHYSIC_INFO {
    int iSubObjectID;                               // 0x0
    PMEVar_Physics iBitFlgs;                        // 0x4
    PMEVar_PhysicParticles iParticleBits;           // 0x8
    PMEVar_PhysicSounds iSoundBits;                 // 0xC
    PMEVar_ObjectMat iMaterialBits;                 // 0x10
    PMEVar_Visible iVisibleBits;                    // 0x14
    PHYSIC_BITS iStateBits;                         // 0x18
    pxVec4f position;                               // 0x20
    pxVec4f vecAnglesFP;                            // 0x30
    pxVec4f vecMovement;                            // 0x40
    pxVec4f vecCenterPos;                           // 0x50
    pxVec4f vecInitialPosition;                     // 0x60
    pxVec4f vecInitialAnglesFP;                     // 0x70
    float fMass;                                    // 0x80
    float fBounciness;                              // 0x84
    float fSphereRad;                               // 0x88
    float fRadius;                                  // 0x8C
    float fVelocity;                                // 0x90
    float Box[8][4];                                // 0x94
    int iGroupNumber;                               // 0x114
    int iEventTimer;                                // 0x118
    int iActiveSoundTimer;                          // 0x11C
    int iElementNumber;                             // 0x120
    void *pCollidedPlayer;                          // 0x124
    PHYSIC_INFO *pParent;                           // 0x128
    PHYSIC_INFO *pPrev;                             // 0x12C
    PHYSIC_INFO *pNext;                             // 0x130
    PHYSIC_INFO *pFirstChild;                       // 0x134
    PHYSIC_INFO *pCollidedObject;    // our name    // 0x138
};    // 0x140 bytes
struct PHYSIC_BITFLGS {
    unsigned int bitCharacterMoved : 2;             // 0x0
    unsigned int bitCharacterCollided : 2;          // 0x0
    unsigned int : 28;                              // 0x0
};    // 0x4 bytes
typedef _PHYSIC_GROUP_TYPE PHYSIC_GROUP_TYPE;
struct PHYSIC_GROUP_NODE {
    int groupID;                                    // 0x0
    PHYSIC_GROUP_TYPE eType;                        // 0x4
    int totalParts;                                 // 0x8
    PHYSIC_INFO physicsInfo;                        // 0x10
    PHYSIC_GROUP_NODE *pNext;                       // 0x150
};    // 0x160 bytes
struct _PHYSIC_PARTICLE_INFO {
    int iVariableFlag;                              // 0x0
    ARENA_PARTICLE_EFFECT eArenaParticleEffect;     // 0x4
};    // 0x8 bytes
typedef _PHYSIC_PARTICLE_INFO PHYSIC_PARTICLE_INFO;
struct _PHYSIC_SOUND_INFO {
    int iVariableFlag;                              // 0x0
    int iGlobalSoundID;                             // 0x4
    int iFrameLifeTime;                             // 0x8
};    // 0xC bytes
typedef _PHYSIC_SOUND_INFO PHYSIC_SOUND_INFO;
struct _PHYSICS_MENU_DEF {
    int iImpactVel;                                 // 0x0
    int iResetObjects;                              // 0x4
    int iMindControlRadius;                         // 0x8
    int iWallImpactVel;                             // 0xC
};    // 0x10 bytes
typedef _PHYSICS_MENU_DEF PHYSICS_MENU_DEF;
class PhysicsGroupArray {
public:
    PHYSIC_GROUP_NODE *pPhysicsGroupList;           // 0x0
private:
    PHYSIC_GROUP_NODE *pIterator;                   // 0x4
public:
    PhysicsGroupArray();
    ~PhysicsGroupArray();
    void InitializeSystem();
    PHYSIC_GROUP_NODE *CreateNewGroup(int iGroupID, PHYSIC_GROUP_TYPE eType);
    void AssociateObjectToGroup(int iGroupID, PHYSIC_INFO *pObjectPhysicInfo, PHYSIC_GROUP_TYPE eType);
    void DrawBoundingBoxes();
    PHYSIC_GROUP_NODE *GetGroupNode(int iGroupID, PHYSIC_GROUP_TYPE eType);
};    // 0x8 bytes
typedef _CHARACTER_FX_COMMANDS CHARACTER_FX_COMMANDS;
typedef _PARTICLE_FLGS PARTICLE_FLGS;
typedef _PARTICLE2_FLGS PARTICLE2_FLGS;
typedef _MODEL_LIMB_FLGS MODEL_LIMB_FLGS;
typedef _PROJ_CTRL_FLGS PROJ_PARTICLE_CTRL_FLGS;
typedef _PROJ_SPECIFIC_FLGS PROJ_SPECIFIC_FLGS;
typedef _MODEL_FLGS MODEL_FLGS;
typedef _X_PARTICLE_TYPE X_PARTICLE_TYPE;
struct _CHARACTER_FX_FILE {
    int iMeshFileID;                                // 0x0
    int iMeshID;                                    // 0x4
    int iTextureFileID;                             // 0x8
};    // 0xC bytes
typedef _CHARACTER_FX_FILE CHARACTER_FX_FILE;
typedef struct {
    char *start;                                    // 0x0
    int len;                                        // 0x4
    char *ptr;                                      // 0x8
    int left;                                       // 0xC
    int dir;                                        // 0x10
    int granularity;                                // 0x14
    int protect;                                    // 0x18
    int reset;                                      // 0x1C
    int lock;                                       // 0x20
    char *temp_ptr;                                 // 0x24
} ALLOC_DEF;    // 0x28 bytes
typedef _PHYSICS_BEHAVIOUR PHYSICS_BEHAVIOUR;
struct _PHYSICS_MODEL_BITFLGS {
    unsigned int iBitPaused : 1;                    // 0x0
    unsigned int iBitDestroy : 1;                   // 0x0
    unsigned int iBitDestroyOnCollision : 1;        // 0x0
    unsigned int iBitOnGround : 1;                  // 0x0
    unsigned int iBitCollFloor : 1;                 // 0x0
    unsigned int iBitCollChar1 : 1;                 // 0x0
    unsigned int iBitCollChar2 : 1;                 // 0x0
    unsigned int iBitGravityPull : 1;               // 0x0
    unsigned int iBitHitChar : 1;                   // 0x1
    unsigned int iBitHitChar1 : 1;                  // 0x1
    unsigned int iBitHitChar2 : 1;                  // 0x1
    unsigned int iBitHitFloor : 1;                  // 0x1
    unsigned int iBitFlipMY : 1;                    // 0x1
    unsigned int iBitDoesDamage : 1;                // 0x1
    unsigned int iFade : 1;                         // 0x1
    unsigned int iBitYControl : 1;                  // 0x1
    unsigned int iBitZControl : 1;                  // 0x2
    unsigned int iBitDelay5Frames : 1;              // 0x2
    unsigned int : 14;                              // 0x2
};    // 0x4 bytes
typedef _PHYSICS_MODEL_BITFLGS PHYSICS_MODEL_BITFLGS;
struct PHYSICS_MODEL {
    GS_Object_Type *pGSObj;                         // 0x0
    pxVec4f vecPos;                                 // 0x10
    pxVec4f vecRot;                                 // 0x20
    pxVec4f vecDir;                                 // 0x30
    pxVec4f vecVel;                                 // 0x40
    pxVec4f vecMovement;                            // 0x50
    pxVec4f vecRotVel;                              // 0x60
    pxVec4f vecCollPos;                             // 0x70
    pxVec4f vecCollNorm;                            // 0x80
    int iAnimID;                                    // 0x90
    float fRadius;                                  // 0x94
    float fYRadius;                                 // 0x98
    float fZRadius;                                 // 0x9C
    float fGravityAdjust;                           // 0xA0
    float fGravity;                                 // 0xA4
    float fAirRes;                                  // 0xA8
    float fGndRes;                                  // 0xAC
    int iKillFrame;                                 // 0xB0
    PHYSICS_MODEL_BITFLGS bitFlgs;                  // 0xB4
    pxVec4f vecPrevPos;                             // 0xC0
    int iActiveFrameCount;                          // 0xD0
    PHYSICS_MODEL *pNext;                           // 0xD4
    PHYSICS_MODEL *pPrev;                           // 0xD8
    int iUserData[6];                               // 0xDC
    float fUserData[6];                             // 0xF4
    void *pUserData;                                // 0x10C
    void *pExtraUserData[2];                        // 0x110
    void *pBombData;                                // 0x118
    void (*fnFloorCollisionHandler)(PHYSICS_MODEL *);// 0x11C
    void (*fnCollisionHandler)(PHYSICS_MODEL *);    // 0x120
    void (*fnBehaviourHandler)(PHYSICS_MODEL *);    // 0x124
    void (*fnFrameHandler)(PHYSICS_MODEL *);        // 0x128
    void (*fnDestroyHandler)(PHYSICS_MODEL *);      // 0x12C
    int iContinuationTime;                          // 0x130
    int iContinuationParticle1;                     // 0x134
    int iContinuationParticle2;                     // 0x138
    int iContinuationParticle3;                     // 0x13C
    int player;                                     // 0x140
    int iWaveInit;                                  // 0x144
    float fWaveYRadius;                             // 0x148
    float fWaveYStep;                               // 0x14C
    float fWaveYAngle;                              // 0x150
    float fWaveZRadius;                             // 0x154
    float fWaveZStep;                               // 0x158
    float fWaveZAngle;                              // 0x15C
    pxVec4f vecPreWavePos;                          // 0x160
    unsigned char iHoming_f;                        // 0x170
    unsigned char iHomingFrameCount;                // 0x171
    short iHomingSpeed;                             // 0x172
};    // 0x180 bytes
struct effectdesc_s {
    void (*EffectCallback)(effectdesc_s *);         // 0x0
    GS_OBJECT_STRUCT *pObject;                      // 0x4
    GS_OBJECT_STRUCT *pOwnerObject;                 // 0x8
    beamdesc_s *pBeam;                              // 0xC
    CParticleGenerator *pGen;                       // 0x10
    CParticleGenerator *pGen2;                      // 0x14
    int nUID;                                       // 0x18
    int nPriority;                                  // 0x1C
    int nFlags;                                     // 0x20
    int nSubObject;                                 // 0x24
    int nAnimation;                                 // 0x28
    float fTimestamp;                               // 0x2C
    float fLifetime;                                // 0x30
    float pfScale1[3];                              // 0x34
    float pfScale2[3];                              // 0x40
    pxVec4i pnColor1;                               // 0x50
    pxVec4i pnColor2;                               // 0x60
    pxVec4f pfLockFocus;                            // 0x70
    pxVec4f pfOffset;                               // 0x80
    pxMatrix44 pfRotMat;                            // 0x90
    float fLayerfade;                               // 0xD0
    float fScrollX;                                 // 0xD4
    float fScrollY;                                 // 0xD8
};    // 0xE0 bytes
typedef effectdesc_s effectdesc_t;
struct EFFECT_PTR_DEF_s {
    MEMBER_HEADER header;                           // 0x0
    void *pEffect;                                  // 0x14
};    // 0x18 bytes
typedef EFFECT_PTR_DEF_s EFFECT_PTR_DEF_t;
struct EFFECT_PTRARRAY_DEF_s {
    ARRAY_HEADER header;                            // 0x0
    EFFECT_PTR_DEF_t *effectptrs;                   // 0x24
};    // 0x28 bytes
typedef EFFECT_PTRARRAY_DEF_s EFFECT_PTRARRAY_DEF_t;
struct beamdesc_s {
    short nSubObject1;                              // 0x0
    short nSubObject2;                              // 0x2
    short nPriority;                                // 0x4
    short nFadeSpeed;                               // 0x6
    short pnAmplitude[3];                           // 0x8
    short nSegments;                                // 0xE
    short nPulse;                                   // 0x10
    int nTexNum;                                    // 0x14
    int nFlags;                                     // 0x18
    int nTimestamp;                                 // 0x1C
    int nModelCap;                                  // 0x20
    int nModelTile;                                 // 0x24
    float fLifetime;                                // 0x28
    float fAlpha;                                   // 0x2C
    float fAlpha2;                                  // 0x30
    float fSize;                                    // 0x34
    float fSizeLimit;                               // 0x38
    float fStartCapLength;                          // 0x3C
    void *pStartObject;                             // 0x40
    void *pEndObject;                               // 0x44
    pxVec4f pfStartLoc;                             // 0x50
    pxVec4f pfEndLoc;                               // 0x60
    pxVec4f pfOffset;                               // 0x70
    unsigned int nColor;                            // 0x80
    float fScale;                                   // 0x84
    float fScrollX;                                 // 0x88
    float fScrollY;                                 // 0x8C
    float fScrollXAcc;                              // 0x90
    float fScrollYAcc;                              // 0x94
    pxVec4i pnColor;                                // 0xA0
    pxVec4i pnColor2;                               // 0xB0
    short nHitParticle;                             // 0xC0
    unsigned char nHitBeamTime;                     // 0xC2
    unsigned char nHitFadef;                        // 0xC3
    float fBeamLen;                                 // 0xC4
    effectdesc_s *pEffect;                          // 0xC8
};    // 0xD0 bytes
typedef beamdesc_s beamdesc_t;
struct BEAM_OBJECT_DEF_s {
    MEMBER_HEADER header;                           // 0x0
    beamdesc_t beam;                                // 0x20
};    // 0xF0 bytes
typedef BEAM_OBJECT_DEF_s BEAM_OBJECT_DEF_t;
struct BEAM_ARRAY_DEF_s {
    ARRAY_HEADER header;                            // 0x0
    BEAM_OBJECT_DEF_t *beams;                       // 0x24
};    // 0x28 bytes
typedef BEAM_ARRAY_DEF_s BEAM_ARRAY_DEF_t;
struct EFFECT_OBJECT_DEF_s {
    MEMBER_HEADER header;                           // 0x0
    effectdesc_t effect;                            // 0x20
};    // 0x100 bytes
typedef EFFECT_OBJECT_DEF_s EFFECT_OBJECT_DEF_t;
struct EFFECT_ARRAY_DEF_s {
    ARRAY_HEADER header;                            // 0x0
    EFFECT_OBJECT_DEF_t *effects;                   // 0x24
};    // 0x28 bytes
typedef EFFECT_ARRAY_DEF_s EFFECT_ARRAY_t;
struct _CharParticleFX {
    bool bPosParticle;                              // 0x0
    bool bObjectParticle;                           // 0x4
    bool bSubObj;                                   // 0x8
    bool bOn;                                       // 0xC
    int iLifeTime;                                  // 0x10
    int iLifeTimeStart;                             // 0x14
    int iReleaseTime;                               // 0x18
    int iSubObj;                                    // 0x1C
    int iParticleID;                                // 0x20
    pxVec4f vecPos;                                 // 0x30
    pxVec4f vecOffset;                              // 0x40
    G_Object_Type *pGObj;                           // 0x50
    GENERATOR_DEF_t *pParGen;                       // 0x54
    PHYSICS_MODEL *pPhysicsModel;                   // 0x58
};    // 0x60 bytes
typedef _CharParticleFX CharParticleFX;
struct _CharParticleFXContainer {
    int iActiveCount;                               // 0x0
    int iMaxParticles;                              // 0x4
    int iParticleWadType;                           // 0x8
    float fProjectileGravity;                       // 0xC
    int iProjectileControl;                         // 0x10
    int iProjectileSpeed;                           // 0x14
    int iProjectileExtraArg;                        // 0x18
    int iProjectileOffset[3];                       // 0x1C
    int iProjectileFlip_f;    // our name           // 0x28
    int iProjectileDirection[3];                    // 0x2C
    PHYSICS_BEHAVIOUR eProjectileBehaviorPattern;   // 0x38
    float fProjectilePatternData[6];                // 0x3C
    int iParticleLifeTime;                          // 0x54
    int iParticleOffset[3];                         // 0x58
    float fParticleDirectionAngle;                  // 0x64
    unsigned short iParticleWaveYRadius;            // 0x68
    unsigned short iParticleWaveYSteps;             // 0x6A
    unsigned short iParticleWaveYStart;             // 0x6C
    unsigned short iParticleWaveZRadius;            // 0x6E
    unsigned short iParticleWaveZSteps;             // 0x70
    unsigned short iParticleWaveZStart;             // 0x72
    unsigned short iHomingFrameCount;               // 0x74
    short iHomingSpeed;                             // 0x76
    CharParticleFX *pParticleList;                  // 0x78
    bool bHit_Available;                            // 0x7C
    int iHit_ParticleLifeTime;                      // 0x80
    int iHit_ParticleOffset[3];                     // 0x84
    float fHit_ParticleDirectionAngle;              // 0x90
    int iHit_Limb;                                  // 0x94
    int iHit_ParticleID;                            // 0x98
    int iHit_LifeTime;                              // 0x9C
    int iHit_ExtraArgument;                         // 0xA0
    int iHit_AnimID;                                // 0xA4
    int iHit_Sprite_Height;                         // 0xA8
    int iContinuationTime;                          // 0xAC
    int iContiuationParticle1;                      // 0xB0
    int iContiuationParticle2;                      // 0xB4
    int iContiuationParticle3;                      // 0xB8
    unsigned short iParticleCollision;              // 0xBC
    unsigned short iParticleCollisionRange;         // 0xBE
    int iDeathToParticles;                          // 0xC0
};    // 0xC4 bytes
typedef _CharParticleFXContainer CharParticleFXContainer;
struct _CharGSObjectFX {
    bool bOn;                                       // 0x0
    bool bTrackPos;                                 // 0x4
    int iLifeTime;                                  // 0x8
    int iLifeTimeStart;                             // 0xC
    pxVec4f vecPos;                                 // 0x10
    pxVec4f vecDir;                                 // 0x20
    pxVec4f vecScale;                               // 0x30
    pxVec4f vecRot;                                 // 0x40
    int iFadeFrames[2];                             // 0x50
    int iFadeAlpha[2];                              // 0x58
    int iFlexFrames[2];                             // 0x60
    float fXFlexScale[2];                           // 0x68
    float fYFlexScale[2];                           // 0x70
    float fZFlexScale[2];                           // 0x78
    GS_Object_Type *pGSObject;                      // 0x80
    PHYSICS_MODEL *pPhysicsModel;                   // 0x84
    int iHitParticleCount;                          // 0x88
    HitFX *m_ppHitFX[5];                            // 0x8C
    unsigned short iReuseDelay;    // our name      // 0xA0
    short iModelID;    // our name                  // 0xA2
};    // 0xB0 bytes
typedef _CharGSObjectFX CharGSObjectFX;
struct _CharGSObjectFXContainer {
    int iActiveCount;                               // 0x0
    int iMaxObjects;                                // 0x4
    int iModelID;                                   // 0x8
    int iModelAlpha;                                // 0xC
    int iModelFlgs;                                 // 0x10
    float fModelScale[3];                           // 0x14
    int iModelOffset[3];                            // 0x20
    float fModelAngles[3];                          // 0x2C
    float fModelRotate[3];                          // 0x38
    int iModelFadeFrames[2];                        // 0x44
    int iModelFadeAlpha[2];                         // 0x4C
    int iFlexFrames[2];                             // 0x54
    float fXFlexScale[2];                           // 0x5C
    float fYFlexScale[2];                           // 0x64
    float fZFlexScale[2];                           // 0x6C
    CharGSObjectFX *pObjectList;                    // 0x74
    int iHitParticleCount;                          // 0x78
    HitFX *m_ppHitFX[5];                            // 0x7C
    int iDeathToObjects;                            // 0x90
};    // 0x94 bytes
typedef _CharGSObjectFXContainer CharGSObjectFXContainer;
struct _CharLightFX {
    char r;                                         // 0x0
    char g;                                         // 0x1
    char b;                                         // 0x2
    char pad;                                       // 0x3
    CharGSObjectFX *pObjectFX;                      // 0x4
    CharParticleFX *pParticleFX;                    // 0x8
};    // 0xC bytes
typedef _CharLightFX CharLightFX;
typedef _SABRETOOTH_FX SABRETOOTH_FX;
typedef _SabretoothFXMeshes SabretoothFXMeshes;
typedef _SabretoothParticles SabretoothParticles;
struct _SabretoothFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    SABRETOOTH_FX eEffectMode;                      // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _SabretoothFX SabretoothFX;
typedef _BASTION_FX BASTION_FX;
typedef _BastionFXMeshes BastionFXMeshes;
typedef _BastionParticles BastionParticles;
struct _BastionFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    BASTION_FX eEffectMode;                         // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _BastionFX BastionFX;
typedef _BEAST_FX BEAST_FX;
typedef _BeastFXMeshes BeastFXMeshes;
typedef _BeastParticles BeastParticles;
struct _BeastFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    BEAST_FX eEffectMode;                           // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _BeastFX BeastFX;
typedef _BISHOP_FX BISHOP_FX;
typedef _BishopFXMeshes BishopFXMeshes;
typedef _BishopParticles BishopParticles;
struct _BishopFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    BISHOP_FX eEffectMode;                          // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _BishopFX BishopFX;
typedef _BLOB_FX BLOB_FX;
typedef _BlobFXMeshes BlobFXMeshes;
typedef _BlobParticles BlobParticles;
struct _BlobFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    BLOB_FX eEffectMode;                            // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _BlobFX BlobFX;
typedef _BPSYLOCKE_FX BPSYLOCKE_FX;
typedef _BpsylockeFXMeshes BpsylockeFXMeshes;
typedef _BpsylockeParticles BpsylockeParticles;
struct _BpsylockeFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    BPSYLOCKE_FX eEffectMode;                       // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _BpsylockeFX BpsylockeFX;
typedef _CYCLOPS_FX CYCLOPS_FX;
typedef _CyclopsFXMeshes CyclopsFXMeshes;
typedef _CyclopsParticles CyclopsParticles;
struct _CyclopsFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    CYCLOPS_FX eEffectMode;                         // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _CyclopsFX CyclopsFX;
typedef _DARKPHOENIX_FX DARKPHOENIX_FX;
typedef _DarkphoenixFXMeshes DarkphoenixFXMeshes;
typedef _DarkphoenixParticles DarkphoenixParticles;
struct _DarkphoenixFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    DARKPHOENIX_FX eEffectMode;                     // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _DarkphoenixFX DarkphoenixFX;
typedef _FORGE_FX FORGE_FX;
typedef _ForgeFXMeshes ForgeFXMeshes;
typedef _ForgeParticles ForgeParticles;
struct _ForgeFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    FORGE_FX eEffectMode;                           // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _ForgeFX ForgeFX;
typedef _GAMBIT_FX GAMBIT_FX;
typedef _GambitFXMeshes GambitFXMeshes;
typedef _GambitParticles GambitParticles;
struct _GambitFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    GAMBIT_FX eEffectMode;                          // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
};    // 0x5290 bytes
typedef _GambitFX GambitFX;
struct _GS1_DATA {
    int iLifeTime;                                  // 0x0
    int iPlacement_f;                               // 0x4
    int iHidden_f;                                  // 0x8
    float fScale;                                   // 0xC
    float fCard_yr;                                 // 0x10
    float fRotate_Spd;                              // 0x14
    GS_Object_Type *pGSObject;                      // 0x18
};    // 0x1C bytes
typedef _GS1_DATA GS1_DATA;
struct _GS1 {
    int iCount;                                     // 0x0
    int iChoice;                                    // 0x4
    int iState_f;                                   // 0x8
    _GS1_DATA Data[3];                              // 0xC
};    // 0x60 bytes
typedef _GS1 GS1;
typedef _HAVOK_FX HAVOK_FX;
typedef _HavokFXMeshes HavokFXMeshes;
typedef _HavokParticles HavokParticles;
struct _HavokFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    HAVOK_FX eEffectMode;                           // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _HavokFX HavokFX;
typedef _JUGGERNAUT_FX JUGGERNAUT_FX;
typedef _JuggernautFXMeshes JuggernautFXMeshes;
typedef _JuggernautParticles JuggernautParticles;
struct _JuggernautFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    JUGGERNAUT_FX eEffectMode;                      // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _JuggernautFX JuggernautFX;
typedef _LADYDEATH_FX LADYDEATH_FX;
typedef _LadydeathFXMeshes LadydeathFXMeshes;
typedef _LadydeathParticles LadydeathParticles;
struct _LadydeathFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    LADYDEATH_FX eEffectMode;                       // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _LadydeathFX LadydeathFX;
typedef _MAGNETO_FX MAGNETO_FX;
typedef _MagnetoFXMeshes MagnetoFXMeshes;
typedef _MagnetoParticles MagnetoParticles;
struct _MagnetoFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    MAGNETO_FX eEffectMode;                         // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _MagnetoFX MagnetoFX;
typedef _MYSTIQUE_FX MYSTIQUE_FX;
typedef _MystiqueFXMeshes MystiqueFXMeshes;
typedef _MystiqueParticles MystiqueParticles;
struct _MystiqueFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    MYSTIQUE_FX eEffectMode;                        // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _MystiqueFX MystiqueFX;
typedef _NIGHTCRAWLER_FX NIGHTCRAWLER_FX;
typedef _NightcrawlerFXMeshes NightcrawlerFXMeshes;
typedef _NightcrawlerParticles NightcrawlerParticles;
struct _NightcrawlerFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    NIGHTCRAWLER_FX eEffectMode;                    // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _NightcrawlerFX NightcrawlerFX;
typedef _PHOENIX_FX PHOENIX_FX;
typedef _PhoenixFXMeshes PhoenixFXMeshes;
typedef _PhoenixParticles PhoenixParticles;
struct _PhoenixFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    PHOENIX_FX eEffectMode;                         // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _PhoenixFX PhoenixFX;
typedef _PSYLOCKE_FX PSYLOCKE_FX;
typedef _PsylockeFXMeshes PsylockeFXMeshes;
typedef _PsylockeParticles PsylockeParticles;
struct _PsylockeFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    PSYLOCKE_FX eEffectMode;                        // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _PsylockeFX PsylockeFX;
typedef _PYRO_FX PYRO_FX;
typedef _PyroFXMeshes PyroFXMeshes;
typedef _PyroParticles PyroParticles;
struct _PyroFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    PYRO_FX eEffectMode;                            // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _PyroFX PyroFX;
typedef _ROGUE_FX ROGUE_FX;
typedef _RogueFXMeshes RogueFXMeshes;
typedef _RogueParticles RogueParticles;
struct _RogueFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    ROGUE_FX eEffectMode;                           // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _RogueFX RogueFX;
typedef _SENTINEL_A_FX SENTINEL_A_FX;
typedef _Sentinel_aFXMeshes Sentinel_aFXMeshes;
typedef _Sentinel_aParticles Sentinel_aParticles;
struct _Sentinel_aFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    SENTINEL_A_FX eEffectMode;                      // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _Sentinel_aFX Sentinel_aFX;
typedef _SENTINEL_B_FX SENTINEL_B_FX;
typedef _Sentinel_bFXMeshes Sentinel_bFXMeshes;
typedef _Sentinel_bParticles Sentinel_bParticles;
struct _Sentinel_bFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    SENTINEL_B_FX eEffectMode;                      // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _Sentinel_bFX Sentinel_bFX;
typedef _SHARED_FX SHARED_FX;
typedef _SharedParticles SharedParticles;
struct _SharedFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    SHARED_FX eEffectMode;                          // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[32];                // 0x20
    CharParticleFXContainer particleContainer;      // 0xC20
    _CharGSObjectFX pObjectFX[8];                   // 0xCF0
    CharGSObjectFXContainer objectContainer;        // 0x1270
};    // 0x1310 bytes
typedef _SharedFX SharedFX;
typedef _STORM_FX STORM_FX;
typedef _StormFXMeshes StormFXMeshes;
typedef _StormParticles StormParticles;
struct _StormFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    STORM_FX eEffectMode;                           // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _StormFX StormFX;
typedef _TOAD_FX TOAD_FX;
typedef _ToadParticles ToadParticles;
struct _ToadFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    TOAD_FX eEffectMode;                            // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
};    // 0x5290 bytes
typedef _ToadFX ToadFX;
typedef _WOLVERINE_FX WOLVERINE_FX;
typedef _WolverineFXMeshes WolverineFXMeshes;
typedef _WolverineParticles WolverineParticles;
struct _WolverineFX {
    int iPlayerID;                                  // 0x0
    int iLifeTime;                                  // 0x4
    int iLifeTimeStart;                             // 0x8
    int iLimb;                                      // 0xC
    WOLVERINE_FX eEffectMode;                       // 0x10
    GS_Object_Type *pGSObject;                      // 0x14
    GameTask *gametask;                             // 0x18
    _CharParticleFX pParticleFX[128];               // 0x20
    CharParticleFXContainer particleContainer;      // 0x3020
    _CharGSObjectFX pObjectFX[48];                  // 0x30F0
    CharGSObjectFXContainer objectContainer;        // 0x51F0
    CharParticleFX *pSupaParticles[4];              // 0x5284
};    // 0x52A0 bytes
typedef _WolverineFX WolverineFX;
union _FX_CHARACTER_SPECIFIC {
    BastionFX Bastion;                              // 0x0
    BeastFX Beast;                                  // 0x0
    BishopFX Bishop;                                // 0x0
    BlobFX Blob;                                    // 0x0
    BpsylockeFX Bpsylocke;                          // 0x0
    CyclopsFX Cyclops;                              // 0x0
    DarkphoenixFX Darkphoenix;                      // 0x0
    ForgeFX Forge;                                  // 0x0
    GambitFX Gambit;                                // 0x0
    HavokFX Havok;                                  // 0x0
    JuggernautFX Juggernaut;                        // 0x0
    LadydeathFX Ladydeath;                          // 0x0
    MagnetoFX Magneto;                              // 0x0
    MystiqueFX Mystique;                            // 0x0
    NightcrawlerFX Nightcrawler;                    // 0x0
    PhoenixFX Phoenix;                              // 0x0
    PsylockeFX Psylocke;                            // 0x0
    PyroFX Pyro;                                    // 0x0
    RogueFX Rogue;                                  // 0x0
    Sentinel_aFX Sentinel_a;                        // 0x0
    Sentinel_bFX Sentinel_b;                        // 0x0
    SabretoothFX Sabretooth;                        // 0x0
    StormFX Storm;                                  // 0x0
    ToadFX Toad;                                    // 0x0
    WolverineFX Wolverine;                          // 0x0
};    // 0x52A0 bytes
typedef _FX_CHARACTER_SPECIFIC FX_CHARACTER_SPECIFIC;
struct _FX_CHARACTER {
    int iBaseMeshID;                                // 0x0
    int iFileCount;                                 // 0x4
    CHARACTER_FX_FILE *pFileList;                   // 0x8
    FX_CHARACTER_SPECIFIC charFX;                   // 0x10
};    // 0x52B0 bytes
typedef _FX_CHARACTER FX_CHARACTER;
struct _GamePhysicBitFlags {
    unsigned int bitPlayerCollision : 2;            // 0x0
    unsigned int : 30;                              // 0x0
};    // 0x4 bytes
typedef _GamePhysicBitFlags GamePhysicBitFlags;
class GamePhysic {
public:
    pxVec4f m_vecCharVelocity[2];                   // 0x0
    float m_fCharVelocity[2];                       // 0x20
private:
    PhysicsGroupArray m_BreakGroupArray;            // 0x28
    MEFile *pMEFile;                                // 0x30
    pxVec4f m_fCharPos[2];                          // 0x40
    pxVec4f m_fCharPosPrev[2];                      // 0x60
    float m_fCharRadius[2];                         // 0x80
    int m_iMindControlThrowSpeed;                   // 0x88
    int m_iMindControlFrameDelayCount;              // 0x8C
    bool m_MindControlSuccess;                      // 0x90
    pxVec4f m_vecCollisionSeparation;               // 0xA0
    int m_strictBreakGroupAllowed;                  // 0xB0
    PHYSIC_INFO *m_pPhysicInfoWallCollision;        // 0xB4
    float m_fWallCollisionOverlap;                  // 0xB8
    float m_fWallImpactVelocity;                    // 0xBC
    unsigned int m_iPhysicBits;                     // 0xC0
    GamePhysicBitFlags m_iGPBitFlgs;                // 0xC4
    bool m_bCamCharacterRepos;                      // 0xC8
    int m_iPhysicsElements;                         // 0xCC
    PHYSIC_INFO *m_pPhysicsElements;                // 0xD0
    int m_iActiveSoundEffects;                      // 0xD4
    Cell **pArenaCells;                             // 0xD8
    PHYSIC_INFO *m_pPhysicInfoList;                 // 0xDC
    PHYSIC_INFO *m_FadeThese[200];                  // 0xE0
    char m_FadeValue[200];                          // 0x400
    int m_NextFade;                                 // 0x4C8
public:
    GamePhysic();
    ~GamePhysic();
    void Init();
    bool Physics_Extract_Arena_Physics_Bits(MEFile *pFile, VarList_Physics *pPhysicVarList, int iElements);
    bool Physics_Extract_Arena_User_Data(MEFile *pFile);
    bool Physics_Extract_Arena_Material_Bits(MEFile *pFile, VarList_ObjectMat *pObjMatVarList, int iElements);
    bool Physics_Extract_Arena_Particle_Bits(MEFile *pFile, VarList_PhysicParticles *pPhysicParticlesVarList, int iElements);
    bool Physics_Extract_Arena_Sound_Bits(MEFile *pFile, VarList_PhysicSounds *pPhysicSoundsVarList, int iElements);
    bool Physics_Extract_Arena_Visible_Bits(MEFile *pFile, VarList_Visible *pPhysicVarList, int iElements);
    void Physics_Final_Arena_Setup();
    void UpdatePhysics();
    void UpdateSoundEffects();
    void UpdateAllCharacterPositions(int iCharID);
    void ResetObject(PHYSIC_INFO *pPhysicInfo);
    void ResetBrokenObjects();
    bool IsGroupBroken(int group);
    void GroupMakeEasyBreak(int group);
    void PhysicInfoAddMember(PHYSIC_INFO *pPhysicInfo);
    void PhysicInfoRemoveMember(PHYSIC_INFO *pPhysicInfo);
    void InitiateBreakGroup(int iBreakableGroupID);
    void GenerateObjectWorldBoundsXYZ(PHYSIC_INFO *pPhysicInfo, pxVec4f *pWorldPos);
    void GenerateObjectWorldBoundsXZ(PHYSIC_INFO *pPhysicInfo, pxVec4f *pWorldPos, float *vecPos, float *vecRot);
    void TimeBomb(G_Object_Type *pCharacter, int iRadius);
    void GroupSetRotation(PHYSIC_INFO *pParent, float *vecAnglesFP);
    bool CheckSphereToBox(float *vecBoxPosition, float *vecBoxAngles, float fBoxRadius, pxVec4f *pVecBox, float *vecSpherePosition, float fSphereRadius);
    void ThisGroupCanBreak(int group);
    bool MindControlStart(G_Object_Type *pCharacter);
    void MindControlSuccess();
    bool InitiateMindControl(G_Object_Type *pCharacter, int iSpeed, int iDelayFrameCount, int iThrowSpeed);
    PHYSIC_INFO *FindPhysicsObject(int iSubObject);
private:
    bool InitSubObjects(VarList_Physics *pPhysicVarList, int iTotalElements);
    void InitSubObject(PHYSIC_INFO *pPI);
    float GetMaterialDensity(int iMaterialType);
    float GetMaterialBounciness(int iMaterialType);
    int GetNonWallElements(VarList_Physics *pPhysicVarList, int iTotalElements);
    void StandardPhysicsBoxCollision(PHYSIC_INFO *pPhysicInfo);
    bool CheckBoxCollisionsWithCharacters(PHYSIC_INFO *);
    void CheckBoxCollisionWithGround(PHYSIC_INFO *pPI);
    void DoBoxGroundCollision(PHYSIC_INFO *, float *);
    int CharacterAndObjectWithinGridSpace(int iCharacterNum, PHYSIC_INFO *pPI);
    void CameraReposCharacter();
    void CalcCharacterVelocity(int iCharID);
    bool CharactersToGroupCollision(PHYSIC_INFO *pPhysicInfo);
    bool ShouldCollisionBeTested(PHYSIC_INFO *pPhysicInfo, G_Object_Type *pPlayer);
    bool ShouldObjectBreak(PHYSIC_INFO *pPhysicInfo, G_Object_Type *pPlayer, float fVelocity);
    void ObjectsToObjectsCollision();
    bool SphereToLineIntersection(pxVec4f *pVecPos, float fRadius);
    bool CheckPlayersToObjectSphere(PHYSIC_INFO *pPhysicInfo, int iPlayerID);
    bool CheckPlayersToObjectBox(PHYSIC_INFO *pPhysicInfo, int iPlayerID);
    bool CheckObjectToWalls(float *vecPosition, float fRadius);
    void WallImpact();
    bool CheckObjectToObject(PHYSIC_INFO *pPI1, PHYSIC_INFO *pPI2);
    bool CheckSphereToObjectSphere(PHYSIC_INFO *pPhysicInfo, PHYSIC_INFO *pCheckingPhysicInfo);
    bool CheckSphereToObjectBox(PHYSIC_INFO *pPhysicInfo, float *vecPosition, float *vecPrevPosition, float fRadius, int iPlayerID);
    float GetCharacterRadius(void *pVChar, int iPlayerID);
    void SeperateCharacterObject(PHYSIC_INFO *pPhysicInfo);
    void SeperateObjectObject(PHYSIC_INFO *pPhysicInfo, PHYSIC_INFO *pCollidedPhysicInfo);
    void MoveObject(PHYSIC_INFO *pPhysicInfo, float *vecMovement);
    static void FallingObjectCollisionCallback(PHYSICS_MODEL *pPM);
    static void FallingObjectFinishedCallback(PHYSICS_MODEL *pPM);
    static void FallingObjectFrameCallback(PHYSICS_MODEL *pPM);
    bool BreakingObjectAgainstBreakCollide(PHYSIC_INFO *pPhysicInfo, float *pfFloorY);
    void BreakingObjectGroupStart(PHYSIC_INFO *pPhysicInfo);
    PHYSICS_MODEL *BreakingObjectStart(PHYSIC_INFO *pPhysicInfo);
    static void BreakingObjectFrameCallback(PHYSICS_MODEL *pPM);
    static void BreakingObjectFinishedCallback(PHYSICS_MODEL *pPM);
    static void ParticleEmitterUpdateCallback(ARENA_PARTICLE_GEN *pArenaPGen);
    static void ParticleEmitterFinishedCallback(ARENA_PARTICLE_GEN *pArenaPGen);
    PHYSICS_MODEL *StartObjectMindControl(PHYSIC_INFO *pPhysicInfo, int iSpeed, int iObjectMindControlID);
    static void MindControlObjectFrameCallback(PHYSICS_MODEL *pPM);
    static void MindControlObjectCollisionCallback(PHYSICS_MODEL *pPM);
    static void MindControlObjectFinishedCallback(PHYSICS_MODEL *pPM);
    void TriggerFallingObject(PHYSIC_INFO *pPhysicInfo);
    void TriggerParticleEffect(PHYSIC_INFO *pPhysicInfo, PHYSIC_PARTICLE_EVENT eEvent);
    void TriggerSoundEffect(PHYSIC_INFO *pPhysicInfo, PHYSIC_SOUND_EVENT eEvent);
    bool SetObjectGroup(int iSubObject, int iGroupID, PHYSIC_GROUP_TYPE eType);
    PHYSIC_INFO *GetNextVisiblePhysicInfo(PHYSIC_INFO *);
};    // 0x4D0 bytes
struct _StoryProgData {
    bool bChoiceChar;                               // 0x0
    bool bAI_Off;                                   // 0x4
    short prevDifficulty;                           // 0x8
    short currentDifficulty;                        // 0xA
    short currMapId;                                // 0xC
    short currArena;                                // 0xE
    short prevArena;                                // 0x10
    short currSubArenaId;                           // 0x12
    short currSubArena;                             // 0x14
    short prevSubArena;                             // 0x16
    short currMatch;                                // 0x18
    short effectsVolume;                            // 0x1A
    short musicVolume;                              // 0x1C
    short currCharId;                               // 0x1E
    short prevCharId;                               // 0x20
    short currOppId;                                // 0x22
    short prevOppId;                                // 0x24
    short maxOpponents;                             // 0x26
    short opponentsId[6];                           // 0x28
    short introFMV;                                 // 0x34
    short outroFMV;                                 // 0x36
};    // 0x38 bytes
typedef _StoryProgData StoryProgData;
struct param_tag {
    param_player_info_tag param_player_info[2];     // 0x0
    int arena_type;                                 // 0x38
    int arena_sub_type;                             // 0x3C
    int game_mode;                                  // 0x40
    int number_of_rounds;                           // 0x44
    int round_length;                               // 0x48
    int effect_vol;                                 // 0x4C
    int music_vol;                                  // 0x50
    SOUND_MODE audio_mode;                          // 0x54
    JOYPADDEF custom_joypads[2];                    // 0x58
    int screen_x;                                   // 0x78
    int screen_y;                                   // 0x7C
    int vibration[2];                               // 0x80
    int game_difficult;                             // 0x88
    int play_demo_f;                                // 0x8C
    int unlockedChar;                               // 0x90
    int unlockedMap;                                // 0x94
    int unknown_98;    // our name                  // 0x98
    int unknown_9C;    // our name                  // 0x9C
    int unlockedSkin;                               // 0xA0
    int unlockedAssets[4];    // our name           // 0xA4
    int movie_flag;                                 // 0xB4
    int movie_volume;                               // 0xB8
    int survival_wins[25];                          // 0xBC
    int versus_wins[2];                             // 0x120
    StoryProgData story_progression;    // our name // 0x128
};    // 0x160 bytes
struct _StoryMapData {
    short arenaType;                                // 0x0
    short maxCharacters;                            // 0x2
    short charactersId[6];                          // 0x4
    short maxOpponents;                             // 0x10
    short opponentsId[6];                           // 0x12
};    // 0x1E bytes
typedef _StoryMapData StoryMapData;
struct _StoryMatchData {
    bool bDesignateChar;                            // 0x0
    short designateChar;                            // 0x4
    short designateOpponent;                        // 0x6
    short matchArena;                               // 0x8
    short maxSubArena;                              // 0xA
    short subArena[10];                             // 0xC
    short subArenaId[10];                           // 0x20
    short iDifficulty;                              // 0x34
    short iStage;                                   // 0x36
    short sNum_Rounds;                              // 0x38
    int iSpecial_Match_f;                           // 0x3C
};    // 0x40 bytes
typedef _StoryMatchData StoryMatchData;
struct _StoryFMVData {
    short outroFMV[25];                             // 0x0
    short outroAsset[25];    // our name            // 0x32
};    // 0x64 bytes
typedef _StoryFMVData StoryFMVData;
struct _SS_TIMER_POS {
    int x;                                          // 0x0
    int y;                                          // 0x4
    int iBase_Off_x;                                // 0x8
    int iBase_Off_y;                                // 0xC
    int iText_y;                                    // 0x10
    float fText_Scale;                              // 0x14
    float xs;                                       // 0x18
    float ys;                                       // 0x1C
    int iOff_y[2];                                  // 0x20
    int iOff_x[5];                                  // 0x28
    int iTime[5];                                   // 0x3C
    int iDig_Reset[5];                              // 0x50
    int iTime_Reset[5];                             // 0x64
    bool bTime_Over_f;                              // 0x78
    bool bComplete;                                 // 0x7C
    char bOpponent_Beaten_f;    // our name         // 0x80
};    // 0x84 bytes
typedef _SS_TIMER_POS SS_TIMER_POS;
struct _STORY_CONTINUE {
    int x;                                          // 0x0
    int y;                                          // 0x4
    int iOff_x1;                                    // 0x8
    int iOff_y1;                                    // 0xC
    int iOff_y2;                                    // 0x10
    int iOff_y3;                                    // 0x14
    int iLoop;                                      // 0x18
    int iTime_Delay;                                // 0x1C
    int iDim;                                       // 0x20
    int iBright;                                    // 0x24
    float fScale1;                                  // 0x28
    float fScale2;                                  // 0x2C
    float fScale3;                                  // 0x30
    float fScale4;                                  // 0x34
    pxVec4f vecNo_Controller_Pos;                   // 0x40
    pxVec4f vecNo_Controller_Scale;                 // 0x50
    int iYNo_Controller_Offset[3];                  // 0x60
    float fScale_Curr[2];                           // 0x6C
    int iBright_Curr[2];                            // 0x74
    int iOff_Curr_y[2];                             // 0x7C
    float fDirect_Pos[4][3];                        // 0x84
    int iTypeText[4];    // our name                // 0xB4
    int iSelected;                                  // 0xC4
    int iType;                                      // 0xC8
    int iConfirm_f;                                 // 0xCC
    int iNo_Controller_f;                           // 0xD0
    int iPrev_Timer_Pause;                          // 0xD4
    int iTimer_Active_f;                            // 0xD8
    int iSound_Forward_f;                           // 0xDC
    int iSound_Back_f;                              // 0xE0
    int iSound_Direction_f;                         // 0xE4
    int iSound_Error_f;                             // 0xE8
    GS_Object_Type *sobject_p;                      // 0xEC
};    // 0xF0 bytes
typedef _STORY_CONTINUE STORY_CONTINUE;
struct _SCS_CHAR_INFO {
    int iChar;                                      // 0x0
    pxVec4f vecPos;                                 // 0x10
    int iSelect_Index[4];                           // 0x20
};    // 0x30 bytes
typedef _SCS_CHAR_INFO SCS_CHAR_INFO;
struct _SCS_MAP_INFO {
    enSCS_AVAILABLE iAvailable;                     // 0x0
    int pObj_Id[3];                                 // 0x4
    int iNum_Chars;                                 // 0x10
    _SCS_CHAR_INFO pChars[6];                       // 0x20
};    // 0x140 bytes
typedef _SCS_MAP_INFO SCS_MAP_INFO;
struct _SCS_PART_INFO {
    pxVec4f vecPos;                                 // 0x0
};    // 0x10 bytes
typedef _SCS_PART_INFO SCS_PART_INFO;
struct _SCS_STORY_CHAR_SELECT {
    float fStart_Scale;                             // 0x0
    float fEnd_Scale;                               // 0x4
    int iIntro_Time;                                // 0x8
    int iFlash_Alpha_Start;                         // 0xC
    int iFlash_Alpha_Adj;                           // 0x10
    int iYText_Offsets[2];                          // 0x14
    _SCS_MAP_INFO pMap[9];                          // 0x20
    _SCS_PART_INFO pPart[3];                        // 0xB60
    int iState;                                     // 0xB90
    int iChar_Index;                                // 0xB94
    int iIntro_Count;                               // 0xB98
    float fCurr_Scale;                              // 0xB9C
    float fAdj_Scale;                               // 0xBA0
};    // 0xBB0 bytes
typedef _SCS_STORY_CHAR_SELECT SCS_STORY_CHAR_SELECT;
struct ASYNC_FILE_DEF_tag {
    short file;                                     // 0x0
    short mem;                                      // 0x2
    char *ptr;                                      // 0x4
    int length;                                     // 0x8
    void *data;                                     // 0xC
    ASYNC_FLAGS flags;                              // 0x10
    int (*func)(ASYNC_FILE_DEF_tag *);              // 0x14
};    // 0x18 bytes
typedef ASYNC_FILE_DEF_tag ASYNC_FILE_DEF;
typedef struct {
    int flag;                                       // 0x0
    int state;                                      // 0x4
    int count;                                      // 0x8
    ASYNC_FILE_DEF *file;                           // 0xC
    ASYNC_FILE_DEF_tag list[201];                   // 0x10
} ASYNC_DEF;    // 0x12E8 bytes
struct _PRES_MODEL_LOOKUP {
    int iTex_Id;                                    // 0x0
    int iModel_Id;                                  // 0x4
    int iSound_Id;                                  // 0x8
    int iSound_Pitch;                               // 0xC
    int iSound_Volume;                              // 0x10
};    // 0x14 bytes
typedef _PRES_MODEL_LOOKUP PRES_MODEL_LOOKUP;
struct _PRES_CHAR_LOOKUP {
    MASTER_ENUM iModel_Id;                          // 0x0
    float fScale;                                   // 0x4
};    // 0x8 bytes
typedef _PRES_CHAR_LOOKUP PRES_CHAR_LOOKUP;
struct _WS_START_DEF {
    enWS_SIDE iDir;                                 // 0x0
    float fHeight;                                  // 0x4
    float fScale;                                   // 0x8
    int iFade_Delay;                                // 0xC
    int iStart_Delay;                               // 0x10
};    // 0x14 bytes
typedef _WS_START_DEF WS_START_DEF;
struct _WS_MOVE {
    float fZCam_Offset;                             // 0x0
    float fZObj_Offset[2];                          // 0x4
    float fYObj_Offset[2];                          // 0xC
    float fXStart;                                  // 0x14
    float fXRot;                                    // 0x18
    float fXVel;                                    // 0x1C
    int iPause;                                     // 0x20
    int iFade;                                      // 0x24
    float fXEnd[2];                                 // 0x28
    int iColor[2][3];                               // 0x30
    _WS_START_DEF WS_Gen[18];                       // 0x48
    WS_START_DEF WS_Char;                           // 0x1B0
};    // 0x1C4 bytes
typedef _WS_MOVE WS_MOVE;
struct _WORD_SLIDE {
    int iState;                                     // 0x0
    int iPause_Count;                               // 0x4
    int iFade_Delay;                                // 0x8
    int iStart_Delay;                               // 0xC
    float fHeight;                                  // 0x10
    float fScale;                                   // 0x14
    float fXStart;                                  // 0x18
    float fXVel;                                    // 0x1C
    float fXEnd[2];                                 // 0x20
    float fXCur_Pos[2];                             // 0x28
    enWS_SIDE iDirection;                           // 0x30
    MASTER_ENUM iModel_Id[2];                       // 0x34
    GS_Object_Type *pGSObject[2];                   // 0x3C
};    // 0x44 bytes
typedef _WORD_SLIDE WORD_SLIDE;
struct _CON_OBJECT {
    pxVec4f vecStart_Pos;                           // 0x0
    pxVec4f vecEnd_Pos;                             // 0x10
    pxVec4f vecRot;                                 // 0x20
    pxVec4f vecColor;                               // 0x30
    float fScale;                                   // 0x40
    MASTER_ENUM Model_Id;                           // 0x44
    pxVec4f vecCurrent_Pos;                         // 0x50
    pxVec4f vecAdjust_Pos;                          // 0x60
    GS_Object_Type *pGSObject;                      // 0x70
};    // 0x80 bytes
typedef _CON_OBJECT CON_OBJECT;
struct _PAUSE_OPTIONS {
    int iText;    // our name                       // 0x0
    pxVec4f vecPos;                                 // 0x10
};    // 0x20 bytes
typedef _PAUSE_OPTIONS PAUSE_OPTIONS;
struct _MOVE_LIST {
    int iLine_Space;                                // 0x0
    float fScale;                                   // 0x4
    pxVec4f vecBase_Pos;                            // 0x10
    pxVec4f vecBase_Name_Pos[2];                    // 0x20
    char *pcMove[25][500];                          // 0x40
    int iIndex[2];                                  // 0xC390
    int iNum_Moves;                                 // 0xC398
};    // 0xC3A0 bytes
typedef _MOVE_LIST MOVE_LIST;
struct _IGM_TEXT_HOR_ID {
    int iNum_Index;                                 // 0x0
    int pList_Id[20];                               // 0x4
    int iIndex;                                     // 0x54
};    // 0x58 bytes
typedef _IGM_TEXT_HOR_ID IGM_TEXT_HOR_ID;
struct _IGM_TEXT_MENU {
    pxVec4f vecPos_Base;                            // 0x0
    pxVec4f vecPos_Space;                           // 0x10
    pxVec4f vecPos_Lit;                             // 0x20
    pxVec4f vecColor_Dim;                           // 0x30
    pxVec4f vecColor_Lit;                           // 0x40
    pxVec4f vecScale_Dim;                           // 0x50
    pxVec4f vecScale_Lit;                           // 0x60
    int pList_Id[20];                               // 0x70
    _IGM_TEXT_HOR_ID pList_Hor_Id[20];              // 0xC0
    int iIndex;                                     // 0x7A0
    int iSub_Index;                                 // 0x7A4
    pxVec4f vecPos_Current;                         // 0x7B0
    _IGM_TEXT_HOR_ID pBackup_List_Hor_Id[20];       // 0x7C0
};    // 0xEA0 bytes
typedef _IGM_TEXT_MENU IGM_TEXT_MENU;
struct _IGM_PRACTICE_MENU {
    IGM_TEXT_MENU Main_Menu;                        // 0x0
    IGM_TEXT_MENU Options_Menu;                     // 0xEA0
    IGM_TEXT_MENU Record_Menu;                      // 0x1D40
    IGM_TEXT_MENU Toggle_Main_Menu;                 // 0x2BE0
    IGM_TEXT_MENU Toggle_Character_Menu;            // 0x3A80
    IGM_TEXT_MENU Toggle_Arena_Menu;                // 0x4920
    IGM_TEXT_MENU Toggle_Confirm_Menu;              // 0x57C0
    enIGM_PRACTICE_MENU iMenu_Index;                // 0x6660
    int iFill_Supers_f;                             // 0x6664
    int iAuto_Block_Count;                          // 0x6668
    int iNo_Sequences_f;                            // 0x666C
    int iReload_From_Menu_f;                        // 0x6670
    int iDummy_On_Controller_f;                     // 0x6674
    enIGM_LAST_PL_REC iLast_Player_Recorded;        // 0x6678
};    // 0x6680 bytes
typedef _IGM_PRACTICE_MENU IGM_PRACTICE_MENU;
struct _CONTINUE {
    pxVec4f vecBase_Pos;                            // 0x0
    pxVec4f vecPause_Offset;                        // 0x10
    pxVec4f vecPause_Offset_Move_List;              // 0x20
    pxVec4f vecSprite_Pause_Offset;                 // 0x30
    int iIntro_Time;                                // 0x40
    int iPause_Intro_Time;                          // 0x44
    int iPause_Move_List_Intro_Time;                // 0x48
    int iCon_Rem_Intro_Time;                        // 0x4C
    int iContinue_Time;                             // 0x50
    int iFinal_Time;                                // 0x54
    int iSprite_Pos[2];                             // 0x58
    float fPause_Menu_Scale_Small;                  // 0x60
    float fPause_Menu_Scale_Large;                  // 0x64
    float fPause_Menu_Pos_Adjust;                   // 0x68
    pxVec4f vecBackground_Scale;                    // 0x70
    pxVec4f vecBackground_Pos;                      // 0x80
    pxVec4f vecBackground_Color;                    // 0x90
    pxVec4f vecNum_Scale;                           // 0xA0
    pxVec4f vecNum_Pos;                             // 0xB0
    pxVec4f vecNum_Color;                           // 0xC0
    pxVec4f vecNumber_Scale_Adj;                    // 0xD0
    pxVec4f vecStart_Move_List_Background[2];       // 0xE0
    pxVec4f vecEnd_Move_List_Background[2];         // 0x100
    pxVec4f vecMove_List_Background_Scale[2];       // 0x120
    pxVec4f vecConfirm_Pos;                         // 0x140
    _CON_OBJECT pPart[17];                          // 0x150
    _PAUSE_OPTIONS pPause[3];                       // 0x9D0
    _PAUSE_OPTIONS pPause_Confirm[2];               // 0xA30
    MOVE_LIST Move_List_Text;                       // 0xA70
    IGM_PRACTICE_MENU Practice;                     // 0xCE10
    int iState;                                     // 0x13490
    int iNum_State;                                 // 0x13494
    int iIntro_Count;                               // 0x13498
    int iContinue_Count;                            // 0x1349C
    int iFinal_Count;                               // 0x134A0
    int iChoice_Confirmed;                          // 0x134A4
    int iPause_Option_Selected;                     // 0x134A8
    int iPause_Confirm_Option_Selected;             // 0x134AC
    pxVec4f vecCurrent_Pause_Offset;                // 0x134B0
    pxVec4f vecCurrent_Pause_Offset_Move_List;      // 0x134C0
    pxVec4f vecCurrent_Sprite_Pause_Offset;         // 0x134D0
    pxVec4f vecSprite_Pause_Offset_Adj;             // 0x134E0
    pxVec4f vecBackground_Scale_Adj;                // 0x134F0
    pxVec4f vecBackground_Current_Scale;            // 0x13500
    pxVec4f vecNumber_Current_Scale;                // 0x13510
    pxVec4f vecCurrent_Move_List_Background[2];     // 0x13520
    pxVec4f vecMove_List_Background_Adj[2];         // 0x13540
    float fTop_Panel_Scale_Adj;                     // 0x13560
    float fPause_Menu_Moves_Font_Slide_Offset;      // 0x13564
    float fTop_Panel_Current_Scale;                 // 0x13568
    enEXIT_ASAP iExit_Asap;                         // 0x1356C
    int iNo_Choice_Count;                           // 0x13570
    GS_Object_Type *pGSObject[4];                   // 0x13574
};    // 0x13590 bytes
typedef _CONTINUE CONTINUE;
typedef struct {
    float run;                                      // 0x0
    float dash_back;                                // 0x4
    float dash_forward;                             // 0x8
    float walk_back;                                // 0xC
    float walk_forward;                             // 0x10
    float step_left;                                // 0x14
    float step_right;                               // 0x18
    float forward_eight_way;                        // 0x1C
    float side_eight_way;                           // 0x20
    float backward_eight_way;                       // 0x24
    float alternate_stance_1_back;                  // 0x28
    float alternate_stance_1_forward;               // 0x2C
    float alternate_stance_1_left;                  // 0x30
    float alternate_stance_1_right;                 // 0x34
    float alternate_stance_2_back;                  // 0x38
    float alternate_stance_2_forward;               // 0x3C
    float alternate_stance_2_left;                  // 0x40
    float alternate_stance_2_right;                 // 0x44
    float fDash_Friction;                           // 0x48
    float fDash_Friction_Adj;                       // 0x4C
} MOVE_SPEEDS;    // 0x50 bytes
struct _SCREEN_FLASH {
    int iBase_Alpha;                                // 0x0
    int iActive;                                    // 0x4
    int iTime;                                      // 0x8
    int iFlag;                                      // 0xC
    float fAlpha;                                   // 0x10
    float fAlpha_Amount;                            // 0x14
    GS_Object_Type *pGSObject;                      // 0x18
};    // 0x1C bytes
typedef _SCREEN_FLASH SCREEN_FLASH;
struct _COMBO_DISPLAY_VALUES {
    int iStart_Rate;                                // 0x0
    int iCount;                                     // 0x4
    int iHits_x1;                                   // 0x8
    int iHits_x2;                                   // 0xC
    int iHits_Offset1;                              // 0x10
    int iHits_Offset2;                              // 0x14
    int iHits_y;                                    // 0x18
    int iHits_Offest_y;                             // 0x1C
    int iRate_x1;                                   // 0x20
    int iRate_x2;                                   // 0x24
    int iRate_Offset1;                              // 0x28
    int iRate_Offset2;                              // 0x2C
    int iRate_y;                                    // 0x30
};    // 0x34 bytes
typedef _COMBO_DISPLAY_VALUES COMBO_DISPLAY_VALUES;
struct tagCHARACTER_PANEL_INFO {
    short picOffsetX;                               // 0x0
    short picOffsetY;                               // 0x2
    short picFlip_f;                                // 0x4
    short enumeration;                              // 0x6
    short nameOffsetX;                              // 0x8
    short nameOffsetY;                              // 0xA
    short numCounters;                              // 0xC
    short counterRate;                              // 0xE
};    // 0x10 bytes
typedef tagCHARACTER_PANEL_INFO CHARACTER_PANEL_INFO;
typedef tagCHARACTER_PANEL_INFO CPI;
struct tagPLAYER_PANEL_POS {
    short picX;                                     // 0x0
    short picY;                                     // 0x2
    short nameX;                                    // 0x4
    short nameY;                                    // 0x6
    short energyMeterX;                             // 0x8
    short energyMeterY;                             // 0xA
    short counterMeterX;                            // 0xC
    short counterMeterY;                            // 0xE
    short xMeterX;                                  // 0x10
    short xMeterY;                                  // 0x12
    short roundsX;                                  // 0x14
    short roundsY;                                  // 0x16
    short superMeterX;                              // 0x18
    short superMeterY;                              // 0x1A
    short sFlyX;                                    // 0x1C
    short sFlyY;                                    // 0x1E
    short sFly_CountX;                              // 0x20
    short sFly_CountY;                              // 0x22
};    // 0x24 bytes
typedef tagPLAYER_PANEL_POS PLAYER_PANEL_POS;
typedef tagPLAYER_PANEL_POS PPP;
struct tagTIMER_INFO {
    short tens;                                     // 0x0
    short ones;                                     // 0x2
    short decimal;                                  // 0x4
    short fraction;                                 // 0x6
    short xGraphic;                                 // 0x8
    short pad;                                      // 0xA
};    // 0xC bytes
typedef tagTIMER_INFO TIMER_INFO;
struct tagGENERAL_PANEL_INFO {
    TIMER_INFO timer;                               // 0x0
};    // 0xC bytes
typedef tagGENERAL_PANEL_INFO GENERAL_PANEL_INFO;
struct tagPIC_INFO {
    short pic;                                      // 0x0
    short pad;                                      // 0x2
};    // 0x4 bytes
typedef tagPIC_INFO PIC_INFO;
struct tagNAME_INFO {
    short name;                                     // 0x0
};    // 0x2 bytes
typedef tagNAME_INFO NAME_INFO;
struct tagENERGY_METER_INFO {
    short frame;                                    // 0x0
    short back;                                     // 0x2
    short redBar;                                   // 0x4
    short greenBar;                                 // 0x6
};    // 0x8 bytes
typedef tagENERGY_METER_INFO ENERGY_METER_INFO;
struct tagCOUNTER_METER_INFO {
    short endFrame;                                 // 0x0
    short endBack;                                  // 0x2
    short endYellowBar;                             // 0x4
    short midFrame[4];                              // 0x6
    short midBack[4];                               // 0xE
    short midYellowBar[4];                          // 0x16
    short pad;                                      // 0x1E
};    // 0x20 bytes
typedef tagCOUNTER_METER_INFO COUNTER_METER_INFO;
struct tagX_METER_INFO {
    short frame;                                    // 0x0
    short back;                                     // 0x2
    short xLeft;                                    // 0x4
    short xRight;                                   // 0x6
    short yellowBarLeft;                            // 0x8
    short yellowBarRight;                           // 0xA
    short xSolid;                                   // 0xC
    short xEffect;                                  // 0xE
};    // 0x10 bytes
typedef tagX_METER_INFO X_METER_INFO;
struct tagROUNDS_INFO {
    short xGraphic[5];                              // 0x0
    short wins[5];                                  // 0xA
};    // 0x14 bytes
typedef tagROUNDS_INFO ROUNDS_INFO;
struct tagSUPER_METER_INFO {
    short frame[3];                                 // 0x0
    short bar[3];                                   // 0x6
    short outline[3];                               // 0xC
    short symbol[3];                                // 0x12
    short button;                                   // 0x18
    short arrow;                                    // 0x1A
};    // 0x1C bytes
typedef tagSUPER_METER_INFO SUPER_METER_INFO;
struct tagPLAYER_PANEL_INFO {
    PIC_INFO pic;                                   // 0x0
    NAME_INFO name;                                 // 0x4
    ENERGY_METER_INFO energyMeter;                  // 0x6
    COUNTER_METER_INFO counterMeter;                // 0xE
    X_METER_INFO xMeter;                            // 0x2E
    ROUNDS_INFO rounds;                             // 0x3E
    SUPER_METER_INFO superMeter;                    // 0x52
};    // 0x6E bytes
typedef tagPLAYER_PANEL_INFO PLAYER_PANEL_INFO;
struct tagPANEL_POS {
    short timerX;                                   // 0x0
    short timerY;                                   // 0x2
    tagPLAYER_PANEL_POS playerPanelPos[2];          // 0x4
};    // 0x4C bytes
typedef tagPANEL_POS PANEL_POS;
struct PANEL_INFO {
    PANEL_POS panelPos;                             // 0x0
    GENERAL_PANEL_INFO generalPanel;                // 0x4C
    tagPLAYER_PANEL_INFO playerPanel[2];            // 0x58
};    // 0x134 bytes
struct tagXMETER_ANIM {
    unsigned short action;                          // 0x0
    unsigned short rate;                            // 0x2
    short currentMove;                              // 0x4
    short maxWidth;                                 // 0x6
    short baseX;                                    // 0x8
    short baseU;                                    // 0xA
    short direction;                                // 0xC
    short accel;                                    // 0xE
    short hitXbaseX;                                // 0x10
    short hitXbaseY;                                // 0x12
};    // 0x14 bytes
typedef tagXMETER_ANIM XMETER_ANIM;
struct tagSUPER_BAR_ANIM {
    short barWidth;                                 // 0x0
    short baseX;                                    // 0x2
    char state;                                     // 0x4
    short counter;                                  // 0x6
    short transferToIndex;                          // 0x8
};    // 0xA bytes
typedef tagSUPER_BAR_ANIM SUPER_BAR_ANIM;
struct tagENERGY_METER_ANIM {
    short health;                                   // 0x0
    short regen;                                    // 0x2
    short barWidth;                                 // 0x4
    short baseX;                                    // 0x6
};    // 0x8 bytes
typedef tagENERGY_METER_ANIM ENERGY_METER_ANIM;
typedef struct {
    short file;                                     // 0x0
    short type;                                     // 0x2
    int texnum;                                     // 0x4
} PANELTEXTUREINFO;    // 0x8 bytes
typedef struct {
    unsigned char u0;                               // 0x0
    unsigned char v0;                               // 0x1
    unsigned char u1;                               // 0x2
    unsigned char v1;                               // 0x3
} UV_INFO;    // 0x4 bytes
struct tagCOMBO_COUNTER {
    int numHits;                                    // 0x0
    int display_f;                                  // 0x4
    unsigned char red;                              // 0x8
    unsigned char green;                            // 0x9
    unsigned char blue;                             // 0xA
    int counter;                                    // 0xC
};    // 0x10 bytes
typedef tagCOMBO_COUNTER COMBO_COUNTER;
struct _SPRITE_FLASH {
    int iOriginal_Color[3];                         // 0x0
    int iFade_Amount[3];                            // 0xC
    GS_Object_Type *sobject_p;                      // 0x18
};    // 0x1C bytes
typedef _SPRITE_FLASH SPRITE_FLASH;
struct _SUPER_NUMER {
    int iState;                                     // 0x0
    int iAlready_Full_f;                            // 0x4
    int iSlide;                                     // 0x8
    float iScale_Adj_x;                             // 0xC
    float iScale_Adj_y;                             // 0x10
    short iAlpha_Adj;                               // 0x14
    int iEndX;                                      // 0x18
    int iSkew;                                      // 0x1C
    float fAdj_y;                                   // 0x20
    GS_Object_Type *pMeter_Sprite;                  // 0x24
};    // 0x28 bytes
typedef _SUPER_NUMER SUPER_NUMBER;
struct _PANEL_NUMBERS {
    int iID;                                        // 0x0
    GS_Object_Type *pPanel_Number_Sprite[3];        // 0x4
};    // 0x10 bytes
typedef _PANEL_NUMBERS PANEL_NUMBERS;
struct _PM_RGB {
    int iRGB[3];                                    // 0x0
};    // 0xC bytes
typedef _PM_RGB PM_RGB;
struct _BORDER_POSITIONS {
    int pBorder[2];                                 // 0x0
    int pGreen_Health[2];                           // 0x8
    int pRed_Health[2];                             // 0x10
    int pName[2];                                   // 0x18
    int pRounds[2];                                 // 0x20
    int pRound_Offset[2];                           // 0x28
    int pWins[2];                                   // 0x30
    int pWins_Times[2];                             // 0x38
    int pWins_Num[2];                               // 0x40
    int pTransfer1[2];                              // 0x48
    int pTransfer2[2];                              // 0x50
    int pTransfer3[2];                              // 0x58
    int pSup_Bar1[2];                               // 0x60
    int pSup_Bar2[2];                               // 0x68
    int pSup_Bar3[2];                               // 0x70
    int pSup_Bar4[2];                               // 0x78
    int pSup_Num1[2];                               // 0x80
    int pSup_Num2[2];                               // 0x88
    int pSup_Num3[2];                               // 0x90
    int pSup_Num4[2];                               // 0x98
    int pNo_Sup[2];                                 // 0xA0
    int iEnd_Sup_Num_x;                             // 0xA8
};    // 0xAC bytes
typedef _BORDER_POSITIONS BORDER_POSITIONS;
struct _PANEL_POSITIONS {
    int pBase[2];                                   // 0x0
    int pTime_Border[2];                            // 0x8
    int pTime_Base[2];                              // 0x10
    int pTime_Num[2];                               // 0x18
    _BORDER_POSITIONS pBorder[2];                   // 0x20
};    // 0x178 bytes
typedef _PANEL_POSITIONS PANEL_POSITIONS;
struct _SL_SPRITE {
    GS_Object_Type *pGSObject[4];                   // 0x0
    GS_Object_Type *pGSNo_Super;                    // 0x10
};    // 0x14 bytes
typedef _SL_SPRITE SL_SPRITE;
struct _BISHOP_CHARGE_DISPLAY {
    int iHeight;                                    // 0x0
    int iStart;                                     // 0x4
    int iEnd;                                       // 0x8
    int iXVel;                                      // 0xC
    int iXOff1;                                     // 0x10
    int iXOff2;                                     // 0x14
    int iStart_Count;                               // 0x18
    float fScale;                                   // 0x1C
    int iRgb1[3];                                   // 0x20
    int iRgb2[3];                                   // 0x2C
    int iRgb3[3];                                   // 0x38
    bool bActive;                                   // 0x44
    int iXCurrent;                                  // 0x48
    int iCount;                                     // 0x4C
    int iLevel;                                     // 0x50
};    // 0x54 bytes
typedef _BISHOP_CHARGE_DISPLAY BISHOP_CHARGE_DISPLAY;
struct _PANEL_SLIDE {
    bool bActive;                                   // 0x0
    int iSlide;                                     // 0x4
    int iBase_Pos[2];                               // 0x8
};    // 0x10 bytes
typedef _PANEL_SLIDE PANEL_SLIDE;
typedef struct {
    unsigned int flags;                             // 0x0
    pxVec4f point1;                                 // 0x10
    pxVec4f point2;                                 // 0x20
} NEW_WALLSECTION_DEF;    // 0x30 bytes
typedef struct {
    int count;                                      // 0x0
    int flags;                                      // 0x4
    NEW_WALLSECTION_DEF *walls;                     // 0x8
} NEW_BOUNDARY_DEF;    // 0xC bytes
typedef struct {
    int count;                                      // 0x0
    NEW_BOUNDARY_DEF *data;                         // 0x4
} NEW_COLLISION_DEF;    // 0x8 bytes
typedef struct {
    short object;                                   // 0x0
    unsigned short flags;                           // 0x2
    float angle;                                    // 0x4
    int break_group;                                // 0x8
    int only_break;                                 // 0xC
    unsigned int bitflags;                          // 0x10
} INTERACTION_DEF;    // 0x14 bytes
typedef struct {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
    float min_dist;                                 // 0xC
    float max_dist;                                 // 0x10
    float target_direction;                         // 0x14
    float target_angle;                             // 0x18
    float opponent_angle;                           // 0x1C
    float offset;                                   // 0x20
    TRANSITION_TYPE_ENUM type;                      // 0x24
    unsigned short attacker_animation;              // 0x28
    unsigned short opponent_animation;              // 0x2A
    char start_sub_arena;                           // 0x2C
    char end_sub_arena;                             // 0x2D
    short visibility_area;                          // 0x2E
    signed char transition_arena;                   // 0x30
    signed char transition_sub_arena;               // 0x31
    int flag;                                       // 0x34
    int spline;                                     // 0x38
    int instance_count;                             // 0x3C
    INTERACTION_DEF instances[32];                  // 0x40
} TRANSITION_ITEM;    // 0x2C0 bytes
typedef struct {
    int count;                                      // 0x0
    TRANSITION_ITEM *transition;                    // 0x4
} TRANSITION_DEF;    // 0x8 bytes
typedef struct {
    int count;                                      // 0x0
    NEW_WALLSECTION_DEF *ptr;                       // 0x4
} TRANSITION_SPLINE_DEF;    // 0x8 bytes
struct Fog_Struct {
    int r;                                          // 0x0
    int g;                                          // 0x4
    int b;                                          // 0x8
    int iNear;                                      // 0xC
    int iFar;                                       // 0x10
    int iMin;                                       // 0x14
    int iMax;                                       // 0x18
};    // 0x1C bytes
typedef Fog_Struct sFog;
struct _DANGER_TRANS {
    int iFade_Time;                                 // 0x0
    int iFade_And_Fog_Time;                         // 0x4
    int iFog_Time;                                  // 0x8
    int iFlash_Time;                                // 0xC
    int iMax_Fog_Color;                             // 0x10
    int iMax_Fade_Alpha;                            // 0x14
    int iMax_Center_Range;                          // 0x18
    int iMax_Fog_Max;                               // 0x1C
    int pGrid[4];                                   // 0x20
    pxVec4f vecCenter;                              // 0x30
    int iState;                                     // 0x40
    int iTotal_Count;                               // 0x44
    int iFade_Count;                                // 0x48
    int iFade_And_Fog_Count;                        // 0x4C
    int iFog_Count;                                 // 0x50
    float fFade_Amount;                             // 0x54
    float fFog_Amount;                              // 0x58
    float fFog_Color_Amount;                        // 0x5C
    float fFog_Max_Adj;                             // 0x60
    float fCurr_Fog_Dist;                           // 0x64
    float fCurr_Fade_Alpha;                         // 0x68
    float fCurr_Fog_Color;                          // 0x6C
    float fCurr_Fog_Max;                            // 0x70
    Fog_Struct Fog_Backup;                          // 0x74
};    // 0x90 bytes
typedef _DANGER_TRANS DANGER_TRANS;
typedef struct {
    short start;                                    // 0x0
    short count;                                    // 0x2
} SOUND_DEF;    // 0x4 bytes
typedef struct {
    int file;                                       // 0x0
    short start;                                    // 0x4
    short count;                                    // 0x6
} FILE_SOUND_DEF;    // 0x8 bytes
struct tagROUND_END_INFO {
    int sequence;                                   // 0x0
    int counter;                                    // 0x4
    int winner;                                     // 0x8
    int step;                                       // 0xC
    int perfect_f;                                  // 0x10
};    // 0x14 bytes
typedef tagROUND_END_INFO ROUND_END_INFO;
struct _BAMF {
    short sStage;                                   // 0x0
    short sDelay;                                   // 0x2
    short sPosition;                                // 0x4
    short sHeight;                                  // 0x6
    bool bCamera_f;                                 // 0x8
    char cAir_Bamf_f;    // our name: has come back in the air and not landed since    // 0xC
};    // 0x10 bytes
typedef _BAMF BAMF;
struct _NIG_LEVEL4 {
    int iState;                                     // 0x0
    int iAttacker_Id;                               // 0x4
    int iOpponent_Id;                               // 0x8
    int iHit_Count;                                 // 0xC
    int iAnim_Index;                                // 0x10
    int iDamage;                                    // 0x14
};    // 0x18 bytes
typedef _NIG_LEVEL4 NIG_LEVEL4;
typedef char *(*p_to_array_p_char)[0];
struct tag_sprite_info {
    unsigned char type;                             // 0x0
    unsigned char flag;                             // 0x1
    char *texture_p;                                // 0x4
    unsigned short *clut_p;                         // 0x8
    int mode;                                       // 0xC
    int pu;                                         // 0x10
    int pv;                                         // 0x14
    int pw;                                         // 0x18
    int ph;                                         // 0x1C
    int cu;                                         // 0x20
    int cv;                                         // 0x24
    int cw;                                         // 0x28
    int ch;                                         // 0x2C
    int world_w;                                    // 0x30
    int world_h;                                    // 0x34
    p_to_array_p_char table_p;                      // 0x38
    int frame;                                      // 0x3C
};    // 0x40 bytes
struct _TR_Trail_Data {
    int iCount;                                     // 0x0
    int iStart;                                     // 0x4
    int iOffset_Index;                              // 0x8
    int iOffset_Count;                              // 0xC
    int iDecay_Count;                               // 0x10
    int iKill_f;                                    // 0x14
    int iBuilt_f;                                   // 0x18
    int iActive_f;                                  // 0x1C
    int iTrail_Id;                                  // 0x20
    int iDecay_Delay;                               // 0x24
    int iDecay_Amount;                              // 0x28
    int iTex_Number;                                // 0x2C
    int iTex_Stretch;                               // 0x30
    int iBody_Part[2];                              // 0x34
    int iBody_Part_Flip[2];                         // 0x3C
    int fPart_Offset_Out[3];                        // 0x44
    int fPart_Offset_Inn[3];                        // 0x50
    int iColor_Out[3];                              // 0x5C
    int iColor_Inn[3];                              // 0x68
};    // 0x74 bytes
typedef _TR_Trail_Data TR_TRAIL_DATA;
struct _TR_Verts {
    float pfVerts[3];                               // 0x0
};    // 0xC bytes
typedef _TR_Verts TR_VERTS;
struct _TR_Trail {
    _TR_Verts pOut[200];                            // 0x0
    _TR_Verts pInn[200];                            // 0x960
    TR_VERTS pBuff_Out[5];                          // 0x12C0
    TR_VERTS pBuff_Inn[5];                          // 0x12FC
    _TR_Verts pOffset_Out[1];                       // 0x1338
    _TR_Verts pOffset_Inn[1];                       // 0x1344
    TR_TRAIL_DATA Trail_Data;                       // 0x1350
};    // 0x13C4 bytes
typedef _TR_Trail TR_TRAIL;
struct _gBurrEffect {
    int unknown_0;    // our name                   // 0x0
    bool active_f;                                  // 0x4
    int count;                                      // 0x8
    int expand;                                     // 0xC
    float alpha;                                    // 0x10
    float max_alpha;                                // 0x14
    float speed;                                    // 0x18
    float unknown_1C;    // our name                // 0x1C
};    // 0x20 bytes
struct _SURVIVAL_RANDOM_OPP {
    int iIndex;                                     // 0x0
    int iNumber_Of_Opps;                            // 0x4
    int iChosen_Opps[25];                           // 0x8
};    // 0x6C bytes
typedef _SURVIVAL_RANDOM_OPP SURVIVAL_RANDOM_OPP;
struct _SURVIVAL_RANDOM_ARENA {
    int iIndex;                                     // 0x0
    int iNumber_Of_Arenas;                          // 0x4
    int iChosen_Arenas[10];                         // 0x8
};    // 0x30 bytes
typedef _SURVIVAL_RANDOM_ARENA SURVIVAL_RANDOM_ARENA;
struct _SV_GAME_OVER {
    int pGame_Over_Pos[2];                          // 0x0
    int pWins_Pos[2];                               // 0x8
    int pWin_Num_Pos_Off[2];                        // 0x10
    float pfGame_Over_Scale[2];                     // 0x18
    float pfWins_Scale[2];                          // 0x20
};    // 0x28 bytes
typedef _SV_GAME_OVER SV_GAME_OVER;
typedef struct {
    int tex_id;                                     // 0x0
    int sub_tex_id;                                 // 0x4
    int sprite_id;                                  // 0x8
    float x;                                        // 0xC
    float y;                                        // 0x10
    float xs;                                       // 0x14
    float ys;                                       // 0x18
    int r;                                          // 0x1C
    int g;                                          // 0x20
    int b;                                          // 0x24
    int trans;                                      // 0x28
    float rotz;                                     // 0x2C
    float sort_z;                                   // 0x30
    int flag;                                       // 0x34
    int flipped_f;                                  // 0x38
    int hidden_f;                                   // 0x3C
    int move_info_id;                               // 0x40
    int gs_object_id;                               // 0x44
    int str_id;                                     // 0x48
    int texchannel;                                 // 0x4C
} SPRITE_INFO;    // 0x50 bytes
typedef struct {
    int stop_f;                                     // 0x0
    int dir;                                        // 0x4
    int start_x;                                    // 0x8
    int start_y;                                    // 0xC
    int end_x;                                      // 0x10
    int end_y;                                      // 0x14
    int x_step;                                     // 0x18
    int y_step;                                     // 0x1C
    int x_scale;                                    // 0x20
    int y_scale;                                    // 0x24
    int w;                                          // 0x28
    int h;                                          // 0x2C
} Sprite_Move_Info;    // 0x30 bytes
typedef struct {
    int stx;                                        // 0x0
    int sty;                                        // 0x4
    int text;                                       // 0x8
} T_InGame_Text;    // 0xC bytes
typedef struct {
    short x;                                        // 0x0
    short y;                                        // 0x2
    short w;                                        // 0x4
    short h;                                        // 0x6
} T_InGame_Menu_Rect;    // 0x8 bytes
typedef T_InGame_Menu *S_InGame_Menu_Ptr;
struct T_InGame_Menu {
    T_InGame_Menu_Rect menuRect;                    // 0x0
    short cx;                                       // 0x8
    short cy;                                       // 0xA
    int caption;                                    // 0xC
    int stn;                                        // 0x10
    T_InGame_Text static_text[4];                   // 0x14
    short x0;                                       // 0x44
    short y0;                                       // 0x46
    short dx;                                       // 0x48
    short dy;                                       // 0x4A
    int count;                                      // 0x4C
    int sel;                                        // 0x50
    int menutext[6];                                // 0x54
    int menu_act[6];                                // 0x6C
    int confirm;                                    // 0x84
    int back;                                       // 0x88
    int menu_id;                                    // 0x8C
    int help_info_id;                               // 0x90
    SPRITE_INFO *pMenuSprLst;                       // 0x94
    void (*pfnDrawMenu)(T_InGame_Menu *);           // 0x98
    void (*pFunc)(T_InGame_Menu *);                 // 0x9C
};    // 0xA0 bytes
typedef T_InGame_Menu S_InGame_Menu;
struct T_InGameMenuInfo {
    bool bInGameMenu_Active;                        // 0x0
    int iInGameSelect;                              // 0x4
    int iRootMenuId;                                // 0x8
    int iActivePad;                                 // 0xC
};    // 0x10 bytes
typedef T_InGameMenuInfo S_InGame_MenuInfo;
struct sPadInputDlg {
    int iDrawDlg_f;                                 // 0x0
    int iCharTableX;                                // 0x4
    int iCharTableY;                                // 0x8
    int iCurrRow;                                   // 0xC
    int iCurrCol;                                   // 0x10
    int iMaxCharRow;                                // 0x14
    int iMaxCharCol;                                // 0x18
    int iEditBoxX;                                  // 0x1C
    int iEditBoxY;                                  // 0x20
    void (*pfnDrawDlg)();                           // 0x24
    char *pCharTable;                               // 0x28
    int iMaxPadInput;                               // 0x2C
    int iCurrInputPos;                              // 0x30
    char strPadInput[16];                           // 0x34
};    // 0x44 bytes
struct _UnLockDlg {
    int iDrawDlg_f;                                 // 0x0
    int iTitleX;                                    // 0x4
    int iTitleY;                                    // 0x8
    int TitleId;                                    // 0xC
    int iUnLockCharMsgX;                            // 0x10
    int iUnLockCharMsgY;                            // 0x14
    char unLockCharMsgBuf[256];                     // 0x18
    int iUnLockMapMsgX;                             // 0x118
    int iUnLockMapMsgY;                             // 0x11C
    char unLockMapMsgBuf[256];                      // 0x120
    int iUnLockSkinMsgX;    // our name             // 0x220
    int iUnLockSkinMsgY;    // our name             // 0x224
    char unLockSkinMsgBuf[256];    // our name      // 0x228
    int iCmdX;                                      // 0x328
    int iCmdY;                                      // 0x32C
    int CmdId;                                      // 0x330
    void (*pfnDrawDlg)();                           // 0x334
    void (*pfnDlgFunc)();                           // 0x338
};    // 0x33C bytes
typedef _UnLockDlg UnLockDlg;
struct sGameOption {
    int iGameDifficult;                             // 0x0
    int iPlayDemo;                                  // 0x4
    int iRounds;                                    // 0x8
    int iRoundTime;                                 // 0xC
    int iDefRounds;                                 // 0x10
    int iDefRoundTime;                              // 0x14
    int iMaxRounds;                                 // 0x18
    int iMaxRoundTime;                              // 0x1C
};    // 0x20 bytes
struct S_Option {
    int item_id;                                    // 0x0
    int count;                                      // 0x4
    int offset;                                     // 0x8
    int enable;                                     // 0xC
    int type;                                       // 0x10
    int select;                                     // 0x14
    int preset;                                     // 0x18
};    // 0x1C bytes
struct S_VersOptionInfo {
    int iActiveOptionMenu_f[2];                     // 0x0
    int iOptionMenuSel[2];                          // 0x8
};    // 0x10 bytes
struct S_MCUtilInfo {
    int bMcUtilActive;                              // 0x0
    int bMcAction;                                  // 0x4
    int bMcFormat;                                  // 0x8
    int bMcUnformat;                                // 0xC
    int bMcDir;                                     // 0x10
};    // 0x14 bytes
typedef struct {
    int X;                                          // 0x0
    int Y;                                          // 0x4
    char Type;                                      // 0x8
    char Len;                                       // 0x9
    char *Buff;                                     // 0xC
} StatParam;    // 0x10 bytes
struct s_MenuObjInfo {
    float trans[4];                                 // 0x0
    float rot[4];                                   // 0x10
};    // 0x20 bytes
typedef struct {
    int iCurrArena;                                 // 0x0
    int iSubArena;                                  // 0x4
    int unknown_8;    // our name                   // 0x8
    int iaMaxSubArena[9];                           // 0xC
    int unknown_30;    // our name                  // 0x30
} ArenaInfo;    // 0x34 bytes
struct SubArenaInfo {
    int iSubArenaName;                              // 0x0
    int iSubArenaId;                                // 0x4
};    // 0x8 bytes
struct stCharInfo {
    int p_buf_idx;                                  // 0x0
    int outfit;                                     // 0x4
    int locked;                                     // 0x8
    int tim_idx;                                    // 0xC
    int c_name;                                     // 0x10
    int model_id;                                   // 0x14
};    // 0x18 bytes
typedef struct {
    int char_idx;                                   // 0x0
    char model_id;                                  // 0x4
} stCharInfoLst;    // 0x8 bytes
typedef signed char schar;
typedef short sword;
typedef long slong;
typedef unsigned short uword;
typedef struct {
    int stx;                                        // 0x0
    int sty;                                        // 0x4
    int text;                                       // 0x8
} T_Text;    // 0xC bytes
typedef struct {
    short x;                                        // 0x0
    short y;                                        // 0x2
    short w;                                        // 0x4
    short h;                                        // 0x6
} T_MenuRect;    // 0x8 bytes
typedef T_Menu *S_Menu_ptr;
struct T_Menu {
    T_MenuRect menuRect;                            // 0x0
    short cx;                                       // 0x8
    short cy;                                       // 0xA
    int caption;                                    // 0xC
    unsigned char stn;                              // 0x10
    T_Text static_text[4];                          // 0x14
    unsigned char char_count;                       // 0x44
    unsigned char char_sel[2];                      // 0x45
    stCharInfoLst *psCharInfo;                      // 0x48
    short x0;                                       // 0x4C
    short y0;                                       // 0x4E
    short dx;                                       // 0x50
    short dy;                                       // 0x52
    unsigned char count;                            // 0x54
    int sel;                                        // 0x58
    int menutext[10];                               // 0x5C
    int menu_act[10];                               // 0x84
    unsigned char confirm;                          // 0xAC
    unsigned char back;                             // 0xAD
    unsigned char menu_id;                          // 0xAE
    int help_info_id;                               // 0xB0
    SPRITE_INFO *pMenuSprLst;                       // 0xB4
    SPRITE_INFO *pBgSprLst;                         // 0xB8
    void (*pfnDrawMenu)(T_Menu *);                  // 0xBC
    void (*init)(T_Menu *);                         // 0xC0
    void (*pFunc)(T_Menu *);                        // 0xC4
};    // 0xC8 bytes
typedef T_Menu S_Menu;
typedef struct {
    int disable_f;                                  // 0x0
    int no_controller_f;                            // 0x4
    int padnum;                                     // 0x8
    int joypad_in[2];                               // 0xC
    int pad_port[2];                                // 0x14
} FE_JOYPADINFO;    // 0x1C bytes
struct G_Flags2_tag {
    int n_panel;                                    // 0x0
    int panel;                                      // 0x4
    int n_block_disable;                            // 0x8
    int block_disable;                              // 0xC
    int n_block_type;                               // 0x10
    int block_type;                                 // 0x14
    int n_counterhit;                               // 0x18
    int counterhit;                                 // 0x1C
    int n_attack_distancing;                        // 0x20
    int attack_distancing;                          // 0x24
    int n_auto_get_up;                              // 0x28
    int auto_get_up;                                // 0x2C
    int n_forward_lock_angle;                       // 0x30
    int forward_lock_angle;                         // 0x34
    int n_nav;                                      // 0x38
    int nav;                                        // 0x3C
    int n_turn_delay;                               // 0x40
    int turn_delay;                                 // 0x44
    int n_show_debug;                               // 0x48
    int show_debug;                                 // 0x4C
    int n_buffer_amount;                            // 0x50
    int buffer_amount;                              // 0x54
    int n_dtap1;                                    // 0x58
    int dtap1;                                      // 0x5C
    int n_dtap2_amount;                             // 0x60
    int dtap2;                                      // 0x64
    int n_transition;                               // 0x68
    int transition;                                 // 0x6C
    int n_background;                               // 0x70
    int background;                                 // 0x74
    int n_eric;                                     // 0x78
    int eric;                                       // 0x7C
    int n_unknown_80;    // our name                // 0x80
    int unknown_84;    // our name                  // 0x84
    int n_pad_info;                                 // 0x88
    int pad_info;                                   // 0x8C
    int n_opponent_near;                            // 0x90
    int opponent_near;                              // 0x94
    int n_opponent_snap_distnace;                   // 0x98
    int opponent_snap_distance;                     // 0x9C
    int n_opponent_collide;                         // 0xA0
    int opponent_collide;                           // 0xA4
    int n_pedestrians;                              // 0xA8
    int pedestrians;                                // 0xAC
    int n_empower_time;                             // 0xB0
    int empower_time;                               // 0xB4
    int n_kill_time;                                // 0xB8
    int kill_time;                                  // 0xBC
    int n_show_animations;                          // 0xC0
    int show_animations;                            // 0xC4
};    // 0xC8 bytes
typedef struct {
    GS_Object_Type *sobject_p;                      // 0x0
} WIDESCREEN_DEF;    // 0x4 bytes
struct _ARCADE_MATCHES {
    int iOpp;                                       // 0x0
    int iMap;                                       // 0x4
    int iSub_Arena;                                 // 0x8
};    // 0xC bytes
typedef _ARCADE_MATCHES ARCADE_MATCHES;
struct _ARCADE_MATCH_LIST {
    int iIndex;                                     // 0x0
    bool bNew_Map_f;                                // 0x4
    _ARCADE_MATCHES pMatch[10];                     // 0x8
};    // 0x80 bytes
typedef _ARCADE_MATCH_LIST ARCADE_MATCH_LIST;
struct _BOSS_MATCH {
    int iOpp;                                       // 0x0
    int iMap;                                       // 0x4
};    // 0x8 bytes
typedef _BOSS_MATCH BOSS_MATCH;
struct _PRESS_START_TAUNT {
    int iText_Id;                                   // 0x0
    int iPause_Time;                                // 0x4
    int iFlash_Balence;                             // 0x8
    pxVec4f vecScale;                               // 0x10
    pxVec4f vecColor;                               // 0x20
    pxVec4f vecPos_Player[2];                       // 0x30
    int iPause_Count;                               // 0x50
    int iText_Active_f;                             // 0x54
    int iExit_f;                                    // 0x58
};    // 0x60 bytes
typedef _PRESS_START_TAUNT PRESS_START_TAUNT;
typedef struct {
    int offset;                                     // 0x0
    int length;                                     // 0x4
} WAD_DEF;    // 0x8 bytes
typedef struct {
    char id[4];                                     // 0x0
    int length;                                     // 0x4
    int version;                                    // 0x8
    int count;                                      // 0xC
    char pad[2032];                                 // 0x10
    WAD_DEF data;                                   // 0x800
} WAD_HDR;    // 0x808 bytes
typedef struct {
    int pos;                                        // 0x0
    int size;                                       // 0x4
} FILEDETAILS;    // 0x8 bytes
typedef struct {
    int state;                                      // 0x0
    int sector;                                     // 0x4
    int length;                                     // 0x8
    char *buffer;                                   // 0xC
} CD_LOAD_DEF;    // 0x10 bytes
typedef struct {
    char *ptr;                                      // 0x0
    int len;                                        // 0x4
    int movie;                                      // 0x8
} MOVIEINFO;    // 0xC bytes
struct ASYNC_FILEDEF_tag {
    int name;                                       // 0x0
    int length;                                     // 0x4
    int type;                                       // 0x8
    int character;                                  // 0xC
    int clut_offset;                                // 0x10
    char *ptr;                                      // 0x14
    void (*func)();                                 // 0x18
};    // 0x1C bytes
typedef ASYNC_FILEDEF_tag ASYNC_FILEDEF;
typedef void ASYNC_FUNC();
typedef struct {
    short model;                                    // 0x0
    short data;                                     // 0x2
    short data2;                                    // 0x4
} CHARACDEF;    // 0x6 bytes
struct ThreadParam {
    int status;                                     // 0x0
    void *entry;                                    // 0x4
    void *stack;                                    // 0x8
    int stackSize;                                  // 0xC
    void *gpReg;                                    // 0x10
    int initPriority;                               // 0x14
    int currentPriority;                            // 0x18
    unsigned int attr;                              // 0x1C
    unsigned int option;                            // 0x20
    int waitType;                                   // 0x24
    int waitId;                                     // 0x28
    int wakeupCount;                                // 0x2C
};    // 0x30 bytes
struct SemaParam {
    int currentCount;                               // 0x0
    int maxCount;                                   // 0x4
    int initCount;                                  // 0x8
    int numWaitThreads;                             // 0xC
    unsigned int attr;                              // 0x10
    unsigned int option;                            // 0x14
};    // 0x18 bytes
typedef struct {
    unsigned long long vf[32];                      // 0x0
    unsigned int status;                            // 0x200
    unsigned int mac;                               // 0x204
    unsigned int clipping;                          // 0x208
    unsigned int r;                                 // 0x20C
    unsigned int i;                                 // 0x210
    unsigned int q;                                 // 0x214
    unsigned short vi[16];                          // 0x218
} sceDevVu0Cnd;    // 0x240 bytes
typedef struct {
    unsigned long long vf[32];                      // 0x0
    unsigned int status;                            // 0x200
    unsigned int mac;                               // 0x204
    unsigned int clipping;                          // 0x208
    unsigned int r;                                 // 0x20C
    unsigned int i;                                 // 0x210
    unsigned int q;                                 // 0x214
    unsigned int p;                                 // 0x218
    unsigned short vi[16];                          // 0x21C
} sceDevVu1Cnd;    // 0x240 bytes
typedef struct {
    u_long128 tag;                                  // 0x0
    unsigned int stat;                              // 0x10
    unsigned int count;                             // 0x14
    unsigned int p3count;                           // 0x18
    unsigned int p3tag;                             // 0x1C
    unsigned int pad;                               // 0x20
} sceDevGifCnd;    // 0x30 bytes
typedef struct {
    unsigned int row[4];                            // 0x0
    unsigned int col[4];                            // 0x10
    unsigned int mask;                              // 0x20
    unsigned int code;                              // 0x24
    unsigned int stat;                              // 0x28
    unsigned short itop;                            // 0x2C
    unsigned short itops;                           // 0x2E
    unsigned short mark;                            // 0x30
    unsigned short num;                             // 0x32
    unsigned char error;                            // 0x34
    unsigned char cl;                               // 0x35
    unsigned char wl;                               // 0x36
    unsigned char cmod;                             // 0x37
    unsigned char pad;                              // 0x38
} sceDevVif0Cnd;    // 0x3C bytes
typedef struct {
    unsigned int row[4];                            // 0x0
    unsigned int col[4];                            // 0x10
    unsigned int mask;                              // 0x20
    unsigned int code;                              // 0x24
    unsigned int stat;                              // 0x28
    unsigned short itop;                            // 0x2C
    unsigned short itops;                           // 0x2E
    unsigned short base;                            // 0x30
    unsigned short offset;                          // 0x32
    unsigned short top;                             // 0x34
    unsigned short tops;                            // 0x36
    unsigned short mark;                            // 0x38
    unsigned short num;                             // 0x3A
    unsigned char error;                            // 0x3C
    unsigned char cl;                               // 0x3D
    unsigned char wl;                               // 0x3E
    unsigned char cmod;                             // 0x3F
    unsigned char pad;                              // 0x40
} sceDevVif1Cnd;    // 0x44 bytes
typedef struct {
    unsigned long NLOOP : 15;                       // 0x0
    unsigned long EOP : 1;                          // 0x1
    unsigned long pad16 : 16;                       // 0x2
    unsigned long id : 14;                          // 0x4
    unsigned long PRE : 1;                          // 0x5
    unsigned long PRIM : 11;                        // 0x5
    unsigned long FLG : 2;                          // 0x7
    unsigned long NREG : 4;                         // 0x7
    unsigned long REGS0 : 4;                        // 0x8
    unsigned long REGS1 : 4;                        // 0x8
    unsigned long REGS2 : 4;                        // 0x9
    unsigned long REGS3 : 4;                        // 0x9
    unsigned long REGS4 : 4;                        // 0xA
    unsigned long REGS5 : 4;                        // 0xA
    unsigned long REGS6 : 4;                        // 0xB
    unsigned long REGS7 : 4;                        // 0xB
    unsigned long REGS8 : 4;                        // 0xC
    unsigned long REGS9 : 4;                        // 0xC
    unsigned long REGS10 : 4;                       // 0xD
    unsigned long REGS11 : 4;                       // 0xD
    unsigned long REGS12 : 4;                       // 0xE
    unsigned long REGS13 : 4;                       // 0xE
    unsigned long REGS14 : 4;                       // 0xF
    unsigned long REGS15 : 4;                       // 0xF
} sceGifTag;    // 0x10 bytes
struct _sceGifPackRgbaq {
    unsigned int R;                                 // 0x0
    unsigned int G;                                 // 0x4
    unsigned int B;                                 // 0x8
    unsigned int A;                                 // 0xC
};    // 0x10 bytes
typedef _sceGifPackRgbaq sceGifPackRgbaq;
struct _sceGifPackAd {
    unsigned long DATA;                             // 0x0
    unsigned long ADDR;                             // 0x8
};    // 0x10 bytes
typedef _sceGifPackAd sceGifPackAd;
struct _sceGifPackSt {
    float S;                                        // 0x0
    float T;                                        // 0x4
    float Q;                                        // 0x8
    unsigned int pad96;                             // 0xC
};    // 0x10 bytes
typedef _sceGifPackSt sceGifPackSt;
struct _sceGifPackUv {
    int U;                                          // 0x0
    int V;                                          // 0x4
    long pad64;                                     // 0x8
};    // 0x10 bytes
typedef _sceGifPackUv sceGifPackUv;
struct _sceGifPackXyzf {
    int X;                                          // 0x0
    int Y;                                          // 0x4
    unsigned int Z;                                 // 0x8
    unsigned int F : 12;                            // 0xC
    unsigned int pad108 : 3;                        // 0xD
    unsigned int ADC : 1;                           // 0xD
    unsigned int pad112 : 16;                       // 0xE
};    // 0x10 bytes
typedef _sceGifPackXyzf sceGifPackXyzf;
struct _sceGifPackXyz {
    int X;                                          // 0x0
    int Y;                                          // 0x4
    unsigned int Z;                                 // 0x8
    unsigned int pad96 : 15;                        // 0xC
    unsigned int ADC : 1;                           // 0xD
    unsigned int pad112 : 16;                       // 0xE
};    // 0x10 bytes
typedef _sceGifPackXyz sceGifPackXyz;
struct _sceGifPackFog {
    unsigned int pad[3];                            // 0x0
    unsigned int F;                                 // 0xC
};    // 0x10 bytes
typedef _sceGifPackFog sceGifPackFog;
struct _sceGifPackNop {
    unsigned long pad[2];                           // 0x0
};    // 0x10 bytes
typedef _sceGifPackNop sceGifPackNop;
typedef struct {
    unsigned long A : 2;                            // 0x0
    unsigned long B : 2;                            // 0x0
    unsigned long C : 2;                            // 0x0
    unsigned long D : 2;                            // 0x0
    unsigned long pad8 : 24;                        // 0x1
    unsigned long FIX : 8;                          // 0x4
    unsigned long pad40 : 24;                       // 0x5
} sceGsAlpha;    // 0x8 bytes
typedef struct {
    unsigned long SBP : 14;                         // 0x0
    unsigned long pad14 : 2;                        // 0x1
    unsigned long SBW : 6;                          // 0x2
    unsigned long pad22 : 2;                        // 0x2
    unsigned long SPSM : 6;                         // 0x3
    unsigned long pad30 : 2;                        // 0x3
    unsigned long DBP : 14;                         // 0x4
    unsigned long pad46 : 2;                        // 0x5
    unsigned long DBW : 6;                          // 0x6
    unsigned long pad54 : 2;                        // 0x6
    unsigned long DPSM : 6;                         // 0x7
    unsigned long pad62 : 2;                        // 0x7
} sceGsBitbltbuf;    // 0x8 bytes
typedef struct {
    unsigned long WMS : 2;                          // 0x0
    unsigned long WMT : 2;                          // 0x0
    unsigned long MINU : 10;                        // 0x0
    unsigned long MAXU : 10;                        // 0x1
    unsigned long MINV : 10;                        // 0x3
    unsigned long MAXV : 10;                        // 0x4
    unsigned long pad44 : 20;                       // 0x5
} sceGsClamp;    // 0x8 bytes
typedef struct {
    unsigned long CLAMP : 1;                        // 0x0
    unsigned long pad01 : 63;                       // 0x0
} sceGsColclamp;    // 0x8 bytes
typedef struct {
    unsigned long DIMX00 : 3;                       // 0x0
    unsigned long pad00 : 1;                        // 0x0
    unsigned long DIMX01 : 3;                       // 0x0
    unsigned long pad01 : 1;                        // 0x0
    unsigned long DIMX02 : 3;                       // 0x1
    unsigned long pad02 : 1;                        // 0x1
    unsigned long DIMX03 : 3;                       // 0x1
    unsigned long pad03 : 1;                        // 0x1
    unsigned long DIMX10 : 3;                       // 0x2
    unsigned long pad10 : 1;                        // 0x2
    unsigned long DIMX11 : 3;                       // 0x2
    unsigned long pad11 : 1;                        // 0x2
    unsigned long DIMX12 : 3;                       // 0x3
    unsigned long pad12 : 1;                        // 0x3
    unsigned long DIMX13 : 3;                       // 0x3
    unsigned long pad13 : 1;                        // 0x3
    unsigned long DIMX20 : 3;                       // 0x4
    unsigned long pad20 : 1;                        // 0x4
    unsigned long DIMX21 : 3;                       // 0x4
    unsigned long pad21 : 1;                        // 0x4
    unsigned long DIMX22 : 3;                       // 0x5
    unsigned long pad22 : 1;                        // 0x5
    unsigned long DIMX23 : 3;                       // 0x5
    unsigned long pad23 : 1;                        // 0x5
    unsigned long DIMX30 : 3;                       // 0x6
    unsigned long pad30 : 1;                        // 0x6
    unsigned long DIMX31 : 3;                       // 0x6
    unsigned long pad31 : 1;                        // 0x6
    unsigned long DIMX32 : 3;                       // 0x7
    unsigned long pad32 : 1;                        // 0x7
    unsigned long DIMX33 : 3;                       // 0x7
    unsigned long pad33 : 1;                        // 0x7
} sceGsDimx;    // 0x8 bytes
typedef struct {
    unsigned long DTHE : 1;                         // 0x0
    unsigned long pad01 : 63;                       // 0x0
} sceGsDthe;    // 0x8 bytes
typedef struct {
    unsigned long FBA : 1;                          // 0x0
    unsigned long pad01 : 63;                       // 0x0
} sceGsFba;    // 0x8 bytes
typedef struct {
    unsigned long pad00;                            // 0x0
} sceGsFinish;    // 0x8 bytes
typedef struct {
    unsigned long pad00 : 56;                       // 0x0
    unsigned long F : 8;                            // 0x7
} sceGsFog;    // 0x8 bytes
typedef struct {
    unsigned long FCR : 8;                          // 0x0
    unsigned long FCG : 8;                          // 0x1
    unsigned long FCB : 8;                          // 0x2
    unsigned long pad24 : 40;                       // 0x3
} sceGsFogcol;    // 0x8 bytes
typedef struct {
    unsigned long FBP : 9;                          // 0x0
    unsigned long pad09 : 7;                        // 0x1
    unsigned long FBW : 6;                          // 0x2
    unsigned long pad22 : 2;                        // 0x2
    unsigned long PSM : 6;                          // 0x3
    unsigned long pad30 : 2;                        // 0x3
    unsigned long FBMSK : 32;                       // 0x4
} sceGsFrame;    // 0x8 bytes
typedef struct {
    unsigned long WDATA;                            // 0x0
} sceGsHwreg;    // 0x8 bytes
typedef struct {
    unsigned int ID;                                // 0x0
    unsigned int IDMSK;                             // 0x4
} sceGsLabel;    // 0x8 bytes
typedef struct {
    unsigned long TBP1 : 14;                        // 0x0
    unsigned long TBW1 : 6;                         // 0x1
    unsigned long TBP2 : 14;                        // 0x2
    unsigned long TBW2 : 6;                         // 0x4
    unsigned long TBP3 : 14;                        // 0x5
    unsigned long TBW3 : 6;                         // 0x6
    unsigned long pad60 : 4;                        // 0x7
} sceGsMiptbp1;    // 0x8 bytes
typedef struct {
    unsigned long TBP4 : 14;                        // 0x0
    unsigned long TBW4 : 6;                         // 0x1
    unsigned long TBP5 : 14;                        // 0x2
    unsigned long TBW5 : 6;                         // 0x4
    unsigned long TBP6 : 14;                        // 0x5
    unsigned long TBW6 : 6;                         // 0x6
    unsigned long pad60 : 4;                        // 0x7
} sceGsMiptbp2;    // 0x8 bytes
typedef struct {
    unsigned long PABE : 1;                         // 0x0
    unsigned long pad01 : 63;                       // 0x0
} sceGsPabe;    // 0x8 bytes
typedef struct {
    unsigned long PRIM : 3;                         // 0x0
    unsigned long IIP : 1;                          // 0x0
    unsigned long TME : 1;                          // 0x0
    unsigned long FGE : 1;                          // 0x0
    unsigned long ABE : 1;                          // 0x0
    unsigned long AA1 : 1;                          // 0x0
    unsigned long FST : 1;                          // 0x1
    unsigned long CTXT : 1;                         // 0x1
    unsigned long FIX : 1;                          // 0x1
    unsigned long pad11 : 53;                       // 0x1
} sceGsPrim;    // 0x8 bytes
typedef struct {
    unsigned long pad00 : 3;                        // 0x0
    unsigned long IIP : 1;                          // 0x0
    unsigned long TME : 1;                          // 0x0
    unsigned long FGE : 1;                          // 0x0
    unsigned long ABE : 1;                          // 0x0
    unsigned long AA1 : 1;                          // 0x0
    unsigned long FST : 1;                          // 0x1
    unsigned long CTXT : 1;                         // 0x1
    unsigned long FIX : 1;                          // 0x1
    unsigned long pad11 : 53;                       // 0x1
} sceGsPrmode;    // 0x8 bytes
typedef struct {
    unsigned long AC : 1;                           // 0x0
    unsigned long pad01 : 63;                       // 0x0
} sceGsPrmodecont;    // 0x8 bytes
typedef struct {
    unsigned int R : 8;                             // 0x0
    unsigned int G : 8;                             // 0x1
    unsigned int B : 8;                             // 0x2
    unsigned int A : 8;                             // 0x3
    float Q;                                        // 0x4
} sceGsRgbaq;    // 0x8 bytes
typedef struct {
    unsigned long MSK : 2;                          // 0x0
    unsigned long pad02 : 62;                       // 0x0
} sceGsScanmsk;    // 0x8 bytes
typedef struct {
    unsigned long SCAX0 : 11;                       // 0x0
    unsigned long pad11 : 5;                        // 0x1
    unsigned long SCAX1 : 11;                       // 0x2
    unsigned long pad27 : 5;                        // 0x3
    unsigned long SCAY0 : 11;                       // 0x4
    unsigned long pad43 : 5;                        // 0x5
    unsigned long SCAY1 : 11;                       // 0x6
    unsigned long pad59 : 5;                        // 0x7
} sceGsScissor;    // 0x8 bytes
typedef struct {
    unsigned int ID;                                // 0x0
    unsigned int IDMSK;                             // 0x4
} sceGsSignal;    // 0x8 bytes
typedef struct {
    float S;                                        // 0x0
    float T;                                        // 0x4
} sceGsSt;    // 0x8 bytes
typedef struct {
    unsigned long ATE : 1;                          // 0x0
    unsigned long ATST : 3;                         // 0x0
    unsigned long AREF : 8;                         // 0x0
    unsigned long AFAIL : 2;                        // 0x1
    unsigned long DATE : 1;                         // 0x1
    unsigned long DATM : 1;                         // 0x1
    unsigned long ZTE : 1;                          // 0x2
    unsigned long ZTST : 2;                         // 0x2
    unsigned long pad19 : 45;                       // 0x2
} sceGsTest;    // 0x8 bytes
typedef struct {
    unsigned long TBP0 : 14;                        // 0x0
    unsigned long TBW : 6;                          // 0x1
    unsigned long PSM : 6;                          // 0x2
    unsigned long TW : 4;                           // 0x3
    unsigned long TH : 4;                           // 0x3
    unsigned long TCC : 1;                          // 0x4
    unsigned long TFX : 2;                          // 0x4
    unsigned long CBP : 14;                         // 0x4
    unsigned long CPSM : 4;                         // 0x6
    unsigned long CSM : 1;                          // 0x6
    unsigned long CSA : 5;                          // 0x7
    unsigned long CLD : 3;                          // 0x7
} sceGsTex0;    // 0x8 bytes
typedef struct {
    unsigned long LCM : 1;                          // 0x0
    unsigned long pad01 : 1;                        // 0x0
    unsigned long MXL : 3;                          // 0x0
    unsigned long MMAG : 1;                         // 0x0
    unsigned long MMIN : 3;                         // 0x0
    unsigned long MTBA : 1;                         // 0x1
    unsigned long pad10 : 9;                        // 0x1
    unsigned long L : 2;                            // 0x2
    unsigned long pad21 : 11;                       // 0x2
    unsigned long K : 12;                           // 0x4
    unsigned long pad44 : 20;                       // 0x5
} sceGsTex1;    // 0x8 bytes
typedef struct {
    unsigned long pad00 : 20;                       // 0x0
    unsigned long PSM : 6;                          // 0x2
    unsigned long pad26 : 11;                       // 0x3
    unsigned long CBP : 14;                         // 0x4
    unsigned long CPSM : 4;                         // 0x6
    unsigned long CSM : 1;                          // 0x6
    unsigned long CSA : 5;                          // 0x7
    unsigned long CLD : 3;                          // 0x7
} sceGsTex2;    // 0x8 bytes
typedef struct {
    unsigned long TA0 : 8;                          // 0x0
    unsigned long pad08 : 7;                        // 0x1
    unsigned long AEM : 1;                          // 0x1
    unsigned long pad16 : 16;                       // 0x2
    unsigned long TA1 : 8;                          // 0x4
    unsigned long pad40 : 24;                       // 0x5
} sceGsTexa;    // 0x8 bytes
typedef struct {
    unsigned long CBW : 6;                          // 0x0
    unsigned long COU : 6;                          // 0x0
    unsigned long COV : 10;                         // 0x1
    unsigned long pad22 : 42;                       // 0x2
} sceGsTexclut;    // 0x8 bytes
typedef struct {
    unsigned long pad00;                            // 0x0
} sceGsTexflush;    // 0x8 bytes
typedef struct {
    unsigned long XDR : 2;                          // 0x0
    unsigned long pad02 : 62;                       // 0x0
} sceGsTrxdir;    // 0x8 bytes
typedef struct {
    unsigned long SSAX : 11;                        // 0x0
    unsigned long pad11 : 5;                        // 0x1
    unsigned long SSAY : 11;                        // 0x2
    unsigned long pad27 : 5;                        // 0x3
    unsigned long DSAX : 11;                        // 0x4
    unsigned long pad43 : 5;                        // 0x5
    unsigned long DSAY : 11;                        // 0x6
    unsigned long DIR : 2;                          // 0x7
    unsigned long pad61 : 3;                        // 0x7
} sceGsTrxpos;    // 0x8 bytes
typedef struct {
    unsigned long RRW : 12;                         // 0x0
    unsigned long pad12 : 20;                       // 0x1
    unsigned long RRH : 12;                         // 0x4
    unsigned long pad44 : 20;                       // 0x5
} sceGsTrxreg;    // 0x8 bytes
typedef struct {
    unsigned long U : 14;                           // 0x0
    unsigned long pad14 : 2;                        // 0x1
    unsigned long V : 14;                           // 0x2
    unsigned long pad30 : 34;                       // 0x3
} sceGsUv;    // 0x8 bytes
typedef struct {
    unsigned long OFX : 16;                         // 0x0
    unsigned long pad16 : 16;                       // 0x2
    unsigned long OFY : 16;                         // 0x4
    unsigned long pad48 : 16;                       // 0x6
} sceGsXyoffset;    // 0x8 bytes
typedef struct {
    unsigned long X : 16;                           // 0x0
    unsigned long Y : 16;                           // 0x2
    unsigned long Z : 32;                           // 0x4
} sceGsXyz;    // 0x8 bytes
typedef struct {
    unsigned long X : 16;                           // 0x0
    unsigned long Y : 16;                           // 0x2
    unsigned long Z : 24;                           // 0x4
    unsigned long F : 8;                            // 0x7
} sceGsXyzf;    // 0x8 bytes
typedef struct {
    unsigned long ZBP : 9;                          // 0x0
    unsigned long pad09 : 15;                       // 0x1
    unsigned long PSM : 4;                          // 0x3
    unsigned long pad28 : 4;                        // 0x3
    unsigned long ZMSK : 1;                         // 0x4
    unsigned long pad33 : 31;                       // 0x4
} sceGsZbuf;    // 0x8 bytes
typedef struct {
    unsigned int COUNT : 16;                        // 0x0
    unsigned int p0 : 16;                           // 0x2
} tT_COUNT;    // 0x4 bytes
typedef struct {
    unsigned int CLKS : 2;                          // 0x0
    unsigned int GATE : 1;                          // 0x0
    unsigned int GATS : 1;                          // 0x0
    unsigned int GATM : 2;                          // 0x0
    unsigned int ZRET : 1;                          // 0x0
    unsigned int CUE : 1;                           // 0x0
    unsigned int CMPE : 1;                          // 0x1
    unsigned int OVFE : 1;                          // 0x1
    unsigned int EQUF : 1;                          // 0x1
    unsigned int OVFF : 1;                          // 0x1
    unsigned int p0 : 20;                           // 0x1
} tT_MODE;    // 0x4 bytes
typedef struct {
    unsigned int COMP : 16;                         // 0x0
    unsigned int p0 : 16;                           // 0x2
} tT_COMP;    // 0x4 bytes
typedef struct {
    unsigned int HOLD : 16;                         // 0x0
    unsigned int p0 : 16;                           // 0x2
} tT_HOLD;    // 0x4 bytes
typedef struct {
    unsigned int OPTION : 28;                       // 0x0
    unsigned int CODE : 4;                          // 0x3
} tIPU_CMD_write;    // 0x4 bytes
typedef struct {
    unsigned int DATA;                              // 0x0
    unsigned int p0 : 31;                           // 0x4
    unsigned int BUSY : 1;                          // 0x7
} tIPU_CMD_read;    // 0x8 bytes
typedef struct {
    unsigned int BSTOP;                             // 0x0
    unsigned int p0 : 31;                           // 0x4
    unsigned int BUSY : 1;                          // 0x7
} tIPU_TOP;    // 0x8 bytes
typedef struct {
    unsigned int IFC : 4;                           // 0x0
    unsigned int OFC : 4;                           // 0x0
    unsigned int CBP : 6;                           // 0x1
    unsigned int ECD : 1;                           // 0x1
    unsigned int SCD : 1;                           // 0x1
    unsigned int IDP : 2;                           // 0x2
    unsigned int p0 : 2;                            // 0x2
    unsigned int AS : 1;                            // 0x2
    unsigned int IVF : 1;                           // 0x2
    unsigned int QST : 1;                           // 0x2
    unsigned int MP1 : 1;                           // 0x2
    unsigned int PCT : 3;                           // 0x3
    unsigned int p1 : 3;                            // 0x3
    unsigned int RST : 1;                           // 0x3
    unsigned int BUSY : 1;                          // 0x3
} tIPU_CTRL;    // 0x4 bytes
typedef struct {
    unsigned int BP : 7;                            // 0x0
    unsigned int p0 : 1;                            // 0x0
    unsigned int IFC : 4;                           // 0x1
    unsigned int p1 : 4;                            // 0x1
    unsigned int FP : 2;                            // 0x2
    unsigned int p2 : 14;                           // 0x2
} tIPU_BP;    // 0x4 bytes
typedef struct {
    unsigned int RST : 1;                           // 0x0
    unsigned int p0 : 2;                            // 0x0
    unsigned int PSE : 1;                           // 0x0
    unsigned int p1 : 28;                           // 0x0
} tGIF_CTRL;    // 0x4 bytes
typedef struct {
    unsigned int M3R : 1;                           // 0x0
    unsigned int p0 : 1;                            // 0x0
    unsigned int IMT : 1;                           // 0x0
    unsigned int p1 : 29;                           // 0x0
} tGIF_MODE;    // 0x4 bytes
typedef struct {
    unsigned int M3R : 1;                           // 0x0
    unsigned int M3P : 1;                           // 0x0
    unsigned int IMT : 1;                           // 0x0
    unsigned int PSE : 1;                           // 0x0
    unsigned int p0 : 1;                            // 0x0
    unsigned int IP3 : 1;                           // 0x0
    unsigned int P3Q : 1;                           // 0x0
    unsigned int P2Q : 1;                           // 0x0
    unsigned int P1Q : 1;                           // 0x1
    unsigned int OPH : 1;                           // 0x1
    unsigned int APATH : 2;                         // 0x1
    unsigned int DIR : 1;                           // 0x1
    unsigned int p1 : 11;                           // 0x1
    unsigned int FQC : 5;                           // 0x3
    unsigned int p2 : 3;                            // 0x3
} tGIF_STAT;    // 0x4 bytes
typedef struct {
    unsigned int NLOOP : 15;                        // 0x0
    unsigned int EOP : 1;                           // 0x1
    unsigned int tag : 16;                          // 0x2
} tGIF_TAG0;    // 0x4 bytes
typedef struct {
    unsigned int tag : 14;                          // 0x0
    unsigned int PRE : 1;                           // 0x1
    unsigned int PRIM : 11;                         // 0x1
    unsigned int FLG : 2;                           // 0x3
    unsigned int NREG : 4;                          // 0x3
} tGIF_TAG1;    // 0x4 bytes
typedef struct {
    unsigned int tag;                               // 0x0
} tGIF_TAG2;    // 0x4 bytes
typedef struct {
    unsigned int tag;                               // 0x0
} tGIF_TAG3;    // 0x4 bytes
typedef struct {
    unsigned int LOOPCNT : 15;                      // 0x0
    unsigned int p0 : 1;                            // 0x1
    unsigned int REGCNT : 4;                        // 0x2
    unsigned int VUADDR : 10;                       // 0x2
    unsigned int p1 : 2;                            // 0x3
} tGIF_CNT;    // 0x4 bytes
typedef struct {
    unsigned int P3CNT : 15;                        // 0x0
    unsigned int p0 : 17;                           // 0x1
} tGIF_P3CNT;    // 0x4 bytes
typedef struct {
    unsigned int LOOPCNT : 15;                      // 0x0
    unsigned int EOP : 1;                           // 0x1
    unsigned int p0 : 16;                           // 0x2
} tGIF_P3TAG;    // 0x4 bytes
typedef struct {
    unsigned int VPS : 2;                           // 0x0
    unsigned int VEW : 1;                           // 0x0
    unsigned int p0 : 3;                            // 0x0
    unsigned int MRK : 1;                           // 0x0
    unsigned int p1 : 1;                            // 0x0
    unsigned int VSS : 1;                           // 0x1
    unsigned int VFS : 1;                           // 0x1
    unsigned int VIS : 1;                           // 0x1
    unsigned int INT : 1;                           // 0x1
    unsigned int ERO : 1;                           // 0x1
    unsigned int ER1 : 1;                           // 0x1
    unsigned int p2 : 10;                           // 0x1
    unsigned int FQC : 4;                           // 0x3
    unsigned int p3 : 4;                            // 0x3
} tVIF0_STAT;    // 0x4 bytes
typedef struct {
    unsigned int RST : 1;                           // 0x0
    unsigned int FBK : 1;                           // 0x0
    unsigned int STP : 1;                           // 0x0
    unsigned int STC : 1;                           // 0x0
    unsigned int p0 : 28;                           // 0x0
} tVIF0_FBRST;    // 0x4 bytes
typedef struct {
    unsigned int MII : 1;                           // 0x0
    unsigned int ME0 : 1;                           // 0x0
    unsigned int ME1 : 1;                           // 0x0
    unsigned int p0 : 29;                           // 0x0
} tVIF0_ERR;    // 0x4 bytes
typedef struct {
    unsigned int MARK : 16;                         // 0x0
    unsigned int p0 : 16;                           // 0x2
} tVIF_MARK;    // 0x4 bytes
typedef struct {
    unsigned int CL : 8;                            // 0x0
    unsigned int WL : 8;                            // 0x1
    unsigned int p0 : 16;                           // 0x2
} tVIF_CYCLE;    // 0x4 bytes
typedef struct {
    unsigned int MOD : 2;                           // 0x0
    unsigned int p0 : 30;                           // 0x0
} tVIF_MODE;    // 0x4 bytes
typedef struct {
    unsigned int num : 8;                           // 0x0
    unsigned int p0 : 24;                           // 0x1
} tVIF0_NUM;    // 0x4 bytes
typedef struct {
    unsigned int m0 : 2;                            // 0x0
    unsigned int m1 : 2;                            // 0x0
    unsigned int m2 : 2;                            // 0x0
    unsigned int m3 : 2;                            // 0x0
    unsigned int m4 : 2;                            // 0x1
    unsigned int m5 : 2;                            // 0x1
    unsigned int m6 : 2;                            // 0x1
    unsigned int m7 : 2;                            // 0x1
    unsigned int m8 : 2;                            // 0x2
    unsigned int m9 : 2;                            // 0x2
    unsigned int m10 : 2;                           // 0x2
    unsigned int m11 : 2;                           // 0x2
    unsigned int m12 : 2;                           // 0x3
    unsigned int m13 : 2;                           // 0x3
    unsigned int m14 : 2;                           // 0x3
    unsigned int m15 : 2;                           // 0x3
} tVIF_MASK;    // 0x4 bytes
typedef struct {
    unsigned int immediate : 16;                    // 0x0
    unsigned int num : 8;                           // 0x2
    unsigned int CMD : 8;                           // 0x3
} tVIF_CODE;    // 0x4 bytes
typedef struct {
    unsigned int ITOPS : 10;                        // 0x0
    unsigned int p0 : 22;                           // 0x1
} tVIF_ITOPS;    // 0x4 bytes
typedef struct {
    unsigned int ITOP : 10;                         // 0x0
    unsigned int p0 : 22;                           // 0x1
} tVIF_ITOP;    // 0x4 bytes
typedef struct {
    unsigned int R0;                                // 0x0
} tVIF_R0;    // 0x4 bytes
typedef struct {
    unsigned int R1;                                // 0x0
} tVIF_R1;    // 0x4 bytes
typedef struct {
    unsigned int R2;                                // 0x0
} tVIF_R2;    // 0x4 bytes
typedef struct {
    unsigned int R3;                                // 0x0
} tVIF_R3;    // 0x4 bytes
typedef struct {
    unsigned int C0;                                // 0x0
} tVIF_C0;    // 0x4 bytes
typedef struct {
    unsigned int C1;                                // 0x0
} tVIF_C1;    // 0x4 bytes
typedef struct {
    unsigned int C2;                                // 0x0
} tVIF_C2;    // 0x4 bytes
typedef struct {
    unsigned int C3;                                // 0x0
} tVIF_C3;    // 0x4 bytes
typedef struct {
    unsigned int VPS : 2;                           // 0x0
    unsigned int VEW : 1;                           // 0x0
    unsigned int VGW : 1;                           // 0x0
    unsigned int p0 : 2;                            // 0x0
    unsigned int MRK : 1;                           // 0x0
    unsigned int DBF : 1;                           // 0x0
    unsigned int VSS : 1;                           // 0x1
    unsigned int VFS : 1;                           // 0x1
    unsigned int VIS : 1;                           // 0x1
    unsigned int INT : 1;                           // 0x1
    unsigned int ERO : 1;                           // 0x1
    unsigned int ER1 : 1;                           // 0x1
    unsigned int p1 : 9;                            // 0x1
    unsigned int FDR : 1;                           // 0x2
    unsigned int FQC : 5;                           // 0x3
    unsigned int p2 : 3;                            // 0x3
} tVIF1_STAT;    // 0x4 bytes
typedef struct {
    unsigned int RST : 1;                           // 0x0
    unsigned int FBK : 1;                           // 0x0
    unsigned int STP : 1;                           // 0x0
    unsigned int STC : 1;                           // 0x0
    unsigned int p0 : 28;                           // 0x0
} tVIF1_FBRST;    // 0x4 bytes
typedef struct {
    unsigned int MII : 1;                           // 0x0
    unsigned int ME0 : 1;                           // 0x0
    unsigned int ME1 : 1;                           // 0x0
    unsigned int p0 : 29;                           // 0x0
} tVIF1_ERR;    // 0x4 bytes
typedef struct {
    unsigned int num : 8;                           // 0x0
    unsigned int p0 : 24;                           // 0x1
} tVIF1_NUM;    // 0x4 bytes
typedef struct {
    unsigned int BASE : 10;                         // 0x0
    unsigned int p0 : 22;                           // 0x1
} tVIF1_BASE;    // 0x4 bytes
typedef struct {
    unsigned int OFFSET : 10;                       // 0x0
    unsigned int p0 : 22;                           // 0x1
} tVIF1_OFST;    // 0x4 bytes
typedef struct {
    unsigned int TOPS : 10;                         // 0x0
    unsigned int p0 : 22;                           // 0x1
} tVIF1_TOPS;    // 0x4 bytes
typedef struct {
    unsigned int TOP : 10;                          // 0x0
    unsigned int p0 : 22;                           // 0x1
} tVIF1_TOP;    // 0x4 bytes
typedef struct {
    unsigned int DIR : 1;                           // 0x0
    unsigned int p0 : 1;                            // 0x0
    unsigned int MOD : 2;                           // 0x0
    unsigned int ASP : 2;                           // 0x0
    unsigned int TTE : 1;                           // 0x0
    unsigned int TIE : 1;                           // 0x0
    unsigned int STR : 1;                           // 0x1
    unsigned int p1 : 7;                            // 0x1
    unsigned int TAG : 16;                          // 0x2
} tD_CHCR;    // 0x4 bytes
typedef struct {
    unsigned int ADDR : 31;                         // 0x0
    unsigned int SPR : 1;                           // 0x3
} tD_MADR;    // 0x4 bytes
typedef struct {
    unsigned int QWC : 16;                          // 0x0
    unsigned int p0 : 16;                           // 0x2
} tD_QWC;    // 0x4 bytes
typedef struct {
    unsigned int ADDR : 31;                         // 0x0
    unsigned int SPR : 1;                           // 0x3
} tD_TADR;    // 0x4 bytes
typedef struct {
    unsigned int ADDR : 31;                         // 0x0
    unsigned int SPR : 1;                           // 0x3
} tD_ASR0;    // 0x4 bytes
typedef struct {
    unsigned int ADDR : 31;                         // 0x0
    unsigned int SPR : 1;                           // 0x3
} tD_ASR1;    // 0x4 bytes
typedef struct {
    unsigned int ADDR : 14;                         // 0x0
    unsigned int p0 : 18;                           // 0x1
} tD_SADR;    // 0x4 bytes
typedef struct {
    unsigned int DMAE : 1;                          // 0x0
    unsigned int RELE : 1;                          // 0x0
    unsigned int MFD : 2;                           // 0x0
    unsigned int STS : 2;                           // 0x0
    unsigned int STD : 2;                           // 0x0
    unsigned int RCYC : 3;                          // 0x1
    unsigned int p0 : 21;                           // 0x1
} tD_CTRL;    // 0x4 bytes
typedef struct {
    unsigned int CIS0 : 1;                          // 0x0
    unsigned int CIS1 : 1;                          // 0x0
    unsigned int CIS2 : 1;                          // 0x0
    unsigned int CIS3 : 1;                          // 0x0
    unsigned int CIS4 : 1;                          // 0x0
    unsigned int CIS5 : 1;                          // 0x0
    unsigned int CIS6 : 1;                          // 0x0
    unsigned int CIS7 : 1;                          // 0x0
    unsigned int CIS8 : 1;                          // 0x1
    unsigned int CIS9 : 1;                          // 0x1
    unsigned int p0 : 3;                            // 0x1
    unsigned int SIS : 1;                           // 0x1
    unsigned int MEIS : 1;                          // 0x1
    unsigned int BEIS : 1;                          // 0x1
    unsigned int CIM0 : 1;                          // 0x2
    unsigned int CIM1 : 1;                          // 0x2
    unsigned int CIM2 : 1;                          // 0x2
    unsigned int CIM3 : 1;                          // 0x2
    unsigned int CIM4 : 1;                          // 0x2
    unsigned int CIM5 : 1;                          // 0x2
    unsigned int CIM6 : 1;                          // 0x2
    unsigned int CIM7 : 1;                          // 0x2
    unsigned int CIM8 : 1;                          // 0x3
    unsigned int CIM9 : 1;                          // 0x3
    unsigned int p1 : 3;                            // 0x3
    unsigned int SIM : 1;                           // 0x3
    unsigned int MEIM : 1;                          // 0x3
    unsigned int p2 : 1;                            // 0x3
} tD_STAT;    // 0x4 bytes
typedef struct {
    unsigned int CPC0 : 1;                          // 0x0
    unsigned int CPC1 : 1;                          // 0x0
    unsigned int CPC2 : 1;                          // 0x0
    unsigned int CPC3 : 1;                          // 0x0
    unsigned int CPC4 : 1;                          // 0x0
    unsigned int CPC5 : 1;                          // 0x0
    unsigned int CPC6 : 1;                          // 0x0
    unsigned int CPC7 : 1;                          // 0x0
    unsigned int CPC8 : 1;                          // 0x1
    unsigned int CPC9 : 1;                          // 0x1
    unsigned int p0 : 6;                            // 0x1
    unsigned int CDE0 : 1;                          // 0x2
    unsigned int CDE1 : 1;                          // 0x2
    unsigned int CDE2 : 1;                          // 0x2
    unsigned int CDE3 : 1;                          // 0x2
    unsigned int CDE4 : 1;                          // 0x2
    unsigned int CDE5 : 1;                          // 0x2
    unsigned int CDE6 : 1;                          // 0x2
    unsigned int CDE7 : 1;                          // 0x2
    unsigned int CDE8 : 1;                          // 0x3
    unsigned int CDE9 : 1;                          // 0x3
    unsigned int p1 : 5;                            // 0x3
    unsigned int PCE : 1;                           // 0x3
} tD_PCR;    // 0x4 bytes
typedef struct {
    unsigned int SQWC : 8;                          // 0x0
    unsigned int p0 : 8;                            // 0x1
    unsigned int TQWC : 8;                          // 0x2
    unsigned int p1 : 8;                            // 0x3
} tD_SQWC;    // 0x4 bytes
typedef struct {
    unsigned int RMSK : 31;                         // 0x0
    unsigned int p0 : 1;                            // 0x3
} tD_RBSR;    // 0x4 bytes
typedef struct {
    unsigned int ADDR : 31;                         // 0x0
    unsigned int p0 : 1;                            // 0x3
} tD_RBOR;    // 0x4 bytes
typedef struct {
    unsigned int ADDR : 31;                         // 0x0
    unsigned int p0 : 1;                            // 0x3
} tD_STADR;    // 0x4 bytes
typedef struct {
    unsigned int p0 : 16;                           // 0x0
    unsigned int CPND : 1;                          // 0x2
    unsigned int p1 : 15;                           // 0x2
} tD_ENABLER;    // 0x4 bytes
typedef struct {
    unsigned int p0 : 16;                           // 0x0
    unsigned int CPND : 1;                          // 0x2
    unsigned int p1 : 15;                           // 0x2
} tD_ENABLEW;    // 0x4 bytes
typedef struct {
    unsigned int EN1 : 1;                           // 0x0
    unsigned int EN2 : 1;                           // 0x0
    unsigned int CRTMD : 3;                         // 0x0
    unsigned int MMOD : 1;                          // 0x0
    unsigned int AMOD : 1;                          // 0x0
    unsigned int SLBG : 1;                          // 0x0
    unsigned int ALP : 8;                           // 0x1
    unsigned int p0 : 16;                           // 0x2
    unsigned int p1;                                // 0x4
} tGS_PMODE;    // 0x8 bytes
typedef struct {
    unsigned int INT : 1;                           // 0x0
    unsigned int FFMD : 1;                          // 0x0
    unsigned int DPMS : 2;                          // 0x0
    unsigned int p0 : 28;                           // 0x0
    unsigned int p1;                                // 0x4
} tGS_SMODE2;    // 0x8 bytes
typedef struct {
    unsigned int FBP : 9;                           // 0x0
    unsigned int FBW : 6;                           // 0x1
    unsigned int PSM : 5;                           // 0x1
    unsigned int p0 : 12;                           // 0x2
    unsigned int DBX : 11;                          // 0x4
    unsigned int DBY : 11;                          // 0x5
    unsigned int p1 : 10;                           // 0x6
} tGS_DISPFB1;    // 0x8 bytes
typedef struct {
    unsigned int DX : 12;                           // 0x0
    unsigned int DY : 11;                           // 0x1
    unsigned int MAGH : 4;                          // 0x2
    unsigned int MAGV : 2;                          // 0x3
    unsigned int p0 : 3;                            // 0x3
    unsigned int DW : 12;                           // 0x4
    unsigned int DH : 11;                           // 0x5
    unsigned int p1 : 9;                            // 0x6
} tGS_DISPLAY1;    // 0x8 bytes
typedef struct {
    unsigned int FBP : 9;                           // 0x0
    unsigned int FBW : 6;                           // 0x1
    unsigned int PSM : 5;                           // 0x1
    unsigned int p0 : 12;                           // 0x2
    unsigned int DBX : 11;                          // 0x4
    unsigned int DBY : 11;                          // 0x5
    unsigned int p1 : 10;                           // 0x6
} tGS_DISPFB2;    // 0x8 bytes
typedef struct {
    unsigned int DX : 12;                           // 0x0
    unsigned int DY : 11;                           // 0x1
    unsigned int MAGH : 4;                          // 0x2
    unsigned int MAGV : 2;                          // 0x3
    unsigned int p0 : 3;                            // 0x3
    unsigned int DW : 12;                           // 0x4
    unsigned int DH : 11;                           // 0x5
    unsigned int p1 : 9;                            // 0x6
} tGS_DISPLAY2;    // 0x8 bytes
typedef struct {
    unsigned int EXBP : 14;                         // 0x0
    unsigned int EXBW : 6;                          // 0x1
    unsigned int FBIN : 2;                          // 0x2
    unsigned int WFFMD : 1;                         // 0x2
    unsigned int EMODA : 2;                         // 0x2
    unsigned int EMODC : 2;                         // 0x3
    unsigned int p0 : 5;                            // 0x3
    unsigned int WDX : 11;                          // 0x4
    unsigned int WDY : 11;                          // 0x5
    unsigned int p1 : 10;                           // 0x6
} tGS_EXTBUF;    // 0x8 bytes
typedef struct {
    unsigned int SX : 12;                           // 0x0
    unsigned int SY : 11;                           // 0x1
    unsigned int SMPH : 4;                          // 0x2
    unsigned int SMPV : 2;                          // 0x3
    unsigned int p0 : 3;                            // 0x3
    unsigned int WW : 12;                           // 0x4
    unsigned int WH : 11;                           // 0x5
    unsigned int p1 : 9;                            // 0x6
} tGS_EXTDATA;    // 0x8 bytes
typedef struct {
    unsigned int WRITE : 1;                         // 0x0
    unsigned int p0 : 31;                           // 0x0
    unsigned int p1;                                // 0x4
} tGS_EXTWRITE;    // 0x8 bytes
typedef struct {
    unsigned int R : 8;                             // 0x0
    unsigned int G : 8;                             // 0x1
    unsigned int B : 8;                             // 0x2
    unsigned int p0 : 8;                            // 0x3
    unsigned int p1;                                // 0x4
} tGS_BGCOLOR;    // 0x8 bytes
typedef struct {
    unsigned int SIGNAL : 1;                        // 0x0
    unsigned int FINISH : 1;                        // 0x0
    unsigned int HSINT : 1;                         // 0x0
    unsigned int VSINT : 1;                         // 0x0
    unsigned int EDWINT : 1;                        // 0x0
    unsigned int p0 : 3;                            // 0x0
    unsigned int FLUSH : 1;                         // 0x1
    unsigned int RESET : 1;                         // 0x1
    unsigned int p1 : 2;                            // 0x1
    unsigned int NFIELD : 1;                        // 0x1
    unsigned int FIELD : 1;                         // 0x1
    unsigned int FIFO : 2;                          // 0x1
    unsigned int REV : 8;                           // 0x2
    unsigned int ID : 8;                            // 0x3
    unsigned int p2;                                // 0x4
} tGS_CSR;    // 0x8 bytes
typedef struct {
    unsigned int p0 : 8;                            // 0x0
    unsigned int SIGMSK : 1;                        // 0x1
    unsigned int FINISHMSK : 1;                     // 0x1
    unsigned int HSMSK : 1;                         // 0x1
    unsigned int VSMSK : 1;                         // 0x1
    unsigned int EDWMSK : 1;                        // 0x1
    unsigned int p1 : 19;                           // 0x1
    unsigned int p2;                                // 0x4
} tGS_IMR;    // 0x8 bytes
typedef struct {
    unsigned int DIR : 1;                           // 0x0
    unsigned int p0 : 31;                           // 0x0
    unsigned int p1;                                // 0x4
} tGS_BUSDIR;    // 0x8 bytes
typedef struct {
    unsigned int SIGID;                             // 0x0
    unsigned int LBLID;                             // 0x4
} tGS_SIGLBLID;    // 0x8 bytes
struct _sceDmaTag {
    unsigned short qwc;                             // 0x0
    unsigned char mark;                             // 0x2
    unsigned char id;                               // 0x3
    _sceDmaTag *next;                               // 0x4
    unsigned int p[2];                              // 0x8
};    // 0x10 bytes
typedef _sceDmaTag sceDmaTag;
typedef struct {
    unsigned char sts;                              // 0x0
    unsigned char std;                              // 0x1
    unsigned char mfd;                              // 0x2
    unsigned char rcycle;                           // 0x3
    unsigned short express;                         // 0x4
    unsigned short notify;                          // 0x6
    unsigned short sqwc;                            // 0x8
    unsigned short tqwc;                            // 0xA
    void *rbadr;                                    // 0xC
    unsigned int rbmsk;                             // 0x10
} sceDmaEnv;    // 0x14 bytes
typedef struct {
    tD_CHCR chcr;                                   // 0x0
    unsigned int p0[3];                             // 0x4
    void *madr;                                     // 0x10
    unsigned int p1[3];                             // 0x14
    unsigned int qwc;                               // 0x20
    unsigned int p2[3];                             // 0x24
    sceDmaTag *tadr;                                // 0x30
    unsigned int p3[3];                             // 0x34
    void *as0;                                      // 0x40
    unsigned int p4[3];                             // 0x44
    void *as1;                                      // 0x50
    unsigned int p5[3];                             // 0x54
    unsigned int p6[4];                             // 0x60
    unsigned int p7[4];                             // 0x70
    void *sadr;                                     // 0x80
    unsigned int p8[3];                             // 0x84
} sceDmaChan;    // 0x90 bytes
typedef struct {
    tGS_PMODE pmode;                                // 0x0
    tGS_SMODE2 smode2;                              // 0x8
    tGS_DISPFB2 dispfb;                             // 0x10
    tGS_DISPLAY2 display;                           // 0x18
    tGS_BGCOLOR bgcolor;                            // 0x20
} sceGsDispEnv;    // 0x28 bytes
typedef struct {
    sceGsFrame frame1;                              // 0x0
    unsigned long frame1addr;                       // 0x8
    sceGsZbuf zbuf1;                                // 0x10
    long zbuf1addr;                                 // 0x18
    sceGsXyoffset xyoffset1;                        // 0x20
    long xyoffset1addr;                             // 0x28
    sceGsScissor scissor1;                          // 0x30
    long scissor1addr;                              // 0x38
    sceGsPrmodecont prmodecont;                     // 0x40
    long prmodecontaddr;                            // 0x48
    sceGsColclamp colclamp;                         // 0x50
    long colclampaddr;                              // 0x58
    sceGsDthe dthe;                                 // 0x60
    long dtheaddr;                                  // 0x68
    sceGsTest test1;                                // 0x70
    long test1addr;                                 // 0x78
} sceGsDrawEnv1;    // 0x80 bytes
typedef struct {
    sceGsFrame frame2;                              // 0x0
    unsigned long frame2addr;                       // 0x8
    sceGsZbuf zbuf2;                                // 0x10
    long zbuf2addr;                                 // 0x18
    sceGsXyoffset xyoffset2;                        // 0x20
    long xyoffset2addr;                             // 0x28
    sceGsScissor scissor2;                          // 0x30
    long scissor2addr;                              // 0x38
    sceGsPrmodecont prmodecont;                     // 0x40
    long prmodecontaddr;                            // 0x48
    sceGsColclamp colclamp;                         // 0x50
    long colclampaddr;                              // 0x58
    sceGsDthe dthe;                                 // 0x60
    long dtheaddr;                                  // 0x68
    sceGsTest test2;                                // 0x70
    long test2addr;                                 // 0x78
} sceGsDrawEnv2;    // 0x80 bytes
typedef struct {
    sceGsTest testa;                                // 0x0
    long testaaddr;                                 // 0x8
    sceGsPrim prim;                                 // 0x10
    long primaddr;                                  // 0x18
    sceGsRgbaq rgbaq;                               // 0x20
    long rgbaqaddr;                                 // 0x28
    sceGsXyz xyz2a;                                 // 0x30
    long xyz2aaddr;                                 // 0x38
    sceGsXyz xyz2b;                                 // 0x40
    long xyz2baddr;                                 // 0x48
    sceGsTest testb;                                // 0x50
    long testbaddr;                                 // 0x58
} sceGsClear;    // 0x60 bytes
typedef struct {
    sceGsDispEnv disp[2];                           // 0x0
    sceGifTag giftag0;                              // 0x50
    sceGsDrawEnv1 draw0;                            // 0x60
    sceGsClear clear0;                              // 0xE0
    sceGifTag giftag1;                              // 0x140
    sceGsDrawEnv1 draw1;                            // 0x150
    sceGsClear clear1;                              // 0x1D0
} sceGsDBuff;    // 0x230 bytes
typedef struct {
    sceGsDispEnv disp[2];                           // 0x0
    sceGifTag giftag0;                              // 0x50
    sceGsDrawEnv1 draw01;                           // 0x60
    sceGsDrawEnv2 draw02;                           // 0xE0
    sceGsClear clear0;                              // 0x160
    sceGifTag giftag1;                              // 0x1C0
    sceGsDrawEnv1 draw11;                           // 0x1D0
    sceGsDrawEnv2 draw12;                           // 0x250
    sceGsClear clear1;                              // 0x2D0
} sceGsDBuffDc;    // 0x330 bytes
typedef struct {
    sceGsTexflush texflush;                         // 0x0
    long texflushaddr;                              // 0x8
    sceGsTex1 tex11;                                // 0x10
    long tex11addr;                                 // 0x18
    sceGsTex0 tex01;                                // 0x20
    long tex01addr;                                 // 0x28
    sceGsClamp clamp1;                              // 0x30
    long clamp1addr;                                // 0x38
} sceGsTexEnv;    // 0x40 bytes
typedef struct {
    sceGsTexflush texflush;                         // 0x0
    long texflushaddr;                              // 0x8
    sceGsTex1 tex12;                                // 0x10
    long tex12addr;                                 // 0x18
    sceGsTex0 tex02;                                // 0x20
    long tex02addr;                                 // 0x28
    sceGsClamp clamp2;                              // 0x30
    long clamp2addr;                                // 0x38
} sceGsTexEnv2;    // 0x40 bytes
typedef struct {
    sceGsAlpha alpha1;                              // 0x0
    long alpha1addr;                                // 0x8
    sceGsPabe pabe;                                 // 0x10
    long pabeaddr;                                  // 0x18
    sceGsTexa texa;                                 // 0x20
    long texaaddr;                                  // 0x28
    sceGsFba fba1;                                  // 0x30
    long fba1addr;                                  // 0x38
} sceGsAlphaEnv;    // 0x40 bytes
typedef struct {
    sceGsAlpha alpha2;                              // 0x0
    long alpha2addr;                                // 0x8
    sceGsPabe pabe;                                 // 0x10
    long pabeaddr;                                  // 0x18
    sceGsTexa texa;                                 // 0x20
    long texaaddr;                                  // 0x28
    sceGsFba fba2;                                  // 0x30
    long fba2addr;                                  // 0x38
} sceGsAlphaEnv2;    // 0x40 bytes
typedef struct {
    sceGifTag giftag0;                              // 0x0
    sceGsBitbltbuf bitbltbuf;                       // 0x10
    long bitbltbufaddr;                             // 0x18
    sceGsTrxpos trxpos;                             // 0x20
    long trxposaddr;                                // 0x28
    sceGsTrxreg trxreg;                             // 0x30
    long trxregaddr;                                // 0x38
    sceGsTrxdir trxdir;                             // 0x40
    long trxdiraddr;                                // 0x48
    sceGifTag giftag1;                              // 0x50
} sceGsLoadImage;    // 0x60 bytes
typedef struct {
    unsigned int vifcode[4];                        // 0x0
    sceGifTag giftag;                               // 0x10
    sceGsBitbltbuf bitbltbuf;                       // 0x20
    long bitbltbufaddr;                             // 0x28
    sceGsTrxpos trxpos;                             // 0x30
    long trxposaddr;                                // 0x38
    sceGsTrxreg trxreg;                             // 0x40
    long trxregaddr;                                // 0x48
    sceGsFinish finish;                             // 0x50
    long finishaddr;                                // 0x58
    sceGsTrxdir trxdir;                             // 0x60
    long trxdiraddr;                                // 0x68
} sceGsStoreImage;    // 0x70 bytes
typedef struct {
    short sceGsInterMode;                           // 0x0
    short sceGsOutMode;                             // 0x2
    short sceGsFFMode;                              // 0x4
    short sceGsVersion;                             // 0x6
    int (*sceGsVSCfunc)();                          // 0x8
    int sceGsVSCid;                                 // 0xC
} sceGsGParam;    // 0x10 bytes
typedef struct {
    unsigned int *pCurrent;                         // 0x0
    u_long128 *pBase;                               // 0x4
    u_long128 *pDmaTag;                             // 0x8
    unsigned long *pGifTag;                         // 0xC
} sceGifPacket;    // 0x10 bytes
struct _sif_rpc_data {
    void *paddr;                                    // 0x0
    unsigned int pid;                               // 0x4
    int tid;                                        // 0x8
    unsigned int mode;                              // 0xC
};    // 0x10 bytes
typedef _sif_rpc_data sceSifRpcData;
typedef void (*sceSifEndFunc)();
struct _sif_client_data {
    _sif_rpc_data rpcd;                             // 0x0
    unsigned int command;                           // 0x10
    void *buff;                                     // 0x14
    void *cbuff;                                    // 0x18
    sceSifEndFunc func;                             // 0x1C
    void *para;                                     // 0x20
    _sif_serve_data *serve;                         // 0x24
};    // 0x28 bytes
typedef _sif_client_data sceSifClientData;
struct _sif_receive_data {
    _sif_rpc_data rpcd;                             // 0x0
    void *src;                                      // 0x10
    void *dest;                                     // 0x14
    int size;                                       // 0x18
};    // 0x1C bytes
typedef _sif_receive_data sceSifReceiveData;
typedef void *(*sceSifRpcFunc)();
struct _sif_serve_data {
    unsigned int command;                           // 0x0
    sceSifRpcFunc func;                             // 0x4
    void *buff;                                     // 0x8
    int size;                                       // 0xC
    sceSifRpcFunc cfunc;                            // 0x10
    void *cbuff;                                    // 0x14
    int csize;                                      // 0x18
    sceSifClientData *client;                       // 0x1C
    void *paddr;                                    // 0x20
    unsigned int fno;                               // 0x24
    void *receive;                                  // 0x28
    int rsize;                                      // 0x2C
    int rmode;                                      // 0x30
    unsigned int rid;                               // 0x34
    _sif_serve_data *link;                          // 0x38
    _sif_serve_data *next;                          // 0x3C
    _sif_queue_data *base;                          // 0x40
};    // 0x44 bytes
typedef _sif_serve_data sceSifServeData;
struct _sif_queue_data {
    int key;                                        // 0x0
    int active;                                     // 0x4
    _sif_serve_data *link;                          // 0x8
    _sif_serve_data *start;                         // 0xC
    _sif_serve_data *end;                           // 0x10
    _sif_queue_data *next;                          // 0x14
};    // 0x18 bytes
typedef _sif_queue_data sceSifQueueData;
struct mallinfo {
    int arena;                                      // 0x0
    int ordblks;                                    // 0x4
    int smblks;                                     // 0x8
    int hblks;                                      // 0xC
    int hblkhd;                                     // 0x10
    int usmblks;                                    // 0x14
    int fsmblks;                                    // 0x18
    int uordblks;                                   // 0x1C
    int fordblks;                                   // 0x20
    int keepcost;                                   // 0x24
};    // 0x28 bytes
typedef struct {
    unsigned int *pCurrent;                         // 0x0
    u_long128 *pBase;                               // 0x4
    u_long128 *pDmaTag;                             // 0x8
    unsigned int pad03;                             // 0xC
} sceDmaPacket;    // 0x10 bytes
typedef struct {
    unsigned int *pCurrent;                         // 0x0
    u_long128 *pBase;                               // 0x4
    u_long128 *pDmaTag;                             // 0x8
    unsigned int *pVifCode;                         // 0xC
    unsigned int numlen;                            // 0x10
    unsigned int pad11;                             // 0x14
    unsigned int pad12;                             // 0x18
    unsigned int pad13;                             // 0x1C
} sceVif0Packet;    // 0x20 bytes
typedef struct {
    unsigned int *pCurrent;                         // 0x0
    u_long128 *pBase;                               // 0x4
    u_long128 *pDmaTag;                             // 0x8
    unsigned int *pVifCode;                         // 0xC
    unsigned int numlen;                            // 0x10
    unsigned long *pGifTag;                         // 0x14
    unsigned int pad12;                             // 0x18
    unsigned int pad13;                             // 0x1C
} sceVif1Packet;    // 0x20 bytes
typedef int qword[4];
typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));
typedef float vec3_t[3];
typedef struct {
    int size;                                       // 0x0
    sceGifTag giftag __attribute__((aligned(16)));  // 0x10
    sceGsTexEnv gs_tex;                             // 0x20
} texenv_t;    // 0x60 bytes
typedef struct {
    int size;                                       // 0x0
    sceGifTag giftag __attribute__((aligned(16)));  // 0x10
    sceGsAlphaEnv gs_alpha;                         // 0x20
} alphaenv_t;    // 0x60 bytes
typedef union {
    u_long128 ul128;
    unsigned long ul64[2];
    unsigned int ui32[4];
    pxVec4f fvect;
} QWdata_t;    // 0x10 bytes
typedef union {
    unsigned long long ul128[2];
    unsigned long ul64[4];
    unsigned int ui32[8];
    pxVec4f fvect[2];
} PetePacketData_t;    // 0x20 bytes
typedef union {
    unsigned long long ul128[3];
    unsigned long ul64[6];
    unsigned int ui32[12];
    pxVec4f fvect[3];
} PartPacketData_t;    // 0x30 bytes
typedef struct {
    QWdata_t *buf;                                  // 0x0
    unsigned int size;                              // 0x4
    unsigned int *pBase;                            // 0x8
} gifpacket_t;    // 0xC bytes
typedef struct {
    PetePacketData_t *buf;                          // 0x0
    unsigned int size;                              // 0x4
    unsigned int *pBase;                            // 0x8
} petepacket_t;    // 0xC bytes
typedef struct {
    PartPacketData_t *buf;                          // 0x0
    unsigned int size;                              // 0x4
    unsigned int *pBase;                            // 0x8
} partpacket_t;    // 0xC bytes
typedef struct {
    int size;                                       // 0x0
    sceGifTag giftag __attribute__((aligned(16)));  // 0x10
    QWdata_t data;                                  // 0x20
} GenericPacket_t;    // 0x30 bytes
typedef unsigned char TIM2_UCHAR8;
typedef unsigned int TIM2_UINT32;
typedef unsigned short TIM2_UINT16;
typedef unsigned long TIM2_UINT64;
typedef struct {
    unsigned char FileId[4];                        // 0x0
    TIM2_UCHAR8 FormatVersion;                      // 0x4
    TIM2_UCHAR8 FormatId;                           // 0x5
    TIM2_UINT16 Pictures;                           // 0x6
    unsigned char pad[8];                           // 0x8
} TIM2_FILEHEADER;    // 0x10 bytes
typedef struct {
    TIM2_UINT32 TotalSize;                          // 0x0
    TIM2_UINT32 ClutSize;                           // 0x4
    TIM2_UINT32 ImageSize;                          // 0x8
    TIM2_UINT16 HeaderSize;                         // 0xC
    TIM2_UINT16 ClutColors;                         // 0xE
    TIM2_UCHAR8 PictFormat;                         // 0x10
    TIM2_UCHAR8 MipMapTextures;                     // 0x11
    TIM2_UCHAR8 ClutType;                           // 0x12
    TIM2_UCHAR8 ImageType;                          // 0x13
    TIM2_UINT16 ImageWidth;                         // 0x14
    TIM2_UINT16 ImageHeight;                        // 0x16
    TIM2_UINT64 GsTex0;                             // 0x18
    TIM2_UINT64 GsTex1;                             // 0x20
    TIM2_UINT32 GsTexaFbaPabe;                      // 0x28
    TIM2_UINT32 GsTexClut;                          // 0x2C
} TIM2_PICTUREHEADER;    // 0x30 bytes
typedef struct {
    TIM2_UINT64 GsMiptbp1;                          // 0x0
    TIM2_UINT64 GsMiptbp2;                          // 0x8
    unsigned int MMImageSize[0];                    // 0x10
} TIM2_MIPMAPHEADER;    // 0x10 bytes
typedef struct {
    unsigned char ExHeaderId[4];                    // 0x0
    TIM2_UINT32 UserSpaceSize;                      // 0x4
    TIM2_UINT32 UserDataSize;                       // 0x8
    TIM2_UINT32 Reserved;                           // 0xC
} TIM2_EXHEADER;    // 0x10 bytes
typedef PxRectWH<int> PxRectWHi;
typedef PxRect<int> PxRecti;
typedef PxRectWH<float> PxRectWHf;
typedef PxRect<float> PxRectf;
typedef short SINT16;
typedef unsigned short UINT16;
typedef int SINT32;
typedef unsigned int UINT32;
typedef signed char SINT8;
typedef unsigned char UINT8;
struct _devDir {
    UINT16 tagValue;                                // 0x0
    UINT32 tagOffset;                               // 0x4
    UINT32 tagSize;                                 // 0x8
};    // 0xC bytes
typedef _devDir DevDir;
struct _TGAFile {
    UINT8 idLength;                                 // 0x0
    UINT8 mapType;                                  // 0x1
    UINT8 imageType;                                // 0x2
    UINT16 mapOrigin;                               // 0x4
    UINT8 mapLength;                                // 0x6
    UINT8 mapWidth;                                 // 0x7
    UINT16 xOrigin;                                 // 0x8
    UINT16 yOrigin;                                 // 0xA
    UINT16 imageWidth;                              // 0xC
    UINT16 imageHeight;                             // 0xE
    UINT8 pixelDepth;                               // 0x10
    UINT8 imageDesc;                                // 0x11
    char idString[256];                             // 0x12
    UINT16 devTags;                                 // 0x112
    DevDir *devDirs;                                // 0x114
    UINT16 extSize;                                 // 0x118
    char author[41];                                // 0x11A
    char authorCom[4][81];                          // 0x143
    UINT16 month;                                   // 0x288
    UINT16 day;                                     // 0x28A
    UINT16 year;                                    // 0x28C
    UINT16 hour;                                    // 0x28E
    UINT16 minute;                                  // 0x290
    UINT16 second;                                  // 0x292
    char jobID[41];                                 // 0x294
    UINT16 jobHours;                                // 0x2BE
    UINT16 jobMinutes;                              // 0x2C0
    UINT16 jobSeconds;                              // 0x2C2
    char softID[41];                                // 0x2C4
    UINT16 versionNum;                              // 0x2EE
    UINT8 versionLet;                               // 0x2F0
    UINT32 keyColor;                                // 0x2F4
    UINT16 pixNumerator;                            // 0x2F8
    UINT16 pixDenominator;                          // 0x2FA
    UINT16 gammaNumerator;                          // 0x2FC
    UINT16 gammaDenominator;                        // 0x2FE
    UINT32 colorCorrectOffset;                      // 0x300
    UINT32 stampOffset;                             // 0x304
    UINT32 scanLineOffset;                          // 0x308
    UINT8 alphaAttribute;                           // 0x30C
    UINT32 *scanLineTable;                          // 0x310
    UINT8 stampWidth;                               // 0x314
    UINT8 stampHeight;                              // 0x315
    void *postStamp;                                // 0x318
    UINT16 *colorCorrectTable;                      // 0x31C
    UINT32 extAreaOffset;                           // 0x320
    UINT32 devDirOffset;                            // 0x324
    char signature[18];                             // 0x328
};    // 0x33C bytes
typedef _TGAFile TGAFile_t;
struct tagBMPFILE {
    char chType[2];                                 // 0x0
    unsigned int nFSize;                            // 0x2
    unsigned short nReserved;                       // 0x6
    unsigned short nReserved2;                      // 0x8
    unsigned int nImageOFS;                         // 0xA
    unsigned int biSize;                            // 0xE
    int biWidth;                                    // 0x12
    int biHeight;                                   // 0x16
    unsigned short biPlanes;                        // 0x1A
    unsigned short biBitCount;                      // 0x1C
    unsigned int biCompression;                     // 0x1E
    unsigned int biSizeImage;                       // 0x22
    int biXPelsPerMeter;                            // 0x26
    int biYPelsPerMeter;                            // 0x2A
    unsigned int biClrUsed;                         // 0x2E
    unsigned int biClrImportant;                    // 0x32
} __attribute__((packed));    // 0x36 bytes
typedef tagBMPFILE BMPFile_t;
struct TIMid_s {
    unsigned int ID : 8;                            // 0x0
    unsigned int VERSION : 8;                       // 0x1
    unsigned int pad16 : 16;                        // 0x2
};    // 0x4 bytes
typedef TIMid_s TIMid_t;
struct TIMflag_s {
    unsigned int PMODE : 3;                         // 0x0
    unsigned int CF : 1;                            // 0x0
    unsigned int pad28 : 28;                        // 0x0
};    // 0x4 bytes
typedef TIMflag_s TIMflag_t;
struct TIMCLUT_s {
    int BNUM;                                       // 0x0
    short DX;                                       // 0x4
    short DY;                                       // 0x6
    short W;                                        // 0x8
    short H;                                        // 0xA
};    // 0xC bytes
typedef TIMCLUT_s TIMCLUT_t;
struct TIMimage_s {
    int BNUM;                                       // 0x0
    short DX;                                       // 0x4
    short DY;                                       // 0x6
    short W;                                        // 0x8
    short H;                                        // 0xA
};    // 0xC bytes
typedef TIMimage_s TIMimage_t;
struct TIMfile_s {
    TIMid_t ID;                                     // 0x0
    TIMflag_t Flag;                                 // 0x4
} __attribute__((packed));    // 0x8 bytes
typedef TIMfile_s TIMfile_t;
struct GsIMAGE_s {
    unsigned int bitdepth;                          // 0x0
    short px;                                       // 0x4
    short py;                                       // 0x6
    unsigned short pw;                              // 0x8
    unsigned short ph;                              // 0xA
    unsigned int *pixel;                            // 0xC
    short cx;                                       // 0x10
    short cy;                                       // 0x12
    unsigned short cw;                              // 0x14
    unsigned short ch;                              // 0x16
    unsigned int flags;                             // 0x18
    unsigned int *clut;                             // 0x1C
};    // 0x20 bytes
typedef GsIMAGE_s GsIMAGE_t;
struct texturecontainer_s {
    u_long128 *pBuff;                               // 0x0
    unsigned char nUsed;                            // 0x4
    unsigned char nFrame;                           // 0x5
    unsigned char nNumFrames;                       // 0x6
    unsigned char nAnimFlags;                       // 0x7
    unsigned short nWidth;                          // 0x8
    unsigned short nHeight;                         // 0xA
    unsigned short nFormat;                         // 0xC
    unsigned short nPalFormat;                      // 0xE
    unsigned short nBufferWidthPixels;              // 0x10
    unsigned short nClutLocation;                   // 0x12
    unsigned short nResident;                       // 0x14
    unsigned short nFlags;                          // 0x16
    unsigned short nSlot;                           // 0x18
    unsigned short nLock;                           // 0x1A
    int nConverted32;                               // 0x1C
    unsigned int VRAMaddr;                          // 0x20
    unsigned int nPalLength;                        // 0x24
    unsigned int nImgLength;                        // 0x28
    unsigned int Mip_Level1;                        // 0x2C
    unsigned int Mip_Level2;                        // 0x30
    unsigned int Mip_Level3;                        // 0x34
    void *pnPalette;                                // 0x38
    texenv_t palEnv;                                // 0x40
    sceGsLoadImage loadImage;                       // 0xA0
    sceGsLoadImage palImage;                        // 0x100
    GsIMAGE_t image;                                // 0x160
    unsigned long giftag[2];                        // 0x180
    sceGifPacket packetGS;                          // 0x190
    unsigned long long pnWork[8];                   // 0x1A0
    unsigned long tex0;                             // 0x220
    unsigned long miptbl;                           // 0x228
    unsigned int nEnum;                             // 0x230
    unsigned short nMemoryType;    // our name      // 0x234
    void *pTIM2Header;                              // 0x238
    unsigned long long m_VifBase[30];               // 0x240
    unsigned long long m_VifCallBase[30];           // 0x420
};    // 0x600 bytes
typedef texturecontainer_s texturecontainer_t;
class CTextureManager {
    unsigned int m_nBufferLocation;                 // 0x0
    unsigned int m_nBufferType;                     // 0x4
    int m_nCurrentTexture;                          // 0x8
    int m_nCurrentTexture2;                         // 0xC
    bool m_bAlphaTest;                              // 0x10
    int m_nNumTextures;                             // 0x14
    texturecontainer_t *m_pTextures;                // 0x18
public:
    void Reset();
    void Constructor();
    int CreateTexture(char *);
    int CreateTexture(int, int);
    int CreateTexture(int nFileID, char *file_buffer, int type);
    int CreateTexture(unsigned long long *, unsigned long long *, int, int, int, int);
    int New_CreateTexture(int nFileID, char *file_buffer, int type, int nMem, int nLock);
    void SetTextureMemoryType(unsigned int type);
    void SetTextureMemory(unsigned int address);
    void FreeTextureMemory(unsigned int address);
    unsigned int GetTextureMemory();
    unsigned int Calc_VRAM_Memory(int nSlot);
    void FreeAllTextures();
    texturecontainer_t *BindTexture(int nSlot, int nContext, bool bErase);
    texturecontainer_t *Make_Texture_Data(int nSlot, int nContext);
    texturecontainer_t *GetTextureInfo(int nSlot);
    texturecontainer_t *GetTextureInfoByEnum(uint nEnum);
    bool Has_Alpha(int nSlot);
    unsigned long func_00197910(int nSlot);
    unsigned long func_00197988(int nSlot);
    void OpenUploadCode(char *code_p);
    void AddUploadCodePalette(int nSlot, int skip);
    void AddUploadCodeMainTexture(int nSlot, int skip, int unknown);
    void AddUploadCodeMipMapTexture(int nSlot, int skip);
    void AddUploadCodeFlushTexture();
    char *CloseUploadCode();
    unsigned short Get_VRAM_Memory(int nSlot);
    void CallUploadTexture(char *code_p);
    unsigned long Get_Tex0(int nSlot);
    unsigned long Get_MipTbl(int nSlot);
    int GetTextureVRAMSize(int nSlot);
    int GetPaletteVRAMSize(int nSlot);
    int GetMipMapVRAMSize(int nSlot);
    bool EvictTexture(int nIndex);
    bool EvictTextureFromVRAM(int nIndex);
    void func_00198190(int nType);
    void func_00198230(int nIndex);
private:
    unsigned int GetVRAMBlock(texturecontainer_t *pContainer);
    bool New_ReadBMPFile(char *buffer, texturecontainer_t *pContainer, int mem);
    bool New_ReadP2NFile(char *buffer, texturecontainer_t *pContainer, int mem);
    int FindFreeSlot();
    void UploadTextureFast(texturecontainer_t *pContainer);
    void AddUploadAreaCode(u_long128 *source_buff, int dest_buff, int texture_qwc, int format, int width, int height, int buffer_width);
    void CreateTexturePacket(texturecontainer_t *pContainer, unsigned short tex_buff, unsigned short clut_buff, int nContext);
    void UploadTextureGS(texturecontainer_t *pContainer, unsigned short tex_buff);
    void CalcBufferWidth(texturecontainer_t *pContainer);
    void SetupLoadTextureGIF(texturecontainer_t *pContainer);
    void LoadTextureGIF(texturecontainer_t *pContainer);
    void SetupLoadTextureVIF1(texturecontainer_s *);
    void LoadTextureVIF1(texturecontainer_t *pContainer);
    bool ReadTGAFile(char *buffer, texturecontainer_t *pContainer);
    bool ReadBMPFile(char *buffer, texturecontainer_t *pContainer);
    bool ReadTIMFile(char *buffer, texturecontainer_t *pContainer);
    bool ReadTIM2File(char *buffer, texturecontainer_t *pContainer);
    bool ReadPNGFile(char *buffer, texturecontainer_t *pContainer);
    bool ReadP2NFile(char *buffer, texturecontainer_t *pContainer);
    void ProcessTIMPalette(void *pBuf, int nLen);
};    // 0x1C bytes
typedef struct {
    short model_file;                               // 0x0
    short texture_file;                             // 0x2
    short high_res_model_file;                      // 0x4
    short particle_subwad_file;                     // 0x6
    short mesh_subwad_file;                         // 0x8
    short path_subwad_file;                         // 0xA
    int shadow_model_file;                          // 0xC
} VARIATION_DEF;    // 0x10 bytes
struct MODEL_LOAD_INFO {
    MASTER_ENUM model;                              // 0x0
    VARIATION_DEF variation[10];                    // 0x4
};    // 0xA4 bytes
typedef struct {
    unsigned char type;                             // 0x0
    unsigned char mem;                              // 0x1
} LOAD_SOUND_DEF;    // 0x2 bytes
typedef struct {
    int charac;                                     // 0x0
    int type;                                       // 0x4
    int mem;                                        // 0x8
} LOAD_ANIMS_DEF;    // 0xC bytes
struct _GAME_CHUNK_CONTAINER {
    ME_CHUNK_TYPE eChunkType;                       // 0x0
    int iChunkID;                                   // 0x4
    void *pData;                                    // 0x8
};    // 0xC bytes
typedef _GAME_CHUNK_CONTAINER GAME_CHUNK_CONTAINER;
struct _GAME_CHUNK_MESH {
    int iSubObjectID;                               // 0x0
    int iParentChunkID;                             // 0x4
    float fRadius;                                  // 0x8
    float fCenterPos[3];                            // 0xC
    float fMin[3];                                  // 0x18
    float fMax[3];                                  // 0x24
    char pName[16];                                 // 0x30
};    // 0x40 bytes
typedef _GAME_CHUNK_MESH GAME_CHUNK_MESH;
struct _GAME_CHUNK_MESH_INSTANCE {
    unsigned int iSubObjectID;                      // 0x0
    unsigned int iParentChunkID;                    // 0x4
    unsigned int iIParentChunkID;                   // 0x8
};    // 0xC bytes
typedef _GAME_CHUNK_MESH_INSTANCE GAME_CHUNK_MESH_INSTANCE;
struct _GAME_CHUNK_LIGHT {
};    // 0x1 bytes
typedef _GAME_CHUNK_LIGHT GAME_CHUNK_LIGHT;
struct _GAME_CHUNK_SPLINE {
    int iPointCount;                                // 0x0
    int iParentChunkID;                             // 0x4
    int iCurrentPointIndex;                         // 0x8
    pxVec4f vecRot;                                 // 0x10
    MESplinePnt *pPoints;                           // 0x20
};    // 0x30 bytes
typedef _GAME_CHUNK_SPLINE GAME_CHUNK_SPLINE;
struct _GAME_CHUNK_CAMERA {
};    // 0x1 bytes
typedef _GAME_CHUNK_CAMERA GAME_CHUNK_CAMERA;
class ChunkContainer {
public:
    MEFile *m_pMEFile;                              // 0x0
    int m_iChunkCount;                              // 0x4
    int m_iRenderChunkCount;                        // 0x8
    GAME_CHUNK_CONTAINER *m_pChunkContainer;        // 0xC
    ChunkContainer();
    ~ChunkContainer();
    void Initialise(MEFile *pMEFile);
    void InitialiseChunks();
    void InitialiseChunk(GAME_CHUNK_CONTAINER *pGameChunk, MEChunkDummyData *pFileChunk);
    int GetFileChunkIDFromFileChunkPtr(MEChunkDummyData *pSearchingFileChunk);
    void CalcBoundingBox(MEChunkDummyData *pFileChunk, float *pfMin, float *pfMax);
    bool IsGameChunkPtrASpline(int iChunkID);
    bool IsGameChunkPtrACamera(int) const;
    int GetParentID(int iChunkID);
    GAME_CHUNK_CONTAINER *GetParentGameChunkPtr(int iChunkID);
    GAME_CHUNK_CONTAINER *GetGameChunkPtrFromChunkID(int iChunkID);
};    // 0x10 bytes
struct _EXTRAS_FILES {
    MASTER_ENUM iModel;                             // 0x0
    int iModel_File;                                // 0x4
    int iTexture_File;                              // 0x8
    char **pParts;                                  // 0xC
    int iPart_Size;                                 // 0x10
};    // 0x14 bytes
typedef _EXTRAS_FILES EXTRAS_FILES;
struct _EXTRAS_INSTANCES {
    MASTER_ENUM iModel;                             // 0x0
    int iSub_Arena;                                 // 0x4
    float fScale;                                   // 0x8
    float fYRot;                                    // 0xC
    int iSpeed;                                     // 0x10
    enEX_POSITION_TYPE iPosition_Type;              // 0x14
    int iPosition_Reff;                             // 0x18
    int iBase_Anim;                                 // 0x1C
    void (*UpdateRoutine)(GS_OBJECT_STRUCT *);      // 0x20
    int iArenaObj;                                  // 0x24
    float fZRot;                                    // 0x28
    GS_Object_Type *pGSObject;                      // 0x2C
};    // 0x30 bytes
typedef _EXTRAS_INSTANCES EXTRAS_INSTANCES;
struct _EXTRAS {
    _EXTRAS_FILES pModel[9][5];                     // 0x0
    _EXTRAS_INSTANCES pInstance[9][15];             // 0x384
};    // 0x1CD4 bytes
typedef _EXTRAS EXTRAS;
typedef struct {
    short object;                                   // 0x0
    short ox;                                       // 0x2
    short oz;                                       // 0x4
    short w;                                        // 0x6
    short h;                                        // 0x8
    char type;                                      // 0xA
    char flag;                                      // 0xB
    FSVECTOR pos;                                   // 0xC
    short gridx;                                    // 0x18
    short gridz;                                    // 0x1A
} OBJ_COLLISION_INFO;    // 0x1C bytes
typedef struct {
    int count;                                      // 0x0
    OBJ_COLLISION_INFO *data;                       // 0x4
} OBJ_COLLISION_DEF;    // 0x8 bytes
struct _OBJPROCINFO {
    short object;                                   // 0x0
    unsigned short radius;                          // 0x2
    unsigned int flags;                             // 0x4
    unsigned char processed;                        // 0x8
    signed char spline_parent;                      // 0x9
    unsigned char wall_group;                       // 0xA
    unsigned char spline_count;                     // 0xB
    unsigned int spline_flags;                      // 0xC
    float points[16][2];                            // 0x10
    unsigned short group_radius;                    // 0x90
    pxVec4f group_pos;                              // 0xA0
    _OBJPROCINFO *prev;                             // 0xB0
    _OBJPROCINFO *next;                             // 0xB4
};    // 0xC0 bytes
typedef _OBJPROCINFO OBJPROCINFO;
typedef struct {
    unsigned short count;                           // 0x0
    OBJPROCINFO *info;                              // 0x4
} OBJPROCDEF;    // 0x8 bytes
typedef struct {
    char *name;                                     // 0x0
    TRANSITION_ENUM type;                           // 0x4
} TRANS_DEF;    // 0x8 bytes
typedef struct {
    char *name;                                     // 0x0
    TRANSITION_SPLINE_ENUM type;                    // 0x4
} TRANS_SPLINE_DEF;    // 0x8 bytes
struct Yong_Camera_Header_tag {
    char magic[4];                                  // 0x0
    int ver;                                        // 0x4
    int number_of_frames;                           // 0x8
};    // 0xC bytes
typedef struct {
    short pz;                                       // 0x0
    short px;                                       // 0x2
    short py;                                       // 0x4
    short rz;                                       // 0x6
    short rx;                                       // 0x8
    short ry;                                       // 0xA
} CAMERA_FRAME_DEF;    // 0xC bytes
typedef struct {
    int pz;                                         // 0x0
    int px;                                         // 0x4
    int py;                                         // 0x8
    int rz;                                         // 0xC
    int rx;                                         // 0x10
    int ry;                                         // 0x14
} CAMERA_FRAME_DEF_LARGE;    // 0x18 bytes
struct _FORGE_SUPER_STANCE {
    int iBase_Time;                                 // 0x0
    int iXPos1;                                     // 0x4
    int iYPos;                                      // 0x8
    int iXPos2;                                     // 0xC
    float fScale;                                   // 0x10
    int iTime;                                      // 0x14
    int iRgb[3];                                    // 0x18
    int iMash_Toggle;                               // 0x24
};    // 0x28 bytes
typedef _FORGE_SUPER_STANCE FORGE_SUPER_STANCE;
struct _BIS_CHARGE {
    int iBlock[3];                                  // 0x0
    int iHit[3];                                    // 0xC
    int iTaunt;                                     // 0x18
    int iMax_Charge;                                // 0x1C
    int iLevel[2];                                  // 0x20
    int iLast_Level[2];                             // 0x28
    int iCharge[2];                                 // 0x30
};    // 0x38 bytes
typedef _BIS_CHARGE BISHOP_CHARGE;
struct BOX__3D_STRUCT {
    pxVec4f boxpoint[8];                            // 0x0
};    // 0x80 bytes
typedef BOX__3D_STRUCT Box_3D;
struct tagCOMBO_RATING {
    int display_f;                                  // 0x0
    int counter;                                    // 0x4
    int rating;                                     // 0x8
    int x;                                          // 0xC
};    // 0x10 bytes
typedef tagCOMBO_RATING COMBO_RATING;
typedef struct {
    int text_size;                                  // 0x0
    int butt_size;                                  // 0x4
    char data[1];                                   // 0x8
} PRACHEADDEF;    // 0xC bytes
typedef struct {
    int count;                                      // 0x0
    char names[1];                                  // 0x4
} PRACTEXTDEF;    // 0x8 bytes
typedef struct {
    int count;                                      // 0x0
    int buttons[1];                                 // 0x4
} PRACBUTTDEF;    // 0x8 bytes
struct tagPRACTICE_INFO {
    short fullSupers;                               // 0x0
    short action;                                   // 0x2
    short block;                                    // 0x4
    short display;                                  // 0x6
};    // 0x8 bytes
typedef tagPRACTICE_INFO PRACTICE_INFO;
struct _KEY_DISPLAY {
    pxVec4i vecBase_Pos;                            // 0x0
    pxVec4i vecSpace_Pos;                           // 0x10
    int iMax_Displayed;                             // 0x20
    int iDisplayed_Time;                            // 0x24
    int iIndex_Start;                               // 0x28
    int iIndex_End;                                 // 0x2C
    int iDisplayed_Count;                           // 0x30
    int iPrev_Pad;                                  // 0x34
    int iKey_List[50];                              // 0x38
};    // 0x100 bytes
typedef _KEY_DISPLAY KEY_DISPLAY;
struct _deflector {
    int index;                                      // 0x0
    float dist;                                     // 0x4
};    // 0x8 bytes
typedef _deflector tDeflector;
struct my_Cloth_Hair {
    int iOn;                                        // 0x0
    float fGravity;                                 // 0x4
    float fElasticity;                              // 0x8
    float fPlasticity;                              // 0xC
    float fFriction;                                // 0x10
    float fBody_Distance;                           // 0x14
    float fWind;                                    // 0x18
    float fWindAngle;                               // 0x1C
    float fMomentum;                                // 0x20
};    // 0x24 bytes
typedef my_Cloth_Hair CLOTH_HAIR;
struct FONT2DVERTEX {
    pxVec4f p;                                      // 0x0
    int color[4];                                   // 0x10
    float tu;                                       // 0x20
    float tv;                                       // 0x24
    int clipped_f;                                  // 0x28
};    // 0x30 bytes
struct FONT3DVERTEX {
    pxVec4f p;                                      // 0x0
    pxVec4f n;                                      // 0x10
    float tu;                                       // 0x20
    float tv;                                       // 0x24
};    // 0x30 bytes
struct STR_INFO {
    pxVec4f pos;                                    // 0x0
    pxVec4f trans;                                  // 0x10
    pxVec4f rot;                                    // 0x20
    unsigned char r;                                // 0x30
    unsigned char g;                                // 0x31
    unsigned char b;                                // 0x32
    unsigned char a;                                // 0x33
    char *p;                                        // 0x34
    int flags;                                      // 0x38
    float xscale;                                   // 0x3C
    float yscale;                                   // 0x40
};    // 0x50 bytes
struct TEXT_BUF {
    int strNum;                                     // 0x0
    int currStrPos;                                 // 0x4
    STR_INFO strInfo[127];                          // 0x10
    char strBuf[16129];                             // 0x27C0
};    // 0x66D0 bytes
class C3DFont {
    int m_iFontWidth;                               // 0x0
    int m_iFontHeight;                              // 0x4
    int m_iFontAcross;                              // 0x8
    int m_iFontFlags;                               // 0xC
    int m_iMaxFonts;                                // 0x10
    int m_iFontTextureId;                           // 0x14
    int m_iFileType;                                // 0x18
    int m_iTexWidth;                                // 0x1C
    int m_iTexHeight;                               // 0x20
    int m_iSpaceWidth;                              // 0x24
    int m_iSpaceHeight;                             // 0x28
    float m_fTextScale;                             // 0x2C
    float m_fFontXScale;                            // 0x30
    float m_fFontYScale;                            // 0x34
    int m_iTexNum;                                  // 0x38
    float m_fTexCoords[255][4];                     // 0x3C
    int m_iSavedStateBlock;                         // 0x102C
    int m_iDrawTextStateBlock;                      // 0x1030
    int m_iFontWidths[255];                         // 0x1034
    TEXT_BUF m_textBuf;                             // 0x1430
public:
    void Draw2DText(float sx, float sy, int iColor, char *strText, float xscale, float yscale, int iFlags);
    void DrawTextScaled(float x, float y, float z, float fXScale, float fYScale, int iColor, char *strText, int iFlags);
    void InitializeFontScale();
    int GetFontWidth(char c);
    C3DFont();
    void Initialize(int iFontTextureId, char *iFontPtr, int iFileType, int iFontWidth, int iFontHeight, int iFontAcross, int iMaxFonts, int iFlags);
    ~C3DFont();
    float GetFontScaleX();
    float GetFontScaleY();
    void SetFontScaleX(float newXScale);
    void SetFontScaleY(float newYScale);
    void RenderTextInBuf();
    int GetStrNum();
    void ResetTextBuf();
private:
    void CreateFont(char *file_buffer);
    int SetFontWidths(char *file_buffer);
    void DrawPrimitive(FONT2DVERTEX *pPrim, int iStart, int iTotal, int iRender_f);
    int AddStr2TextBuf(STR_INFO *strInfo_p);
    void RenderStr(STR_INFO *strInfo_p);
    void Render2DFont(STR_INFO *strInfo_p);
    void Render3DFont(STR_INFO *strInfo_p);
    int BuildFontPrim(STR_INFO *strInfo_p);
};    // 0x7B00 bytes
typedef struct {
    int type;                                       // 0x0
    int vram;                                       // 0x4
} LOAD_FONT_DEF;    // 0x8 bytes
typedef _SPECIAL_OBJ_TYPE SPECIAL_OBJ_TYPE;
typedef _SplineControllerResult SplineControllerResult;
struct _SplineBits {
    unsigned int bitBackward;                       // 0x0
    unsigned int bitDebounce;                       // 0x4
    unsigned int bitLoop;                           // 0x8
    unsigned int bitEndHide;                        // 0xC
};    // 0x10 bytes
typedef _SplineBits SplineBits;
struct _SplineController {
    int iSplineTraID;                               // 0x0
    int iSplineRotID;                               // 0x4
    int iGameChunkID;                               // 0x8
    SplineBits iFlags;                              // 0xC
    int iCurrentTime;                               // 0x1C
    int iTotalTime;                                 // 0x20
};    // 0x24 bytes
typedef _SplineController SplineController;
typedef _GameEventTrigger GameEventTrigger;
struct _GameEventBitFlgs {
    unsigned int bitActive : 1;                     // 0x0
    unsigned int bitFinished : 1;                   // 0x0
    unsigned int bitPaused : 1;                     // 0x0
    unsigned int bitReActivate : 1;                 // 0x0
    unsigned int : 29;                              // 0x4
};    // 0x8 bytes
typedef _GameEventBitFlgs GameEventBitFlgs;
struct _GameEventGameChunk {
    _GameEventGameChunk *pNext;                     // 0x0
    bool bChunkActive;                              // 0x4
    PMEVar_EventTriggerFlags iTriggerFlags;         // 0x8
    PMEVar_EventObjectFlags iObjectFlags;           // 0xC
    PMEVar_EventSplineFlags iSplineFlags;           // 0x10
    PMEVar_EventEffects iEffects;                   // 0x14
    int iActiveTimer;                               // 0x18
    int iStore[4];                                  // 0x1C
    float fStore[4];                                // 0x2C
    pxVec4f vecInitialPosition;                     // 0x40
    pxVec4f vecInitialRotation;                     // 0x50
    _GAME_CHUNK_CONTAINER *pGameChunk;              // 0x60
    _GAME_CHUNK_CONTAINER *pGameChunkParent;        // 0x64
};    // 0x70 bytes
typedef _GameEventGameChunk GameEventGameChunk;
struct _GameEvent {
    int iEventID;                                   // 0x0
    int iSystemEventID;                             // 0x4
    int iActiveTimer;                               // 0x8
    int iInActiveTimer;                             // 0xC
    int iTriggerGameChunkID;                        // 0x10
    int iTriggererGameChunkID;                      // 0x14
    int iData[32];                                  // 0x18
    GameEventGameChunk *pGameChunks;                // 0x98
    GameEventTrigger eTriggerMethod;                // 0x9C
    _GameEvent *pNext;                              // 0xA0
    GameEventBitFlgs flags;                         // 0xA4
};    // 0xAC bytes
typedef _GameEvent GameEvent;
struct DustParticleInfo {
    int iVarFlag;                                   // 0x0
    ARENA_PARTICLE_EFFECT eArenaParticleEffect;     // 0x4
    float fLowEndVelocity;                          // 0x8
    float fHighEndVelocity;                         // 0xC
};    // 0x10 bytes
class DustSystem {
public:
    struct DustBox {
        pxVec4f m_Bounds[8];                            // 0x0
        pxVec4f centerPos;                              // 0x80
        pxVec4f rotation;                               // 0x90
        float fRadius;                                  // 0xA0
        float fVolume;                                  // 0xA4
        int iSubObject;                                 // 0xA8
        PMEVar_SurfaceDust iSurfDust;                   // 0xAC
    };    // 0xB0 bytes
    struct BoxList {
        DustBox box;                        // 0x0
        BoxList *pNext;                     // 0xB0
    };    // 0xC0 bytes
private:
public:
    int m_iMemoryAllocated;                         // 0x0
    int m_iReleaseFrameDelay[2][10];                // 0x4
private:
    BoxList **m_pBoxList;               // 0x54
public:
    DustSystem();
    ~DustSystem();
    bool InitDustSystem(VarList_SurfaceDust *pSurfaceDustList, int iSurfCount, VarList_Visible *pVisibilityList, int iVisCount);
    void TriggerDust(int iSubArena, float *vecPosition, float fRadius, float fCurrentVelocity);
    void Reset(bool);
private:
    int BitLocation(int bits);
    void InsertByVolume(BoxList **pList, BoxList *pInsert);
    float ComputeVolume(pxVec4f *boundingBox);
    PMEVar_SurfaceDust FindDustType(int subArena, float *position, float radius);
};    // 0x58 bytes
typedef struct {
    short type;                                     // 0x0
    short obj;                                      // 0x2
    SOUND_ENUM sound;                               // 0x4
    unsigned short area;                            // 0x8
    unsigned short init_pitch;                      // 0xA
    unsigned short pitch_range;                     // 0xC
    unsigned short init_volume;                     // 0xE
    unsigned short volume_range;                    // 0x10
    unsigned short init_count;                      // 0x12
    unsigned short repeat;                          // 0x14
    unsigned short repeat_range;                    // 0x16
    unsigned int min_dist;                          // 0x18
    unsigned int max_dist;                          // 0x1C
    unsigned short pitch;                           // 0x20
    unsigned short volume;                          // 0x22
    short count;                                    // 0x24
    unsigned int voice1;                            // 0x28
    unsigned int voice2;                            // 0x2C
} SFX_CNTL_DEF;    // 0x30 bytes
typedef struct {
    char type;                                      // 0x0
} LOAD_CAMERA_DEF;    // 0x1 bytes
typedef struct {
    char type;                                      // 0x0
    int model;                                      // 0x4
    MASTER_ENUM model_type;                         // 0x8
    int mem;                                        // 0xC
    unsigned int vram;                              // 0x10
} LOAD_OBJ_TEX_DEF;    // 0x14 bytes
typedef struct {
    MASTER_ENUM model;                              // 0x0
    int mem;                                        // 0x4
    int object;                                     // 0x8
    unsigned int vram;                              // 0xC
    int group;                                      // 0x10
} LOAD_OBJ_MODEL_DEF;    // 0x14 bytes
typedef struct {
    MASTER_ENUM type;                               // 0x0
    int mem;                                        // 0x4
    unsigned int vram;                              // 0x8
    int player;                                     // 0xC
} LOAD_OBJ_EFFECTS_DEF;    // 0x10 bytes
typedef struct {
    char type;                                      // 0x0
    int mem;                                        // 0x4
    unsigned int vram;                              // 0x8
    int *texnum;                                    // 0xC
} LOAD_FRONT_SPRITE_DEF;    // 0x10 bytes
typedef struct {
    int type;                                       // 0x0
    int size;                                       // 0x4
    int resetable;                                  // 0x8
} VRAM_INIT_DEF;    // 0xC bytes
typedef struct {
} GLOBAL_STRUCT;    // 0x1 bytes
struct HitFX {
    int m_nHitParticleLifeTime;                     // 0x0
    int m_pnHitParticleOffset[3];                   // 0x4
    float m_fHitParticleDirectionAngle;             // 0x10
    int m_nHitLimb;                                 // 0x14
    int m_nHitParticleID;                           // 0x18
    int m_nHitLifeTime;                             // 0x1C
    int m_nHitExtraArgument;                        // 0x20
    int m_nHitAnimID;                               // 0x24
    int m_nHitSpriteHeight;                         // 0x28
};    // 0x2C bytes
struct HitFXMember {
    MEMBER_HEADER header;                           // 0x0
    HitFX hitFX;                                    // 0x14
};    // 0x40 bytes
struct HitFXArrayHead {
    ARRAY_HEADER header;                            // 0x0
    HitFX hitFX;                                    // 0x24
};    // 0x50 bytes
struct sCtrlConfig {
    int iCtrlCfgSel[2];                             // 0x0
    int iKeySettingSel[2];                          // 0x8
    int iCurrCfgSet[2];                             // 0x10
    int iBkpCfgSet[2];                              // 0x18
    int iVibration[2];                              // 0x20
    int iBkpVibration[2];                           // 0x28
    int iDefCfgSet;                                 // 0x30
    int dDefVibration;                              // 0x34
    int iCustomCfg[2];                              // 0x38
    int bKeyConfig_f;                               // 0x40
    int bKeySetting[2];                             // 0x44
    int iKeyUsed[2][9];                             // 0x4C
    int iKeyDef[2][8];                              // 0x94
    int bVibEnable_f[2];                            // 0xD4
    int bCfgEnble_f[2];                             // 0xDC
};    // 0xE4 bytes
struct sAudioSetting {
    int iMaxSel;                                    // 0x0
    int iMaxVol;                                    // 0x4
    SOUND_MODE iMaxSoundType;                       // 0x8
    int iCurrSetting;                               // 0xC
    int iSoundVol[4];                               // 0x10
    int iBackupVol[4];                              // 0x20
    SOUND_MODE iSoundType;                          // 0x30
    int iDefVol;                                    // 0x34
    int iDefSoundType;                              // 0x38
};    // 0x3C bytes
struct Helpbar_Pos_Info {
    int start_x;                                    // 0x0
    int width;                                      // 0x4
};    // 0x8 bytes
typedef struct {
    char **ppMoveLst;                               // 0x0
    int iMaxMoves;                                  // 0x4
    int iMaxPages;                                  // 0x8
} StMoveLstInfo;    // 0xC bytes
class CTimer {
    static int m_bSet;
    static int m_Ticks;
public:
    static void Init_Timer();
    static float Get_Ellapsed_Milliseconds();
    static void Start();
    static void Stop();
    static void Reset();
    static int Get_Counter();
    static int Is_Set();
    static int Event_Tick();
} __attribute__((packed));    // 0x1 bytes
class BeamFX {
    bool useDirection;                              // 0x0
    short fadeSpeed;                                // 0x4
    short sizeLimit;                                // 0x6
    int texture;                                    // 0x8
    unsigned int flags;                             // 0xC
    unsigned int distance;                          // 0x10
    float scaleSpeed;                               // 0x14
    float scale;                                    // 0x18
    float size;                                     // 0x1C
    pxVec4i color1;                                 // 0x20
    pxVec4i color2;                                 // 0x30
    pxVec4i offset;                                 // 0x40
    pxVec4f direction;                              // 0x50
    short hit_particle;                             // 0x60
    unsigned char hit_beamtime;                     // 0x62
    unsigned char hit_fade_f;                       // 0x63
public:
    void setColor1(unsigned char alpha, unsigned char red, unsigned char green, unsigned char blue);
    void setColor2(unsigned char alpha, unsigned char red, unsigned char green, unsigned char blue);
    void setOffset(short xOffset, short yOffset, short zOffset);
    void setFadeFlags(short fadespeed, short beamflags);
    void setScaleAndSizeSizeLim(short beamscale, short sizelimit, short beamsize);
    bool Beam_HitOccurred(G_Object_Type *pObject);
    void setBeamDirection(short x, short y, short z);
    void setHitParticle(int particle, int lifetime, int fade_f);
    void KillCharacterBeams(G_Object_Type *pObject);
    bool startBeam(G_Object_Type *pObject, unsigned char subObject, unsigned char aimedSubObject, short lifeTime, int texture);
    void reset();
    int CheckParticleToBeamCollision(G_Object_Type *pObject, float *particle_pos, float particle_range);
};    // 0x70 bytes
struct particleflag_s {
    char pszName[64];                               // 0x0
    unsigned int nValue;                            // 0x40
    bool bSwitch;                                   // 0x44
};    // 0x48 bytes
typedef particleflag_s particleflag_t;
typedef struct {
    unsigned char id;                               // 0x0
    unsigned char type;                             // 0x1
} PANEL_TEXTURE_DEF;    // 0x2 bytes
typedef struct {
    u_long tag;                                     // 0x0
    u_char r0;                                      // 0x8
    u_char g0;                                      // 0x9
    u_char b0;                                      // 0xA
    u_char code;                                    // 0xB
    short x0;                                       // 0xC
    short y0;                                       // 0xE
    short x1;                                       // 0x10
    short y1;                                       // 0x12
    short x2;                                       // 0x14
    short y2;                                       // 0x16
    short x3;                                       // 0x18
    short y3;                                       // 0x1A
} POLY_F4;    // 0x20 bytes
struct valuepair_s {
    char pszKey[16];                                // 0x0
    bool bUseInt;                                   // 0x10
    int iValue;                                     // 0x14
    float fValue;                                   // 0x18
};    // 0x1C bytes
typedef valuepair_s valuepair_t;
struct tBlockSoundInfo {
    unsigned short sound;                           // 0x0
    unsigned char pitch;                            // 0x2
};    // 0x4 bytes
typedef struct {
    unsigned char y[256];                           // 0x0
    unsigned char cb[64];                           // 0x100
    unsigned char cr[64];                           // 0x140
} sceIpuRAW8;    // 0x180 bytes
typedef struct {
    short y[256];                                   // 0x0
    short cb[64];                                   // 0x200
    short cr[64];                                   // 0x280
} sceIpuRAW16;    // 0x300 bytes
typedef struct {
    unsigned int pix[256];                          // 0x0
} sceIpuRGB32;    // 0x400 bytes
typedef struct {
    unsigned short pix[256];                        // 0x0
} sceIpuRGB16;    // 0x200 bytes
typedef struct {
    unsigned int pix[32];                           // 0x0
} sceIpuINDX4;    // 0x80 bytes
typedef struct {
    unsigned int d4madr;                            // 0x0
    unsigned int d4tadr;                            // 0x4
    unsigned int d4qwc;                             // 0x8
    unsigned int d4chcr;                            // 0xC
    unsigned int d3madr;                            // 0x10
    unsigned int d3qwc;                             // 0x14
    unsigned int d3chcr;                            // 0x18
    unsigned int ipubp;                             // 0x1C
    unsigned int ipuctrl;                           // 0x20
} sceIpuDmaEnv;    // 0x24 bytes
typedef struct {
    int fd;                                         // 0x0
    int readsize;                                   // 0x4
    int datasize;                                   // 0x8
    unsigned int width;                             // 0xC
    unsigned int height;                            // 0x10
    unsigned int nframes;                           // 0x14
    unsigned int frame_cnt;                         // 0x18
    unsigned int mbx;                               // 0x1C
    unsigned int mby;                               // 0x20
    unsigned int origin_x;                          // 0x24
    unsigned int origin_y;                          // 0x28
    unsigned int texbp;                             // 0x2C
    unsigned int texbw;                             // 0x30
    int tw;                                         // 0x34
    int th;                                         // 0x38
    unsigned int iTex;                              // 0x3C
    sceIpuDmaEnv env;                               // 0x40
    unsigned int freebuflen;                        // 0x64
    int freebufnum;                                 // 0x68
    unsigned int *path3tag;                         // 0x6C
    unsigned int *bsTags;                           // 0x70
    sceIpuRGB32 *cscBuff;                           // 0x74
    unsigned char *bsData;                          // 0x78
    bool bActive;                                   // 0x7C
    bool bPaused;    // our name                    // 0x80
    unsigned int spr_x;                             // 0x84
    unsigned int spr_y;                             // 0x88
    unsigned int spr_w;                             // 0x8C
    unsigned int spr_h;                             // 0x90
} IDEC_MOVIE;    // 0x94 bytes
typedef struct {
    anim_info_struct *anim_sets_p;                  // 0x0
    button_node_tag *node_p;                        // 0x4
} TWEAK_INFO_DEF;    // 0x8 bytes
typedef int ptrdiff_t;
typedef unsigned int wint_t;
typedef long daddr_t;
typedef char *caddr_t;
typedef unsigned short ino_t;
typedef short dev_t;
typedef long off_t;
typedef unsigned short uid_t;
typedef unsigned short gid_t;
typedef int pid_t;
typedef long key_t;
typedef long ssize_t;
typedef unsigned int mode_t;
typedef unsigned short nlink_t;
typedef long fd_mask;
struct _types_fd_set {
    long fds_bits[1];                               // 0x0
};    // 0x8 bytes
typedef struct {
    struct {
        int global_enum;
        int global_index;
        int type;
        int sub_type;
        int number_of_type;
        char **animation_order_ascii_p[3];
        int animation_num_channels[3];
        char **animation_weapon_ascii_p;
        int animation_num_weapons;
        int *animation_swap_left_right_p[3];
        struct {
            int final_part;
            int unknown_4;    // our name
            int *parts;
            int num_parts;
        } elements[7];
        int default_postion_anim;
    } current;// 0x0
    int number;                                     // 0xB4
    int number_of_type[7];                          // 0xB8
    int total_size;                                 // 0xD4
    int total_size_type_low[7];                     // 0xD8
    int total_size_type_high[7];                    // 0xF4
    int total_size_type[7];                         // 0x110
    int start_texture_range;                        // 0x12C
    int model_texture_info_count;                   // 0x130
} ModelLoad_t;    // 0x134 bytes
typedef struct {
    unsigned short number;                          // 0x0
    unsigned short type;                            // 0x2
} MODEL_HANDLE;    // 0x4 bytes
class DeformableMeshMapping {
    float m_InitialPos[1024][3];                    // 0x0
    int m_ExternalIndices[1024];                    // 0x3000
    float *m_pDest[1024];                           // 0x4000
    int m_VertexCount;                              // 0x5000
    pxMatrix44 *m_LocalToWorldRef;                  // 0x5004
public:
    void Reset();
    ~DeformableMeshMapping();
    int AddVertex(float, float, float, float *);
    int AddVertex(float, float, float, float *, int);
    void SetLocalToWorldRef(float (*)[4][4]);
    pxMatrix44 *GetLocalToWorldRef();
    float *GetInitialPos(int);
    int GetExternalIndex(int);
    void SetExternalIndex(int, int);
    int GetVertexCount();
    float *GetVertexTarget(int);
};    // 0x5008 bytes
typedef struct {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
    float nz;                                       // 0xC
    float s;                                        // 0x10
    float t;                                        // 0x14
    float nx;                                       // 0x18
    float ny;                                       // 0x1C
} ps2Packed_type;    // 0x20 bytes
typedef struct {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
    float w;                                        // 0xC
    float s;                                        // 0x10
    float t;                                        // 0x14
    float w2;                                       // 0x18
    float w3;                                       // 0x1C
    float nx;                                       // 0x20
    float ny;                                       // 0x24
    float nz;                                       // 0x28
    float w4;                                       // 0x2C
} ps2Skin_type;    // 0x30 bytes
typedef struct {
    float x;                                        // 0x0
    float y;                                        // 0x4
    float z;                                        // 0x8
    float w;                                        // 0xC
} ps2LightVolume_type;    // 0x10 bytes
struct MODEL_HIERARCHY_STRUCT {
    MODEL_HIERARCHY_STRUCT *parent_p;               // 0x0
    pxMatrix44 world_rotation;                      // 0x10
    pxVec4f world_translation;                      // 0x50
    pxMatrix44 local_rotation;                      // 0x60
    pxVec4f local_translation;                      // 0xA0
    pxVec4f shadow_world_translation;               // 0xB0
    pxVec4f bone;                                   // 0xC0
    pxVec4f abs_bone;                               // 0xD0
    pxVec4f original_bone;                          // 0xE0
    pxVec4f original_abs_bone;                      // 0xF0
    pxVec4f original_rotation;                      // 0x100
    pxMatrix44 local2screen;                        // 0x110
    pxMatrix44 local2shadowscreen;                  // 0x150
    pxMatrix44 local_light;                         // 0x190
    char transformed_f;                             // 0x1D0
    char flipped_f;                                 // 0x1D1
    int clip_type;                                  // 0x1D4
};    // 0x1E0 bytes
typedef MODEL_HIERARCHY_STRUCT MODEL_HIERARCHY_TYPE;
struct MODEL_TWEEN_STRUCT {
    int cur_xr;                                     // 0x0
    int cur_yr;                                     // 0x4
    int cur_zr;                                     // 0x8
    int cur_dxr;                                    // 0xC
    int cur_dyr;                                    // 0x10
    int cur_dzr;                                    // 0x14
    int cur_xt;                                     // 0x18
    int cur_yt;                                     // 0x1C
    int cur_zt;                                     // 0x20
    int cur_dxt;                                    // 0x24
    int cur_dyt;                                    // 0x28
    int cur_dzt;                                    // 0x2C
};    // 0x30 bytes
typedef MODEL_TWEEN_STRUCT MODEL_TWEEN_TYPE;
struct BOUNDS_STRUCT {
    float min_x;                                    // 0x0
    float min_y;                                    // 0x4
    float min_z;                                    // 0x8
    float max_x;                                    // 0xC
    float max_y;                                    // 0x10
    float max_z;                                    // 0x14
    pxVec4f screen_mins;                            // 0x20
    pxVec4f screen_maxs;                            // 0x30
    float largest;                                  // 0x40
    float vecs[8][4] __attribute__((aligned(16)));  // 0x50
};    // 0xD0 bytes
typedef BOUNDS_STRUCT BOUNDS_TYPE;
struct OMNI_LIGHT_STRUCT {
    pxVec4f pos;                                    // 0x0
    pxVec4f rgb;                                    // 0x10
    float falloff_start;                            // 0x20
    float falloff_end;                              // 0x24
    int shadeTexHandle;                             // 0x28
    int always_f;                                   // 0x2C
};    // 0x30 bytes
typedef OMNI_LIGHT_STRUCT OMNI_LIGHT_TYPE;
struct DIRECTIONAL_LIGHT_STRUCT {
    pxVec4f direction;                              // 0x0
    pxVec4f rgb;                                    // 0x10
    int shadeTexHandle;                             // 0x20
    int always_f;                                   // 0x24
};    // 0x30 bytes
typedef DIRECTIONAL_LIGHT_STRUCT DIRECTIONAL_LIGHT_TYPE;
struct SPOTLIGHT_STRUCT {
    pxVec4f direction;                              // 0x0
    pxVec4f pos;                                    // 0x10
    pxVec4f rgb;                                    // 0x20
    float falloff_start;                            // 0x30
    float falloff_end;                              // 0x34
    float hotSpotAngle;                             // 0x38
    float hotSpotFalloffAngle;                      // 0x3C
    float cosHalfHotSpotAngle;                      // 0x40
    float cosHalfHotSpotFalloffAngle;               // 0x44
    int shadeTexHandle;                             // 0x48
    int always_f;                                   // 0x4C
};    // 0x50 bytes
typedef SPOTLIGHT_STRUCT SPOTLIGHT_TYPE;
class ARENA_LIGHT_DEFS {
public:
    int numOmnis;                                   // 0x0
    int numSpots;                                   // 0x4
    int numDirectionals;                            // 0x8
    int globalLightIndex;                           // 0xC
    int globalLightType;                            // 0x10
    OMNI_LIGHT_STRUCT omniLights[120];              // 0x20
    SPOTLIGHT_STRUCT spotLights[40];                // 0x16A0
    DIRECTIONAL_LIGHT_STRUCT directionalLights[8];  // 0x2320
    ARENA_LIGHT_DEFS();
    ~ARENA_LIGHT_DEFS();
};    // 0x24A0 bytes
struct MODEL_TEXTURES_STRUCT {
    int texture;                                    // 0x0
    unsigned long tex0;                             // 0x8
    unsigned long miptbl;                           // 0x10
};    // 0x18 bytes
typedef MODEL_TEXTURES_STRUCT MODEL_TEXTURES_TYPE;
struct MODEL_SECTION_STRUCT {
    BOUNDS_TYPE bounds;                             // 0x0
    int section;                                    // 0xD0
    int sorted_section;                             // 0xD4
    unsigned int bone1;                             // 0xD8
    unsigned int bone2;                             // 0xDC
    unsigned int bone3;                             // 0xE0
    unsigned int bone4;                             // 0xE4
    int render_type;                                // 0xE8
    int render_type2;                               // 0xEC
    int versions;    // our name: a bit for each set of parts that the section belongs to, compared with model2_f    // 0xF0
    float scr_z;                                    // 0xF4
    int vertex_count;                               // 0xF8
    int poly_count;                                 // 0xFC
    int vertex_count2;                              // 0x100
    int textures_VRAMsize;                          // 0x104
    int palette_VRAMsize;                           // 0x108
    int mipmap_VRAMsize;                            // 0x10C
    int num_textures;                               // 0x110
    float uscroll;                                  // 0x114
    float vscroll;                                  // 0x118
    float vscroll_total;                            // 0x11C
    int uscroll_total;                              // 0x120
    float tex_animate_speed;                        // 0x124
    float tex_animate_total;                        // 0x128
    char *upload_code_palette[60];                  // 0x12C
    char *upload_code_main_texture[60];             // 0x21C
    char *upload_code_mip_texture;                  // 0x30C
    char *upload_code_flush_texture;                // 0x310
    MODEL_TEXTURES_TYPE *texture_info_p;            // 0x314
    int *shadeTexHandles;                           // 0x318
    int fog;                                        // 0x31C
    int clip_type;                                  // 0x320
    struct {
        int visibility_areas : 9;
        int blocker : 1;
        int unblockable : 1;
        int shadow_caster_out : 1;
        int shadow_caster_in : 1;
        int instance : 1;
        int has_texalpha : 1;
        int has_trans : 1;
        int has_vertexalpha : 1;
        int mip_blur : 1;
        int NoMip : 1;
        int additive : 1;
        int subtractive : 1;
        int clip : 1;
        int inclined_to_camera : 1;
        int tiledS : 1;
        int tiledT : 1;
        int celshade : 1;
        int outline : 1;
        int uspecular : 1;
        int vspecular : 1;
        int fastDynamicLighting : 1;
        int accurateDynamicLighting : 1;
        int skybox : 1;
    } flags;// 0x324
    int unknown_328;    // our name                 // 0x328
    unsigned int *data;                             // 0x32C
    char *import_chunk_p;                           // 0x330
    unsigned char model_color[4];                   // 0x334
    MODEL_STRUCT *model_p;    // our name           // 0x338
    int unknown_33C[5];    // our name              // 0x33C
};    // 0x350 bytes
typedef MODEL_SECTION_STRUCT MODEL_SECTION_TYPE;
typedef struct {
    pxVec4f pos;                                    // 0x0
    pxVec4f vel;                                    // 0x10
    pxVec4f curr_pos;                               // 0x20
    ps2Skin_type *dest_p;                           // 0x30
    int processed;                                  // 0x34
    int priority;                                   // 0x38
    float nz;                                       // 0x3C
    float parent_dist;                              // 0x40
    float sibling_dist;                             // 0x44
    short parent;                                   // 0x48
    short clone;                                    // 0x4A
    short sibling;                                  // 0x4C
    short bone;                                     // 0x4E
    short number;                                   // 0x50
    char fill[14];                                  // 0x52
} cloak_vert_type;    // 0x60 bytes
struct MODEL_STRUCT {
    MODEL_HIERARCHY_TYPE *hier_p;                   // 0x0
    MODEL_TWEEN_TYPE *pmd_sub_top;                  // 0x4
    MODEL_SECTION_TYPE *top_sections_p;             // 0x8
    int nhier;                                      // 0xC
    int nsections;                                  // 0x10
    int menum;                                      // 0x14
    int ninstances;                                 // 0x18
    int unknown_1C[4];    // our name               // 0x1C
    MODEL_HIERARCHY_TYPE base_hierarchy;            // 0x30
    int animation_usage_p[3][150];                  // 0x210
    int animation_usage_flipped_p[3][150];          // 0x918
    int *links_p;    // our name                    // 0x1020
    int first_animation_index;                      // 0x1024
    int flipped_f;                                  // 0x1028
    int light_f;                                    // 0x102C
    int locked;                                     // 0x1030
    int tween_f;                                    // 0x1034
    int model2_f;                                   // 0x1038
    int last_Global_Half_Frame;                     // 0x103C
    float last_x;                                   // 0x1040
    float last_y;                                   // 0x1044
    float last_z;                                   // 0x1048
    float x;                                        // 0x104C
    float z;                                        // 0x1050
    float ox;                                       // 0x1054
    float oz;                                       // 0x1058
    int *hair_bones_p;    // our name               // 0x105C
    int num_hair_bones;    // our name              // 0x1060
    cloak_vert_type *cloak_verts;                   // 0x1064
    cloak_vert_type *hair_verts;                    // 0x1068
    int cloak_vert_num;                             // 0x106C
    int hair_vert_num;                              // 0x1070
    int foreign_anim_f;    // our name: as in OBJECT_ANIMATION_INFO_STRUCT    // 0x1074
    OBJECT_ANIMATION_INFO_STRUCT animation_info;    // 0x1078
    unsigned int *shadow_data;                      // 0x10B8
    char *grid_p;    // our name: the packet of a flat grid    // 0x10BC
    int unknown_10C0[2];    // our name             // 0x10C0
    short num_skins;    // our name                 // 0x10C8
    short unknown_10CA;    // our name              // 0x10CA
    int unknown_10CC[9];    // our name             // 0x10CC
    MODEL_STRUCT();
};    // 0x10F0 bytes
typedef MODEL_STRUCT MODEL_TYPE;
struct anim_struct {
    int type;                                       // 0x0
    int number_of_frames;                           // 0x4
    unsigned long *todp;                            // 0x8
    short *animation_p;                             // 0xC
};    // 0x10 bytes
struct _gBackground_Sections {
    MODEL_SECTION_TYPE *non_alpha_sorted_by_texture[2825];// 0x0
    MODEL_SECTION_TYPE *alpha[2825];                // 0x2C24
    int num_non_alpha;                              // 0x5848
    int num_alpha;                                  // 0x584C
};    // 0x5850 bytes
struct _gStream {
    int section_use_first;                          // 0x0
    int section_use_last;                           // 0x4
    int visibility_areas;                           // 0x8
    int VRAMaddr_start;                             // 0xC
    int VRAMaddr_end;                               // 0x10
};    // 0x14 bytes
struct STRUCT_RENDER_OBJECT {
    STRUCT_RENDER_OBJECT *next;                     // 0x0
    void *model_data;                               // 0x4
    void *instance_data;                            // 0x8
    void *game_data;                                // 0xC
    int type;                                       // 0x10
    int unknown_14;    // our name                  // 0x14
};    // 0x18 bytes
typedef STRUCT_RENDER_OBJECT RENDER_OBJECT;
struct _CloakLoad {
    cloak_vert_type *cloak_verts;                   // 0x0
    int cloak_vert_num;                             // 0x4
};    // 0x8 bytes
class pjjVec4f {
    static int count;
public:
    float inst[4];                                  // 0x0
private:
    static void happy();
public:
    pjjVec4f(pxVec4f *vec);
    float &operator[](int i);
    friend void lst();                              // not recorded: it calls the private happy()
};    // 0x10 bytes
typedef struct {
    SOUND_MODE audio_mode;                          // 0x0
    int master_volume;                              // 0x4
    int stream_volume;                              // 0x8
    int effect_volume;                              // 0xC
} GENERAL_INFO_DEF;    // 0x10 bytes
typedef struct {
    unsigned short flags;                           // 0x0
    MEDIA_TYPE media;                               // 0x4
    unsigned int start_sector;                      // 0x8
    unsigned int sector_length;                     // 0xC
    char filename[32];                              // 0x10
} STREAM_INFO_DEF;    // 0x30 bytes
typedef struct {
    unsigned short flags;                           // 0x0
    unsigned short end_check_delay;                 // 0x2
    unsigned short start_delay;                     // 0x4
    unsigned short pitch;                           // 0x6
    short left_volume;                              // 0x8
    short right_volume;                             // 0xA
    unsigned int address;                           // 0xC
    unsigned int adsr;                              // 0x10
} VOICE_INFO_DEF;    // 0x14 bytes
typedef struct {
    GENERAL_INFO_DEF general;                       // 0x0
    STREAM_INFO_DEF stream;                         // 0x10
    VOICE_INFO_DEF voices[48];                      // 0x40
} SOUND_INFO_DEF;    // 0x400 bytes
typedef struct {
    tGS_PMODE pmode;                                // 0x0
    tGS_SMODE2 smode2;                              // 0x8
    tGS_DISPFB2 dispfb;                             // 0x10
    tGS_DISPLAY2 display;                           // 0x18
    tGS_BGCOLOR bgcolor;                            // 0x20
    tGS_DISPFB1 dispfb1;                            // 0x28
    tGS_DISPLAY1 display1;                          // 0x30
    tGS_DISPLAY1 pad;                               // 0x38
} DispEnvTwoCircuits;    // 0x40 bytes
typedef struct {
    DispEnvTwoCircuits disp;                        // 0x0
    DispEnvTwoCircuits disp1;                       // 0x40
    sceGifTag giftagDrawSmall;                      // 0x80
    sceGsDrawEnv1 draw0;                            // 0x90
    sceGsDrawEnv2 draw0_2;                          // 0x110
    sceGsClear clearSmall;                          // 0x190
    sceGifTag giftagDrawSmall1;                     // 0x1F0
    sceGsDrawEnv1 draw1;                            // 0x200
    sceGsDrawEnv2 draw1_2;                          // 0x280
    sceGsClear clearSmall1;                         // 0x300
    short dispX;                                    // 0x360
    short dispY;                                    // 0x362
    short dispW;                                    // 0x364
    short dispH;                                    // 0x366
    short dispPSM;                                  // 0x368
    short dispFBP;                                  // 0x36A
    short dispFBP1;                                 // 0x36C
    short zPSM;                                     // 0x36E
    short zFBP;                                     // 0x370
} __attribute__((aligned(16))) dispDoubleBuff;    // 0x380 bytes
typedef struct {
    sceGifTag giftag0;                              // 0x0
    unsigned long testa;                            // 0x10
    long testaaddr;                                 // 0x18
    sceGsTex1 tex1;                                 // 0x20
    long tex1addr;                                  // 0x28
    sceGsTex0 tex0;                                 // 0x30
    long tex0addr;                                  // 0x38
    unsigned long prim;                             // 0x40
    long primaddr;                                  // 0x48
    unsigned long uv0;                              // 0x50
    long uv0addr;                                   // 0x58
    unsigned long rgbaq0;                           // 0x60
    long rgbaq0addr;                                // 0x68
    unsigned long xyz0;                             // 0x70
    long xyz0addr;                                  // 0x78
    unsigned long uv1;                              // 0x80
    long uv1addr;                                   // 0x88
    unsigned long xyz1;                             // 0x90
    long xyz1addr;                                  // 0x98
    unsigned long testb;                            // 0xA0
    long testbaddr;                                 // 0xA8
    long pad[10];                                   // 0xB0
} gsDrawDecalSprite;    // 0x100 bytes
typedef struct {
    float World2CameraView[4][4];                   // 0x0
    float CameraView2ScreenSkybox[4][4];            // 0x40
    float CameraView2Screen[4][4];                  // 0x80
    float World2Screen[4][4];                       // 0xC0
    float World2Clip[4][4];                         // 0x100
    float World2ObjectClip[4][4];                   // 0x140
    float World2TotalClip[4][4];                    // 0x180
    float World2TotalClipCh[4][4];                  // 0x1C0
    float World2ShadowClip[4][4];                   // 0x200
    float CameraView2Clip[4][4];                    // 0x240
    float CameraView2ClipSkybox[4][4];              // 0x280
    float CameraView2ObjectClip[4][4];              // 0x2C0
    float CameraView2TotalClip[4][4];               // 0x300
    float CameraView2TotalClipCh[4][4];             // 0x340
    float CameraView2ShadowClip[4][4];              // 0x380
    float unknown_3C0[4][4];    // our name         // 0x3C0
    float World2TotalClip2[4][4];    // our name    // 0x400
    pxVec4f vup;                                    // 0x440
    pxVec4f vfwd;                                   // 0x450
    pxVec4f vright;                                 // 0x460
} Camera_Mats_t;    // 0x470 bytes
class CBeamDraw {
    gifpacket_t m_Packet;                           // 0x0
public:
    void Constructor();
    void Initialize();
    void DrawAllBeams();
private:
    void RenderBeam(beamdesc_t *pBeam);
    void RenderLightningBeam(beamdesc_t *pBeam);
};    // 0xC bytes
class CStateManager {
public:
    union SMGifTag {
        sceGifTag strct;
        unsigned long l[2];
        u_long128 l128;
    };    // 0x10 bytes
private:
    static sceGifPacket m_packetGS;
    static SMGifTag m_giftag;
public:
    static void SetState(unsigned int nReg, unsigned long nData);
} __attribute__((packed));    // 0x1 bytes
class CParticleSystem {
public:
    int m_nNumActive;                               // 0x0
    int m_nNumDrawn;                                // 0x4
    int m_nNumGens;                                 // 0x8
    int m_nStartTex;                                // 0xC
    int m_nEndTex;                                  // 0x10
    int m_nNumTex;                                  // 0x14
protected:
    int m_nPacketFrame;                             // 0x18
    gifpacket_t m_Packet;                           // 0x1C
    PARTICLE_DEF_t *m_pPartRefs[1024];              // 0x28
    CParticleGenerator m_SpotGen;                   // 0x1030
    QWdata_t *m_pPacketBuffers[2];                  // 0x1150
    sceVif0Packet *m_VIFPackets[2];                 // 0x1158
public:
    ~CParticleSystem();
    CParticleSystem();
    void Constructor();
    void Initialize(int flag);
    void UpdateActiveParticles();
    void UpdateParticle(particledesc_t *pParticle, float fRealLerp);
    void AddNewParticles();
    void Render();
    void AddOrphanParticles(PARTICLECOMMAND_t *pCommand, float *vecOrg, float *vecDir);
    bool MakePacketBlock(gifpacket_t *pPackets);
protected:
    void ModifySparkGeometry(particledesc_t *pParticle);
};    // 0x1160 bytes
struct meshvertex_s {
    unsigned short nUV;                             // 0x0
    unsigned short nColor;                          // 0x2
    unsigned short nNorm;                           // 0x4
    unsigned short nFlags;                          // 0x6
    char cKey_Count;                                // 0x8
    float fVertex[3];                               // 0xC
};    // 0x18 bytes
typedef meshvertex_s meshvertex_t;
struct meshinstance_s {
};    // 0x1 bytes
typedef meshinstance_s meshinstance_t;
struct smallvertex_s {
    float fVertex[3];                               // 0x0
};    // 0xC bytes
typedef smallvertex_s smallvertex_t;
struct mesheader_s {
    ANIM_DEF_t *pAnimInfo;                          // 0x0
    int nUsed;                                      // 0x4
    short nModelID;                                 // 0x8
    short nNumFrames;                               // 0xA
    short nNumAnims;                                // 0xC
    short nNumKeys;                                 // 0xE
    int nNumVerts;                                  // 0x10
    int nNumStrips;                                 // 0x14
    unsigned int nFlags;                            // 0x18
    float m_pfMaxs[3];                              // 0x1C
    float m_pfMins[3];                              // 0x28
    meshvertex_t *pVerts;                           // 0x34
    meshanimkey_t *pKeys;                           // 0x38
    char *pStripData;                               // 0x3C
    void *Model_p;                                  // 0x40
    int *pVertexKeys;                               // 0x44
};    // 0x48 bytes
typedef mesheader_s meshheader_t;
class CMeshManager {
protected:
    gifpacket_t m_Packet;                           // 0x0
    petepacket_t m_PetePacket;                      // 0xC
    int m_nNumMeshes;                               // 0x18
    meshheader_t **m_pMeshes;                       // 0x1C
public:
    void Constructor();
    void Initialize();
    void ClearAllMeshes();
    void RenderAllMeshes();
    void RenderAllMeshes(RENDER_OBJECT *pObjectList, int nNum, int nPass);
    bool ProcessMesh(meshheader_t **pDest, char *pBuf);
    bool New_ProcessMesh(meshheader_t **pDest, char *pBuf);
    void *AssociateInstance(tgt_Object_Type *pObject, int nObjectNum, void *model_data_p);
    int AddMesh(meshheader_t *pInfo);
    meshheader_t *LoadMesh(char *);
protected:
    bool CompileMesh(tgt_Object_Type *, mesheader_s *, meshinstance_s *);
    bool RenderMesh(tgt_Object_Type *object_p, meshheader_t *pMeshData, meshinstance_t *pInstance);
    void CreateCullBox(meshheader_t *pMesh, pxVec4f *destBox);
};    // 0x20 bytes
struct SPRITE_DEF_s {
    MEMBER_HEADER header;                           // 0x0
    tgt_Object_Type sprite;                         // 0x14
};    // 0x194 bytes
typedef SPRITE_DEF_s SPRITE_DEF_t;
struct SPRITE_ARRAY_DEF_s {
    ARRAY_HEADER header;                            // 0x0
    SPRITE_DEF_t *sprites;                          // 0x24
};    // 0x28 bytes
typedef SPRITE_ARRAY_DEF_s SPRITE_ARRAY_DEF_t;
struct SPRITEINFO_DEF_s {
    MEMBER_HEADER header;                           // 0x0
    spriteinfo_t spriteinfo;                        // 0x14
};    // 0x60 bytes
typedef SPRITEINFO_DEF_s SPRITEINFO_DEF_t;
struct SPRITEINFO_ARRAY_DEF_s {
    ARRAY_HEADER header;                            // 0x0
    SPRITEINFO_DEF_t *spriteinfos;                  // 0x24
};    // 0x28 bytes
typedef SPRITEINFO_ARRAY_DEF_s SPRITEINFO_ARRAY_DEF_t;
class CSprite {
    gifpacket_t m_Packet;                           // 0x0
    spriteinfo_s m_pSprites[64];                    // 0xC
    int m_nNumVis;                                  // 0x130C
    RENDER_OBJECT *m_pSortedObjs[256];              // 0x1310
    int m_nNumSprites;                              // 0x1710
public:
    void Constructor();
    void Render(tgt_Object_Type *);
    void RenderAll25DSprites(RENDER_OBJECT *pObjectList, int nNum, int nPass);
    void RenderAll2DSprites(RENDER_OBJECT *pObjectList, int nNum, int nPass, eSPRITE_FLAG iFlag);
    void RenderAllBackgrndSprites(RENDER_OBJECT *pObjectList, int nNum, int nPass, eSPRITE_FLAG flags);
    void Make25DPacket(tgt_Object_Type *object_p, spriteinfo_t *pSpriteData, void *pInstance);
    void Make2DPacket(tgt_Object_Type *object_p, spriteinfo_t *pSpriteData, void *pInstance);
    void StartDraw();
    int AddSprite(spriteinfo_t *pSprite);
    SPRITE_DEF_t *AddSprite(G_OBJECT_STRUCT *);
    void *ProcessSprite(char *pBuf);
    void *AssociateInstance(int nObjectNum, void *model_data_p);
    void RemoveSprite(spriteinfo_t *pSprite);
    void Initialize();
private:
    void Render2D(tgt_Object_Type *object_p, spriteinfo_t *pSpriteData, void *pInstance);
    void Render25D(tgt_Object_Type *object_p, spriteinfo_t *pSpriteData, void *pInstance);
};    // 0x1714 bytes
struct PNG_CHUNK_TOP_FIRST_s {
    unsigned char pszID[8];                         // 0x0
    unsigned int nChunkLength;                      // 0x8
    unsigned char pszChunkType[4];                  // 0xC
};    // 0x10 bytes
typedef PNG_CHUNK_TOP_FIRST_s PNG_CHUNK_TOP_FIRST_t;
struct PNG_CHUNK_TOP_s {
    unsigned int nChunkLength;                      // 0x0
    unsigned char pszChunkType[4];                  // 0x4
} __attribute__((packed));    // 0x8 bytes
typedef PNG_CHUNK_TOP_s PNG_CHUNK_TOP_t;
struct PNG_CHUNK_IHDR_s {
    unsigned int nWidth;                            // 0x0
    unsigned int nHeight;                           // 0x4
    unsigned char nBitDepth;                        // 0x8
    unsigned char nColorType;                       // 0x9
    unsigned char nCompressionMethod;               // 0xA
    unsigned char nFilterMethod;                    // 0xB
    unsigned char nInterlaceMethod;                 // 0xC
} __attribute__((packed));    // 0xD bytes
typedef PNG_CHUNK_IHDR_s PNG_CHUNK_IHDR_t;
struct PNG_CHUNK_PLTE_s {
};    // 0x1 bytes
typedef PNG_CHUNK_PLTE_s PNG_CHUNK_PLTE_t;
struct PS2N_s {
    char szID[16];                                  // 0x0
    unsigned int nWidth;                            // 0x10
    unsigned int nHeight;                           // 0x14
    unsigned int nDepth;                            // 0x18
    unsigned int nFormat;                           // 0x1C
    unsigned int nPalFormat;                        // 0x20
    unsigned int nImageLength;                      // 0x24
    unsigned int nPaletteLength;                    // 0x28
    unsigned int nDataLength;                       // 0x2C
    unsigned int nFlags;                            // 0x30
    unsigned int nImgOFS;                           // 0x34
    unsigned int nPalOFS;                           // 0x38
    unsigned int nDatOFS;                           // 0x3C
    unsigned int nFileSize;                         // 0x40
    unsigned int nMipMapOFS;                        // 0x44
    char padBytes[56];                              // 0x48
};    // 0x80 bytes
typedef PS2N_s PS2N_t;
struct s_time {
    int on;                                         // 0x0
    float AddNewParticles;                          // 0x4
    float UpdateActiveParticles;                    // 0x8
    float tgtDraw_All_Particles;                    // 0xC
    float tgtUpdate_All_Beams;                      // 0x10
    float tgtDraw_All_Beams;                        // 0x14
    float ps2CreateModelPackets;                    // 0x18
    float load_textures;                            // 0x1C
    float load_background_textures;                 // 0x20
    float load_character_textures;                  // 0x24
};    // 0x28 bytes
typedef struct {
    float m00;                                      // 0x0
    float m01;                                      // 0x4
    float m02;                                      // 0x8
    float m03;                                      // 0xC
    float m10;                                      // 0x10
    float m11;                                      // 0x14
    float m12;                                      // 0x18
    float m13;                                      // 0x1C
    float m20;                                      // 0x20
    float m21;                                      // 0x24
    float m22;                                      // 0x28
    float m23;                                      // 0x2C
    float m30;                                      // 0x30
    float m31;                                      // 0x34
    float m32;                                      // 0x38
    float m33;                                      // 0x3C
} matrix_type;    // 0x40 bytes
class CycleTimer {
    int m_type;                                     // 0x0
    static const int m_TimerCyclesControl[3];
    int m_counter0start;                            // 0x4
    int m_counter1start;                            // 0x8
public:
    void Start();
    void End();
};    // 0xC bytes
typedef struct {
    QWdata_t GIFtag;                                // 0x0
    QWdata_t data[4];                               // 0x10
    unsigned int size;                              // 0x50
} GIFTagData;    // 0x60 bytes
struct ShadeTexInfo {
    float Score;                                    // 0x0
    int Handle;                                     // 0x4
};    // 0x8 bytes
struct tag_load_info {
    int u_offset;                                   // 0x0
    int v_offset;                                   // 0x4
    int clut_offset_u;                              // 0x8
    int clut_offset;                                // 0xC
    int highest_u;                                  // 0x10
    int highest_v;                                  // 0x14
    int highest_clut;                               // 0x18
    char *load_address;                             // 0x1C
};    // 0x20 bytes
typedef struct {
    int group;    // our name                       // 0x0
    int hier_start;                                 // 0x4
    int hier_ind;                                   // 0x8
    int hier_end;                                   // 0xC
    int section_start;                              // 0x10
    int section_ind;                                // 0x14
    int section_end;                                // 0x18
    int pmd_start;                                  // 0x1C
    int pmd_ind;                                    // 0x20
    int pmd_end;                                    // 0x24
    int texture_start;                              // 0x28
    int texture_ind;                                // 0x2C
    int texture_end;                                // 0x30
} MODEL_LOAD_DEF;    // 0x34 bytes
typedef struct {
    int offset;                                     // 0x0
    int size;                                       // 0x4
} WIZZDEF;    // 0x8 bytes
typedef void (*CdlCB)();
typedef struct {
    u_char trycount;                                // 0x0
    u_char spindlctrl;                              // 0x1
    u_char datapattern;                             // 0x2
    u_char pad;                                     // 0x3
} sceCdRMode;    // 0x4 bytes
typedef struct {
    u_char minute;                                  // 0x0
    u_char second;                                  // 0x1
    u_char sector;                                  // 0x2
    u_char track;                                   // 0x3
} sceCdlLOCCD;    // 0x4 bytes
typedef struct {
    u_int lsn;                                      // 0x0
    u_int size;                                     // 0x4
    char name[16];                                  // 0x8
    unsigned char date[8];                          // 0x18
    u_int flag;                                     // 0x20
} sceCdlFILE;    // 0x24 bytes
typedef struct {
    u_char stat;                                    // 0x0
    u_char second;                                  // 0x1
    u_char minute;                                  // 0x2
    u_char hour;                                    // 0x3
    u_char pad;                                     // 0x4
    u_char day;                                     // 0x5
    u_char month;                                   // 0x6
    u_char year;                                    // 0x7
} sceCdCLOCK;    // 0x8 bytes
typedef struct {
    u_int bufmax;                                   // 0x0
    u_int bankmax;                                  // 0x4
    u_int iop_bufaddr;                              // 0x8
} sceCdStmInit;    // 0xC bytes
typedef void *va_list;
typedef struct {
    unsigned int data;                              // 0x0
    unsigned int addr;                              // 0x4
    unsigned int size;                              // 0x8
    unsigned int mode;                              // 0xC
} sceSifDmaData;    // 0x10 bytes
typedef int (*sceSdTransIntrHandler)();
typedef int (*sceSdSpu2IntrHandler)();
typedef struct {
    unsigned short func;                            // 0x0
    unsigned short entry;                           // 0x2
    unsigned int value;                             // 0x4
} sceSdBatch;    // 0x8 bytes
typedef struct {
    int core;                                       // 0x0
    int mode;                                       // 0x4
    short depth_L;                                  // 0x8
    short depth_R;                                  // 0xA
    int delay;                                      // 0xC
    int feedback;                                   // 0x10
} sceSdEffectAttr;    // 0x14 bytes
typedef int (*sceSdrUserCommandFunction)();
typedef struct {
    char id[4];                                     // 0x0
    int size;                                       // 0x4
    int type;                                       // 0x8
    int rate;                                       // 0xC
    int ch;                                         // 0x10
    int interSize;                                  // 0x14
    int loopStart;                                  // 0x18
    int loopEnd;                                    // 0x1C
} SpuStreamHeader;    // 0x20 bytes
typedef struct {
    char id[4];                                     // 0x0
    int size;                                       // 0x4
} SpuStreamBody;    // 0x8 bytes
typedef struct {
    int state;                                      // 0x0
    SpuStreamHeader sshd;                           // 0x4
    SpuStreamBody ssbd;                             // 0x24
    int hdrCount;                                   // 0x2C
    u_char *data;                                   // 0x30
    int put;                                        // 0x34
    int count;                                      // 0x38
    int size;                                       // 0x3C
    int totalBytes;                                 // 0x40
    int iopBuff;                                    // 0x44
    int iopBuffSize;                                // 0x48
    int iopLastPos;                                 // 0x4C
    int iopPausePos;                                // 0x50
    int totalBytesSent;                             // 0x54
    int iopZero;                                    // 0x58
} AudioDec;    // 0x5C bytes
typedef struct {
    sceMpegCbType type;                             // 0x0
    char *errMessage;                               // 0x4
} sceMpegCbDataError;    // 0x8 bytes
typedef struct {
    sceMpegCbType type;                             // 0x0
    long pts;                                       // 0x8
    long dts;                                       // 0x10
} sceMpegCbDataTimeStamp;    // 0x18 bytes
typedef struct {
    sceMpegCbType type;                             // 0x0
    u_char *header;                                 // 0x4
    u_char *data;                                   // 0x8
    u_int len;                                      // 0xC
    long pts;                                       // 0x10
    long dts;                                       // 0x18
} sceMpegCbDataStr;    // 0x20 bytes
typedef union {
    sceMpegCbType type;
    sceMpegCbDataError error;
    sceMpegCbDataTimeStamp ts;
    sceMpegCbDataStr str;
} sceMpegCbData;    // 0x20 bytes
typedef struct {
    int width;                                      // 0x0
    int height;                                     // 0x4
    int frameCount;                                 // 0x8
    long pts;                                       // 0x10
    long dts;                                       // 0x18
    u_long flags;                                   // 0x20
    long pts2nd;                                    // 0x28
    long dts2nd;                                    // 0x30
    u_long flags2nd;                                // 0x38
    void *sys;                                      // 0x40
} sceMpeg;    // 0x48 bytes
typedef int (*sceMpegCallback)(sceMpeg *, sceMpegCbData *, void *);
typedef struct {
    long pts;                                       // 0x0
    long dts;                                       // 0x8
    int pos;                                        // 0x10
    int len;                                        // 0x14
} TimeStamp;    // 0x18 bytes
typedef struct {
    u_long128 *data;                                // 0x0
    u_long128 *tag;                                 // 0x4
    int n;                                          // 0x8
    int dmaStart;                                   // 0xC
    int dmaN;                                       // 0x10
    int readBytes;                                  // 0x14
    int buffSize;                                   // 0x18
    sceIpuDmaEnv env;                               // 0x1C
    int sema;                                       // 0x40
    int isActive;                                   // 0x44
    long totalBytes;                                // 0x48
    TimeStamp *ts;                                  // 0x50
    int n_ts;                                       // 0x54
    int count_ts;                                   // 0x58
    int wt_ts;                                      // 0x5C
} ViBuf;    // 0x60 bytes
typedef struct {
    sceMpeg mpeg;                                   // 0x0
    ViBuf vibuf;                                    // 0x48
    u_int state;                                    // 0xA8
    int sema;                                       // 0xAC
    int hid_endimage;                               // 0xB0
    int hid_vblank;                                 // 0xB4
} VideoDec;    // 0xB8 bytes
typedef struct {
    unsigned char *v;                               // 0x0
} VoData;    // 0x4 bytes
typedef struct {
    int status;                                     // 0x0
    int dummy[15];                                  // 0x4
    unsigned int v[2][29248];                       // 0x40
} VoTag;    // 0x39240 bytes
typedef struct {
    VoData *data;                                   // 0x0
    VoTag *tag;                                     // 0x4
    volatile int write;                             // 0x8
    volatile int count;                             // 0xC
    int size;                                       // 0x10
} VoBuf;    // 0x14 bytes
typedef struct {
    int x;                                          // 0x0
    int y;                                          // 0x4
    int w;                                          // 0x8
    int h;                                          // 0xC
} Rect;    // 0x10 bytes
typedef struct {
    u_char *data;                                   // 0x0
    int put;                                        // 0x4
    int count;                                      // 0x8
    int size;                                       // 0xC
} ReadBuf;    // 0x10 bytes
typedef struct {
    int isOnCD;                                     // 0x0
    int size;                                       // 0x4
    sceCdlFILE fp;                                  // 0x8
    u_char *iopBuf;                                 // 0x2C
    int fd;                                         // 0x30
} StrFile;    // 0x34 bytes
typedef union {
    u_long128 q;
    unsigned long l[2];
    unsigned int i[4];
    unsigned short s[8];
    unsigned char c[16];
} QWORD;    // 0x10 bytes
typedef int _iconVu0IVECTOR[4];
typedef float _iconVu0FVECTOR[4];
typedef struct {
    unsigned char Head[4];                          // 0x0
    unsigned short Reserv1;                         // 0x4
    unsigned short OffsLF;                          // 0x6
    unsigned int Reserv2;                           // 0x8
    unsigned int TransRate;                         // 0xC
    int BgColor[4][4];                              // 0x10
    float LightDir[3][4];                           // 0x50
    float LightColor[3][4];                         // 0x80
    _iconVu0FVECTOR Ambient;                        // 0xB0
    unsigned char TitleName[68];                    // 0xC0
    unsigned char FnameView[64];                    // 0x104
    unsigned char FnameCopy[64];                    // 0x144
    unsigned char FnameDel[64];                     // 0x184
    unsigned char Reserve3[512];                    // 0x1C4
} sceMcIconSys;    // 0x3C4 bytes
typedef struct {
    unsigned char Resv2;                            // 0x0
    unsigned char Sec;                              // 0x1
    unsigned char Min;                              // 0x2
    unsigned char Hour;                             // 0x3
    unsigned char Day;                              // 0x4
    unsigned char Month;                            // 0x5
    unsigned short Year;                            // 0x6
} sceMcStDateTime;    // 0x8 bytes
typedef struct {
    sceMcStDateTime _Create;                        // 0x0
    sceMcStDateTime _Modify;                        // 0x8
    unsigned int FileSizeByte;                      // 0x10
    unsigned short AttrFile;                        // 0x14
    unsigned short Reserve1;                        // 0x16
    unsigned int Reserve2;                          // 0x18
    unsigned int PdaAplNo;                          // 0x1C
    unsigned char EntryName[32];                    // 0x20
} sceMcTblGetDir;    // 0x40 bytes
typedef void funcDataRoutine(char *pInfo, void *pPassthru);
typedef enumMCForceFlags eMCForce;
struct structMC_Message {
    int opcode;                                     // 0x0
    int process;                                    // 0x4
    int port;                                       // 0x8
    int card;                                       // 0xC
    unsigned char format_f;                         // 0x10
    unsigned char overwrite_f;                      // 0x11
    funcDataRoutine *pDataRtn;                      // 0x14
    void *pPassalong;                               // 0x18
};    // 0x1C bytes
typedef structMC_Message sMCMessage;
struct structDirEntry {
    char name[20];                                  // 0x0
    long attr;                                      // 0x18
    long size;                                      // 0x20
    structDirEntry *next;                           // 0x28
    long head;                                      // 0x30
    char system[4];                                 // 0x38
};    // 0x40 bytes
typedef structDirEntry sDirEntry;
typedef enumMCINI eMCIni;
typedef enumMCPORT eMCPort;
typedef enumMCSYNC eMCSync;
typedef enumProcessTask eProcTask;
typedef struct {
    char magic[2];                                  // 0x0
    char pad[2];                                    // 0x2
    unsigned short sjisName[32];                    // 0x4
} MEMFILEHDR;    // 0x44 bytes
typedef struct {
    unsigned int checksum;                          // 0x0
    char info[1792];                                // 0x4
} MEMSAVEDATA;    // 0x704 bytes
typedef struct {
    MEMFILEHDR header;                              // 0x0
    MEMSAVEDATA data;                               // 0x44
} MEMFILEFORMAT;    // 0x748 bytes
typedef struct {
    unsigned char empty;                            // 0x0
    unsigned char id;                               // 0x1
    unsigned char buttonsH;                         // 0x2
    unsigned char buttonsL;                         // 0x3
    unsigned char RanalogueLR;                      // 0x4
    unsigned char RanalogueUD;                      // 0x5
    unsigned char LanalogueLR;                      // 0x6
    unsigned char LanalogueUD;                      // 0x7
    unsigned char pressure_left;                    // 0x8
    unsigned char pressure_right;                   // 0x9
    unsigned char pressure_up;                      // 0xA
    unsigned char pressure_down;                    // 0xB
    unsigned char pressure_triangle;                // 0xC
    unsigned char pressure_circle;                  // 0xD
    unsigned char pressure_cross;                   // 0xE
    unsigned char pressure_square;                  // 0xF
    unsigned char pressure_l1;                      // 0x10
    unsigned char pressure_r1;                      // 0x11
    unsigned char pressure_l2;                      // 0x12
    unsigned char pressure_r2;                      // 0x13
    unsigned char pad[12];                          // 0x14
} PADDEF;    // 0x20 bytes
typedef struct {
    unsigned long long buffer[16];                  // 0x0
    PADDEF input;                                   // 0x100
    unsigned char port;                             // 0x120
    unsigned char slot;                             // 0x121
    unsigned char state;                            // 0x122
} PS2PADINFO;    // 0x130 bytes
typedef struct {
    unsigned int psize : 8;                         // 0x0
    unsigned int dsize : 24;                        // 0x1
    unsigned int daddr;                             // 0x4
    unsigned int fcode;                             // 0x8
    unsigned int opt;                               // 0xC
} sceSifCmdHdr;    // 0x10 bytes
typedef void (*sceSifCmdHandler)();
typedef struct {
    sceSifCmdHandler func;                          // 0x0
    void *data;                                     // 0x4
} sceSifCmdData;    // 0x8 bytes
typedef struct {
    sceSifCmdHdr chdr;                              // 0x0
    void *newaddr;                                  // 0x10
} sceSifCmdCSData;    // 0x14 bytes
typedef struct {
    sceSifCmdHdr chdr;                              // 0x0
    int rno;                                        // 0x10
    unsigned int value;                             // 0x14
} sceSifCmdSRData;    // 0x18 bytes
typedef struct {
    sceSifCmdHdr chdr;                              // 0x0
    int size;                                       // 0x10
    int flag;                                       // 0x14
    char arg[80];                                   // 0x18
} sceSifCmdResetData;    // 0x68 bytes
struct _PROFHDR {
    unsigned int interval;                          // 0x0
    unsigned int startpc;                           // 0x4
    unsigned int endpc;                             // 0x8
    unsigned int mask;                              // 0xC
    unsigned int flags;                             // 0x10
    unsigned int buffptr;                           // 0x14
    unsigned int bufflen;                           // 0x18
    unsigned int ptr;                               // 0x1C
};    // 0x20 bytes
typedef _PROFHDR PROFHDR;
struct _PROFSAMPLE {
    unsigned int pc;                                // 0x0
};    // 0x4 bytes
typedef _PROFSAMPLE PROFSAMPLE;
typedef struct {
    unsigned short effect_volume;                   // 0x0
    unsigned short stream_volume;                   // 0x2
    char pad[60];                                   // 0x4
} AUDIO_DEF;    // 0x40 bytes
typedef struct {
    unsigned short effect_volume;                   // 0x0
    unsigned short stream_volume;                   // 0x2
} IOP_INFO;    // 0x4 bytes
typedef struct {
    char ID[4];                                     // 0x0
    int version;                                    // 0x4
    char reserved1[4];                              // 0x8
    int dataSize;                                   // 0xC
    int sampleFreq;                                 // 0x10
    char reserved2[12];                             // 0x14
    char name[16];                                  // 0x20
} VAG_HEADER;    // 0x30 bytes
typedef struct {
    unsigned int soundAddr;                         // 0x0
    unsigned short pitch;                           // 0x4
} SOUND_INFO;    // 0x8 bytes
typedef struct {
    volatile int state;                             // 0x0
    int size;                                       // 0x4
    void *ee_buffer;                                // 0x8
    void *iop_buffer;                               // 0xC
    int spu_mem;                                    // 0x10
    void *spu_buffer;                               // 0x14
} SPU_TRANS_DEF;    // 0x18 bytes
typedef void (*FXPROCDEF)();
typedef struct {
    char type;                                      // 0x0
    char mem;                                       // 0x1
} LOAD_PARTICLE_DEF;    // 0x2 bytes
struct _CameraAnim {
    bool bTarget;                                   // 0x0
    MEVector *pvEye;                                // 0x4
    MEVector *pvRot;                                // 0x8
    MEVector *pvTar;                                // 0xC
};    // 0x10 bytes
typedef _CameraAnim CameraAnim;
struct _CameraAnimContainer {
    int iCameraCount;                               // 0x0
    int iCameraFrames;                              // 0x4
    bool bPlaying;                                  // 0x8
    int iCurrentCameraID;                           // 0xC
    int iCurrentCameraFrame;                        // 0x10
    CameraAnim *pCameraAnim;                        // 0x14
};    // 0x18 bytes
typedef _CameraAnimContainer CameraAnimContainer;
class FeCamFile : public MEFile {
public:
    char *m_pBase;                                  // 0xB4
    FeCamFile();
    virtual ~FeCamFile();
    virtual void ReleaseFile();
};    // 0xB8 bytes
struct _SubObjInitInfo {
    int iAnimFlags;                                 // 0x0
    float xStart;                                   // 0x4
    float yStart;                                   // 0x8
    float zStart;                                   // 0xC
    float xEnd;                                     // 0x10
    float yEnd;                                     // 0x14
    float zEnd;                                     // 0x18
    float xRot;                                     // 0x1C
    float yRot;                                     // 0x20
    float zRot;                                     // 0x24
    float xStep;                                    // 0x28
    float yStep;                                    // 0x2C
    float zStep;                                    // 0x30
    float xScale;                                   // 0x34
    float yScale;                                   // 0x38
    float zScale;                                   // 0x3C
    int totalFrame;                                 // 0x40
    int xMove_StartFrame;                           // 0x44
    int xMove_EndFrame;                             // 0x48
    int yMove_StartFrame;                           // 0x4C
    int yMove_EndFrame;                             // 0x50
    int zMove_StartFrame;                           // 0x54
    int zMove_EndFrame;                             // 0x58
    int xRot_StartFrame;                            // 0x5C
    int xRot_EndFrame;                              // 0x60
    int yRot_StartFrame;                            // 0x64
    int yRot_EndFrame;                              // 0x68
    int zRot_StartFrame;                            // 0x6C
    int zRot_EndFrame;                              // 0x70
    int xScale_StartFrame;                          // 0x74
    int xScale_EndFrame;                            // 0x78
    int yScale_StartFrame;                          // 0x7C
    int yScale_EndFrame;                            // 0x80
    int zScale_StartFrame;                          // 0x84
    int zScale_EndFrame;                            // 0x88
    int spline_StartFrame;                          // 0x8C
    int spline_EndFrame;                            // 0x90
    int hide_Frame;                                 // 0x94
};    // 0x98 bytes
typedef struct {
    bool iDrawMsg_f;                                // 0x0
    int iMsgType;                                   // 0x4
    int iConfirm;                                   // 0x8
    char *p_strMsg;                                 // 0xC
} MC_MSG_INFO;    // 0x10 bytes
struct _FE_MESH_INFO {
    int iMeshModelId;                               // 0x0
    int iMeshTexId;                                 // 0x4
    MASTER_ENUM eModel;                             // 0x8
    GS_Object_Type *pGsObj;                         // 0xC
    bool bAnim;                                     // 0x10
    unsigned int iFlags;                            // 0x14
    int iType;                                      // 0x18
    int offset_x;                                   // 0x1C
    int offset_y;                                   // 0x20
    int offset_z;                                   // 0x24
};    // 0x28 bytes
typedef _FE_MESH_INFO FE_MESH_INFO;
struct _FE_MENU_MESHES {
    int iTotalMeshes;                               // 0x0
    char eMeshId[32];                               // 0x4
};    // 0x24 bytes
typedef _FE_MENU_MESHES FE_MENU_MESHES;
struct S_Option_Menu_Pos {
    int item_x;                                     // 0x0
    int item_y;                                     // 0x4
    int item_w;                                     // 0x8
    int item_h;                                     // 0xC
    int option_x;                                   // 0x10
    int option_y;                                   // 0x14
    int option_w;                                   // 0x18
    int option_h;                                   // 0x1C
};    // 0x20 bytes
struct _ScreenTransInfo {
    bool bScreenTransition;                         // 0x0
    bool bSubObjSlideIn;                            // 0x4
};    // 0x8 bytes
struct _SubObjCtrlInfo {
    int iSubObjId;                                  // 0x0
    int iAnimFlag;                                  // 0x4
    bool bHidden;                                   // 0x8
};    // 0xC bytes
struct _SubObjCtrlInMenu {
    bool bHide;                                     // 0x0
    bool bAnim;                                     // 0x4
    _SubObjCtrlInfo *pObjCtrl;                      // 0x8
    void (*pInInitFunc)();                          // 0xC
    void (*pOutInitFunc)();                         // 0x10
};    // 0x14 bytes
struct _SubObjAnimInfo {
    unsigned int animFlags;                         // 0x0
    int iSubObjId;                                  // 0x4
    int iSplineId;                                  // 0x8
    float xStart;                                   // 0xC
    float yStart;                                   // 0x10
    float zStart;                                   // 0x14
    float xEnd;                                     // 0x18
    float yEnd;                                     // 0x1C
    float zEnd;                                     // 0x20
    float xRot;                                     // 0x24
    float yRot;                                     // 0x28
    float zRot;                                     // 0x2C
    float xStep;                                    // 0x30
    float yStep;                                    // 0x34
    float zStep;                                    // 0x38
    float xScale;                                   // 0x3C
    float yScale;                                   // 0x40
    float zScale;                                   // 0x44
    GS_Object_Type *pSubObj;                        // 0x48
    int iCurrFrame;                                 // 0x4C
    int iTotalFrame;                                // 0x50
    int xMove_StartFrame;                           // 0x54
    int xMove_EndFrame;                             // 0x58
    int yMove_StartFrame;                           // 0x5C
    int yMove_EndFrame;                             // 0x60
    int zMove_StartFrame;                           // 0x64
    int zMove_EndFrame;                             // 0x68
    int xRot_StartFrame;                            // 0x6C
    int xRot_EndFrame;                              // 0x70
    int yRot_StartFrame;                            // 0x74
    int yRot_EndFrame;                              // 0x78
    int zRot_StartFrame;                            // 0x7C
    int zRot_EndFrame;                              // 0x80
    int xScale_StartFrame;                          // 0x84
    int xScale_EndFrame;                            // 0x88
    int yScale_StartFrame;                          // 0x8C
    int yScale_EndFrame;                            // 0x90
    int zScale_StartFrame;                          // 0x94
    int zScale_EndFrame;                            // 0x98
    int spline_StartFrame;                          // 0x9C
    int spline_EndFrame;                            // 0xA0
    int hide_Frame;                                 // 0xA4
};    // 0xA8 bytes
typedef struct {
    unsigned short strName;                         // 0x0
    unsigned short mode;                            // 0x2
    unsigned short drawBorders;                     // 0x4
    unsigned short scrWidth;                        // 0x6
    unsigned short x;                               // 0x8
    unsigned short y;                               // 0xA
    unsigned short width;                           // 0xC
    unsigned short height;                          // 0xE
    unsigned int endFrame;                          // 0x10
    unsigned int vlcBufSize;                        // 0x14
    unsigned short isWithAudio;                     // 0x18
    unsigned short VolumeAdjust;                    // 0x1A
} StrInfo;    // 0x1C bytes
typedef unsigned int lzo_uint32;
typedef int lzo_int32;
typedef unsigned int lzo_uint;
typedef int lzo_int;
typedef int lzo_bool;
typedef int (*lzo_compress_t)();
typedef int (*lzo_decompress_t)();
typedef int (*lzo_optimize_t)();
typedef int (*lzo_compress_dict_t)();
typedef int (*lzo_decompress_dict_t)();
typedef void (*lzo_progress_callback_t)();
typedef union {
    unsigned char *p;
    lzo_uint u;
} __lzo_pu_u;    // 0x4 bytes
typedef union {
    unsigned char *p;
    lzo_uint32 u32;
} __lzo_pu32_u;    // 0x4 bytes
struct _ST_RAND_OPPONENT {
    int iIndex;                                     // 0x0
    int pOpp_Buffer[10];                            // 0x4
};    // 0x2C bytes
typedef _ST_RAND_OPPONENT ST_RAND_OPPONENT;
typedef struct {
    long vert;                                      // 0x0
} MESHDEF;    // 0x8 bytes
typedef struct {
    int start;                                      // 0x0
    int count;                                      // 0x4
    int sync;                                       // 0x8
} MESHANIMDEF;    // 0xC bytes

// Types that have no name in the records; the names are ours (config/by_hand.csv)
typedef struct {
    int swapbuff;                                   // 0x0
    int DmaActive_f;                                // 0x4
    int started_packet_f;                           // 0x8
} VIF_PACKET_STATUS;    // VifPacketStatus

struct FE_TEXTURE_INFO {
    int name;                                       // 0x0
    int type;                                       // 0x4
    int count;                                      // 0x8
};    // 0xC bytes

struct S_Asset {    // our name
    bool bLocked;    // our name                    // 0x0
    int type;    // our name                        // 0x4
};    // 0x8 bytes

class RandomSelect {    // our name
public:
    int m_state;    // our name                     // 0x0
    int m_value;    // our name                     // 0x4
    int m_count;    // our name                     // 0x8
    int m_delay;    // our name                     // 0xC
    int m_timer;    // our name                     // 0x10
    int m_time;    // our name                      // 0x14
    int (*m_pfnIsLocked)(int);    // our name       // 0x18

    RandomSelect();
    void func_001E50A0(int count, int delay, int (*pfnIsLocked)(int), int state);
    void func_001E50F0();
    bool func_001E5280();
    bool func_001E52D0();
    int func_001E5320();
};    // 0x1C bytes

struct S_OutfitMenu {    // our name
    int count;    // our name                       // 0x0
    int select;    // our name                      // 0x4
    int preset;    // our name                      // 0x8
    int locked[8];    // our name                   // 0xC
};    // 0x2C bytes

struct CALLOUT {    // our name
    int iStart_x;    // our name                    // 0x0
    int iStart_y;    // our name                    // 0x4
    int iEnd_x;    // our name                      // 0x8
    int iSpeed;    // our name                      // 0xC
    int iTime;    // our name                       // 0x10
    int iCount;    // our name                      // 0x14
    char text[56];    // our name                   // 0x18
    pxVec4i colour;    // our name                  // 0x50
    pxVec4i pos;    // our name                     // 0x60
    int iState;    // our name                      // 0x70
};    // 0x80 bytes

struct STORY_LEVEL {    // our name
    int iDifficulty;    // our name                 // 0x0
    int iStage;    // our name                      // 0x4
};    // 0x8 bytes

typedef float VU_VECTOR __attribute__((mode(TI)));    // our name: four floats in one register of 128 bits (src/PS2/Maths/ps2vector.h)

struct TURNING_SUB {    // our name
    short sub_num;    // our name                   // 0x0
    short angle;    // our name                     // 0x2
};    // 0x4 bytes

struct gsDrawDecalQuad {    // our name
    sceGifTag giftag0;    // our name               // 0x0
    unsigned long testa;    // our name             // 0x10
    long testaaddr;    // our name                  // 0x18
    sceGsTex1 tex1;    // our name                  // 0x20
    long tex1addr;    // our name                   // 0x28
    sceGsTex0 tex0;    // our name                  // 0x30
    long tex0addr;    // our name                   // 0x38
    unsigned long prim;    // our name              // 0x40
    long primaddr;    // our name                   // 0x48
    unsigned long uv0;    // our name               // 0x50
    long uv0addr;    // our name                    // 0x58
    unsigned long rgbaq0;    // our name            // 0x60
    long rgbaq0addr;    // our name                 // 0x68
    unsigned long xyz0;    // our name              // 0x70
    long xyz0addr;    // our name                   // 0x78
    unsigned long uv1;    // our name               // 0x80
    long uv1addr;    // our name                    // 0x88
    unsigned long xyz1;    // our name              // 0x90
    long xyz1addr;    // our name                   // 0x98
    unsigned long uv2;    // our name               // 0xA0
    long uv2addr;    // our name                    // 0xA8
    unsigned long xyz2;    // our name              // 0xB0
    long xyz2addr;    // our name                   // 0xB8
    unsigned long uv3;    // our name               // 0xC0
    long uv3addr;    // our name                    // 0xC8
    unsigned long xyz3;    // our name              // 0xD0
    long xyz3addr;    // our name                   // 0xD8
    unsigned long testb;    // our name             // 0xE0
    long testbaddr;    // our name                  // 0xE8
    long pad[10];    // our name                    // 0xF0
};    // 0x140 bytes

#endif
