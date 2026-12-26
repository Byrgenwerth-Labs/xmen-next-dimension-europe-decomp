// Constants that no record names. Written by hand, in two parts.
// The first part has names of the original: they stand in the texts of the game's own asserts, "load_anims_count < MAX_LOAD_ANIMS", and the values are those that
// the asserts compare with. Where the original defined them isn't known. FALSE occurs there as well; everywhere else
// the source says `false`, because the types say `bool`.
// The second part, from "our names" on, has names of ours for numbers whose meaning the code proves
#ifndef NAMES_H
#define NAMES_H

// What is loaded from the disc
#define MAX_FILES_LOADED_HIGH 40
#define MAX_LOAD_ANIMS 4
#define MAX_LOAD_PARTICLES 4
#define MAX_LOAD_SOUND_COUNT 4
#define MAX_FONT_COUNT 2
#define MAX_FRONT_SPRITE 164
#define MAX_OBJ_TEX 64
#define MAX_OBJ_MODEL 64
#define MAX_OBJ_EFFECTS 24
#define GAME_DATA_SIZE 1792                     // bytes of a saved game
#define MEMOP_Load 1                            // gMCmsg.opcode: what the memory card is asked to do

// Fighters and their animations
#define MAX_PLAYERS 2
#define MAX_GAME_ANIMATIONS 3705
#define MAX_TRIGGER_COUNT 32
#define reaction_anim_mask 0xFFFF               // the part of a GEN_REACTION_TRIGGER that is the animation
#define MAX_HIT_TRANSITIONS 87
#define EXTRA_EVENTS 120
#define MAX_FILTER 100
#define MAX_ENERGY 0xB400
#define SUPER_BAR_MAX 200

// Arenas and objects
#define MAX_NUMBER_ARENA_SUB_OBJECTS 2000
#define MAX_GAME_EVENT_GAME_CHUNKS 200
#define MAX_COUNTS 4                            // collision areas of a sub-arena
#define MAX_OBJECT 5
#define MAX_GLOBAL_EFFECTS 128
#define MAX_NUM_CHAR_FX 10                      // model files of a character's effects (FX_LoadCharacterModels)

// Models
#define MAX_MODEL_TYPES 7
#define MAX_RENDER_MODELS 300
#define MAX_RENDER_OBJECTS 300
#define MAX_OBJ 40
#define MAX_MODEL_SECTIONS 2825
#define MAX_HIERARCHY_NODES 2325
#define MAX_HIERARCHY_DEPTH 30
#define MAX_MODEL_TEXTURE_INFO 7300
#define MAX_BACKGROUND_TEXTURES 400
#define MAX_TEXTURE_FRAMES 60
#define MAX_ELEMENTS_SECTIONS 6
#define MAX_CLOAK_VERTS 900
#define MAX_ARENA_DIRECTIONAL_LIGHTS 8
#define MAX_ARENA_OMNI_LIGHTS 100
#define MAX_ARENA_SPOTLIGHTS 40

// What is sent to the hardware
#define MAX_STREAM_CODE_SIZE 614400
#define MAX_VIF_PKT 550000
#define EE_PACKET_MEMORY_SIZE 0x32000           // bytes of the packets of beamdraw.cpp
#define MAX_SIZE_LINE_BUFF 400
#define TEX_PACKET_SIZE 8
#define MAX_TEXTURES 400
#define MAX_SPRITES 64
#define MAX_FE_GSOBJECT 100                     // sprites of the front end (spritesUtil.cpp)

// Display
#define MAX_LINES 80                            // of the list of moves and transitions that Transition.cpp shows
#define MAX_VOLUME 100.0f

// Only in conditions of ps2Setup.cpp's asserts
#define FALSE 0
#define Memory_Pointer(type) Memory_CurrentBlock(type)      // the text has this name, the code calls Memory_CurrentBlock

// ================ our names ================

// params2.game_mode. Each menu of the front end sets its own (fe_menu.cpp). 2 and 10 only lead back to the front end: to the main menu, and to the title
#define GAME_MODE_FRONTEND 0                    // our name
#define GAME_MODE_STORY 1                       // our name
#define GAME_MODE_ARCADE 3                      // our name
#define GAME_MODE_VERSUS 4                      // our name
#define GAME_MODE_SURVIVAL 5                    // our name
#define GAME_MODE_ACADEMY 6                     // our name; practice with lessons. Nothing in the release sets it
#define GAME_MODE_DEMO 8                        // our name; the computer plays both fighters
#define GAME_MODE_PRACTICE 9                    // our name

// params2.arena_type, g_stArenaInfo.iCurrArena and Background_Number of the first arena: g_eSubArenaInfoTbl (fe_menu.cpp) begins with it
#define FIRST_ARENA 4                           // our name

// How many there are, and where their names begin in InGame_Text
#define NUM_CHARACTERS 25                       // our name
#define NUM_ARENAS 9                            // our name
#define FIRST_ARENA_TEXT 133                    // our name
#define FIRST_CHARACTER_TEXT 143                // our name
#define NUM_OPTIONS 7                           // our name; the lines of the practice mode's options, g_Con.Practice.Options_Menu

// Story_Continue.iType: which menu stops the match. Update_Story_Continue gets it from main_loop and the end of a round
#define IGM_TYPE_CONTINUE 0                     // our name; the player has lost, and the seconds count down
#define IGM_TYPE_REMATCH 1                      // our name
#define IGM_TYPE_PAUSE 2                        // our name
#define IGM_TYPE_NO_CONTROLLER 3                // our name; a controller was removed. Becomes a pause

// g_Con.iState, the steps of these menus (Update_Continue)
#define IGM_STATE_CLOSED 0                      // our name
#define IGM_STATE_START 1                       // our name
#define IGM_STATE_SLIDE_IN 2                    // our name
#define IGM_STATE_OPEN 3                        // our name
#define IGM_STATE_SUB_SLIDE_IN 4                // our name; a menu on the second page, like the moves or the options
#define IGM_STATE_SUB_OPEN 5                    // our name
#define IGM_STATE_SUB_SLIDE_OUT 6               // our name
#define IGM_STATE_TIME_OVER 7                   // our name; the countdown of the continue menu has reached its end
#define IGM_STATE_CLOSE 8                       // our name
#define IGM_STATE_SLIDE_OUT 9                   // our name
#define IGM_STATE_END 10                        // our name

// The animations of the objects in the front end's model, _SubObjInitInfo.iAnimFlags: SetObjAnimData (feAnimInit.cpp) puts them together, UpdateFeSubObj
// (fe_drawutil.cpp) plays them. It does nothing for SCALE_Z, TURN_Z and the three MOVE
#define OBJ_ANIM_GONE    0x00001                // our name; hidden, and not animated any more
#define OBJ_ANIM_SHOWN   0x00002                // our name; there from the beginning
#define OBJ_ANIM_SPIN_X  0x00004                // our name; turn without end
#define OBJ_ANIM_SPIN_Y  0x00008                // our name
#define OBJ_ANIM_SPIN_Z  0x00010                // our name
#define OBJ_ANIM_SPLINE  0x00080                // our name; along the spline that belongs to the object
#define OBJ_ANIM_SCALE_X 0x00100                // our name
#define OBJ_ANIM_SCALE_Y 0x00200                // our name
#define OBJ_ANIM_SCALE_Z 0x00400                // our name
#define OBJ_ANIM_TURN_X  0x00800                // our name
#define OBJ_ANIM_TURN_Y  0x01000                // our name
#define OBJ_ANIM_TURN_Z  0x02000                // our name
#define OBJ_ANIM_MOVE_X  0x04000                // our name
#define OBJ_ANIM_MOVE_Y  0x08000                // our name
#define OBJ_ANIM_MOVE_Z  0x10000                // our name
#define OBJ_ANIM_BACK    0x20000                // our name; shrink instead of grow, or go back along the spline, and hide at the end
#define OBJ_ANIM_HIDE    0x40000                // our name; hide at the start frame

// What AI_Flag_Manage (AI.cpp) clears of a fighter's record
#define AI_CLEAR_RECORD        0x01             // our name
#define AI_CLEAR_SEQUENCES     0x02             // our name
#define AI_CLEAR_PREV_SEQ      0x04             // our name
#define AI_CLEAR_LAST_COMP_SEQ 0x08             // our name
#define AI_CLEAR_CURRENT_SEQ   0x10             // our name
#define AI_CLEAR_TEST_REC      0x20             // our name
#define AI_CLEAR_EVENTS        0x40             // our name
#define AI_CLEAR_ALL_SEQ       (AI_CLEAR_SEQUENCES | AI_CLEAR_PREV_SEQ | AI_CLEAR_LAST_COMP_SEQ | AI_CLEAR_CURRENT_SEQ)     // our name

// G_Object_Type.state, bits. start_test_practice (Practice.cpp) sets the first three together with CROUCH_MOVE, IDLE_MOVE and LIE_MOVE
#define STATE_CROUCHING 0x1                     // our name
#define STATE_STANDING  0x2                     // our name
#define STATE_LYING     0x4                     // our name
#define STATE_IN_AIR    0x10                    // our name
#define STATE_FLYING    0x20000                 // our name; for the fighters that can fly
#define STATE_ALTERNATE1 0x1000000              // our name; in the first of the two other stances that some characters have: alternate_stance, and Node_Types[...][5]
#define STATE_ALTERNATE2 0x2000000              // our name; in the second: Node_Types[...][6]
#define STATE_ALTERNATE (STATE_ALTERNATE1 | STATE_ALTERNATE2)     // our name
#define STATE_STUNNED   0x20000000              // our name; in one of the animations of g_pStun_Types

// gMCmsg.process, what the code of the memory card (Memcard.cpp) is doing. A step whose task is done has its number with a minus; from 7 on it is the
// result, which fe_mcutil.cpp shows to the player
#define MC_STEP_ACCEPT 1                        // our name; is there a card?
#define MC_STEP_READ 3                          // our name
#define MC_STEP_SAVE 4                          // our name
#define MC_STEP_CREATE 5                        // our name; make the folder and its files
#define MC_STEP_FORMAT 6                        // our name
#define MC_LOADED 7                             // our name
#define MC_SAVED 8                              // our name
#define MC_BAD_CARD 9                           // our name
#define MC_NO_CARD 10                           // our name
#define MC_ASK_FORMAT 11                        // our name; to save, the card has to be formatted first
#define MC_UNFORMATTED 12                       // our name
#define MC_NO_SPACE 13                          // our name
#define MC_CARD_CHANGED 14                      // our name
#define MC_LOAD_FAILED 15                       // our name
#define MC_ASK_OVERWRITE 16                     // our name; there is a saved game already
#define MC_CARD_REMOVED 17                      // our name
#define MC_FAILED 18                            // our name
#define MC_NO_GAME 19                           // our name; the card has no saved game

// gMCmsg.opcode: what the memory card is asked to do. MEMOP_Load, 1, is a name of the original (above)
#define MEMOP_Save 2                            // our name, like MEMOP_Load

#endif
