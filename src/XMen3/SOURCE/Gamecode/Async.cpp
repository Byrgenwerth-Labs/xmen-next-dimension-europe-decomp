// Async.cpp -- the sounds, events, moves and animations of the characters, of the arena and of all together: what is loaded, and what is done with it

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "wad.h"
#include "header_inline.h"


int init_stuff_f = 0;
int loading_flag = 0;

// The files of the arenas, from Manhattan to the bar. The first one has Background_Number 4
unsigned short intro_camera_list[9] = {
    FILE_CAMERAS_MANHATTAN_MA_INT01_CAM,
    FILE_CAMERAS_SAVAGE_SA_INT01_CAM,
    FILE_CAMERAS_XMANSION_XM_INT01_CAM,
    FILE_CAMERAS_DANGER_DA_INT01_CAM,
    FILE_CAMERAS_SPACE_SP_INT01_CAM,
    FILE_CAMERAS_MORLOCK_MO_INT01_CAM,
    FILE_CAMERAS_CITADEL_CI_INT01_CAM,
    FILE_CAMERAS_EGYPT_EG_INT01_CAM,
    FILE_CAMERAS_BAR_BA_INT01_CAM
};
short arena_events_list[9] = {
    FILE_ARENAS_MANHATTAN_EV_MAN_DTA,
    FILE_ARENAS_SAVAGE_EV_SAV_DTA,
    FILE_ARENAS_XMANSION_EV_XMA_DTA,
    FILE_ARENAS_DANGER_EV_DAN_DTA,
    FILE_ARENAS_SPACE_EV_SPA_DTA,
    FILE_ARENAS_MORLOCK_EV_MOR_DTA,
    FILE_ARENAS_CITADEL_EV_CIT_DTA,
    FILE_ARENAS_EGYPT_EV_EGY_DTA,
    FILE_ARENAS_BAR_EV_BAR_DTA
};
short arena_event_ptr_list[9] = {
    FILE_ARENAS_MANHATTAN_EV_MAN_P_DTA,
    FILE_ARENAS_SAVAGE_EV_SAV_P_DTA,
    FILE_ARENAS_XMANSION_EV_XMA_P_DTA,
    FILE_ARENAS_DANGER_EV_DAN_P_DTA,
    FILE_ARENAS_SPACE_EV_SPA_P_DTA,
    FILE_ARENAS_MORLOCK_EV_MOR_P_DTA,
    FILE_ARENAS_CITADEL_EV_CIT_P_DTA,
    FILE_ARENAS_EGYPT_EV_EGY_P_DTA,
    FILE_ARENAS_BAR_EV_BAR_P_DTA
};
short arena_sets_list[9] = {
    FILE_ARENAS_MANHATTAN_MAN_SETS_DTA,
    FILE_ARENAS_SAVAGE_SAV_SETS_DTA,
    FILE_ARENAS_XMANSION_XMA_SETS_DTA,
    FILE_ARENAS_DANGER_DAN_SETS_DTA,
    FILE_ARENAS_SPACE_SPA_SETS_DTA,
    FILE_ARENAS_MORLOCK_MOR_SETS_DTA,
    FILE_ARENAS_CITADEL_CIT_SETS_DTA,
    FILE_ARENAS_EGYPT_EGY_SETS_DTA,
    FILE_ARENAS_BAR_BAR_SETS_DTA
};
short arena_anim_list[9] = {
    FILE_ARENAS_MANHATTAN_MAN_ANIM_RTT,
    FILE_ARENAS_SAVAGE_SAV_ANIM_RTT,
    FILE_ARENAS_XMANSION_XMA_ANIM_RTT,
    FILE_ARENAS_DANGER_DAN_ANIM_RTT,
    FILE_ARENAS_SPACE_SPA_ANIM_RTT,
    FILE_ARENAS_MORLOCK_MOR_ANIM_RTT,
    FILE_ARENAS_CITADEL_CIT_ANIM_RTT,
    FILE_ARENAS_EGYPT_EGY_ANIM_RTT,
    FILE_ARENAS_BAR_BAR_ANIM_RTT
};

// The files of the characters, by character_type: the model with its animations, the data that stays in memory, the data that doesn't, and the
// animation for the front end, which nothing reads here
CHARACDEF charac_data_list[NUM_CHARACTERS] = {
    { FILE_CHARACTERS_CYCLOPS_CYC1_DTA, FILE_CHARACTERS_CYCLOPS_CYC_MERG_DAT,
      FILE_CHARACTERS_CYCLOPS_CYC_MERG_DT2, FILE_FRONT_CHARACTERS_CYC1_DTA },
    { FILE_CHARACTERS_WOLVERINE_WOL1_DTA, FILE_CHARACTERS_WOLVERINE_WOL_MERG_DAT,
      FILE_CHARACTERS_WOLVERINE_WOL_MERG_DT2, FILE_FRONT_CHARACTERS_WOL1_DTA },
    { FILE_CHARACTERS_GAMBIT_GAM1_DTA, FILE_CHARACTERS_GAMBIT_GAM_MERG_DAT,
      FILE_CHARACTERS_GAMBIT_GAM_MERG_DT2, FILE_FRONT_CHARACTERS_GAM1_DTA },
    { FILE_CHARACTERS_STORM_STO1_DTA, FILE_CHARACTERS_STORM_STO_MERG_DAT,
      FILE_CHARACTERS_STORM_STO_MERG_DT2, FILE_FRONT_CHARACTERS_STO1_DTA },
    { FILE_CHARACTERS_BEAST_BEA1_DTA, FILE_CHARACTERS_BEAST_BEA_MERG_DAT,
      FILE_CHARACTERS_BEAST_BEA_MERG_DT2, FILE_FRONT_CHARACTERS_BEA1_DTA },
    { FILE_CHARACTERS_PHOENIX_PHO1_DTA, FILE_CHARACTERS_PHOENIX_PHO_MERG_DAT,
      FILE_CHARACTERS_PHOENIX_PHO_MERG_DT2, FILE_FRONT_CHARACTERS_PHO1_DTA },
    { FILE_CHARACTERS_TOAD_TOA1_DTA, FILE_CHARACTERS_TOAD_TOA_MERG_DAT,
      FILE_CHARACTERS_TOAD_TOA_MERG_DT2, FILE_FRONT_CHARACTERS_TOA1_DTA },
    { FILE_CHARACTERS_MYSTIQU_MYS1_DTA, FILE_CHARACTERS_MYSTIQU_MYS_MERG_DAT,
      FILE_CHARACTERS_MYSTIQU_MYS_MERG_DT2, FILE_FRONT_CHARACTERS_MYS1_DTA },
    { FILE_CHARACTERS_SABRETO_SAB1_DTA, FILE_CHARACTERS_SABRETO_SAB_MERG_DAT,
      FILE_CHARACTERS_SABRETO_SAB_MERG_DT2, FILE_FRONT_CHARACTERS_SAB1_DTA },
    { FILE_CHARACTERS_MAGNETO_MAG1_DTA, FILE_CHARACTERS_MAGNETO_MAG_MERG_DAT,
      FILE_CHARACTERS_MAGNETO_MAG_MERG_DT2, FILE_FRONT_CHARACTERS_MAG1_DTA },
    { FILE_CHARACTERS_NIGHTCR_NIG1_DTA, FILE_CHARACTERS_NIGHTCR_NIG_MERG_DAT,
      FILE_CHARACTERS_NIGHTCR_NIG_MERG_DT2, FILE_FRONT_CHARACTERS_NIG1_DTA },
    { FILE_CHARACTERS_ROGUE_ROG1_DTA, FILE_CHARACTERS_ROGUE_ROG_MERG_DAT,
      FILE_CHARACTERS_ROGUE_ROG_MERG_DT2, FILE_FRONT_CHARACTERS_ROG1_DTA },
    { FILE_CHARACTERS_FORGE_FOR1_DTA, FILE_CHARACTERS_FORGE_FOR_MERG_DAT,
      FILE_CHARACTERS_FORGE_FOR_MERG_DT2, FILE_FRONT_CHARACTERS_FOR1_DTA },
    { FILE_CHARACTERS_JUGGERN_JUG1_DTA, FILE_CHARACTERS_JUGGERN_JUG_MERG_DAT,
      FILE_CHARACTERS_JUGGERN_JUG_MERG_DT2, FILE_FRONT_CHARACTERS_JUG1_DTA },
    { FILE_CHARACTERS_PSYLOCK_PSY1_DTA, FILE_CHARACTERS_PSYLOCK_PSY_MERG_DAT,
      FILE_CHARACTERS_PSYLOCK_PSY_MERG_DT2, FILE_FRONT_CHARACTERS_PSY1_DTA },
    { FILE_CHARACTERS_HAVOK_HAV1_DTA, FILE_CHARACTERS_HAVOK_HAV_MERG_DAT,
      FILE_CHARACTERS_HAVOK_HAV_MERG_DT2, FILE_FRONT_CHARACTERS_HAV1_DTA },
    { FILE_CHARACTERS_LADYDEA_LAD1_DTA, FILE_CHARACTERS_LADYDEA_LAD_MERG_DAT,
      FILE_CHARACTERS_LADYDEA_LAD_MERG_DT2, FILE_FRONT_CHARACTERS_LAD1_DTA },
    { FILE_CHARACTERS_BPSYLOC_BPS1_DTA, FILE_CHARACTERS_BPSYLOC_BPS_MERG_DAT,
      FILE_CHARACTERS_BPSYLOC_BPS_MERG_DT2, FILE_FRONT_CHARACTERS_BPS1_DTA },
    { FILE_CHARACTERS_BISHOP_BIS1_DTA, FILE_CHARACTERS_BISHOP_BIS_MERG_DAT,
      FILE_CHARACTERS_BISHOP_BIS_MERG_DT2, FILE_FRONT_CHARACTERS_BIS1_DTA },
    { FILE_CHARACTERS_DARKPHO_DAR1_DTA, FILE_CHARACTERS_DARKPHO_DAR_MERG_DAT,
      FILE_CHARACTERS_DARKPHO_DAR_MERG_DT2, FILE_FRONT_CHARACTERS_DAR1_DTA },
    { FILE_CHARACTERS_SENTINEL_A_SNA1_DTA, FILE_CHARACTERS_SENTINEL_A_SNA_MERG_DAT,
      FILE_CHARACTERS_SENTINEL_A_SNA_MERG_DT2, FILE_FRONT_CHARACTERS_SNA1_DTA },
    { FILE_CHARACTERS_SENTINEL_B_SNB1_DTA, FILE_CHARACTERS_SENTINEL_B_SNB_MERG_DAT,
      FILE_CHARACTERS_SENTINEL_B_SNB_MERG_DT2, FILE_FRONT_CHARACTERS_SNB1_DTA },
    { FILE_CHARACTERS_BASTION_BAS1_DTA, FILE_CHARACTERS_BASTION_BAS_MERG_DAT,
      FILE_CHARACTERS_BASTION_BAS_MERG_DT2, FILE_FRONT_CHARACTERS_BAS1_DTA },
    { FILE_CHARACTERS_BLOB_BLO1_DTA, FILE_CHARACTERS_BLOB_BLO_MERG_DAT,
      FILE_CHARACTERS_BLOB_BLO_MERG_DT2, FILE_FRONT_CHARACTERS_BLO1_DTA },
    { FILE_CHARACTERS_PYRO_PYR1_DTA, FILE_CHARACTERS_PYRO_PYR_MERG_DAT,
      FILE_CHARACTERS_PYRO_PYR_MERG_DT2, FILE_FRONT_CHARACTERS_PYR1_DTA }
};
ASYNC_FILEDEF_tag files_to_load[32];
ASYNC_FILEDEF *loading_file;
int load_sound_count;
int load_anims_count;
int loading_state;
int load_length;
int clut_offset_store;
LOAD_SOUND_DEF load_sound_info[MAX_LOAD_SOUND_COUNT];
LOAD_ANIMS_DEF load_anims_info[MAX_LOAD_ANIMS];

/*
================
UploadSoundData

Copies all samples of a loaded archive to the sound chip, into the block mem. type says whose sounds they are: a character's, or 27 and more an
arena's. Returns false when a sample couldn't be entered
================
*/
bool UploadSoundData(int type, char *ptr, int mem)
{
    int i;
    int count;
    int fileCount = vag_sound_list[type].start;     // the number of the sound, not of the file
    char *wad_ptr;
    char *vag_ptr;
    int vag_len;

    wad_ptr = ptr;

    count = GetWadFileCount(wad_ptr);

    if (count != vag_sound_list[type].count)
    {
        if (G_Message_Level > 0)
        {
            printf("Error - Sound count mismatch for %s type\n", id_list[type]);
        }
    }

    for (i = 0; i < count; i++)
    {
        GetWadFileInformation(wad_ptr, i, &vag_ptr, &vag_len);

        if (G_Message_Level >= 3)
        {
            printf("\n%s\n\n", sound_names[fileCount]);
        }

        if (!pxSoundAddSample(vag_ptr, fileCount, mem))
        {
            return false;
        }

        fileCount++;
    }

    return true;
}

/*
================
ProcessLoadedSound

Called when an archive of sounds is in memory: copies the samples to the sound chip and frees the archive
================
*/
int ProcessLoadedSound(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_SOUND_DEF *load_p = (LOAD_SOUND_DEF *) file_info_p->data;

    UploadSoundData(load_p->type, file_info_p->ptr, load_p->mem);

    MEMORY_FREE(file_info_p->mem, file_info_p->length, 923);

    return 1;
}

/*
================
LoadGameSounds

Puts the sounds of a character, an arena or another group on the list of files to load. mem is the block of the sound chip's memory
================
*/
void LoadGameSounds(int type, int mem)
{
    ASSERT_M(load_sound_count < MAX_LOAD_SOUND_COUNT, 937);

    load_sound_info[load_sound_count].type = type;
    load_sound_info[load_sound_count].mem = mem;

    Async_AddToLoadList(vag_sound_list[type].file, NULL, HIGH_MEM, &load_sound_info[load_sound_count], ProcessLoadedSound, (ASYNC_FLAGS) 0);

    load_sound_count++;
}

/*
================
ProcessLoadedAnimSets

Called when the settings of the animations (ANIM_ENUM) of the arena or the shared ones are in memory. They stay there
================
*/
int ProcessLoadedAnimSets(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_ANIMS_DEF *load_p = (LOAD_ANIMS_DEF *) file_info_p->data;

    NewSetAnimationTriggers(load_p->type);

    return 1;
}

/*
================
ProcessLoadedAnimEvents

Called when the events of these animations are in memory. ProcessLoadedAnimEventPointers needs them next
================
*/
int ProcessLoadedAnimEvents(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_ANIMS_DEF *load_p = (LOAD_ANIMS_DEF *) file_info_p->data;

    NewSetEventData(load_p->type);

    return 1;
}

/*
================
ProcessLoadedAnimEventPointers

Called when the list is in memory that says where each animation's events begin. It isn't needed afterwards
================
*/
int ProcessLoadedAnimEventPointers(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_ANIMS_DEF *load_p = (LOAD_ANIMS_DEF *) file_info_p->data;

    NewSetEventPointers(load_p->type);

    MEMORY_FREE(file_info_p->mem, file_info_p->length, 1110);

    return 1;
}

/*
================
ProcessLoadedAnimations

Called when the animations of the arena or the shared ones are in memory: enters them, and where each number of ANIM_ENUM is found now
================
*/
int ProcessLoadedAnimations(ASYNC_FILE_DEF *file_info_p)
{
    int i;
    int val;
    char *name_p;
    LOAD_ANIMS_DEF *load_p = (LOAD_ANIMS_DEF *) file_info_p->data;

    if (file_info_p->file == FILE_SHARED_SHARED_RTT)
    {
        Initialized_Info.number_of_animations = 600;
    }
    else
    {
        Initialized_Info.number_of_animations = 0;
    }

    // The place of the first animation in the game's table. The numbers up to 600 are for the arena and the two characters
    val = Initialized_Info.number_of_animations;

    Use_Animations(file_info_p->ptr, &name_p);

    for (i = absolute_anim_ranges_start[load_p->type]; i < absolute_anim_ranges_end[load_p->type]; i++)
    {
        if (i >= MAX_GAME_ANIMATIONS)
        {
            printf("ERROR - MAX_GAME_ANIMATIONS needs increasing to at least %d!!\n", MAX_GAME_ANIMATIONS - 1);
            PX_ASSERT(1 == 0, 1164);
        }

        abs_to_rel_anim[i] = i - absolute_anim_ranges_start[load_p->type] + val;
    }

    // The names stand at the end of the file, so they can go alone
    if (G_No_Anim_Names_f)
    {
        MEMORY_FREE(file_info_p->mem, file_info_p->length - (name_p - file_info_p->ptr), 1180);
    }

    return 1;
}

/*
================
LoadGeneralAnimations

Puts what all characters share on the list of files to load: settings, events and animations
================
*/
void LoadGeneralAnimations()
{
    ASSERT_M(load_anims_count < MAX_LOAD_ANIMS, 1195);

    load_anims_info[load_anims_count].charac = 0;
    load_anims_info[load_anims_count].type = 26;
    load_anims_info[load_anims_count].mem = LOW_MEM;

    Async_AddToLoadList(FILE_SHARED_SHA_SETS_DTA, NULL, LOW_MEM, &load_anims_info[load_anims_count], ProcessLoadedAnimSets, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(FILE_SHARED_EV_SHA_DTA, NULL, LOW_MEM, &load_anims_info[load_anims_count], ProcessLoadedAnimEvents, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(FILE_SHARED_EV_SHA_P_DTA, NULL, LOW_MEM, &load_anims_info[load_anims_count], ProcessLoadedAnimEventPointers, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(FILE_SHARED_SHARED_RTT, NULL, LOW_MEM, &load_anims_info[load_anims_count], ProcessLoadedAnimations, (ASYNC_FLAGS) 0);

    load_anims_count++;
}

/*
================
LoadArenaData

Puts the arena's sounds, settings, events and animations on the list of files to load
================
*/
void LoadArenaData()
{
    ASSERT_M(load_anims_count < MAX_LOAD_ANIMS, 1259);

    load_anims_info[load_anims_count].charac = 0;
    load_anims_info[load_anims_count].type = Background_Number + 23;
    load_anims_info[load_anims_count].mem = USER1_MEM;

    LoadGameSounds(load_anims_info[load_anims_count].type, SPU1_MEM);

    Async_AddToLoadList(arena_sets_list[Background_Number - FIRST_ARENA], NULL, USER1_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedAnimSets, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(arena_events_list[Background_Number - FIRST_ARENA], NULL, USER1_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedAnimEvents, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(arena_event_ptr_list[Background_Number - FIRST_ARENA], NULL, USER1_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedAnimEventPointers, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(arena_anim_list[Background_Number - FIRST_ARENA], NULL, USER1_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedAnimations, (ASYNC_FLAGS) 0);

    load_anims_count++;
}

/*
================
ProcessLoadedThrowAwayData

Called when a character's events and buttons for its moves are in memory. They are copied, so the file goes
================
*/
int ProcessLoadedThrowAwayData(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_ANIMS_DEF *load_p = (LOAD_ANIMS_DEF *) file_info_p->data;

    NewSetThrowAwayData(load_p->type, load_p->mem);

    MEMORY_FREE(file_info_p->mem, file_info_p->length, 1339);

    return 1;
}

/*
================
ProcessLoadedKeepData

Called when a character's other data (settings of its animations, natural moves, computer player) is in memory. It stays there
================
*/
int ProcessLoadedKeepData(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_ANIMS_DEF *load_p = (LOAD_ANIMS_DEF *) file_info_p->data;

    NewSetKeepData(load_p->type);

    InitialiseCharacter2(load_p->type);

    return 1;
}

/*
================
ProcessLoadedCharacterAnimations

Called when a character's model and animations are in memory: sets the character up anew, but leaves it where it stands
================
*/
int ProcessLoadedCharacterAnimations(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_ANIMS_DEF *load_p = (LOAD_ANIMS_DEF *) file_info_p->data;
    int type;    // never read
    float tempx;
    float tempy;
    float tempz;
    float tempyr;
    G_Object_Type *object_p;
    PSX3d_file_header header;
    int ch;

    ch = load_p->type;

    object_p = &G_Objects[ch + 1];
    object_p->object_number = ch + 1;

    object_p->model_number = ch + 1;

    set_individual_links(ch);

    type = object_p->character_type;

    set_body_parts(ch);

    // InitCharacter would move the character
    tempx = object_p->x;
    tempz = object_p->z;
    tempyr = object_p->yr;

    InitCharacter(object_p, ch);

    Init_Character_Specific_Cameras(object_p);

    object_p->x = tempx;
    object_p->z = tempz;
    object_p->yr = tempyr;

    Initialized_Info.number_of_animations = (ch + 1) * 200;

    // guess: an older format of the file, which has a model as well
    if (*(int *) file_info_p->ptr == 0x201)
    {
        Load_3d_get_header((unsigned int *) file_info_p->ptr, (char *) &header);

        ASSERT_M(header.sprite_p == NULL, 1449);
        New_Load_3D_Data0((char *) &header, load_p->type + 1, file_info_p->ptr, G_No_Anim_Names_f);
    }
    else
    {
        tgtNew_Load_Animations(file_info_p->ptr, load_p->type + 1, G_No_Anim_Names_f);
    }

    Initialise_Per_Limb(object_p);

    set_body_parts(ch);

    tempy = tgtGet_Pelvis_Height((tgt_Object_Type *) object_p);
    pelvis_offsets[object_p->character_type] = (int) (-tempy * 65536.0f / 582.0f);

    object_p->dead_f = 0;

    InitialiseCharacter2(ch);

    return 1;
}

/*
================
LoadCharacterData

Puts all files of a character on the list of files to load. charac is the player, 0 or 1, type the character. The files that stay go into the
block mem, the sounds into sound_mem. sub_type isn't used
================
*/
void LoadCharacterData(int charac, int type, int sub_type, int mem, int sound_mem)
{
    ASSERT_M(load_anims_count < MAX_LOAD_ANIMS, 1512);

    load_anims_info[load_anims_count].type = charac;
    load_anims_info[load_anims_count].mem = mem;

    LoadGameSounds(type, sound_mem);

    Async_AddToLoadList(charac_data_list[type].data2, NULL, HIGH_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedThrowAwayData, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(charac_data_list[type].data, NULL, mem, &load_anims_info[load_anims_count], ProcessLoadedKeepData, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(charac_data_list[type].model, NULL, mem, &load_anims_info[load_anims_count],
            ProcessLoadedCharacterAnimations, (ASYNC_FLAGS) 0);

    load_anims_count++;
}

/*
================
LoadCharacterData4Fe

As LoadCharacterData, but only model and animations. Nothing calls it
================
*/
void LoadCharacterData4Fe(int charac, int type, int sub_type, int mem, int sound_mem)
{
    ASSERT_M(load_anims_count < MAX_LOAD_ANIMS, 1571);

    load_anims_info[load_anims_count].type = charac;
    load_anims_info[load_anims_count].mem = mem;

    Async_AddToLoadList(charac_data_list[type].model, NULL, mem, &load_anims_info[load_anims_count],
            ProcessLoadedCharacterAnimations, (ASYNC_FLAGS) 0);

    load_anims_count++;
}

/*
================
ReLoadTweakData

Loads settings, events and moves again while the game runs, over the old ones where these stay in memory. guess: for trying out changed files.
Nothing calls it
================
*/
void ReLoadTweakData()
{
    int i;
    int type;

    reload_data_f = 1;

    type = 26;

    unload_events(type);
    clear_main_nodes(type);

    type = Background_Number + 23;

    unload_events(type);
    clear_main_nodes(type);

    for (i = 0; i < MAX_PLAYERS; i++)
    {
        type = G_Objects[i + 1].character_type;

        unload_events(type);
        clear_main_nodes(type);

        G_Objects[i + 1].current_button_node_p = NULL;
    }

    Async_InitList();

    InitFileInfoCounters();

    load_anims_info[load_anims_count].charac = 0;
    load_anims_info[load_anims_count].type = 26;
    load_anims_info[load_anims_count].mem = LOW_MEM;

    Async_AddToLoadList(FILE_SHARED_SHA_SETS_DTA, shared_data_ptr, LOW_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedAnimSets, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(FILE_SHARED_EV_SHA_DTA, NULL, LOW_MEM, &load_anims_info[load_anims_count], ProcessLoadedAnimEvents, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(FILE_SHARED_EV_SHA_P_DTA, NULL, LOW_MEM, &load_anims_info[load_anims_count], ProcessLoadedAnimEventPointers, (ASYNC_FLAGS) 0);

    load_anims_count++;

    load_anims_info[load_anims_count].charac = 0;
    load_anims_info[load_anims_count].type = Background_Number + 23;
    load_anims_info[load_anims_count].mem = USER1_MEM;

    Async_AddToLoadList(arena_sets_list[Background_Number - FIRST_ARENA], arena_data_ptr, LOW_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedAnimSets, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(arena_events_list[Background_Number - FIRST_ARENA], NULL, USER1_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedAnimEvents, (ASYNC_FLAGS) 0);

    Async_AddToLoadList(arena_event_ptr_list[Background_Number - FIRST_ARENA], NULL, USER1_MEM, &load_anims_info[load_anims_count],
            ProcessLoadedAnimEventPointers, (ASYNC_FLAGS) 0);

    load_anims_count++;

    for (i = 0; i < MAX_PLAYERS; i++)
    {
        int type = G_Objects[i + 1].character_type;

        load_anims_info[load_anims_count].type = i;

        Async_AddToLoadList(charac_data_list[type].data2, NULL, HIGH_MEM, &load_anims_info[load_anims_count],
                ProcessLoadedThrowAwayData, (ASYNC_FLAGS) 0);

        Async_AddToLoadList(charac_data_list[type].data, charac_data_ptr[i], LOW_MEM, &load_anims_info[load_anims_count],
                ProcessLoadedKeepData, (ASYNC_FLAGS) 0);

        load_anims_count++;
    }

    Async_InitLoad();

    Async_BlockDataLoad();

    for (i = 0; i < MAX_PLAYERS; i++)
    {
        find_distancing(i);
    }

    reload_data_f = 0;
}
