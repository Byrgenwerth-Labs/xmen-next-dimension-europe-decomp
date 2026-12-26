// main_not.cpp -- hits: who is hit by what, how the one who is hit reacts, what it costs; blocking, stunning, dying; and starting animations

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

#define NUM_STUNS 17                    // our name; the animations of g_pStun_Types
#define STATE_BLOCKING 0x8              // our name; only in pre_hit_state: the hit was blocked

static void start_throw_hit3_animation(int i, int opp, int anim_i, int anim_opp, int frame, int steps);

int game_paused_f = 0;
int g_anim_request_f = 0;

// The move of a fighter who is hit, by the side: from the front, the back, the left and the right
MOVE_ENUM hard_high_hit_list[4] = { HIT_HIGH_HARDF_MOVE, HIT_HIGH_HARDB_MOVE, HIT_HIGH_HARDL_MOVE, HIT_HIGH_HARDR_MOVE };
MOVE_ENUM hard_mid_hit_list[4] = { HIT_MID_HARDF_MOVE, HIT_MID_HARDB_MOVE, HIT_MID_HARDL_MOVE, HIT_MID_HARDR_MOVE };
MOVE_ENUM high_hit_list[4] = { HIT_HIGHF_MOVE, HIT_HIGHB_MOVE, HIT_HIGHL_MOVE, HIT_HIGHR_MOVE };
MOVE_ENUM mid_hit_list[4] = { HIT_MIDF_MOVE, HIT_MIDB_MOVE, HIT_MIDL_MOVE, HIT_MIDR_MOVE };
MOVE_ENUM low_hit_list[4] = { HIT_LOWF_MOVE, HIT_LOWB_MOVE, HIT_LOWL_MOVE, HIT_LOWR_MOVE };
MOVE_ENUM hard_crouch_hit_list[4] = { HIT_CROUCH_HARDF_MOVE, HIT_CROUCH_HARDB_MOVE, HIT_CROUCH_HARDL_MOVE, HIT_CROUCH_HARDR_MOVE };
MOVE_ENUM high_crouch_hit_list[4] = { HIT_CROUCHF_MOVE, HIT_CROUCHB_MOVE, HIT_CROUCHL_MOVE, HIT_CROUCHR_MOVE };
MOVE_ENUM low_crouch_hit_list[4] = { HIT_CROUCH_LOWF_MOVE, HIT_CROUCH_LOWB_MOVE, HIT_CROUCH_LOWL_MOVE, HIT_CROUCH_LOWR_MOVE };

// The side of a hit, as get_reaction_direction gives it, for one who has turned to the left or to the right
char left_dir_adjust[] = { 3, 2, 0, 1 };
char right_dir_adjust[] = { 2, 3, 1, 0 };

// The animations of a hit, by the character and its reaction: standing and crouching
short reaction_anim_convert[25][20][2] = {
    {
        { CYCLOPS_B00_SRCF_ANIM, CYCLOPS_C00_CRCF_ANIM },
        { CYCLOPS_B10_SRCF_ANIM, CYCLOPS_C00_CRCF_ANIM },
        { CYCLOPS_B20_SRCF_ANIM, CYCLOPS_C00_CRCF_ANIM },
        { CYCLOPS_B20_SRCF_ANIM, CYCLOPS_B20_SRCF_ANIM },
        { CYCLOPS_B30_SRCF_ANIM, CYCLOPS_C10_CRCF_ANIM },
        { CYCLOPS_B20_SRCF_ANIM, CYCLOPS_C10_CRCF_ANIM },
        { CYCLOPS_B20_SRCF_ANIM, CYCLOPS_C10_CRCF_ANIM },
        { CYCLOPS_B00_SRCF_ANIM, CYCLOPS_C10_CRCF_ANIM },
        { CYCLOPS_B00_SRCF_ANIM, CYCLOPS_C10_CRCF_ANIM },
        { CYCLOPS_B40_SRCB_ANIM, CYCLOPS_C00_CRCF_ANIM },
        { CYCLOPS_B50_SRCL_ANIM, CYCLOPS_C20_CRCL_ANIM },
        { CYCLOPS_B50_SRCL_ANIM, CYCLOPS_C20_CRCL_ANIM },
        { CYCLOPS_B60_SRCL_ANIM, CYCLOPS_C20_CRCL_ANIM },
        { CYCLOPS_B60_SRCL_ANIM, CYCLOPS_C20_CRCL_ANIM },
        { CYCLOPS_B70_SRCL_ANIM, CYCLOPS_C30_CRCL_ANIM },
        { CYCLOPS_B60_SRCL_ANIM, CYCLOPS_C30_CRCL_ANIM },
        { CYCLOPS_B60_SRCL_ANIM, CYCLOPS_C30_CRCL_ANIM },
        { CYCLOPS_B50_SRCL_ANIM, CYCLOPS_C30_CRCL_ANIM },
        { CYCLOPS_B50_SRCL_ANIM, CYCLOPS_C30_CRCL_ANIM },
        { CYCLOPS_B80_SRCR_ANIM, CYCLOPS_C20_CRCL_ANIM }
    },
    {
        { WOLVERI_B00_SRCF_ANIM, WOLVERI_C00_CRCF_ANIM },
        { WOLVERI_B10_SRCF_ANIM, WOLVERI_C00_CRCF_ANIM },
        { WOLVERI_B20_SRCF_ANIM, WOLVERI_C00_CRCF_ANIM },
        { WOLVERI_B20_SRCF_ANIM, WOLVERI_B20_SRCF_ANIM },
        { WOLVERI_B30_SRCF_ANIM, WOLVERI_C10_CRCF_ANIM },
        { WOLVERI_B20_SRCF_ANIM, WOLVERI_C10_CRCF_ANIM },
        { WOLVERI_B20_SRCF_ANIM, WOLVERI_C10_CRCF_ANIM },
        { WOLVERI_B00_SRCF_ANIM, WOLVERI_C10_CRCF_ANIM },
        { WOLVERI_B00_SRCF_ANIM, WOLVERI_C10_CRCF_ANIM },
        { WOLVERI_B40_SRCB_ANIM, WOLVERI_C00_CRCF_ANIM },
        { WOLVERI_B50_SRCL_ANIM, WOLVERI_C20_CRCL_ANIM },
        { WOLVERI_B50_SRCL_ANIM, WOLVERI_C20_CRCL_ANIM },
        { WOLVERI_B60_SRCL_ANIM, WOLVERI_C20_CRCL_ANIM },
        { WOLVERI_B60_SRCL_ANIM, WOLVERI_C20_CRCL_ANIM },
        { WOLVERI_B70_SRCL_ANIM, WOLVERI_C30_CRCL_ANIM },
        { WOLVERI_B60_SRCL_ANIM, WOLVERI_C30_CRCL_ANIM },
        { WOLVERI_B60_SRCL_ANIM, WOLVERI_C30_CRCL_ANIM },
        { WOLVERI_B50_SRCL_ANIM, WOLVERI_C30_CRCL_ANIM },
        { WOLVERI_B50_SRCL_ANIM, WOLVERI_C30_CRCL_ANIM },
        { WOLVERI_B80_SRCR_ANIM, WOLVERI_C20_CRCL_ANIM }
    },
    {
        { GAMBIT_B00_SRCF_ANIM, GAMBIT_C00_CRCF_ANIM },
        { GAMBIT_B10_SRCF_ANIM, GAMBIT_C00_CRCF_ANIM },
        { GAMBIT_B20_SRCF_ANIM, GAMBIT_C00_CRCF_ANIM },
        { GAMBIT_B20_SRCF_ANIM, GAMBIT_B20_SRCF_ANIM },
        { GAMBIT_B30_SRCF_ANIM, GAMBIT_C10_CRCF_ANIM },
        { GAMBIT_B20_SRCF_ANIM, GAMBIT_C10_CRCF_ANIM },
        { GAMBIT_B20_SRCF_ANIM, GAMBIT_C10_CRCF_ANIM },
        { GAMBIT_B00_SRCF_ANIM, GAMBIT_C10_CRCF_ANIM },
        { GAMBIT_B00_SRCF_ANIM, GAMBIT_C10_CRCF_ANIM },
        { GAMBIT_B40_SRCB_ANIM, GAMBIT_C00_CRCF_ANIM },
        { GAMBIT_B50_SRCL_ANIM, GAMBIT_C20_CRCL_ANIM },
        { GAMBIT_B50_SRCL_ANIM, GAMBIT_C20_CRCL_ANIM },
        { GAMBIT_B60_SRCL_ANIM, GAMBIT_C20_CRCL_ANIM },
        { GAMBIT_B60_SRCL_ANIM, GAMBIT_C20_CRCL_ANIM },
        { GAMBIT_B70_SRCL_ANIM, GAMBIT_C30_CRCL_ANIM },
        { GAMBIT_B60_SRCL_ANIM, GAMBIT_C30_CRCL_ANIM },
        { GAMBIT_B60_SRCL_ANIM, GAMBIT_C30_CRCL_ANIM },
        { GAMBIT_B50_SRCL_ANIM, GAMBIT_C30_CRCL_ANIM },
        { GAMBIT_B50_SRCL_ANIM, GAMBIT_C30_CRCL_ANIM },
        { GAMBIT_B80_SRCR_ANIM, GAMBIT_C20_CRCL_ANIM }
    },
    {
        { STORM_B00_SRCF_ANIM, STORM_C00_CRCF_ANIM },
        { STORM_B10_SRCF_ANIM, STORM_C00_CRCF_ANIM },
        { STORM_B20_SRCF_ANIM, STORM_C00_CRCF_ANIM },
        { STORM_B20_SRCF_ANIM, STORM_B20_SRCF_ANIM },
        { STORM_B30_SRCF_ANIM, STORM_C10_CRCF_ANIM },
        { STORM_B20_SRCF_ANIM, STORM_C10_CRCF_ANIM },
        { STORM_B20_SRCF_ANIM, STORM_C10_CRCF_ANIM },
        { STORM_B00_SRCF_ANIM, STORM_C10_CRCF_ANIM },
        { STORM_B00_SRCF_ANIM, STORM_C10_CRCF_ANIM },
        { STORM_B40_SRCB_ANIM, STORM_C00_CRCF_ANIM },
        { STORM_B50_SRCL_ANIM, STORM_C20_CRCL_ANIM },
        { STORM_B50_SRCL_ANIM, STORM_C20_CRCL_ANIM },
        { STORM_B60_SRCL_ANIM, STORM_C20_CRCL_ANIM },
        { STORM_B60_SRCL_ANIM, STORM_C20_CRCL_ANIM },
        { STORM_B70_SRCL_ANIM, STORM_C30_CRCL_ANIM },
        { STORM_B60_SRCL_ANIM, STORM_C30_CRCL_ANIM },
        { STORM_B60_SRCL_ANIM, STORM_C30_CRCL_ANIM },
        { STORM_B50_SRCL_ANIM, STORM_C30_CRCL_ANIM },
        { STORM_B50_SRCL_ANIM, STORM_C30_CRCL_ANIM },
        { STORM_B80_SRCR_ANIM, STORM_C20_CRCL_ANIM }
    },
    {
        { BEAST_B00_SRCF_ANIM, BEAST_C00_CRCF_ANIM },
        { BEAST_B10_SRCF_ANIM, BEAST_C00_CRCF_ANIM },
        { BEAST_B20_SRCF_ANIM, BEAST_C00_CRCF_ANIM },
        { BEAST_B20_SRCF_ANIM, BEAST_B20_SRCF_ANIM },
        { BEAST_B30_SRCF_ANIM, BEAST_C10_CRCF_ANIM },
        { BEAST_B20_SRCF_ANIM, BEAST_C10_CRCF_ANIM },
        { BEAST_B20_SRCF_ANIM, BEAST_C10_CRCF_ANIM },
        { BEAST_B00_SRCF_ANIM, BEAST_C10_CRCF_ANIM },
        { BEAST_B00_SRCF_ANIM, BEAST_C10_CRCF_ANIM },
        { BEAST_B40_SRCB_ANIM, BEAST_C00_CRCF_ANIM },
        { BEAST_B50_SRCL_ANIM, BEAST_C20_CRCL_ANIM },
        { BEAST_B50_SRCL_ANIM, BEAST_C20_CRCL_ANIM },
        { BEAST_B60_SRCL_ANIM, BEAST_C20_CRCL_ANIM },
        { BEAST_B60_SRCL_ANIM, BEAST_C20_CRCL_ANIM },
        { BEAST_B70_SRCL_ANIM, BEAST_C30_CRCL_ANIM },
        { BEAST_B60_SRCL_ANIM, BEAST_C30_CRCL_ANIM },
        { BEAST_B60_SRCL_ANIM, BEAST_C30_CRCL_ANIM },
        { BEAST_B50_SRCL_ANIM, BEAST_C30_CRCL_ANIM },
        { BEAST_B50_SRCL_ANIM, BEAST_C30_CRCL_ANIM },
        { BEAST_B80_SRCR_ANIM, BEAST_C20_CRCL_ANIM }
    },
    {
        { PHOENIX_B00_SRCF_ANIM, PHOENIX_C00_CRCF_ANIM },
        { PHOENIX_B10_SRCF_ANIM, PHOENIX_C00_CRCF_ANIM },
        { PHOENIX_B20_SRCF_ANIM, PHOENIX_C00_CRCF_ANIM },
        { PHOENIX_B20_SRCF_ANIM, PHOENIX_B20_SRCF_ANIM },
        { PHOENIX_B30_SRCF_ANIM, PHOENIX_C10_CRCF_ANIM },
        { PHOENIX_B20_SRCF_ANIM, PHOENIX_C10_CRCF_ANIM },
        { PHOENIX_B20_SRCF_ANIM, PHOENIX_C10_CRCF_ANIM },
        { PHOENIX_B00_SRCF_ANIM, PHOENIX_C10_CRCF_ANIM },
        { PHOENIX_B00_SRCF_ANIM, PHOENIX_C10_CRCF_ANIM },
        { PHOENIX_B40_SRCB_ANIM, PHOENIX_C00_CRCF_ANIM },
        { PHOENIX_B50_SRCL_ANIM, PHOENIX_C20_CRCL_ANIM },
        { PHOENIX_B50_SRCL_ANIM, PHOENIX_C20_CRCL_ANIM },
        { PHOENIX_B60_SRCL_ANIM, PHOENIX_C20_CRCL_ANIM },
        { PHOENIX_B60_SRCL_ANIM, PHOENIX_C20_CRCL_ANIM },
        { PHOENIX_B70_SRCL_ANIM, PHOENIX_C30_CRCL_ANIM },
        { PHOENIX_B60_SRCL_ANIM, PHOENIX_C30_CRCL_ANIM },
        { PHOENIX_B60_SRCL_ANIM, PHOENIX_C30_CRCL_ANIM },
        { PHOENIX_B50_SRCL_ANIM, PHOENIX_C30_CRCL_ANIM },
        { PHOENIX_B50_SRCL_ANIM, PHOENIX_C30_CRCL_ANIM },
        { PHOENIX_B80_SRCR_ANIM, PHOENIX_C20_CRCL_ANIM }
    },
    {
        { TOAD_B00_SRCF_ANIM, TOAD_C00_CRCF_ANIM },
        { TOAD_B10_SRCF_ANIM, TOAD_C00_CRCF_ANIM },
        { TOAD_B20_SRCF_ANIM, TOAD_C00_CRCF_ANIM },
        { TOAD_B20_SRCF_ANIM, TOAD_B20_SRCF_ANIM },
        { TOAD_B30_SRCF_ANIM, TOAD_C10_CRCF_ANIM },
        { TOAD_B20_SRCF_ANIM, TOAD_C10_CRCF_ANIM },
        { TOAD_B20_SRCF_ANIM, TOAD_C10_CRCF_ANIM },
        { TOAD_B00_SRCF_ANIM, TOAD_C10_CRCF_ANIM },
        { TOAD_B00_SRCF_ANIM, TOAD_C10_CRCF_ANIM },
        { TOAD_B40_SRCB_ANIM, TOAD_C00_CRCF_ANIM },
        { TOAD_B50_SRCL_ANIM, TOAD_C20_CRCL_ANIM },
        { TOAD_B50_SRCL_ANIM, TOAD_C20_CRCL_ANIM },
        { TOAD_B60_SRCL_ANIM, TOAD_C20_CRCL_ANIM },
        { TOAD_B60_SRCL_ANIM, TOAD_C20_CRCL_ANIM },
        { TOAD_B70_SRCL_ANIM, TOAD_C30_CRCL_ANIM },
        { TOAD_B60_SRCL_ANIM, TOAD_C30_CRCL_ANIM },
        { TOAD_B60_SRCL_ANIM, TOAD_C30_CRCL_ANIM },
        { TOAD_B50_SRCL_ANIM, TOAD_C30_CRCL_ANIM },
        { TOAD_B50_SRCL_ANIM, TOAD_C30_CRCL_ANIM },
        { TOAD_B80_SRCR_ANIM, TOAD_C20_CRCL_ANIM }
    },
    {
        { MYSTIQU_B00_SRCF_ANIM, MYSTIQU_C00_CRCF_ANIM },
        { MYSTIQU_B10_SRCF_ANIM, MYSTIQU_C00_CRCF_ANIM },
        { MYSTIQU_B20_SRCF_ANIM, MYSTIQU_C00_CRCF_ANIM },
        { MYSTIQU_B20_SRCF_ANIM, MYSTIQU_B20_SRCF_ANIM },
        { MYSTIQU_B30_SRCF_ANIM, MYSTIQU_C10_CRCF_ANIM },
        { MYSTIQU_B20_SRCF_ANIM, MYSTIQU_C10_CRCF_ANIM },
        { MYSTIQU_B20_SRCF_ANIM, MYSTIQU_C10_CRCF_ANIM },
        { MYSTIQU_B00_SRCF_ANIM, MYSTIQU_C10_CRCF_ANIM },
        { MYSTIQU_B00_SRCF_ANIM, MYSTIQU_C10_CRCF_ANIM },
        { MYSTIQU_B40_SRCB_ANIM, MYSTIQU_C00_CRCF_ANIM },
        { MYSTIQU_B50_SRCL_ANIM, MYSTIQU_C20_CRCL_ANIM },
        { MYSTIQU_B50_SRCL_ANIM, MYSTIQU_C20_CRCL_ANIM },
        { MYSTIQU_B60_SRCL_ANIM, MYSTIQU_C20_CRCL_ANIM },
        { MYSTIQU_B60_SRCL_ANIM, MYSTIQU_C20_CRCL_ANIM },
        { MYSTIQU_B70_SRCL_ANIM, MYSTIQU_C30_CRCL_ANIM },
        { MYSTIQU_B60_SRCL_ANIM, MYSTIQU_C30_CRCL_ANIM },
        { MYSTIQU_B60_SRCL_ANIM, MYSTIQU_C30_CRCL_ANIM },
        { MYSTIQU_B50_SRCL_ANIM, MYSTIQU_C30_CRCL_ANIM },
        { MYSTIQU_B50_SRCL_ANIM, MYSTIQU_C30_CRCL_ANIM },
        { MYSTIQU_B80_SRCR_ANIM, MYSTIQU_C20_CRCL_ANIM }
    },
    {
        { SABRETO_B00_SRCF_ANIM, SABRETO_C00_CRCF_ANIM },
        { SABRETO_B10_SRCF_ANIM, SABRETO_C00_CRCF_ANIM },
        { SABRETO_B20_SRCF_ANIM, SABRETO_C00_CRCF_ANIM },
        { SABRETO_B20_SRCF_ANIM, SABRETO_B20_SRCF_ANIM },
        { SABRETO_B30_SRCF_ANIM, SABRETO_C10_CRCF_ANIM },
        { SABRETO_B20_SRCF_ANIM, SABRETO_C10_CRCF_ANIM },
        { SABRETO_B20_SRCF_ANIM, SABRETO_C10_CRCF_ANIM },
        { SABRETO_B00_SRCF_ANIM, SABRETO_C10_CRCF_ANIM },
        { SABRETO_B00_SRCF_ANIM, SABRETO_C10_CRCF_ANIM },
        { SABRETO_B40_SRCB_ANIM, SABRETO_C00_CRCF_ANIM },
        { SABRETO_B50_SRCL_ANIM, SABRETO_C20_CRCL_ANIM },
        { SABRETO_B50_SRCL_ANIM, SABRETO_C20_CRCL_ANIM },
        { SABRETO_B60_SRCL_ANIM, SABRETO_C20_CRCL_ANIM },
        { SABRETO_B60_SRCL_ANIM, SABRETO_C20_CRCL_ANIM },
        { SABRETO_B70_SRCL_ANIM, SABRETO_C30_CRCL_ANIM },
        { SABRETO_B60_SRCL_ANIM, SABRETO_C30_CRCL_ANIM },
        { SABRETO_B60_SRCL_ANIM, SABRETO_C30_CRCL_ANIM },
        { SABRETO_B50_SRCL_ANIM, SABRETO_C30_CRCL_ANIM },
        { SABRETO_B50_SRCL_ANIM, SABRETO_C30_CRCL_ANIM },
        { SABRETO_B80_SRCR_ANIM, SABRETO_C20_CRCL_ANIM }
    },
    {
        { MAGNETO_B00_SRCF_ANIM, MAGNETO_C00_CRCF_ANIM },
        { MAGNETO_B10_SRCF_ANIM, MAGNETO_C00_CRCF_ANIM },
        { MAGNETO_B20_SRCF_ANIM, MAGNETO_C00_CRCF_ANIM },
        { MAGNETO_B20_SRCF_ANIM, MAGNETO_B20_SRCF_ANIM },
        { MAGNETO_B30_SRCF_ANIM, MAGNETO_C10_CRCF_ANIM },
        { MAGNETO_B20_SRCF_ANIM, MAGNETO_C10_CRCF_ANIM },
        { MAGNETO_B20_SRCF_ANIM, MAGNETO_C10_CRCF_ANIM },
        { MAGNETO_B00_SRCF_ANIM, MAGNETO_C10_CRCF_ANIM },
        { MAGNETO_B00_SRCF_ANIM, MAGNETO_C10_CRCF_ANIM },
        { MAGNETO_B40_SRCB_ANIM, MAGNETO_C00_CRCF_ANIM },
        { MAGNETO_B50_SRCL_ANIM, MAGNETO_C20_CRCL_ANIM },
        { MAGNETO_B50_SRCL_ANIM, MAGNETO_C20_CRCL_ANIM },
        { MAGNETO_B60_SRCL_ANIM, MAGNETO_C20_CRCL_ANIM },
        { MAGNETO_B60_SRCL_ANIM, MAGNETO_C20_CRCL_ANIM },
        { MAGNETO_B70_SRCL_ANIM, MAGNETO_C30_CRCL_ANIM },
        { MAGNETO_B60_SRCL_ANIM, MAGNETO_C30_CRCL_ANIM },
        { MAGNETO_B60_SRCL_ANIM, MAGNETO_C30_CRCL_ANIM },
        { MAGNETO_B50_SRCL_ANIM, MAGNETO_C30_CRCL_ANIM },
        { MAGNETO_B50_SRCL_ANIM, MAGNETO_C30_CRCL_ANIM },
        { MAGNETO_B80_SRCR_ANIM, MAGNETO_C20_CRCL_ANIM }
    },
    {
        { NIGHTCR_B00_SRCF_ANIM, NIGHTCR_C00_CRCF_ANIM },
        { NIGHTCR_B10_SRCF_ANIM, NIGHTCR_C00_CRCF_ANIM },
        { NIGHTCR_B20_SRCF_ANIM, NIGHTCR_C00_CRCF_ANIM },
        { NIGHTCR_B20_SRCF_ANIM, NIGHTCR_B20_SRCF_ANIM },
        { NIGHTCR_B30_SRCF_ANIM, NIGHTCR_C10_CRCF_ANIM },
        { NIGHTCR_B20_SRCF_ANIM, NIGHTCR_C10_CRCF_ANIM },
        { NIGHTCR_B20_SRCF_ANIM, NIGHTCR_C10_CRCF_ANIM },
        { NIGHTCR_B00_SRCF_ANIM, NIGHTCR_C10_CRCF_ANIM },
        { NIGHTCR_B00_SRCF_ANIM, NIGHTCR_C10_CRCF_ANIM },
        { NIGHTCR_B40_SRCB_ANIM, NIGHTCR_C00_CRCF_ANIM },
        { NIGHTCR_B50_SRCL_ANIM, NIGHTCR_C20_CRCL_ANIM },
        { NIGHTCR_B50_SRCL_ANIM, NIGHTCR_C20_CRCL_ANIM },
        { NIGHTCR_B60_SRCL_ANIM, NIGHTCR_C20_CRCL_ANIM },
        { NIGHTCR_B60_SRCL_ANIM, NIGHTCR_C20_CRCL_ANIM },
        { NIGHTCR_B70_SRCL_ANIM, NIGHTCR_C30_CRCL_ANIM },
        { NIGHTCR_B60_SRCL_ANIM, NIGHTCR_C30_CRCL_ANIM },
        { NIGHTCR_B60_SRCL_ANIM, NIGHTCR_C30_CRCL_ANIM },
        { NIGHTCR_B50_SRCL_ANIM, NIGHTCR_C30_CRCL_ANIM },
        { NIGHTCR_B50_SRCL_ANIM, NIGHTCR_C30_CRCL_ANIM },
        { NIGHTCR_B80_SRCR_ANIM, NIGHTCR_C20_CRCL_ANIM }
    },
    {
        { ROGUE_B00_SRCF_ANIM, ROGUE_C00_CRCF_ANIM },
        { ROGUE_B10_SRCF_ANIM, ROGUE_C00_CRCF_ANIM },
        { ROGUE_B20_SRCF_ANIM, ROGUE_C00_CRCF_ANIM },
        { ROGUE_B20_SRCF_ANIM, ROGUE_B20_SRCF_ANIM },
        { ROGUE_B30_SRCF_ANIM, ROGUE_C10_CRCF_ANIM },
        { ROGUE_B20_SRCF_ANIM, ROGUE_C10_CRCF_ANIM },
        { ROGUE_B20_SRCF_ANIM, ROGUE_C10_CRCF_ANIM },
        { ROGUE_B00_SRCF_ANIM, ROGUE_C10_CRCF_ANIM },
        { ROGUE_B00_SRCF_ANIM, ROGUE_C10_CRCF_ANIM },
        { ROGUE_B40_SRCB_ANIM, ROGUE_C00_CRCF_ANIM },
        { ROGUE_B50_SRCL_ANIM, ROGUE_C20_CRCL_ANIM },
        { ROGUE_B50_SRCL_ANIM, ROGUE_C20_CRCL_ANIM },
        { ROGUE_B60_SRCL_ANIM, ROGUE_C20_CRCL_ANIM },
        { ROGUE_B60_SRCL_ANIM, ROGUE_C20_CRCL_ANIM },
        { ROGUE_B70_SRCL_ANIM, ROGUE_C30_CRCL_ANIM },
        { ROGUE_B60_SRCL_ANIM, ROGUE_C30_CRCL_ANIM },
        { ROGUE_B60_SRCL_ANIM, ROGUE_C30_CRCL_ANIM },
        { ROGUE_B50_SRCL_ANIM, ROGUE_C30_CRCL_ANIM },
        { ROGUE_B50_SRCL_ANIM, ROGUE_C30_CRCL_ANIM },
        { ROGUE_B80_SRCR_ANIM, ROGUE_C20_CRCL_ANIM }
    },
    {
        { FORGE_B00_SRCF_ANIM, FORGE_C00_CRCF_ANIM },
        { FORGE_B10_SRCF_ANIM, FORGE_C00_CRCF_ANIM },
        { FORGE_B20_SRCF_ANIM, FORGE_C00_CRCF_ANIM },
        { FORGE_B20_SRCF_ANIM, FORGE_B20_SRCF_ANIM },
        { FORGE_B30_SRCF_ANIM, FORGE_C10_CRCF_ANIM },
        { FORGE_B20_SRCF_ANIM, FORGE_C10_CRCF_ANIM },
        { FORGE_B20_SRCF_ANIM, FORGE_C10_CRCF_ANIM },
        { FORGE_B00_SRCF_ANIM, FORGE_C10_CRCF_ANIM },
        { FORGE_B00_SRCF_ANIM, FORGE_C10_CRCF_ANIM },
        { FORGE_B40_SRCB_ANIM, FORGE_C00_CRCF_ANIM },
        { FORGE_B50_SRCL_ANIM, FORGE_C20_CRCL_ANIM },
        { FORGE_B50_SRCL_ANIM, FORGE_C20_CRCL_ANIM },
        { FORGE_B60_SRCL_ANIM, FORGE_C20_CRCL_ANIM },
        { FORGE_B60_SRCL_ANIM, FORGE_C20_CRCL_ANIM },
        { FORGE_B70_SRCL_ANIM, FORGE_C30_CRCL_ANIM },
        { FORGE_B60_SRCL_ANIM, FORGE_C30_CRCL_ANIM },
        { FORGE_B60_SRCL_ANIM, FORGE_C30_CRCL_ANIM },
        { FORGE_B50_SRCL_ANIM, FORGE_C30_CRCL_ANIM },
        { FORGE_B50_SRCL_ANIM, FORGE_C30_CRCL_ANIM },
        { FORGE_B80_SRCR_ANIM, FORGE_C20_CRCL_ANIM }
    },
    {
        { JUGGERN_B00_SRCF_ANIM, JUGGERN_C00_CRCF_ANIM },
        { JUGGERN_B10_SRCF_ANIM, JUGGERN_C00_CRCF_ANIM },
        { JUGGERN_B20_SRCF_ANIM, JUGGERN_C00_CRCF_ANIM },
        { JUGGERN_B20_SRCF_ANIM, JUGGERN_B20_SRCF_ANIM },
        { JUGGERN_B30_SRCF_ANIM, JUGGERN_C10_CRCF_ANIM },
        { JUGGERN_B20_SRCF_ANIM, JUGGERN_C10_CRCF_ANIM },
        { JUGGERN_B20_SRCF_ANIM, JUGGERN_C10_CRCF_ANIM },
        { JUGGERN_B00_SRCF_ANIM, JUGGERN_C10_CRCF_ANIM },
        { JUGGERN_B00_SRCF_ANIM, JUGGERN_C10_CRCF_ANIM },
        { JUGGERN_B40_SRCB_ANIM, JUGGERN_C00_CRCF_ANIM },
        { JUGGERN_B50_SRCL_ANIM, JUGGERN_C20_CRCL_ANIM },
        { JUGGERN_B50_SRCL_ANIM, JUGGERN_C20_CRCL_ANIM },
        { JUGGERN_B60_SRCL_ANIM, JUGGERN_C20_CRCL_ANIM },
        { JUGGERN_B60_SRCL_ANIM, JUGGERN_C20_CRCL_ANIM },
        { JUGGERN_B70_SRCL_ANIM, JUGGERN_C30_CRCL_ANIM },
        { JUGGERN_B60_SRCL_ANIM, JUGGERN_C30_CRCL_ANIM },
        { JUGGERN_B60_SRCL_ANIM, JUGGERN_C30_CRCL_ANIM },
        { JUGGERN_B50_SRCL_ANIM, JUGGERN_C30_CRCL_ANIM },
        { JUGGERN_B50_SRCL_ANIM, JUGGERN_C30_CRCL_ANIM },
        { JUGGERN_B80_SRCR_ANIM, JUGGERN_C20_CRCL_ANIM }
    },
    {
        { PSYLOCK_B00_SRCF_ANIM, PSYLOCK_C00_CRCF_ANIM },
        { PSYLOCK_B10_SRCF_ANIM, PSYLOCK_C00_CRCF_ANIM },
        { PSYLOCK_B20_SRCF_ANIM, PSYLOCK_C00_CRCF_ANIM },
        { PSYLOCK_B20_SRCF_ANIM, PSYLOCK_B20_SRCF_ANIM },
        { PSYLOCK_B30_SRCF_ANIM, PSYLOCK_C10_CRCF_ANIM },
        { PSYLOCK_B20_SRCF_ANIM, PSYLOCK_C10_CRCF_ANIM },
        { PSYLOCK_B20_SRCF_ANIM, PSYLOCK_C10_CRCF_ANIM },
        { PSYLOCK_B00_SRCF_ANIM, PSYLOCK_C10_CRCF_ANIM },
        { PSYLOCK_B00_SRCF_ANIM, PSYLOCK_C10_CRCF_ANIM },
        { PSYLOCK_B40_SRCB_ANIM, PSYLOCK_C00_CRCF_ANIM },
        { PSYLOCK_B50_SRCL_ANIM, PSYLOCK_C20_CRCL_ANIM },
        { PSYLOCK_B50_SRCL_ANIM, PSYLOCK_C20_CRCL_ANIM },
        { PSYLOCK_B60_SRCL_ANIM, PSYLOCK_C20_CRCL_ANIM },
        { PSYLOCK_B60_SRCL_ANIM, PSYLOCK_C20_CRCL_ANIM },
        { PSYLOCK_B70_SRCL_ANIM, PSYLOCK_C30_CRCL_ANIM },
        { PSYLOCK_B60_SRCL_ANIM, PSYLOCK_C30_CRCL_ANIM },
        { PSYLOCK_B60_SRCL_ANIM, PSYLOCK_C30_CRCL_ANIM },
        { PSYLOCK_B50_SRCL_ANIM, PSYLOCK_C30_CRCL_ANIM },
        { PSYLOCK_B50_SRCL_ANIM, PSYLOCK_C30_CRCL_ANIM },
        { PSYLOCK_B80_SRCR_ANIM, PSYLOCK_C20_CRCL_ANIM }
    },
    {
        { HAVOK_B00_SRCF_ANIM, HAVOK_C00_CRCF_ANIM },
        { HAVOK_B10_SRCF_ANIM, HAVOK_C00_CRCF_ANIM },
        { HAVOK_B20_SRCF_ANIM, HAVOK_C00_CRCF_ANIM },
        { HAVOK_B20_SRCF_ANIM, HAVOK_B20_SRCF_ANIM },
        { HAVOK_B30_SRCF_ANIM, HAVOK_C10_CRCF_ANIM },
        { HAVOK_B20_SRCF_ANIM, HAVOK_C10_CRCF_ANIM },
        { HAVOK_B20_SRCF_ANIM, HAVOK_C10_CRCF_ANIM },
        { HAVOK_B00_SRCF_ANIM, HAVOK_C10_CRCF_ANIM },
        { HAVOK_B00_SRCF_ANIM, HAVOK_C10_CRCF_ANIM },
        { HAVOK_B40_SRCB_ANIM, HAVOK_C00_CRCF_ANIM },
        { HAVOK_B50_SRCL_ANIM, HAVOK_C20_CRCL_ANIM },
        { HAVOK_B50_SRCL_ANIM, HAVOK_C20_CRCL_ANIM },
        { HAVOK_B60_SRCL_ANIM, HAVOK_C20_CRCL_ANIM },
        { HAVOK_B60_SRCL_ANIM, HAVOK_C20_CRCL_ANIM },
        { HAVOK_B70_SRCL_ANIM, HAVOK_C30_CRCL_ANIM },
        { HAVOK_B60_SRCL_ANIM, HAVOK_C30_CRCL_ANIM },
        { HAVOK_B60_SRCL_ANIM, HAVOK_C30_CRCL_ANIM },
        { HAVOK_B50_SRCL_ANIM, HAVOK_C30_CRCL_ANIM },
        { HAVOK_B50_SRCL_ANIM, HAVOK_C30_CRCL_ANIM },
        { HAVOK_B80_SRCR_ANIM, HAVOK_C20_CRCL_ANIM }
    },
    {
        { LADYDEA_B00_SRCF_ANIM, LADYDEA_C00_CRCF_ANIM },
        { LADYDEA_B10_SRCF_ANIM, LADYDEA_C00_CRCF_ANIM },
        { LADYDEA_B20_SRCF_ANIM, LADYDEA_C00_CRCF_ANIM },
        { LADYDEA_B20_SRCF_ANIM, LADYDEA_B20_SRCF_ANIM },
        { LADYDEA_B30_SRCF_ANIM, LADYDEA_C10_CRCF_ANIM },
        { LADYDEA_B20_SRCF_ANIM, LADYDEA_C10_CRCF_ANIM },
        { LADYDEA_B20_SRCF_ANIM, LADYDEA_C10_CRCF_ANIM },
        { LADYDEA_B00_SRCF_ANIM, LADYDEA_C10_CRCF_ANIM },
        { LADYDEA_B00_SRCF_ANIM, LADYDEA_C10_CRCF_ANIM },
        { LADYDEA_B40_SRCB_ANIM, LADYDEA_C00_CRCF_ANIM },
        { LADYDEA_B50_SRCL_ANIM, LADYDEA_C20_CRCL_ANIM },
        { LADYDEA_B50_SRCL_ANIM, LADYDEA_C20_CRCL_ANIM },
        { LADYDEA_B60_SRCL_ANIM, LADYDEA_C20_CRCL_ANIM },
        { LADYDEA_B60_SRCL_ANIM, LADYDEA_C20_CRCL_ANIM },
        { LADYDEA_B70_SRCL_ANIM, LADYDEA_C30_CRCL_ANIM },
        { LADYDEA_B60_SRCL_ANIM, LADYDEA_C30_CRCL_ANIM },
        { LADYDEA_B60_SRCL_ANIM, LADYDEA_C30_CRCL_ANIM },
        { LADYDEA_B50_SRCL_ANIM, LADYDEA_C30_CRCL_ANIM },
        { LADYDEA_B50_SRCL_ANIM, LADYDEA_C30_CRCL_ANIM },
        { LADYDEA_B80_SRCR_ANIM, LADYDEA_C20_CRCL_ANIM }
    },
    {
        { BPSYLOC_B00_SRCF_ANIM, BPSYLOC_C00_CRCF_ANIM },
        { BPSYLOC_B10_SRCF_ANIM, BPSYLOC_C00_CRCF_ANIM },
        { BPSYLOC_B20_SRCF_ANIM, BPSYLOC_C00_CRCF_ANIM },
        { BPSYLOC_B20_SRCF_ANIM, BPSYLOC_B20_SRCF_ANIM },
        { BPSYLOC_B30_SRCF_ANIM, BPSYLOC_C10_CRCF_ANIM },
        { BPSYLOC_B20_SRCF_ANIM, BPSYLOC_C10_CRCF_ANIM },
        { BPSYLOC_B20_SRCF_ANIM, BPSYLOC_C10_CRCF_ANIM },
        { BPSYLOC_B00_SRCF_ANIM, BPSYLOC_C10_CRCF_ANIM },
        { BPSYLOC_B00_SRCF_ANIM, BPSYLOC_C10_CRCF_ANIM },
        { BPSYLOC_B40_SRCB_ANIM, BPSYLOC_C00_CRCF_ANIM },
        { BPSYLOC_B50_SRCL_ANIM, BPSYLOC_C20_CRCL_ANIM },
        { BPSYLOC_B50_SRCL_ANIM, BPSYLOC_C20_CRCL_ANIM },
        { BPSYLOC_B60_SRCL_ANIM, BPSYLOC_C20_CRCL_ANIM },
        { BPSYLOC_B60_SRCL_ANIM, BPSYLOC_C20_CRCL_ANIM },
        { BPSYLOC_B70_SRCL_ANIM, BPSYLOC_C30_CRCL_ANIM },
        { BPSYLOC_B60_SRCL_ANIM, BPSYLOC_C30_CRCL_ANIM },
        { BPSYLOC_B60_SRCL_ANIM, BPSYLOC_C30_CRCL_ANIM },
        { BPSYLOC_B50_SRCL_ANIM, BPSYLOC_C30_CRCL_ANIM },
        { BPSYLOC_B50_SRCL_ANIM, BPSYLOC_C30_CRCL_ANIM },
        { BPSYLOC_B80_SRCR_ANIM, BPSYLOC_C20_CRCL_ANIM }
    },
    {
        { BISHOP_B00_SRCF_ANIM, BISHOP_C00_CRCF_ANIM },
        { BISHOP_B10_SRCF_ANIM, BISHOP_C00_CRCF_ANIM },
        { BISHOP_B20_SRCF_ANIM, BISHOP_C00_CRCF_ANIM },
        { BISHOP_B20_SRCF_ANIM, BISHOP_B20_SRCF_ANIM },
        { BISHOP_B30_SRCF_ANIM, BISHOP_C10_CRCF_ANIM },
        { BISHOP_B20_SRCF_ANIM, BISHOP_C10_CRCF_ANIM },
        { BISHOP_B20_SRCF_ANIM, BISHOP_C10_CRCF_ANIM },
        { BISHOP_B00_SRCF_ANIM, BISHOP_C10_CRCF_ANIM },
        { BISHOP_B00_SRCF_ANIM, BISHOP_C10_CRCF_ANIM },
        { BISHOP_B40_SRCB_ANIM, BISHOP_C00_CRCF_ANIM },
        { BISHOP_B50_SRCL_ANIM, BISHOP_C20_CRCL_ANIM },
        { BISHOP_B50_SRCL_ANIM, BISHOP_C20_CRCL_ANIM },
        { BISHOP_B60_SRCL_ANIM, BISHOP_C20_CRCL_ANIM },
        { BISHOP_B60_SRCL_ANIM, BISHOP_C20_CRCL_ANIM },
        { BISHOP_B70_SRCL_ANIM, BISHOP_C30_CRCL_ANIM },
        { BISHOP_B60_SRCL_ANIM, BISHOP_C30_CRCL_ANIM },
        { BISHOP_B60_SRCL_ANIM, BISHOP_C30_CRCL_ANIM },
        { BISHOP_B50_SRCL_ANIM, BISHOP_C30_CRCL_ANIM },
        { BISHOP_B50_SRCL_ANIM, BISHOP_C30_CRCL_ANIM },
        { BISHOP_B80_SRCR_ANIM, BISHOP_C20_CRCL_ANIM }
    },
    {
        { DARKPHO_B00_SRCF_ANIM, DARKPHO_C00_CRCF_ANIM },
        { DARKPHO_B10_SRCF_ANIM, DARKPHO_C00_CRCF_ANIM },
        { DARKPHO_B20_SRCF_ANIM, DARKPHO_C00_CRCF_ANIM },
        { DARKPHO_B20_SRCF_ANIM, DARKPHO_B20_SRCF_ANIM },
        { DARKPHO_B30_SRCF_ANIM, DARKPHO_C10_CRCF_ANIM },
        { DARKPHO_B20_SRCF_ANIM, DARKPHO_C10_CRCF_ANIM },
        { DARKPHO_B20_SRCF_ANIM, DARKPHO_C10_CRCF_ANIM },
        { DARKPHO_B00_SRCF_ANIM, DARKPHO_C10_CRCF_ANIM },
        { DARKPHO_B00_SRCF_ANIM, DARKPHO_C10_CRCF_ANIM },
        { DARKPHO_B40_SRCB_ANIM, DARKPHO_C00_CRCF_ANIM },
        { DARKPHO_B50_SRCL_ANIM, DARKPHO_C20_CRCL_ANIM },
        { DARKPHO_B50_SRCL_ANIM, DARKPHO_C20_CRCL_ANIM },
        { DARKPHO_B60_SRCL_ANIM, DARKPHO_C20_CRCL_ANIM },
        { DARKPHO_B60_SRCL_ANIM, DARKPHO_C20_CRCL_ANIM },
        { DARKPHO_B70_SRCL_ANIM, DARKPHO_C30_CRCL_ANIM },
        { DARKPHO_B60_SRCL_ANIM, DARKPHO_C30_CRCL_ANIM },
        { DARKPHO_B60_SRCL_ANIM, DARKPHO_C30_CRCL_ANIM },
        { DARKPHO_B50_SRCL_ANIM, DARKPHO_C30_CRCL_ANIM },
        { DARKPHO_B50_SRCL_ANIM, DARKPHO_C30_CRCL_ANIM },
        { DARKPHO_B80_SRCR_ANIM, DARKPHO_C20_CRCL_ANIM }
    },
    {
        { SENTINA_B00_SRCF_ANIM, SENTINA_C00_CRCF_ANIM },
        { SENTINA_B10_SRCF_ANIM, SENTINA_C00_CRCF_ANIM },
        { SENTINA_B20_SRCF_ANIM, SENTINA_C00_CRCF_ANIM },
        { SENTINA_B20_SRCF_ANIM, SENTINA_B20_SRCF_ANIM },
        { SENTINA_B30_SRCF_ANIM, SENTINA_C10_CRCF_ANIM },
        { SENTINA_B20_SRCF_ANIM, SENTINA_C10_CRCF_ANIM },
        { SENTINA_B20_SRCF_ANIM, SENTINA_C10_CRCF_ANIM },
        { SENTINA_B00_SRCF_ANIM, SENTINA_C10_CRCF_ANIM },
        { SENTINA_B00_SRCF_ANIM, SENTINA_C10_CRCF_ANIM },
        { SENTINA_B40_SRCB_ANIM, SENTINA_C00_CRCF_ANIM },
        { SENTINA_B50_SRCL_ANIM, SENTINA_C20_CRCL_ANIM },
        { SENTINA_B50_SRCL_ANIM, SENTINA_C20_CRCL_ANIM },
        { SENTINA_B60_SRCL_ANIM, SENTINA_C20_CRCL_ANIM },
        { SENTINA_B60_SRCL_ANIM, SENTINA_C20_CRCL_ANIM },
        { SENTINA_B70_SRCL_ANIM, SENTINA_C30_CRCL_ANIM },
        { SENTINA_B60_SRCL_ANIM, SENTINA_C30_CRCL_ANIM },
        { SENTINA_B60_SRCL_ANIM, SENTINA_C30_CRCL_ANIM },
        { SENTINA_B50_SRCL_ANIM, SENTINA_C30_CRCL_ANIM },
        { SENTINA_B50_SRCL_ANIM, SENTINA_C30_CRCL_ANIM },
        { SENTINA_B80_SRCR_ANIM, SENTINA_C20_CRCL_ANIM }
    },
    {
        { SENTINB_B00_SRCF_ANIM, SENTINB_C00_CRCF_ANIM },
        { SENTINB_B10_SRCF_ANIM, SENTINB_C00_CRCF_ANIM },
        { SENTINB_B20_SRCF_ANIM, SENTINB_C00_CRCF_ANIM },
        { SENTINB_B20_SRCF_ANIM, SENTINB_B20_SRCF_ANIM },
        { SENTINB_B30_SRCF_ANIM, SENTINB_C10_CRCF_ANIM },
        { SENTINB_B20_SRCF_ANIM, SENTINB_C10_CRCF_ANIM },
        { SENTINB_B20_SRCF_ANIM, SENTINB_C10_CRCF_ANIM },
        { SENTINB_B00_SRCF_ANIM, SENTINB_C10_CRCF_ANIM },
        { SENTINB_B00_SRCF_ANIM, SENTINB_C10_CRCF_ANIM },
        { SENTINB_B40_SRCB_ANIM, SENTINB_C00_CRCF_ANIM },
        { SENTINB_B50_SRCL_ANIM, SENTINB_C20_CRCL_ANIM },
        { SENTINB_B50_SRCL_ANIM, SENTINB_C20_CRCL_ANIM },
        { SENTINB_B60_SRCL_ANIM, SENTINB_C20_CRCL_ANIM },
        { SENTINB_B60_SRCL_ANIM, SENTINB_C20_CRCL_ANIM },
        { SENTINB_B70_SRCL_ANIM, SENTINB_C30_CRCL_ANIM },
        { SENTINB_B60_SRCL_ANIM, SENTINB_C30_CRCL_ANIM },
        { SENTINB_B60_SRCL_ANIM, SENTINB_C30_CRCL_ANIM },
        { SENTINB_B50_SRCL_ANIM, SENTINB_C30_CRCL_ANIM },
        { SENTINB_B50_SRCL_ANIM, SENTINB_C30_CRCL_ANIM },
        { SENTINB_B80_SRCR_ANIM, SENTINB_C20_CRCL_ANIM }
    },
    {
        { BASTION_B00_SRCF_ANIM, BASTION_C00_CRCF_ANIM },
        { BASTION_B10_SRCF_ANIM, BASTION_C00_CRCF_ANIM },
        { BASTION_B20_SRCF_ANIM, BASTION_C00_CRCF_ANIM },
        { BASTION_B20_SRCF_ANIM, BASTION_B20_SRCF_ANIM },
        { BASTION_B30_SRCF_ANIM, BASTION_C10_CRCF_ANIM },
        { BASTION_B20_SRCF_ANIM, BASTION_C10_CRCF_ANIM },
        { BASTION_B20_SRCF_ANIM, BASTION_C10_CRCF_ANIM },
        { BASTION_B00_SRCF_ANIM, BASTION_C10_CRCF_ANIM },
        { BASTION_B00_SRCF_ANIM, BASTION_C10_CRCF_ANIM },
        { BASTION_B40_SRCB_ANIM, BASTION_C00_CRCF_ANIM },
        { BASTION_B50_SRCL_ANIM, BASTION_C20_CRCL_ANIM },
        { BASTION_B50_SRCL_ANIM, BASTION_C20_CRCL_ANIM },
        { BASTION_B60_SRCL_ANIM, BASTION_C20_CRCL_ANIM },
        { BASTION_B60_SRCL_ANIM, BASTION_C20_CRCL_ANIM },
        { BASTION_B70_SRCL_ANIM, BASTION_C30_CRCL_ANIM },
        { BASTION_B60_SRCL_ANIM, BASTION_C30_CRCL_ANIM },
        { BASTION_B60_SRCL_ANIM, BASTION_C30_CRCL_ANIM },
        { BASTION_B50_SRCL_ANIM, BASTION_C30_CRCL_ANIM },
        { BASTION_B50_SRCL_ANIM, BASTION_C30_CRCL_ANIM },
        { BASTION_B80_SRCR_ANIM, BASTION_C20_CRCL_ANIM }
    },
    {
        { BLOB_B00_SRCF_ANIM, BLOB_C00_CRCF_ANIM },
        { BLOB_B10_SRCF_ANIM, BLOB_C00_CRCF_ANIM },
        { BLOB_B20_SRCF_ANIM, BLOB_C00_CRCF_ANIM },
        { BLOB_B20_SRCF_ANIM, BLOB_B20_SRCF_ANIM },
        { BLOB_B30_SRCF_ANIM, BLOB_C10_CRCF_ANIM },
        { BLOB_B20_SRCF_ANIM, BLOB_C10_CRCF_ANIM },
        { BLOB_B20_SRCF_ANIM, BLOB_C10_CRCF_ANIM },
        { BLOB_B00_SRCF_ANIM, BLOB_C10_CRCF_ANIM },
        { BLOB_B00_SRCF_ANIM, BLOB_C10_CRCF_ANIM },
        { BLOB_B40_SRCB_ANIM, BLOB_C00_CRCF_ANIM },
        { BLOB_B50_SRCL_ANIM, BLOB_C20_CRCL_ANIM },
        { BLOB_B50_SRCL_ANIM, BLOB_C20_CRCL_ANIM },
        { BLOB_B60_SRCL_ANIM, BLOB_C20_CRCL_ANIM },
        { BLOB_B60_SRCL_ANIM, BLOB_C20_CRCL_ANIM },
        { BLOB_B70_SRCL_ANIM, BLOB_C30_CRCL_ANIM },
        { BLOB_B60_SRCL_ANIM, BLOB_C30_CRCL_ANIM },
        { BLOB_B60_SRCL_ANIM, BLOB_C30_CRCL_ANIM },
        { BLOB_B50_SRCL_ANIM, BLOB_C30_CRCL_ANIM },
        { BLOB_B50_SRCL_ANIM, BLOB_C30_CRCL_ANIM },
        { BLOB_B80_SRCR_ANIM, BLOB_C20_CRCL_ANIM }
    },
    {
        { PYRO_B00_SRCF_ANIM, PYRO_C00_CRCF_ANIM },
        { PYRO_B10_SRCF_ANIM, PYRO_C00_CRCF_ANIM },
        { PYRO_B20_SRCF_ANIM, PYRO_C00_CRCF_ANIM },
        { PYRO_B20_SRCF_ANIM, PYRO_B20_SRCF_ANIM },
        { PYRO_B30_SRCF_ANIM, PYRO_C10_CRCF_ANIM },
        { PYRO_B20_SRCF_ANIM, PYRO_C10_CRCF_ANIM },
        { PYRO_B20_SRCF_ANIM, PYRO_C10_CRCF_ANIM },
        { PYRO_B00_SRCF_ANIM, PYRO_C10_CRCF_ANIM },
        { PYRO_B00_SRCF_ANIM, PYRO_C10_CRCF_ANIM },
        { PYRO_B40_SRCB_ANIM, PYRO_C00_CRCF_ANIM },
        { PYRO_B50_SRCL_ANIM, PYRO_C20_CRCL_ANIM },
        { PYRO_B50_SRCL_ANIM, PYRO_C20_CRCL_ANIM },
        { PYRO_B60_SRCL_ANIM, PYRO_C20_CRCL_ANIM },
        { PYRO_B60_SRCL_ANIM, PYRO_C20_CRCL_ANIM },
        { PYRO_B70_SRCL_ANIM, PYRO_C30_CRCL_ANIM },
        { PYRO_B60_SRCL_ANIM, PYRO_C30_CRCL_ANIM },
        { PYRO_B60_SRCL_ANIM, PYRO_C30_CRCL_ANIM },
        { PYRO_B50_SRCL_ANIM, PYRO_C30_CRCL_ANIM },
        { PYRO_B50_SRCL_ANIM, PYRO_C30_CRCL_ANIM },
        { PYRO_B80_SRCR_ANIM, PYRO_C20_CRCL_ANIM }
    }
};

// The animations of a stunned fighter, and how often each player has been in them
STUNS g_pStun_Types = {
    { 3214, 3215, 3217, SHARED_SG30_SST_ANIM, SHARED_SG31_SST_ANIM, SHARED_SG32_SST_ANIM, SHARED_SG33_SST_ANIM, SHARED_SG40_SST_ANIM,
      SHARED_SG41_SST_ANIM, SHARED_SG42_SST_ANIM, SHARED_SG60_SST_ANIM, SHARED_SG61_SST_ANIM, SHARED_SJ50_NEW_ANIM, SHARED_SJ60_NEW_ANIM,
      SHARED_SN00_WAL_ANIM, SHARED_SA50_DZY_ANIM, 1920 },
    { { 0 } }
};

// What a hit takes, by the character that is hit, and by the number of hits in the combination so far
float defense_modifier[25] = {
    1.0f, 0.94f, 1.0f, 1.06f, 1.0f, 1.04f, 1.02f, 1.03f, 0.93f, 0.97f, 1.06f, 0.95f, 1.0f, 0.9f, 1.01f, 1.0f, 1.01f,
    1.01f, 0.98f, 0.97f, 0.92f, 0.96f, 0.95f, 0.91f, 1.02f
};
float damage_scaling[12] = { 1.0f, 1.0f, 0.95f, 0.9f, 0.8f, 0.75f, 0.6f, 0.5f, 0.4f, 0.3f, 0.2f, 0.1f };
float multi_hit_scaling[4] = { 1.0f, 0.6f, 0.3f, 0.15f };      // our name; the same for animations that hit several times

int pBase_End_Reaction[4] = { SHARED_SA00_END_ANIM, SHARED_SA01_END_ANIM, SHARED_SA02_END_ANIM, SHARED_SA03_END_ANIM };

float unknown_00235210 = 200.0f;                    // our name; so much higher the first Sentinel flies than the others
int unknown_002B7084;                               // our name; how far when_hit has come with the last hit. Nothing reads it

int practice_player;
int human_player;
int dummy_player;
int hit_power[2];
int hit_total[2];

/*
================
func_0013D1A8

Gives a fighter (0 or 1) super energy for a hit: three times the amount that the animation sets. The first bar that isn't full gets it
================
*/
void func_0013D1A8(int player)
{
    G_Object_Type *object_p = &G_Objects[player + 1];           // our name

    if (object_p->inc_supers_on_hit && !object_p->sSuper_Lock_Timer)
    {
        if (object_p->super1 < 5120)
        {
            object_p->super1 += object_p->inc_supers_on_hit * 3;
        }
        else if (object_p->super2 < 7680)
        {
            object_p->super2 += object_p->inc_supers_on_hit * 3;
        }
        else
        {
            object_p->super3 += object_p->inc_supers_on_hit * 3;
        }

        if (object_p->super1 > 5120)
        {
            object_p->super1 = 5120;
        }

        if (object_p->super2 > 7680)
        {
            object_p->super2 = 7680;
        }

        if (object_p->super3 > 10240)
        {
            object_p->super3 = 10240;
        }
    }
}

/*
================
func_0013D280

Shakes the pad of a player who was hit: the small motor below 2000 points of damage, the big one above, the harder the more it costs
================
*/
void func_0013D280(G_Object_Type *object_p, int damage)
{
    if (object_p->human_f)
    {
        if (damage < 2000)
        {
            JoyPad_SetShockValue(control_list[object_p->object_number - 1], 1, -1, 5);
        }
        else
        {
            int shock = damage - 2000;      // our name

            // 180 at 2000 points, 250 at 20000 and above
            shock = shock * 70 / 18000 + 180;

            JoyPad_SetShockValue(control_list[object_p->object_number - 1], 0, (shock > 250 ? 250 : shock), 5);
        }
    }
}

/*
================
update_kill_meter

Takes the damage of a hit off the victim's energy, after everything that makes it larger or smaller: the attacker's strength, the handicap, the
fighter, the length of the combo. The attacker's super meters grow by the hit. In the academy and in practice the damage is counted, too, and the
victim gets all the energy back that is used up. multi_hit_f: the animation hits several times, so its hits count in multi_hit_scaling
================
*/
void update_kill_meter(int attacker, int amount, int victim, int guard_flag, int multi_hit_f)
{
    float f_amount;
    float scale;                                                // our name
    int temp;
    int amount2;
    G_Object_Type *victim_p;
    G_Object_Type *attacker_p;

    victim_p = &G_Objects[victim + 1];
    attacker_p = &G_Objects[attacker + 1];

    if (attacker_p->damage_timer)
    {
        amount = amount * attacker_p->damage_multiplier / 256;
    }

    // The handicap that the player chose
    if (params2.game_mode == GAME_MODE_VERSUS)
    {
        switch (params2.param_player_info[victim].health)
        {
        case 0:
            amount *= 2;
            break;

        case 1:
            amount = amount * 3 / 2;
            break;

        case 2:
            break;

        case 3:
            amount = amount * 4 / 5;
            break;

        case 4:
            amount = amount * 2 / 3;
            break;
        }
    }

    func_0013D1A8(attacker);

    if (no_hit_sprite)
    {
        return;
    }

    if (G_Objects[attacker + 1].powered_up_count)
    {
        amount *= 384;
        amount >>= 8;
    }

    // Gambit's charged staff; the factor is 1, so it changes nothing
    if (attacker_p->character_type == 2 && attacker_p->gambit_staff_charge_count && (attacker_p->body_part_attacking & 0x10000))
    {
        amount *= 256;
        amount >>= 8;
    }

    if (!attacker_p->no_damage_scaling_f)
    {
        f_amount = amount;
        f_amount *= defense_modifier[victim_p->character_type];

        if (multi_hit_f)
        {
            if (attacker_p->multi_hit_new_f)
            {
                attacker_p->multi_hit_anims++;
                attacker_p->multi_hit_new_f = 0;
            }

            temp = attacker_p->multi_hit_anims - 1;
            if (temp < 0)
            {
                temp = 0;
            }
            if (temp > 3)
            {
                temp = 3;
            }
            f_amount *= multi_hit_scaling[temp];
        }
        else
        {
            temp = attacker_p->combo_hits - 1;
            scale = 1.0f - temp * 0.1f;
            if (scale < 0.1f)
            {
                scale = 0.1f;
            }
            f_amount *= scale;
        }

        amount = (int) f_amount;
    }

    if (amount <= 0)
    {
        amount = 1;
    }

    if (params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE)
    {
        hit_power[attacker] = amount;
        hit_total[attacker] += amount;
    }

    if (pad_playback_f || pad_record_f)
    {
        amount /= 2;
    }

    if (gRoundEnd.sequence != -1)
    {
        return;
    }

    if (fast_to_kills_f)
    {
        amount *= 8;
    }

    func_0013D280(victim_p, amount);

    // Two thirds of the damage come back to the attacker, who can't die of them
    if (victim_p->empathy_timer)
    {
        amount2 = amount * 170;
        amount2 >>= 8;

        temp = attacker_p->energy_meter - amount2;
        if (temp <= 0)
        {
            temp = 1;
        }
        attacker_p->energy_meter = temp;

        temp = attacker_p->recoverable_meter - amount2;
        if (temp <= 0)
        {
            temp = 1;
        }
        attacker_p->recoverable_meter = temp;
    }

    temp = victim_p->energy_meter - amount;
    if (temp < 0)
    {
        temp = 0;
    }
    if (no_kill_f && temp == 0)
    {
        temp = 1;
    }
    victim_p->energy_meter = temp;

    // The harder the hit, the smaller the part of it that can't be recovered
    if (victim_p->energy_meter == 0)
    {
        temp = 0;
    }
    else if (amount >= 15000)
    {
        temp = victim_p->recoverable_meter - amount / 5;
    }
    else if (amount >= 10000)
    {
        temp = victim_p->recoverable_meter - amount * 40 / 100;
    }
    else if (amount >= 5000)
    {
        temp = victim_p->recoverable_meter - amount / 2;
    }
    else
    {
        temp = victim_p->recoverable_meter - amount * 60 / 100;
    }

    if (temp < 0)
    {
        temp = 0;
    }
    victim_p->recoverable_meter = temp;
    victim_p->energy_loss_count = 120;

    if (params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE)
    {
        if (victim_p->energy_meter == 0)
        {
            victim_p->energy_meter = MAX_ENERGY;
            victim_p->recoverable_meter = MAX_ENERGY;
        }
    }

    if (attacker_p->animation_info.current_animation == NIGHTCR_M30_SUPR_ANIM && victim_p->energy_meter == 0)
    {
        victim_p->energy_meter = 1;
    }

    if (params2.game_mode == GAME_MODE_STORY)
    {
        if (g_StoryMatchInfo[G_Match_Number].iSpecial_Match_f & SPECIAL_SURVIVAL)
        {
            // The clock stops with the sentinel that has lost all its energy
            if (G_Objects[dummy_player].energy_meter == 0)
            {
                G_Objects[dummy_player].energy_meter = SS_Time.bOpponent_Beaten_f = 1;
                SS_Time.iTime[0] = 0;
                SS_Time.iTime[1] = 0;
                SS_Time.iTime[2] = 0;
                SS_Time.iTime[3] = 0;
            }
        }
        else
        {
            SS_Time.iTime[0] = SS_Time.iTime_Reset[0];
            SS_Time.iTime[1] = SS_Time.iTime_Reset[1];
            SS_Time.iTime[2] = SS_Time.iTime_Reset[2];
            SS_Time.iTime[3] = SS_Time.iTime_Reset[3];
        }
    }
}

/*
================
choose_block

The animation with which a fighter blocks an attack, for the height of the attack and the side it comes from; -1 when it can't be blocked in the
fighter's state or when the attacker has unblockable_f set. high gets the states that can't block it, as bits of G_Object_Type.state. With the block
type "Non Combo" a fighter who stands or crouches changes to the other of the two instead
================
*/
int choose_block(G_Object_Type *object_p, int attacker, int *high, int attack_anim)
{
    int type;
    int anim = -1;
    int dir;

    if (attacker == -1)
    {
        return -1;
    }

    if (G_Objects[attacker + 1].unblockable_f)
    {
        return -1;
    }

    type = object_p->character_type;
    dir = get_reaction_direction(attacker, attacker ^ 1);
    *high = G_Objects[attacker + 1].unblockable_height;

    if (G_Flags2.block_type != 2)
    {
        if (*high & object_p->state)
        {
            return -1;
        }
    }
    else
    {
        if (*high & object_p->state)
        {
            if (object_p->state & STATE_IN_AIR)
            {
                return -1;
            }

            if (object_p->state & STATE_STANDING)
            {
                object_p->state = STATE_CROUCHING;
            }
            else
            {
                if (object_p->state & STATE_CROUCHING)
                {
                    object_p->state = STATE_STANDING;
                }
            }
        }
    }

    anim = moves_to_anims[type][block_stand_high_list[dir]];

    if (object_p->state & STATE_IN_AIR)
    {
        anim = moves_to_anims[type][block_air_list[dir]];
    }
    else
    {
        // block_reaction_height: 1 high, 2 in the middle, 3 low
        if (object_p->state & STATE_CROUCHING)
        {
            switch (G_Objects[attacker + 1].block_reaction_height)
            {
            case 3:
                anim = moves_to_anims[type][block_crouch_low_list[dir]];
                break;

            case 1:
            case 2:
                anim = moves_to_anims[type][block_crouch_mid_list[dir]];
                break;
            }
        }
        else
        {
            switch (G_Objects[attacker + 1].block_reaction_height)
            {
            case 1:
                break;

            case 2:
                anim = moves_to_anims[type][block_stand_mid_list[dir]];
                break;

            case 3:
                anim = moves_to_anims[type][block_stand_mid_list[dir]];
                break;
            }
        }
    }

    return anim;
}

/*
================
DoHitSounds

The sounds of a hit: those that the triggers of the attack have put into hit_sound, and the opponent's cry. A trigger with zero volume stops early
after updating sound_mask
================
*/
void DoHitSounds(int attacker, int opp)
{
    int hc;
    int value;
    int sound;
    int pitch;
    int chance;
    int volume;
    G_Object_Type *object_p;
    pxVec4f pos;

    object_p = &G_Objects[attacker + 1];

    for (hc = 0; hc < object_p->hit_sound_count; hc++)
    {
        value = object_p->hit_sound[hc];

        sound = value & 0xFF;
        sound |= ((value >> 24) & 3) << 8;
        pitch = (value >> 8) & 0xFF;
        volume = ((value >> 16) & 0xFF) * 100 / 128;
        chance = (value >> 26) & 0x3F;

        if (!volume)
        {
            G_Objects[opp + 1].sound_mask = loop;
            return;
        }

        // chance: how often, of 64 times, the sound isn't played
        if ((rand_pete() & 0x3F) < chance)
        {
            continue;
        }

        pxMath_SetFVector(pos, object_p->x, object_p->y, object_p->z, 0.0f);
        PlayPositionalSound(sound, volume, pitch, 0, 0, pos);
    }

    DoPainSounds(opp + 1);

    G_Objects[opp + 1].sound_mask = loop;
}

/*
================
hit_distancing

Moves both fighters after a hit: at once by a distance, and then sliding, in the direction and with the strength that the attack's triggers have set.
An opponent who stands at the edge of the arena can't move back, so the attacker is moved instead
================
*/
void hit_distancing(int block_f, int attacker, int opp)
{
    int appart;
    int vx;
    int vz;
    int svx;
    int svz;
    int steps;
    int relative_f;
    int slide;
    int distance;
    int angle;
    G_Object_Type *attacker_p;
    G_Object_Type *opp_p;

    attacker_p = &G_Objects[attacker + 1];
    opp_p = &G_Objects[opp + 1];

    opp_p->jump_reaction_len = get_reaction_float_recovery(attacker, opp);

    // The attacker's own part of it
    distance = geta_distance(attacker, opp);
    slide = geta_slide(attacker, opp);
    angle = geta_angle(attacker, opp);

    if (slide)
    {
        if (attacker_p->hard_line_f)
        {
            svx = -(slide * rsin(fmodf(attacker_p->hard_object_angle + angle, 4096.0f))) >> 16;
            svz = -(slide * rcos(fmodf(attacker_p->hard_object_angle + angle, 4096.0f))) >> 16;
        }
        else
        {
            svx = -(slide * rsin(fmodf(attacker_p->yr + angle, 4096.0f))) >> 16;
            svz = -(slide * rcos(fmodf(attacker_p->yr + angle, 4096.0f))) >> 16;
        }

        attacker_p->slide_friction = geta_slide_friction(attacker, opp);
        attacker_p->slide_steps = geta_slide_steps(attacker, opp);
        attacker_p->vx = svx;
        attacker_p->vz = svz;
    }

    if (attacker_p->hard_line_f)
    {
        vx = -(distance * rsin(fmodf(attacker_p->hard_object_angle + angle, 4096.0f))) >> 12;
        vz = -(distance * rcos(fmodf(attacker_p->hard_object_angle + angle, 4096.0f))) >> 12;
    }
    else
    {
        vx = -(distance * rsin(fmodf(attacker_p->yr + angle, 4096.0f))) >> 12;
        vz = -(distance * rcos(fmodf(attacker_p->yr + angle, 4096.0f))) >> 12;
    }

    attacker_p->x += vx;
    attacker_p->z += vz;

    Spheres[attacker][0].x += vx;
    Spheres[attacker][0].z += vz;

    // The opponent's part
    relative_f = get_position_relative_f(attacker, opp);
    distance = get_distance(attacker, opp);
    slide = get_slide(attacker, opp);
    angle = get_angle(attacker, opp);
    opp_p->slide_friction = get_slide_friction(attacker, opp);

    vx = vz = 0;

    if (attacker_p->throwee == -1 && attacker_p->thrower == -1)
    {
        appart = Distance_2D(Spheres[attacker][0].x, Spheres[attacker][0].z, Spheres[opp][0].x, Spheres[opp][0].z);

        if (anim_p_info[G_Objects[opp + 1].animation_info.current_animation]->hip_move
                || (G_Objects[opp + 1].animation_info.tween_f && anim_p_info[G_Objects[opp + 1].animation_info.tween_to_animation]->hip_move))
        {
            set_to_hip_position(opp);
        }

        if (check_perimeter2(opp, 100) && appart < 1000)
        {
            if (!block_f)
            {
                G_Objects[opp + 1].hit_wall_f = 1;
            }

            relative_f = get_wall_position_relative_f(attacker, opp);
            distance = get_wall_distance(attacker, opp);
            slide = get_wall_slide(attacker, opp);
            steps = get_wall_steps(attacker, opp);
            angle = get_angle(attacker, opp);

            opp_p->vx = 0.0f;
            opp_p->vy = 0.0f;
            opp_p->vz = 0.0f;

            if (distance || slide)
            {
                if (relative_f & 1)
                {
                    distance -= appart;
                }
                G_Objects[attacker + 1].slide_friction = get_wall_friction(attacker, opp);

                if (distance > 0)
                {
                    if (attacker_p->hard_line_f)
                    {
                        vx = -(distance * rsin(fmodf(G_Objects[attacker + 1].hard_object_angle + angle, 4096.0f))) >> 12;
                        vz = -(distance * rcos(fmodf(G_Objects[attacker + 1].hard_object_angle + angle, 4096.0f))) >> 12;
                    }
                    else
                    {
                        vx = -(distance * rsin(fmodf(G_Objects[attacker + 1].yr + angle, 4096.0f))) >> 12;
                        vz = -(distance * rcos(fmodf(G_Objects[attacker + 1].yr + angle, 4096.0f))) >> 12;
                    }

                    G_Objects[attacker + 1].x -= vx;
                    G_Objects[attacker + 1].z -= vz;

                    Spheres[attacker][0].x -= vx;
                    Spheres[attacker][0].z -= vz;
                }

                if (attacker_p->hard_line_f)
                {
                    svx = -(slide * rsin(fmodf(G_Objects[attacker + 1].hard_object_angle + angle, 4096.0f))) >> 16;
                    svz = -(slide * rcos(fmodf(G_Objects[attacker + 1].hard_object_angle + angle, 4096.0f))) >> 16;
                }
                else
                {
                    svx = -(slide * rsin(fmodf(G_Objects[attacker + 1].yr + angle, 4096.0f))) >> 16;
                    svz = -(slide * rcos(fmodf(G_Objects[attacker + 1].yr + angle, 4096.0f))) >> 16;
                }

                G_Objects[attacker + 1].slide_steps = steps;
                G_Objects[attacker + 1].vx = -svx;
                G_Objects[attacker + 1].vz = -svz;
                G_Objects[attacker + 1].tween_lock_part = -1;
                dist_2d(vx, vz);
            }
        }
        else
        {
            if (distance > 0)
            {
                if (relative_f & 1)
                {
                    distance -= appart;
                }

                if (attacker_p->hard_line_f)
                {
                    vx = -(distance * rsin(fmodf(G_Objects[attacker + 1].hard_object_angle + angle, 4096.0f))) >> 12;
                    vz = -(distance * rcos(fmodf(G_Objects[attacker + 1].hard_object_angle + angle, 4096.0f))) >> 12;
                }
                else
                {
                    vx = -(distance * rsin(fmodf(G_Objects[attacker + 1].yr + angle, 4096.0f))) >> 12;
                    vz = -(distance * rcos(fmodf(G_Objects[attacker + 1].yr + angle, 4096.0f))) >> 12;
                }

                G_Objects[opp + 1].x += vx;
                G_Objects[opp + 1].z += vz;

                Spheres[opp][0].x += vx;
                Spheres[opp][0].z += vz;
            }

            G_Objects[opp + 1].slide_steps = get_slide_steps(attacker, opp);

            if (attacker_p->hard_line_f)
            {
                svx = -(slide * rsin(fmodf(G_Objects[attacker + 1].hard_object_angle + angle, 4096.0f))) >> 16;
                svz = -(slide * rcos(fmodf(G_Objects[attacker + 1].hard_object_angle + angle, 4096.0f))) >> 16;
            }
            else
            {
                svx = -(slide * rsin(fmodf(G_Objects[attacker + 1].yr + angle, 4096.0f))) >> 16;
                svz = -(slide * rcos(fmodf(G_Objects[attacker + 1].yr + angle, 4096.0f))) >> 16;
            }

            G_Objects[opp + 1].vx = svx;
            G_Objects[opp + 1].vz = svz;
        }
    }
}

/*
================
change_hit_height

Notes the height of a hit for the next one. 1 when the height is another one than last time, and always for 3
================
*/
int change_hit_height(G_Object_Type *object_p, int height)
{
    if (height == 3)
    {
        object_p->old_hit_height = height;
        return 1;
    }

    if (object_p->old_hit_height && object_p->old_hit_height != height)
    {
        object_p->old_hit_height = height;
        return 1;
    }

    object_p->old_hit_height = height;
    return 0;
}

/*
================
get_reaction_required

The animation with which a hit is answered: the one that the triggers of the attack name for this side and this kind of reaction, or else a standard
one. The lower 16 bits are the animation. A fighter who crouches gets the crouching one of a pair
================
*/
int get_reaction_required(int attacker, int opp, int part)
{
    int reac;
    int temp_reac;
    int react_type;
    int angle;
    int dir;
    int i;
    DEATH_REC Death_Rec;

    reac = 0;

    dir = get_reaction_direction(attacker, opp);

    g_anim_request_f = 1;
    angle = get_angle(attacker, opp);
    g_anim_request_f = 0;

    if (angle > 2048)
    {
        angle -= 4096;
    }
    else if (angle < -2048)
    {
        angle += 4096;
    }

    // An attack from the side turns the direction with it
    if (angle > 512 && angle < 1536)
    {
        if (G_Objects[opp + 1].flipped_f)
        {
            dir = right_dir_adjust[dir];
        }
        else
        {
            dir = left_dir_adjust[dir];
        }
    }
    else if (angle < -512 && angle > -1536)
    {
        if (!G_Objects[opp + 1].flipped_f)
        {
            dir = right_dir_adjust[dir];
        }
        else
        {
            dir = left_dir_adjust[dir];
        }
    }

    G_Objects[attacker + 1].iReaction_Direction = dir;

    react_type = get_dying_type(opp);
    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_reaction_required[dir][react_type])
        {
            reac = G_Objects[attacker + 1].gen_reaction_required[dir][react_type];
        }
    }

    if (!reac)
    {
        react_type = get_reaction_type(opp);

        if ((G_Objects[attacker + 1].hit_transition_state >= 0
                    && G_Objects[attacker + 1].gen_reaction_required[G_Objects[attacker + 1].hit_transition_state][react_type])
                || (G_Objects[attacker + 1].hit_transition_state >= 0
                    && G_Objects[attacker + 1].gen_reaction_required[G_Objects[attacker + 1].hit_transition_state][0] && react_type == 12))
        {
            if (react_type == 12)
            {
                reac = G_Objects[attacker + 1].gen_reaction_required[G_Objects[attacker + 1].hit_transition_state][0];
            }
            else
            {
                reac = G_Objects[attacker + 1].gen_reaction_required[G_Objects[attacker + 1].hit_transition_state][react_type];
            }
        }
        else if (!G_Objects[attacker + 1].gen_reaction_required[dir][react_type] && react_type == 12
                && G_Objects[attacker + 1].gen_reaction_required[dir][0])
        {
            reac = G_Objects[attacker + 1].gen_reaction_required[dir][0];
        }
        else if (G_Objects[attacker + 1].gen_reaction_required[dir][react_type])
        {
            reac = G_Objects[attacker + 1].gen_reaction_required[dir][react_type];
        }
        else
        {
            reac = default_reaction.gen_reaction_required[dir][react_type];
        }
    }

    if (anim_p_info[G_Objects[opp + 1].animation_info.current_animation]->move_state & STATE_CROUCHING)
    {
        for (i = 0; i < 20; i++)
        {
            temp_reac = reac & 0xFFFF;
            if (temp_reac == reaction_anim_convert[G_Objects[attacker + 1].character_type][i][0])
            {
                reac &= ~0xFFFF;
                reac |= reaction_anim_convert[G_Objects[attacker + 1].character_type][i][1];
                break;
            }
        }
    }

    Death_Rec.iDirection = dir;
    Death_Rec.iReact = reac;
    if (Death_Reaction(opp, &Death_Rec, 0))
    {
        reac = Death_Rec.iReact;
    }

    return reac;
}

/*
================
AdjustReactionDirection

The side of the reaction when the triggers of the attack give it an angle: front and back, or left and right, change places
================
*/
int AdjustReactionDirection(int attacker, int opp, int direction)
{
    int react_type;
    int dir;
    int val;
    int flag;                                   // our name

    if (G_Objects[attacker + 1].hit_transition_state < 0)
    {
        dir = get_reaction_direction(attacker, opp);
        react_type = get_reaction_type(opp);

        if (G_Objects[attacker + 1].gen_attack_angle_reaction_only[dir][react_type])
        {
            val = 0;
        }
        else
        {
            val = G_Objects[attacker + 1].gen_attack_angle[dir][react_type];
        }
    }
    else
    {
        val = 0;
    }

    if (val)
    {
        direction += 17;

        flag = G_Objects[attacker + 1].flipped_f ^ G_Objects[opp + 1].flipped_f;

        if (!flag)
        {
            switch (direction)
            {
            case 17:
                direction = 18;
                break;

            case 18:
                direction = 17;
                break;
            }
        }
        else
        {
            switch (direction)
            {
            case 19:
                direction = 20;
                break;

            case 20:
                direction = 19;
                break;
            }
        }

        direction -= 17;
    }

    return direction;
}

/*
================
get_landing_required

The animation in which the opponent comes to the ground after this hit. sDef_Landing_f is cleared when it is only the standard one
================
*/
int get_landing_required(int attacker, int opp)
{
    int reac;
    int react_type;
    int dir;

    reac = 0;

    dir = get_reaction_direction(attacker, opp);
    AdjustReactionDirection(attacker, opp, dir);
    dir = G_Objects[attacker + 1].iReaction_Direction;

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_landing_required[dir][react_type])
        {
            reac = G_Objects[attacker + 1].gen_landing_required[dir][react_type];
        }
    }

    if (!reac)
    {
        react_type = get_reaction_type(opp);

        if ((G_Objects[attacker + 1].hit_transition_state >= 0
                    && G_Objects[attacker + 1].gen_landing_required[G_Objects[attacker + 1].hit_transition_state][react_type])
                || (G_Objects[attacker + 1].hit_transition_state >= 0
                    && G_Objects[attacker + 1].gen_landing_required[G_Objects[attacker + 1].hit_transition_state][0] && react_type == 12))
        {
            if (react_type == 12)
            {
                reac = G_Objects[attacker + 1].gen_landing_required[G_Objects[attacker + 1].hit_transition_state][0];
            }
            else
            {
                reac = G_Objects[attacker + 1].gen_landing_required[G_Objects[attacker + 1].hit_transition_state][react_type];
            }
        }
        else if (!G_Objects[attacker + 1].gen_landing_required[dir][react_type] && react_type == 12
                && G_Objects[attacker + 1].gen_landing_required[dir][0])
        {
            reac = G_Objects[attacker + 1].gen_landing_required[dir][0];
        }
        else if (G_Objects[attacker + 1].gen_landing_required[dir][react_type])
        {
            reac = G_Objects[attacker + 1].gen_landing_required[dir][react_type];
        }
        else
        {
            reac = default_reaction.gen_landing_required[dir][react_type];
            G_Objects[opp + 1].sDef_Landing_f = 0;
        }
    }

    return reac;
}

/*
================
get_get_up_required

The same for the animation in which the opponent gets up again
================
*/
int get_get_up_required(int attacker, int opp)
{
    int reac;
    int react_type;
    int dir;

    reac = 0;

    dir = get_reaction_direction(attacker, opp);
    dir = G_Objects[attacker + 1].iReaction_Direction;

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_get_up_required[dir][react_type])
        {
            reac = G_Objects[attacker + 1].gen_get_up_required[dir][react_type];
        }
    }

    if (!reac)
    {
        react_type = get_reaction_type(opp);

        if ((G_Objects[attacker + 1].hit_transition_state >= 0
                    && G_Objects[attacker + 1].gen_get_up_required[G_Objects[attacker + 1].hit_transition_state][react_type])
                || (G_Objects[attacker + 1].hit_transition_state >= 0
                    && G_Objects[attacker + 1].gen_get_up_required[G_Objects[attacker + 1].hit_transition_state][0] && react_type == 12))
        {
            if (react_type == 12)
            {
                reac = G_Objects[attacker + 1].gen_get_up_required[G_Objects[attacker + 1].hit_transition_state][0];
            }
            else
            {
                reac = G_Objects[attacker + 1].gen_get_up_required[G_Objects[attacker + 1].hit_transition_state][react_type];
            }
        }
        else if (!G_Objects[attacker + 1].gen_get_up_required[dir][react_type] && react_type == 12
                && G_Objects[attacker + 1].gen_get_up_required[dir][0])
        {
            reac = G_Objects[attacker + 1].gen_get_up_required[dir][0];
        }
        else if (G_Objects[attacker + 1].gen_get_up_required[dir][react_type])
        {
            reac = G_Objects[attacker + 1].gen_get_up_required[dir][react_type];
        }
        else
        {
            reac = default_reaction.gen_get_up_required[dir][react_type];
            G_Objects[opp + 1].sDef_Get_Up_f = 0;
        }
    }

    return reac;
}

/*
================
get_position_relative_f

From where a hit moves the opponent. Bit 0: the distance counts from the attacker, so what already lies between the fighters is taken off. Bit 1:
the height counts from the attacker
================
*/
int get_position_relative_f(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_position_relative_f[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_position_relative_f[dir][react_type];
        }
    }

    react_type = get_reaction_type(opp);

    if (G_Objects[attacker + 1].hit_transition_state >= 0
            && G_Objects[attacker + 1].gen_position_relative_f[G_Objects[attacker + 1].hit_transition_state][react_type])
    {
        return G_Objects[attacker + 1].gen_position_relative_f[G_Objects[attacker + 1].hit_transition_state][react_type];
    }

    return G_Objects[attacker + 1].gen_position_relative_f[dir][react_type];
}

/*
================
get_distance

How far a hit moves the opponent at once. The kind of reaction 12 takes the value of kind 0 when it has none of its own
================
*/
int get_distance(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_distance[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_distance[dir][react_type];
        }
    }

    react_type = get_reaction_type(opp);

    if ((G_Objects[attacker + 1].hit_transition_state >= 0
                && G_Objects[attacker + 1].gen_distance[G_Objects[attacker + 1].hit_transition_state][react_type])
            || (G_Objects[attacker + 1].hit_transition_state >= 0
                && G_Objects[attacker + 1].gen_distance[G_Objects[attacker + 1].hit_transition_state][0] && react_type == 12))
    {
        if (react_type == 12)
        {
            return G_Objects[attacker + 1].gen_distance[G_Objects[attacker + 1].hit_transition_state][0];
        }
        else
        {
            return G_Objects[attacker + 1].gen_distance[G_Objects[attacker + 1].hit_transition_state][react_type];
        }
    }

    if (!G_Objects[attacker + 1].gen_distance[dir][react_type] && react_type == 12
            && G_Objects[attacker + 1].gen_distance[dir][0])
    {
        return G_Objects[attacker + 1].gen_distance[dir][0];
    }

    if (G_Objects[attacker + 1].gen_distance[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_distance[dir][react_type];
    }

    return default_reaction.gen_distance[dir][react_type];
}

/*
================
geta_slide_steps

For how many frames the attacker, too, slides after the hit
================
*/
int geta_slide_steps(int attacker, int opp)
{
    int react_type;                             // our name
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_attacker_reaction_type(opp);

    if (G_Objects[attacker + 1].gen_slide_steps[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide_steps[dir][react_type];
    }

    return default_reaction.gen_slide_steps[dir][react_type];
}

/*
================
geta_distance

How far a hit moves the attacker at once
================
*/
int geta_distance(int attacker, int opp)
{
    int react_type;                             // our name
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_attacker_reaction_type(opp);

    if (G_Objects[attacker + 1].gen_distance[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_distance[dir][react_type];
    }

    return default_reaction.gen_distance[dir][react_type];
}

/*
================
geta_slide

How fast the attacker slides
================
*/
int geta_slide(int attacker, int opp)
{
    int react_type;                             // our name
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_attacker_reaction_type(opp);

    if (G_Objects[attacker + 1].gen_slide[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide[dir][react_type];
    }

    return default_reaction.gen_slide[dir][react_type];
}

/*
================
geta_angle

The direction in which a hit moves the attacker; as get_angle, but it counts the other way round when both fighters are drawn alike, mirrored
or not
================
*/
int geta_angle(int attacker, int opp)
{
    int react_type;
    int dir;
    int val;
    int flag;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_attacker_reaction_type(opp);

    flag = G_Objects[attacker + 1].flipped_f ^ G_Objects[opp + 1].flipped_f;

    if (G_Objects[attacker + 1].hit_transition_state >= 0)
    {
        if (G_Objects[attacker + 1].gen_attack_angle_reaction_only[G_Objects[attacker + 1].hit_transition_state][react_type])
        {
            val = 0;
        }
        else
        {
            val = G_Objects[attacker + 1].gen_attack_angle[G_Objects[attacker + 1].hit_transition_state][react_type];
        }

        if (!flag)
        {
            val = 4096 - val;
        }

        return val;
    }

    if (G_Objects[attacker + 1].gen_attack_angle_reaction_only[dir][react_type])
    {
        val = 0;
    }
    else
    {
        val = G_Objects[attacker + 1].gen_attack_angle[dir][react_type];
    }

    if (!flag)
    {
        val = 4096 - val;
    }

    return val;
}

/*
================
geta_slide_friction
================
*/
int geta_slide_friction(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_attacker_reaction_type(opp);

    if (!G_Objects[attacker + 1].gen_slide_friction[dir][react_type] && react_type == 12
            && G_Objects[attacker + 1].gen_slide_friction[dir][0])
    {
        return G_Objects[attacker + 1].gen_slide_friction[dir][0];
    }

    if (G_Objects[attacker + 1].gen_slide_friction[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide_friction[dir][react_type];
    }

    return default_reaction.gen_slide_friction[dir][react_type];
}

/*
================
get_reaction_float_recovery

How long the opponent's reaction in the air lasts, for jump_reaction_len
================
*/
int get_reaction_float_recovery(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_float_recovery[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_float_recovery[dir][react_type];
        }
    }

    react_type = get_reaction_type(opp);

    if (G_Objects[attacker + 1].hit_transition_state >= 0
            && G_Objects[attacker + 1].gen_float_recovery[G_Objects[attacker + 1].hit_transition_state][react_type])
    {
        return G_Objects[attacker + 1].gen_float_recovery[G_Objects[attacker + 1].hit_transition_state][react_type];
    }

    return G_Objects[attacker + 1].gen_float_recovery[dir][react_type];
}

/*
================
get_float

Sets how a hit throws the fighters into the air: fly_h, fly_v and fly_g (how high at once, the speed upwards, the gravity) for the opponent, and
afly_h, afly_v and afly_g for the attacker, all in the attacker's record. They come from the triggers of the attack, or from the standard values
================
*/
void get_float(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_fly_g[dir][react_type] || G_Objects[attacker + 1].gen_fly_h[dir][react_type]
                || G_Objects[attacker + 1].gen_fly_v[dir][react_type])
        {
            G_Objects[attacker + 1].fly_g = G_Objects[attacker + 1].gen_fly_g[dir][react_type];
            G_Objects[attacker + 1].fly_h = G_Objects[attacker + 1].gen_fly_h[dir][react_type];
            G_Objects[attacker + 1].fly_v = G_Objects[attacker + 1].gen_fly_v[dir][react_type];
            return;
        }
    }

    react_type = get_reaction_type(opp);

    if ((G_Objects[attacker + 1].hit_transition_state >= 0
                && (G_Objects[attacker + 1].gen_fly_g[G_Objects[attacker + 1].hit_transition_state][react_type]
                    || G_Objects[attacker + 1].gen_fly_h[G_Objects[attacker + 1].hit_transition_state][react_type]
                    || G_Objects[attacker + 1].gen_fly_v[G_Objects[attacker + 1].hit_transition_state][react_type]))
            || (G_Objects[attacker + 1].hit_transition_state >= 0
                && (G_Objects[attacker + 1].gen_fly_g[G_Objects[attacker + 1].hit_transition_state][0]
                    || G_Objects[attacker + 1].gen_fly_h[G_Objects[attacker + 1].hit_transition_state][0]
                    || G_Objects[attacker + 1].gen_fly_v[G_Objects[attacker + 1].hit_transition_state][0])
                && react_type == 12))
    {
        if (react_type == 12)
        {
            G_Objects[attacker + 1].fly_g = G_Objects[attacker + 1].gen_fly_g[G_Objects[attacker + 1].hit_transition_state][0];
            G_Objects[attacker + 1].fly_h = G_Objects[attacker + 1].gen_fly_h[G_Objects[attacker + 1].hit_transition_state][0];
            G_Objects[attacker + 1].fly_v = G_Objects[attacker + 1].gen_fly_v[G_Objects[attacker + 1].hit_transition_state][0];
        }
        else
        {
            G_Objects[attacker + 1].fly_g = G_Objects[attacker + 1].gen_fly_g[G_Objects[attacker + 1].hit_transition_state][react_type];
            G_Objects[attacker + 1].fly_h = G_Objects[attacker + 1].gen_fly_h[G_Objects[attacker + 1].hit_transition_state][react_type];
            G_Objects[attacker + 1].fly_v = G_Objects[attacker + 1].gen_fly_v[G_Objects[attacker + 1].hit_transition_state][react_type];
        }
    }
    else if (!G_Objects[attacker + 1].gen_fly_h[dir][react_type] && react_type == 12 && G_Objects[attacker + 1].gen_fly_h[dir][0])
    {
        G_Objects[attacker + 1].fly_g = G_Objects[attacker + 1].gen_fly_g[dir][0];
        G_Objects[attacker + 1].fly_h = G_Objects[attacker + 1].gen_fly_h[dir][0];
        G_Objects[attacker + 1].fly_v = G_Objects[attacker + 1].gen_fly_v[dir][0];
    }
    else if (G_Objects[attacker + 1].gen_fly_g[dir][react_type] || G_Objects[attacker + 1].gen_fly_h[dir][react_type]
            || G_Objects[attacker + 1].gen_fly_v[dir][react_type])
    {
        G_Objects[attacker + 1].fly_g = G_Objects[attacker + 1].gen_fly_g[dir][react_type];
        G_Objects[attacker + 1].fly_h = G_Objects[attacker + 1].gen_fly_h[dir][react_type];
        G_Objects[attacker + 1].fly_v = G_Objects[attacker + 1].gen_fly_v[dir][react_type];
    }
    else
    {
        G_Objects[attacker + 1].fly_g = default_reaction.gen_fly_g[dir][react_type];
        G_Objects[attacker + 1].fly_h = default_reaction.gen_fly_h[dir][react_type];
        G_Objects[attacker + 1].fly_v = default_reaction.gen_fly_v[dir][react_type];
    }

    react_type = get_attacker_reaction_type(opp);

    if (G_Objects[attacker + 1].hit_transition_state >= 0
            && (G_Objects[attacker + 1].gen_fly_g[G_Objects[attacker + 1].hit_transition_state][react_type]
                || G_Objects[attacker + 1].gen_fly_h[G_Objects[attacker + 1].hit_transition_state][react_type]
                || G_Objects[attacker + 1].gen_fly_v[G_Objects[attacker + 1].hit_transition_state][react_type]))
    {
        // guess: afly_g, afly_h and afly_v were meant, as below
        G_Objects[attacker + 1].fly_g = G_Objects[attacker + 1].gen_fly_g[G_Objects[attacker + 1].hit_transition_state][react_type];
        G_Objects[attacker + 1].fly_h = G_Objects[attacker + 1].gen_fly_h[G_Objects[attacker + 1].hit_transition_state][react_type];
        G_Objects[attacker + 1].fly_v = G_Objects[attacker + 1].gen_fly_v[G_Objects[attacker + 1].hit_transition_state][react_type];
    }
    else if (G_Objects[attacker + 1].gen_fly_g[dir][react_type] || G_Objects[attacker + 1].gen_fly_h[dir][react_type]
            || G_Objects[attacker + 1].gen_fly_v[dir][react_type])
    {
        G_Objects[attacker + 1].afly_g = G_Objects[attacker + 1].gen_fly_g[dir][react_type];
        G_Objects[attacker + 1].afly_h = G_Objects[attacker + 1].gen_fly_h[dir][react_type];
        G_Objects[attacker + 1].afly_v = G_Objects[attacker + 1].gen_fly_v[dir][react_type];
    }
    else
    {
        G_Objects[attacker + 1].afly_g = default_reaction.gen_fly_g[dir][react_type];
        G_Objects[attacker + 1].afly_h = default_reaction.gen_fly_h[dir][react_type];
        G_Objects[attacker + 1].afly_v = default_reaction.gen_fly_v[dir][react_type];
    }
}

/*
================
get_hardhit
================
*/
int get_hardhit(int attacker, int opp)
{
    return G_Objects[attacker + 1].std_hardhit;
}

/*
================
get_angle

The direction in which a hit moves the opponent, relative to where the attacker looks. 0 when the triggers give the angle only for the choice of the
reaction, unless get_reaction_required asks (g_anim_request_f). An attacker who isn't drawn as a mirror image counts the other way round
================
*/
int get_angle(int attacker, int opp)
{
    int react_type;
    int dir;
    int val;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].hit_transition_state >= 0)
        {
            if (!g_anim_request_f
                    && G_Objects[attacker + 1].gen_attack_angle_reaction_only[G_Objects[attacker + 1].hit_transition_state][react_type])
            {
                val = 0;
            }
            else
            {
                val = G_Objects[attacker + 1].gen_attack_angle[G_Objects[attacker + 1].hit_transition_state][react_type];
                if (!G_Objects[attacker + 1].flipped_f)
                {
                    val = 4096 - val;
                }
            }

            return val;
        }

        if (!g_anim_request_f && G_Objects[attacker + 1].gen_attack_angle_reaction_only[dir][react_type])
        {
            val = 0;
        }
        else
        {
            val = G_Objects[attacker + 1].gen_attack_angle[dir][react_type];
            if (!G_Objects[attacker + 1].flipped_f)
            {
                val = 4096 - val;
            }
        }

        return val;
    }

    react_type = get_reaction_type(opp);

    if (G_Objects[attacker + 1].hit_transition_state >= 0)
    {
        if (!g_anim_request_f && G_Objects[attacker + 1].gen_attack_angle_reaction_only[G_Objects[attacker + 1].hit_transition_state][react_type])
        {
            val = 0;
        }
        else
        {
            val = G_Objects[attacker + 1].gen_attack_angle[G_Objects[attacker + 1].hit_transition_state][react_type];
            if (!G_Objects[attacker + 1].flipped_f)
            {
                val = 4096 - val;
            }
        }

        return val;
    }

    if (!g_anim_request_f && G_Objects[attacker + 1].gen_attack_angle_reaction_only[dir][react_type])
    {
        val = 0;
    }
    else
    {
        val = G_Objects[attacker + 1].gen_attack_angle[dir][react_type];
        if (!G_Objects[attacker + 1].flipped_f)
        {
            val = 4096 - val;
        }
    }

    return val;
}

/*
================
get_slide

How fast the opponent slides after that
================
*/
int get_slide(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_slide[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_slide[dir][react_type];
        }
    }

    react_type = get_reaction_type(opp);

    if ((G_Objects[attacker + 1].hit_transition_state >= 0
                && G_Objects[attacker + 1].gen_slide[G_Objects[attacker + 1].hit_transition_state][react_type])
            || (G_Objects[attacker + 1].hit_transition_state >= 0
                && G_Objects[attacker + 1].gen_slide[G_Objects[attacker + 1].hit_transition_state][0] && react_type == 12))
    {
        if (react_type == 12)
        {
            return G_Objects[attacker + 1].gen_slide[G_Objects[attacker + 1].hit_transition_state][0];
        }
        else
        {
            return G_Objects[attacker + 1].gen_slide[G_Objects[attacker + 1].hit_transition_state][react_type];
        }
    }

    if (!G_Objects[attacker + 1].gen_slide[dir][react_type] && react_type == 12
            && G_Objects[attacker + 1].gen_slide[dir][0])
    {
        return G_Objects[attacker + 1].gen_slide[dir][0];
    }

    if (G_Objects[attacker + 1].gen_slide[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide[dir][react_type];
    }

    return default_reaction.gen_slide[dir][react_type];
}

/*
================
get_slide_friction

What slows the opponent down in the slide
================
*/
int get_slide_friction(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_slide_friction[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_slide_friction[dir][react_type];
        }
    }

    react_type = get_reaction_type(opp);

    if (G_Objects[attacker + 1].hit_transition_state >= 0
            && G_Objects[attacker + 1].gen_slide_friction[G_Objects[attacker + 1].hit_transition_state][react_type])
    {
        return G_Objects[attacker + 1].gen_slide_friction[G_Objects[attacker + 1].hit_transition_state][react_type];
    }

    if (G_Objects[attacker + 1].gen_slide_friction[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide_friction[dir][react_type];
    }

    return default_reaction.gen_slide_friction[dir][react_type];
}

/*
================
get_slide_steps

For how many frames
================
*/
int get_slide_steps(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_slide_steps[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_slide_steps[dir][react_type];
        }
    }

    react_type = get_reaction_type(opp);

    if ((G_Objects[attacker + 1].hit_transition_state >= 0
                && G_Objects[attacker + 1].gen_slide_steps[G_Objects[attacker + 1].hit_transition_state][react_type])
            || (G_Objects[attacker + 1].hit_transition_state >= 0
                && G_Objects[attacker + 1].gen_slide_steps[G_Objects[attacker + 1].hit_transition_state][0] && react_type == 12))
    {
        if (react_type == 12)
        {
            return G_Objects[attacker + 1].gen_slide_steps[G_Objects[attacker + 1].hit_transition_state][0];
        }
        else
        {
            return G_Objects[attacker + 1].gen_slide_steps[G_Objects[attacker + 1].hit_transition_state][react_type];
        }
    }

    if (!G_Objects[attacker + 1].gen_slide_steps[dir][react_type] && react_type == 12
            && G_Objects[attacker + 1].gen_slide_steps[dir][0])
    {
        return G_Objects[attacker + 1].gen_slide_steps[dir][0];
    }

    if (G_Objects[attacker + 1].gen_slide_steps[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide_steps[dir][react_type];
    }

    return default_reaction.gen_slide_steps[dir][react_type];
}

/*
================
get_wall_friction

The friction for an attacker who is pushed back because the opponent stands at the edge of the arena
================
*/
int get_wall_friction(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type_wall(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_slide_friction[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_slide_friction[dir][react_type];
        }
    }

    react_type = get_wall_reaction_type(&G_Objects[opp + 1]);

    if (G_Objects[attacker + 1].gen_slide_friction[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide_friction[dir][react_type];
    }

    return get_slide_friction(attacker, opp);
}

/*
================
get_wall_position_relative_f
================
*/
int get_wall_position_relative_f(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type_wall(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_position_relative_f[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_position_relative_f[dir][react_type];
        }
    }

    react_type = get_wall_reaction_type(&G_Objects[opp + 1]);

    return G_Objects[attacker + 1].gen_position_relative_f[dir][react_type];
}

/*
================
get_wall_distance

How far that attacker is moved at once
================
*/
int get_wall_distance(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type_wall(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_distance[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_distance[dir][react_type];
        }
    }

    react_type = get_wall_reaction_type(&G_Objects[opp + 1]);

    if (G_Objects[attacker + 1].gen_distance[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_distance[dir][react_type];
    }

    return get_distance(attacker, opp);
}

/*
================
get_wall_slide

How fast that attacker slides
================
*/
int get_wall_slide(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type_wall(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_slide[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_slide[dir][react_type];
        }
    }

    react_type = get_wall_reaction_type(&G_Objects[opp + 1]);

    if (G_Objects[attacker + 1].gen_slide[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide[dir][react_type];
    }

    return get_slide(attacker, opp);
}

/*
================
get_wall_steps

For how many frames
================
*/
int get_wall_steps(int attacker, int opp)
{
    int react_type;
    int dir;

    dir = get_reaction_direction(attacker, opp);

    react_type = get_dying_type_wall(opp);

    if (react_type)
    {
        if (G_Objects[attacker + 1].gen_slide_steps[dir][react_type])
        {
            return G_Objects[attacker + 1].gen_slide_steps[dir][react_type];
        }
    }

    react_type = get_wall_reaction_type(&G_Objects[opp + 1]);

    if (G_Objects[attacker + 1].gen_slide_steps[dir][react_type])
    {
        return G_Objects[attacker + 1].gen_slide_steps[dir][react_type];
    }

    return get_slide_steps(attacker, opp);
}

/*
================
do_hit_reaction

Starts the opponent's reaction to a hit without a reaction of its own in the triggers. level: 1 hard and high, 2 hard and in the middle, 3 high,
4 in the middle, 5 low, 11 a fall, 12 a hit that kills; the attack's std_hardhit goes first
================
*/
void do_hit_reaction(int attacker, int opp, int level)
{
    MOVE_ENUM move1;
    int yr;
    int angle;
    int dir;

    // Nothing uses these two
    yr = ratan2(Spheres[opp][0].z - Spheres[attacker][0].z, -(Spheres[opp][0].x - Spheres[attacker][0].x)) + 1024;
    angle = angle_diff(G_Objects[opp + 1].yr, yr);

    move1 = IDLE_MOVE;

    switch (level)
    {
    case 11:
        start_animation_at_frame(opp, SHARED_SB00_BNC_ANIM, 0);
        break;

    case 12:
        if (!do_kill_f)
        {
            do_kill_f = 1;
            Victim = opp;
        }
        break;
    }

    yr = get_hardhit(attacker, opp);
    if (yr)
    {
        level = yr;
    }

    // The same for somebody who crouches
    if (anim_p_info[G_Objects[opp + 1].animation_info.current_animation]->move_state & STATE_CROUCHING)
    {
        switch (level)
        {
        case 1:
        case 2:
            level = 8;
            break;

        case 3:
        case 4:
            level = 9;
            break;

        case 5:
            level = 10;
            break;
        }
    }

    // The side it comes from, as in get_reaction_required
    dir = get_reaction_direction(attacker, opp);

    g_anim_request_f = 1;
    angle = get_angle(attacker, opp);
    g_anim_request_f = 0;

    if (angle > 2048)
    {
        angle -= 4096;
    }
    else if (angle < -2048)
    {
        angle += 4096;
    }

    if (angle > 512 && angle < 1536)
    {
        if (G_Objects[opp + 1].flipped_f)
        {
            dir = right_dir_adjust[dir];
        }
        else
        {
            dir = left_dir_adjust[dir];
        }
    }
    else if (angle < -512 && angle > -1536)
    {
        if (!G_Objects[opp + 1].flipped_f)
        {
            dir = right_dir_adjust[dir];
        }
        else
        {
            dir = left_dir_adjust[dir];
        }
    }

    switch (level)
    {
    case 1:
        move1 = hard_high_hit_list[dir];
        break;

    case 2:
        move1 = hard_mid_hit_list[dir];
        break;

    case 3:
        move1 = high_hit_list[dir];
        break;

    case 4:
        move1 = mid_hit_list[dir];
        break;

    case 5:
        move1 = low_hit_list[dir];
        break;

    case 8:
        move1 = hard_crouch_hit_list[dir];
        break;

    case 9:
        move1 = high_crouch_hit_list[dir];
        break;

    case 10:
        move1 = low_crouch_hit_list[dir];
        break;
    }

    if (G_Objects[opp + 1].animation_info.current_animation != SHARED_SN00_WAL_ANIM)
    {
        G_Objects[opp + 1].anim_backup = G_Objects[opp + 1].animation_info.current_animation;
        G_Objects[opp + 1].animation_info.current_animation = 0;
        start_move(opp, move1);
    }
    else
    {
        // At a wall already
        if (!G_Objects[attacker + 1].bNo_Opp_Wall_React_f)
        {
            G_Objects[opp + 1].animation_info.frame = 2;
        }
        else
        {
            G_Objects[opp + 1].anim_backup = G_Objects[opp + 1].animation_info.current_animation;
            G_Objects[opp + 1].animation_info.current_animation = 0;
            start_move(opp, move1);
        }
    }

    G_Objects[opp + 1].current_move = RECOIL_MOVE;
    G_Objects[opp + 1].no_move_slide_reset = 0;

    Copy_Triggers(&G_Objects[attacker + 1], &G_Objects[opp + 1]);
}

/*
================
do_block

What happens when an attack is blocked: the opponent answers it with a counter, or shows the block (anim) and is pushed back. Returns 0 when it hits
after all. high: the states in which it can't be blocked. part: what struck, 1 to 6 a leg, 8 to 14 an arm, 17 a weapon
================
*/
int do_block(int attacker, int opp, int high, int anim, int part)
{
    int countered_f;
    int counter_anim;
    int damage;
    int relative_f;
    int required_reaction;
    G_Object_Type *attacker_p;
    G_Object_Type *opp_p;
    int frame;

    counter_anim = 0;
    frame = 0;

    attacker_p = &G_Objects[attacker + 1];
    opp_p = &G_Objects[opp + 1];

    if (opp_p->uninteruptable_f == 3 || opp_p->uninteruptable_f == 4)
    {
        return 0;
    }

    if (opp_p->attack_to_block_delay)
    {
        return 0;
    }

    countered_f = 0;

    // A counter that the opponent was waiting with
    if (!opp_p->end_counters_count && !attacker_p->iNo_Reaction_Counter_f && attacker_p->throwee == -1 && attacker_p->thrower == -1)
    {
        if (opp_p->counter_f)
        {
            if ((opp_p->counter_f & 8) && ((part >= 8 && part <= 14) || (part == 17 && !Sort_Weapon_Part(attacker_p)))
                    && !(attacker_p->state & STATE_IN_AIR))
            {
                counter_anim = anim_p_info[opp_p->animation_info.current_animation]->counter_punch;
            }
            else if ((opp_p->counter_f & 0x10) && (part >= 1 && part <= 6) && !(attacker_p->state & STATE_IN_AIR))
            {
                counter_anim = anim_p_info[opp_p->animation_info.current_animation]->counter_kick;
            }
            else
            {
                if (!(high & STATE_STANDING))
                {
                    counter_anim = anim_p_info[opp_p->animation_info.current_animation]->counter_high;
                }
                else
                {
                    counter_anim = anim_p_info[opp_p->animation_info.current_animation]->counter_low;
                }
            }
        }
    }

    // A counter that the computer's player has chosen
    if (AI[opp_p->object_number - 1].iAI_On && AI[opp_p->object_number - 1].iCounter_Anim && !attacker_p->iNo_Reaction_Counter_f
            && attacker_p->throwee == -1 && attacker_p->thrower == -1)
    {
        counter_anim = AI[opp_p->object_number - 1].iCounter_Anim;
        AI[opp_p->object_number - 1].iCounter_Anim = 0;
    }

    if (counter_anim)
    {
        attacker_p->tween_lock_part = -1;
        attacker_p->hold_frame_cnt = 0;

        opp_p->yr = ratan2(attacker_p->z - opp_p->z, -(attacker_p->x - opp_p->x)) + 1024;

        start_throw_or_tween_animation(opp, counter_anim, 0, 0, 0);
        attacker_p->no_tech_roll_f = 1;
        countered_f = 1;

        func_00164A98(InGame_Text[133], callout_green, opp);        // "counter attack"
    }

    if (countered_f)
    {
        opp_p->counter_f = 0;
        opp_p->counter_count = 0;
        opp_p->after_counter_count = 17;
        opp_p->doing_counter_f = 1;
        opp_p->current_move = ATTACK_MOVE;
        opp_p->last_nearest_player = attacker;
        opp_p->last_nearest_count = 0;

        G_Objects[attacker + 1].current_move = RECOIL_MOVE;
        clear_buffered_moves(1 << attacker);

        tgtGet_Sub_Object_Position(&G_Objects[opp + 1], &tsobject, body_part[opp][0], 0, 0, 0);

        attacker_p->combo_hits = 0;
        attacker_p->multi_hits = 0;
        attacker_p->multi_hit_anims = 0;
        attacker_p->multi_hit_new_f = 0;
        for (int c = 0; c < 5; c++)
        {
            attacker_p->class_info[c] = 0;
        }
        attacker_p->override_max_f = 0;
        hit_total[attacker] = 0;

        return 1;
    }

    if (opp_p->counter_f || opp_p->current_move == RECOIL_MOVE || opp_p->current_move == FALL_MOVE || attacker_p->doing_counter_f)
    {
        anim = -1;
    }

    if (anim != -1)
    {
        opp_p->current_move = BLOCK_MOVE;

        get_float(attacker, opp);

        required_reaction = get_reaction_required(attacker, opp, part);
        if (required_reaction)
        {
            anim = required_reaction & 0xFFFF;
            frame = (required_reaction >> 16) & 0xFF;
        }

        if (attacker_p->block_delay)
        {
            opp_p->blocking_count = attacker_p->block_delay;
        }
        else
        {
            opp_p->blocking_count = 8;
            if (required_reaction || G_Objects[attacker + 1].fly_g)
            {
                opp_p->blocking_count = 8;
            }
        }

        attacker_p->combo_hits = 0;
        attacker_p->multi_hits = 0;
        attacker_p->multi_hit_anims = 0;
        attacker_p->multi_hit_new_f = 0;
        for (int c = 0; c < 5; c++)
        {
            attacker_p->class_info[c] = 0;
        }
        attacker_p->override_max_f = 0;
        hit_total[attacker] = 0;

        tgtGet_Sub_Object_Position(&G_Objects[opp + 1], &tsobject, body_part[opp][part], 0, 0, 0);
        StartBlockEffect(tsobject.x, attack_part.y, tsobject.z);

        if (!required_reaction)
        {
            opp_p->block_stage = 1;
        }

        relative_f = get_position_relative_f(attacker, opp);

        hit_distancing(1, attacker, opp);

        // Into the air, both of them
        if (opp_p->y - opp_p->floor_height < -0.5f || opp_p->floating == 1 || opp_p->in_air_f || attacker_p->fly_g)
        {
            if (attacker_p->afly_v)
            {
                attacker_p->vy = -attacker_p->afly_v;
            }
            if (attacker_p->afly_g)
            {
                attacker_p->fall_gravity = attacker_p->afly_g;
            }

            opp_p->vy = -attacker_p->fly_v;
            opp_p->fall_gravity = attacker_p->fly_g;
            if (opp_p->fall_gravity == 1)
            {
                opp_p->flyback_f = 1;
            }

            if (opp_p->slide_friction <= 0)
            {
                opp_p->slide_friction = 1;
            }
            if (opp_p->fall_gravity < 30)
            {
                opp_p->fall_gravity = 30;
            }
            // BUG: always the second fighter, whoever is hit
            if (G_Objects[2].vy > 250.0f)
            {
                G_Objects[2].vy = 250.0f;
            }

            if (relative_f & 2)
            {
                opp_p->y = attacker_p->y - attacker_p->fly_h;
            }
            else
            {
                if (opp_p->y - opp_p->floor_height < -0.5f || opp_p->floating == 1 || opp_p->in_air_f)
                {
                    opp_p->y = opp_p->y - attacker_p->fly_h;
                }
                else
                {
                    opp_p->y = opp_p->floor_height - attacker_p->fly_h;
                }
            }
        }

        if ((anim_p_info[opp_p->animation_info.current_animation]->move_state & STATE_IN_AIR) && (relative_f & 2))
        {
            opp_p->y += 700.0f;
        }

        opp_p->animation_info.current_animation = 0;
        start_animation_at_frame(opp, anim, frame);

        Copy_Triggers(&G_Objects[attacker + 1], &G_Objects[opp + 1]);

        if (G_Objects[attacker + 1].block_shake)
        {
            Camera_Shake = G_Objects[attacker + 1].block_shake;
        }

        // An attacker who is powered up does damage through the block
        if (attacker_p->powered_up_count)
        {
            damage = attacker_p->hit_damage;
            if (!damage)
            {
                damage = anim_p_info[attacker_p->animation_info.current_animation]->power;
            }

            update_kill_meter(attacker, damage, opp, 0, anim_p_info[attacker_p->animation_info.current_animation]->pad);
        }

        damage = attacker_p->guard_damage;
        if (damage)
        {
            update_kill_meter(attacker, damage, opp, 1, anim_p_info[attacker_p->animation_info.current_animation]->pad);
        }

        if (required_reaction)
        {
            opp_p->current_move = RECOIL_MOVE;
        }

        if (!opp_p->energy_meter)
        {
            opp_p->block_stage = 0;
            return 0;
        }

        return 1;
    }

    return 0;
}

/*
================
do_mblock

Lets the opponent block an attack: when the pad is held away from the attacker, or the block type or a counter does it by itself, and the opponent's
move allows it. Somebody who lies on the ground or stands in another stance can't. The computer's player is asked first what it presses. Returns 1 for
an attack that was blocked and so doesn't hit
================
*/
int do_mblock(int attacker, int opp, int part, int a_anim)
{
    int anim;
    int high;
    G_Object_Type *opp_p;
    int backwards;

    opp_p = &G_Objects[opp + 1];

    if (opp_p->iGround_React_f)
    {
        return 0;
    }

    if ((opp_p->state & STATE_ALTERNATE1) || (opp_p->state & STATE_ALTERNATE2))
    {
        return 0;
    }

    if (AI[opp].iAI_On)
    {
        int ai_padd;                            // our name

        ai_padd = func_00106E98(opp, 1);
        if (ai_padd)
        {
            opp_p->padd = ai_padd;
        }
    }

    if (opp_p->sStop_Infinite_f == 0 && opp_p->current_move == RECOIL_MOVE)
    {
        if ((joypad_data.pad[opp_p->object_number - 1].raw & SCE_PADLdown) || (opp_p->padd & SCE_PADLdown))
        {
            opp_p->state = STATE_CROUCHING;
            opp_p->current_move = CROUCH_MOVE;
        }
        else
        {
            opp_p->state = STATE_STANDING;
            opp_p->current_move = IDLE_MOVE;
        }
    }

    anim = choose_block(opp_p, attacker, &high, a_anim);
    change_hit_height(opp_p, high);

    if (G_Flags2.block_disable == 1 << opp)
    {
        return 0;
    }

    if (opp_p->after_counter_count || (opp_p->block_counter_count && opp_p->counter_count))
    {
        return 0;
    }

    if (((opp_p->move_direction & 2) && (opp_p->padd & SCE_PADLleft)) || ((opp_p->move_direction & 1) && (opp_p->padd & SCE_PADLright)))
    {
        backwards = 1;
    }
    else
    {
        backwards = 0;
    }

    if ((G_Flags2.block_type == 1 || (G_Flags2.block_type == 2 && G_Block_Once_count > 0) || backwards || opp_p->counter_f
                || opp_p->reaction_counter_timer)
            && (G_Objects[attacker + 1].doing_counter_f || opp_p->current_move == BLOCK_MOVE || opp_p->current_move == CROUCH_MOVE
                || opp_p->current_move == IDLE_MOVE || opp_p->current_move == START_JUMP_MOVE || opp_p->current_move == JUMP_MOVE
                || opp_p->current_move == JUMPF_MOVE || opp_p->current_move == JUMPB_MOVE || opp_p->counter_f || opp_p->current_move == WALK_MOVE
                || ((opp_p->current_move == RECOIL_MOVE || opp_p->current_move == FALL_MOVE) && opp_p->reaction_counter_timer)))
    {
        G_Objects[opp + 1].has_blocked |= 1 << attacker;

        if (do_block(attacker, opp, high, anim, part))
        {
            DoBlockSounds(attacker, opp);

            G_Objects[attacker + 1].last_was_blocked_count = 100;
            if (G_Flags2.block_type == 2)
            {
                G_Block_Once_count = 30;
            }
            return 1;
        }
    }

    return 0;
}

/*
================
check_reaction_delay

Holds the opponent's reaction for the frames that the triggers of the attack give, packed into one number: steps of a tween in the bits 0 to 5, frames
for which the animation stands still from 6 on, the delay of the slide from 12 and that of the fall from 18. COUNTER1B_MOVE has no
tween
================
*/
void check_reaction_delay(int attacker, int opp)
{
    G_Object_Type *opp_p;
    long freeze;
    int freeze_tween;
    int react_type;
    int dir;

    opp_p = &G_Objects[opp + 1];

    dir = get_reaction_direction(attacker, opp);

    react_type = get_reaction_type(opp);

    if (G_Objects[attacker + 1].hit_transition_state >= 0
            && G_Objects[attacker + 1].gen_hittee_freeze[G_Objects[attacker + 1].hit_transition_state][react_type])
    {
        freeze = G_Objects[attacker + 1].gen_hittee_freeze[G_Objects[attacker + 1].hit_transition_state][react_type];
    }
    else
    {
        freeze = G_Objects[attacker + 1].gen_hittee_freeze[dir][react_type];
    }

    if (!freeze)
    {
        freeze = default_reaction.gen_hittee_freeze[dir][react_type];
    }

    freeze_tween = freeze & 0x3F;

    if (freeze_tween && G_Objects[opp + 1].animation_info.current_animation != moves_to_anims[G_Objects[opp + 1].character_type][COUNTER1B_MOVE])
    {
        opp_p->animation_info.tween_from_current = 0;
        start_tween_no_resets_animation(opp_p->object_number - 1, opp_p->animation_info.current_animation,
                opp_p->animation_info.frame + 1, freeze_tween);
    }

    opp_p->slide_delay = (freeze >> 12) & 0x3F;
    opp_p->fall_delay = (freeze >> 18) & 0x3F;
    opp_p->hold_frame_cnt = (freeze >> 6) & 0x3F;
}

/*
================
when_hit

An attack has touched the opponent: works out whether it counts, whether it is blocked, what damage it does and how the opponent reacts, and starts
effects and the texts at the side of the screen. apart: the limb that struck. part: the limb that was hit. Returns 0 when the attack goes on as if it
had missed
================
*/
int when_hit(int attacker, int apart, int opp, int part)
{
    G_Object_Type *attacker_p;
    G_Object_Type *opp_p;
    int ii;
    int t;
    int y;
    int a_anim;
    int relative_f;
    int damage;
    bool hit_fx_f;

    attacker_p = &G_Objects[attacker + 1];
    opp_p = &G_Objects[opp + 1];

    unknown_002B7084 = 0;

    // An animation that turns the opponent round has got so far that it is done
    if (CheckFlipFlags(opp_p) && opp_p->animation_info.frame >= anim_p_info[opp_p->animation_info.current_animation]->flip)
    {
        opp_p->flipped_f = 1 - opp_p->flipped_f;
        if (opp_p->chain_flip_f != opp_p->flipped_f)
        {
            opp_p->chain_toflip_f = 1;
        }
        else
        {
            opp_p->chain_toflip_f = 0;
        }
    }

    func_00107928(opp_p->object_number - 1, 0, 1);
    attacker_p->opp_ground_react_f = opp_p->iGround_React_f;

    if (Update_Projectil_Shield(attacker, apart, opp) == 1)
    {
        return 1;
    }

    unknown_002B7084 = 1;

    // An attack that hits only somebody in the air
    if (!(opp_p->state & STATE_IN_AIR) && opp_p->current_move != FALL_MOVE && opp_p->uninteruptable_f != 4 && attacker_p->hits_air_only_f)
    {
        return 1;
    }

    unknown_002B7084 = 2;

    Process_Stun_Reaction(STUN_CLEAR_COUNTER, attacker, opp, 0);
    Process_Stun_Reaction(STUN_CHECK_FLOAT, attacker, opp, part);
    Update_Nightcrawler_Level_4_Super(2, apart, part, 0);

    attacker_p->pre_hit_state = attacker_p->state;
    attacker_p->pre_hit_move = attacker_p->current_move;

    opp_p->pre_hit_state = opp_p->state;
    opp_p->pre_hit_move = opp_p->current_move;
    opp_p->block_stage = 0;

    opp_p->no_tech_roll_f = 0;
    if (anim_p_info[attacker_p->animation_info.current_animation]->pad)
    {
        opp_p->no_tech_roll_f = 1;
    }

    // The sound of the opponent's move ends
    if (opp_p->sound_voice != 0xFFFFFFFF && pxSoundStatusVoice(opp_p->sound_voice))
    {
        pxSoundStopVoice(opp_p->sound_voice);
        opp_p->sound_voice = -1;
    }

    // A new combo begins, so the opponent doesn't fall faster yet
    if (opp_p->current_move != FALL_MOVE)
    {
        attacker_p->iIncrease_Grav_Count = 0;
    }

    attacker_p->sFirst_Hit_Of_Attack_f = 1;

    if (attacker_p->sSuper_Lock_Value)
    {
        func_00164A98(InGame_Text[143], callout_pink, opp_p->object_number - 1);        // "super disabled"
        opp_p->sSuper_Lock_Timer = attacker_p->sSuper_Lock_Value;
    }

    func_001F0630(attacker_p, opp_p);

    // An opponent on the ground is hit only by an attack that has a reaction for it
    if (opp_p->iGround_React_f == 1)
    {
        if (!G_Objects[attacker + 1].gen_reaction_required[0][15])
        {
            return 1;
        }
    }
    else if (opp_p->iGround_React_f == 2)
    {
        if (!G_Objects[attacker + 1].gen_reaction_required[0][14])
        {
            return 1;
        }
    }

    unknown_002B7084 = 3;

    func_0011E610(opp_p);

    opp_p->get_up_anim = 0;
    opp_p->land_anim = 0;
    opp_p->sDef_Landing_f = 1;
    opp_p->sDef_Get_Up_f = 1;
    opp_p->landing_state = -1;

    if (attacker_p->unthrowable_f == 2)
    {
        attacker_p->unthrowable_f = 0;
    }

    attacker_p->last_hittee = opp;
    attacker_p->last_hittee_move = opp_p->current_move;
    attacker_p->last_hit_opp_count = 0;

    opp_p->tech_roll = 0;
    opp_p->last_b_f_l_r_dir = 0;
    opp_p->last_hit_count = 0;
    opp_p->last_hit_by = attacker;
    opp_p->last_hit_with = attacker_p->animation_info.current_animation;

    for (ii = 0; ii < 12; ii++)
    {
        g_TR_Trail[opp][ii].Trail_Data.iKill_f |= 1;
    }

    if ((G_Objects[attacker + 1].priority == 3 && G_Objects[opp + 1].priority == 2)
            || (G_Objects[attacker + 1].priority == 2 && G_Objects[opp + 1].priority == 1)
            || (G_Objects[attacker + 1].priority == 1 && G_Objects[opp + 1].priority == 3))
    {
        G_Objects[attacker + 1].counterhitable = 1;
        return 1;
    }

    unknown_002B7084 = 4;

    FX_Check_Gambit_Effects_On_Hit(attacker_p, opp_p, apart);

    opp_p->yr += opp_p->reaction_rotate;

    a_anim = attacker_p->last_attack_anim;

    if (G_Objects[opp + 1].state & STATE_LYING)
    {
        return 1;
    }

    opp_p->start_jump_f = 0;

    attacker_p->has_hit |= 1 << opp;

    unknown_002B7084 = 5;

    // Who can't be hit now
    if (!Kill_Time_f
            && (CheckUninterruptable(attacker_p, opp_p) || (opp_p->uninteruptable_f == 2 && !attacker_p->fly_h) || opp_p->thrower != -1
                || opp_p->throwee != -1 || opp_p->invunerable_count)
            && !attacker_p->counter_count && !attacker_p->after_counter_count)
    {
        return 1;
    }

    unknown_002B7084 = 6;
    gEvadeTimer = 0;

    if (super_combo_f)
    {
        return 0;
    }

    unknown_002B7084 = 7;

    if (G_Canned_Follow && G_Canned_Follow->object_number == opp_p->object_number)
    {
        opp_p->camera_control = 0;
        x_base = 1e10f;
        CCC_p = NULL;
    }

    clear_stuff(opp, opp_p);

    if (opp_p->sRotate_On_Frame == 1)
    {
        opp_p->yr += anim_p_info[opp_p->animation_info.current_animation]->rotate;
    }

    if (anim_p_info[opp_p->animation_info.current_animation]->shared_end_flipped)
    {
        opp_p->yr += 2048.0f;
    }

    if (attacker_p->doing_counter_f)
    {
        if (attacker_p->last_success_counter > 0)
        {
            opp_p->end_counters_count = 30;
            opp_p->counter_count = 0;
        }

        attacker_p->last_success_counter = 40;
    }

    AI[attacker].iHas_Hit_f = 1;

    if (!opp_p->flying_count && do_mblock(attacker, opp, apart, a_anim))
    {
        opp_p->pre_hit_state |= STATE_BLOCKING;
        return 1;
    }

    func_00106E98(opp, 2);

    unknown_002B7084 = 11;

    if (anim_p_info[attacker_p->animation_info.current_animation]->interrupt_with_jump_f && !callouts[attacker_p->object_number - 1].iState
            && !opp_p->iGround_React_f && !attacker_p->air_seek_f)
    {
        func_00164A98(InGame_Text[135], callout_white, attacker_p->object_number - 1);  // "air seek"
    }

    if (a_anim == PHOENIX_K10_MISC_ANIM)
    {
        opp_p->reverse_controls_count = 600;
        func_00164A98(InGame_Text[139], callout_pink, opp_p->object_number - 1);        // "confused"
    }

    G_Block_Once_count = 30;

    if (G_Objects[opp + 1].wall_stick)
    {
        G_Objects[opp + 1].yr = G_Objects[attacker + 1].yr + 2048.0f;
    }

    opp_p->counter_count = 0;

    // The combo goes on while the opponent hasn't recovered from the last hit
    if (opp_p->current_move == FALL_MOVE || opp_p->current_move == RECOIL_MOVE || opp_p->current_move == LIE_MOVE)
    {
        if (opp_p->uninteruptable_f == 1 && attacker_p->override_class >= 0)
        {
            if (attacker_p->combo_hits + attacker_p->multi_hits < 2 || attacker_p->combo_hits_timer < 90)
            {
                if (attacker_p->class_info[attacker_p->override_class] < attacker_p->override_count)
                {
                    attacker_p->class_info[attacker_p->override_class]++;
                }

                if (attacker_p->override_class == 0)
                {
                    attacker_p->override_max_f = 1;
                }
            }
        }

        if (opp_p->sStop_Infinite_f || opp_p->current_move != RECOIL_MOVE)
        {
            if (anim_p_info[a_anim]->pad)
            {
                attacker_p->multi_hits++;
            }
            else
            {
                attacker_p->combo_hits++;
            }
        }
        else
        {
            if (anim_p_info[a_anim]->pad)
            {
                attacker_p->multi_hits = 1;
            }
            else
            {
                attacker_p->combo_hits = 1;
            }
        }

        attacker_p->last_hit_animation = a_anim;
        attacker_p->combo_hits_timer = 100;
        attacker_p->combo_last_hit_timer = 100;
    }
    else
    {
        attacker_p->last_hit_animation = a_anim;

        // The last combo is over and gets its rating
        StartComboRating(attacker_p->object_number - 1, attacker_p->combo_hits + attacker_p->multi_hits);

        if (anim_p_info[a_anim]->pad)
        {
            attacker_p->combo_hits = 0;
            attacker_p->multi_hits = 1;
        }
        else
        {
            attacker_p->multi_hits = 0;
            attacker_p->combo_hits = 1;
        }

        attacker_p->combo_hits_timer = 100;
        attacker_p->combo_last_hit_timer = 100;
    }

    damage = 0;
    if (a_anim == attacker_p->animation_info.current_animation)
    {
        damage = attacker_p->hit_damage;
    }
    if (!damage)
    {
        damage = anim_p_info[a_anim]->power;
    }

    update_kill_meter(attacker, damage, opp, 0, anim_p_info[a_anim]->pad);

    if (attacker_p->combo_hits + attacker_p->multi_hits == 1)
    {
        hit_total[attacker] = hit_power[attacker];
    }

    if (attacker_p->combo_hits + attacker_p->multi_hits > 1)
    {
        UpdateComboMeterHits(attacker, attacker_p->combo_hits + attacker_p->multi_hits);
    }

    if (opp_p->energy_meter && !opp_p->interrupt_jump_f && opp_p->current_move != LIE_MOVE)
    {
        attacker_p->hit_transition_state = CheckForTransition(attacker_p, opp_p);
    }

    if ((opp_p->state & STATE_LYING) && opp_p->uninteruptable_f != 4)
    {
        opp_p->down_time = 24;
    }
    else
    {
        opp_p->down_time = anim_p_info[attacker_p->animation_info.current_animation]->down_time;
    }

    // Where the particles of the hit appear
    y = attack_part.y;
    tgtGet_Sub_Object_Position(opp_p, &tsobject, body_part[opp][part], 0, 0, 0);

    t = attacker_p->hit_sprite_object;
    if (t != -1)
    {
        if (opp_p->flipped_f)
        {
            t = right_left_flip[t];
        }

        tgtGet_Sub_Object_Position(opp_p, &tsobject, body_part[opp][t], 0, 0, 0);
        y = tsobject.y;
    }

    hit_fx_f = FX_HitOccurred(attacker, y);
    hit_fx_f |= g_BeamFX[attacker_p->object_number - 1].Beam_HitOccurred(attacker_p);

    if (!no_hit_sprite && !hit_fx_f)
    {
        if (!attacker_p->No_Hit_Sprite_f)
        {
            if (attacker_p->hit_sprite_group >= 0)
            {
                int group;

                group = attacker_p->hit_sprite_group;
                if (group == 2)
                {
                    group = attacker_p->object_number + 1;
                }

                StartHitParticleEffect(tsobject.x, y, tsobject.z, group, attacker_p->hit_sprite_type);
            }
            else
            {
                if (anim_p_info[a_anim]->power < 3)
                {
                    StartHitParticle1Effect(tsobject.x, y, tsobject.z, 0);
                }
                else if (anim_p_info[a_anim]->power >= 5)
                {
                    StartHitParticle1Effect(tsobject.x, y, tsobject.z, 2);
                }
                else
                {
                    StartHitParticle1Effect(tsobject.x, y, tsobject.z, 1);
                }
            }
        }
    }

    if (attacker_p->hit_shake)
    {
        Camera_Shake = attacker_p->hit_shake;
    }

    opp_p->current_move = RECOIL_MOVE;

    if (opp_p->iGround_React_f)
    {
        DoHitAllSound(attacker, opp, part, 11);
    }

    if (opp_p->uninteruptable_f == 3 || opp_p->uninteruptable_f == 4)
    {
        tgtGet_Sub_Object_Position(opp_p, &tsobject, 0, 0, 0, 0);
        opp_p->y = tsobject.y;
        opp_p->pre_hit_state = STATE_IN_AIR;
        opp_p->state = STATE_IN_AIR;

        if (opp_p->y - (opp_p->floor_height - 600.0f) > 0.5f)
        {
            opp_p->y = opp_p->floor_height - 600.0f;
        }
    }

    if (opp_p->state & STATE_FLYING)
    {
        tgtGet_Sub_Object_Position(opp_p, &tsobject, 0, 0, 0, 0);
        opp_p->y = tsobject.y;

        if (opp_p->y > opp_p->floor_height + -600.0f)
        {
            opp_p->y = opp_p->floor_height + -600.0f;
        }
    }

    opp_p->state &= ~STATE_FLYING;
    opp_p->state &= ~STATE_ALTERNATE;
    opp_p->alternate_idle_node = 0;
    opp_p->idle_timer = 0;

    FX_KillCharacterEffects(opp_p);

    if ((anim_p_info[opp_p->animation_info.current_animation]->move_state & STATE_IN_AIR)
            && (opp_p->y - opp_p->floor_height > 0.5f || opp_p->y - opp_p->floor_height < -0.5f))
    {
        opp_p->y -= 700.0f;
    }

    get_float(attacker, opp);

    if (opp_p->floating == 2)
    {
        opp_p->current_move = FALL_MOVE;
        return 1;
    }

    unknown_002B7084 = 8;

    if (opp_p->y - opp_p->floor_height < -0.5f || opp_p->floating == 1 || opp_p->in_air_f || attacker_p->fly_g)
    {
        // The hit throws the opponent into the air
        opp_p->slide_steps = 15;

        if (opp_p->dying_f && Count_Living_Players() >= 2)
        {
            opp_p->current_move = FALL_MOVE;
            opp_p->floating = 2;
            return 1;
        }

        relative_f = get_position_relative_f(attacker, opp);

        hit_distancing(0, attacker, opp);

        // This animation throws the other way
        if (opp_p->animation_info.current_animation == WOLVERI_R21_THRW_ANIM)
        {
            opp_p->vx = -opp_p->vx;
            opp_p->vz = -opp_p->vz;
        }

        if (opp_p->fall_gravity == 1)
        {
            opp_p->flyback_f = 1;
        }

        attacker_p->y -= attacker_p->afly_h;
        if (attacker_p->afly_v)
        {
            attacker_p->vy = -attacker_p->afly_v;
        }
        if (attacker_p->afly_g)
        {
            attacker_p->fall_gravity = attacker_p->afly_g;
        }

        // The longer the combo, the faster the fall
        opp_p->vy = -attacker_p->fly_v;
        if (attacker_p->iIncrease_Grav_Count > 1 && !anim_p_info[attacker_p->animation_info.current_animation]->iNo_Added_Gravity_f)
        {
            opp_p->fall_gravity = attacker_p->fly_g + (attacker_p->iIncrease_Grav_Count - 1);
        }
        else
        {
            opp_p->fall_gravity = attacker_p->fly_g;
        }
        attacker_p->iIncrease_Grav_Count++;

        if (opp_p->fall_gravity == 1)
        {
            opp_p->flyback_f = 1;
        }

        if (relative_f & 2)
        {
            if (opp_p->character_type == 20)
            {
                opp_p->y = attacker_p->y - attacker_p->fly_h - unknown_00235210;
            }
            else
            {
                opp_p->y = attacker_p->y - attacker_p->fly_h;
            }
        }
        else
        {
            if (opp_p->y - opp_p->floor_height < -0.5f || opp_p->floating == 1 || opp_p->in_air_f)
            {
                opp_p->y -= attacker_p->fly_h;

                if (opp_p->y - (opp_p->floor_height - 600.0f) > 0.5f)
                {
                    opp_p->y = opp_p->floor_height - 600.0f;
                }
            }
            else
            {
                if (opp_p->character_type == 20)
                {
                    opp_p->y = opp_p->floor_height - attacker_p->fly_h - unknown_00235210;
                }
                else
                {
                    opp_p->y = opp_p->floor_height - attacker_p->fly_h;
                }
            }
        }

        t = get_reaction_required(attacker, opp, part);
        if (t)
        {
            int anim;
            int frame;

            opp_p->land_anim = get_landing_required(attacker, opp);
            opp_p->get_up_anim = get_get_up_required(attacker, opp);

            anim = t & 0xFFFF;
            frame = (t >> 16) & 0xFF;

            if (anim_p_info[attacker_p->animation_info.current_animation]->remultihit_delay >= 0 || opp_p->animation_info.current_animation != anim)
            {
                start_animation_at_frame(opp, anim, frame);
            }
        }

        opp_p->floating = 2;
        opp_p->current_move = FALL_MOVE;
        opp_p->state = 0;

        DoHitAllSound(attacker, opp, part, 6);

        if (opp_p->flyback_f)
        {
            opp_p->uninteruptable_f = 1;
            opp_p->uncollideable_f = 1;

            if (opp_p->y - (opp_p->floor_height - 300.0f) > 0.5f)
            {
                opp_p->y = opp_p->floor_height - 300.0f;
            }
        }

        if (anim_p_info[a_anim]->wall_to_fall && opp_p->flyback_f)
        {
            if (opp_p->last_wall_stick)
            {
                opp_p->wall_stick = 1;
            }
            else
            {
                opp_p->wall_stick = anim_p_info[a_anim]->wall_to_fall;
            }
        }

        return 1;
    }

    unknown_002B7084 = 9;

    if (opp_p->flyback_f)
    {
        opp_p->uninteruptable_f = 1;
        opp_p->uncollideable_f = 1;

        if (opp_p->y - (opp_p->floor_height - 300.0f) > 0.5f)
        {
            opp_p->y = opp_p->floor_height - 300.0f;
        }
    }

    opp_p->recent_hits += anim_p_info[a_anim]->power;
    attacker_p->hold_frame_cnt = 0;

    relative_f = get_position_relative_f(attacker, opp);

    hit_distancing(0, attacker, opp);

    if (get_reaction_required(attacker, opp, part))
    {
        // This one is a fall that begins at the hips
        if ((get_reaction_required(attacker, opp, part) & 0xFFFF) == SHARED_SC00_FLT_ANIM)
        {
            tgtGet_Sub_Object_Position(opp_p, &tsobject, body_part[opp][0], 0, 0, 0);
            opp_p->y = tsobject.y;
            opp_p->vy = -50.0f;
            opp_p->fall_gravity = 10;
            opp_p->current_move = FALL_MOVE;
        }

        opp_p->land_anim = get_landing_required(attacker, opp);
        opp_p->get_up_anim = get_get_up_required(attacker, opp);

        {
            int temp;

            temp = get_reaction_required(attacker, opp, part);
            start_animation_at_frame(opp, temp & 0xFFFF, (temp >> 16) & 0xFF);
        }

        Process_Stun_Reaction(STUN_CHECK_COUNTER, attacker, opp, 0);
        Copy_Triggers(&G_Objects[attacker + 1], &G_Objects[opp + 1]);

        return 1;
    }

    unknown_002B7084 = 10;

    return 0;
}

/*
================
Is_Hit

Does a limb of i touch the part k of j? The ends of arms and legs (3, 6, 10 and 13) sweep over a box from the joint above them, any other part has to
be near enough. A hit leaves its place in attack_part and k in g_hit_part. Effects and weapons are asked first
================
*/
int Is_Hit(int i, int attacking_part, int j, int k)
{
    int at1;
    int at2;
    int vt1;
    int vt2;
    int ret;
    float temp;

    if (G_Objects[j + 1].dead_f)
    {
        return 0;
    }
    if (j == i)
    {
        return 0;
    }
    if (G_Objects[j + 1].current_move == GET_UP_MOVE)
    {
        return 0;
    }

    // These three return 0 when they have nothing to say, otherwise the answer plus 1
    ret = CheckParticleToCharacterCollisions(i, attacking_part, j, k);
    if (ret)
    {
        return ret - 1;
    }

    ret = NewChar_Is_Hit_Effect(&G_Objects[i + 1], &G_Objects[j + 1], attacking_part, k);
    if (ret)
    {
        return ret - 1;
    }

    ret = Character_Is_Hit_Weapon(i, attacking_part, j, k);
    if (ret)
    {
        return ret - 1;
    }

    if (G_Objects[i + 1].yr > 2047.0f)
    {
        G_Objects[i + 1].yr -= 4096.0f;
    }
    if (G_Objects[i + 1].yr < -2047.0f)
    {
        G_Objects[i + 1].yr += 4096.0f;
    }

    // Nobody hits what is behind them, unless the animation is a throw or allows it
    if (!anim_p_info[G_Objects[i + 1].animation_info.current_animation]->throw_rec_anim)
    {
        float ang;

        ang = angle_diff(G_Objects[i + 1].yr, GetOpponentDirection(i + 1, j + 1));
        if (ang - 0.0f < -0.5f)
        {
            ang = -ang;
        }

        if (ang - 512.0f > 0.5f && !G_Objects[i + 1].back_hit_f)
        {
            return 0;
        }
    }

    switch (attacking_part)
    {
    case 6:
        at1 = Spheres[i][6].x;
        at2 = Spheres[i][4].x;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        vt1 = Spheres[j][0].x;
        vt2 = Spheres[j][k].x;
        if (vt1 > vt2)
        {
            vt1 ^= vt2;
            vt2 ^= vt1;
            vt1 ^= vt2;
        }

        if (vt2 < at1 - g_collision_range || vt1 > at2 + g_collision_range)
        {
            return 0;
        }

        at1 = Spheres[i][6].z;
        at2 = Spheres[i][4].z;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        vt1 = Spheres[j][0].z;
        vt2 = Spheres[j][k].z;
        if (vt1 > vt2)
        {
            vt1 ^= vt2;
            vt2 ^= vt1;
            vt1 ^= vt2;
        }

        if (vt2 < at1 - g_collision_z_range || vt1 > at2 + g_collision_z_range)
        {
            return 0;
        }

        at1 = Spheres[i][6].y;
        at2 = Spheres[i][5].y;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        if ((int) Spheres[j][k].y < at1 - g_collision_y_range || (int) Spheres[j][k].y > at2 + g_collision_y_range)
        {
            return 0;
        }

        attack_part.x = Spheres[i][attacking_part].x;
        attack_part.y = Spheres[i][attacking_part].y;
        attack_part.z = Spheres[i][attacking_part].z;
        g_hit_part = k;
        return 1;

    case 3:
        at1 = Spheres[i][3].x;
        at2 = Spheres[i][1].x;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        vt1 = Spheres[j][0].x;
        vt2 = Spheres[j][k].x;
        if (vt1 > vt2)
        {
            vt1 ^= vt2;
            vt2 ^= vt1;
            vt1 ^= vt2;
        }

        if (vt2 < at1 - g_collision_range || vt1 > at2 + g_collision_range)
        {
            return 0;
        }

        at1 = Spheres[i][3].z;
        at2 = Spheres[i][1].z;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        vt1 = Spheres[j][0].z;
        vt2 = Spheres[j][k].z;
        if (vt1 > vt2)
        {
            vt1 ^= vt2;
            vt2 ^= vt1;
            vt1 ^= vt2;
        }

        if (vt2 < at1 - g_collision_z_range || vt1 > at2 + g_collision_z_range)
        {
            return 0;
        }

        at1 = Spheres[i][3].y;
        at2 = Spheres[i][2].y;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        if ((int) Spheres[j][k].y < at1 - g_collision_y_range || (int) Spheres[j][k].y > at2 + g_collision_y_range)
        {
            return 0;
        }

        attack_part.x = Spheres[i][attacking_part].x;
        attack_part.y = Spheres[i][attacking_part].y;
        attack_part.z = Spheres[i][attacking_part].z;
        g_hit_part = k;
        return 1;

    case 10:
        at1 = Spheres[i][10].x;
        at2 = Spheres[i][9].x;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        vt1 = Spheres[j][0].x;
        vt2 = Spheres[j][k].x;
        if (vt1 > vt2)
        {
            vt1 ^= vt2;
            vt2 ^= vt1;
            vt1 ^= vt2;
        }

        if (vt2 < at1 - g_collision_range || vt1 > at2 + g_collision_range)
        {
            return 0;
        }

        at1 = Spheres[i][10].z;
        at2 = Spheres[i][9].z;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        vt1 = Spheres[j][0].z;
        vt2 = Spheres[j][k].z;
        if (vt1 > vt2)
        {
            vt1 ^= vt2;
            vt2 ^= vt1;
            vt1 ^= vt2;
        }

        if (vt2 < at1 - g_collision_z_range || vt1 > at2 + g_collision_z_range)
        {
            return 0;
        }

        at1 = Spheres[i][10].y;
        at2 = Spheres[i][9].y;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        if ((int) Spheres[j][k].y < at1 - g_collision_y_range || (int) Spheres[j][k].y > at2 + g_collision_y_range)
        {
            return 0;
        }

        attack_part.x = Spheres[i][attacking_part].x;
        attack_part.y = Spheres[i][attacking_part].y;
        attack_part.z = Spheres[i][attacking_part].z;
        g_hit_part = k;
        return 1;

    case 13:
        at1 = Spheres[i][13].x;
        at2 = Spheres[i][12].x;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        vt1 = Spheres[j][0].x;
        vt2 = Spheres[j][k].x;
        if (vt1 > vt2)
        {
            vt1 ^= vt2;
            vt2 ^= vt1;
            vt1 ^= vt2;
        }

        if (vt2 < at1 - g_collision_range || vt1 > at2 + g_collision_range)
        {
            return 0;
        }

        at1 = Spheres[i][13].z;
        at2 = Spheres[i][12].z;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        vt1 = Spheres[j][0].z;
        vt2 = Spheres[j][k].z;
        if (vt1 > vt2)
        {
            vt1 ^= vt2;
            vt2 ^= vt1;
            vt1 ^= vt2;
        }

        if (vt2 < at1 - g_collision_z_range || vt1 > at2 + g_collision_z_range)
        {
            return 0;
        }

        at1 = Spheres[i][13].y;
        at2 = Spheres[i][12].y;
        if (at1 > at2)
        {
            at1 ^= at2;
            at2 ^= at1;
            at1 ^= at2;
        }

        if ((int) Spheres[j][k].y < at1 - g_collision_y_range || (int) Spheres[j][k].y > at2 + g_collision_y_range)
        {
            return 0;
        }

        attack_part.x = Spheres[i][attacking_part].x;
        attack_part.y = Spheres[i][attacking_part].y;
        attack_part.z = Spheres[i][attacking_part].z;
        g_hit_part = k;
        return 1;

    default:
        if (Distance_2D(Spheres[i][attacking_part].x, Spheres[i][attacking_part].z, Spheres[j][k].x, Spheres[j][k].z) < g_collision_dist_range)
        {
            temp = Spheres[i][attacking_part].y - Spheres[j][k].y;
            if (temp - 0.0f < -0.5f)
            {
                temp = -temp;
            }

            if (temp - g_collision_y_range < -0.5f)
            {
                attack_part.x = Spheres[i][attacking_part].x;
                attack_part.y = Spheres[i][attacking_part].y;
                attack_part.z = Spheres[i][attacking_part].z;
                g_hit_part = k;
                return 1;
            }
        }
        break;
    }

    return 0;
}

/*
================
check_throw_hit

A throw takes hold of its victim only at one frame of the attacker's animation (throw_frame), and only when somebody stands within reach then. Is
called in every frame. An animation with a throw_anim begins the throw with that one, any other is the throw itself
================
*/
void check_throw_hit(int attacker)
{
    G_Object_Type *G_attack;
    int nearest_player;
    float nearest_dist;
    int throw_frame;
    int anim;
    int throw_anim;

    G_attack = &G_Objects[attacker + 1];
    anim = G_attack->animation_info.current_animation;
    throw_frame = anim_p_info[anim]->throw_frame;
    throw_anim = anim_p_info[anim]->throw_anim;

    if (throw_anim)
    {
        if (anim_p_info[anim]->throw_type != 1)
        {
            return;
        }
        if (G_attack->animation_info.frame != throw_frame || G_attack->animation_info.tween_f)
        {
            return;
        }

        Find_Nearest_Player_Ahead(attacker, &nearest_player, &nearest_dist);

        // From behind it is another throw
        if (fabsf(angle_diff(G_attack->yr, G_Objects[nearest_player + 1].yr)) < 1024.0f)
        {
            if (!anim_p_info[throw_anim]->back_throw_anim)
            {
                return;
            }
            throw_anim = anim_p_info[throw_anim]->back_throw_anim;
        }

        if (Kill_Time_f && Killer == nearest_player)
        {
            return;
        }

        if (nearest_player != -1 && nearest_dist > anim_p_info[G_attack->animation_info.current_animation]->throw_dist
                && nearest_dist < anim_p_info[G_attack->animation_info.current_animation]->throw_dist2
                + g_Throw_Range_Offset[G_Objects[nearest_player + 1].character_type][G_Objects[nearest_player + 1].iFace_Relative_f]
                && !G_Objects[nearest_player + 1].uninteruptable_f && !G_attack->unthrowable_f && !G_Objects[nearest_player + 1].unthrowable_f
                && G_Objects[nearest_player + 1].thrower == -1 && G_Objects[nearest_player + 1].throwee == -1
                && G_Objects[nearest_player + 1].y == 0.0f
                && !anim_p_info[G_Objects[nearest_player + 1].animation_info.current_animation]->uninteruptable
                && (G_Objects[nearest_player + 1].current_move == RUN_MOVE || G_Objects[nearest_player + 1].current_move == IDLE_MOVE
                    || G_Objects[nearest_player + 1].current_move == CROUCH_MOVE || G_Objects[nearest_player + 1].current_move == WALK_MOVE
                    || G_Objects[nearest_player + 1].current_move == BLOCK_MOVE || G_Objects[nearest_player + 1].current_move == ATTACK_MOVE
                    || G_Objects[nearest_player + 1].current_move == RECOIL_MOVE))
        {
            if (do_mblock(attacker, nearest_player, 0, anim))
            {
                return;
            }

            G_attack->current_move = THROW_MOVE;
            G_Objects[nearest_player + 1].current_move = RECOIL_MOVE;

            start_throw_hit3_animation(attacker, nearest_player, throw_anim, anim_p_info[anim]->throw_rec_anim, anim_p_info[anim]->throw_to_frame,
                    anim_p_info[anim]->throw_tween_steps);

            G_Objects[nearest_player + 1].down_time = anim_p_info[throw_anim]->down_time;
            G_attack->uncollideable_f = 1;
            G_Objects[nearest_player + 1].uncollideable_f = 1;
        }
    }
    else
    {
        if (anim_p_info[anim]->throw_type != 1 || G_attack->animation_info.frame != throw_frame)
        {
            return;
        }

        Find_Nearest_Player_Ahead(attacker, &nearest_player, &nearest_dist);

        if (fabsf(angle_diff(G_attack->yr, G_Objects[nearest_player + 1].yr)) < 1024.0f)
        {
            if (anim_p_info[anim]->back_throw_anim)
            {
                anim = anim_p_info[anim]->back_throw_anim;
            }
        }

        if (Kill_Time_f && Killer == nearest_player)
        {
            return;
        }

        if (nearest_player != -1 && nearest_dist > anim_p_info[G_attack->animation_info.current_animation]->throw_dist
                && nearest_dist < anim_p_info[G_attack->animation_info.current_animation]->throw_dist2
                + g_Throw_Range_Offset[G_Objects[nearest_player + 1].character_type][G_Objects[nearest_player + 1].iFace_Relative_f]
                && !G_Objects[nearest_player + 1].uninteruptable_f && !G_attack->unthrowable_f && !G_Objects[nearest_player + 1].unthrowable_f
                && G_Objects[nearest_player + 1].thrower == -1 && G_Objects[nearest_player + 1].throwee == -1
                && G_Objects[nearest_player + 1].y == 0.0f
                && (G_Objects[nearest_player + 1].current_move == RUN_MOVE || G_Objects[nearest_player + 1].current_move == IDLE_MOVE
                    || G_Objects[nearest_player + 1].current_move == WALK_MOVE || G_Objects[nearest_player + 1].current_move == BLOCK_MOVE
                    || G_Objects[nearest_player + 1].current_move == ATTACK_MOVE))
        {
            // The throw counts as a hit of the combo. None of these three moves comes here, so a new combo always begins
            if (G_Objects[nearest_player + 1].current_move == FALL_MOVE || G_Objects[nearest_player + 1].current_move == RECOIL_MOVE
                    || G_Objects[nearest_player + 1].current_move == LIE_MOVE)
            {
                if (G_Objects[nearest_player + 1].sStop_Infinite_f || G_Objects[nearest_player + 1].current_move != RECOIL_MOVE)
                {
                    G_attack->last_hit_animation = anim;
                    if (anim_p_info[anim]->pad)
                    {
                        G_attack->multi_hits++;
                    }
                    else
                    {
                        G_attack->combo_hits++;
                    }
                    G_attack->combo_hits_timer = 100;
                    G_attack->combo_last_hit_timer = 100;
                }
            }
            else
            {
                G_attack->last_hit_animation = anim;
                if (anim_p_info[anim]->pad)
                {
                    G_attack->multi_hits = 1;
                }
                else
                {
                    G_attack->combo_hits = 1;
                }
                G_attack->combo_hits_timer = 100;
                G_attack->combo_last_hit_timer = 100;
                hit_total[attacker] = 0;
            }

            G_attack->current_move = THROW_MOVE;
            G_Objects[nearest_player + 1].current_move = RECOIL_MOVE;

            start_throw_hit_animation(attacker, nearest_player, anim, anim_p_info[anim]->throw_rec_anim, throw_frame);
            G_attack->uncollideable_f = 1;
            G_Objects[nearest_player + 1].uncollideable_f = 1;
        }
        else
        {
            // It took hold of nothing
            G_attack->animation_info.frame++;
            start_tween_move(attacker, 0, 0, anim_p_info[anim]->throw_tween_steps);
            set_foot_lock(G_attack, 3);
        }
    }
}

/*
================
post_hit

What is the same after every hit, blocked or not: the delays of both fighters, the attacker's counts of hits, and what the attack passes on to the
opponent
================
*/
void post_hit(int attacker, int opp)
{
    G_Object_Type *attacker_p;
    G_Object_Type *opp_p;
    long freeze;
    int freeze_tween;
    int freeze_hold;
    int freeze_slide;
    int freeze_fall;
    int react_type;
    int dir;

    attacker_p = &G_Objects[attacker + 1];
    opp_p = &G_Objects[opp + 1];

    check_reaction_delay(attacker, opp);

    opp_p->yr += attacker_p->reaction_rotate;

    attacker_p->hits_this_frame++;
    attacker_p->hits_this_anim++;

    if (opp_p->current_move == BLOCK_MOVE)
    {
        attacker_p->blocks_this_anim++;
        attacker_p->blocks_this_frame++;
    }

    attacker_p->last_hit_frame = attacker_p->animation_info.frame;
    opp_p->break_out_frame = attacker_p->break_out_frame;

    opp_p->std_reaction_continuation = attacker_p->std_reaction_opp_continuation;
    attacker_p->std_reaction_opp_continuation = 0;

    if (opp_p->hit_wall_f)
    {
        check_wall_animation(opp_p, 0, 0);
    }

    if (anim_p_info[opp_p->animation_info.current_animation]->inherit_flip_from_attack)
    {
        opp_p->flipped_f = attacker_p->flipped_f;
    }

    // The attacker's own delays, packed as in check_reaction_delay
    dir = get_reaction_direction(attacker, opp);

    react_type = get_reaction_type(opp);

    if (attacker_p->hit_transition_state >= 0 && attacker_p->gen_hitter_freeze[attacker_p->hit_transition_state][react_type])
    {
        freeze = attacker_p->gen_hitter_freeze[attacker_p->hit_transition_state][react_type];
    }
    else
    {
        freeze = attacker_p->gen_hitter_freeze[dir][react_type];
    }

    if (!freeze)
    {
        freeze = default_reaction.gen_hitter_freeze[dir][react_type];
    }

    freeze_tween = freeze & 0x3F;
    freeze_hold = (freeze >> 6) & 0x3F;
    freeze_slide = (freeze >> 12) & 0x3F;
    freeze_fall = (freeze >> 18) & 0x3F;

    if (freeze_tween || freeze_hold || freeze_slide || freeze_fall)
    {
        if (freeze_tween)
        {
            attacker_p->animation_info.tween_from_current = 0;
            start_tween_no_resets_animation(attacker_p->object_number - 1, attacker_p->animation_info.current_animation,
                    attacker_p->animation_info.frame + 1, freeze_tween);
        }

        attacker_p->slide_delay = freeze_slide;
        attacker_p->fall_delay = freeze_fall;
        attacker_p->hold_frame_cnt = freeze_hold;
    }

    attacker_p->post_attack_f = 1;

    if (anim_p_info[attacker_p->animation_info.current_animation]->remultihit_delay)
    {
        attacker_p->remulti_delay = abs(anim_p_info[attacker_p->animation_info.current_animation]->remultihit_delay);
    }

    if (attacker_p->camera_control & 1)
    {
        attacker_p->camera_control |= 2;
    }

    Scan_Triggers_To_Frame(attacker_p, attacker_p->animation_info.current_animation, -1, attacker_p->animation_info.frame);
}

/*
================
CheckFlipFlags

Whether the animation that runs is drawn as its mirror image
================
*/
int CheckFlipFlags(G_Object_Type *object_p)
{
    int flip;                                   // our name

    if (in_frontend_f)
    {
        return 0;
    }

    flip = anim_p_info[object_p->animation_info.current_animation]->flip != 0;
    flip ^= object_p->node_flip_f & 1;

    return flip;
}

/*
================
ProcessArmor

Some attacks can't be stopped by weak hits: from armor_start_frame to armor_end_frame of the animation a hit only takes its power from armor_strength.
Returns 1 while there is armor left; the fighter then goes on with the attack and the kill meter is updated
================
*/
int ProcessArmor(G_Object_Type *attacker_p, G_Object_Type *opp_p)
{
    int damage;

    if (opp_p->armor_strength && opp_p->animation_info.frame >= opp_p->armor_start_frame && opp_p->animation_info.frame <= opp_p->armor_end_frame)
    {
        int frame;                              // our name

        damage = anim_p_info[attacker_p->animation_info.current_animation]->power;

        opp_p->armor_strength -= damage;

        if (opp_p->armor_strength < 0)
        {
            opp_p->armor_strength = 0;
            return 0;
        }

        frame = opp_p->animation_info.frame + 1;
        if (frame >= Get_Number_Of_Frames(opp_p->animation_info.current_animation))
        {
            frame = 0;
        }

        start_tween_no_resets_animation(opp_p->object_number - 1, opp_p->animation_info.current_animation,
                frame, opp_p->armor_delay);
        update_kill_meter(attacker_p->object_number - 1, damage,
                opp_p->object_number - 1, 0, anim_p_info[opp_p->animation_info.current_animation]->pad);
        return 1;
    }

    return 0;
}

/*
================
func_00144120

What follows a hit that the opponent's armor has stopped: effects, the sounds of a block and the attacker's own delays. The attack has hit and doesn't
hit again, but the opponent goes on. part: the limb that struck
================
*/
void func_00144120(int attacker, int opp, int part)
{
    G_Object_Type *attacker_p;                  // our name
    G_Object_Type *opp_p;                       // our name
    int t;                                      // our name
    int y;                                      // our name
    int hit_fx_f;                               // our name
    long freeze;                                // our name
    int freeze_tween;                           // our name
    int freeze_hold;                            // our name
    int freeze_slide;                           // our name
    int freeze_fall;                            // our name
    int react_type;                             // our name
    int dir;                                    // our name

    attacker_p = &G_Objects[attacker + 1];
    opp_p = &G_Objects[opp + 1];

    // Where the particles of the hit appear
    y = attack_part.y;
    tgtGet_Sub_Object_Position(opp_p, &tsobject, body_part[opp][part], 0, 0, 0);

    t = attacker_p->hit_sprite_object;
    if (t != -1)
    {
        if (opp_p->flipped_f)
        {
            t = right_left_flip[t];
        }

        tgtGet_Sub_Object_Position(opp_p, &tsobject, body_part[opp][t], 0, 0, 0);
        y = tsobject.y;
    }

    hit_fx_f = FX_HitOccurred(attacker, y);
    hit_fx_f |= g_BeamFX[attacker_p->object_number - 1].Beam_HitOccurred(attacker_p);

    if (!no_hit_sprite && !hit_fx_f)
    {
        tgtGet_Sub_Object_Position(attacker_p, &tsobject, body_part[attacker][part], 0, 0, 0);
        func_001C1088(tsobject.x, attack_part.y, tsobject.z);
    }

    DoBlockSounds(attacker, opp);

    attacker_p->has_hit |= 1 << opp;

    // The attacker's own delays, packed as in check_reaction_delay
    dir = get_reaction_direction(attacker, opp);

    react_type = get_reaction_type(opp);

    if (attacker_p->hit_transition_state >= 0 && attacker_p->gen_hitter_freeze[attacker_p->hit_transition_state][react_type])
    {
        freeze = attacker_p->gen_hitter_freeze[attacker_p->hit_transition_state][react_type];
    }
    else
    {
        freeze = attacker_p->gen_hitter_freeze[dir][react_type];
    }

    if (!freeze)
    {
        freeze = default_reaction.gen_hitter_freeze[dir][react_type];
    }

    freeze_tween = freeze & 0x3F;
    freeze_hold = (freeze >> 6) & 0x3F;
    freeze_slide = (freeze >> 12) & 0x3F;
    freeze_fall = (freeze >> 18) & 0x3F;

    if (freeze_tween || freeze_hold || freeze_slide || freeze_fall)
    {
        if (freeze_tween)
        {
            attacker_p->animation_info.tween_from_current = 0;
            start_tween_no_resets_animation(attacker_p->object_number - 1, attacker_p->animation_info.current_animation,
                    attacker_p->animation_info.frame + 1, freeze_tween);
        }

        attacker_p->slide_delay = freeze_slide;
        attacker_p->fall_delay = freeze_fall;
        attacker_p->hold_frame_cnt = freeze_hold;
    }

    attacker_p->last_hit_animation = attacker_p->last_attack_anim;
    attacker_p->combo_hits_timer = 100;
    attacker_p->combo_last_hit_timer = 100;
}

/*
================
Do_Hits

Looks in every frame whether an attack of this fighter hits the other one, and starts everything that follows: when_hit, and the reaction for hips,
head or legs when the triggers of the attack have none. An attack hits only once (has_hit), unless its remulti_delay lets it hit again
================
*/
void Do_Hits(int attacker)
{
    int part;
    int i;
    int pelvis_hit;
    int head_hit;
    int opp;                                    // our name
    G_Object_Type *attacker_p;
    G_Object_Type *opp_p;

    attacker_p = &G_Objects[attacker + 1];

    Update_Projectil_Shield_Counter(attacker);

    if (Kill_Time_f && do_kill_f)
    {
        return;
    }
    if (attacker_p->character_type == -1)
    {
        return;
    }

    attacker_p->hits_this_frame = 0;
    attacker_p->blocks_this_frame = 0;

    check_throw_hit(attacker);

    // There is only one opponent, so this runs once
    for (i = 0; i < 1; i++)
    {
        opp = attacker ^ 1;
        opp_p = &G_Objects[opp + 1];

        if (attacker_p->current_move == THROW_MOVE || anim_p_info[attacker_p->animation_info.current_animation]->throw_rec_anim)
        {
            opp_p->sDef_Landing_f = 0;
            opp_p->sDef_Get_Up_f = 0;
        }
        else if (opp_p->current_move == FALL_MOVE)
        {
            opp_p->sDef_Landing_f = 0;
        }

        if (G_Objects[opp + 1].dead_f)
        {
            continue;
        }
        if (G_Transition_f || attacker_p->transition_time || opp_p->transition_time)
        {
            continue;
        }
        if (CheckUninterruptable(attacker_p, opp_p) && !attacker_p->doing_counter_f && !attacker_p->killer_f
                && Update_Nightcrawler_Level_4_Super(0, 0, 0, 0))
        {
            continue;
        }
        if (Update_Nightcrawler_Level_4_Super(6, 0, 0, 0))
        {
            continue;
        }
        if (G_Objects[opp + 1].current_move == GET_UP_MOVE)
        {
            continue;
        }
        if ((attacker_p->has_hit >> opp) & 1)
        {
            continue;
        }


        for (part = 0; part < 23; part++)
        {
            if ((attacker_p->has_hit >> opp) & 1)
            {
                break;
            }

            // How near is near enough
            if (attacker_p->hit_y_range)
            {
                g_collision_y_range = attacker_p->hit_y_range;
            }
            else
            {
                g_collision_y_range = 300.0f;
            }

            if (attacker_p->hit_range)
            {
                g_collision_range = attacker_p->hit_range;
            }
            else if (G_Objects[opp + 1].current_move == RECOIL_MOVE)
            {
                g_collision_range = hit_range_recoil[attacker_p->character_type];
            }
            else
            {
                g_collision_range = hit_range[attacker_p->character_type];
            }

            g_collision_z_range = g_collision_range;
            g_collision_dist_range = sqrtf(g_collision_range * g_collision_range + g_collision_z_range * g_collision_z_range);

            if ((attacker_p->body_part_attacking >> part) & 1)
            {
                float fTemp_Col;
                float fTemp_Col_z;
                float fTemp_Dist;               // our name

                attacker_p->last_attack_anim = attacker_p->animation_info.current_animation;
                attacker_p->last_attack_type = 0;

                // Hips and head may be a little farther away, by the opponent and the side that is shown
                fTemp_Col = g_collision_range;
                fTemp_Col_z = g_collision_z_range;
                fTemp_Dist = g_collision_dist_range;

                g_collision_range += g_Collision_Range_Offset[G_Objects[opp + 1].character_type][G_Objects[opp + 1].iFace_Relative_f] * 2 / 3;
                g_collision_z_range = g_collision_range;
                g_collision_dist_range = sqrtf(g_collision_range * g_collision_range + g_collision_z_range * g_collision_z_range);

                pelvis_hit = Is_Hit(attacker, part, opp, 0);
                head_hit = Is_Hit(attacker, part, opp, 14);

                g_collision_range = fTemp_Col;
                g_collision_z_range = fTemp_Col_z;
                g_collision_dist_range = fTemp_Dist;

                if (pelvis_hit && (!head_hit || attack_part.y > attacker_p->floor_height - 600.0f))
                {
                    int done;

                    if (ProcessArmor(attacker_p, opp_p))
                    {
                        func_00144120(attacker, opp, part);
                        continue;
                    }

                    done = when_hit(attacker, part, opp, 0);

                    if (opp_p->current_move == BLOCK_MOVE)
                    {
                        Update_Bishop_Charge(opp_p, BIS_BLOCK, part);
                    }
                    else
                    {
                        Update_Bishop_Charge(opp_p, BIS_HIT, part);
                    }

                    if (done)
                    {
                        post_hit(attacker, opp);
                        continue;
                    }

                    do_hit_reaction(attacker, opp, 4);
                    DoHitAllSound(attacker, opp, part, 4);
                    post_hit(attacker, opp);
                }
                else if (head_hit)
                {
                    int done;

                    if (ProcessArmor(attacker_p, opp_p))
                    {
                        func_00144120(attacker, opp, part);
                        continue;
                    }

                    done = when_hit(attacker, part, opp, 14);

                    if (opp_p->current_move == BLOCK_MOVE)
                    {
                        Update_Bishop_Charge(opp_p, BIS_BLOCK, part);
                    }
                    else
                    {
                        Update_Bishop_Charge(opp_p, BIS_HIT, part);
                    }

                    if (done)
                    {
                        post_hit(attacker, opp);
                        continue;
                    }

                    do_hit_reaction(attacker, opp, 3);

                    if (G_Objects[opp + 1].has_been_hit_times < 3)
                    {
                        G_Objects[opp + 1].has_been_hit_times++;
                    }
                    G_Objects[opp + 1].has_been_hit_cnt = 20;

                    DoHitAllSound(attacker, opp, part, 3);
                    post_hit(attacker, opp);
                }
                else if ((G_Objects[opp + 1].y != 0.0f
                            && ((Is_Hit(attacker, part, opp, 5) && !(G_Objects[opp + 1].body_part_attacking & 0x40))
                                || (Is_Hit(attacker, part, opp, 2) && !(G_Objects[opp + 1].body_part_attacking & 8))))
                        || (G_Objects[opp + 1].y == 0.0f
                            && ((Is_Hit(attacker, part, opp, 6) && !(G_Objects[opp + 1].body_part_attacking & 0x40))
                                || (Is_Hit(attacker, part, opp, 3) && !(G_Objects[opp + 1].body_part_attacking & 8)))))
                {
                    // A leg, when the opponent isn't kicking with it: the knee of somebody in the air, else the foot
                    int done;

                    if (ProcessArmor(attacker_p, opp_p))
                    {
                        func_00144120(attacker, opp, part);
                        continue;
                    }

                    done = when_hit(attacker, part, opp, g_hit_part);

                    if (opp_p->current_move == BLOCK_MOVE)
                    {
                        Update_Bishop_Charge(opp_p, BIS_BLOCK, part);
                    }
                    else
                    {
                        Update_Bishop_Charge(opp_p, BIS_HIT, part);
                    }

                    if (done)
                    {
                        post_hit(attacker, opp);
                        continue;
                    }

                    DoHitAllSound(attacker, opp, part, 5);
                    do_hit_reaction(attacker, opp, 5);
                    post_hit(attacker, opp);
                }
            }
        }
    }

    if (attacker_p->remulti_delay)
    {
        attacker_p->remulti_delay--;
        if (!attacker_p->remulti_delay)
        {
            attacker_p->has_hit = 0;
        }
    }
}

/*
================
set_to_hip_position

Puts a fighter where the hips are in the current frame, so that the next animation, which begins with the hips above the fighter's place, goes on from
there. In a line attack the movement to the side is taken out. Is done in front of a change of the animation
================
*/
void set_to_hip_position(int i)
{
    GS_Object_Type tsub_object;
    G_Object_Type *object_p;
    float x;
    float z;
    int tx;
    int ty;
    int tz;
    int anim;
    int frame;

    if (G_Flags2.show_animations && !show_anim_movehips_f)
    {
        return;
    }

    object_p = &G_Objects[i + 1];
    object_p->tween_lock_part = -1;

    tgtGet_Sub_Object_Position(object_p, &tsub_object, body_part[i][0], 0, 0, 0);

    // The first frame of the stance that comes next, whose hips aren't at its place either
    if (!in_frontend_f && (object_p->state & STATE_ALTERNATE))
    {
        anim = object_p->alternate_stance;
        frame = object_p->alternate_idle_start_frame;
    }
    else if (!in_frontend_f && (anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_CROUCHING))
    {
        anim = moves_to_anims[object_p->character_type][CROUCH_MOVE];
        frame = 0;
    }
    else
    {
        anim = moves_to_anims[object_p->character_type][IDLE_MOVE];
        frame = 0;
    }

    tgtGet_Frame_Offsets((tgt_Object_Type *) object_p, anim, frame, &tz, &ty, &tx);

    tx = -tx;
    if (CheckFlipFlags(object_p))
    {
        tz = -tz;
    }

    if (object_p->hard_line_f)
    {
        float line_ang;
        pxVec4f dist_vec;
        pxVec4f rot_vec;

        x = -((float) (tz * rcos(object_p->hard_object_angle) - tx * rsin(object_p->hard_object_angle)) / 4096.0f);
        z = (float) (tx * rcos(object_p->hard_object_angle) + tz * rsin(object_p->hard_object_angle)) / 4096.0f;

        tsub_object.x += x;
        tsub_object.z += z;

        pxMath_SetFVector(dist_vec, tsub_object.x - object_p->x, 0.0f, tsub_object.z - object_p->z, 0.0f);

        line_ang = object_p->hard_object_angle * 6.2831855f / 4096.0f;

        Rotate2DCoords(-line_ang, dist_vec, rot_vec);
        rot_vec[0] = 0.0f;
        Rotate2DCoords(line_ang, rot_vec, dist_vec);

        tsub_object.x = object_p->x + dist_vec[0];
        tsub_object.z = object_p->z + dist_vec[2];
    }
    else
    {
        x = -((float) (tz * rcos(object_p->yr) - tx * rsin(object_p->yr)) / 4096.0f);
        z = (float) (tx * rcos(object_p->yr) + tz * rsin(object_p->yr)) / 4096.0f;

        tsub_object.x += x;
        tsub_object.z += z;
    }

    if (object_p->animation_info.newanim_f)
    {
        tgtlib_set_to_hip((tgt_Object_Type *) object_p, -x, -z);
    }
    else
    {
        object_p->x = tsub_object.x;
        object_p->z = tsub_object.z;
    }
}

/*
================
InitialiseGameData

The camera's place at the start. Killer = -1: nobody has won by a final move
================
*/
void InitialiseGameData()
{
    Killer = -1;

    G_Camera.x = 100.0f;
    G_Camera.y = -6000.0f;
    G_Camera.z = -17000.0f;
    G_Camera.xr = -146.0f;
    G_Camera.yr = 0.0f;
    G_Camera.zr = 0.0f;
    G_Camera.xs = 4096.0f;
    G_Camera.ys = 4096.0f;
    G_Camera.zs = 4096.0f;

    if (display_character_animations_f)
    {
        G_Objects[1].x = 0.0f;
        G_Objects[1].y = 0.0f;
        G_Objects[1].z = 0.0f;
        G_Objects[2].x = 0.0f;
        G_Objects[2].y = 0.0f;
        G_Objects[2].z = 0.0f;
    }
}

/*
================
start_anim3

Resets everything in a fighter's record that belongs to one animation: above all what its triggers have set, the reactions to its hits included. Every
start of an animation calls it, when the new one is in the record already
================
*/
void start_anim3(G_Object_Type *object_p, int anim)
{
    int i;

    if (object_p->current_move == IDLE_MOVE || object_p->current_move == TAUNT_MOVE || intro_f || gRoundEnd.sequence != -1)
    {
        if (object_p->current_move == IDLE_MOVE)
        {
            tgtSetLowerBonset((tgt_Object_Type *) object_p, 2);
        }
        else
        {
            tgtSetLowerBonset((tgt_Object_Type *) object_p, 0);
        }
    }
    else
    {
        tgtSetLowerBonset((tgt_Object_Type *) object_p, 1);
    }

    Check_Large_Rotation(object_p, anim, 1);

    object_p->unblockable_f = 0;

    // Whoever is thrown can't roll away
    if (G_Objects[object_p->last_nearest_player + 1].current_move == THROW_MOVE)
    {
        object_p->no_tech_roll_f = 1;
    }
    if (anim_p_info[G_Objects[object_p->last_nearest_player + 1].animation_info.current_animation]
            && anim_p_info[G_Objects[object_p->last_nearest_player + 1].animation_info.current_animation]->throw_rec_anim)
    {
        object_p->no_tech_roll_f = 1;
    }

    if (!Get_Canned_Camera(G_Objects[object_p->last_nearest_player + 1].animation_info.current_animation, 1))
    {
        x_base = 1e10f;
        CCC_p = NULL;
    }

    if (!object_p->animation_info.tween_f)
    {
        G_Objects[object_p->object_number ^ 3].sCombo_Valid_f = 0;
    }

    object_p->sFirst_Hit_Of_Attack_f = 0;

    object_p->iAnimation_Combo_Counter++;
    object_p->iIdle_Loop_Count = 0;

    if (!(object_p->state & STATE_IN_AIR))
    {
        g_Bamf[object_p->object_number - 1].cAir_Bamf_f = 0;
    }

    object_p->hits_air_only_f = 0;

    if (!object_p->animation_info.tween_f)
    {
        object_p->fDash_Friction = character_speed_list[object_p->character_type]->fDash_Friction;
    }

    AI[object_p->object_number - 1].iHas_Hit_f = 0;
    object_p->iPelvis_Height_Offset = 0;
    object_p->uiCharacter_Height_Offset = 0;

    object_p->fDash_Friction_Adj = character_speed_list[object_p->character_type]->fDash_Friction_Adj;

    if (object_p->current_move != EVADE_MOVE)
    {
        object_p->dash_direction = 0;
    }

    object_p->sSuper_Lock_Value = 0;
    object_p->cIdle_Step_Direction = 0;
    object_p->buffer_allowed = 0;
    object_p->iGround_React_f = 0;
    object_p->sUse_Opp_Effect_Data = object_p->character_type;
    object_p->iCamera_Offset = 0;

    object_p->sRotate_On_Frame = 0;
    object_p->bTech_Roll_f = false;
    object_p->bRising_Attack_f = false;
    object_p->bNo_Opp_Wall_React_f = false;
    object_p->reaction_stage = 0;
    object_p->iNo_Reaction_Counter_f = 0;
    g_Bamf[object_p->object_number - 1].sDelay = 0;
    object_p->hits_this_anim = 0;
    object_p->button_out_f = 0;

    object_p->natural_counter = 0;

    // The one who dies in a super can't be touched any more. For somebody without energy it stays as it was
    if (super_combo_f && Victim == object_p->object_number - 1)
    {
        object_p->uncollideable_f = 1;
    }
    else
    {
        if (!object_p->dying_f && !object_p->respawning_f && !object_p->no_energy_f)
        {
            object_p->uncollideable_f = 0;
        }
    }

    object_p->combo_last_hit_timer = 0;
    object_p->tail_anim_f = 0;
    object_p->No_Hit_Sprite_f = 0;
    object_p->Hit_Sprite_Height_f = 0;
    object_p->counter_count = 0;
    object_p->hitter_freeze = 0;
    object_p->hittee_freeze = 0;
    object_p->hitter_freeze2 = 0;
    object_p->hittee_freeze2 = 0;
    object_p->block_delay = 0;
    object_p->unthrowable_f = 0;
    object_p->has_hit = 0;
    object_p->has_blocked = 0;
    object_p->trigger_index = 0;
    object_p->ending_throw_f = 0;
    object_p->trail = 0;
    object_p->fly_h = 0;
    object_p->fly_v = 0;
    object_p->fly_g = 0;
    object_p->afly_h = 0;
    object_p->afly_v = 0;
    object_p->afly_g = 0;
    object_p->collision_range = 0;
    object_p->collision_yh_range = 0;
    object_p->collision_yl_range = 0;
    object_p->priority = 0;

    if (G_Flags2.counterhit)
    {
        object_p->counterhitable = 1;
    }
    else
    {
        object_p->counterhitable = 0;
    }

    object_p->throw_anim = 0;
    object_p->reaction_rotate = 0;

    // All the gen_ tables
    memset(object_p->gen_distance, 0, (char *) &object_p->gen_end - (char *) object_p->gen_distance);

    object_p->std_hardhit = 0;
    object_p->std_rayhit = 0;
    object_p->std_reaction_required = 0;
    object_p->std_reaction_tween1 = 0;
    object_p->std_reaction_tween2 = 0;

    object_p->in_air_f = 0;
    object_p->guard_damage = 0;
    object_p->hit_damage = 0;

    object_p->post_attack_f = 0;
    object_p->std_reaction_opp_continuation = 0;
    object_p->inc_supers_on_hit = 0;

    object_p->animation_info.locked = 0;

    object_p->body_part_attacking &= 0x10000;
    object_p->hit_range = 0;
    object_p->hit_y_range = 0;
    object_p->hit_z_range = 0;

    object_p->hit_sound_count = 0;
    object_p->block_sound_count = 0;

    object_p->block_shake = 0;
    object_p->hit_shake = 0;
    object_p->hit_sprite_object = -1;
    object_p->hit_sprite_group = -1;
    object_p->hit_sprite_type = -1;

    object_p->override_count = -1;
    object_p->override_class = -1;
    object_p->interrupt_f = 0;
    object_p->freeze_move_f = 0;

    object_p->trigger_active = 0;
    object_p->trigger_count = 0;
    object_p->trigger_pointer = 0;
    object_p->trigger_ref_frame = 0;

    object_p->linear_hit = 0;
    object_p->linear_hit_flag = 0;
    object_p->linear_tween = 0;
    object_p->linear_tween_value = 0;
    object_p->linear_tween_delay = 0;

    object_p->last_hard_line_f = object_p->hard_line_f;
    object_p->hard_line_f = 0;

    object_p->break_out_f = 0;

    object_p->air_combo_starter_f = 0;

    object_p->hit_transition_count = 0;
    object_p->hit_transition_state = -1;
    object_p->hit_transition_anim = -1;

    object_p->idle_move_start = 0;
    object_p->idle_move_end = 0;

    object_p->dizzy_damage_f = 0;
    object_p->super_damage_f = 0;

    object_p->blocks_this_anim = 0;

    object_p->end_round_frame_hold = 0;

    object_p->transition_f = 0;

    if (object_p->interaction_f < 0)
    {
        object_p->interaction_f = 0;
    }

    object_p->alternate_idle_change = 0;

    object_p->camera_control = 3;

    object_p->break_out_frame = -1;

    for (i = 0; i < 4; i++)
    {
        object_p->idle_info[i].anim = 0;
    }

    object_p->state &= ~0x4000000;

    object_p->back_hit_f = 0;

    object_p->disable_boundary_f = 0;

    object_p->line_of_sight_f = 0;

    // An animation that belongs to a place of the arena
    if (!in_frontend_f && anim_p_info[anim]->world_anim)
    {
        campos_init = -1;
        target_angle = 0.0f;
        world_coords = 1;

        object_p->x = interaction_info.x;
        object_p->z = interaction_info.z;
        object_p->vx = 0.0f;
        object_p->vy = 0.0f;
        object_p->vz = 0.0f;
        object_p->xr = 0.0f;
        object_p->yr = interaction_info.yr;
        object_p->zr = 0.0f;
        object_p->flipped_f = 0;
        object_p->fall_gravity = 0;
    }

    object_p->node_flip_f = 0;

    object_p->lockFocusFrame = 0;
    object_p->focuslocked_f = 0;
    object_p->lfx = 0.0f;
    object_p->lfy = 0.0f;
    object_p->lfz = 0.0f;

    object_p->armor_strength = 0;

    object_p->super_blur_f = 0;

    object_p->doing_throw_reaction_f = 0;
    object_p->use_camera2_on_flip_f = 0;
    object_p->no_damage_scaling_f = 0;
    object_p->opp_ground_react_f = 0;

    if (anim < absolute_anim_ranges_start[object_p->character_type] || anim > absolute_anim_ranges_end[object_p->character_type])
    {
        object_p->animation_info.foreign_anim_f = 1;
    }
    else
    {
        object_p->animation_info.foreign_anim_f = 0;
    }
}

/*
================
start_animation2

What start_animation and its relatives have in common: ends the old animation, with its throw, and begins the new one at its first frame
================
*/
void start_animation2(G_Object_Type *object_p, int anim)
{
    object_p->doing_counter_f = 0;
    object_p->animation_info.tween_to_animation = 0;

    if (!in_frontend_f && anim_p_info[anim]->owner == object_p->character_type)
    {
        object_p->y_offset_adjust = 0.0f;
    }

    object_p->tween_lock_part = -1;

    if (object_p->animation_info.current_animation)
    {
        if ((in_frontend_f || anim_p_info[object_p->animation_info.current_animation]->hip_move) && !object_p->no_move_slide_reset
                && (!(object_p->break_out_f & 4) || ((object_p->break_out_f & 4) && !(object_p->break_out_f & 2)))
                && (!object_p->hard_line_f || !object_p->last_hard_line_f))
        {
            set_to_hip_position(object_p->object_number - 1);
        }

        // An animation that turns the fighter round has turned them when it is half over
        if (CheckFlipFlags(object_p)
                && (!object_p->animation_info.frame
                    || object_p->animation_info.frame > Get_Number_Of_Frames(object_p->animation_info.current_animation) >> 1))
        {
            object_p->flipped_f = 1 - object_p->flipped_f;

            if (object_p->chain_flip_f != object_p->flipped_f)
            {
                object_p->chain_toflip_f = 1;
            }
            else
            {
                object_p->chain_toflip_f = 0;
            }
        }

        if (object_p->current_move == IDLE_MOVE && object_p->chain_toflip_f == 1 && moves_to_anims[object_p->character_type][SWITCH_STANCE_MOVE])
        {
            anim = moves_to_anims[object_p->character_type][SWITCH_STANCE_MOVE];
        }
    }

    ASSERT_M(anim != 0, 8793);

    object_p->animation_info.current_animation = anim;
    object_p->current_animation_state = object_p->state;
    object_p->animation_info.frame = 0;

    // A throw ends for both of them
    if (object_p->throwee != -1)
    {
        clear_buffered_moves(1 << object_p->throwee);
        G_Objects[object_p->throwee + 1].thrower = -1;
    }
    if (object_p->thrower != -1)
    {
        char ending_combo_f;    // our name

        ending_combo_f = G_Objects[object_p->thrower + 1].ending_combo_f;
        clear_buffered_moves(1 << object_p->thrower);
        G_Objects[object_p->thrower + 1].ending_combo_f = ending_combo_f;
        G_Objects[object_p->thrower + 1].throwee = -1;
    }
    object_p->throwee = -1;
    object_p->thrower = -1;

    start_anim3(object_p, anim);

    if (!in_frontend_f)
    {
        object_p->uninteruptable_f = anim_p_info[anim]->uninteruptable;

        if (anim_p_info[anim]->start_flipped)
        {
            object_p->flipped_f = 1 - object_p->flipped_f;
            object_p->chain_flip_f = object_p->flipped_f;
            object_p->chain_toflip_f = 0;
        }
    }
}

/*
================
start_animation

Starts an animation of the player `object` (0 or 1) from its first frame, without steps from the one that runs. In a fight a character may have
another animation in its place, and the triggers of the first frame are carried out
================
*/
void start_animation(int object, int anim)
{
    G_Object_Type *object_p;

    object_p = &G_Objects[object + 1];
    object_p->animation_info.tween_f = 0;
    object_p->animation_info.tween_steps_count = 0;

    if (!in_frontend_f)
    {
        anim = Swap_Character_Animation(object_p->object_number - 1, &anim);
    }

    if (object_p->animation_info.current_animation != anim)
    {
        start_animation2(object_p, anim);
    }

    if (!in_frontend_f)
    {
        Scan_Triggers_To_Frame(object_p, anim, -1, 1);
    }
}

/*
================
start_animation_at_frame

The same, but the animation starts at this frame. The triggers up to there are carried out
================
*/
void start_animation_at_frame(int object, int anim, int frame)
{
    G_Object_Type *object_p;

    object_p = &G_Objects[object + 1];
    object_p->animation_info.tween_f = 0;
    object_p->animation_info.tween_steps_count = 0;

    anim = Swap_Character_Animation(object_p->object_number - 1, &anim);
    start_animation2(object_p, anim);
    object_p->animation_info.frame = frame;

    Scan_Triggers_To_Frame(object_p, anim, -1, frame);
}

/*
================
Distance_2D

An estimate of the distance without a root: the longer side and three eighths of the shorter one
================
*/
float Distance_2D(float x1, float y1, float x2, float y2)
{
    float x;
    float y;
    float r;

    x = x1 - x2;
    if (x < 0.0f)
    {
        x = -x;
    }

    y = y1 - y2;
    if (y < 0.0f)
    {
        y = -y;
    }

    if (y < x)
    {
        r = y * 0.125f;
        r += r + r;

        return r + x;
    }
    else
    {
        r = x * 0.125f;
        r += r + r;

        return r + y;
    }
}

/*
================
NewDistance_2D
================
*/
float NewDistance_2D(float x1, float z1, float x2, float z2)
{
    float x;
    float z;

    x = x1 - x2;
    z = z1 - z2;

    return sqrtf(x * x + z * z);
}

/*
================
start_move

Starts the animation that the character has for a move. In a stance that differs from the usual one, IDLE_MOVE is the animation of that stance
================
*/
void start_move(int player, MOVE_ENUM move)
{
    int anim;
    G_Object_Type *object_p;

    object_p = &G_Objects[player + 1];

    if (object_p->character_type != -1)
    {
        if (move != WALK_MOVE)
        {
            object_p->current_move2 = NULL_MOVE;
        }

        object_p->current_move = move;

        if (move == LAND_MOVE)
        {
            TR_Kill_Trail(g_TR_Trail[object_p->object_number - 1], object_p->object_number - 1);
        }

        if (object_p->current_move == IDLE_MOVE || object_p->current_move == TAUNT_MOVE || intro_f || gRoundEnd.sequence != -1)
        {
            if (object_p->current_move == IDLE_MOVE)
            {
                tgtSetLowerBonset((tgt_Object_Type *) object_p, 2);
            }
            else
            {
                tgtSetLowerBonset((tgt_Object_Type *) object_p, 0);
            }
        }
        else
        {
            tgtSetLowerBonset((tgt_Object_Type *) object_p, 1);
        }

        if ((object_p->break_out_f & 4) && !(object_p->break_out_f & 2))
        {
            anim = object_p->animation_info.current_animation;
            if (anim == 0)
            {
                object_p->animation_info.current_animation = object_p->anim_backup;
            }
            set_to_hip_position(player);
            object_p->animation_info.current_animation = anim;
        }

        if (move == IDLE_MOVE && (object_p->state & STATE_ALTERNATE))
        {
            int temp = object_p->alternate_idle_node;

            start_animation_at_frame(player, object_p->alternate_stance, object_p->alternate_idle_start_frame);
            object_p->alternate_idle_node = temp;
        }
        else
        {
            start_animation(player, moves_to_anims[object_p->character_type][move]);
        }
    }
}

/*
================
start_tween_move

Goes over to the animation of a move, to this frame of it, in so many steps
================
*/
void start_tween_move(int player, int move, int frame, int steps)
{
    G_Object_Type *object_p;

    object_p = &G_Objects[player + 1];

    if (move != WALK_MOVE)
    {
        object_p->current_move2 = NULL_MOVE;
    }

    if (object_p->character_type != -1)
    {
        if (((object_p->break_out_f & 4) && !(object_p->break_out_f & 2))
                || (move == CROUCH_MOVE && object_p->animation_info.tween_f == 1))
        {
            set_to_hip_position(player);
            object_p->animation_info.tween_from_current = 3;
        }

        start_tween_animation(player, moves_to_anims[object_p->character_type][move], frame, steps);
    }

    object_p->animation_info.tween_to_move = move + 1;
}

/*
================
start_tween_move_flip

The same, turned round
================
*/
void start_tween_move_flip(int player, int move, int frame, int steps)
{
    if (move != WALK_MOVE)
    {
        G_Objects[player + 1].current_move2 = NULL_MOVE;
    }

    if (G_Objects[player + 1].character_type != -1)
    {
        start_tween_animation_flip(player, moves_to_anims[G_Objects[player + 1].character_type][move], frame, steps);
    }

    G_Objects[player + 1].animation_info.tween_to_move = move + 1;
}

/*
================
set_no_tween_information

Puts the thrown fighter to the place of the thrower, turned the same way, without a tween, and ties the two together
================
*/
void set_no_tween_information(G_Object_Type *thrower_p, G_Object_Type *throwee_p)
{
    throwee_p->x = thrower_p->x;
    throwee_p->y = thrower_p->y;
    throwee_p->z = thrower_p->z;
    throwee_p->xr = thrower_p->xr;
    throwee_p->yr = thrower_p->yr;
    throwee_p->zr = thrower_p->zr;

    throwee_p->flipped_f = thrower_p->flipped_f;
    throwee_p->chain_toflip_f = 1;
    tgtAnimate_Object((tgt_Object_Type *) throwee_p);

    throwee_p->uncollideable_f = 1;
    thrower_p->uncollideable_f = 1;

    throwee_p->thrower = thrower_p->object_number - 1;
    thrower_p->throwee = throwee_p->object_number - 1;
}

/*
================
start_canned_animation

Starts a throw: the animation of the fighter who throws, i, and that of the one who is thrown, opp. Without throw_no_tween the one who is thrown goes
to a standard pose first, and the animation waits in tween_to_throw_reaction. From then on neither can be hit
================
*/
void start_canned_animation(int i, int opp, int anim_i, int anim_opp)
{
    G_Objects[i + 1].current_move = THROW_MOVE;
    G_Objects[opp + 1].current_move = RECOIL_MOVE;

    if (anim_p_info[anim_i]->throw_no_tween)
    {
        start_animation(i, anim_i);
    }
    else
    {
        start_tween_animation(i, anim_i, 10, 10);
    }

    clear_buffered_moves(1 << opp);

    if (anim_p_info[anim_i]->move_state & 0x100)
    {
        G_Objects[opp + 1].tween_lock_part = -1;
        if (anim_p_info[anim_i]->throw_no_tween)
        {
            start_animation(opp, anim_opp);
            set_no_tween_information(&G_Objects[i + 1], &G_Objects[opp + 1]);
        }
        else
        {
            G_Objects[opp + 1].animation_info.tween_from_current = 6;
            start_tween_animation(opp, SHARED_ZOLD_004_ANIM, 0, 8);
            G_Objects[opp + 1].tween_to_throw_reaction = anim_opp;
        }
    }
    else
    {
        if (anim_p_info[anim_i]->move_state & 0x80)
        {
            G_Objects[opp + 1].tween_lock_part = -1;
            G_Objects[opp + 1].animation_info.tween_from_current = 6;
            G_Objects[opp + 1].tween_to_throw_reaction = anim_opp;
        }
        else
        {
            if (G_Objects[i + 1].flipped_f != G_Objects[opp + 1].flipped_f && !G_Objects[i + 1].attempt_back_throw_f)
            {
                G_Objects[opp + 1].tween_lock_part = -1;
                if (anim_p_info[anim_i]->throw_no_tween)
                {
                    start_animation(opp, anim_opp);
                    set_no_tween_information(&G_Objects[i + 1], &G_Objects[opp + 1]);
                }
                else
                {
                    G_Objects[opp + 1].animation_info.tween_from_current = 6;
                    start_tween_animation_flip(opp, SHARED_ZOLD_005_ANIM, 0, 8);
                    G_Objects[opp + 1].tween_to_throw_reaction = anim_opp;
                }
            }
            else
            {
                G_Objects[opp + 1].tween_lock_part = -1;
                if (anim_p_info[anim_i]->throw_no_tween)
                {
                    start_animation(opp, anim_opp);
                    set_no_tween_information(&G_Objects[i + 1], &G_Objects[opp + 1]);
                }
                else
                {
                    G_Objects[opp + 1].animation_info.tween_from_current = 6;
                    start_tween_animation(opp, SHARED_ZOLD_004_ANIM, 0, 8);
                    G_Objects[opp + 1].tween_to_throw_reaction = anim_opp;
                }
            }
        }
    }

    G_Objects[opp + 1].thrower = i;
    G_Objects[opp + 1].animation_info.tween_to_move = 0;
    G_Objects[i + 1].throwee = opp;
    G_Objects[i + 1].uncollideable_f = 1;
    G_Objects[opp + 1].uncollideable_f = 1;
    G_Objects[i + 1].floating = 0;
    G_Objects[opp + 1].floating = 0;
}

/*
================
start_throw_hit3_animation

A hit in the middle of a throw: i goes over to the new animation in so many steps, opp starts so much earlier that both come to `frame` together
================
*/
static void start_throw_hit3_animation(int i, int opp, int anim_i, int anim_opp, int frame, int steps)
{
    G_Objects[i + 1].current_move = THROW_MOVE;
    G_Objects[opp + 1].current_move = RECOIL_MOVE;

    G_Objects[opp + 1].animation_info.tween_to_move = 0;
    start_animation_at_frame(opp, anim_opp, 1 + frame - steps);
    start_tween_animation(i, anim_i, frame, steps);
    G_Objects[i + 1].animation_info.tween_from_current = 3;

    G_Objects[opp + 1].x = G_Objects[i + 1].x;
    G_Objects[opp + 1].z = G_Objects[i + 1].z;

    G_Objects[opp + 1].flipped_f = G_Objects[i + 1].flipped_f;
    G_Objects[opp + 1].chain_flip_f = G_Objects[i + 1].chain_flip_f;
    G_Objects[opp + 1].y = G_Objects[i + 1].y;
    G_Objects[opp + 1].xr = G_Objects[i + 1].xr;
    G_Objects[opp + 1].yr = G_Objects[i + 1].yr;
    G_Objects[opp + 1].zr = G_Objects[i + 1].zr;
    G_Objects[opp + 1].thrower = i;
    G_Objects[i + 1].throwee = opp;
}

/*
================
start_throw_hit_animation

A hit in the middle of a throw: only opp gets another animation, from this frame on, at the place of i
================
*/
void start_throw_hit_animation(int i, int opp, int anim_i, int anim_opp, int frame)
{
    G_Objects[i + 1].current_move = THROW_MOVE;
    G_Objects[opp + 1].current_move = RECOIL_MOVE;
    G_Objects[opp + 1].flipped_f = G_Objects[i + 1].flipped_f;
    G_Objects[opp + 1].chain_flip_f = G_Objects[i + 1].chain_flip_f;

    start_animation_at_frame(opp, anim_opp, frame);
    G_Objects[opp + 1].flipped_f = G_Objects[i + 1].flipped_f;
    G_Objects[opp + 1].x = G_Objects[i + 1].x;
    G_Objects[opp + 1].y = G_Objects[i + 1].y;
    G_Objects[opp + 1].z = G_Objects[i + 1].z;
    G_Objects[opp + 1].xr = G_Objects[i + 1].xr;
    G_Objects[opp + 1].yr = G_Objects[i + 1].yr;
    G_Objects[opp + 1].zr = G_Objects[i + 1].zr;
    G_Objects[opp + 1].thrower = i;
    G_Objects[opp + 1].animation_info.tween_to_move = 0;
    G_Objects[i + 1].throwee = opp;
}

/*
================
Unlock

Does nothing. guess: `secret` was the number of a comic, a film or a character that has been won
================
*/
void Unlock(int secret)
{
}

/*
================
Check_Unlock

Always 0
================
*/
int Check_Unlock(int secret)
{
    return 0;
}

int survival_order[30] = {
    4, 2, 0, 5, 1, 8, 6, 7, 9, 3,
    4, 2, 0, 5, 1, 8, 6, 7, 9, 3,
    4, 2, 0, 5, 1, 8, 6, 7, 9, 3
};

/*
================
set_round_length

Sets the clock for a round, by the mode of the game
================
*/
void set_round_length()
{
    switch (params2.game_mode)
    {
    case GAME_MODE_DEMO:
        gTimer = 30;
        break;

    case GAME_MODE_VERSUS:
        gTimer = params2.round_length;
        break;

    case GAME_MODE_SURVIVAL:
        gTimer = 50;
        break;

    case GAME_MODE_ARCADE:
    case GAME_MODE_ACADEMY:
    default:
        gTimer = 99;
        break;
    }
}

/*
================
set_arena_num_rounds

Sets how many rounds a match has, by the mode of the game. Background_Number 3 stands for any arena in versus, so one is drawn by lot
================
*/
void set_arena_num_rounds()
{
    if (Background_Number > 12)
    {
        Background_Number = 12;
    }

    switch (params2.game_mode)
    {
    case GAME_MODE_DEMO:
        gNumOfRounds = 2;
        break;

    case GAME_MODE_ARCADE:
        if (G_Match_Number == 0)
        {
            gNumOfRounds = 3;
        }
        break;

    case GAME_MODE_VERSUS:
        gNumOfRounds = params2.number_of_rounds;
        if (Background_Number == 3)
        {
            Background_Number = rand_pete() % 9 + 4;
        }
        break;

    case GAME_MODE_SURVIVAL:
        gNumOfRounds = 0;
        break;

    case GAME_MODE_PRACTICE:
        break;
    }
}

/*
================
sort_survival_order

Mixes the first six opponents of the survival mode
================
*/
void sort_survival_order()
{
    int i;
    int t1;                                     // our name
    int t2;                                     // our name
    int t3;

    for (i = 0; i < 10; i++)
    {
        t1 = rand_pete() % 6;
        t2 = rand_pete() % 6;
        t3 = survival_order[t1];
        survival_order[t1] = survival_order[t2];
        survival_order[t2] = t3;
    }
}

/*
================
SetDisplayEnvironment

A European television has more lines
================
*/
void SetDisplayEnvironment()
{
    if (G_Pal_Flag)
    {
        tgtSet_Resolution(640, 256);
    }
    else
    {
        tgtSet_Resolution(640, 224);
    }
}

/*
================
check_bootstrap_timeout

In a demonstration for shops the game goes back to its start after a time: in mode 1 always, in mode 0 when nobody touches a pad. bootstrap_timeout is
in seconds. Returns 1 when the time is over
================
*/
int check_bootstrap_timeout()
{
    int i;
    int flag;
    static int padd_timeout;

    if (bootstrap_demo_f)
    {
        flag = 1;

        for (i = 0; i < 2; i++)
        {
            if (Read_Joystick(i, 10))
            {
                flag = 0;
            }
        }

        if (flag)
        {
            padd_timeout++;
        }
        else
        {
            padd_timeout = 0;
        }

        if ((bootstrap_mode == 1 && loop > bootstrap_timeout * 30 + 40) || (bootstrap_mode == 0 && padd_timeout > bootstrap_timeout * 30 + 40))
        {
            Exit_Set = 1;
            return 1;
        }
    }
    return 0;
}

/*
================
reset_lights

Does nothing
================
*/
void reset_lights()
{
}

/*
================
set_which_light

Light on both fighters
================
*/
void set_which_light()
{
    static int count;                           // nothing uses it in the release

    G_Objects[1].light_f = 1;
    G_Objects[2].light_f = 1;
}

/*
================
Turn_Heads

Does nothing
================
*/
void Turn_Heads(int i, int nearest_player)
{
}

/*
================
do_turning

Turns the fighters' heads to each other
================
*/
void do_turning()
{
    Turn_Heads(0, 1);
    Turn_Heads(1, 0);
}

/*
================
Update_Projectil_Shield

Whether the opponent's shield against thrown things stops this attack: part 16 is something thrown, 17 a weapon
================
*/
int Update_Projectil_Shield(int iAttacker, int iAttack_Part, int iOpponent)
{
    G_Object_Type *pAttacker;
    G_Object_Type *pOpp;

    pAttacker = &G_Objects[iAttacker + 1];
    pOpp = &G_Objects[iOpponent + 1];

    if (pOpp->sPS_Count)
    {
        if (iAttack_Part == 16)
        {
            return 1;
        }

        if (iAttack_Part == 17 && g_Sort_Weapon_Part2[pAttacker->character_type] == 2)
        {
            return 1;
        }

        return 0;
    }

    return 0;
}

/*
================
Update_Projectil_Shield_Counter

One frame less of the shield, and of the second counter behind it
================
*/
void Update_Projectil_Shield_Counter(int iPlayer)
{
    G_Object_Type *pObject;

    pObject = &G_Objects[iPlayer + 1];

    if (pObject->sPS_Count > 0)
    {
        pObject->sPS_Count--;
    }

    if (pObject->sPS_Anim_Count > 0)
    {
        pObject->sPS_Anim_Count--;
    }
}

/*
================
Death_Reaction

What is different for a fighter without energy: the last hit makes them fall, and they stay on the ground. iFlag says where the caller is: 0 the
reaction to a hit is chosen, 1 the fall ends, 2 an animation of pBase_End_Reaction has run out, 3 another fall has run out, 4 they lie, 5 they land
after a jump, 6 the same while setting LIE_MOVE. Returns true only for 0, when iReact was replaced; 0 needs iDirection and iReact, 1 needs iAnim
================
*/
bool Death_Reaction(int iPlayer, DEATH_REC *Death_Rec, int iFlag)
{
    int iState;
    G_Object_Type *pObject;
    int iIndex;

    if (iPlayer < 0)
    {
        return false;
    }

    pObject = &G_Objects[iPlayer + 1];
    if (pObject->energy_meter)
    {
        return false;
    }

    iState = pObject->pre_hit_state;
    if (pObject->current_move == BLOCK_MOVE)
    {
        iState |= STATE_BLOCKING;
    }
    iState &= STATE_CROUCHING | STATE_STANDING | STATE_BLOCKING | STATE_IN_AIR;

    switch (iFlag)
    {
    case 0:
        // Only somebody who crouched or stood and isn't thrown into the air by the hit, and only when the reaction doesn't lead to the ground by
        // itself
        if (iState == STATE_CROUCHING || iState == STATE_STANDING || iState == (STATE_STANDING | STATE_BLOCKING)
                || iState == (STATE_CROUCHING | STATE_BLOCKING))
        {
            if (G_Objects[(iPlayer + 1) ^ 3].fly_v)
            {
                return false;
            }

            iIndex = Death_Rec->iReact & 0xFFFF;
            if (anim_p_info[iIndex]->shared_end_steps || !Death_Rec->iReact)
            {
                if (!pObject->energy_meter && pObject->slide_friction < -1)
                {
                    pObject->slide_friction = 1;
                }

                Death_Rec->iReact = pBase_End_Reaction[Death_Rec->iDirection];
                return true;
            }
        }
        return false;

    case 1:
        pObject->hard_line_f = 0;
        set_to_hip_position(iPlayer);

        if (Death_Rec->iAnim == SHARED_SB60_GUP_ANIM || Death_Rec->iAnim == SHARED_SB61_GUP_ANIM)
        {
            start_animation(iPlayer, SHARED_SAB0_LIE_ANIM);
            pObject->landing_state = -1;
        }
        else
        {
            start_animation(iPlayer, SHARED_ZOLD_001_ANIM);
            pObject->landing_state = -1;
        }

        pObject->current_move = LIE_MOVE;
        break;

    case 2:
        pObject->hard_line_f = 0;
        set_to_hip_position(iPlayer);

        if (pObject->animation_info.current_animation == SHARED_SA03_END_ANIM)
        {
            start_animation(iPlayer, SHARED_SAB0_LIE_ANIM);
        }
        else
        {
            start_animation(iPlayer, SHARED_ZOLD_001_ANIM);
        }

        pObject->landing_state = -1;
        break;

    case 3:
        if (!pObject->energy_meter)
        {
            start_animation(iPlayer, SHARED_ZOLD_001_ANIM);
        }
        else
        {
            // Never comes here: the energy is 0
            start_move(iPlayer, GET_UP_MOVE);
            pObject->state = STATE_STANDING;
            set_high_low_state(pObject);
        }

        pObject->landing_state = -1;
        break;

    case 4:
        pObject->animation_info.frame = 0;
        pObject->current_move = LIE_MOVE;
        break;

    case 5:
        start_tween_animation(iPlayer, SHARED_SA00_END_ANIM, 62, 10);
        pObject->landing_state = -1;
        break;

    case 6:
        start_tween_animation(iPlayer, SHARED_SA00_END_ANIM, 62, 10);
        pObject->current_move = LIE_MOVE;
        pObject->landing_state = -1;
        break;
    }

    return false;
}

/*
================
Process_Stun_Reaction

Seventeen reactions stun a fighter (g_pStun_Types), and an attacker can use them only once in a combo: STUN_CHECK_COUNTER counts the one that has
begun and shows the callout, and with STUN_CHECK_FLOAT the next one (or a wall hit) makes the victim fall. STUN_CLEAR_COUNTER ends the count when the
victim has recovered, STUN_CLEAR_STATE the state of being stunned when another animation runs
================
*/
void Process_Stun_Reaction(enSTUN_REACTION iFlag, int iAttacker, int iReactor, int iPart)
{
    int ii;
    int iReaction;
    int iClear_Stun_State_f;
    int iCounter_Set_f;

    iClear_Stun_State_f = 0;
    iCounter_Set_f = 0;

    switch (iFlag)
    {
    case STUN_CHECK_FLOAT:
        iReaction = get_reaction_required(iAttacker, iReactor, iPart) & 0xFFFF;

        for (ii = 0; ii < NUM_STUNS; ii++)
        {
            if (g_pStun_Types.iCount[iAttacker][ii])
            {
                iCounter_Set_f = 1;
                break;
            }
        }

        for (ii = 0; ii < NUM_STUNS; ii++)
        {
            if (g_pStun_Types.iAnim[ii] == iReaction || G_Objects[iReactor + 1].animation_info.current_animation == SHARED_SN00_WAL_ANIM)
            {
                if (iCounter_Set_f && G_Objects[iReactor + 1].sStop_Infinite_f)
                {
                    G_Objects[iReactor + 1].uninteruptable_f = 4;
                    break;
                }
                else
                {
                    iClear_Stun_State_f = 1;
                }
            }
        }

        if (!iClear_Stun_State_f)
        {
            G_Objects[iReactor + 1].state &= ~STATE_STUNNED;
        }
        break;

    case STUN_CHECK_COUNTER:
        for (ii = 0; ii < NUM_STUNS; ii++)
        {
            if (g_pStun_Types.iAnim[ii] == G_Objects[iReactor + 1].animation_info.current_animation)
            {
                g_pStun_Types.iCount[iAttacker][ii]++;
                G_Objects[iReactor + 1].state |= STATE_STUNNED;
                func_00164A98(InGame_Text[136], callout_blue, iReactor);
                break;
            }
        }
        break;

    case STUN_CLEAR_COUNTER:
        if (!G_Objects[iReactor + 1].sStop_Infinite_f)
        {
            for (ii = 0; ii < NUM_STUNS; ii++)
            {
                g_pStun_Types.iCount[iAttacker][ii] = 0;
            }
        }
        break;

    case STUN_CLEAR_STATE:
        for (ii = 0; ii < NUM_STUNS; ii++)
        {
            if (g_pStun_Types.iAnim[ii] == G_Objects[iReactor + 1].animation_info.current_animation)
            {
                iClear_Stun_State_f = 1;
            }
        }

        if (!iClear_Stun_State_f)
        {
            G_Objects[iReactor + 1].state &= ~STATE_STUNNED;
        }

        if (G_Objects[iReactor + 1].current_move != RECOIL_MOVE)
        {
            G_Objects[iAttacker + 1].sCombo_Valid_f = 0;
        }
        break;
    }
}
