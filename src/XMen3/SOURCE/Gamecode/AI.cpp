// AI.cpp -- the computer's player: what it notices, which buttons it presses for it, and the menu that records and tunes it
//
// A sequence is a list of pairs: buttons, and the number of frames for which they are held. They are meant for a character that faces to the right,
// so "right" is forward. The computer has 20 sequences of the character's own, from its file, and 102 general ones, g_Single_Seq. In each frame it
// finds out what goes on (the events), and the character's file says for each event which sequences may follow, and with which chance

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

#define NUM_OWN_SEQ 20                  // our name; my_AI_Container.Sequence
#define NUM_GEN_SEQ 102                 // our name; g_Single_Seq and g_Gen_Seq
#define RECORD_LENGTH 1000              // our name; my_AI_Record.pTemp_Sequence, in frames
#define NUM_EVENTS 40                   // our name; my_Event_Container.Event_f
#define EVENT_RECOIL 1                  // our name; the others are in Find_Active_Events
// The distances that the events are divided by
#define NEAR_DISTANCE 700               // our name
#define FAR_DISTANCE 1400               // our name
// my_Prev_Sequence_Container.iSeq_Type and the like: where a sequence stands. 0 is none
#define SEQ_TYPE_OWN 1                  // our name; my_AI_Container.Sequence
#define SEQ_TYPE_GENERAL 2              // our name; g_Gen_Seq
// Places in g_Single_Seq and g_Gen_Seq
#define SEQ_CROUCH 1                    // our name
#define SEQ_BLOCK 2                     // our name
#define SEQ_BLOCK_HIGH 3                // our name
#define SEQ_COUNTER 4                   // our name
#define SEQ_COUNTER_FRONT 5             // our name
#define SEQ_COUNTER_BACK 6              // our name
#define SEQ_COUNTER_DOWN 7              // our name
#define SEQ_IDLE 8                      // our name
#define SEQ_THROW 9                     // our name
#define SEQ_B_THROW 10                  // our name
#define SEQ_JUMP_FRONT 11               // our name
#define SEQ_JUMP_UP 13                  // our name
#define SEQ_DASH_FRONT 14               // our name
#define SEQ_DASH_BACK 15                // our name
#define SEQ_STEP_LEFT 16                // our name
#define SEQ_STEP_RIGHT 17               // our name
#define SEQ_WALK_FRONT 18               // our name
#define SEQ_WALK_BACK 19                // our name
#define SEQ_WALK_LEFT 20                // our name
#define SEQ_WALK_RIGHT 21               // our name
#define SEQ_SSS 90                      // our name
#define SEQ_AAA 91                      // our name
#define SEQ_XXX 93                      // our name

// How often the computer does what, in per cent: at the three difficulties, then on the ten stages. Load_AI_Data puts it in the place of what the
// character's file has
AI_DIFF g_AI_Diff[13] = {                               // our name
    { -20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 20, 1, 0, 20, 10, 10, 10, 10, 0, 0, 10, 20, 10, 20, 20, 14, 10, 10, 5, 10, 12, 10, 10 },
    { 40, 2, 0, 30, 0, 5, 0, 0, 0, 0, 0, 10, 20, 20, 40, 34, 30, 30, 0, 0, 40, 10, 40 },
    { 10, 1, 0, 1, 2, 5, 5, 5, 0, 0, 3, 1, 1, 1, 1, 0, 1, 0, 3, 1, 0, 0, 0 },
    { 20, 2, 0, 1, 5, 8, 8, 8, 0, 0, 6, 1, 1, 1, 1, 0, 1, 0, 6, 1, 0, 0, 0 },
    { 30, 3, 0, 4, 8, 11, 11, 11, 0, 0, 9, 4, 1, 1, 1, 0, 1, 0, 9, 1, 0, 0, 0 },
    { 40, 4, 0, 7, 11, 14, 14, 14, 0, 0, 12, 7, 1, 1, 1, 0, 1, 0, 12, 4, 0, 0, 0 },
    { 50, 5, 0, 10, 14, 17, 17, 17, 0, 0, 15, 10, 4, 1, 1, 0, 1, 0, 15, 7, 0, 0, 0 },
    { 60, 6, 0, 13, 17, 20, 20, 20, 0, 0, 18, 13, 7, 4, 1, 0, 1, 0, 18, 10, 0, 0, 0 },
    { 70, 7, 0, 16, 20, 23, 23, 23, 0, 0, 21, 16, 10, 7, 4, 1, 1, 1, 21, 13, 1, 1, 1 },
    { 80, 8, 0, 19, 23, 26, 26, 26, 0, 0, 24, 19, 10, 13, 7, 1, 1, 1, 24, 16, 2, 4, 1 },
    { 90, 9, 0, 22, 26, 29, 29, 29, 0, 0, 27, 22, 13, 16, 10, 4, 1, 1, 24, 19, 4, 4, 2 },
    { 100, 10, 0, 25, 25, 30, 30, 30, 0, 0, 30, 25, 15, 15, 13, 7, 4, 1, 25, 20, 5, 5, 3 }
};

char *pcFileName[NUM_OWN_SEQ] = {
    "\\seq_00.bin", "\\seq_01.bin", "\\seq_02.bin", "\\seq_03.bin", "\\seq_04.bin", "\\seq_05.bin", "\\seq_06.bin",
    "\\seq_07.bin", "\\seq_08.bin", "\\seq_09.bin", "\\seq_10.bin", "\\seq_11.bin", "\\seq_12.bin", "\\seq_13.bin",
    "\\seq_14.bin", "\\seq_15.bin", "\\seq_16.bin", "\\seq_17.bin", "\\seq_18.bin", "\\seq_19.bin"
};

// The files of my_AI_Container.Diff: 0 to 2 are the difficulties easy, medium and hard, 3 to 12 the stages 1 to 10
char *pcDiff_FileName[13] = {
    "\\dif_00.bin", "\\dif_01.bin", "\\dif_02.bin", "\\stg_00.bin", "\\stg_01.bin", "\\stg_02.bin", "\\stg_03.bin",
    "\\stg_04.bin", "\\stg_05.bin", "\\stg_06.bin", "\\stg_07.bin", "\\stg_08.bin", "\\stg_09.bin"
};
char *pcAI_Char_Name[NUM_CHARACTERS] = {
    "cyclops", "wolverine", "gambit", "storm", "beast", "phoenix", "toad", "mystiqu", "sabreto", "magneto",
    "nightcr", "rogue", "forge", "juggern", "psylock", "havok", "ladydea", "bpsyloc", "bishop", "darkpho",
    "sentinel_a", "sentinel_b", "bastion", "blob", "pyro"
};

// s, a, x and o are square, triangle, cross and circle, spa, xpo and apx two of them together; f, b and d forward, back and down, qcf and qcb a
// quarter of a circle, and ws a button on getting up from a crouch
int Null_Sequence[2] = { 0, 2 };
int Seq_Crouch[2] = { SCE_PADLdown, 10 };
int Seq_Block[2] = { SCE_PADLdown | SCE_PADLleft, 10 };
int Seq_Block_High[2] = { SCE_PADLleft, 10 };
int Seq_Counter[2] = { SCE_PADRup | SCE_PADRright, 8 };
int Seq_Counter_Front[2] = { SCE_PADLright | SCE_PADRup | SCE_PADRright, 8 };     // our name
int Seq_Counter_Back[2] = { SCE_PADLleft | SCE_PADRup | SCE_PADRright, 8 };       // our name
int Seq_Counter_Down[2] = { SCE_PADLdown | SCE_PADRup | SCE_PADRright, 8 };       // our name
int Seq_Idle[2] = { 0, 60 };
int Seq_Throw[4] = { SCE_PADLright, 6, SCE_PADLright | SCE_PADRleft | SCE_PADRdown, 2 };
int Seq_B_Throw[2] = { SCE_PADLleft | SCE_PADRleft | SCE_PADRdown, 2 };
int Seq_Jump_Front[2] = { SCE_PADLup | SCE_PADLright, 5 };
int Seq_Jump_Back[2] = { SCE_PADLup | SCE_PADLleft, 5 };
int Seq_Jump_Up[2] = { SCE_PADLup, 30 };
int Seq_Dash_Front[8] = { SCE_PADLright, 2, 0, 2, SCE_PADLright, 2, 0, 20 };
int Seq_Dash_Back[8] = { SCE_PADLleft, 2, 0, 2, SCE_PADLleft, 2, 0, 20 };
int Seq_Step_Left[4] = { SCE_PADLup, 4, 0, 20 };
int Seq_Step_Right[4] = { SCE_PADLdown, 4, 0, 20 };
int Seq_Walk_Front[2] = { SCE_PADLright, 29 };
int Seq_Walk_Back[2] = { SCE_PADLleft, 60 };
int Seq_Walk_Left[2] = { SCE_PADLup | SCE_PADL2, 60 };
int Seq_Walk_Right[2] = { SCE_PADLdown | SCE_PADL2, 60 };
int Seq_Fly[2] = { SCE_PADL2, 2 };
int Seq_s[2] = { SCE_PADRleft, 4 };
int Seq_a[2] = { SCE_PADRup, 4 };
int Seq_x[2] = { SCE_PADRdown, 4 };
int Seq_o[2] = { SCE_PADRright, 4 };
int Seq_spa[2] = { SCE_PADRleft | SCE_PADRup, 4 };
int Seq_xpo[2] = { SCE_PADRdown | SCE_PADRright, 4 };
int Seq_apx[2] = { SCE_PADRup | SCE_PADRdown, 4 };
int Seq_f_s[4] = { SCE_PADLright, 4, SCE_PADLright | SCE_PADRleft, 4 };
int Seq_f_a[4] = { SCE_PADLright, 4, SCE_PADLright | SCE_PADRup, 4 };
int Seq_f_x[4] = { SCE_PADLright, 4, SCE_PADLright | SCE_PADRdown, 4 };
int Seq_f_o[4] = { SCE_PADLright, 4, SCE_PADLright | SCE_PADRright, 4 };
int Seq_b_s[4] = { SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRleft, 4 };
int Seq_b_a[4] = { SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRup, 4 };
int Seq_b_x[4] = { SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRdown, 4 };
int Seq_b_o[4] = { SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRright, 4 };
int Seq_bf_s[6] = { SCE_PADLleft, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRleft, 4 };
int Seq_bf_a[6] = { SCE_PADLleft, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRup, 4 };
int Seq_bf_x[6] = { SCE_PADLleft, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRdown, 4 };
int Seq_bf_o[6] = { SCE_PADLleft, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRright, 4 };
int Seq_bf_spa[6] = { SCE_PADLleft, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRleft | SCE_PADRup, 4 };
int Seq_bf_xpo[6] = { SCE_PADLleft, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRdown | SCE_PADRright, 4 };
int Seq_fb_s[6] = { SCE_PADLright, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRleft, 4 };
int Seq_fb_a[6] = { SCE_PADLright, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRup, 4 };
int Seq_fb_x[6] = { SCE_PADLright, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRdown, 4 };
int Seq_fb_o[6] = { SCE_PADLright, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRright, 4 };
int Seq_fb_spa[6] = { SCE_PADLright, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRleft | SCE_PADRup, 4 };
int Seq_fb_xpo[6] = { SCE_PADLright, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRdown | SCE_PADRright, 4 };
int Seq_ff_s[8] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRleft, 4 };
int Seq_ff_a[8] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRup, 4 };
int Seq_ff_x[8] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRdown, 4 };
int Seq_ff_o[8] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRright, 4 };
int Seq_ff_spa[8] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRleft | SCE_PADRup, 4 };
int Seq_ff_xpo[8] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRdown | SCE_PADRright, 4 };
int Seq_bb_s[8] = { SCE_PADLleft, 4, 0, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRleft, 4 };
int Seq_bb_a[8] = { SCE_PADLleft, 4, 0, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRup, 4 };
int Seq_bb_x[8] = { SCE_PADLleft, 4, 0, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRdown, 4 };
int Seq_bb_o[8] = { SCE_PADLleft, 4, 0, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRright, 4 };
int Seq_bb_spa[8] = { SCE_PADLleft, 4, 0, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRleft | SCE_PADRup, 4 };
int Seq_bb_xpo[8] = { SCE_PADLleft, 4, 0, 4, SCE_PADLleft, 4, SCE_PADLleft | SCE_PADRdown | SCE_PADRright, 4 };
int Seq_qcf_s[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLright, 2, SCE_PADLright, 2, SCE_PADLright | SCE_PADRleft, 4 };
int Seq_qcf_a[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLright, 2, SCE_PADLright, 2, SCE_PADLright | SCE_PADRup, 4 };
int Seq_qcf_x[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLright, 2, SCE_PADLright, 2, SCE_PADLright | SCE_PADRdown, 4 };
int Seq_qcf_o[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLright, 2, SCE_PADLright, 2, SCE_PADLright | SCE_PADRright, 4 };
int Seq_qcf_spa[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLright, 2, SCE_PADLright, 2, SCE_PADLright | SCE_PADRleft | SCE_PADRup, 4 };
int Seq_qcf_xpo[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLright, 2, SCE_PADLright, 2, SCE_PADLright | SCE_PADRdown | SCE_PADRright, 4 };
int Seq_qcb_s[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLleft, 2, SCE_PADLleft, 2, SCE_PADLleft | SCE_PADRleft, 4 };
int Seq_qcb_a[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLleft, 2, SCE_PADLleft, 2, SCE_PADLleft | SCE_PADRup, 4 };
int Seq_qcb_x[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLleft, 2, SCE_PADLleft, 2, SCE_PADLleft | SCE_PADRdown, 4 };
int Seq_qcb_o[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLleft, 2, SCE_PADLleft, 2, SCE_PADLleft | SCE_PADRright, 4 };
int Seq_qcb_spa[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLleft, 2, SCE_PADLleft, 2, SCE_PADLleft | SCE_PADRleft | SCE_PADRup, 4 };
int Seq_qcb_xpo[8] = { SCE_PADLdown, 2, SCE_PADLdown | SCE_PADLleft, 2, SCE_PADLleft, 2, SCE_PADLleft | SCE_PADRdown | SCE_PADRright, 4 };
int Seq_d_s[4] = { SCE_PADLdown, 4, SCE_PADLdown | SCE_PADRleft, 4 };
int Seq_d_a[4] = { SCE_PADLdown, 4, SCE_PADLdown | SCE_PADRup, 4 };
int Seq_d_x[4] = { SCE_PADLdown, 4, SCE_PADLdown | SCE_PADRdown, 4 };
int Seq_d_o[4] = { SCE_PADLdown, 4, SCE_PADLdown | SCE_PADRright, 4 };
int Seq_df_s[4] = { SCE_PADLdown | SCE_PADLright, 4, SCE_PADLdown | SCE_PADLright | SCE_PADRleft, 4 };
int Seq_df_a[4] = { SCE_PADLdown | SCE_PADLright, 4, SCE_PADLdown | SCE_PADLright | SCE_PADRup, 4 };
int Seq_df_x[4] = { SCE_PADLdown | SCE_PADLright, 4, SCE_PADLdown | SCE_PADLright | SCE_PADRdown, 4 };
int Seq_df_o[4] = { SCE_PADLdown | SCE_PADLright, 4, SCE_PADLdown | SCE_PADLright | SCE_PADRright, 4 };
int Seq_db_s[4] = { SCE_PADLdown | SCE_PADLleft, 4, SCE_PADLdown | SCE_PADLleft | SCE_PADRleft, 4 };
int Seq_db_a[4] = { SCE_PADLdown | SCE_PADLleft, 4, SCE_PADLdown | SCE_PADLleft | SCE_PADRup, 4 };
int Seq_db_x[4] = { SCE_PADLdown | SCE_PADLleft, 4, SCE_PADLdown | SCE_PADLleft | SCE_PADRdown, 4 };
int Seq_db_o[4] = { SCE_PADLdown | SCE_PADLleft, 4, SCE_PADLdown | SCE_PADLleft | SCE_PADRright, 4 };
int Seq_ws_s[6] = { SCE_PADLdown, 4, 0, 4, SCE_PADRleft, 4 };
int Seq_ws_a[6] = { SCE_PADLdown, 4, 0, 4, SCE_PADRup, 4 };
int Seq_ws_x[6] = { SCE_PADLdown, 4, 0, 4, SCE_PADRdown, 4 };
int Seq_ws_o[6] = { SCE_PADLdown, 4, 0, 4, SCE_PADRright, 4 };
int Seq_sss[10] = { SCE_PADRleft, 4, 0, 4, SCE_PADRleft, 4, 0, 4, SCE_PADRleft, 4 };
int Seq_aaa[10] = { SCE_PADRup, 4, 0, 4, SCE_PADRup, 4, 0, 4, SCE_PADRup, 4 };
int Seq_ooo[10] = { SCE_PADRright, 4, 0, 4, SCE_PADRright, 4, 0, 4, SCE_PADRright, 4 };
int Seq_xxx[10] = { SCE_PADRdown, 4, 0, 4, SCE_PADRdown, 4, 0, 4, SCE_PADRdown, 4 };
int Seq_f_ss[8] = { SCE_PADLright, 4, SCE_PADLright | SCE_PADRleft, 4, 0, 4, SCE_PADRleft, 4 };
int Seq_f_aa[8] = { SCE_PADLright, 4, SCE_PADLright | SCE_PADRup, 4, 0, 4, SCE_PADRup, 4 };
int Seq_f_xx[8] = { SCE_PADLright, 4, SCE_PADLright | SCE_PADRdown, 4, 0, 4, SCE_PADRdown, 4 };
int Seq_f_oo[8] = { SCE_PADLright, 4, SCE_PADLright | SCE_PADRright, 4, 0, 4, SCE_PADRright, 4 };
int Seq_ff_ss[12] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRleft, 4, 0, 4, SCE_PADRleft, 4 };
int Seq_ff_aa[12] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRup, 4, 0, 4, SCE_PADRup, 4 };
int Seq_ff_xx[12] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRdown, 4, 0, 4, SCE_PADRdown, 4 };
int Seq_ff_oo[12] = { SCE_PADLright, 4, 0, 4, SCE_PADLright, 4, SCE_PADLright | SCE_PADRright, 4, 0, 4, SCE_PADRright, 4 };
my_Sequence_Container g_Single_Seq[NUM_GEN_SEQ] = {
    { 2, Null_Sequence, 0, 0, 0 },
    { 2, Seq_Crouch, 0, 0, 0 },
    { 2, Seq_Block, 0, 0, 0 },
    { 2, Seq_Block_High, 0, 0, 0 },
    { 2, Seq_Counter, 0, 0, 0 },
    { 2, Seq_Counter_Front, 0, 0, 0 },
    { 2, Seq_Counter_Back, 0, 0, 0 },
    { 2, Seq_Counter_Down, 0, 0, 0 },
    { 2, Seq_Idle, 0, 0, 0 },
    { 4, Seq_Throw, 0, 0, 0 },
    { 2, Seq_B_Throw, 0, 0, 0 },
    { 2, Seq_Jump_Front, 0, 0, 0 },
    { 2, Seq_Jump_Back, 0, 0, 0 },
    { 2, Seq_Jump_Up, 0, 0, 0 },
    { 8, Seq_Dash_Front, 0, 0, 0 },
    { 8, Seq_Dash_Back, 0, 0, 0 },
    { 4, Seq_Step_Left, 0, 0, 0 },
    { 4, Seq_Step_Right, 0, 0, 0 },
    { 2, Seq_Walk_Front, 0, 0, 0 },
    { 2, Seq_Walk_Back, 0, 0, 0 },
    { 2, Seq_Walk_Left, 0, 0, 0 },
    { 2, Seq_Walk_Right, 0, 0, 0 },
    { 2, Seq_Fly, 0, 0, 0 },
    { 2, Seq_s, 0, 0, 0 },
    { 2, Seq_a, 0, 0, 0 },
    { 2, Seq_x, 0, 0, 0 },
    { 2, Seq_o, 0, 0, 0 },
    { 2, Seq_spa, 0, 0, 0 },
    { 2, Seq_xpo, 0, 0, 0 },
    { 2, Seq_apx, 0, 0, 0 },
    { 4, Seq_f_s, 0, 0, 0 },
    { 4, Seq_f_a, 0, 0, 0 },
    { 4, Seq_f_x, 0, 0, 0 },
    { 4, Seq_f_o, 0, 0, 0 },
    { 4, Seq_b_s, 0, 0, 0 },
    { 4, Seq_b_a, 0, 0, 0 },
    { 4, Seq_b_x, 0, 0, 0 },
    { 4, Seq_b_o, 0, 0, 0 },
    { 6, Seq_bf_s, 0, 0, 0 },
    { 6, Seq_bf_a, 0, 0, 0 },
    { 6, Seq_bf_x, 0, 0, 0 },
    { 6, Seq_bf_o, 0, 0, 0 },
    { 6, Seq_bf_spa, 0, 0, 0 },
    { 6, Seq_bf_xpo, 0, 0, 0 },
    { 6, Seq_fb_s, 0, 0, 0 },
    { 6, Seq_fb_a, 0, 0, 0 },
    { 6, Seq_fb_x, 0, 0, 0 },
    { 6, Seq_fb_o, 0, 0, 0 },
    { 6, Seq_fb_spa, 0, 0, 0 },
    { 6, Seq_fb_xpo, 0, 0, 0 },
    { 8, Seq_ff_s, 0, 0, 0 },
    { 8, Seq_ff_a, 0, 0, 0 },
    { 8, Seq_ff_x, 0, 0, 0 },
    { 8, Seq_ff_o, 0, 0, 0 },
    { 8, Seq_ff_spa, 0, 0, 0 },
    { 8, Seq_ff_xpo, 0, 0, 0 },
    { 8, Seq_bb_s, 0, 0, 0 },
    { 8, Seq_bb_a, 0, 0, 0 },
    { 8, Seq_bb_x, 0, 0, 0 },
    { 8, Seq_bb_o, 0, 0, 0 },
    { 8, Seq_bb_spa, 0, 0, 0 },
    { 8, Seq_bb_xpo, 0, 0, 0 },
    { 8, Seq_qcf_s, 0, 0, 0 },
    { 8, Seq_qcf_a, 0, 0, 0 },
    { 8, Seq_qcf_x, 0, 0, 0 },
    { 8, Seq_qcf_o, 0, 0, 0 },
    { 8, Seq_qcf_spa, 0, 0, 0 },
    { 8, Seq_qcf_xpo, 0, 0, 0 },
    { 8, Seq_qcb_s, 0, 0, 0 },
    { 8, Seq_qcb_a, 0, 0, 0 },
    { 8, Seq_qcb_x, 0, 0, 0 },
    { 8, Seq_qcb_o, 0, 0, 0 },
    { 8, Seq_qcb_spa, 0, 0, 0 },
    { 8, Seq_qcb_xpo, 0, 0, 0 },
    { 4, Seq_d_s, 0, 0, 0 },
    { 4, Seq_d_a, 0, 0, 0 },
    { 4, Seq_d_x, 0, 0, 0 },
    { 4, Seq_d_o, 0, 0, 0 },
    { 4, Seq_df_s, 0, 0, 0 },
    { 4, Seq_df_a, 0, 0, 0 },
    { 4, Seq_df_x, 0, 0, 0 },
    { 4, Seq_df_o, 0, 0, 0 },
    { 4, Seq_db_s, 0, 0, 0 },
    { 4, Seq_db_a, 0, 0, 0 },
    { 4, Seq_db_x, 0, 0, 0 },
    { 4, Seq_db_o, 0, 0, 0 },
    { 6, Seq_ws_s, 0, 0, 0 },
    { 6, Seq_ws_a, 0, 0, 0 },
    { 6, Seq_ws_x, 0, 0, 0 },
    { 6, Seq_ws_o, 0, 0, 0 },
    { 10, Seq_sss, 0, 0, 0 },
    { 10, Seq_aaa, 0, 0, 0 },
    { 10, Seq_ooo, 0, 0, 0 },
    { 10, Seq_xxx, 0, 0, 0 },
    { 8, Seq_f_ss, 0, 0, 0 },
    { 8, Seq_f_aa, 0, 0, 0 },
    { 8, Seq_f_xx, 0, 0, 0 },
    { 8, Seq_f_oo, 0, 0, 0 },
    { 12, Seq_ff_ss, 0, 0, 0 },
    { 12, Seq_ff_aa, 0, 0, 0 },
    { 12, Seq_ff_xx, 0, 0, 0 },
    { 12, Seq_ff_oo, 0, 0, 0 }
};

my_AI_Container AI[2];
my_Sequence_Container g_Gen_Seq[2][NUM_GEN_SEQ];      // g_Single_Seq for each of the two players
int g_iTest_Rec_f;                                      // both players are recorded, see Set_Up_AI_Test
AI_DIFF g_Diff_Global;                                  // what the menu has copied: a difficulty
AI_DIFF g_Diff_Stage;                                   // and a stage

/*
================
Get_AI

Returns the buttons that a player presses in this frame. padd are those of the pad; the computer, a sequence or a played recording replace them.
Records them, too, when that is switched on
================
*/
int Get_AI(int iPlayer, int padd)
{
    int iEvent;
    G_Object_Type *object_p = &G_Objects[iPlayer + 1];
    G_Object_Type *opp_p;
    int i;

    if (iPlayer == 0)
    {
        opp_p = &G_Objects[iPlayer + 2];
    }
    else
    {
        opp_p = &G_Objects[iPlayer];
    }

    // L1 ends the recording of both players and writes it
    if ((padd & SCE_PADL1) && g_iTest_Rec_f == 1 && AI[0].Record.iRecord_AI_Sequence_f == 1 && AI[1].Record.iRecord_AI_Sequence_f == 1)
    {
        g_iTest_Rec_f = 0;

        for (i = 0; i < 2; i++)
        {
            Write_AI_Sequence(i, AI[i].Record.iSeq_Write_Index);
            AI_Flag_Manage(i, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);

            AI[i].iAI_On = 0;
        }
    }

    AI[iPlayer].Learn.iAir_Count--;

    if (AI[iPlayer].Learn.iAir_Count <= 0)
    {
        AI[iPlayer].Learn.iAir_Count = 0;
    }

    if (AI[iPlayer].iAI_On == 1)
    {
        padd = 0;

        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS);
        Find_Active_Events(iPlayer, opp_p->object_number - 1, object_p, opp_p);
        iEvent = Choose_Active_Event(iPlayer);
        Choose_AI_Action(iEvent, iPlayer, object_p, opp_p);
        AI_Learn(iPlayer, opp_p->object_number - 1, object_p, opp_p, iEvent);
        func_00106E98(iPlayer, 0);

        if (object_p->current_move == RECOIL_MOVE)
        {
            AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);

            if (opp_p->unblockable_height & 1)
            {
                g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive = 1;
            }
            else
            {
                g_Gen_Seq[iPlayer][SEQ_BLOCK].iActive = 1;
            }
        }
    }

    for (i = 0; i < NUM_OWN_SEQ; i++)
    {
        if (AI[iPlayer].Sequence[i].iActive)
        {
            AI[iPlayer].Current_Seq.iSeq_Id = i;
            AI[iPlayer].Current_Seq.iSeq_Type = SEQ_TYPE_OWN;

            Play_AI_Sequence(&padd, &AI[iPlayer].Sequence[i], iPlayer, object_p);
            break;
        }
    }

    for (i = 0; i < NUM_GEN_SEQ; i++)
    {
        if (g_Gen_Seq[iPlayer][i].iActive)
        {
            AI[iPlayer].Current_Seq.iSeq_Id = i;
            AI[iPlayer].Current_Seq.iSeq_Type = SEQ_TYPE_GENERAL;

            Play_AI_Sequence(&padd, &g_Gen_Seq[iPlayer][i], iPlayer, object_p);
            break;
        }
    }

    if (AI[iPlayer].Record.iRecord_AI_Sequence_f)
    {
        Get_AI_Sequence(padd, iPlayer, object_p);
    }

    if (AI[iPlayer].Record.iTemp_Sequence_f)
    {
        Play_Temp_AI_Sequence(&padd, iPlayer, object_p);
    }

    return padd;
}

/*
================
Get_AI_Sequence

Records the buttons of one player, one number for each frame, and shows a message about it. It waits a second, then for the first button (in practice
mode for SELECT), and ends with L1 (SELECT) or when the record is full
================
*/
void Get_AI_Sequence(int padd, int iPlayer, G_Object_Type *object_p)
{
    char pcText[20];
    char pcTime[4];
    int iPos_x = 100;
    int iPos_y = 400;

    if (AI[iPlayer].Record.iTest_Rec)
    {
        // both players are recorded: begin at once
        AI_Flag_Manage(iPlayer, AI_CLEAR_TEST_REC);
        AI[iPlayer].Record.iRecord_Delay = 60;
        AI[iPlayer].Record.iFirst_Key_f = 1;

        for (int i = 0; i < RECORD_LENGTH; i++)
        {
            AI[iPlayer].Record.pTemp_Sequence[i] = -1;
        }
    }
    else if (AI[iPlayer].Record.iRecord_Delay < 60)
    {
        AI[iPlayer].Record.iRecord_Delay++;
        return;
    }

    if (AI[iPlayer].Record.iFirst_Key_f)
    {
        // when the opponent is recorded, the player holds the other pad
        if ((params2.game_mode == GAME_MODE_PRACTICE && g_Con.iExit_Asap == IGM_EXIT_ASAP_RECORD_OPPONENT
                    && (joypad_data.pad[1 - iPlayer].debounced & SCE_PADselect))
                || (params2.game_mode == GAME_MODE_PRACTICE && g_Con.iExit_Asap != IGM_EXIT_ASAP_RECORD_OPPONENT
                    && (joypad_data.pad[iPlayer].debounced & SCE_PADselect))
                || (params2.game_mode != GAME_MODE_PRACTICE && (joypad_data.pad[iPlayer].debounced & SCE_PADL1)))
        {
            Write_AI_Sequence(iPlayer, AI[iPlayer].Record.iSeq_Write_Index);
            AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);

            if (params2.game_mode == GAME_MODE_PRACTICE && g_Con.iExit_Asap == IGM_EXIT_ASAP_RECORD_OPPONENT)
            {
                g_Con.Practice.Options_Menu.pList_Hor_Id[3].iIndex = 0;
            }

            AI[iPlayer].iAI_On = 0;
            return;
        }
    }

    if (AI[iPlayer].Record.iFirst_Key_f == 0)
    {
        if ((params2.game_mode == GAME_MODE_PRACTICE && (padd & SCE_PADselect)) || (params2.game_mode != GAME_MODE_PRACTICE && padd))
        {
            AI[iPlayer].Record.iFirst_Key_f = 1;

            for (int i = 0; i < RECORD_LENGTH; i++)
            {
                AI[iPlayer].Record.pTemp_Sequence[i] = -1;
            }
        }
        else
        {
            if (params2.game_mode == GAME_MODE_PRACTICE)
            {
                PrintStringCenteredScaled(320, 435, 255, 1, InGame_Text[50], 0.7f, 0.7f);       // "PRESS SELECT TO BEGIN"
            }
            else
            {
                PrintStringCentered(iPos_x, iPos_y, 128, 1, "READY");
            }

            return;
        }
    }
    else
    {
        if (AI[iPlayer].Record.pTemp_Sequence[RECORD_LENGTH - 1] != -1)
        {
            Write_AI_Sequence(iPlayer, AI[iPlayer].Record.iSeq_Write_Index);
            AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);

            if (iPlayer == dummy_player - 1 && params2.game_mode == GAME_MODE_PRACTICE)
            {
                g_Con.Practice.Options_Menu.pList_Hor_Id[3].iIndex = 0;
            }

            AI[iPlayer].iAI_On = 0;
            return;
        }
        else
        {
            if (params2.game_mode == GAME_MODE_PRACTICE)
            {
                if (iPlayer == human_player - 1)
                {
                    g_Con.Practice.iLast_Player_Recorded = IGM_LAST_PL_REC_HUMAN;
                }
                else
                {
                    g_Con.Practice.iLast_Player_Recorded = IGM_LAST_PL_REC_DUMMY;
                }

                PrintStringCenteredScaled(320, 435, 255, 1, InGame_Text[51], 0.7f, 0.7f);       // "PRESS SELECT TO COMPLETE"
            }
            else
            {
                strcpy(pcText, "RECORDING");
                sprintf(pcTime, "%d", AI[iPlayer].Record.iCounter);
                PrintStringCentered(iPos_x, iPos_y, 128, 1, pcText);
                PrintStringCentered(iPos_x + 120, iPos_y, 128, 1, pcTime);
            }

            padd = Flip_AI_Controls(padd, object_p);

            AI[iPlayer].Record.pTemp_Sequence[AI[iPlayer].Record.iCounter] = padd;
            AI[iPlayer].Record.iCounter++;
        }
    }
}

/*
================
Play_AI_Sequence

Puts the buttons of an active sequence into *padd and goes on by one frame. iCount is the place in the list, iSub_Count counts the frames of the
current pair. Behind the last pair every sequence of the player is switched off. L1 stops the sequences of both players when the computer doesn't play
================
*/
void Play_AI_Sequence(int *padd, SEQUENCE *pSeq, int iPlayer, G_Object_Type *object_p)
{
    int iMy_Padd = pSeq->pSequence[pSeq->iCount];

    AI_Flag_Manage(iPlayer, AI_CLEAR_LAST_COMP_SEQ);

    if ((*padd & SCE_PADL1) && AI[iPlayer].iAI_On == 0)
    {
        AI_Flag_Manage(0, AI_CLEAR_SEQUENCES);
        AI_Flag_Manage(1, AI_CLEAR_SEQUENCES);

        return;
    }

    if (pSeq->iCount == 0)
    {
        iMy_Padd = Flip_AI_Controls(iMy_Padd, object_p);

        *padd = iMy_Padd;
        pSeq->iCount++;
    }
    else
    {
        // from here on iCount stands on the number of frames, so iMy_Padd is that number at first
        if (pSeq->iSub_Count == iMy_Padd - 1)
        {
            pSeq->iCount++;

            if (pSeq->iCount >= pSeq->iSize)
            {
                iMy_Padd = pSeq->pSequence[pSeq->iCount - 2];
                iMy_Padd = Flip_AI_Controls(iMy_Padd, object_p);
                *padd = iMy_Padd;

                AI[iPlayer].Last_Comp_Seq.iSeq_Id = AI[iPlayer].Current_Seq.iSeq_Id;
                AI[iPlayer].Last_Comp_Seq.iSeq_Type = AI[iPlayer].Current_Seq.iSeq_Type;

                AI_Flag_Manage(iPlayer, AI_CLEAR_SEQUENCES | AI_CLEAR_PREV_SEQ);
                return;
            }
            else
            {
                iMy_Padd = Flip_AI_Controls(pSeq->pSequence[pSeq->iCount], object_p);

                *padd = iMy_Padd;
                pSeq->iCount++;
                pSeq->iSub_Count = 0;
                return;
            }
        }
        else
        {
            iMy_Padd = pSeq->pSequence[pSeq->iCount - 1];

            iMy_Padd = Flip_AI_Controls(iMy_Padd, object_p);

            *padd = iMy_Padd;

            pSeq->iSub_Count++;
        }
    }
}

/*
================
Play_Temp_AI_Sequence

Puts the next frame of the recording into *padd. It ends with the recording, or with L1, in practice mode SELECT. Practice mode can repeat it
================
*/
void Play_Temp_AI_Sequence(int *padd, int iPlayer, G_Object_Type *object_p)
{
    int iMy_Padd;

    if ((params2.game_mode == GAME_MODE_PRACTICE && g_Con.Practice.iLast_Player_Recorded == IGM_LAST_PL_REC_DUMMY
                && (joypad_data.pad[human_player - 1].debounced & SCE_PADselect))
            || (params2.game_mode == GAME_MODE_PRACTICE && g_Con.Practice.iLast_Player_Recorded != IGM_LAST_PL_REC_DUMMY && (*padd & SCE_PADselect))
            || (params2.game_mode != GAME_MODE_PRACTICE && (*padd & SCE_PADL1)))
    {
        if (params2.game_mode == GAME_MODE_PRACTICE && iPlayer == dummy_player - 1)
        {
            g_Con.Practice.Options_Menu.pList_Hor_Id[3].iIndex = 0;
        }

        AI_Flag_Manage(0, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
        AI_Flag_Manage(1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
        return;
    }

    // BUG: reads the place behind the end before the counter is checked
    iMy_Padd = AI[iPlayer].Record.pTemp_Sequence[AI[iPlayer].Record.iTemp_Seq_Counter];

    if (AI[iPlayer].Record.iTemp_Seq_Counter >= RECORD_LENGTH || iMy_Padd == -1)
    {
        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);

        if (params2.game_mode == GAME_MODE_PRACTICE)
        {
            if (g_Con.iExit_Asap == IGM_EXIT_ASAP_RECORD_PLAY_REPEAT)
            {
                if (g_Con.Practice.iLast_Player_Recorded == IGM_LAST_PL_REC_DUMMY)
                {
                    AI_Flag_Manage(dummy_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                    AI[dummy_player - 1].Record.iTemp_Sequence_f = 1;
                }
                else
                {
                    AI_Flag_Manage(human_player - 1, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                    AI[human_player - 1].Record.iTemp_Sequence_f = 1;
                }
            }
            else
            {
                if (iPlayer == dummy_player - 1)
                {
                    g_Con.Practice.Options_Menu.pList_Hor_Id[3].iIndex = 0;
                }
            }
        }
        return;
    }
    else
    {
        iMy_Padd = Flip_AI_Controls(iMy_Padd, object_p);

        *padd = iMy_Padd;

        AI[iPlayer].Record.iTemp_Seq_Counter++;
    }

    if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        PrintStringCenteredScaled(320, 435, 255, 1, InGame_Text[52], 0.7f, 0.7f);       // "PRESS SELECT TO STOP"
    }
}

/*
================
Write_AI_Sequence

Writes the recording to the developers' computer as sequence iSeq of the player's character. Not in practice mode
================
*/
void Write_AI_Sequence(int iPlayer, int iSeq)
{
    char pcTemp[256];
    int pFile;

    if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        return;
    }

    strcpy(pcTemp, "host0:");
    strcat(pcTemp, "..\\common\\AI\\AI_Seq\\");
    strcat(pcTemp, pcAI_Char_Name[G_Objects[iPlayer + 1].character_type]);
    strcat(pcTemp, pcFileName[iSeq]);

    pFile = sceOpen(pcTemp, SCE_RDWR | SCE_CREAT);

    if (pFile < 0)
    {
        return;
    }

    sceWrite(pFile, AI[iPlayer].Record.pTemp_Sequence, sizeof(AI[iPlayer].Record.pTemp_Sequence));

    sceClose(pFile);
}

/*
================
Load_AI_Data

Takes over the computer's part of a character's file. pData holds, one behind the other: the difficulties, which g_AI_Diff replaces at once,
a number and the nodes for the character's own sequences, a number and the nodes for the general ones, and the 20 sequences, each with its list
behind it. Nodes and lists stay where they are, so the file has to stay in memory. Also makes the general sequences of both players anew
================
*/
void Load_AI_Data(int iPlayer, char *pData)
{
    memcpy(AI[iPlayer].Diff, pData, sizeof(AI[iPlayer].Diff));
    pData += sizeof(AI[iPlayer].Diff);

    for (int i = 0; i < 13; i++)
    {
        memcpy(&AI[iPlayer].Diff[i], &g_AI_Diff[i], sizeof(AI_DIFF));
    }

    memcpy(&AI[iPlayer].Set_Seq.Sp_Size, pData, sizeof(AI[iPlayer].Set_Seq.Sp_Size));
    pData += sizeof(AI[iPlayer].Set_Seq.Sp_Size);

    AI[iPlayer].Set_Seq.Specific = (SET_SEQUENCE_NODES *) pData;
    pData += AI[iPlayer].Set_Seq.Sp_Size * sizeof(SET_SEQUENCE_NODES);

    memcpy(&AI[iPlayer].Set_Seq.Gn_Size, pData, sizeof(AI[iPlayer].Set_Seq.Gn_Size));
    pData += sizeof(AI[iPlayer].Set_Seq.Gn_Size);

    AI[iPlayer].Set_Seq.General = (SET_SEQUENCE_NODES *) pData;
    pData += AI[iPlayer].Set_Seq.Gn_Size * sizeof(SET_SEQUENCE_NODES);

    for (int i = 0; i < NUM_OWN_SEQ; i++)
    {
        memcpy(&AI[iPlayer].Sequence[i], pData, sizeof(AI[iPlayer].Sequence[i]));
        pData += sizeof(AI[iPlayer].Sequence[i]);

        AI[iPlayer].Sequence[i].pSequence = (int *) pData;
        pData += AI[iPlayer].Sequence[i].iSize * sizeof(int);
    }

    for (int k = 0; k < 2; k++)
    {
        for (int j = 0; j < NUM_GEN_SEQ; j++)
        {
            g_Gen_Seq[k][j].iSize = g_Single_Seq[j].iSize;
            g_Gen_Seq[k][j].iActive = g_Single_Seq[j].iActive;
            g_Gen_Seq[k][j].iCount = g_Single_Seq[j].iCount;
            g_Gen_Seq[k][j].iSub_Count = g_Single_Seq[j].iSub_Count;
            g_Gen_Seq[k][j].pSequence = g_Single_Seq[j].pSequence;
        }
    }
}

/*
================
Menu_New_AI

The debug menu of the computer's player. Up to line 6: the player, the computer on or off, a sequence to record (cross) or to play (circle), a test
(cross), and a difficulty or stage to change: cross copies it, circle pastes it, and lines 8 to 16 with its values appear. Each group of values stands
in one line; circle goes on to the next of them. Changes them only in memory until line 16 writes the file. Returns 0 when the menu is left, 1 when
the game has to go on at once, because something was started
================
*/
int Menu_New_AI()
{
    int y;
    int line;
    int iInc;
    int iPadd;
    int iLast_Index = 0;
    char stringBuffer[60];
    static int iWrap = 6;
    static int index = 0;
    static int iPlayer = 0;
    char *pcYes_No[2] = { "OFF", "ON" };

    for (;;)
    {
        iLast_Index = index;

        if (menu_general(&index, &iInc, &iPadd, NULL))
        {
            return 0;
        }

        // an empty line is passed over
        if (index == 1)
        {
            if (iLast_Index == 0)
            {
                index++;
            }
            if (iLast_Index == 2)
            {
                index--;
            }
        }
        else if (index == 5)
        {
            if (iLast_Index == 4)
            {
                index++;
            }
            if (iLast_Index == 6)
            {
                index--;
            }
        }
        else if (index == 7)
        {
            if (iLast_Index == 6)
            {
                index++;
            }
            if (iLast_Index == 8)
            {
                index--;
            }
        }
        else if (index == 14)
        {
            if (iLast_Index == 13)
            {
                index++;
            }
            if (iLast_Index == 15)
            {
                index--;
            }
        }

        // behind the last line comes the first one, and the other way round; the same with all values below
        index = WRAP(index, 0, iWrap);

        switch (index)
        {
        case 0:
            iPlayer += iInc;
            iPlayer = WRAP(iPlayer, 0, 1);
            break;
        case 1:
            break;
        case 2:
            AI[iPlayer].iAI_On += iInc;
            AI[iPlayer].iAI_On = WRAP(AI[iPlayer].iAI_On, 0, 1);

            if (AI[iPlayer].iAI_On)
            {
                AI_Flag_Manage(iPlayer, AI_CLEAR_SEQUENCES);
                G_Objects[iPlayer + 1].human_f = 0;
            }
            else
            {
                G_Objects[iPlayer + 1].human_f = 1;
            }

            break;
        case 3:
            // iSeq_Index: 0 off, 1 the recording, from 2 on the character's own sequences
            if (iPadd & SCE_PADRdown)
            {
                if (AI[iPlayer].Record.iSeq_Index >= 2)
                {
                    AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                    AI[iPlayer].Record.iRecord_AI_Sequence_f = 1;

                    AI[iPlayer].Record.iSeq_Write_Index = AI[iPlayer].Record.iSeq_Index - 2;

                    while (joypad_data.pad[0].raw)
                    {
                        UpdatePadInfo();
                    }

                    return 1;
                }
                else if (AI[iPlayer].Record.iSeq_Index == 1)
                {
                    AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                    AI[iPlayer].Record.iTemp_Sequence_f = 1;

                    while (joypad_data.pad[0].raw)
                    {
                        UpdatePadInfo();
                    }

                    return 1;
                }

                break;
            }
            else if (iPadd & SCE_PADRright)
            {
                if (AI[iPlayer].Record.iSeq_Index >= 2)
                {
                    AI_Flag_Manage(iPlayer, AI_CLEAR_SEQUENCES);
                    AI[iPlayer].Sequence[AI[iPlayer].Record.iSeq_Index - 2].iActive = 1;

                    while (joypad_data.pad[0].raw)
                    {
                        UpdatePadInfo();
                    }

                    return 1;
                }
            }
            else
            {
                AI[iPlayer].Record.iSeq_Index += iInc;
                AI[iPlayer].Record.iSeq_Index = WRAP(AI[iPlayer].Record.iSeq_Index, 0, 21);
                break;
            }
            break;
        case 4:
            {
                if (iPadd & SCE_PADRdown)
                {
                    switch (AI[iPlayer].iTest)
                    {
                    case 0:
                        break;
                    case 1:
                        // records the computer against itself
                        Set_Up_AI_Test(1, 1);
                        return 1;
                    case 2:
                        // records a human against the computer; the human is the player of line 0
                        if (iPlayer == 0)
                        {
                            Set_Up_AI_Test(0, 1);
                        }
                        else
                        {
                            Set_Up_AI_Test(1, 0);
                        }

                        return 1;
                    case 3:
                        // records two humans
                        Set_Up_AI_Test(0, 0);

                        return 1;
                    case 4:
                        // plays the files that such a recording has written
                        {
                            while (joypad_data.pad[0].raw)
                            {
                                UpdatePadInfo();
                            }

                            gpGamePhysic->ResetBrokenObjects();

                            SetCharacterPositions(1);

                            for (int i = 0; i < 2; i++)
                            {
                                AI_Flag_Manage(i, AI_CLEAR_SEQUENCES);

                                if (i == 0)
                                {
                                    AI[i].Sequence[0].iActive = 1;

                                    G_Objects[i + 1].flipped_f = 0;
                                }
                                else
                                {
                                    AI[i].Sequence[1].iActive = 1;

                                    G_Objects[i + 1].flipped_f = 1;
                                }
                            }

                            return 1;
                        }
                    case 5:
                        // plays the recording itself
                        {
                            for (int j = 0; j < 2; j++)
                            {
                                AI_Flag_Manage(j, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
                                AI[j].Record.iTemp_Sequence_f = 1;

                                if (j == 0)
                                {
                                    G_Objects[j + 1].flipped_f = 0;
                                }
                                else
                                {
                                    G_Objects[j + 1].flipped_f = 1;
                                }
                            }

                            while (joypad_data.pad[0].raw)
                            {
                                UpdatePadInfo();
                            }

                            gpGamePhysic->ResetBrokenObjects();

                            SetCharacterPositions(1);

                            return 1;
                        }
                    default:
                        break;
                    }
                }
                else
                {
                    AI[iPlayer].iTest += iInc;
                    AI[iPlayer].iTest = WRAP(AI[iPlayer].iTest, 0, 5);
                    break;
                }
            }
            // fall through
        case 5:
            break;
        case 6:
            AI[iPlayer].iDiff_Menu += iInc;
            AI[iPlayer].iDiff_Menu = WRAP(AI[iPlayer].iDiff_Menu, 0, 13);

            if (AI[iPlayer].iDiff_Menu)
            {
                iWrap = 16;
            }
            else
            {
                iWrap = 6;
            }

            if (AI[iPlayer].iDiff_Menu)
            {
                if (iPadd & SCE_PADRdown)
                {
                    if (AI[iPlayer].iDiff_Menu < 4)
                    {
                        memcpy(&g_Diff_Global, &AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1], sizeof(g_Diff_Global));
                    }
                    else
                    {
                        memcpy(&g_Diff_Stage, &AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1], sizeof(g_Diff_Stage));
                    }
                }

                if (iPadd & SCE_PADRright)
                {
                    if (AI[iPlayer].iDiff_Menu < 4)
                    {
                        memcpy(&AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1], &g_Diff_Global,
                                sizeof(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1]));
                    }
                    else
                    {
                        memcpy(&AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1], &g_Diff_Stage,
                                sizeof(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1]));
                    }
                }
            }

            break;
        case 7:
            break;
        case 8:
            if (iPadd & SCE_PADRright)
            {
                if (AI[iPlayer].Diff_Tune_Menu.iDefen_Menu < 3)
                {
                    AI[iPlayer].Diff_Tune_Menu.iDefen_Menu++;
                }
                else
                {
                    AI[iPlayer].Diff_Tune_Menu.iDefen_Menu = 0;
                }
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iDefen_Menu)
            {
            case 0:
                break;
            case 1:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Block += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Block =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Block, -100, 100);
                break;
            case 2:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Counter += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Counter =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Counter, -100, 100);
                break;
            case 3:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Sp_counter += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Sp_counter =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Sp_counter, -100, 100);
                break;
            default:
                break;
            }
            break;
        case 9:
            if (iPadd & SCE_PADRright)
            {
                if (AI[iPlayer].Diff_Tune_Menu.iThrow_Menu <= 0)
                {
                    AI[iPlayer].Diff_Tune_Menu.iThrow_Menu++;
                }
                else
                {
                    AI[iPlayer].Diff_Tune_Menu.iThrow_Menu = 0;
                }
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iThrow_Menu)
            {
            case 0:
                break;
            case 1:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iThrow_Basic += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iThrow_Basic =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iThrow_Basic, -100, 100);
                break;
            default:
                break;
            }

            break;
        case 10:
            if (iPadd & SCE_PADRright)
            {
                if (AI[iPlayer].Diff_Tune_Menu.iNavig_Menu < 6)
                {
                    AI[iPlayer].Diff_Tune_Menu.iNavig_Menu++;
                }
                else
                {
                    AI[iPlayer].Diff_Tune_Menu.iNavig_Menu = 0;
                }
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iNavig_Menu)
            {
            case 0:
                break;
            case 1:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Jump += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Jump = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Jump, -100, 100);
                break;
            case 2:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Walk += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Walk = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Walk, -100, 100);
                break;
            case 3:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Dash += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Dash = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Dash, -100, 100);
                break;
            case 4:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Step += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Step = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Step, -100, 100);
                break;
            case 5:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Fly += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Fly = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Fly, -100, 100);
                break;
            case 6:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Fly_Ex += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Fly_Ex =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Fly_Ex, -100, 100);
                break;
            default:
                break;
            }
            break;
        case 11:
            if (iPadd & SCE_PADRright)
            {
                if (AI[iPlayer].Diff_Tune_Menu.iAttac_Menu < 4)
                {
                    AI[iPlayer].Diff_Tune_Menu.iAttac_Menu++;
                }
                else
                {
                    AI[iPlayer].Diff_Tune_Menu.iAttac_Menu = 0;
                }
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iAttac_Menu)
            {
            case 0:
                break;
            case 1:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Basic += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Basic =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Basic, -100, 100);
                break;
            case 2:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Misc += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Misc = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Misc, -100, 100);
                break;
            case 3:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Special1 += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Special1 =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Special1, -100, 100);
                break;
            case 4:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Special2 += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Special2 =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Special2, -100, 100);
                break;
            default:
                break;
            }

            break;
        case 12:
            if (iPadd & SCE_PADRright)
            {
                if (AI[iPlayer].Diff_Tune_Menu.iSuper_Menu < 4)
                {
                    AI[iPlayer].Diff_Tune_Menu.iSuper_Menu++;
                }
                else
                {
                    AI[iPlayer].Diff_Tune_Menu.iSuper_Menu = 0;
                }
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iSuper_Menu)
            {
            case 0:
                break;
            case 1:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper1 += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper1 = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper1, -100, 100);
                break;
            case 2:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper2 += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper2 = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper2, -100, 100);
                break;
            case 3:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper3 += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper3 = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper3, -100, 100);
                break;
            case 4:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper4 += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper4 = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper4, -100, 100);
                break;
            default:
                break;
            }

            break;
        case 13:
            if (iPadd & SCE_PADRright)
            {
                if (AI[iPlayer].Diff_Tune_Menu.iCombo_Menu < 5)
                {
                    AI[iPlayer].Diff_Tune_Menu.iCombo_Menu++;
                }
                else
                {
                    AI[iPlayer].Diff_Tune_Menu.iCombo_Menu = 0;
                }
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iCombo_Menu)
            {
            case 0:
                break;
            case 1:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Two += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Two = WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Two, -100, 100);
                break;
            case 2:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Three += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Three =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Three, -100, 100);
                break;
            case 3:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Four_Plus += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Four_Plus =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Four_Plus, -100, 100);
                break;
            case 4:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_One_Air += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_One_Air =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_One_Air, -100, 100);
                break;
            case 5:
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Two_Plus_Air += iInc;
                AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Two_Plus_Air =
                        WRAP(AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Two_Plus_Air, -100, 100);
                break;
            default:
                break;
            }
            break;
        case 14:
            break;
        case 15:
            if (iPadd & SCE_PADRdown)
            {
                if (AI[iPlayer].iDiff_Menu < 4)
                {
                    AI[iPlayer].iActive_Diff = AI[iPlayer].iDiff_Menu - 1;
                }
                else
                {
                    AI[iPlayer].iActive_Level = AI[iPlayer].iDiff_Menu - 1;
                }
            }

            break;
        case 16:
            if (iPadd & SCE_PADRdown)
            {
                Write_AI_Diff(iPlayer, &AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1], AI[iPlayer].iDiff_Menu - 1);
            }
            break;
        }

        tgtStart_Draw();
        y = 80;
        line = 0;
        PrintString(16, 40, 100, 1, "           New AI Menu");

        // every line is drawn in the same way: brighter and with a ">" in front when it is the chosen one
        if (iPlayer == 0)
        {
            MENU_LINE((stringBuffer, "   %s      PLAYER 1", character_text[G_Objects[iPlayer + 1].character_type]));
        }
        else
        {
            MENU_LINE((stringBuffer, "   %s      PLAYER 2", character_text[G_Objects[iPlayer + 1].character_type]));
        }
        MENU_LINE((stringBuffer, "%s", ""));
        MENU_LINE((stringBuffer, "   AI              %s", pcYes_No[AI[iPlayer].iAI_On]));

        if (AI[iPlayer].Record.iSeq_Index >= 2)
        {
            MENU_LINE((stringBuffer, "   SEQUENCE    %d", AI[iPlayer].Record.iSeq_Index - 2));
        }
        else if (AI[iPlayer].Record.iSeq_Index == 1)
        {
            MENU_LINE((stringBuffer, "   SEQUENCE    %s", "PLAY"));
        }
        else if (AI[iPlayer].Record.iSeq_Index == 0)
        {
            MENU_LINE((stringBuffer, "   SEQUENCE    %s", "OFF"));
        }

        switch (AI[iPlayer].iTest)
        {
        case 0:
            MENU_LINE((stringBuffer, "   TEST           %s", "OFF"));
            break;
        case 1:
            MENU_LINE((stringBuffer, "   TEST           %s", "RECORD AI VS AI"));
            break;
        case 2:
            MENU_LINE((stringBuffer, "   TEST           %s", "RECORD HUM VS AI"));
            break;
        case 3:
            MENU_LINE((stringBuffer, "   TEST           %s", "RECORD HUM VS HUM"));
            break;
        case 4:
            MENU_LINE((stringBuffer, "   TEST           %s", "PLAY STORED"));
            break;
        case 5:
            MENU_LINE((stringBuffer, "   TEST           %s", "PLAY TEMP"));
            break;
        default:
            break;
        }
        MENU_LINE((stringBuffer, "%s", ""));
        switch (AI[iPlayer].iDiff_Menu)
        {
        case 0:
            MENU_LINE((stringBuffer, "         DIFFICULTY %s", ""));
            break;
        case 1:
            MENU_LINE((stringBuffer, "            EASY%s", ""));
            break;
        case 2:
            MENU_LINE((stringBuffer, "            MEDIUM%s", ""));
            break;
        case 3:
            MENU_LINE((stringBuffer, "            HARD%s", ""));
            break;
        case 4:
            MENU_LINE((stringBuffer, "            STAGE 1%s", ""));
            break;
        case 5:
            MENU_LINE((stringBuffer, "            STAGE 2%s", ""));
            break;
        case 6:
            MENU_LINE((stringBuffer, "            STAGE 3%s", ""));
            break;
        case 7:
            MENU_LINE((stringBuffer, "            STAGE 4%s", ""));
            break;
        case 8:
            MENU_LINE((stringBuffer, "            STAGE 5%s", ""));
            break;
        case 9:
            MENU_LINE((stringBuffer, "            STAGE 6%s", ""));
            break;
        case 10:
            MENU_LINE((stringBuffer, "            STAGE 7%s", ""));
            break;
        case 11:
            MENU_LINE((stringBuffer, "            STAGE 8%s", ""));
            break;
        case 12:
            MENU_LINE((stringBuffer, "            STAGE 9%s", ""));
            break;
        case 13:
            MENU_LINE((stringBuffer, "            STAGE 10%s", ""));
            break;
        default:
            break;
        }

        if (AI[iPlayer].iDiff_Menu)
        {
            MENU_LINE((stringBuffer, "%s", ""));

            switch (AI[iPlayer].Diff_Tune_Menu.iDefen_Menu)
            {
            case 0:
                MENU_LINE((stringBuffer, "   DEFEN %s", ""));
                break;
            case 1:
                MENU_LINE((stringBuffer, "   DEFEN BLOCK %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Block));
                break;
            case 2:
                MENU_LINE((stringBuffer, "   DEFEN COUNTER %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Counter));
                break;
            case 3:
                MENU_LINE((stringBuffer, "   DEFEN SP COUNTER %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iDefen_Sp_counter));
                break;
            default:
                break;
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iThrow_Menu)
            {
            case 0:
                MENU_LINE((stringBuffer, "   THROW %s", ""));
                break;
            case 1:
                MENU_LINE((stringBuffer, "   THROW BASIC %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iThrow_Basic));
                break;
            default:
                break;
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iNavig_Menu)
            {
            case 0:
                MENU_LINE((stringBuffer, "   NAVIG     %s", ""));
                break;
            case 1:
                MENU_LINE((stringBuffer, "   NAVIG JUMP %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Jump));
                break;
            case 2:
                MENU_LINE((stringBuffer, "   NAVIG WALK %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Walk));
                break;
            case 3:
                MENU_LINE((stringBuffer, "   NAVIG DASH %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Dash));
                break;
            case 4:
                MENU_LINE((stringBuffer, "   NAVIG STEP %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Step));
                break;
            case 5:
                MENU_LINE((stringBuffer, "   NAVIG FLY %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Fly));
                break;
            case 6:
                MENU_LINE((stringBuffer, "   NAVIG FLY EXIT %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iNavig_Fly_Ex));
                break;
            default:
                break;
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iAttac_Menu)
            {
            case 0:
                MENU_LINE((stringBuffer, "   ATTAC     %s", ""));
                break;
            case 1:
                MENU_LINE((stringBuffer, "   ATTAC BASIC %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Basic));
                break;
            case 2:
                MENU_LINE((stringBuffer, "   ATTAC MISC %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Misc));
                break;
            case 3:
                MENU_LINE((stringBuffer, "   ATTAC SPECIAL ONE %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Special1));
                break;
            case 4:
                MENU_LINE((stringBuffer, "   ATTAC SPCIAL TWO %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iAttac_Special2));
                break;
            default:
                break;
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iSuper_Menu)
            {
            case 0:
                MENU_LINE((stringBuffer, "   SUPER     %s", ""));
                break;
            case 1:
                MENU_LINE((stringBuffer, "   SUPER ONE %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper1));
                break;
            case 2:
                MENU_LINE((stringBuffer, "   SUPER TWO %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper2));
                break;
            case 3:
                MENU_LINE((stringBuffer, "   SUPER THREE %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper3));
                break;
            case 4:
                MENU_LINE((stringBuffer, "   SUPER FOUR %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iSuper4));
                break;
            default:
                break;
            }

            switch (AI[iPlayer].Diff_Tune_Menu.iCombo_Menu)
            {
            case 0:
                MENU_LINE((stringBuffer, "   COMBO     %s", ""));
                break;
            case 1:
                MENU_LINE((stringBuffer, "   COMBO TWO %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Two));
                break;
            case 2:
                MENU_LINE((stringBuffer, "   COMBO THREE %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Three));
                break;
            case 3:
                MENU_LINE((stringBuffer, "   COMBO FOUR PLUS %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Four_Plus));
                break;
            case 4:
                MENU_LINE((stringBuffer, "   COMBO ONE AIR %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_One_Air));
                break;
            case 5:
                MENU_LINE((stringBuffer, "   COMBO TWO PLUS AIR %d", AI[iPlayer].Diff[AI[iPlayer].iDiff_Menu - 1].iCombo_Two_Plus_Air));
                break;
            default:
                break;
            }
            MENU_LINE((stringBuffer, "%s", ""));

            if (AI[iPlayer].iDiff_Menu - 1 == AI[iPlayer].iActive_Level
                    || AI[iPlayer].iDiff_Menu - 1 == AI[iPlayer].iActive_Diff)
            {
                MENU_LINE((stringBuffer, "   ACTIVE        %s", "YES"));
            }
            else
            {
                MENU_LINE((stringBuffer, "   ACTIVE        %s", "NO"));
            }
            MENU_LINE((stringBuffer, "   WRITE%s", ""));
        }

        tgtEnd_Draw();
    }

    return 0;
}

/*
================
Flip_AI_Controls

Exchanges left and right when the character faces to the left (guess: bit 0 of move_direction), because sequences and recordings are kept as for one
that faces to the right. Not during SMI_MOVE, whose directions are pressed as they are shown
================
*/
int Flip_AI_Controls(int iPadd, G_Object_Type *object_p)
{
    int iTemp_Padd = iPadd;

    if ((object_p->move_direction & 1) && object_p->animation_info.current_animation != moves_to_anims[object_p->character_type][SMI_MOVE])
    {
        if (iTemp_Padd & SCE_PADLright)
        {
            iPadd ^= SCE_PADLright;
            iPadd |= SCE_PADLleft;
        }

        if (iTemp_Padd & SCE_PADLleft)
        {
            iPadd ^= SCE_PADLleft;
            iPadd |= SCE_PADLright;
        }
    }

    return iPadd;
}

int g_iSeperation = 0;                                  // our name; how far the two fighters are from each other

/*
================
Find_Active_Events

Notes in Event_f what goes on for the player's character, so that the sequences of its file can be chosen by it. "Near" is closer than 700, "far" more
than 1400, and most events come in the three distances:
1 the character is hit; 2 the opponent lies on the ground, 3 the character does; 4 it gets up and the opponent attacks;
5 to 7 both fly, 8 to 10 the character flies, 11 to 13 the opponent does; 14 to 19 the same for being in the air, 20 to 22 for the opponent;
23 the opponent is in STORM_K05_MISC_ANIM; 24 the opponent is stunned; 25 a weapon has missed; 26 to 28 the opponent's attack is over, but not its
animation; 29 and 30 an attack from afar begins, with attacking_part 16 (guess: a projectile), 31 and 32 one with a weapon, 17; 33 to 35 the opponent
attacks or throws; 36 to 38 nothing but the distance; 39 always
================
*/
void Find_Active_Events(int iPlayer, int iOpp, G_Object_Type *object_p, G_Object_Type *opp_p)
{
    float x;                                                // our name; where the character's hips are
    float z;                                                // our name

    if (object_p->current_move == RECOIL_MOVE)
    {
        AI[iPlayer].Event.Event_f[EVENT_RECOIL] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    Check_For_Active_Seq(iPlayer);

    if (object_p->current_move == THROW_MOVE || object_p->current_move == THROW_MISS_MOVE || object_p->current_move == TECH_ROLLB_MOVE
            || object_p->current_move == TECH_ROLLF_MOVE || object_p->animation_info.current_animation == SHARED_SA60_RLL_ANIM
            || object_p->animation_info.current_animation == SHARED_SA70_RLR_ANIM
            || (anim_p_info[object_p->animation_info.current_animation]->hit_off_frame && !object_p->break_out_f) || object_p->blocking_count)
    {
        // throwing, rolling, attacking or blocking: nothing else counts now
        return;
    }

    tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[iPlayer][0], 0, 0, 0);
    x = tsobject.x;
    z = tsobject.z;
    tgtGet_Sub_Object_Position(opp_p, &tsobject, body_part[iOpp][0], 0, 0, 0);

    g_iSeperation = (int) Distance_2D(x, z, tsobject.x, tsobject.z);

    // What the opponent does in the air is minded only for some time after a hit there
    if (AI[iPlayer].Learn.iAir_Count)
    {
        if (g_iSeperation < NEAR_DISTANCE && (opp_p->state & STATE_FLYING))
        {
            AI[iPlayer].Event.Event_f[11] = 1;
            AI[iPlayer].Event.Active_Count++;
        }

        if (g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE && (opp_p->state & STATE_FLYING))
        {
            AI[iPlayer].Event.Event_f[12] = 1;
            AI[iPlayer].Event.Active_Count++;
        }

        if (g_iSeperation > FAR_DISTANCE && (opp_p->state & STATE_FLYING))
        {
            AI[iPlayer].Event.Event_f[13] = 1;
            AI[iPlayer].Event.Active_Count++;
        }

        if ((opp_p->state & STATE_IN_AIR) && g_iSeperation < NEAR_DISTANCE)
        {
            AI[iPlayer].Event.Event_f[20] = 1;
            AI[iPlayer].Event.Active_Count++;
        }

        if ((opp_p->state & STATE_IN_AIR) && g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE)
        {
            AI[iPlayer].Event.Event_f[21] = 1;
            AI[iPlayer].Event.Active_Count++;
        }

        if ((opp_p->state & STATE_IN_AIR) && g_iSeperation > FAR_DISTANCE)
        {
            AI[iPlayer].Event.Event_f[22] = 1;
            AI[iPlayer].Event.Active_Count++;
        }
    }

    if (anim_p_info[opp_p->animation_info.current_animation]->attacking_part == 17 && Sort_Weapon_Part(opp_p) && g_iSeperation > FAR_DISTANCE
            && !(object_p->state & STATE_IN_AIR)
            && opp_p->animation_info.frame < anim_p_info[opp_p->animation_info.current_animation]->hit_on_frame)
    {
        AI[iPlayer].Event.Event_f[31] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (anim_p_info[opp_p->animation_info.current_animation]->attacking_part == 17 && Sort_Weapon_Part(opp_p) && g_iSeperation > FAR_DISTANCE
            && !(object_p->state & STATE_IN_AIR)
            && anim_p_info[opp_p->animation_info.current_animation]->hit_on_frame + 2 < opp_p->animation_info.frame)
    {
        AI[iPlayer].Event.Event_f[25] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (anim_p_info[opp_p->animation_info.current_animation]->attacking_part == 17 && Sort_Weapon_Part(opp_p) && g_iSeperation > NEAR_DISTANCE
            && g_iSeperation < FAR_DISTANCE
            && !(object_p->state & STATE_IN_AIR) && opp_p->animation_info.frame < anim_p_info[opp_p->animation_info.current_animation]->hit_on_frame)
    {
        AI[iPlayer].Event.Event_f[32] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (opp_p->animation_info.current_animation == STORM_K05_MISC_ANIM && g_iSeperation > NEAR_DISTANCE && !(object_p->state & STATE_IN_AIR))
    {
        AI[iPlayer].Event.Event_f[23] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((opp_p->state & STATE_STUNNED) && !(object_p->state & STATE_IN_AIR))
    {
        AI[iPlayer].Event.Event_f[24] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (anim_p_info[opp_p->animation_info.current_animation]->attacking_part == 16 && g_iSeperation > FAR_DISTANCE
            && !(object_p->state & STATE_IN_AIR)
            && opp_p->animation_info.frame < anim_p_info[opp_p->animation_info.current_animation]->hit_on_frame)
    {
        AI[iPlayer].Event.Event_f[29] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (anim_p_info[opp_p->animation_info.current_animation]->attacking_part == 16 && g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE
            && !(object_p->state & STATE_IN_AIR)
            && opp_p->animation_info.frame < anim_p_info[opp_p->animation_info.current_animation]->hit_on_frame)
    {
        AI[iPlayer].Event.Event_f[30] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (opp_p->current_move == ATTACK_MOVE)
    {
        AI[iPlayer].Event.Event_f[35] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (opp_p->current_move == ATTACK_MOVE && g_iSeperation < NEAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[33] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((opp_p->current_move == THROW_MISS_MOVE || opp_p->current_move == THROW_MOVE) && g_iSeperation < NEAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[34] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation < NEAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[36] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[37] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation > FAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[38] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    // the next three: the blow of the attack has been over for more than 12 frames
    if (g_iSeperation < NEAR_DISTANCE && opp_p->current_move == ATTACK_MOVE
            && anim_p_info[opp_p->animation_info.current_animation]->hit_off_frame < opp_p->animation_info.frame - 12)
    {
        AI[iPlayer].Event.Event_f[26] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE && opp_p->current_move == ATTACK_MOVE
            && anim_p_info[opp_p->animation_info.current_animation]->hit_off_frame < opp_p->animation_info.frame - 12)
    {
        AI[iPlayer].Event.Event_f[27] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation > FAR_DISTANCE && opp_p->current_move == ATTACK_MOVE
            && anim_p_info[opp_p->animation_info.current_animation]->hit_off_frame < opp_p->animation_info.frame - 12)
    {
        AI[iPlayer].Event.Event_f[28] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((object_p->state & STATE_IN_AIR) && (opp_p->state & STATE_IN_AIR) && g_iSeperation < NEAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[14] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((object_p->state & STATE_IN_AIR) && (opp_p->state & STATE_IN_AIR) && g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[15] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((object_p->state & STATE_IN_AIR) && (opp_p->state & STATE_IN_AIR) && g_iSeperation > FAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[16] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((object_p->state & STATE_IN_AIR) && g_iSeperation < NEAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[17] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((object_p->state & STATE_IN_AIR) && g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[18] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((object_p->state & STATE_IN_AIR) && g_iSeperation > FAR_DISTANCE)
    {
        AI[iPlayer].Event.Event_f[19] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (object_p->current_move == FALL_MOVE || object_p->current_move == LAND_MOVE || object_p->current_move == LIE_MOVE
            || object_p->animation_info.current_animation == SHARED_SB00_BNC_ANIM
            || object_p->animation_info.current_animation == SHARED_SB10_BNC_ANIM
            || object_p->animation_info.current_animation == SHARED_SB20_BNC_ANIM)
    {
        AI[iPlayer].Event.Event_f[3] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (opp_p->current_move == LAND_MOVE || opp_p->current_move == LIE_MOVE
            || opp_p->animation_info.current_animation == SHARED_SB00_BNC_ANIM
            || opp_p->animation_info.current_animation == SHARED_SB10_BNC_ANIM
            || opp_p->animation_info.current_animation == SHARED_SB20_BNC_ANIM)
    {
        AI[iPlayer].Event.Event_f[2] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if ((object_p->current_move == GET_UP_MOVE
                || object_p->animation_info.current_animation == SHARED_SB40_GUP_ANIM
                || object_p->animation_info.current_animation == SHARED_SB50_GUP_ANIM
                || object_p->animation_info.current_animation == SHARED_SB51_GUP_ANIM
                || object_p->animation_info.current_animation == SHARED_SB60_GUP_ANIM
                || object_p->animation_info.current_animation == SHARED_SB61_GUP_ANIM)
            && (opp_p->current_move == ATTACK_MOVE || opp_p->current_move == THROW_MOVE || opp_p->current_move == THROW_MISS_MOVE))
    {
        AI[iPlayer].Event.Event_f[4] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation < NEAR_DISTANCE && (object_p->state & STATE_FLYING) && (opp_p->state & STATE_FLYING))
    {
        AI[iPlayer].Event.Event_f[5] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE && (object_p->state & STATE_FLYING) && (opp_p->state & STATE_FLYING))
    {
        AI[iPlayer].Event.Event_f[6] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation > FAR_DISTANCE && (object_p->state & STATE_FLYING) && (opp_p->state & STATE_FLYING))
    {
        AI[iPlayer].Event.Event_f[7] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation < NEAR_DISTANCE && (object_p->state & STATE_FLYING))
    {
        AI[iPlayer].Event.Event_f[8] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation > NEAR_DISTANCE && g_iSeperation < FAR_DISTANCE && (object_p->state & STATE_FLYING))
    {
        AI[iPlayer].Event.Event_f[9] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    if (g_iSeperation > FAR_DISTANCE && (object_p->state & STATE_FLYING))
    {
        AI[iPlayer].Event.Event_f[10] = 1;
        AI[iPlayer].Event.Active_Count++;
    }

    // always there, behind all others
    AI[iPlayer].Event.Event_f[39] = 1;
    AI[iPlayer].Event.Active_Count++;
}

/*
================
Choose_Active_Event

Returns the first event that a node of the character's file belongs to, 0 when there is none. Being hit always comes first
================
*/
int Choose_Active_Event(int iPlayer)
{
    if (AI[iPlayer].Event.Event_f[EVENT_RECOIL] == 1)
    {
        return EVENT_RECOIL;
    }

    for (int i = 0; i < NUM_EVENTS; i++)
    {
        if (AI[iPlayer].Event.Event_f[i] == 1)
        {
            for (int j = 0; j < AI[iPlayer].Set_Seq.Gn_Size; j++)
            {
                if (AI[iPlayer].Set_Seq.General[j].iEvent == i)
                {
                    return i;
                }
            }

            for (int k = 0; k < AI[iPlayer].Set_Seq.Sp_Size; k++)
            {
                if (AI[iPlayer].Set_Seq.Specific[k].iEvent == i)
                {
                    return i;
                }
            }
        }
    }

    return 0;
}

/*
================
Choose_AI_Action

Starts the sequences that answer an event, each by its chance, and leaves one of them. Goes on with the sequence of the frame before when there is no
event or the dice say no. After a hit everything is given up
================
*/
void Choose_AI_Action(int iEvent, int iPlayer, G_Object_Type *object_p, G_Object_Type *opp_p)
{
    int i;
    int iRand_Merge = 0;
    int iRand_Base = 0;
    int iRand_Chance = 0;

    if (iEvent == 0)
    {
        if (AI[iPlayer].Prev_Seq.iSeq_Type)
        {
            Assign_Previous_Sequence(iPlayer);
        }

        return;
    }
    else if (iEvent == EVENT_RECOIL)
    {
        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
        return;
    }
    else
    {
        AI_Flag_Manage(iPlayer, AI_CLEAR_SEQUENCES);

        for (i = 0; i < AI[iPlayer].Set_Seq.Sp_Size; i++)
        {
            if (AI[iPlayer].Set_Seq.Specific[i].iEvent == iEvent)
            {
                iRand_Merge = Merge_Random_Value(iPlayer, &AI[iPlayer].Set_Seq.Specific[i]);

                iRand_Merge = AI_Merge_Learned_Values(iPlayer, iRand_Merge, &AI[iPlayer].Set_Seq.Specific[i]);

                if (AI[iPlayer].Set_Seq.Specific[i].iMove_Type == 1 || AI[iPlayer].Set_Seq.Specific[i].iMove_Type == 2
                        || AI[iPlayer].Set_Seq.Specific[i].iMove_Type == 3)
                {
                    // a block or a counter: iRand_Merge is the chance in percent
                    iRand_Base = rand_pete() % 100;

                    if (iRand_Base < iRand_Merge)
                    {
                        AI[iPlayer].Sequence[AI[iPlayer].Set_Seq.Specific[i].iSequence].iActive = 1;
                    }
                    else if (AI[iPlayer].Prev_Seq.iSeq_Type)
                    {
                        Assign_Previous_Sequence(iPlayer);
                    }
                }
                else
                {
                    // all others: the chance is asked for in every frame, so take it for one second
                    if (iRand_Merge == 100)
                    {
                        iRand_Base = 1;
                    }
                    else if (iRand_Merge == 0)
                    {
                        iRand_Base = 0;
                    }
                    else
                    {
                        iRand_Chance = 6000 / iRand_Merge;

                        iRand_Base = rand_pete() % iRand_Chance;
                    }

                    // What the easier difficulties do without: at the lowest one supers (15 to 18) and combos (19 to 23), on the last three stages
                    // only combos; at the middle one combos of four and more blows (21) and those of two and more in the air (23)
                    if (AI[iPlayer].iActive_Diff == 0)
                    {
                        if (AI[iPlayer].iActive_Level < 10)
                        {
                            if (AI[iPlayer].Set_Seq.Specific[i].iMove_Type >= 15 && AI[iPlayer].Set_Seq.Specific[i].iMove_Type <= 23)
                            {
                                iRand_Base = 0;
                            }
                            else
                            {
                                // BUG: everything else begins at once, whatever its chance; the general sequences below don't have this
                                iRand_Base = 1;
                            }
                        }
                        else
                        {
                            if (AI[iPlayer].Set_Seq.Specific[i].iMove_Type >= 19 && AI[iPlayer].Set_Seq.Specific[i].iMove_Type <= 23)
                            {
                                iRand_Base = 0;
                            }
                        }
                    }
                    else if (AI[iPlayer].iActive_Diff == 1)
                    {
                        if (AI[iPlayer].iActive_Level < 10)
                        {
                            if (AI[iPlayer].Set_Seq.Specific[i].iMove_Type == 21 || AI[iPlayer].Set_Seq.Specific[i].iMove_Type == 23)
                            {
                                iRand_Base = 0;
                            }
                        }
                        else
                        {
                            if (AI[iPlayer].Set_Seq.Specific[i].iMove_Type == 21 || AI[iPlayer].Set_Seq.Specific[i].iMove_Type == 23)
                            {
                                iRand_Base = 0;
                            }
                        }
                    }

                    if (iRand_Base == 1)
                    {
                        AI[iPlayer].Sequence[AI[iPlayer].Set_Seq.Specific[i].iSequence].iActive = 1;
                    }
                    else if (AI[iPlayer].Prev_Seq.iSeq_Type)
                    {
                        Assign_Previous_Sequence(iPlayer);
                    }
                }
            }
        }

        for (i = 0; i < AI[iPlayer].Set_Seq.Gn_Size; i++)
        {
            if (AI[iPlayer].Set_Seq.General[i].iEvent == iEvent)
            {
                iRand_Merge = Merge_Random_Value(iPlayer, &AI[iPlayer].Set_Seq.General[i]);

                iRand_Merge = AI_Merge_Learned_Values(iPlayer, iRand_Merge, &AI[iPlayer].Set_Seq.General[i]);

                if (AI[iPlayer].Set_Seq.General[i].iMove_Type == 1 || AI[iPlayer].Set_Seq.General[i].iMove_Type == 2
                        || AI[iPlayer].Set_Seq.General[i].iMove_Type == 3)
                {
                    // a block or a counter: iRand_Merge is the chance in percent
                    iRand_Base = rand_pete() % 100;

                    if (iRand_Base < iRand_Merge)
                    {
                        g_Gen_Seq[iPlayer][AI[iPlayer].Set_Seq.General[i].iSequence].iActive = 1;

                        Check_Action_Validity(AI[iPlayer].Set_Seq.General[i].iSequence,
                                &g_Gen_Seq[iPlayer][AI[iPlayer].Set_Seq.General[i].iSequence], iPlayer, opp_p, object_p);
                    }
                    else if (AI[iPlayer].Prev_Seq.iSeq_Type)
                    {
                        Assign_Previous_Sequence(iPlayer);
                    }
                }
                else
                {
                    // all others: the chance is asked for in every frame, so take it for one second
                    if (iRand_Merge == 100)
                    {
                        iRand_Base = 1;
                    }
                    else if (iRand_Merge == 0)
                    {
                        iRand_Base = 0;
                    }
                    else
                    {
                        iRand_Chance = 6000 / iRand_Merge;

                        iRand_Base = rand_pete() % iRand_Chance;
                    }

                    // These events are always answered: an attack from afar, or somebody is in the air
                    if (AI[iPlayer].Set_Seq.General[i].iEvent == 29 || AI[iPlayer].Set_Seq.General[i].iEvent == 30
                            || AI[iPlayer].Set_Seq.General[i].iEvent == 31
                            || AI[iPlayer].Set_Seq.General[i].iEvent == 11 || AI[iPlayer].Set_Seq.General[i].iEvent == 12
                            || AI[iPlayer].Set_Seq.General[i].iEvent == 20 || AI[iPlayer].Set_Seq.General[i].iEvent == 21
                            || AI[iPlayer].Set_Seq.General[i].iEvent == 13 || AI[iPlayer].Set_Seq.General[i].iEvent == 22
                            || AI[iPlayer].Set_Seq.General[i].iEvent == 19 || AI[iPlayer].Set_Seq.General[i].iEvent == 18
                            || AI[iPlayer].Set_Seq.General[i].iEvent == 17)
                    {
                        iRand_Base = 1;
                    }

                    // What the easier difficulties do without: at the lowest one supers (15 to 18) and combos (19 to 23), on the last three stages
                    // only combos; at the middle one combos of four and more blows (21) and those of two and more in the air (23)
                    if (AI[iPlayer].iActive_Diff == 0)
                    {
                        if (AI[iPlayer].iActive_Level < 10)
                        {
                            if (AI[iPlayer].Set_Seq.General[i].iMove_Type >= 15 && AI[iPlayer].Set_Seq.General[i].iMove_Type <= 23)
                            {
                                iRand_Base = 0;
                            }
                        }
                        else
                        {
                            if (AI[iPlayer].Set_Seq.General[i].iMove_Type >= 19 && AI[iPlayer].Set_Seq.General[i].iMove_Type <= 23)
                            {
                                iRand_Base = 0;
                            }
                        }
                    }
                    else if (AI[iPlayer].iActive_Diff == 1)
                    {
                        if (AI[iPlayer].iActive_Level < 10)
                        {
                            if (AI[iPlayer].Set_Seq.General[i].iMove_Type == 21 || AI[iPlayer].Set_Seq.General[i].iMove_Type == 23)
                            {
                                iRand_Base = 0;
                            }
                        }
                        else
                        {
                            if (AI[iPlayer].Set_Seq.General[i].iMove_Type == 21 || AI[iPlayer].Set_Seq.General[i].iMove_Type == 23)
                            {
                                iRand_Base = 0;
                            }
                        }
                    }

                    if (iRand_Base == 1)
                    {
                        g_Gen_Seq[iPlayer][AI[iPlayer].Set_Seq.General[i].iSequence].iActive = 1;

                        Check_Action_Validity(AI[iPlayer].Set_Seq.General[i].iSequence,
                                &g_Gen_Seq[iPlayer][AI[iPlayer].Set_Seq.General[i].iSequence], iPlayer, opp_p, object_p);
                    }
                    else if (AI[iPlayer].Prev_Seq.iSeq_Type)
                    {
                        Assign_Previous_Sequence(iPlayer);
                    }
                }
            }
        }

        Choose_AI_Final_Action(iPlayer, object_p, opp_p);
    }
}

/*
================
Check_For_Active_Seq

Keeps the sequence that is being played in Prev_Seq. Returns whether there is one
================
*/
int Check_For_Active_Seq(int iPlayer)
{
    int i;

    for (i = 0; i < NUM_OWN_SEQ; i++)
    {
        if (AI[iPlayer].Sequence[i].iActive)
        {
            AI[iPlayer].Prev_Seq.iSeq_Id = i;
            AI[iPlayer].Prev_Seq.iSeq_Type = SEQ_TYPE_OWN;
            AI[iPlayer].Prev_Seq.iActive = AI[iPlayer].Sequence[i].iActive;
            AI[iPlayer].Prev_Seq.iCount = AI[iPlayer].Sequence[i].iCount;
            AI[iPlayer].Prev_Seq.iSub_Count = AI[iPlayer].Sequence[i].iSub_Count;
            return 1;
        }
    }

    for (i = 0; i < NUM_GEN_SEQ; i++)
    {
        if (g_Gen_Seq[iPlayer][i].iActive)
        {
            AI[iPlayer].Prev_Seq.iSeq_Id = i;
            AI[iPlayer].Prev_Seq.iSeq_Type = SEQ_TYPE_GENERAL;
            AI[iPlayer].Prev_Seq.iActive = g_Gen_Seq[iPlayer][i].iActive;
            AI[iPlayer].Prev_Seq.iCount = g_Gen_Seq[iPlayer][i].iCount;
            AI[iPlayer].Prev_Seq.iSub_Count = g_Gen_Seq[iPlayer][i].iSub_Count;
            return 1;
        }
    }

    return 0;
}

/*
================
Choose_AI_Final_Action

Leaves one of the active sequences, by chance, and switches the others off. When none is active and the last one was a block or a crouch, it crouches
while the opponent attacks
================
*/
void Choose_AI_Final_Action(int iPlayer, G_Object_Type *object_p, G_Object_Type *opp_p)
{
    int i;
    int iCount = 0;
    my_Filter_Container pFilter[MAX_FILTER];
    int iChoice;

    iChoice = 0;

    for (i = 0; i < NUM_OWN_SEQ; i++)
    {
        if (AI[iPlayer].Sequence[i].iActive)
        {
            pFilter[iCount].pContainer = &AI[iPlayer].Sequence[i].iActive;
            pFilter[iCount].iId = i;
            pFilter[iCount].iType = SEQ_TYPE_OWN;
            iCount++;
            PX_ASSERT(iCount < MAX_FILTER, 2565);
        }
    }

    for (i = 0; i < NUM_GEN_SEQ; i++)
    {
        if (g_Gen_Seq[iPlayer][i].iActive)
        {
            pFilter[iCount].pContainer = &g_Gen_Seq[iPlayer][i].iActive;
            pFilter[iCount].iId = i;
            pFilter[iCount].iType = SEQ_TYPE_GENERAL;
            iCount++;
            PX_ASSERT(iCount < MAX_FILTER, 2577);
        }
    }

    if (iCount == 0)
    {
        if ((AI[iPlayer].Last_Comp_Seq.iSeq_Id == SEQ_BLOCK && AI[iPlayer].Last_Comp_Seq.iSeq_Type == SEQ_TYPE_GENERAL
                    && opp_p->current_move == ATTACK_MOVE)
                || (AI[iPlayer].Last_Comp_Seq.iSeq_Id == SEQ_CROUCH && AI[iPlayer].Last_Comp_Seq.iSeq_Type == SEQ_TYPE_GENERAL
                    && opp_p->current_move == ATTACK_MOVE))
        {
            g_Gen_Seq[iPlayer][SEQ_CROUCH].iActive = 1;
            return;
        }
        else
        {
            return;
        }
    }

    iChoice = rand_pete() % iCount;

    for (i = 0; i < iCount; i++)
    {
        if (i != iChoice)
        {
            *pFilter[i].pContainer = 0;
            pFilter[i].iId = 0;
            pFilter[i].iType = 0;
        }
    }

    Check_For_Sequence_Interrupt(&pFilter[iChoice], iPlayer, object_p, opp_p);
}

/*
================
Check_Action_Validity

Takes back a counter that comes too early or too late for the opponent's attack: it has to start in the 7 frames before the blow or during it. On the
ground, replaces a plain counter with the directional counter that fits the opponent's attack, or with a block when none fits. Turns a low block into
a high one when the attack can't be blocked low
================
*/
void Check_Action_Validity(int iAction, SEQUENCE *pSeq, int iPlayer, G_Object_Type *opp_p, G_Object_Type *object_p)
{
    switch (iAction)
    {
    case SEQ_COUNTER:
        if (opp_p->current_move != ATTACK_MOVE
                || anim_p_info[opp_p->animation_info.current_animation]->hit_on_frame - opp_p->animation_info.frame >= 8
                || anim_p_info[opp_p->animation_info.current_animation]->hit_off_frame <= opp_p->animation_info.frame)
        {
            pSeq->iActive = 0;
        }
        else if (!(object_p->state & STATE_IN_AIR))
        {
            int iPart;                                                              // our name

            pSeq->iActive = 0;
            iPart = anim_p_info[opp_p->animation_info.current_animation]->attacking_part;

            if (iPart >= 8 && iPart <= 14)
            {
                AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                g_Gen_Seq[iPlayer][SEQ_COUNTER_FRONT].iActive = 1;
            }
            else if (iPart >= 1 && iPart <= 6)
            {
                AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                g_Gen_Seq[iPlayer][SEQ_COUNTER_BACK].iActive = 1;
            }

            if (opp_p->unblockable_height & 2)
            {
                AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                g_Gen_Seq[iPlayer][SEQ_COUNTER_DOWN].iActive = 1;
            }
            else if (!g_Gen_Seq[iPlayer][SEQ_COUNTER].iActive && !g_Gen_Seq[iPlayer][SEQ_COUNTER_FRONT].iActive
                    && !g_Gen_Seq[iPlayer][SEQ_COUNTER_BACK].iActive && !g_Gen_Seq[iPlayer][SEQ_COUNTER_DOWN].iActive)
            {
                if (opp_p->unblockable_height & 1)
                {
                    g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive = 1;
                }
                else
                {
                    g_Gen_Seq[iPlayer][SEQ_BLOCK].iActive = 1;
                }
            }
        }
        break;
    case SEQ_BLOCK:
        if (opp_p->unblockable_height & 1)
        {
            pSeq->iActive = 0;
            g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive = 1;
            break;
        }
        else
        {
            break;
        }
    default:
        break;
    }
}

/*
================
Sort_Weapon_Part

Does the opponent's attack with attacking_part 17 reach far? 1 for ten of the characters (guess: those who shoot)
================
*/
int Sort_Weapon_Part(G_Object_Type *opp_p)
{
    switch (opp_p->character_type)
    {
    case 0:         // Cyclops
    case 3:         // Storm
    case 9:         // Magneto
    case 11:        // Rogue
    case 12:        // Forge
    case 15:        // Havok
    case 18:        // Bishop
    case 20:        // the two Sentinels
    case 21:
    case 22:        // Bastion
        return 1;
    default:
        return 0;
    }
}

/*
================
Check_For_Sequence_Interrupt

Goes back to the sequence of the frame before, although a new one has been chosen, unless the opponent throws. Walking goes on even then.
pFilter, the new sequence, isn't looked at
================
*/
void Check_For_Sequence_Interrupt(FILTER *pFilter, int iPlayer, G_Object_Type *object_p, G_Object_Type *opp_p)
{
    if (AI[iPlayer].Prev_Seq.iSeq_Type == SEQ_TYPE_GENERAL)
    {
        // BUG: iSeq_Id always differs from one of them, so the whole bracket is always true
        if (AI[iPlayer].Prev_Seq.iSeq_Type
                && (AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_BLOCK || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_BLOCK_HIGH
                    || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_IDLE || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_CROUCH
                    || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_DASH_FRONT || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_DASH_BACK
                    || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_STEP_LEFT || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_STEP_RIGHT
                    || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_WALK_FRONT || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_WALK_BACK
                    || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_WALK_LEFT || AI[iPlayer].Prev_Seq.iSeq_Id != SEQ_WALK_RIGHT)
                && opp_p->current_move != THROW_MOVE && opp_p->current_move != THROW_MISS_MOVE)
        {
            AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_SEQUENCES);
            Assign_Previous_Sequence(iPlayer);
        }
        else if (AI[iPlayer].Prev_Seq.iSeq_Id == SEQ_WALK_FRONT || AI[iPlayer].Prev_Seq.iSeq_Id == SEQ_WALK_BACK
                || AI[iPlayer].Prev_Seq.iSeq_Id == SEQ_WALK_LEFT || AI[iPlayer].Prev_Seq.iSeq_Id == SEQ_WALK_RIGHT)
        {
            AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_SEQUENCES);
            Assign_Previous_Sequence(iPlayer);
        }
    }
    else if (AI[iPlayer].Prev_Seq.iSeq_Type)
    {
        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_SEQUENCES);
        Assign_Previous_Sequence(iPlayer);
    }
}

/*
================
Assign_Previous_Sequence

Goes on with the sequence in Prev_Seq where Check_For_Active_Seq found it
================
*/
void Assign_Previous_Sequence(int iPlayer)
{
    if (AI[iPlayer].Prev_Seq.iSeq_Type == SEQ_TYPE_OWN)
    {
        AI[iPlayer].Sequence[AI[iPlayer].Prev_Seq.iSeq_Id].iActive = AI[iPlayer].Prev_Seq.iActive;
        AI[iPlayer].Sequence[AI[iPlayer].Prev_Seq.iSeq_Id].iCount = AI[iPlayer].Prev_Seq.iCount;
        AI[iPlayer].Sequence[AI[iPlayer].Prev_Seq.iSeq_Id].iSub_Count = AI[iPlayer].Prev_Seq.iSub_Count;
    }
    else
    {
        g_Gen_Seq[iPlayer][AI[iPlayer].Prev_Seq.iSeq_Id].iActive = AI[iPlayer].Prev_Seq.iActive;
        g_Gen_Seq[iPlayer][AI[iPlayer].Prev_Seq.iSeq_Id].iCount = AI[iPlayer].Prev_Seq.iCount;
        g_Gen_Seq[iPlayer][AI[iPlayer].Prev_Seq.iSeq_Id].iSub_Count = AI[iPlayer].Prev_Seq.iSub_Count;
    }
}

/*
================
AI_Flag_Manage

Clears parts of the data of one player; iId has a bit for each of them (AI_CLEAR_RECORD and the others)
================
*/
void AI_Flag_Manage(int iPlayer, int iId)
{
    int i;

    if (iId & AI_CLEAR_RECORD)
    {
        AI[iPlayer].Record.iRecord_AI_Sequence_f = 0;
        AI[iPlayer].Record.iFirst_Key_f = 0;
        AI[iPlayer].Record.iRecord_Delay = 0;
        AI[iPlayer].Record.iCounter = 0;
        AI[iPlayer].Record.iSeq_Write_Index = 0;
        AI[iPlayer].Record.iTemp_Sequence_f = 0;
        AI[iPlayer].Record.iTemp_Seq_Counter = 0;
    }

    if (iId & AI_CLEAR_EVENTS)
    {
        AI[iPlayer].Event.Active_Count = 0;

        for (i = 0; i < NUM_EVENTS; i++)
        {
            AI[iPlayer].Event.Event_f[i] = 0;
        }
    }

    if (iId & AI_CLEAR_SEQUENCES)
    {
        for (i = 0; i < NUM_OWN_SEQ; i++)
        {
            AI[iPlayer].Sequence[i].iActive = 0;
            AI[iPlayer].Sequence[i].iCount = 0;
            AI[iPlayer].Sequence[i].iSub_Count = 0;
        }

        for (i = 0; i < NUM_GEN_SEQ; i++)
        {
            g_Gen_Seq[iPlayer][i].iActive = 0;
            g_Gen_Seq[iPlayer][i].iCount = 0;
            g_Gen_Seq[iPlayer][i].iSub_Count = 0;
        }
    }

    if (iId & AI_CLEAR_PREV_SEQ)
    {
        AI[iPlayer].Prev_Seq.iSeq_Id = 0;
        AI[iPlayer].Prev_Seq.iSeq_Type = 0;
        AI[iPlayer].Prev_Seq.iActive = 0;
        AI[iPlayer].Prev_Seq.iCount = 0;
        AI[iPlayer].Prev_Seq.iSub_Count = 0;
    }

    if (iId & AI_CLEAR_LAST_COMP_SEQ)
    {
        AI[iPlayer].Last_Comp_Seq.iSeq_Id = 0;
        AI[iPlayer].Last_Comp_Seq.iSeq_Type = 0;
    }

    if (iId & AI_CLEAR_CURRENT_SEQ)
    {
        AI[iPlayer].Current_Seq.iSeq_Id = 0;
        AI[iPlayer].Current_Seq.iSeq_Type = 0;
    }

    if (iId & AI_CLEAR_TEST_REC)
    {
        AI[iPlayer].Record.iTest_Rec = 0;
    }
}

/*
================
Merge_Random_Value

Returns the chance of a node, 0 to 100: its own value, changed by the difficulty and by the stage for its kind of move. The kinds are in the order of
my_AI_Difficulty, beginning with 1
================
*/
int Merge_Random_Value(int iPlayer, SET_SEQUENCE_NODES *Sequence)
{
    int iCase = Sequence->iMove_Type;
    int iNode_Rand = Sequence->iRand;

    switch (iCase)
    {
    case 1:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iDefen_Block,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iDefen_Block);
        return iNode_Rand;
    case 2:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iDefen_Counter,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iDefen_Counter);
        return iNode_Rand;
    case 3:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iDefen_Sp_counter,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iDefen_Sp_counter);
        return iNode_Rand;
    case 4:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iThrow_Basic,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iThrow_Basic);
        return iNode_Rand;
    case 5:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iNavig_Jump,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iNavig_Jump);
        return iNode_Rand;
    case 6:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iNavig_Walk,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iNavig_Walk);
        return iNode_Rand;
    case 7:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iNavig_Dash,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iNavig_Dash);
        return iNode_Rand;
    case 8:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iNavig_Step,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iNavig_Step);
        return iNode_Rand;
    case 9:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iNavig_Fly,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iNavig_Fly);
        return iNode_Rand;
    case 10:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iNavig_Fly_Ex,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iNavig_Fly_Ex);
        return iNode_Rand;
    case 11:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iAttac_Basic,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iAttac_Basic);
        return iNode_Rand;
    case 12:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iAttac_Misc,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iAttac_Misc);
        return iNode_Rand;
    case 13:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iAttac_Special1,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iAttac_Special1);
        return iNode_Rand;
    case 14:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iAttac_Special2,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iAttac_Special2);
        return iNode_Rand;
    case 15:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iSuper1,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iSuper1);
        return iNode_Rand;
    case 16:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iSuper2,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iSuper2);
        return iNode_Rand;
    case 17:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iSuper3,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iSuper3);
        return iNode_Rand;
    case 18:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iSuper4,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iSuper4);
        return iNode_Rand;
    case 19:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iCombo_Two,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iCombo_Two);
        return iNode_Rand;
    case 20:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iCombo_Three,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iCombo_Three);
        return iNode_Rand;
    case 21:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iCombo_Four_Plus,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iCombo_Four_Plus);
        return iNode_Rand;
    case 22:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iCombo_One_Air,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iCombo_One_Air);
        return iNode_Rand;
    case 23:
        iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iCombo_Two_Plus_Air,
                AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iCombo_Two_Plus_Air);
        return iNode_Rand;
    default:
        return iNode_Rand;
    }

    return iNode_Rand;
}

/*
================
Write_AI_Diff

Writes one difficulty or stage of the player's character to the developers' computer. iIndex is its number in pcDiff_FileName
================
*/
void Write_AI_Diff(int iPlayer, AI_DIFF *Diff, int iIndex)
{
    char pcTemp[256];
    int pFile;

    strcpy(pcTemp, "host0:");
    strcat(pcTemp, "..\\common\\AI\\AI_Gen\\");
    strcat(pcTemp, pcAI_Char_Name[G_Objects[iPlayer + 1].character_type]);
    strcat(pcTemp, pcDiff_FileName[iIndex]);

    pFile = sceOpen(pcTemp, SCE_RDWR | SCE_CREAT);

    if (pFile < 0)
    {
        return;
    }

    sceWrite(pFile, Diff, sizeof(AI_DIFF));

    sceClose(pFile);
}

/*
================
Set_Up_AI_Test

Begins to record both players, from the start positions, as sequence 0 of the first and sequence 1 of the second character. The parameters say which
of them the computer plays
================
*/
void Set_Up_AI_Test(int iPlayer1_AI_On_Off, int iPlayer2_AI_On_Off)
{
    g_iTest_Rec_f = 1;

    for (int k = 0; k < 2; k++)
    {
        AI_Flag_Manage(k, AI_CLEAR_EVENTS | AI_CLEAR_RECORD);
        AI[k].Record.iRecord_AI_Sequence_f = 1;
        AI[k].Record.iTest_Rec = 1;

        if (k == 0)
        {
            AI[k].Record.iSeq_Write_Index = 0;
        }
        else
        {
            AI[k].Record.iSeq_Write_Index = 1;
        }

        if (k == 0)
        {
            G_Objects[k + 1].flipped_f = 0;

            AI[k].iAI_On = iPlayer1_AI_On_Off;
        }
        else
        {
            G_Objects[k + 1].flipped_f = 1;

            AI[k].iAI_On = iPlayer2_AI_On_Off;
        }
    }

    // until every button is released
    while (joypad_data.pad[0].raw)
    {
        UpdatePadInfo();
    }

    gpGamePhysic->ResetBrokenObjects();

    SetCharacterPositions(1);
}

/*
================
Add_Random_Value

Returns the sum of the three, but not less than 0 and not more than 100
================
*/
int Add_Random_Value(int iNode_Rand, int iDiff, int iLevel)
{
    iNode_Rand += iDiff;
    iNode_Rand += iLevel;

    if (iNode_Rand < 0)
    {
        iNode_Rand = 0;
    }
    else if (iNode_Rand > 100)
    {
        iNode_Rand = 100;
    }

    return iNode_Rand;
}

int g_iAI_Attack_Max = 200;                             // our name; how far my_AI_Container.Learn.iAttack_Count goes

/*
================
AI_Learn

Counts in fAttack and iAttack_Count for how many frames the opponent has been attacking, down again while it doesn't, and in iBlock_Count how long the
character has been blocking. Breaks an animation off whose blow is over, when it can be left with a jump. While the character blocks an attack that
hits more than once, the block goes on, high or low as the attack needs it. After a hit the character may block at once
================
*/
void AI_Learn(int iPlayer, int iOpp, G_Object_Type *object_p, G_Object_Type *opp_p, int iEvent)
{
    func_00107928(iPlayer, iEvent, 0);

    if (object_p->current_move == BLOCK_MOVE)
    {
        AI[iPlayer].Learn.iBlock_Count++;
    }
    else if (opp_p->current_move != ATTACK_MOVE)
    {
        AI[iPlayer].Learn.iBlock_Count = 0;
    }

    if (anim_p_info[object_p->animation_info.current_animation]->hit_on_frame
            && object_p->animation_info.frame > anim_p_info[object_p->animation_info.current_animation]->hit_on_frame + 4)
    {
        // Missed and far away or free to jump, or hit a block and free to jump
        if (((!AI[iPlayer].iHas_Hit_f
                        && (g_iSeperation > 2000 || anim_p_info[object_p->animation_info.current_animation]->interrupt_with_jump_f == 1))
                    || (AI[iPlayer].iHas_Hit_f == 1 && anim_p_info[object_p->animation_info.current_animation]->interrupt_with_jump_f == 1
                        && opp_p->current_move == BLOCK_MOVE))
                && !object_p->animation_info.tween_f && anim_p_info[object_p->animation_info.current_animation]->attacking_part != 16)
        {
            AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
            clear_buffered_moves(1 << iPlayer);
            object_p->ending_combo_f = 1;
        }
    }

    if (opp_p->current_move == ATTACK_MOVE)
    {
        AI[iPlayer].Learn.fAttack += 1.0f;

        if (AI[iPlayer].Learn.fAttack > 100.0f)
        {
            AI[iPlayer].Learn.fAttack = 100.0f;
        }

        AI[iPlayer].Learn.iAttack_Count++;

        if (AI[iPlayer].Learn.iAttack_Count > g_iAI_Attack_Max)
        {
            AI[iPlayer].Learn.iAttack_Count = g_iAI_Attack_Max;
        }
    }
    else
    {
        AI[iPlayer].Learn.fAttack -= 1.0f;

        if (AI[iPlayer].Learn.fAttack < 0.0f)
        {
            AI[iPlayer].Learn.fAttack = 0.0f;
        }

        AI[iPlayer].Learn.iAttack_Count--;

        if (AI[iPlayer].Learn.iAttack_Count < 0)
        {
            AI[iPlayer].Learn.iAttack_Count = 0;
        }
    }

    if (object_p->current_move == BLOCK_MOVE && anim_p_info[opp_p->animation_info.current_animation]->remultihit_delay
            && !g_Gen_Seq[iPlayer][SEQ_COUNTER].iActive && !g_Gen_Seq[iPlayer][SEQ_COUNTER_FRONT].iActive
            && !g_Gen_Seq[iPlayer][SEQ_COUNTER_BACK].iActive && !g_Gen_Seq[iPlayer][SEQ_COUNTER_DOWN].iActive)
    {
        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);

        if (opp_p->unblockable_height & 1)
        {
            g_Gen_Seq[iPlayer][SEQ_BLOCK].iActive = 0;
            g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive = 1;
        }
        else
        {
            g_Gen_Seq[iPlayer][SEQ_BLOCK].iActive = 1;
            g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive = 0;
        }
    }

    if (iEvent == EVENT_RECOIL)
    {
        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
        AI_Do_Reaction_Controls(object_p);
        return;
    }
}

/*
================
AI_Merge_Learned_Values

Returns the chance of a node, higher by fAttack when the node answers an attack that is over (events 26 to 28): whoever attacks all the time is
punished more often
================
*/
int AI_Merge_Learned_Values(int iPlayer, int iRand_Merge, SET_SEQUENCE_NODES *Sequence)
{
    if (Sequence->iEvent == 26 || Sequence->iEvent == 27 || Sequence->iEvent == 28)
    {
        iRand_Merge = Add_Random_Value(iRand_Merge, (int) AI[iPlayer].Learn.fAttack, 0);
        return iRand_Merge;
    }

    return iRand_Merge;
}

/*
================
Update_AI_Character

Switches the computer on for a character that no human plays, and off for the others. iCharacter is 0 or 1
================
*/
void Update_AI_Character(int iCharacter)
{
    G_Object_Type *pObject = &G_Objects[iCharacter + 1];

    if (pObject->human_f)
    {
        Disable_AI_Character(iCharacter);
    }
    else
    {
        Init_AI_Character(iCharacter);
    }
}

int g_iAI_Test_Diff = -1;                               // our name; unless one of the two is -1, the computer plays with this difficulty
int g_iAI_Test_Level = -1;                              // our name; and with this stage, in the modes that set none themselves

/*
================
Init_AI_Character

Lets the computer play a character, and chooses which difficulty (Diff[0] to Diff[2]) and which stage (Diff[3] to Diff[12]) it plays with, by the game
mode and the number of the fight
================
*/
void Init_AI_Character(int iCharacter)
{
    AI_CONTAINER *pAI = &AI[iCharacter];

    pAI->iAI_On = 1;

    switch (params2.game_mode)
    {
    case GAME_MODE_STORY:
        pAI->iActive_Diff = GetStoryDifficulty(G_Match_Number);
        pAI->iActive_Level = GetStoryStage(G_Match_Number);

        break;
    case GAME_MODE_ARCADE:
        pAI->iActive_Diff = params2.game_difficult;
        pAI->iActive_Level = G_Match_Number + 3;

        if (pAI->iActive_Diff > 2)
        {
            pAI->iActive_Diff = 2;
        }

        if (pAI->iActive_Level > 12)
        {
            pAI->iActive_Level = 12;
        }

        break;
    case GAME_MODE_SURVIVAL:
        // five fights that are easy, ten with medium difficulty, then hard ones, and in each part a higher stage with every fight
        if (G_Match_Number < 5)
        {
            pAI->iActive_Diff = 0;

            pAI->iActive_Level = G_Match_Number + 7;

            if (pAI->iActive_Level > 12 || pAI->iActive_Level < 3)
            {
                pAI->iActive_Level = 12;
            }
        }
        else if (G_Match_Number >= 5 && G_Match_Number < 15)
        {
            pAI->iActive_Diff = 1;
            pAI->iActive_Level = G_Match_Number - 2;

            if (pAI->iActive_Level > 12 || pAI->iActive_Level < 3)
            {
                pAI->iActive_Level = 12;
            }
        }
        else
        {
            pAI->iActive_Diff = 2;
            pAI->iActive_Level = G_Match_Number - 12;

            if (pAI->iActive_Level > 12 || pAI->iActive_Level < 3)
            {
                pAI->iActive_Level = 12;
            }
        }

        break;
    case GAME_MODE_DEMO:
        pAI->iActive_Diff = 1;
        pAI->iActive_Level = 7;

        break;
    case GAME_MODE_PRACTICE:
        break;
    default:
        if (g_iAI_Test_Diff != -1 && g_iAI_Test_Level != -1)
        {
            pAI->iActive_Diff = g_iAI_Test_Diff;
            pAI->iActive_Level = g_iAI_Test_Level;
            break;
        }

        // what the menu has set, if it makes sense
        if (pAI->iActive_Diff > 2 || pAI->iActive_Diff < 0)
        {
            pAI->iActive_Diff = 1;
        }

        if (pAI->iActive_Level > 12 || pAI->iActive_Level < 3)
        {
            pAI->iActive_Level = 7;
        }

        break;
    }
}

/*
================
Disable_AI_Character
================
*/
void Disable_AI_Character(int iCharacter)
{
    AI_CONTAINER *pAI = &AI[iCharacter];

    pAI->iAI_On = 0;
}

/*
================
AI_Do_Reaction_Controls

Lets a character that was hit block the next blow, by chance
================
*/
void AI_Do_Reaction_Controls(G_Object_Type *object_p)
{
    int iPlayer = object_p->object_number - 1;
    int iNode_Rand = 0;
    int iRand_Base;
    G_Object_Type *opp_p = &G_Objects[object_p->object_number ^ 3];

    iNode_Rand = Add_Random_Value(iNode_Rand, AI[iPlayer].Diff[AI[iPlayer].iActive_Diff].iDefen_Block,
            AI[iPlayer].Diff[AI[iPlayer].iActive_Level].iDefen_Block);
    iRand_Base = rand_pete() % 100;

    if (iNode_Rand > iRand_Base / 4)
    {
        // BUG: the other way round than in AI_Learn and Check_Action_Validity, where this bit asks for the high block
        if (opp_p->unblockable_height & 1)
        {
            g_Gen_Seq[iPlayer][SEQ_BLOCK].iActive = 1;
            g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive = 0;
        }
        else
        {
            g_Gen_Seq[iPlayer][SEQ_BLOCK].iActive = 0;
            g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive = 1;
        }
    }
}

int g_iAI_Counter_Rate = 1000;                          // our name; what func_00106E98 divides to get the chance of a counter
int unknown_0022A110 = 1;                               // our name; nothing uses it
int g_iAI_Block_Max = 100;                              // our name; after so many frames of blocking comes a counter
int g_iAI_Throw_Rate = 60;                              // our name; one frame in so many brings a jump at an opponent who flies

/*
================
func_00106E98

How the computer's player meets an attack. kind: 0 once in a frame, which jumps or steps out of the way of an attack from afar; 1 when somebody asks
whether it blocks, which returns the buttons that it holds for the block, or 0, and turns a block into a counter now and then; 2 when it was hit,
which notes that the attack came from afar or from the air. Returns 0 in all other cases
================
*/
int func_00106E98(int iPlayer, int kind)
{
    G_Object_Type *object_p = &G_Objects[iPlayer + 1];                          // our name
    int iOpp = object_p->last_nearest_player;                                   // our name
    G_Object_Type *opp_p = &G_Objects[iOpp + 1];                                // our name
    int iFactor = 1;                                                            // our name
    int iCounter_f = 0;                                                         // our name; the dice ask for a counter
    int iCounter_Max = 0;                                                       // our name; so many of them before the next round
    int iHigh_f;                                                                // our name; an attack from the ground that has to be blocked high
    float x;                                                                    // our name; where the character's hips are
    float z;                                                                    // our name

    AI[iPlayer].iCounter_Anim = 0;

    if (!AI[iPlayer].iAI_On)
    {
        return 0;
    }

    if (object_p->reverse_controls_count)
    {
        return 0;
    }

    tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[iPlayer][0], 0, 0, 0);
    x = tsobject.x;
    z = tsobject.z;
    tgtGet_Sub_Object_Position(opp_p, &tsobject, body_part[iOpp][0], 0, 0, 0);

    g_iSeperation = (int) Distance_2D(x, z, tsobject.x, tsobject.z);

    if (kind == 2)
    {
        if (g_iSeperation > FAR_DISTANCE)
        {
            AI[iPlayer].Learn.iFar_Attack_f = 1;
        }
        else if (opp_p->state & STATE_IN_AIR)
        {
            if (AI[iPlayer].iActive_Diff == 0)
            {
                AI[iPlayer].Learn.iAir_Count = 200;
            }
            else if (AI[iPlayer].iActive_Diff == 1)
            {
                AI[iPlayer].Learn.iAir_Count = 300;
            }
            else if (AI[iPlayer].iActive_Diff == 2)
            {
                AI[iPlayer].Learn.iAir_Count = 400;
            }
        }
    }

    // An attack that can't be blocked, in the last 15 frames before its blow: over it
    if (opp_p->unblockable_f == 1 && opp_p->current_move == ATTACK_MOVE && !(object_p->state & STATE_IN_AIR))
    {
        if (opp_p->animation_info.frame > anim_p_info[opp_p->animation_info.current_animation]->hit_on_frame - 15
                && opp_p->animation_info.frame < anim_p_info[opp_p->animation_info.current_animation]->hit_on_frame)
        {
            AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);

            if (g_iSeperation < 1000)
            {
                g_Gen_Seq[iPlayer][SEQ_JUMP_UP].iActive = 1;
            }
            else
            {
                g_Gen_Seq[iPlayer][SEQ_JUMP_FRONT].iActive = 1;
            }

            return 0;
        }
    }

    if (kind == 1)
    {
        // The more the opponent has been attacking, the more often comes a counter
        if (AI[iPlayer].Learn.iAttack_Count)
        {
            int iChance;                                                        // our name; one block in so many

            if (AI[iPlayer].iActive_Diff == 0)
            {
                iFactor = 2;
                if (AI[iPlayer].iActive_Level < 8)
                {
                    iFactor = 1;
                }

                iCounter_Max = 1;
            }

            if (AI[iPlayer].iActive_Diff == 1)
            {
                iFactor = 2;
                if (AI[iPlayer].iActive_Level < 9)
                {
                    iFactor = 1;
                }

                iCounter_Max = 2;
            }

            if (AI[iPlayer].iActive_Diff == 2)
            {
                iFactor = 3;
                if (AI[iPlayer].iActive_Level < 8)
                {
                    iFactor = 2;
                }

                iCounter_Max = 3;
            }

            int iWeight = iFactor * AI[iPlayer].Learn.iAttack_Count;            // our name

            if (iWeight <= 0)
            {
                iWeight = 1;
            }

            iChance = g_iAI_Counter_Rate;
            if (AI[iPlayer].iActive_Diff == 2)
            {
                iChance = iChance / iWeight;
            }
            else
            {
                iChance = iChance * 2 / iWeight;
            }

            if (iChance <= 0)
            {
                iChance = 1;
            }

            if (rand_pete() % iChance == 0)
            {
                iCounter_f = 1;
            }
        }

        if (params2.game_mode == GAME_MODE_PRACTICE)
        {
            AI[iPlayer].Learn.iCounter_Count = 0;
        }

        if (!(object_p->state & STATE_IN_AIR)
                && (object_p->current_move == BLOCK_MOVE || (g_Gen_Seq[iPlayer][SEQ_BLOCK].iActive && object_p->current_move == CROUCH_MOVE)
                    || (g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive && object_p->current_move == CROUCH_MOVE)))
        {
            if (AI[iPlayer].Learn.iBlock_Count > g_iAI_Block_Max || (iCounter_f && AI[iPlayer].Learn.iCounter_Count < iCounter_Max))
            {
                if (AI[iPlayer].iActive_Diff)
                {
                    int iFound_f = 0;                                           // our name
                    int iPart;                                                  // our name; the limb of the opponent's attack

                    if (opp_p->iNo_Reaction_Counter_f)
                    {
                        return 0;
                    }

                    iPart = anim_p_info[opp_p->animation_info.current_animation]->attacking_part;
                    AI[iPlayer].Learn.iCounter_Count++;

                    if (((iPart >= 8 && iPart <= 14) || (iPart == 17 && !Sort_Weapon_Part(opp_p))) && !(opp_p->state & STATE_IN_AIR))
                    {
                        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                        iFound_f = 1;
                        object_p->counter_f = 8;
                        AI[iPlayer].iCounter_Anim = moves_to_anims[object_p->character_type][COUNTER3_MOVE];
                    }
                    else if (iPart >= 1 && iPart <= 6 && !(opp_p->state & STATE_IN_AIR))
                    {
                        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                        iFound_f = 1;
                        object_p->counter_f = 0x10;
                        AI[iPlayer].iCounter_Anim = moves_to_anims[object_p->character_type][COUNTER2_MOVE];
                    }

                    if (opp_p->unblockable_height & 2)
                    {
                        AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                        iFound_f = 1;
                        object_p->counter_f = 4;
                        AI[iPlayer].iCounter_Anim = moves_to_anims[object_p->character_type][COUNTER1C_MOVE];
                    }

                    if (iFound_f)
                    {
                        return 0;
                    }
                }
            }
        }
    }

    // The character has come near and has hit, so both notes are out of date
    if (g_iSeperation < 1000 && !(object_p->state & STATE_IN_AIR) && AI[iPlayer].iHas_Hit_f)
    {
        AI[iPlayer].Learn.iFar_Attack_f = 0;
        AI[iPlayer].Learn.iThrow_Broken_f = 0;
    }

    iHigh_f = 0;
    if (opp_p->current_move == ATTACK_MOVE && (opp_p->unblockable_height & 1) && !(opp_p->state & STATE_IN_AIR))
    {
        iHigh_f = 1;
    }

    if (AI[iPlayer].Learn.iFar_Attack_f || iHigh_f || ((opp_p->state & STATE_IN_AIR) && AI[iPlayer].Learn.iAir_Count))
    {
        switch (kind)
        {
        case 0:
            if (anim_p_info[opp_p->animation_info.current_animation]->attacking_part != 16 && !(object_p->state & STATE_IN_AIR)
                    && opp_p->animation_info.frame > anim_p_info[opp_p->animation_info.current_animation]->hit_off_frame
                    && opp_p->current_move == ATTACK_MOVE)
            {
                return 0;
            }

            if (g_iSeperation >= 1000 && !g_Gen_Seq[iPlayer][SEQ_DASH_FRONT].iActive && !g_Gen_Seq[iPlayer][SEQ_STEP_LEFT].iActive
                    && !g_Gen_Seq[iPlayer][SEQ_STEP_RIGHT].iActive)
            {
                int iRand = rand_pete() % 4;                                    // our name

                if (opp_p->current_move != ATTACK_MOVE)
                {
                    iRand = rand_pete() % 2;
                }

                if (iRand == 0)
                {
                    AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                    g_Gen_Seq[iPlayer][SEQ_DASH_FRONT].iActive = 1;
                }
                else if (iRand == 1)
                {
                    AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                    g_Gen_Seq[iPlayer][SEQ_JUMP_FRONT].iActive = 1;
                }
                else if (iRand == 2)
                {
                    AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                    g_Gen_Seq[iPlayer][SEQ_STEP_RIGHT].iActive = 1;
                }
                else if (iRand == 3)
                {
                    AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                    g_Gen_Seq[iPlayer][SEQ_STEP_LEFT].iActive = 1;
                }
            }
            break;

        case 1:
            if (opp_p->unblockable_f == 1)
            {
                return 0;
            }

            if (object_p->state & STATE_IN_AIR)
            {
                if (!g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive)
                {
                    if (object_p->current_move == JUMP_MOVE || object_p->current_move == JUMPF_MOVE || object_p->current_move == JUMPB_MOVE)
                    {
                        object_p->current_move = BLOCK_MOVE;
                    }
                }

                if (object_p->move_direction & 2)
                {
                    if (object_p->current_move == BLOCK_MOVE)
                    {
                        return SCE_PADLleft;
                    }
                }
                else
                {
                    if (object_p->current_move == BLOCK_MOVE)
                    {
                        return SCE_PADLright;
                    }
                }
            }
            else if ((opp_p->unblockable_height & 1) || !opp_p->unblockable_height)
            {
                if (!g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive)
                {
                    if (object_p->current_move == EVADE_MOVE || object_p->current_move == IDLE_MOVE || object_p->current_move == CROUCH_MOVE
                            || object_p->current_move == WALK_MOVE)
                    {
                        object_p->state = STATE_STANDING;
                        object_p->current_move = BLOCK_MOVE;
                    }

                    AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                    g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive = 1;
                }

                if (object_p->move_direction & 2)
                {
                    if (object_p->current_move == BLOCK_MOVE)
                    {
                        object_p->state = STATE_STANDING;
                        return SCE_PADLleft;
                    }
                }
                else
                {
                    if (object_p->current_move == BLOCK_MOVE)
                    {
                        object_p->state = STATE_STANDING;
                        return SCE_PADLright;
                    }
                }
            }
            else
            {
                // BUG: asks for the high block, although the low one is started
                if (!g_Gen_Seq[iPlayer][SEQ_BLOCK_HIGH].iActive)
                {
                    if (object_p->current_move == EVADE_MOVE || object_p->current_move == IDLE_MOVE || object_p->current_move == CROUCH_MOVE
                            || object_p->current_move == WALK_MOVE)
                    {
                        object_p->current_move = BLOCK_MOVE;
                    }

                    AI_Flag_Manage(iPlayer, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);
                    g_Gen_Seq[iPlayer][SEQ_BLOCK].iActive = 1;
                }

                if (object_p->move_direction & 2)
                {
                    if (object_p->current_move == BLOCK_MOVE)
                    {
                        object_p->state = STATE_CROUCHING;
                        return SCE_PADLdown | SCE_PADLleft;
                    }
                }
                else
                {
                    if (object_p->current_move == BLOCK_MOVE)
                    {
                        object_p->state = STATE_CROUCHING;
                        return SCE_PADLdown | SCE_PADLright;
                    }
                }
            }
            break;
        }
    }

    return 0;
}

/*
================
func_00107928

Tells the computer's player what has become of throws, which decides whether it throws again (iThrow_Value). kind: 0 once in a frame, with the event
of that frame, and then it also starts throws and evades the opponent's; 1 the player was hit; 2 a throw was broken; 3 somebody couldn't be thrown
================
*/
void func_00107928(int player, int event, int kind)
{
    G_Object_Type *object_p = &G_Objects[player + 1];                           // our name
    G_Object_Type *opp_p = &G_Objects[object_p->last_nearest_player + 1];       // our name

    if (kind == 2 && AI[opp_p->object_number - 1].iAI_On)
    {
        AI[opp_p->object_number - 1].Learn.iThrow_Broken_f = 1;
    }

    if (!AI[player].iAI_On)
    {
        return;
    }

    // The opponent flies, and the character doesn't: jump at the opponent
    if (!(object_p->state & STATE_IN_AIR) && opp_p->flying_count)
    {
        int iRand = rand_pete() % g_iAI_Throw_Rate;                             // our name

        AI_Flag_Manage(player, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);

        if (iRand == 0)
        {
            g_Gen_Seq[player][SEQ_JUMP_FRONT].iActive = 1;
        }
        else if (iRand == 1)
        {
            g_Gen_Seq[player][SEQ_JUMP_UP].iActive = 1;
        }
        else if (iRand == 2)
        {
            g_Gen_Seq[player][SEQ_JUMP_FRONT].iActive = 1;
        }
        else if (iRand == 3)
        {
            g_Gen_Seq[player][SEQ_JUMP_FRONT].iActive = 1;
        }
        else if (iRand == 4)
        {
            g_Gen_Seq[player][SEQ_JUMP_FRONT].iActive = 1;
        }

        return;
    }

    // The opponent jumped, and the throw missed
    if ((opp_p->state & STATE_IN_AIR)
            && object_p->animation_info.current_animation == moves_to_anims[object_p->character_type][THROW_MISS_MOVE]
            && object_p->animation_info.frame > 18)
    {
        AI[player].Learn.iThrow_Value = -1;
    }

    if (AI[player].Learn.iThrow_Value > 2)
    {
        AI[player].Learn.iThrow_Value = 2;
    }
    else if (AI[player].Learn.iThrow_Value < -3)
    {
        AI[player].Learn.iThrow_Value = -3;
    }

    switch (kind)
    {
    case 0:
        // Out of the way of a throw, or an attack that is faster than it
        if ((AI[player].Learn.iThrow_Broken_f || object_p->current_move == BLOCK_MOVE) && object_p->current_move != ATTACK_MOVE
                && (opp_p->current_move == THROW_MOVE || opp_p->current_move == EVADE_MOVE) && g_iSeperation < NEAR_DISTANCE)
        {
            int iRand = rand_pete() % 6;                                        // our name

            AI_Flag_Manage(player, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);

            if (iRand == 0)
            {
                g_Gen_Seq[player][SEQ_THROW].iActive = 1;
            }
            else if (iRand == 1)
            {
                g_Gen_Seq[player][SEQ_B_THROW].iActive = 1;
            }
            else if (iRand == 2)
            {
                g_Gen_Seq[player][SEQ_SSS].iActive = 1;
            }
            else if (iRand == 3)
            {
                g_Gen_Seq[player][SEQ_AAA].iActive = 1;
            }
            else if (iRand == 4)
            {
                g_Gen_Seq[player][SEQ_XXX].iActive = 1;
            }
            else if (iRand == 5)
            {
                g_Gen_Seq[player][SEQ_JUMP_FRONT].iActive = 1;
            }
        }

        // The opponent stands near, or its attack is over
        if ((event == 36 || event == 26) && opp_p->current_move != ATTACK_MOVE && !g_Gen_Seq[player][SEQ_THROW].iActive
                && !g_Gen_Seq[player][SEQ_B_THROW].iActive && AI[player].Learn.iThrow_Value > 0 && (object_p->state & STATE_STANDING)
                && !(object_p->state & STATE_IN_AIR) && !(opp_p->state & STATE_IN_AIR) && opp_p->current_move != LAND_MOVE)
        {
            int iRand = rand_pete() % 2;                                        // our name

            AI_Flag_Manage(player, AI_CLEAR_EVENTS | AI_CLEAR_TEST_REC | AI_CLEAR_ALL_SEQ);

            if (iRand == 0)
            {
                g_Gen_Seq[player][SEQ_THROW].iActive = 1;
            }
            else
            {
                g_Gen_Seq[player][SEQ_B_THROW].iActive = 1;
            }
        }
        break;

    case 1:
        if (object_p->current_move == THROW_MISS_MOVE || object_p->current_move == THROW_MOVE)
        {
            AI[player].Learn.iThrow_Value--;
        }
        else if (object_p->current_move == ATTACK_MOVE
                && object_p->animation_info.frame > anim_p_info[object_p->animation_info.current_animation]->hit_on_frame)
        {
            AI[player].Learn.iThrow_Value++;
        }
        break;

    case 2:
        AI[player].Learn.iThrow_Value--;
        AI[player].Learn.iThrow_Broken_f = 0;
        break;

    case 3:
        AI[player].Learn.iThrow_Value--;
        AI[player].Learn.iThrow_Broken_f = 0;
        break;
    }
}
