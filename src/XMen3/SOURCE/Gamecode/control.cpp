// control.cpp -- what the pads make a fighter do: walking, turning, jumping, crouching, flying and the combinations of buttons

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "graphlib.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

float character_seperation = 3600.0f;
MOVE_SPEEDS cyclops_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 50.0f, 50.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS wolverine_move_speeds[1] = {
    {
        120.0f, 65.0f, 75.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS gambit_move_speeds[1] = {
    {
        120.0f, 65.0f, 75.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS storm_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS beast_move_speeds[1] = {
    {
        120.0f, 50.0f, 70.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS phoenix_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS toad_move_speeds[1] = {
    {
        120.0f, 60.0f, 80.0f, 25.0f, 25.0f, 60.0f, 60.0f, 25.0f, 25.0f, 25.0f, 25.0f, 25.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS mystique_move_speeds[1] = {
    {
        120.0f, 60.0f, 75.0f, 30.0f, 30.0f, 60.0f, 60.0f, 30.0f, 30.0f, 30.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS sabretooth_move_speeds[1] = {
    {
        120.0f, 50.0f, 55.0f, 30.0f, 30.0f, 60.0f, 60.0f, 30.0f, 30.0f, 30.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS magneto_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS nightcrawler_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 50.0f, 50.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS rogue_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS forge_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 50.0f, 50.0f, 31.0f, 31.0f, 31.0f, 31.0f, 31.0f, 31.0f, 31.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS juggernaut_move_speeds[1] = {
    {
        100.0f, 50.0f, 50.0f, 20.0f, 20.0f, 55.0f, 55.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.91f
    }
};
MOVE_SPEEDS psylocke_move_speeds[1] = {
    {
        110.0f, 65.0f, 75.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS havok_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 50.0f, 50.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS lady_deathstrike_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 30.0f, 30.0f, 60.0f, 60.0f, 30.0f, 30.0f, 30.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS psylocke_b_move_speeds[1] = {
    {
        110.0f, 65.0f, 75.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS bishop_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 50.0f, 50.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS dark_phoenix_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS sentina_move_speeds[1] = {
    {
        60.0f, 47.0f, 51.0f, 15.0f, 15.0f, 65.0f, 65.0f, 15.0f, 15.0f, 15.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.91f
    }
};
MOVE_SPEEDS sentinb_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 60.0f, 60.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS bastion_move_speeds[1] = {
    {
        120.0f, 60.0f, 70.0f, 31.0f, 31.0f, 50.0f, 50.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS blob_move_speeds[1] = {
    {
        15.0f, 50.0f, 60.0f, 15.0f, 15.0f, 60.0f, 60.0f, 15.0f, 15.0f, 15.0f, 20.0f, 20.0f, 20.0f, 20.0f, 20.0f,
        20.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS pyro_move_speeds[1] = {
    {
        120.0f, 70.0f, 80.0f, 31.0f, 31.0f, 50.0f, 50.0f, 31.0f, 31.0f, 31.0f, 20.0f, 20.0f, 20.0f, 20.0f, 10.0f,
        10.0f, 20.0f, 20.0f, 1.0f, 0.93f
    }
};
MOVE_SPEEDS *character_speed_list[25] = {
    cyclops_move_speeds, wolverine_move_speeds, gambit_move_speeds, storm_move_speeds, beast_move_speeds,
    phoenix_move_speeds, toad_move_speeds, mystique_move_speeds, sabretooth_move_speeds, magneto_move_speeds,
    nightcrawler_move_speeds, rogue_move_speeds, forge_move_speeds, juggernaut_move_speeds, psylocke_move_speeds,
    havok_move_speeds, lady_deathstrike_move_speeds, psylocke_b_move_speeds, bishop_move_speeds,
    dark_phoenix_move_speeds, sentina_move_speeds, sentinb_move_speeds, bastion_move_speeds, blob_move_speeds,
    pyro_move_speeds
};
int button_dir_abs_to_rel[16] = {
    0, 4096, 32768, 36864, 16384, 20480, 49152, 53248, 8192, 12288, 40960, 45056, 24576, 28672, 57344, 61440
};
int iFoot_Lock_Range = 300;                     // our name; how far a locked foot may be from the line of an attack to be put onto it
int iBack_Dash_Frames = 20;                     // our name; so long a dash backward can't turn into a walk

/*
================
Find_Nearest_Player

Finds the other player and the 2D distance between their object positions. With two players, vx and vz
are unused and the other player is always i ^ 1
================
*/
void Find_Nearest_Player(int i, float vx, float vz, int *nearest_player_p, float *nearest_dist_p)
{
    int j;

    j = i ^ 1;
    *nearest_player_p = j;
    *nearest_dist_p = Distance_2D(G_Objects[i + 1].x, G_Objects[i + 1].z, G_Objects[j + 1].x, G_Objects[j + 1].z);
}

/*
================
Find_Nearest_Player_Ahead

Finds the other player and the 2D distance between their first collision spheres. With two players, the other player is always i ^ 1
================
*/
void Find_Nearest_Player_Ahead(int i, int *nearest_player_p, float *nearest_dist_p)
{
    int j;

    j = i ^ 1;
    *nearest_player_p = j;
    *nearest_dist_p = Distance_2D(Spheres[i][0].x, Spheres[i][0].z, Spheres[j][0].x, Spheres[j][0].z);
}

/*
================
angle_diff

Returns a1 - a2 as an angle from -2048 to 2048; 4096 is a full turn. The two may be up to two turns apart
================
*/
float angle_diff(float a1, float a2)
{
    float a_diff;

    a_diff = a1 - a2;

    if (a_diff > 2048.0f)
    {
        a_diff -= 4096.0f;
    }

    if (a_diff < -2048.0f)
    {
        a_diff += 4096.0f;
    }

    if (a_diff > 2048.0f)
    {
        a_diff -= 4096.0f;
    }

    if (a_diff < -2048.0f)
    {
        a_diff += 4096.0f;
    }

    return a_diff;
}

/*
================
angle_diff_rad

The same in radians, from -pi to pi, for angles that are at most one turn apart
================
*/
float angle_diff_rad(float a1, float a2)
{
    float a_diff;

    a_diff = a1 - a2;

    if (a_diff > 3.1415927f)
    {
        a_diff -= 6.2831855f;
    }

    if (a_diff < -3.1415927f)
    {
        a_diff += 6.2831855f;
    }

    return a_diff;
}

/*
================
start_tween_animation

Starts a tweened transition for player i to anim at frame over steps frames (doubled in slow motion),
begins the animation, and scans its triggers up to frame
================
*/
void start_tween_animation(int i, int anim, int frame, int steps)
{
    G_Object_Type *object_p;

    if (slomo_f)
    {
        steps *= 2;
    }

    PX_ASSERT(steps>0, 1126);

    object_p = &G_Objects[i + 1];
    object_p->animation_info.tween_f = 1;
    object_p->animation_info.tween_current = 0;
    object_p->animation_info.tween_steps_count = steps;
    object_p->animation_info.tween_step = 0x10000 / steps;
    object_p->animation_info.tween_to_frame = frame;
    object_p->animation_info.tween_to_animation = anim;
    object_p->animation_info.tween_to_flip = 0;
    object_p->animation_info.tween_start_f = 1;
    object_p->animation_info.tween_to_move = 0;
    object_p->current_animation_state = object_p->state;
    object_p->doing_counter_f = 0;
    start_anim3(object_p, anim);
    Scan_Triggers_To_Frame(object_p, anim, -1, frame);
}

/*
================
start_tween_no_resets_animation

Sets up a tweened transition for player i to anim at frame over steps frames (doubled in slow motion),
without calling start_anim3 or scanning triggers
================
*/
void start_tween_no_resets_animation(int i, int anim, int frame, int steps)
{
    G_Object_Type *object_p;

    if (slomo_f)
    {
        steps *= 2;
    }

    PX_ASSERT(steps>0, 1168);

    object_p = &G_Objects[i + 1];
    object_p->animation_info.tween_f = 1;
    object_p->animation_info.tween_current = 0;
    object_p->animation_info.tween_steps_count = steps;
    object_p->animation_info.tween_step = 0x10000 / steps;
    object_p->animation_info.tween_to_frame = frame;
    object_p->animation_info.tween_to_animation = anim;
    object_p->animation_info.tween_to_flip = 0;
    object_p->animation_info.tween_start_f = 1;
    object_p->animation_info.tween_to_move = 0;
    object_p->current_animation_state = object_p->state;
}

/*
================
start_tween_animation_flip

Starts a tweened transition for player i to anim at frame over steps frames (doubled in slow motion)
with flipping enabled, toggling chain_flip_f from flipped_f and calling start_anim3
================
*/
void start_tween_animation_flip(int i, int anim, int frame, int steps)
{
    G_Object_Type *object_p;

    if (slomo_f)
    {
        steps *= 2;
    }

    PX_ASSERT(steps>0, 1196);

    object_p = &G_Objects[i + 1];
    object_p->animation_info.tween_f = 1;
    object_p->animation_info.tween_current = 0;
    object_p->animation_info.tween_steps_count = steps;
    object_p->animation_info.tween_step = 0x10000 / steps;
    object_p->animation_info.tween_to_frame = frame;
    object_p->animation_info.tween_to_animation = anim;
    object_p->animation_info.tween_to_flip = 1;
    object_p->animation_info.tween_start_f = 1;
    object_p->animation_info.tween_to_move = 0;
    object_p->current_animation_state = object_p->state;
    object_p->chain_flip_f = 1 - object_p->flipped_f;
    object_p->doing_counter_f = 0;
    start_anim3(object_p, anim);
}

/*
================
set_foot_lock

Locks a fighter's tweening to a body part and saves its world position in otfoot. part == -1 does nothing; values below -1 also switch an active tween
into mode 2. While he attacks along a line, the foot is put onto the line to the other fighter, if it isn't far from it
================
*/
void set_foot_lock(G_Object_Type *object_p, int part)
{
    int i;

    if (part == -1)
    {
        return;
    }

    i = object_p->object_number - 1;

    if (part < -1)
    {
        part = -part - 2;

        if (object_p->animation_info.tween_f)
        {
            object_p->animation_info.tween_f = 2;
        }
    }

    if (object_p->flipped_f)
    {
        part = right_left_flip[part];
    }

    part = body_part[i][part];
    object_p->tween_lock_part = part;
    tgtGet_Sub_Object_Position(object_p, &otfoot[i], part, 0, 0, 0);

    if (object_p->hard_line_f)
    {
        pxVec4f vDirection;                     // our name
        pxVec4f vTo_Foot;                       // our name
        pxVec4f vObject;                        // our name
        pxVec4f vFoot;                          // our name
        pxVec4f vOn_Line;                       // our name
        float fYr;                              // our name
        float fX;                               // our name
        float fZ;                               // our name

        fYr = ratan2(object_p->x - G_Objects[object_p->last_nearest_player + 1].x, object_p->z - G_Objects[object_p->last_nearest_player + 1].z)
                * 6.2831855f / 4096.0f;
        fX = -sinf(fYr);
        fZ = -cosf(fYr);

        pxMath_SetFVector(vObject, object_p->x, 0.0f, object_p->z, 1.0f);
        pxMath_SetFVector(vFoot, otfoot[i].x, 0.0f, otfoot[i].z, 1.0f);
        pxMath_SetFVector(vDirection, fX, 0.0f, fZ, 1.0f);

        // the foot's place on the line
        pxMath_SubVector(vTo_Foot, vFoot, vObject);
        pxMath_ScaleVector(vDirection, vDirection, pxMath_DotProductVector(vDirection, vTo_Foot));
        pxMath_AddVector(vOn_Line, vObject, vDirection);

        if (fabsf(Distance_2D(otfoot[i].x, otfoot[i].z, vOn_Line[0], vOn_Line[2])) < iFoot_Lock_Range)
        {
            otfoot[i].x = vOn_Line[0];
            otfoot[i].z = vOn_Line[2];
        }
    }
}

/*
================
Change_Character_State

Changes object_p's state to iNew_State and updates its high/low state. When the state actually changes,
clears the active combo tracking and stored animation
================
*/
void Change_Character_State(G_Object_Type *object_p, int iNew_State)
{
    if (object_p->state != iNew_State)
    {
        object_p->ending_combo_f = 0;
        object_p->button_match_count = 0;
        object_p->combo_record_ahead = 0;
        object_p->stored_animation = 0;
    }

    object_p->state = iNew_State;
    set_high_low_state(object_p);
}

/*
================
set_high_low_state

Resets the fighter's combo levels and picks its root move node from Node_Types
based on its current state flags
================
*/
void set_high_low_state(G_Object_Type *object_p)
{
    PX_ASSERT(object_p >= &G_Objects[0], 1333);
    PX_ASSERT(object_p <= &G_Objects[MAX_PLAYERS], 1334);

    object_p->sAnim_Combo_Level = 0;
    object_p->current_buttons_level = 0;

    if (object_p->state & STATE_LYING)
    {
        object_p->current_button_node_p = Node_Types[object_p->character_type][1];
    }
    else if ((object_p->state & STATE_IN_AIR) && Node_Types[object_p->character_type][3])
    {
        if ((object_p->state & STATE_FLYING) && Node_Types[object_p->character_type][4])
        {
            object_p->current_button_node_p = Node_Types[object_p->character_type][4];
        }
        else
        {
            object_p->current_button_node_p = Node_Types[object_p->character_type][3];
        }
    }
    else if ((object_p->state & STATE_ALTERNATE1) && Node_Types[object_p->character_type][5])
    {
        object_p->current_button_node_p = Node_Types[object_p->character_type][5];
    }
    else if ((object_p->state & STATE_ALTERNATE2) && Node_Types[object_p->character_type][6])
    {
        object_p->current_button_node_p = Node_Types[object_p->character_type][6];
    }
    else
    {
        object_p->current_button_node_p = Node_Types[object_p->character_type][0];
    }
}

/*
================
IsCharacterMidCombo

Returns 1 when the fighter's current combo node has follow-up moves, or 0 otherwise
================
*/
int IsCharacterMidCombo(G_Object_Type *object_p)
{
    int flag;

    flag = combo_store[object_p->object_number - 1][object_p->combo_ind_play] &&
        combo_store[object_p->object_number - 1][object_p->combo_ind_play]->child_p;

    return flag;
}

/*
================
clear_buffered_moves

Clears queued button inputs, buffered combo moves and state for each fighter
selected by the bitmask charac (bit 0 for player 1, bit 1 for player 2)
================
*/
void clear_buffered_moves(int charac)
{
    int i;
    G_Object_Type *object_p;

    object_p = &G_Objects[1];

    for (i = 0; i < MAX_PLAYERS; i++)
    {
        if ((charac >> i) & 1)
        {
            object_p->current_buttons_down = 0;
            object_p->current_buttons_up = 0;
            object_p->current_buttons_still = 0;
            object_p->stored_animation = 0;
            object_p->stored_animation_count = 0;
            object_p->ending_combo_f = 0;
            object_p->combo_record_ahead = 0;
            object_p->combo_frames_to_do = 0;
            object_p->combo_ind_record = object_p->combo_ind_play;
            combo_store[i][object_p->combo_ind_play] = NULL;
            set_high_low_state(object_p);
        }

        object_p++;
    }
}

/*
================
set_always_fly

Throws a fighter into the air or pushes him along without a hit, as the reaction 13 of his animation says (fly_h, fly_v, fly_g and the slide). Each
fly value counts only once: it is cleared here, in the fighter and in the reaction
================
*/
void set_always_fly(int i)
{
    int distance;
    int slide;
    int vx;
    int vz;
    int angle;
    G_Object_Type *object_p;

    object_p = &G_Objects[i + 1];
    get_float(i, -3);

    if (object_p->fly_g)
    {
        int direction = get_reaction_direction(i, 1 - i);           // our name

        object_p->fall_gravity = object_p->fly_g;
        object_p->y -= object_p->fly_h;
        object_p->vy = -object_p->fly_v;
        object_p->fly_g = object_p->gen_fly_g[direction][13] = 0;
        object_p->fly_h = object_p->gen_fly_h[direction][13] = 0;
        object_p->fly_v = object_p->gen_fly_v[direction][13] = 0;
    }

    distance = get_distance(i, -3);

    if (distance)
    {
        slide = get_slide(i, -3);
        angle = get_angle(i, i ^ 1);
        object_p->slide_friction = get_slide_friction(i, -3);

        vx = -(distance * rsin(fmodf(object_p->yr + angle, 4096.0f)) >> 12);
        vz = -(distance * rcos(fmodf(object_p->yr + angle, 4096.0f)) >> 12);
        object_p->x += vx;
        object_p->z += vz;
        Spheres[i][0].x += vx;
        Spheres[i][0].z += vz;

        object_p->slide_steps = get_slide_steps(i, -3);
        object_p->vx = -(slide * rsin(fmodf(object_p->yr + angle, 4096.0f)) >> 16);
        object_p->vz = -(slide * rcos(fmodf(object_p->yr + angle, 4096.0f)) >> 16);
    }
}

/*
================
set_fly_attack

Lets a fighter begin an attack that carries himself through the air. How he flies and slides stands in the reaction 10 of the animation
================
*/
void set_fly_attack(G_Object_Type *object_p, int anim)
{
    int distance;
    int slide;
    int vx;
    int vz;
    int angle;
    int i;
    int oy;

    oy = (int) object_p->y;
    i = object_p->object_number - 1;

    object_p->animation_info.current_animation = anim;
    object_p->animation_info.frame = 0;
    object_p->post_attack_f = 0;
    object_p->animation_info.tween_f = 0;
    trig_last_frame[i] = -1;
    Do_Triggers(i);

    get_float(i, -2);
    object_p->fall_gravity = object_p->fly_g;
    object_p->y -= object_p->fly_h;
    object_p->vy = -object_p->fly_v;
    object_p->interrupt_jump_f = 0;

    distance = get_distance(i, -2);
    slide = get_slide(i, -2);
    angle = get_angle(i, i ^ 1);
    object_p->slide_friction = get_slide_friction(i, -2);

    vx = -(distance * rsin(fmodf(object_p->yr + angle, 4096.0f))) >> 12;
    vz = -(distance * rcos(fmodf(object_p->yr + angle, 4096.0f))) >> 12;
    object_p->x += vx;
    object_p->z += vz;
    Spheres[i][0].x += vx;
    Spheres[i][0].z += vz;

    object_p->slide_steps = get_slide_steps(i, -2);
    object_p->vx = -(slide * rsin(fmodf(object_p->yr + angle, 4096.0f))) >> 16;
    object_p->vz = -(slide * rcos(fmodf(object_p->yr + angle, 4096.0f))) >> 16;

    if (!oy)
    {
        start_move(i, JUMP_MOVE);
        object_p->animation_info.tween_from_current = 0;
    }
    else
    {
        object_p->animation_info.tween_from_current = 5;
    }
}

/*
================
check_jump

Everything that happens in the air because of the pad: hovering with up held, falling faster with down, taking off and landing of those who fly, and
the start of a jump, plain or as an interruption of an attack that has hit (then the opponent is thrown up, too)
================
*/
void check_jump(int i, G_Object_Type *object_p, int padd)
{
    int nearest_player;
    float nearest_dist;
    int j;
    int yr;
    int jump_dir;
    int type;
    int jump_hack_f;

    jump_hack_f = 0;

    if (object_p->movement_state == 17 || object_p->movement_state == 18 || object_p->movement_state == 11
            || ((object_p->padd & joy_toggle) && !(object_p->state & STATE_IN_AIR)))
    {
        return;
    }

    if (!object_p->x_scn && !G_Objects[object_p->last_nearest_player + 1].x_scn)
    {
        return;
    }

    type = object_p->character_type;

    tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][0], 0, 0, 0);

    if (tsobject.y - FAST_FALL_TRANSITION_HEIGHT < -0.5f && (object_p->state & STATE_IN_AIR)
            && ((object_p->state & 0x20) || !object_p->fall_gravity)
            && object_p->current_move != RECOIL_MOVE && object_p->current_move != ATTACK_MOVE && object_p->current_move != LIE_MOVE
            && !(object_p->state & STATE_FLYING))
    {
        if ((padd & SCE_PADLup) && object_p->y - (object_p->floor_height - 1500.0f) > 0.5f && moves_to_anims[object_p->character_type][FLY_MOVE])
        {
            if (object_p->fall_gravity)
            {
                object_p->fly_count = Jump_Info[type].fly_time;
            }

            object_p->fall_gravity = 0;

            if (object_p->vy > 100.0f)
            {
                object_p->vy -= object_p->vy * 0.0625f;
            }

            if (object_p->vy > 0.0f)
            {
                object_p->vy -= Jump_Info[type].high_gravity_fly;

                if (object_p->vy < 0.0f)
                {
                    object_p->vy = 0.0f;
                }
            }
            else if (object_p->vy > -100.0f)
            {
                object_p->vy -= Jump_Info[type].high_gravity_fly;
            }

            if (object_p->animation_info.current_animation != moves_to_anims[type][FLY_MOVE]
                    && (object_p->animation_info.tween_to_animation != moves_to_anims[type][FLY_MOVE] || !object_p->animation_info.tween_f))
            {
                start_tween_move(i, FLY_MOVE, 0, 20);
                object_p->animation_info.tween_from_current = 5;
                object_p->current_move = IDLE_MOVE;
                object_p->animation_info.tween_to_move = 1;
            }
        }

        if (object_p->vy > 0.0f)
        {
            object_p->vy -= 1.0f;
        }

        if (object_p->vy < 0.0f)
        {
            object_p->vy += 1.0f;
        }
    }

    if ((object_p->state & STATE_IN_AIR) && !object_p->fall_gravity && object_p->current_move != RECOIL_MOVE
            && object_p->current_move != ATTACK_MOVE && !(object_p->state & STATE_FLYING) && !object_p->interrupt_jump_f)
    {
        if (padd & SCE_PADLdown)
        {
            if (object_p->vy < 100.0f)
            {
                object_p->vy += Jump_Info[type].high_gravity_fly;
            }
        }
    }

    if (object_p->fly_count)
    {
        object_p->fly_count--;
    }

    if (object_p->flying_count > 0)
    {
        object_p->flying_count--;
    }

    // Magneto, phoenix, dark phoenix, storm, rogue and sentinel b can fly
    if ((object_p->character_type == 9 || object_p->character_type == 5 || object_p->character_type == 19 || object_p->character_type == 3
                || object_p->character_type == 11 || object_p->character_type == 21)
            && !object_p->flying_dir)
    {
        if ((object_p->state & (STATE_FLYING | STATE_IN_AIR)) && object_p->flying_count)
        {
            if (object_p->current_move == ATTACK_MOVE)
            {
                object_p->vx = 0.0f;
                object_p->vz = 0.0f;
                object_p->vy = 0.0f;
                object_p->flying_speed = 0;
                object_p->state &= ~0xF00000;
                object_p->fDash_Friction = character_speed_list[object_p->character_type]->fDash_Friction;
            }

            Update_Flying_Meter(object_p->object_number - 1);
            Drain_Super_For_Flying(object_p, 600 - object_p->flying_count);
        }
        else
        {
            object_p->flying_count = 0;
        }

        if (!(object_p->state & STATE_FLYING))
        {
            if (((object_p->current_move == JUMP_MOVE || object_p->current_move == JUMPB_MOVE || object_p->current_move == JUMPF_MOVE)
                        && (padd & joy_toggle) && (object_p->changed_buttons & joy_toggle)
                        && object_p->animation_info.current_animation != SHARED_SA90_AIR_ANIM && object_p->y > object_p->floor_height - 1500.0f)
                    || object_p->sFlying_Enter_f)
            {
                object_p->sFlying_Enter_f = 0;
                object_p->current_move = JUMP_MOVE;
                j = moves_to_anims[object_p->character_type][IDLE_MOVE];
                start_tween_animation(i, j, 0, 4);

                object_p->flying_speed = 0;
                object_p->vx = 0.0f;
                object_p->vy = 0.0f;
                object_p->fall_gravity = 0;
                object_p->state &= ~STATE_STANDING;
                object_p->state |= STATE_FLYING | STATE_IN_AIR;
                object_p->flying_anim = -1;
                set_high_low_state(object_p);
                object_p->flying_dir = 0;
                object_p->flying_count = 600;
                object_p->interrupt_jump_f = 0;
            }
        }
        else if ((((padd & joy_toggle) && (object_p->changed_buttons & joy_toggle)
                        && object_p->time_of_toggle - object_p->time_of_last_toggle < 20)
                    || !object_p->flying_count || object_p->sFlying_Exit_f)
                && object_p->current_move != ATTACK_MOVE)
        {
            object_p->sFlying_Exit_f = 0;
            object_p->state &= ~STATE_FLYING;
            object_p->vy = 0.0f;
            start_tween_move(i, DROP_MOVE, 0, 10);
            object_p->current_move = JUMP_MOVE;
            object_p->animation_info.tween_to_move = 5;

            object_p->fall_gravity = Jump_Info[type].high_gravity;
            object_p->fall_delay = 0;
            object_p->slide_delay = 0;
            object_p->current_move = RECOIL_MOVE;
            object_p->flying_count = 0;
        }
    }

    if ((object_p->current_move == ATTACK_MOVE || object_p->current_move == THROW_MOVE) && object_p->interrupt_f && object_p->post_attack_f
            && !object_p->blocks_this_anim && object_p->interrupt_after_hit_frame < object_p->last_hit_frame)
    {
        jump_hack_f = G_Objects[(i + 1) ^ 3].current_move == FALL_MOVE;
    }

    if (!(object_p->state & 0x1004)
            && (object_p->test_state == 2 || object_p->test_state == 3 || (object_p->movement_state == 13 && !(object_p->state & STATE_IN_AIR))
                || ((padd & joy_jump) && ((padd & (SCE_PADLright | SCE_PADLleft)) || jump_hack_f)))
            && object_p->y - object_p->floor_height < 0.5f && object_p->y - object_p->floor_height > -0.5f
            && object_p->counter_count == 0 && object_p->after_counter_count == 0
            && (object_p->current_move == IDLE_MOVE || object_p->current_move == WALK_MOVE || object_p->current_move == EVADE_MOVE || jump_hack_f
                || (object_p->current_move == BLOCK_MOVE && !object_p->blocking_count && (object_p->state & STATE_CROUCHING) == 0))
            && (!object_p->stored_animation || jump_hack_f))
    {
        G_Object_Type *opp_p;

        if ((params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE) && i == human_player - 1 && !G_Practice_No_Play_f)
        {
            if (button_store_f)
            {
                button_store_ind = 0;
                bad_button_index = 100;
                Practice_Move_Num = 0;
            }

            button_store_f = 0;
        }

        object_p->jump_past_apex_f = 0;
        Jump_Sound(object_p);
        object_p->state = STATE_IN_AIR;
        object_p->animation_info.tween_from_current = 0;
        opp_p = &G_Objects[(i + 1) ^ 3];

        if ((object_p->current_move == ATTACK_MOVE || object_p->current_move == THROW_MOVE) && !object_p->blocks_this_anim
                && opp_p->current_move == FALL_MOVE && object_p->interrupt_f && object_p->post_attack_f && !object_p->override_max_f
                && !object_p->transition_time && !opp_p->transition_time && opp_p->energy_meter)
        {
            object_p->interrupt_jump_f = 1;
            object_p->interrupt_jump_step = object_p->interrupt_steps_trigger;
            object_p->interrupt_jump_count = object_p->interrupt_steps_count;
            object_p->vx = 0.0f;
            object_p->ending_combo_f = 0;
            object_p->stored_animation = 0;
            object_p->stored_animation_count = 0;
            set_to_hip_position(i);

            opp_p->interrupt_jump_f = 1;
            opp_p->interrupt_steps_trigger = object_p->interrupt_steps_trigger;
            opp_p->interrupt_steps_count = object_p->interrupt_steps_count;
            opp_p->interrupt_height = object_p->interrupt_height;
            opp_p->interrupt_bodge_height = object_p->interrupt_bodge_height;
            opp_p->interrupt_dist = object_p->interrupt_dist;
            opp_p->interrupt_gravity_init = object_p->interrupt_gravity_init;
            opp_p->interrupt_gravity_step = object_p->interrupt_gravity_step;
            opp_p->interrupt_gravity_max = object_p->interrupt_gravity_max;
            opp_p->interrupt_jump_step = opp_p->interrupt_steps_trigger;
            opp_p->interrupt_jump_count = opp_p->interrupt_steps_count;
            opp_p->vx = 0.0f;
        }
        else
        {
            object_p->y = object_p->floor_height + Jump_Info[type].norm_y;
            object_p->vy = Jump_Info[type].norm_vy;
            object_p->fall_gravity = Jump_Info[type].norm_gravity;
            object_p->uncollideable_f = 2;
        }

        if ((padd & (SCE_PADLright | SCE_PADLleft)) && !object_p->interrupt_jump_f)
        {
            float ang;
            float fYr;                          // our name
            float fX;                           // our name
            float fZ;                           // our name

            if (object_p->yr > 2048.0f)
            {
                object_p->yr -= 4096.0f;
            }

            if (object_p->yr < -2048.0f)
            {
                object_p->yr += 4096.0f;
            }

            // Towards the other fighter or away from him, whichever side of the screen he is on
            tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[object_p->object_number - 1][0], 0, 0, 0);
            fX = tsobject.x;
            fZ = tsobject.z;
            tgtGet_Sub_Object_Position(&G_Objects[object_p->last_nearest_player + 1], &tsobject,
                    body_part[G_Objects[object_p->last_nearest_player + 1].object_number - 1][0], 0, 0, 0);
            fYr = ratan2(fX - tsobject.x, fZ - tsobject.z);

            if (padd & SCE_PADLleft)
            {
                object_p->yr = fYr;

                if (object_p->x_scn < G_Objects[object_p->object_number ^ 3].x_scn)
                {
                    ang = fYr - 2048.0f;
                    jump_dir = 0;
                }
                else
                {
                    ang = fYr;
                    jump_dir = 1;
                }
            }

            if (padd & SCE_PADLright)
            {
                object_p->yr = fYr;

                if (object_p->x_scn < G_Objects[object_p->object_number ^ 3].x_scn)
                {
                    ang = fYr;
                    jump_dir = 1;
                }
                else
                {
                    ang = fYr - 2048.0f;
                    jump_dir = 0;
                }
            }

            if (ang > 2048.0f)
            {
                ang -= 4096.0f;
            }

            if (ang < -2048.0f)
            {
                ang += 4096.0f;
            }

            object_p->vx = -(Jump_Info[type].norm_vx * rsin(ang)) >> 12;
            object_p->vz = -(Jump_Info[type].norm_vx * rcos(ang)) >> 12;
            object_p->slide_steps = 40;
            object_p->slide_friction = -3;

            if (jump_dir)
            {
                if (anim_p_info[object_p->animation_info.current_animation]->flip)
                {
                    object_p->flipped_f = 1 - object_p->flipped_f;
                }

                object_p->ending_combo_f = 0;
                start_move(i, JUMPF_MOVE);
                object_p->state |= 0x8000;
                object_p->face_angle = (int) GetFaceCharacterAngle(object_p->object_number ^ 3, object_p->object_number);
            }
            else
            {
                if (anim_p_info[object_p->animation_info.current_animation]->flip)
                {
                    object_p->flipped_f = 1 - object_p->flipped_f;
                }

                object_p->ending_combo_f = 0;
                start_move(i, JUMPB_MOVE);
                object_p->state |= 0x10000;
                object_p->face_angle = (int) GetFaceCharacterAngle(object_p->object_number ^ 3, object_p->object_number);
            }
        }
        else
        {
            if (object_p->interrupt_jump_f)
            {
                start_animation(i, SHARED_SA90_AIR_ANIM);
                object_p->air_seek_f = 1;
                object_p->current_move = JUMP_MOVE;
            }
            else
            {
                if (anim_p_info[object_p->animation_info.current_animation]->flip)
                {
                    object_p->flipped_f = 1 - object_p->flipped_f;
                }

                start_move(i, JUMP_MOVE);
            }

            object_p->face_angle = -1;
            object_p->ending_combo_f = 0;
        }

        object_p->alternate_idle_node = 0;
        object_p->in_air_f = 1;
        set_high_low_state(object_p);

        // Turned to the other fighter
        Find_Nearest_Player(i, 0.0f, 0.0f, &nearest_player, &nearest_dist);
        j = nearest_player;
        yr = ratan2(Spheres[j][0].z - object_p->z, -(Spheres[j][0].x - object_p->x)) + 1024;
        object_p->yr = yr;
    }
}

/*
================
tween_lock

Keeps one part of each fighter's body, mostly a foot, where it was the last time while an animation changes into another: moves the fighter by as much
as this part has moved. A tween_lock_part below -1 stands for the part -tween_lock_part - 2, and is locked for this one time only
================
*/
void tween_lock()
{
    int i;
    G_Object_Type *object_p;
    int flag;

    object_p = &G_Objects[1];

    for (i = 0; i < 2; i++, object_p++)
    {
        if (object_p->character_type == -1 || object_p->dead_f)
        {
            continue;
        }

        flag = 0;

        if (object_p->tween_lock_part < -1)
        {
            flag = 1;
            object_p->tween_lock_part = -object_p->tween_lock_part - 2;
        }

        if (object_p->slide_steps)
        {
            otfoot[i].x += object_p->vx;
            otfoot[i].z += object_p->vz;
        }

        if (object_p->facing_lock_f)
        {
            tgtGet_Sub_Object_Position(object_p, &tfoot[i], 0, 0, 0, 0);
            object_p->x -= tfoot[i].x - otfoot[i].x;
            object_p->z -= tfoot[i].z - otfoot[i].z;
        }
        else if (object_p->tween_lock_part != -1)
        {
            tgtGet_Sub_Object_Position(object_p, &tfoot[i], object_p->tween_lock_part, 0, 0, 0);
            object_p->x -= tfoot[i].x - otfoot[i].x;
            object_p->z -= tfoot[i].z - otfoot[i].z;
        }

        if (flag)
        {
            object_p->tween_lock_part = -1;
        }
    }
}

/*
================
check_charge

Reads the fighter's controller
================
*/
void check_charge(G_Object_Type *object_p)
{
    Read_Joystick(control_list[object_p->object_number - 1], 5);
}

/*
================
Turn_To2

Turns a fighter towards the angle ang: at once when he evades near the other one, or when hardly anything is missing, otherwise by a quarter of what
is missing. Not in a jump, while running, or before and after the fight
================
*/
void Turn_To2(float ang, G_Object_Type *object_p, int nearest_dist)
{
    float diff;

    if (((object_p->state & STATE_IN_AIR) && !(object_p->state & 0x20) && !(object_p->state & STATE_FLYING)) || object_p->current_move == RUN_MOVE)
    {
        return;
    }

    if (G_Dont_Face == object_p->object_number)
    {
        return;
    }

    if (do_kill_f)
    {
        return;
    }

    if (intro_f)
    {
        return;
    }

    if (object_p->slow_turn_f && !object_p->animation_info.tween_f)
    {
        object_p->slow_turn_f = 0;
        return;
    }

    if (ang < -2048.0f)
    {
        ang += 4096.0f;
    }

    if (ang > 2048.0f)
    {
        ang -= 4096.0f;
    }

    diff = ang - object_p->yr;

    if (fabsf(diff) < 8.0f)
    {
        object_p->yr += diff;
        object_p->slow_turn_f = 0;
    }

    if (diff < -2048.0f)
    {
        diff += 4096.0f;
    }

    if (diff > 2048.0f)
    {
        diff -= 4096.0f;
    }

    if (object_p->current_move == EVADE_MOVE && nearest_dist < 1400 && object_p->last_nearest_player != -1)
    {
        object_p->yr += diff;
    }
    else
    {
        object_p->yr += diff * 0.25f;
    }

    if (object_p->yr < -2048.0f)
    {
        object_p->yr += 4096.0f;
    }

    if (object_p->yr > 2048.0f)
    {
        object_p->yr -= 4096.0f;
    }
}

/*
================
pre_block

Does nothing
================
*/
void pre_block(int i, G_Object_Type *object_p)
{
}

/*
================
Get_Speed

How far the walking, stepping or dashing animation anim moves a fighter in this frame. A dash gets slower with each call. A step to the side goes
further the further away the other fighter is. 0 while crouching
================
*/
float Get_Speed(G_Object_Type *object_p, int anim)
{
    int t;
    float fChar_Seperation;
    float fStep_Speed;
    float speed;
    MOVE_SPEEDS *speed_list;

    speed = 0.0f;
    t = object_p->character_type;
    speed_list = character_speed_list[t];

    fChar_Seperation = fabsf(Distance_2D(G_Objects[object_p->object_number].x, G_Objects[object_p->object_number].z,
                G_Objects[object_p->object_number ^ 3].x, G_Objects[object_p->object_number ^ 3].z));

    if (fChar_Seperation < 800.0f)
    {
        fChar_Seperation = 0.0f;
    }
    else
    {
        fChar_Seperation /= character_seperation;
    }

    if (object_p->current_move == RUN_MOVE)
    {
        return speed_list->run;
    }

    if (object_p->state & STATE_CROUCHING)
    {
        return 0.0f;
    }

    if (anim == dash_bk_list[object_p->character_type])
    {
        object_p->fDash_Friction *= object_p->fDash_Friction_Adj;
        speed = speed_list->dash_back * object_p->fDash_Friction;
    }
    else if (anim == dash_ft_list[object_p->character_type])
    {
        object_p->fDash_Friction *= object_p->fDash_Friction_Adj;
        speed = speed_list->dash_forward * object_p->fDash_Friction;
    }
    else if (anim == walk_bk_list[object_p->character_type])
    {
        speed = Set_Analogue_Walk_Speed(object_p, speed_list->walk_back, 0);
    }
    else if (anim == walk_ft_list[object_p->character_type])
    {
        speed = Set_Analogue_Walk_Speed(object_p, speed_list->walk_forward, 0);
    }
    else if (anim == step_lf_list[object_p->character_type])
    {
        object_p->fDash_Friction *= object_p->fDash_Friction_Adj;
        fStep_Speed = fChar_Seperation * speed_list->step_left + speed_list->step_left;
        speed = fStep_Speed * object_p->fDash_Friction;
    }
    else if (anim == step_rt_list[object_p->character_type])
    {
        object_p->fDash_Friction *= object_p->fDash_Friction_Adj;
        fStep_Speed = fChar_Seperation * speed_list->step_right + speed_list->step_right;
        speed = fStep_Speed * object_p->fDash_Friction;
    }

    if (object_p->animation_info.tween_f)
    {
        speed += 40.0f;
        speed *= 0.5f;
    }

    if (anim == left_8_way_list[object_p->character_type])
    {
        speed = Set_Analogue_Walk_Speed(object_p, speed_list->side_eight_way, 1);
    }
    else if (anim == right_8_way_list[object_p->character_type])
    {
        speed = Set_Analogue_Walk_Speed(object_p, speed_list->side_eight_way, 1);
    }
    else if (anim == forward_right_8_way_list[object_p->character_type])
    {
        speed = Set_Analogue_Walk_Speed(object_p, speed_list->forward_eight_way, 1);
    }
    else if (anim == backward_right_8_way_list[object_p->character_type])
    {
        speed = Set_Analogue_Walk_Speed(object_p, speed_list->backward_eight_way, 1);
    }
    else if (anim == forward_left_8_way_list[object_p->character_type])
    {
        speed = Set_Analogue_Walk_Speed(object_p, speed_list->forward_eight_way, 1);
    }
    else if (anim == backward_left_8_way_list[object_p->character_type])
    {
        speed = Set_Analogue_Walk_Speed(object_p, speed_list->backward_eight_way, 1);
    }

    return speed;
}

/*
================
navigation_choose_move

Starts what the arrows ask for, if the fighter is free to do it: movement 0 stand still, 1 walk, 2 run, 3 dash or step (to the side in
last_b_f_l_r_dir). An attack that waits in stored_animation goes first
================
*/
void navigation_choose_move(int i, G_Object_Type *object_p, int movement, int direction)
{
    button_node_tag *cnode_p;

    if (object_p->state & 0x1C00)
    {
        return;
    }

    cnode_p = object_p->stored_cnode_p;

    if (object_p->stored_animation_count && !object_p->animation_info.tween_f
            && ((object_p->break_out_f & 4)
                || (object_p->state == object_p->current_animation_state
                    && (!cnode_p || (anim_p_info[cnode_p->animation]->move_state & ~0x200) ==
                        (anim_p_info[object_p->animation_info.current_animation]->move_state & ~0x200)))))
    {
        default_end_anim(i, object_p);
        return;
    }

    switch (movement)
    {
    case 0:
        if (object_p->hard_line_f && object_p->current_move != RUN_MOVE)
        {
            break;
        }

        ClearHardLineInfo(object_p);

        if ((object_p->state & 0x8000000) || (object_p->state & STATE_ALTERNATE))
        {
            break;
        }

        if ((object_p->break_out_f & 4) && anim_p_info[object_p->animation_info.current_animation]->flip)
        {
            object_p->flipped_f = 1 - object_p->flipped_f;
        }

        if (object_p->break_out_f & 4)
        {
            set_to_hip_position(i);
            object_p->animation_info.tween_from_current = 3;
        }

        if (object_p->animation_info.current_animation != moves_to_anims[object_p->character_type][IDLE_MOVE] && !(object_p->state & 0x4000000)
                && !object_p->animation_info.tween_f && (object_p->state & STATE_STANDING)
                && object_p->animation_info.current_animation != moves_to_anims[object_p->character_type][SWITCH_STANCE_MOVE])
        {
            Set_Walk_Direction(object_p, -1);

            if (object_p->counter_count)
            {
                start_tween_move(i, IDLE_MOVE, 0, 30);
                object_p->block_counter_count = 15;
            }
            else
            {
                start_tween_move(i, IDLE_MOVE, 0, 10);
            }
        }

        break;

    case 3:
        if (object_p->state & STATE_ALTERNATE)
        {
            break;
        }

        if ((object_p->current_move == IDLE_MOVE || object_p->current_move == WALK_MOVE || object_p->current_move == BODGE_MOVE)
                && object_p->current_move != EVADE_MOVE)
        {
            object_p->time_of_last_endwalk = 0;

            if (anim_p_info[object_p->animation_info.current_animation]->flip)
            {
                object_p->flipped_f = 1 - object_p->flipped_f;
            }

            start_move(i, EVADE_MOVE);
            object_p->state |= 0x40;
            object_p->last_dash_yr = object_p->abs_walk_yr;

            // A quarter turn away from the other fighter
            object_p->initial_dash_yr = (int) (GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3) + 1024.0f);

            if (object_p->initial_dash_yr > 2048)
            {
                object_p->initial_dash_yr -= 4096;
            }

            if (object_p->initial_dash_yr < -2048)
            {
                object_p->initial_dash_yr += 4096;
            }

            Set_Walk_Direction(object_p, -1);

            switch (object_p->last_b_f_l_r_dir)
            {
            case 1:                             // backward
                if (object_p->animation_info.current_animation != nav_anim_lookup[i].dash_bk)
                {
                    start_animation(i, nav_anim_lookup[i].dash_bk);
                }

                break;

            case 2:                             // forward
                if (object_p->animation_info.current_animation != nav_anim_lookup[i].dash_ft)
                {
                    start_animation(i, nav_anim_lookup[i].dash_ft);
                }

                break;

            case 3:                             // left
                if (object_p->flipped_f)
                {
                    start_animation(i, nav_anim_lookup[i].step_rt);
                }
                else
                {
                    start_animation(i, nav_anim_lookup[i].step_lf);
                }

                object_p->dash_direction = 3;

                if (object_p->move_direction & 2)
                {
                    object_p->cIdle_Step_Direction = 2;
                }
                else
                {
                    object_p->cIdle_Step_Direction = 3;
                }

                break;

            case 4:                             // right
                if (object_p->flipped_f)
                {
                    start_animation(i, nav_anim_lookup[i].step_lf);
                }
                else
                {
                    start_animation(i, nav_anim_lookup[i].step_rt);
                }

                object_p->dash_direction = 4;

                if (object_p->move_direction & 2)
                {
                    object_p->cIdle_Step_Direction = 3;
                }
                else
                {
                    object_p->cIdle_Step_Direction = 2;
                }

                break;
            }
        }

        break;

    case 1:
        ClearHardLineInfo(object_p);

        if (object_p->state & STATE_ALTERNATE)
        {
            break;
        }

        if (object_p->current_move != WALK_MOVE && (object_p->state & STATE_CROUCHING) == 0 && !object_p->ending_combo_f)
        {
            start_move(i, WALK_MOVE);
            object_p->current_move2 = NULL_MOVE;
            object_p->walk_dir = -1;
        }

        if (object_p->current_move == WALK_MOVE && (object_p->state & STATE_CROUCHING) == 0)
        {
            int dir;

            dir = object_p->direction;
            object_p->state &= ~0x40;

            // The eight directions go round clockwise from forward; a mirrored fighter has left and right exchanged
            if (object_p->flipped_f)
            {
                dir -= 4;
                dir = -dir;
                dir += 4;
                dir &= 7;
            }

            if (object_p->move_direction & 1)
            {
                dir += 4;
                dir &= 7;
            }

            if (object_p->walk_dir != dir)
            {
                if (object_p->animation_info.tween_f)
                {
                    object_p->animation_info.tween_from_current = 5;
                }

                switch (dir)
                {
                case 0:
                    start_tween_animation(object_p->object_number - 1, nav_anim_lookup[i].walk_ft, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    break;

                case 1:
                    start_tween_animation(object_p->object_number - 1, nav_anim_lookup[i].walk_8_fr, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    break;

                case 2:
                    start_tween_animation(object_p->object_number - 1, nav_anim_lookup[i].walk_8_r, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    break;

                case 3:
                    start_tween_animation(object_p->object_number - 1, nav_anim_lookup[i].walk_8_br, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    break;

                case 4:
                    start_tween_animation(object_p->object_number - 1, nav_anim_lookup[i].walk_bk, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    break;

                case 5:
                    start_tween_animation(object_p->object_number - 1, nav_anim_lookup[i].walk_8_bl, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    break;

                case 6:
                    start_tween_animation(object_p->object_number - 1, nav_anim_lookup[i].walk_8_l, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    break;

                case 7:
                    start_tween_animation(object_p->object_number - 1, nav_anim_lookup[i].walk_8_fl, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    break;
                }

                Set_Walk_Direction(object_p, dir);
            }
        }

        break;

    case 2:
        if (object_p->state & STATE_ALTERNATE)
        {
            break;
        }

        if (object_p->current_move != RUN_MOVE && object_p->animation_info.tween_to_move != 3 && !object_p->ending_combo_f)
        {
            Set_Walk_Direction(object_p, -1);
            start_tween_move(object_p->object_number - 1, RUN_MOVE, 0, 6);
        }

        break;
    }
}

/*
================
Can_Turn

Returns 1 if the fighter is allowed to turn on the current animation frame,
or 0 when countering, locked, past the animation's turn frame, or in a non-turning state
================
*/
int Can_Turn(G_Object_Type *object_p)
{
    return !object_p->doing_counter_f &&
        !object_p->animation_info.locked &&
        !(anim_p_info[object_p->animation_info.current_animation]->move_state & 0x240) &&
        !(object_p->state & (STATE_LYING | 0x1000)) &&
        object_p->animation_info.frame < anim_p_info[object_p->animation_info.current_animation]->turn_frame &&
        (!(object_p->state & STATE_IN_AIR) || (object_p->state & 0x20));
}

/*
================
reset_initial_direction
================
*/
void reset_initial_direction(G_Object_Type *object_p, int direction)
{
    object_p->last_abs_dir = direction;
}

/*
================
add_combo_direction

Converts the directional bits of padd from screen-absolute to fighter-relative
when the fighter is facing the opposite direction
================
*/
unsigned int add_combo_direction(G_Object_Type *object_p, int padd)
{
    int dir;

    if (object_p->move_direction & 1)
    {
        dir = (padd >> 12) & 0xF;
        padd &= ~(SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft);
        padd |= button_dir_abs_to_rel[dir];
    }

    return padd;
}

/*
================
CalcFrameOffsetAdjust

Moves a fighter by as much as frame frame2 of anim2 stands away from the model's origin, so that he doesn't jump when his animation changes to it.
With a tween it is frame1 of anim1 that counts, and the tween starts from there
================
*/
void CalcFrameOffsetAdjust(int i, G_Object_Type *object_p, int anim1, int frame1, int anim2, int frame2, int tween)
{
    int x_val;
    int y_val;
    int z_val;
    int x_offset;
    int z_offset;
    int angle;

    if (anim_p_info[anim2]->world_anim)
    {
        return;
    }

    if (anim1 == object_p->alternate_stance)
    {
        return;
    }

    angle = (int) (object_p->yr + 1024.0f);

    if (angle > 2048)
    {
        angle -= 4096;
    }
    else if (angle < -2048)
    {
        angle += 4096;
    }

    if (tween)
    {
        tgtGet_Frame_Offsets((tgt_Object_Type *) object_p, anim1, frame1, &x_val, &y_val, &z_val);
        object_p->animation_info.tween_from_current = 0xC0;
    }
    else
    {
        tgtGet_Frame_Offsets((tgt_Object_Type *) object_p, anim2, frame2, &x_val, &y_val, &z_val);
    }

    x_offset = (int) ((z_val * rcos(angle) + x_val * rsin(angle)) / 4096.0f);
    z_offset = (int) ((x_val * rcos(angle) - z_val * rsin(angle)) / 4096.0f);

    tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][0], 0, 0, 0);
    tsobject.x += x_offset;
    tsobject.z += z_offset;

    tgtSet_Sub_Object_Position(object_p, &tsobject, body_part[i][0]);
}

/*
================
CheckForGunType

Forge's guns: an animation that chooses one stores it by the buttons of the node and shows its name on the screen, an animation that fires is replaced
by that of the stored gun. Returns the animation to play
================
*/
int CheckForGunType(G_Object_Type *object_p, button_node_tag *cnode_p, int anim)
{
    if (anim_p_info[anim]->forge_info & 1)
    {
        if (cnode_p->buttons == SCE_PADRleft)
        {
            func_00164A98(InGame_Text[145], callout_blue, object_p->object_number - 1);
            object_p->gun_anim = FORGE_L60_SPCL_ANIM;
        }
        else if (cnode_p->buttons == SCE_PADRup)
        {
            func_00164A98(InGame_Text[147], callout_blue, object_p->object_number - 1);
            object_p->gun_anim = FORGE_L61_SPCL_ANIM;
        }
        else if (cnode_p->buttons == SCE_PADRdown)
        {
            func_00164A98(InGame_Text[146], callout_blue, object_p->object_number - 1);
            object_p->gun_anim = FORGE_L62_SPCL_ANIM;
        }
        else if (cnode_p->buttons == SCE_PADRright)
        {
            func_00164A98(InGame_Text[148], callout_blue, object_p->object_number - 1);
            object_p->gun_anim = FORGE_L63_SPCL_ANIM;
        }
        else if (cnode_p->buttons == (SCE_PADRleft | SCE_PADRup))
        {
            func_00164A98(InGame_Text[149], callout_blue, object_p->object_number - 1);
            object_p->gun_anim = FORGE_L64_SPCL_ANIM;
        }
        else if (cnode_p->buttons == (SCE_PADRleft | SCE_PADRdown))
        {
            func_00164A98(InGame_Text[151], callout_blue, object_p->object_number - 1);
            object_p->gun_anim = FORGE_L65_SPCL_ANIM;
        }
        else if (cnode_p->buttons == (SCE_PADRdown | SCE_PADRright))
        {
            func_00164A98(InGame_Text[150], callout_blue, object_p->object_number - 1);
            object_p->gun_anim = FORGE_L66_SPCL_ANIM;
        }
        else if (cnode_p->buttons == (SCE_PADRup | SCE_PADRright))
        {
            func_00164A98(InGame_Text[152], callout_blue, object_p->object_number - 1);
            object_p->gun_anim = FORGE_L67_SPCL_ANIM;
        }
    }
    else if (anim_p_info[anim]->forge_info & 2)
    {
        anim = object_p->gun_anim;
    }

    return anim;
}

/*
================
playback_combo

Starts the next moves that do_combo has put into combo_store for this fighter, as soon as the running animation has come to their start frame. Pays
for super moves, and drops everything that waits when a condition of the move doesn't hold
================
*/
void playback_combo(int i, G_Object_Type *object_p)
{
    button_node_tag *cnode_p;
    int t;
    int new_anim;
    int iAdd_One_Tween_Step;

    cnode_p = combo_store[i][object_p->combo_ind_play];

    if (object_p->interrupt_jump_step)
    {
        return;
    }

    while (cnode_p)
    {
        int anim;

        // 5000 stands for any time after the attack that is running
        if (cnode_p->end_frame == 5000 && (object_p->current_move == ATTACK_MOVE || object_p->current_move == THROW_MOVE))
        {
            break;
        }

        if (object_p->button_play_count < cnode_p->start_frame)
        {
            break;
        }

        if (cnode_p->tween_steps)
        {
            object_p->button_play_count = cnode_p->cut_to_frame - (cnode_p->tween_steps - 2);
            object_p->button_match_count = cnode_p->cut_to_frame - (cnode_p->tween_steps - 2);
        }
        else
        {
            object_p->button_play_count = 0;
            object_p->button_match_count = 0;
        }

        object_p->combo_frames_to_do -= cnode_p->start_frame + cnode_p->tween_steps - cnode_p->cut_to_frame;

        anim = cnode_p->animation;
        PX_ASSERT(anim>-2, 4351);
        combo_store[i][object_p->combo_ind_play] = NULL;
        object_p->combo_record_ahead--;
        object_p->combo_ind_play++;

        if (object_p->combo_ind_play > 19)
        {
            object_p->combo_ind_play = 0;
        }

        if (!G_Practice_No_Play_f)
        {
            if ((cnode_p->flag & 0xA0) == 0xA0)
            {
                if (object_p->combo_last_hit_timer < 70 && object_p->last_was_blocked_count < 70)
                {
                    clear_buffered_moves(1 << i);
                    object_p->ending_combo_f = 1;
                    return;
                }
            }
            else
            {
                if ((cnode_p->flag & 0x20)
                        && (object_p->animation_info.current_animation != object_p->last_hit_animation || object_p->combo_last_hit_timer < 70))
                {
                    clear_buffered_moves(1 << i);
                    object_p->ending_combo_f = 1;
                    return;
                }

                if ((cnode_p->flag & 0x80) && object_p->last_was_blocked_count < 70)
                {
                    clear_buffered_moves(1 << i);
                    object_p->ending_combo_f = 1;
                    return;
                }
            }

            // The super meters that this move uses up
            if (cnode_p->flag & 0x800)
            {
                gSuperBar[i][0].state = 4;
                gSuperBar[i][0].counter = 20;
                object_p->super1 = 0;
                object_p->multi_hit_new_f = 1;
            }

            if (cnode_p->flag & 0x1000)
            {
                gSuperBar[i][1].state = 4;
                gSuperBar[i][1].counter = 20;
                object_p->super2 = 0;
                object_p->multi_hit_new_f = 1;
            }

            if (cnode_p->flag & 0x2000)
            {
                gSuperBar[i][2].state = 4;
                gSuperBar[i][2].counter = 20;
                gXMeter[i].action = 3;
                object_p->super3 = 0;
                object_p->multi_hit_new_f = 1;
            }

            if (cnode_p->flag & 0x4000)
            {
                gSuperBar[i][2].state = 4;
                gSuperBar[i][2].counter = 20;
                gXMeter[i].action = 3;
                object_p->super1 = 0;
                object_p->super2 = 0;
                object_p->super3 = 0;
                object_p->multi_hit_new_f = 1;
            }

            if ((cnode_p->flag & 0x8000) && object_p->smi_level < anim_p_info[anim]->smi_level)
            {
                clear_buffered_moves(1 << i);
                object_p->ending_combo_f = 1;
                return;
            }
        }

        t = 0;

        if (anim != -1)
        {
            new_anim = CheckForInteraction(object_p, anim);

            if (G_Objects[object_p->object_number ^ 3].current_move == RECOIL_MOVE && object_p->iAnimation_Combo_Counter && !object_p->break_out_f)
            {
                object_p->sCombo_Valid_f = 1;
            }

            if (!Check_Large_Rotation(object_p, anim, 0))
            {
                if (cnode_p->foot)
                {
                    t = cnode_p->foot;

                    if (t < 0)
                    {
                        set_foot_lock(object_p, -t - 1);
                        t = 1;
                    }
                    else
                    {
                        set_foot_lock(object_p, t - 1);
                        t = 0;
                    }
                }

                iAdd_One_Tween_Step = 0;
            }
            else
            {
                iAdd_One_Tween_Step = 1;
            }

            if (anim_p_info[anim]->flags & 1)
            {
                set_fly_attack(object_p, anim);
            }

            if (object_p->hard_line_f && !object_p->last_hard_line_f)
            {
                object_p->yr = object_p->hard_object_angle;
            }

            object_p->node_flip_f = cnode_p->flag & 1;

            if (new_anim != anim)
            {
                CalcFrameOffsetAdjust(i, object_p, object_p->animation_info.current_animation, object_p->animation_info.frame, new_anim, 0, 0);
                start_throw_or_tween_animation_immediately(i, new_anim, cnode_p->flag);
            }
            else
            {
                anim = CheckForGunType(object_p, cnode_p, anim);
                CalcFrameOffsetAdjust(i, object_p, object_p->animation_info.current_animation, object_p->animation_info.frame, anim,
                        cnode_p->cut_to_frame, cnode_p->tween_steps);
                start_throw_or_tween_animation(i, anim, cnode_p->cut_to_frame, cnode_p->tween_steps + iAdd_One_Tween_Step, cnode_p->flag);

                if (t)
                {
                    object_p->animation_info.tween_f = 2;
                }
            }
        }

        cnode_p = combo_store[i][object_p->combo_ind_play];
    }
}

/*
================
do_combo

Follows the fighter's buttons through the tree of his moves. A node that fits the buttons is put into combo_store for playback_combo, and the search
goes on below it with the next buttons; a wrong button starts the tree again at its root. The presses that decide about steps and dashes are timed
here, too
================
*/
void do_combo(int i, G_Object_Type *object_p, int padd)
{
    int changed_buttons;
    int found_possible_f;
    button_node_tag *cnode_p;
    int current_buttons;
    int tpad;
    int direction;
    int walk_flag;
    int fail;
    int move_set_f;
    bool bCrouch_State_f;
    int iDirections;                            // our name

    move_set_f = 0;
    bCrouch_State_f = 0;

    if (do_kill_f || (intro_f && params2.game_mode != GAME_MODE_ACADEMY && gRoundEnd.sequence != -1))
    {
        return;
    }

    // More than two directions at once can't be meant
    iDirections = 0;

    if (padd & SCE_PADLup)
    {
        iDirections++;
    }

    if (padd & SCE_PADLdown)
    {
        iDirections++;
    }

    if (padd & SCE_PADLleft)
    {
        iDirections++;
    }

    if (padd & SCE_PADLright)
    {
        iDirections++;
    }

    if (iDirections > 2)
    {
        padd &= ~(SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft);
    }

    if (!(object_p->state & STATE_IN_AIR) && object_p->current_button_node_p == Node_Types[object_p->character_type][3] && object_p->ending_combo_f)
    {
        set_high_low_state(object_p);
    }

    // R1 and R2 stand for two buttons at once
    if (padd & SCE_PADR1)
    {
        padd &= ~SCE_PADR1;
        padd |= SCE_PADRdown | SCE_PADRleft;
    }

    if (padd & SCE_PADR2)
    {
        padd &= ~SCE_PADR2;
        padd |= SCE_PADRup | SCE_PADRright;
    }

    walk_flag = 0;
    direction = -1;

    if (padd & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft))
    {
        if ((padd & (SCE_PADLdown | SCE_PADLleft)) == (SCE_PADLdown | SCE_PADLleft))
        {
            walk_flag = 1;
            direction = 3;
        }
        else if ((padd & (SCE_PADLright | SCE_PADLdown)) == (SCE_PADLright | SCE_PADLdown))
        {
            walk_flag = 1;
            direction = 1;
        }
        else if ((padd & (SCE_PADLup | SCE_PADLleft)) == (SCE_PADLup | SCE_PADLleft))
        {
            walk_flag = 1;
            direction = 5;
        }
        else if ((padd & (SCE_PADLup | SCE_PADLright)) == (SCE_PADLup | SCE_PADLright))
        {
            walk_flag = 1;
            direction = 7;
        }
        else if (padd & SCE_PADLup)
        {
            walk_flag = 1;
            direction = 6;
        }
        else if (padd & SCE_PADLdown)
        {
            walk_flag = 1;
            direction = 2;
        }
        else if (padd & SCE_PADLleft)
        {
            walk_flag = 1;
            direction = 4;
        }
        else if (padd & SCE_PADLright)
        {
            walk_flag = 1;
            direction = 0;
        }
    }

    if (!walk_flag)
    {
        if (object_p->last_all_buttons & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft))
        {
            object_p->time_of_last_endwalk = g_game_frame_count;
        }

        if (padd & ~object_p->last_all_buttons)
        {
            if (!(object_p->last_all_buttons & (SCE_PADLup | SCE_PADLdown)))
            {
                object_p->time_of_last_nonwalk = object_p->time_of_nonwalk;
                object_p->time_of_nonwalk = g_game_frame_count;
            }

            if (!(object_p->last_all_buttons & joy_toggle))
            {
                object_p->time_of_last_toggle = object_p->time_of_toggle;
                object_p->time_of_toggle = g_game_frame_count;
            }
        }
    }
    else
    {
        if (object_p->movement_state == 17 || object_p->movement_state == 18)
        {
            // guess: nothing is left of what was done here. The two assignments, which nobody reads, stand for it
            walk_flag = 0;
        }
        else
        {
            fail = 0;
        }

        if (!(object_p->last_all_buttons & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft)))
        {
            object_p->time_of_previous_walk = object_p->time_of_last_walk;
            object_p->time_of_last_walk = g_game_frame_count;

            if (object_p->last_b_f_l_r_dir == 2)
            {
                object_p->time_of_last_forward = object_p->time_of_forward;
                object_p->time_of_forward = loop;
            }
        }
    }

    object_p->last_all_buttons = padd;

    if (object_p->break_out_f & 1)
    {
        int temp_padd;

        temp_padd = padd;

        if (object_p->state & STATE_CROUCHING)
        {
            temp_padd &= ~(SCE_PADLright | SCE_PADLdown | SCE_PADLleft);
        }

        if (temp_padd || (object_p->stored_animation && object_p->stored_animation_count))
        {
            object_p->current_move = IDLE_MOVE;
            object_p->break_out_f &= ~1;
            object_p->break_out_f |= 4;

            if (object_p->alternate_idle_change)
            {
                start_animation(object_p->object_number - 1, moves_to_anims[object_p->character_type][IDLE_MOVE]);
                set_to_hip_position(i);
            }
        }
    }

    if (object_p->stored_animation && !G_Practice_No_Play_f)
    {
        if (object_p->stored_cnode_p->buttons == padd)
        {
            object_p->stored_animation_count = G_Flags2.buffer_amount;
        }

        playback_combo(i, object_p);
        return;
    }

    if (!object_p->current_buttons_level)
    {
        reset_initial_direction(object_p, direction);
    }

    tpad = add_combo_direction(object_p, padd);

    if (!object_p->current_button_node_p)
    {
        set_high_low_state(object_p);
    }

    changed_buttons = object_p->last_buttons ^ tpad;

    // Practice shows the buttons that were pressed
    if (((params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE) && i == human_player - 1 && !G_Practice_No_Play_f)
            || (G_Flags2.pad_info & object_p->object_number))
    {
        if (changed_buttons & tpad)
        {
            if (button_store_f)
            {
                if (bad_button_index != 100)
                {
                    bad_button_index = 100;
                }

                Practice_Move_Num = 0;
                button_store_f = 0;
            }

            button_store[button_store_ind] = padd;

            if (button_store_ind == 0 && (object_p->state & STATE_CROUCHING))
            {
                button_store[0] |= joy_crouch;
            }

            if (button_store_ind < 34)
            {
                button_store_ind++;
            }
        }
    }

    object_p->last_abs_buttons = padd;

    if (object_p->current_buttons_level <= 0)
    {
        changed_buttons |= tpad & (SCE_PADLright | SCE_PADLdown | SCE_PADLleft);
    }

    object_p->changed_buttons = changed_buttons;

    if (object_p->current_buttons_level == 0)
    {
        object_p->current_buttons_down = tpad & changed_buttons;
        object_p->current_buttons_up = 0;
        object_p->current_buttons_still = 0;
        object_p->last_buttons = tpad;
        object_p->button_match_count = 0;
    }
    else
    {
        object_p->current_buttons_down = tpad & changed_buttons;
        object_p->current_buttons_up = changed_buttons & ~tpad;
        object_p->current_buttons_still &= tpad;
        object_p->last_buttons = tpad;
    }

    cnode_p = object_p->current_button_node_p;
    found_possible_f = 0;
    current_buttons = object_p->current_buttons_down;

    if (object_p->object_number == 1)
    {
        tsobject.x = 0.0f;
    }

    do
    {
        int anim;

        // With L1 the buttons fill the super meters
        if ((padd & SCE_PADL1) && object_p->human_f)
        {
            break;
        }

        tpad &= ~joy_toggle;
        padd &= ~joy_toggle;

        if (object_p->current_move == ATTACK_MOVE)
        {
            tpad &= ~SCE_PADLup;
            padd &= ~SCE_PADLup;
        }

        if (bCrouch_State_f == 1)
        {
            tpad &= ~SCE_PADLdown;
            padd &= ~SCE_PADLdown;
            object_p->padd &= ~SCE_PADLdown;
            bCrouch_State_f = 0;
        }

        if (object_p->current_buttons_level == 1)
        {
            button_node_tag *cnode_parent_p;

            if (cnode_p->parent_p)
            {
                cnode_parent_p = &Node_Types[object_p->character_type][0][cnode_p->parent_p - 1];

                if (cnode_parent_p->end_frame >= 1000)
                {
                    if (object_p->padd)
                    {
                        object_p->node_hold_f = 1;
                    }
                    else if (object_p->node_hold_f)
                    {
                        object_p->button_match_count = 0;
                        object_p->node_hold_f = 0;
                    }
                }
            }
            else
            {
                object_p->node_hold_f = 0;
            }
        }
        else
        {
            object_p->node_hold_f = 0;
        }

        if (object_p->button_match_count < cnode_p->end_frame || object_p->combo_record_ahead)
        {
            if (!(current_buttons & ~cnode_p->ignore_buttons))
            {
                found_possible_f = 1;
            }

            if ((cnode_p->buttons & 0xFFFF) == (tpad & changed_buttons & ~cnode_p->ignore_buttons)
                    && ((cnode_p->buttons >> 16) & tpad) == (cnode_p->buttons >> 16) && !(cnode_p->release_buttons & tpad)
                    && cnode_p->animation != -1)
            {
                if ((anim_p_info[cnode_p->animation]->move_state & 1) && !object_p->sAnim_Combo_Level && (object_p->padd & joy_toggle))
                {
                    bCrouch_State_f = 1;
                }

                object_p->sAnim_Combo_Level++;
            }

            if ((cnode_p->buttons & 0xFFFF) == (tpad & changed_buttons & ~cnode_p->ignore_buttons)
                    && ((cnode_p->buttons >> 16) & tpad) == (cnode_p->buttons >> 16) && !(cnode_p->release_buttons & tpad) && !bCrouch_State_f)
            {
                fail = 0;

                // Super moves need their meter full
                if (!G_Practice_No_Play_f)
                {
                    if (cnode_p->flag & 0x800)
                    {
                        fail++;

                        if (object_p->super1 == 0x1400 && !object_p->sSuper_Lock_Timer)
                        {
                            fail--;
                        }
                    }

                    if (cnode_p->flag & 0x1000)
                    {
                        fail++;

                        if (object_p->super2 == 0x1E00 && !object_p->sSuper_Lock_Timer)
                        {
                            fail--;
                        }
                    }

                    if (cnode_p->flag & 0x2000)
                    {
                        fail++;

                        if (object_p->super3 == 0x2800 && !object_p->sSuper_Lock_Timer)
                        {
                            fail--;
                        }
                    }

                    if (cnode_p->flag & 0x4000)
                    {
                        fail++;

                        if (object_p->super1 == 0x1400 && object_p->super2 == 0x1E00 && object_p->super3 == 0x2800 && !object_p->sSuper_Lock_Timer)
                        {
                            fail--;
                        }
                    }

                    if (func_001F1A68(object_p, cnode_p->animation))
                    {
                        fail++;
                    }
                }

                if (!fail)
                {
                    found_possible_f = 1;
                    object_p->button_match_count = 0;

                    if (!object_p->ending_combo_f)
                    {
                        PX_ASSERT(cnode_p->animation>-2, 5579);
                        combo_store[i][object_p->combo_ind_record] = cnode_p;
                        object_p->combo_frames_to_do += cnode_p->start_frame + cnode_p->tween_steps - cnode_p->cut_to_frame;
                        object_p->combo_record_ahead++;
                        object_p->combo_ind_record++;

                        if (object_p->combo_ind_record > 19)
                        {
                            object_p->combo_ind_record = 0;
                        }

                        combo_store[i][object_p->combo_ind_record] = NULL;
                        move_set_f = 1;
                    }

                    if (cnode_p->child_p)
                    {
                        object_p->current_button_node_p = cnode_p->child_p;
                        object_p->current_buttons_level++;
                    }
                    else
                    {
                        if (object_p->state == 0x400)
                        {
                            object_p->state = STATE_CROUCHING;
                        }

                        if (object_p->state == 0x800)
                        {
                            object_p->state = STATE_STANDING;
                        }

                        set_high_low_state(object_p);
                    }

                    object_p->current_buttons_still |= object_p->current_buttons_down;
                    object_p->current_buttons_down = 0;
                    object_p->current_buttons_up = 0;

                    anim = cnode_p->animation;

                    if (!G_Practice_No_Play_f && object_p->ending_combo_f && anim != -1 && !move_set_f)
                    {
                        object_p->stored_animation = CheckForGunType(object_p, cnode_p, anim);
                        object_p->stored_node_p = object_p->current_button_node_p;
                        object_p->stored_cnode_p = cnode_p;
                        object_p->stored_node_level = object_p->current_buttons_level;
                        object_p->stored_animation_count = G_Flags2.buffer_amount;
                        object_p->stored_state = object_p->state;
                        object_p->stored_last_buttons = object_p->last_buttons;
                        set_high_low_state(object_p);
                        break;
                    }

                    if (!cnode_p->child_p)
                    {
                        object_p->ending_combo_f = 1;
                    }

                    break;
                }
            }
        }

        cnode_p = cnode_p->sibling_p;

        // No node fits: once more from the root
        if ((!cnode_p && !found_possible_f && object_p->current_buttons_level) || bCrouch_State_f == 1)
        {
            if (!G_Practice_No_Play_f && i == human_player - 1)
            {
                Practice_Move_Num = 0;

                if (bad_button_index == 100 && padd)
                {
                    bad_button_index = button_store_ind;
                    bad_button_count = 90;
                    bad_button = padd;
                }
            }

            set_high_low_state(object_p);
            object_p->button_match_count = 0;
            object_p->current_buttons_still = 0;

            if (object_p->current_move == ATTACK_MOVE || object_p->current_move == THROW_MOVE)
            {
                object_p->ending_combo_f = 1;
            }

            current_buttons = object_p->current_buttons_down;
            changed_buttons = current_buttons;
            cnode_p = object_p->current_button_node_p;
        }
    }
    while (cnode_p);

    if (!found_possible_f)
    {
        if (i == human_player - 1)
        {
            Practice_Move_Num = 0;

            if (bad_button_index == 100 && padd)
            {
                bad_button_index = button_store_ind;
                bad_button_count = 90;
                bad_button = padd;
            }
        }

        set_high_low_state(object_p);
        object_p->button_match_count = 0;
        object_p->current_buttons_still = 0;

        if (object_p->current_move == ATTACK_MOVE || object_p->current_move == THROW_MOVE)
        {
            object_p->ending_combo_f = 1;
        }
    }
}

/*
================
uncrouch

Returns a crouching fighter to the standing idle pose when the current animation allows it and no block, counter or tween holds them down.
Clears the crouching state flags back to standing
================
*/
void uncrouch(int i, G_Object_Type *object_p)
{
    if ((anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_CROUCHING)
            && (object_p->current_move == CROUCH_MOVE || object_p->current_move == BLOCK_MOVE)
            && object_p->stored_animation == 0
            && object_p->counter_count == 0 && object_p->after_counter_count == 0
            && object_p->animation_info.tween_f == 0
            && object_p->blocking_count == 0)
    {
        start_tween_move(i, IDLE_MOVE, 0, 8);
        object_p->current_move = IDLE_MOVE;
    }

    if (object_p->state == STATE_CROUCHING || object_p->state == 0x400)
    {
        object_p->state = STATE_STANDING;
    }
}

/*
================
try_crouch

Makes the fighter crouch if he is free to: standing, walking, dashing, running, blocking without a block to hold, or at the breakout point of a low
attack
================
*/
void try_crouch(int i, G_Object_Type *object_p)
{
    if ((object_p->state & STATE_IN_AIR) || (object_p->state & STATE_LYING) || object_p->movement_state == 18 || object_p->movement_state == 17
            || object_p->movement_state == 2 || object_p->movement_state == 15 || object_p->movement_state == 11 || (object_p->padd & joy_toggle))
    {
        return;
    }

    if ((object_p->current_move == IDLE_MOVE || object_p->current_move == WALK_MOVE || object_p->current_move == EVADE_MOVE
                || object_p->current_move == RUN_MOVE
                || (object_p->current_move == BLOCK_MOVE && !object_p->blocking_count && !(object_p->state & STATE_CROUCHING))
                || (object_p->current_move == ATTACK_MOVE && (object_p->break_out_f & 1)
                    && (anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_CROUCHING) == 0))
            && !object_p->stored_animation)
    {
        if ((params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE) && i == human_player - 1 && !G_Practice_No_Play_f)
        {
            if (button_store_f)
            {
                button_store_ind = 0;
                bad_button_index = 100;
                Practice_Move_Num = 0;
            }

            button_store_f = 0;
        }

        if (object_p->state != STATE_CROUCHING && object_p->state != 0x400)
        {
            object_p->state = STATE_CROUCHING;
            object_p->last_tocrouch_time = loop;
        }

        object_p->state = STATE_CROUCHING;
        object_p->animation_info.tween_from_current = 0;

        if (object_p->current_move == ATTACK_MOVE && (object_p->break_out_f & 1) && !(object_p->break_out_f & 2))
        {
            set_to_hip_position(i);
            object_p->animation_info.tween_from_current = 3;

            if (anim_p_info[object_p->animation_info.current_animation]->flip)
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
        }

        if (!object_p->animation_info.tween_f
                || (object_p->animation_info.tween_to_move != BLOCK_PRE_HIGH_MOVE && object_p->animation_info.tween_to_move != ATTACK_MOVE))
        {
            if (object_p->character_type == 1)
            {
                start_tween_move(i, CROUCH_MOVE, 0, 6);
            }
            else
            {
                start_tween_move(i, CROUCH_MOVE, 0, 8);
            }
        }

        object_p->current_move = CROUCH_MOVE;
    }
    else if (object_p->state != STATE_CROUCHING && object_p->state != 0x400 && !(object_p->state & STATE_STUNNED))
    {
        object_p->last_tocrouch_time = loop;
        object_p->state = STATE_CROUCHING;
    }
}

/*
================
check_crouch

Handles crouch input for a fighter, forcing crouch during test state 1, standing back up when crouch is released and starting a crouch when
held and no state flag or counter prevents it
================
*/
void check_crouch(int i, G_Object_Type *object_p, int padd)
{
    if (object_p->test_state == 1)
    {
        padd = joy_crouch;
        object_p->padd = padd;
    }

    if (!(padd & joy_crouch) && !(object_p->state & 0x1000))
    {
        uncrouch(i, object_p);
    }

    if ((object_p->state & 0x1000) || (object_p->state & STATE_ALTERNATE1) || (object_p->state & STATE_ALTERNATE2))
    {
        return;
    }

    if ((padd & joy_crouch) && object_p->counter_count == 0 && object_p->after_counter_count == 0)
    {
        try_crouch(i, object_p);
    }
}

/*
================
ClearHardLineInfo

Clears the fighter's current and previous hard-line movement flags
================
*/
void ClearHardLineInfo(G_Object_Type *object_p)
{
    object_p->hard_line_f = 0;
    object_p->last_hard_line_f = 0;
}

/*
================
GetFaceCharacterAngle

Returns the angle, from -2048 to 2048, at which fighter charac faces fighter opponent (both numbers from 1 on), measured from pelvis to pelvis. A
fighter who is held on a fixed line, or stands still in front of one who is, has the angle of that line
================
*/
float GetFaceCharacterAngle(int charac, int opponent)
{
    float x1;
    float x2;
    float z1;
    float z2;
    float ang;
    float fDistance;
    GS_Object_Type pelvis_info;

    if (G_Objects[charac].hard_line_f && G_Objects[charac].last_hard_line_f)
    {
        ang = G_Objects[charac].hard_object_angle;
    }
    else if (G_Objects[charac].current_move != WALK_MOVE && G_Objects[charac].current_move != EVADE_MOVE
            && G_Objects[charac].current_move != ATTACK_MOVE && G_Objects[opponent].hard_line_f && G_Objects[opponent].last_hard_line_f)
    {
        ang = G_Objects[opponent].hard_object_angle;
        ang += 2048.0f;
    }
    else
    {
        tgtGet_Sub_Object_Position(&G_Objects[charac], &pelvis_info, body_part[charac - 1][0], 0, 0, 0);

        // The pelvis only counts when it is far away from where the fighter stands
        fDistance = fabsf(Distance_2D(G_Objects[charac].x, G_Objects[charac].z, pelvis_info.x, pelvis_info.z));

        if (fDistance < 400.0f)
        {
            x1 = G_Objects[charac].x;
            z1 = G_Objects[charac].z;
        }
        else
        {
            x1 = pelvis_info.x;
            z1 = pelvis_info.z;
        }

        tgtGet_Sub_Object_Position(&G_Objects[opponent], &pelvis_info, body_part[opponent - 1][0], 0, 0, 0);
        fDistance = fabsf(Distance_2D(G_Objects[opponent].x, G_Objects[opponent].z, pelvis_info.x, pelvis_info.z));

        if (fDistance < 400.0f)
        {
            x2 = G_Objects[opponent].x;
            z2 = G_Objects[opponent].z;
        }
        else
        {
            x2 = pelvis_info.x;
            z2 = pelvis_info.z;
        }

        ang = ratan2(x1 - x2, z1 - z2);
    }

    if (ang > 2048.0f)
    {
        ang -= 4096.0f;
    }
    else if (ang < -2048.0f)
    {
        ang += 4096.0f;
    }

    return ang;
}

/*
================
GetOpponentDirection

Returns the direction from fighter opponent to fighter charac (both numbers from 1 on), from -2048 to 2048, measured from pelvis to pelvis
================
*/
float GetOpponentDirection(int charac, int opponent)
{
    float x1;
    float x2;
    float z1;
    float z2;
    float ang;
    int pelvis;                                 // our name
    GS_Object_Type pelvis_info;

    pelvis = body_part[charac - 1][0];
    tgtGet_Sub_Object_Position(&G_Objects[charac], &pelvis_info, pelvis, 0, 0, 0);
    x1 = pelvis_info.x;
    z1 = pelvis_info.z;

    pelvis = body_part[opponent - 1][0];
    tgtGet_Sub_Object_Position(&G_Objects[opponent], &pelvis_info, pelvis, 0, 0, 0);
    x2 = pelvis_info.x;
    z2 = pelvis_info.z;

    ang = ratan2(x1 - x2, z1 - z2);

    if (ang > 2048.0f)
    {
        ang -= 4096.0f;
    }
    else if (ang < -2048.0f)
    {
        ang += 4096.0f;
    }

    return ang;
}

/*
================
CalculateSeperation

Returns the horizontal distance between the two fighters' pelvis positions after shifting the first fighter by dx and dz. Uses the shared
sub_object and sub_object2 scratch objects
================
*/
float CalculateSeperation(G_Object_Type *charac, G_Object_Type *opponent, float dx, float dz)
{
    tgtGet_Sub_Object_Position(charac, &sub_object, body_part[charac->object_number - 1][0], 0, 0, 0);

    tgtGet_Sub_Object_Position(opponent, &sub_object2, body_part[opponent->object_number - 1][0], 0, 0, 0);

    return NewDistance_2D(sub_object.x + dx, sub_object.z + dz, sub_object2.x, sub_object2.z);
}

/*
================
CheckCharacterSeperation

Applies a proposed horizontal step (dx, dz) to charac unless it would push the two fighters further apart than seperation while neither is in
a transition; when a run is stopped this way, clears movement_state and enables slow turning
================
*/
void CheckCharacterSeperation(G_Object_Type *charac, G_Object_Type *opponent, float seperation, float dx, float dz)
{
    if (CalculateSeperation(charac, opponent, dx, dz) > seperation
            && charac->transition_time == 0 && opponent->transition_time == 0)
    {
        if (charac->current_move == RUN_MOVE)
        {
            charac->movement_state = 0;
            charac->slow_turn_f = 1;
        }
    }
    else
    {
        charac->x += dx;
        charac->z += dz;
    }
}

/*
================
ReverseControls

Returns padd with the four directional buttons inverted (left with right, up with down) and all other bits unchanged
================
*/
int ReverseControls(int padd)
{
    int tpad;

    tpad = padd;
    padd &= ~(SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft);

    if (tpad & SCE_PADLright)
    {
        padd |= SCE_PADLleft;
    }

    if (tpad & SCE_PADLleft)
    {
        padd |= SCE_PADLright;
    }

    if (tpad & SCE_PADLdown)
    {
        padd |= SCE_PADLup;
    }

    if (tpad & SCE_PADLup)
    {
        padd |= SCE_PADLdown;
    }

    return padd;
}

/*
================
FlyingMovement

Moves a fighter who flies in one of the eight directions of dir: straight on towards or away from the other fighter, else round him on a circle, whose
radius slowly changes with the direction. dir -1 is none of them, and draws the circle in
================
*/
void FlyingMovement(G_Object_Type *object_p, int anim, NAVANIMS *nav_anims, int dir)
{
    pxVec4f dist_vec;
    float vx;
    float vz;
    float yr;
    float dist;
    float rot;
    float speed;
    float spiral;

    speed = Get_Speed(object_p, anim);

    if (dir == 0 || dir == 4)
    {
        if (dir == 4)
        {
            speed = -speed;
        }

        yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3) + 1024.0f;

        if (yr > 2048.0f)
        {
            yr -= 4096.0f;
        }

        if (yr < -2048.0f)
        {
            yr += 4096.0f;
        }

        vx = speed * rcos(yr) / 4096.0f;
        vz = -(speed * rsin(yr) / 4096.0f);
    }
    else
    {
        tgtGet_Sub_Object_Position(object_p, &sub_object, body_part[object_p->object_number - 1][0], 0, 0, 0);

        tgtGet_Sub_Object_Position(&G_Objects[object_p->object_number ^ 3], &sub_object2, body_part[(object_p->object_number ^ 3) - 1][0], 0, 0, 0);

        pxMath_SetFVector(dist_vec, sub_object.x - sub_object2.x, 0.0f, sub_object.z - sub_object2.z, 0.0f);
        dist = sqrtf(dist_vec[0] * dist_vec[0] + dist_vec[2] * dist_vec[2]);

        if (dir == -1)
        {
            spiral = -12.0f;
        }
        else
        {
            switch (dir)
            {
            case 2:
                spiral = -6.0f;
                break;

            case 3:
            case 5:
                spiral = 4.0f;
                break;

            case 6:
                spiral = -4.0f;
                break;

            case 1:
            case 7:
                spiral = -12.0f;
                break;
            }
        }

        dist += spiral;

        if (dist < collision_range[G_Objects[object_p->object_number ^ 3].character_type] + g_Merged_Collision_Offset)
        {
            dist = (float) collision_range[G_Objects[object_p->object_number ^ 3].character_type] + (float) g_Merged_Collision_Offset;
        }

        rot = ratan2(dist_vec[2], dist_vec[0]);
        pxMath_SetFVector(dist_vec, rcos(rot) * dist / 4096.0f, 0.0f, rsin(rot) * dist / 4096.0f, 0.0f);

        // The angle that the speed is worth on this circle, in radians
        rot = ratan2(speed * 0.5f, dist) * 6.28318548f / 4096.0f;
        rot *= 2.0f;

        if (object_p->state & 0x400000)
        {
            if (anim != nav_anims->step_lf)
            {
                rot = -rot;
            }
        }
        else if (object_p->state & 0x800000)
        {
            if (anim != nav_anims->step_lf)
            {
                rot = -rot;
            }
        }
        else if ((object_p->move_direction & 1) || (object_p->move_direction & 2))
        {
            if (dir < 4)
            {
                rot = -rot;
            }
        }

        Rotate2DCoords(rot, dist_vec, dist_vec);
        vx = dist_vec[0] + sub_object2.x - sub_object.x;
        vz = dist_vec[2] + sub_object2.z - sub_object.z;

        object_p->yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);
        object_p->slow_turn_f = 0;
        G_Objects[object_p->object_number ^ 3].slow_turn_f = 0;
    }

    CheckCharacterSeperation(object_p, &G_Objects[object_p->object_number ^ 3], character_seperation, vx, vz);
}

/*
================
Control

The controls of both fighters for one frame: counts all their timers down, reads their pads (or the computer's), turns the arrows into directions,
looks for moves among the buttons, turns the fighters to each other, decides about standing, walking, running and dashing, and moves them by it.
flag[] says for each fighter whether he is left out of the step that comes next
================
*/
void Control()
{
    int i;
    int padd;
    float speed;
    int walk_flag;
    float vx;
    float vz;
    float vxt;
    float nearest_dist;
    int nearest_player;
    int yr;
    G_Object_Type *object_p;
    int direction;
    int fx;
    int fz;
    int movement;
    int flag[4];
    int dtap;
    int iSeperation;

    iSeperation = abs((int) Distance_2D(G_Objects[1].x, G_Objects[1].z, G_Objects[2].x, G_Objects[2].z));
    G_Objects[1].iCurrent_Character_Seperation = iSeperation;
    G_Objects[2].iCurrent_Character_Seperation = iSeperation;
    func_001F0528();

    if (G_Transition_f || G_Free_Camera == 1 || gRoundEnd.step)
    {
        return;
    }

    object_p = &G_Objects[1];
    Press_Start_To_Join(0);
    Update_Joysticks(8);

    // The timers
    if (!slomo_f || !Global_Half_Frame)
    {
        for (i = 0; i < MAX_PLAYERS; i++, object_p++)
        {
            if (object_p->slide_delay)
            {
                object_p->slide_delay--;
            }

            if (object_p->fall_delay)
            {
                object_p->fall_delay--;
            }

            if (object_p->sDash_Delay)
            {
                object_p->sDash_Delay--;
            }

            object_p->last_hit_count++;
            object_p->last_hit_opp_count++;

            if (object_p->energy_meter < object_p->recoverable_meter && gRoundEnd.sequence == -1 && object_p->current_move != RECOIL_MOVE
                    && object_p->current_move != FALL_MOVE && object_p->current_move != BLOCK_MOVE && object_p->thrower == -1)
            {
                if (!object_p->energy_loss_count)
                {
                    object_p->energy_meter += 5;
                }
                else
                {
                    object_p->energy_loss_count--;
                }

                if (object_p->energy_meter > object_p->recoverable_meter)
                {
                    object_p->energy_meter = object_p->recoverable_meter;
                }
            }

            if (object_p->ai_chase_count)
            {
                object_p->ai_chase_count--;
            }

            if (object_p->started_ai_combo_count)
            {
                object_p->started_ai_combo_count--;
            }

            if (object_p->gambit_staff_charge_count)
            {
                object_p->gambit_staff_charge_count--;
            }

            if (object_p->remulti_delay_storm)
            {
                object_p->remulti_delay_storm--;
            }

            if (object_p->powered_up_count)
            {
                object_p->powered_up_count--;
            }

            if (object_p->last_was_blocked_count)
            {
                object_p->last_was_blocked_count--;
            }

            if (object_p->hit_attacker_count)
            {
                object_p->hit_attacker_count--;
            }

            if (object_p->ground_from_fall_count)
            {
                object_p->ground_from_fall_count--;
            }

            if (object_p->last_wall_hit_count)
            {
                object_p->last_wall_hit_count--;
            }

            if (object_p->blocking_to_throw_count)
            {
                object_p->blocking_to_throw_count--;
            }

            if (object_p->blocking_count)
            {
                object_p->blocking_count--;
            }

            if (object_p->attack_to_block_delay)
            {
                object_p->attack_to_block_delay--;
            }

            if (object_p->current_move == ATTACK_MOVE)
            {
                if (object_p->animation_info.frame < anim_p_info[object_p->animation_info.current_animation]->hit_on_frame + 4)
                {
                    object_p->counterhitable = 1;
                }
                else
                {
                    object_p->counterhitable = 0;
                }
            }

            if (object_p->tech_roll < 0)
            {
                object_p->tech_roll++;
            }

            if (object_p->ai_crouch_debounce)
            {
                object_p->ai_crouch_debounce--;
            }

            if (object_p->delay_to_ground2)
            {
                object_p->delay_to_ground2--;
            }

            if (object_p->down_time && object_p->current_move == LIE_MOVE)
            {
                object_p->down_time--;
            }

            if (object_p->reverse_controls_count)
            {
                object_p->reverse_controls_count--;
            }

            if (object_p->end_counters_count)
            {
                object_p->end_counters_count--;
            }

            if (object_p->last_success_counter)
            {
                object_p->last_success_counter--;
            }

            if (object_p->block_counter_count)
            {
                object_p->block_counter_count--;
            }

            if (object_p->after_counter_count)
            {
                object_p->after_counter_count--;
            }

            if (object_p->counter_count)
            {
                object_p->counter_count--;

                if (!object_p->counter_count)
                {
                    object_p->after_counter_count = 7;
                }
            }

            if (!object_p->counter_count)
            {
                object_p->counter_f = 0;
            }

            if (object_p->invunerable_count)
            {
                object_p->invunerable_count--;
            }

            if (object_p->last_nearest_player == -1 || !G_Objects[object_p->last_nearest_player + 1].hold_frame_cnt)
            {
                if (G_Objects[1].animation_info.current_animation != SHARED_SA90_AIR_ANIM
                        && G_Objects[2].animation_info.current_animation != SHARED_SA90_AIR_ANIM
                        && G_Objects[1].current_move != THROW_MOVE && G_Objects[2].current_move != THROW_MOVE && !G_Transition_f)
                {
                    if (object_p->combo_hits_timer)
                    {
                        object_p->combo_hits_timer--;
                    }

                    if (object_p->combo_last_hit_timer)
                    {
                        object_p->combo_last_hit_timer--;
                    }
                }
            }

            if (object_p->ai_retreat_delay && object_p->current_move == IDLE_MOVE)
            {
                object_p->ai_retreat_delay--;
            }

            if (object_p->old_hit_height_count)
            {
                object_p->old_hit_height_count--;

                if (object_p->old_hit_height_count == 0)
                {
                    object_p->old_hit_height = 0;
                }
            }

            if (object_p->stored_animation_count)
            {
                object_p->stored_animation_count--;

                if (object_p->stored_animation_count == 0)
                {
                    object_p->stored_animation = 0;
                    set_high_low_state(object_p);
                }
            }
        }
    }

    // Who takes part
    for (object_p = &G_Objects[1], i = 0; i < MAX_PLAYERS; i++, object_p++)
    {
        int iJust_Landed_f;

        flag[i] = 1;

        if (!(G_Objects[object_p->object_number ^ 3].state & STATE_IN_AIR) || object_p->iCurrent_Character_Seperation > 400)
        {
            object_p->sTurn_To_Face_f = 1;
        }
        else
        {
            object_p->sTurn_To_Face_f = 0;
        }

        Process_Stun_Reaction(STUN_CLEAR_STATE, i, 1 - i, 0);

        if (object_p->current_move != ATTACK_MOVE)
        {
            object_p->iAnimation_Combo_Counter = 0;
        }

        iJust_Landed_f = 0;

        if (g_game_frame_count - object_p->last_land_time < 30 && G_Objects[object_p->object_number ^ 3].current_move == RECOIL_MOVE)
        {
            iJust_Landed_f = 1;
        }

        if (object_p->sFirst_Hit_Of_Attack_f || object_p->sCombo_Valid_f || G_Objects[object_p->object_number ^ 3].uninteruptable_f == 4
                || G_Objects[object_p->object_number ^ 3].uninteruptable_f == 1
                || (G_Objects[object_p->object_number ^ 3].state & STATE_STUNNED) || object_p->current_move == THROW_MOVE
                || G_Objects[object_p->object_number ^ 3].current_move == THROW_MOVE || iJust_Landed_f)
        {
            G_Objects[object_p->object_number ^ 3].sStop_Infinite_f = 1;
        }
        else
        {
            G_Objects[object_p->object_number ^ 3].sStop_Infinite_f = 0;
        }

        if (!object_p->combo_hits
                || ((object_p->state & STATE_STANDING) && (G_Objects[object_p->object_number ^ 3].state & STATE_STANDING)))
        {
            object_p->air_seek_f = 0;
        }

        if (!object_p->combo_hits_timer)
        {
            int c;

            object_p->combo_hits = 0;
            object_p->multi_hits = 0;
            object_p->multi_hit_anims = 0;

            for (c = 0; c < 5; c++)
            {
                object_p->class_info[c] = 0;
            }

            object_p->override_max_f = 0;

            if (object_p->current_move != THROW_MOVE)
            {
                hit_total[i] = 0;
            }
        }

        if (killer_pause_count && i == Killer)
        {
            continue;
        }

        if (victims_pause_count && i != Killer)
        {
            continue;
        }

        if (object_p->dead_f || object_p->dying_f)
        {
            continue;
        }

        if (victims_pause_count)
        {
            if (!object_p->killer_f)
            {
                continue;
            }
        }

        if (killer_pause_count)
        {
            if (object_p->killer_f)
            {
                continue;
            }
        }

        if (object_p->energy_meter)
        {
            flag[i] = 0;
        }
    }

    // The pads
    for (object_p = &G_Objects[1], i = 0; i < MAX_PLAYERS; i++, object_p++)
    {
        if (flag[i])
        {
            continue;
        }

        flag[i] = 1;
        Update_AI_Character(i);

        if (object_p->human_f)
        {
            if (params2.game_mode == GAME_MODE_PRACTICE && AI[dummy_player - 1].Record.iRecord_AI_Sequence_f)
            {
                if (dummy_player - 1 == i)
                {
                    padd = Read_Joystick(control_list[human_player - 1], 10);
                }
                else
                {
                    padd = 0;
                }
            }
            else
            {
                padd = Read_Joystick(control_list[i], 10);
            }

            if (object_p->animation_info.current_animation == SHARED_SA90_AIR_ANIM && object_p->animation_info.frame < 90)
            {
                padd = 0;
            }

            if (params2.game_mode == GAME_MODE_PRACTICE && AI[dummy_player - 1].Record.iRecord_AI_Sequence_f)
            {
                if (dummy_player - 1 == i)
                {
                    Update_Analogue_Navigation(G_Objects[dummy_player].last_nearest_player, &padd);
                }
                else
                {
                    padd = 0;
                }
            }
            else
            {
                Update_Analogue_Navigation(object_p->object_number - 1, &padd);
            }

            if (params2.game_mode == GAME_MODE_PRACTICE)
            {
                padd = Get_AI(i, padd);
            }

            if (g_KillEffects_f > 0)
            {
                g_KillEffects_f--;
            }

            if (params2.game_mode == GAME_MODE_PRACTICE && i + 1 == human_player)
            {
                // L1 and R1 put both fighters back to where they started
                if ((joypad_data.pad[i].raw & SCE_PADL1) && (joypad_data.pad[i].debounced & SCE_PADR1))
                {
                    static int IFLASH = 45;
                    int iSuper[2][3];

                    iSuper[0][0] = object_p->super1;
                    iSuper[0][1] = object_p->super2;
                    iSuper[0][2] = object_p->super3;
                    iSuper[1][0] = G_Objects[(i + 1) ^ 3].super1;
                    iSuper[1][1] = G_Objects[(i + 1) ^ 3].super2;
                    iSuper[1][2] = G_Objects[(i + 1) ^ 3].super3;

                    CCC_p = NULL;
                    gpGamePhysic->ResetBrokenObjects();
                    ResetTransitionInstanceFlags();
                    tgtResetHairAndCloth();
                    InitCharacter(object_p, i);
                    InitCharacter(&G_Objects[(i + 1) ^ 3], 1 - i);
                    SetCharacterPositions(1);
                    ClearAllFX();
                    padd = 0;
                    Start_Screen_Flash(IFLASH, 0, 1, 1, 1);

                    object_p->super1 = iSuper[0][0];
                    object_p->super2 = iSuper[0][1];
                    object_p->super3 = iSuper[0][2];
                    G_Objects[(i + 1) ^ 3].super1 = iSuper[1][0];
                    G_Objects[(i + 1) ^ 3].super2 = iSuper[1][1];
                    G_Objects[(i + 1) ^ 3].super3 = iSuper[1][2];
                }
            }

            if (params2.game_mode == GAME_MODE_PRACTICE && i + 1 == dummy_player)
            {
                padd = IGM_Do_Practice_Options(i, padd);
            }
        }
        else
        {
            padd = Get_AI(i, padd);

            if (params2.game_mode == GAME_MODE_PRACTICE && i + 1 == dummy_player)
            {
                padd = IGM_Do_Practice_Options(i, padd);
            }
        }

        padd = Forge_Super_Stance(object_p, padd);

        if (object_p->sAnim_Combo_Level > 0 && (padd & joy_toggle) && (padd & SCE_PADLdown))
        {
            padd &= ~(joy_toggle | SCE_PADLdown);
        }

        if (object_p->current_move == ATTACK_MOVE && (padd & joy_toggle) && (padd & SCE_PADLup))
        {
            padd &= ~(joy_toggle | SCE_PADLup);
        }

        if (Update_Nightcrawler_Level_4_Super(5, 0, 0, i))
        {
            padd = 0;
        }

        if (object_p->sPause_Controller_f && !CCC_p)
        {
            object_p->sSwitch_Sides_Counter = 0;
            object_p->sPause_Controller_f = 0;
            padd = 0;
        }

        if (object_p->reverse_controls_count)
        {
            padd = ReverseControls(padd);
        }

        check_charge(object_p);
        Super_Meter_Transfer(object_p, padd);

        if (object_p->hold_frame_cnt)
        {
            continue;
        }

        if (!G_Practice_No_Play_f)
        {
            playback_combo(i, object_p);
        }

        // From the ground
        if (object_p->current_move == LIE_MOVE && object_p->landing_state == -1
                && (object_p->animation_info.current_animation == SHARED_SB00_BNC_ANIM
                    || object_p->animation_info.current_animation == SHARED_SB10_BNC_ANIM
                    || object_p->animation_info.current_animation == SHARED_SB20_BNC_ANIM
                    || object_p->animation_info.current_animation == SHARED_SB21_BNC_ANIM
                    || object_p->animation_info.current_animation == SHARED_SN11_WAL_ANIM))
        {
            if (object_p->get_up_anim)
            {
                if ((object_p->animation_info.current_animation == SHARED_SB00_BNC_ANIM && object_p->animation_info.frame == 32)
                        || (object_p->animation_info.current_animation == SHARED_SB10_BNC_ANIM && object_p->animation_info.frame == 32)
                        || (object_p->animation_info.current_animation == SHARED_SB20_BNC_ANIM && object_p->animation_info.frame == 61)
                        || (object_p->animation_info.current_animation == SHARED_SB21_BNC_ANIM && object_p->animation_info.frame == 32)
                        || (object_p->animation_info.current_animation == SHARED_SN11_WAL_ANIM && object_p->animation_info.frame == 30))
                {
                    if (!DoRisingAttack(object_p))
                    {
                        start_animation(i, object_p->get_up_anim);
                        object_p->current_move = GET_UP_MOVE;
                        object_p->state = STATE_STANDING;
                        set_high_low_state(object_p);
                    }
                }
            }
        }

        object_p->padd = padd;

        // A hold that ends when enough buttons are pressed
        if (object_p->button_out_f)
        {
            if (padd != object_p->last_buttons)
            {
                object_p->exit_hold_cnt += 2;

                if (object_p->exit_hold_cnt >= 10)
                {
                    object_p->exit_hold_cnt = 0;
                    object_p->button_out_f = 0;
                    start_tween_move(i, IDLE_MOVE, 0, object_p->button_out_steps);
                }
            }
            else if (object_p->exit_hold_cnt > 0)
            {
                object_p->exit_hold_cnt--;
            }

            object_p->last_buttons = padd;
            continue;
        }

        object_p->last_counter_padd = padd;

        if (padd)
        {
            object_p->last_time_active_padd = 120;
        }

        if (object_p->has_been_hit_cnt)
        {
            object_p->has_been_hit_cnt--;
        }
        else
        {
            object_p->has_been_hit_times = 0;
        }

        yr = (int) object_p->yr;
        walk_flag = 0;
        direction = -1;

        if ((padd & (SCE_PADLdown | SCE_PADLleft)) == (SCE_PADLdown | SCE_PADLleft))
        {
            yr = 512;
            walk_flag = 1;
            direction = 3;
        }
        else if ((padd & (SCE_PADLright | SCE_PADLdown)) == (SCE_PADLright | SCE_PADLdown))
        {
            yr = -512;
            walk_flag = 1;
            direction = 1;
        }
        else if ((padd & (SCE_PADLup | SCE_PADLleft)) == (SCE_PADLup | SCE_PADLleft))
        {
            yr = 1536;
            walk_flag = 1;
            direction = 5;
        }
        else if ((padd & (SCE_PADLup | SCE_PADLright)) == (SCE_PADLup | SCE_PADLright))
        {
            yr = -1536;
            walk_flag = 1;
            direction = 7;
        }
        else if (padd & SCE_PADLup)
        {
            yr = 2048;
            walk_flag = 1;
            direction = 6;
        }
        else if (padd & SCE_PADLdown)
        {
            yr = 0;
            walk_flag = 1;
            direction = 2;
        }
        else if (padd & SCE_PADLleft)
        {
            yr = 1024;
            walk_flag = 1;
            direction = 4;
        }
        else if (padd & SCE_PADLright)
        {
            yr = -1024;
            walk_flag = 1;
            direction = 0;
        }

        object_p->direction = direction;
        object_p->walk_flag = walk_flag;

        if (walk_flag)
        {
            object_p->abs_walk_yr = yr;
            yr += (int) G_Camera.yr;

            if (yr <= -2048)
            {
                yr += 4096;
            }

            if (yr >= 2048)
            {
                yr -= 4096;
            }

            if (!(object_p->state & 0x40))
            {
                object_p->last_walk_yr = yr;
            }
        }

        if (object_p->yr > 2048.0f)
        {
            object_p->yr -= 4096.0f;
        }

        object_p->yr_requested = yr;

        if (walk_flag)
        {
            int diff;

            if (walk_flag > 0)
            {
                if (object_p->move_direction & 2)
                {
                    diff = object_p->abs_walk_yr;
                }
                else
                {
                    diff = object_p->abs_walk_yr + 2048;

                    if (diff > 2048)
                    {
                        diff -= 4096;
                    }
                }

                if (diff > 512 && diff < 1536)
                {
                    object_p->last_b_f_l_r_dir = 1;
                }
                else if (diff < -512 && diff > -1536)
                {
                    object_p->last_b_f_l_r_dir = 2;
                }
                else if (diff >= -512 && diff <= 512)
                {
                    object_p->last_b_f_l_r_dir = 4;
                }
                else
                {
                    object_p->last_b_f_l_r_dir = 3;
                }
            }
        }

        // Those who can't act
        if ((object_p->current_move == RECOIL_MOVE && (object_p->state & STATE_LYING)) || object_p->current_move == FALL_MOVE
                || object_p->current_move == GET_UP_MOVE || object_p->current_move == LAND_MOVE || object_p->current_move == TAUNT_MOVE
                || object_p->dead_f || G_Flags2.show_animations)
        {
            if (object_p->tech_roll < 0 && padd)
            {
                object_p->tech_roll = -10;
            }

            if (object_p->current_move == FALL_MOVE && object_p->tech_roll >= 0 && !object_p->floated_from_ground_count)
            {
                if (padd & joy_block)
                {
                    object_p->tech_roll = 5;

                    if (padd && object_p->y - (object_p->floor_height - 300.0f) < -0.5f)
                    {
                        object_p->tech_roll = -10;
                    }
                }
                else if (padd & SCE_PADRdown)
                {
                    if (walk_flag)
                    {
                        object_p->tech_roll = object_p->last_b_f_l_r_dir;

                        if (object_p->tech_roll == 3 || object_p->tech_roll == 4)
                        {
                            object_p->tech_roll = 1;
                        }
                    }

                    if (padd && object_p->y - (object_p->floor_height - 300.0f) < -0.5f)
                    {
                        object_p->tech_roll = -10;
                    }
                }
            }

            if (!G_Flags2.show_animations && object_p->current_move != FALL_MOVE && object_p->current_move != GET_UP_MOVE)
            {
                object_p->yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);
            }

            {
                int c;

                object_p->combo_hits = 0;
                object_p->multi_hits = 0;
                object_p->multi_hit_anims = 0;
                object_p->multi_hit_new_f = 0;

                for (c = 0; c < 5; c++)
                {
                    object_p->class_info[c] = 0;
                }
            }

            object_p->override_max_f = 0;
            hit_total[i] = 0;
            continue;
        }

        if (object_p->current_move == LIE_MOVE)
        {
            continue;
        }

        fx = -rsin(object_p->last_walk_yr) >> 2;
        fz = -rcos(object_p->last_walk_yr) >> 2;
        Find_Nearest_Player(i, fx, fz, &nearest_player, &nearest_dist);

        yr = (int) GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);

        if (yr > 2048)
        {
            yr -= 4096;
        }

        if (yr < -2048)
        {
            yr += 4096;
        }

        if ((anim_p_info[object_p->animation_info.current_animation]->move_state & 0x44) && object_p->animation_info.frame < 2)
        {
            if (fabsf(angle_diff(object_p->last_walk_yr, yr)) < 1024.0f)
            {
                object_p->yr = yr;
            }
            else
            {
                object_p->yr = object_p->last_walk_yr;
                yr = (int) object_p->yr;
            }

            object_p->yr_requested = yr;
            object_p->last_nearest_count = G_Flags2.turn_delay;
        }

        if (padd && object_p->current_move == IDLE_MOVE && !(object_p->break_out_f & 4) && !object_p->switch_sides_timer)
        {
            Turn_To2(yr, object_p, (int) nearest_dist);
        }

        check_crouch(i, object_p, padd);
        check_jump(i, object_p, padd);

        if (object_p->flying_dir)
        {
            continue;
        }

        if (object_p->state & STATE_FLYING)
        {
            if (object_p->current_move == JUMP_MOVE || (object_p->state & 0xF00000))
            {
                int anim;
                float yr;
                NAVANIMS *nav_anims;

                anim = -1;
                nav_anims = &nav_anim_lookup[i];

                // Two taps in one direction
                if ((int) (g_game_frame_count - object_p->time_of_last_endwalk) < G_Flags2.dtap2
                        && (int) (g_game_frame_count - object_p->time_of_previous_walk) < G_Flags2.dtap2
                        && fabsf(angle_diff(object_p->last_tap_dir, object_p->last_dir_requested)) < 600.0f)
                {
                    dtap = 1;
                }
                else
                {
                    dtap = 0;
                }

                CalculateSeperation(object_p, &G_Objects[object_p->object_number ^ 3], 0.0f, 0.0f);
                yr = object_p->yr + 1024.0f;

                if (yr > 2048.0f)
                {
                    yr -= 4096.0f;
                }
                else if (yr < -2048.0f)
                {
                    yr += 4096.0f;
                }

                if (!(object_p->padd & joy_toggle))
                {
                    bool bNew_Step_f;

                    if (padd & SCE_PADLright)
                    {
                        object_p->flying_speed += 16;

                        if (object_p->flying_speed > 32)
                        {
                            object_p->flying_speed = 32;
                        }

                        speed = object_p->flying_speed;

                        if (object_p->move_direction & 2)
                        {
                            if (dtap || (object_p->state & 0x200000))
                            {
                                anim = nav_anims->dash_ft;
                                object_p->state |= 0x200000;
                                speed = Get_Speed(object_p, anim);
                            }
                            else
                            {
                                anim = nav_anims->walk_ft;
                                Set_Fly_Navigation_Breakout(object_p, &speed);
                                object_p->state |= 0x80000;
                            }
                        }
                        else
                        {
                            if (dtap || (object_p->state & 0x200000))
                            {
                                anim = nav_anims->dash_bk;
                                object_p->state |= 0x200000;
                                speed = Get_Speed(object_p, anim);
                            }
                            else
                            {
                                anim = nav_anims->walk_bk;
                                Set_Fly_Navigation_Breakout(object_p, &speed);
                                object_p->state |= 0x80000;
                            }

                            yr += 2048.0f;

                            if (yr > 2048.0f)
                            {
                                yr -= 4096.0f;
                            }
                            else if (yr < -2048.0f)
                            {
                                yr += 4096.0f;
                            }
                        }

                        object_p->vx = speed * rcos(yr) / 4096.0f;
                        object_p->vz = -(speed * rsin(yr) / 4096.0f);
                    }
                    else if (padd & SCE_PADLleft)
                    {
                        object_p->flying_speed -= 16;

                        if (object_p->flying_speed < -32)
                        {
                            object_p->flying_speed = -32;
                        }

                        speed = object_p->flying_speed;

                        if (object_p->move_direction & 2)
                        {
                            if (dtap || (object_p->state & 0x100000))
                            {
                                anim = nav_anims->dash_bk;
                                object_p->state |= 0x100000;
                                speed = -Get_Speed(object_p, anim);
                            }
                            else
                            {
                                anim = nav_anims->walk_bk;
                                Set_Fly_Navigation_Breakout(object_p, &speed);
                                object_p->state |= 0x40000;
                            }
                        }
                        else
                        {
                            if (dtap || (object_p->state & 0x100000))
                            {
                                anim = nav_anims->dash_ft;
                                object_p->state |= 0x100000;
                                speed = -Get_Speed(object_p, anim);
                            }
                            else
                            {
                                anim = nav_anims->walk_ft;
                                Set_Fly_Navigation_Breakout(object_p, &speed);
                                object_p->state |= 0x40000;
                            }

                            yr += 2048.0f;

                            if (yr > 2048.0f)
                            {
                                yr -= 4096.0f;
                            }
                            else if (yr < -2048.0f)
                            {
                                yr += 4096.0f;
                            }
                        }

                        object_p->vx = speed * rcos(yr) / 4096.0f;
                        object_p->vz = -(speed * rsin(yr) / 4096.0f);
                    }
                    else if (!(object_p->state & 0xF00000))
                    {
                        if (object_p->animation_info.current_animation != nav_anims->step_lf
                                && object_p->animation_info.current_animation != nav_anims->step_rt)
                        {
                            // Slows down until he hangs still
                            if (object_p->flying_speed >= 0)
                            {
                                object_p->flying_speed -= 16;

                                if (object_p->flying_speed < 0)
                                {
                                    object_p->flying_speed = 0;
                                    anim = moves_to_anims[object_p->character_type][IDLE_MOVE];
                                    object_p->state &= ~0xFC0000;
                                }
                            }
                            else
                            {
                                object_p->flying_speed += 16;

                                if (object_p->flying_speed > 0)
                                {
                                    object_p->flying_speed = 0;
                                    anim = moves_to_anims[object_p->character_type][IDLE_MOVE];
                                    object_p->state &= ~0xFC0000;
                                }
                            }

                            speed = object_p->flying_speed;
                        }

                        object_p->vx = speed * rcos(yr) / 4096.0f;
                        object_p->vz = -(speed * rsin(yr) / 4096.0f);
                    }
                    else if (object_p->state & 0x300000)
                    {
                        if (object_p->move_direction & 2)
                        {
                            if (object_p->state & 0x100000)
                            {
                                speed = -Get_Speed(object_p, nav_anims->dash_bk);
                            }

                            if (object_p->state & 0x200000)
                            {
                                speed = Get_Speed(object_p, nav_anims->dash_ft);
                            }
                        }
                        else
                        {
                            if (object_p->state & 0x100000)
                            {
                                speed = Get_Speed(object_p, nav_anims->dash_ft);
                            }

                            if (object_p->state & 0x200000)
                            {
                                speed = -Get_Speed(object_p, nav_anims->dash_bk);
                            }
                        }

                        object_p->vx = speed * rcos(yr) / 4096.0f;
                        object_p->vz = -(speed * rsin(yr) / 4096.0f);
                    }

                    if (padd & SCE_PADLdown)
                    {
                        object_p->vy += 16.0f;

                        if (object_p->vy > 32.0f)
                        {
                            object_p->vy = 32.0f;
                        }
                    }
                    else if (padd & SCE_PADLup)
                    {
                        object_p->vy -= 16.0f;

                        if (object_p->vy < -32.0f)
                        {
                            object_p->vy = -32.0f;
                        }
                    }
                    else if (object_p->vy > 0.0f)
                    {
                        object_p->vy -= 16.0f;

                        if (object_p->vy < 0.0f)
                        {
                            object_p->vy = 0.0f;
                        }
                    }
                    else if (object_p->vy < 0.0f)
                    {
                        object_p->vy += 16.0f;

                        if (object_p->vy > 0.0f)
                        {
                            object_p->vy = 0.0f;
                        }
                    }

                    bNew_Step_f = 0;

                    if (!walk_flag)
                    {
                        int iFlip_Anim;

                        // A step to the side
                        if (g_game_frame_count - object_p->time_of_last_walk < 10)
                        {
                            if (object_p->vy < 0.0f)
                            {
                                if (object_p->move_direction & 2)
                                {
                                    if (!(object_p->state & 0x400000) || object_p->animation_info.frame >= 15)
                                    {
                                        Set_Fly_Navigation_Breakout(object_p, &speed);

                                        if (!object_p->flipped_f)
                                        {
                                            anim = nav_anims->step_lf;
                                        }
                                        else
                                        {
                                            anim = nav_anims->step_rt;
                                        }

                                        object_p->state |= 0x400000;
                                        bNew_Step_f = 1;
                                    }
                                }
                                else
                                {
                                    if (!(object_p->state & 0x800000) || object_p->animation_info.frame >= 15)
                                    {
                                        Set_Fly_Navigation_Breakout(object_p, &speed);

                                        if (!object_p->flipped_f)
                                        {
                                            anim = nav_anims->step_rt;
                                        }
                                        else
                                        {
                                            anim = nav_anims->step_lf;
                                        }

                                        object_p->state |= 0x800000;
                                        bNew_Step_f = 1;
                                    }
                                }
                            }
                            else if (object_p->vy > 0.0f)
                            {
                                if (object_p->move_direction & 2)
                                {
                                    if (!(object_p->state & 0x400000) || object_p->animation_info.frame >= 15)
                                    {
                                        Set_Fly_Navigation_Breakout(object_p, &speed);

                                        if (!object_p->flipped_f)
                                        {
                                            anim = nav_anims->step_rt;
                                        }
                                        else
                                        {
                                            anim = nav_anims->step_lf;
                                        }

                                        object_p->state |= 0x400000;
                                        bNew_Step_f = 1;
                                    }
                                }
                                else
                                {
                                    if (!(object_p->state & 0x800000) || object_p->animation_info.frame >= 15)
                                    {
                                        Set_Fly_Navigation_Breakout(object_p, &speed);

                                        if (!object_p->flipped_f)
                                        {
                                            anim = nav_anims->step_lf;
                                        }
                                        else
                                        {
                                            anim = nav_anims->step_rt;
                                        }

                                        object_p->state |= 0x800000;
                                        bNew_Step_f = 1;
                                    }
                                }
                            }
                        }

                        if (object_p->state & 0xC00000)
                        {
                            if (!bNew_Step_f)
                            {
                                anim = object_p->animation_info.current_animation;
                            }

                            if (object_p->flipped_f == 1)
                            {
                                if (anim != nav_anims->step_rt)
                                {
                                    iFlip_Anim = nav_anims->step_rt;
                                }
                                else
                                {
                                    iFlip_Anim = nav_anims->step_lf;
                                }
                            }
                            else
                            {
                                iFlip_Anim = anim;
                            }

                            FlyingMovement(object_p, iFlip_Anim, nav_anims, -1);
                        }
                    }
                }
                else
                {
                    if (walk_flag && (object_p->padd & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft)))
                    {
                        int dir;
                        int anim_dir;

                        Set_Fly_Navigation_Breakout(object_p, &speed);
                        dir = object_p->direction;
                        anim_dir = dir;

                        if (object_p->flipped_f)
                        {
                            anim_dir = -anim_dir;
                            anim_dir &= 7;
                        }

                        if (object_p->move_direction & 1)
                        {
                            dir += 4;
                            dir &= 7;
                            anim_dir += 4;
                            anim_dir &= 7;
                        }

                        switch (anim_dir)
                        {
                        case 0:
                            anim = nav_anims->walk_ft;
                            break;

                        case 1:
                            anim = nav_anims->walk_8_fr;
                            break;

                        case 2:
                            anim = nav_anims->walk_8_r;
                            break;

                        case 3:
                            anim = nav_anims->walk_8_br;
                            break;

                        case 4:
                            anim = nav_anims->walk_bk;
                            break;

                        case 5:
                            anim = nav_anims->walk_8_bl;
                            break;

                        case 6:
                            anim = nav_anims->walk_8_l;
                            break;

                        case 7:
                            anim = nav_anims->walk_8_fl;
                            break;
                        }

                        FlyingMovement(object_p, anim, nav_anims, dir);
                    }
                    else
                    {
                        Set_Fly_Navigation_Breakout(object_p, &speed);

                        if (object_p->flying_speed >= 0)
                        {
                            object_p->flying_speed -= 16;

                            if (object_p->flying_speed < 0)
                            {
                                object_p->flying_speed = 0;
                                anim = moves_to_anims[object_p->character_type][IDLE_MOVE];
                                object_p->state &= ~0xFC0000;
                            }
                        }
                        else
                        {
                            object_p->flying_speed += 16;

                            if (object_p->flying_speed > 0)
                            {
                                object_p->flying_speed = 0;
                                anim = moves_to_anims[object_p->character_type][IDLE_MOVE];
                                object_p->state &= ~0xFC0000;
                            }
                        }
                    }
                }

                if (anim != -1 && anim != object_p->flying_anim)
                {
                    object_p->yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);
                    object_p->move_update_f = 1;

                    if (object_p->state & 0x300000)
                    {
                        start_animation(i, anim);
                    }
                    else if (object_p->state & 0xC00000)
                    {
                        start_animation(i, anim);
                    }
                    else
                    {
                        start_tween_animation(i, anim, 0, 8);
                    }

                    object_p->flying_anim = anim;
                }
            }
            else
            {
                object_p->vx = 0.0f;
                object_p->vy = 0.0f;
                object_p->vz = 0.0f;
                object_p->flying_speed = 0;
                object_p->flying_anim = 0;
            }
        }
        else if ((object_p->state & STATE_IN_AIR) && (object_p->state & 0x20) && object_p->current_move != ATTACK_MOVE)
        {
            int temp;
            int type;

            object_p->yr = fmodf(object_p->yr, 4096.0f);

            if (object_p->yr > 2047.0f)
            {
                object_p->yr -= 4096.0f;
            }

            temp = (int) (character_seperation * 0.5f - object_p->y);
            type = object_p->character_type;

            if ((padd & SCE_PADLright) && NewDistance_2D(object_p->x, object_p->z, G_Camera.vx, G_Camera.vz) < temp)
            {
                if (object_p->vx < Jump_Info[type].high_vx)
                {
                    object_p->vx += 14.0f;
                }

                object_p->slide_steps = 4;
                object_p->slide_friction = 0;

                if (!object_p->fall_gravity)
                {
                    if (object_p->yr < 0.0f)
                    {
                        start_move(i, FLY_F_MOVE);
                    }
                    else
                    {
                        start_move(i, FLY_B_MOVE);
                    }

                    object_p->current_move = IDLE_MOVE;
                }
            }

            if ((padd & SCE_PADLleft) && NewDistance_2D(object_p->x, object_p->z, G_Camera.vx, G_Camera.vz) < temp)
            {
                if (object_p->vx > -Jump_Info[type].high_vx)
                {
                    object_p->vx -= 14.0f;
                }

                object_p->slide_steps = 4;
                object_p->slide_friction = 0;

                if (!object_p->fall_gravity)
                {
                    if (object_p->yr < 0.0f)
                    {
                        start_move(i, FLY_B_MOVE);
                    }
                    else
                    {
                        start_move(i, FLY_F_MOVE);
                    }

                    object_p->current_move = IDLE_MOVE;
                }
            }
        }

        if (object_p->blocking_count)
        {
            continue;
        }

        if (!slomo_f || !Global_Half_Frame)
        {
            object_p->button_match_count++;
            object_p->button_play_count++;
        }

        flag[i] = 0;
    }

    // The moves among the buttons
    for (object_p = &G_Objects[1], i = 0; i < MAX_PLAYERS; i++, object_p++)
    {
        if (flag[i])
        {
            continue;
        }

        padd = object_p->padd;

        if ((object_p->current_move == RECOIL_MOVE && (object_p->state & STATE_LYING)) || object_p->thrower != -1
                || object_p->current_move == FALL_MOVE || object_p->current_move == GET_UP_MOVE || object_p->current_move == LAND_MOVE
                || object_p->current_move == TAUNT_MOVE || object_p->dead_f || G_Flags2.show_animations)
        {
            {
                int c;

                object_p->combo_hits = 0;
                object_p->multi_hits = 0;
                object_p->multi_hit_anims = 0;
                object_p->multi_hit_new_f = 0;

                for (c = 0; c < 5; c++)
                {
                    object_p->class_info[c] = 0;
                }
            }

            object_p->override_max_f = 0;
            hit_total[i] = 0;
        }
        else
        {
            if (object_p->current_move == RECOIL_MOVE && !(object_p->state & STATE_LYING))
            {
                object_p->ending_combo_f = 1;
            }

            do_combo(i, object_p, padd);

            if (!G_Practice_No_Play_f && !G_ai_hold_f)
            {
                playback_combo(i, object_p);
            }
        }
    }

    // Turning to the other fighter
    for (i = 0; i < MAX_PLAYERS; i++)
    {
        if (flag[i])
        {
            continue;
        }

        flag[i] = 1;
        object_p = &G_Objects[i + 1];
        padd = object_p->padd;
        walk_flag = object_p->walk_flag;
        yr = object_p->yr_requested;

        if (walk_flag)
        {
            object_p->last_dir_requested = yr;
        }
        else
        {
            object_p->last_tap_dir = object_p->last_dir_requested;
        }

        if (object_p->last_nearest_player != -1
                && (G_Objects[object_p->last_nearest_player + 1].dead_f || G_Objects[object_p->last_nearest_player + 1].dying_f))
        {
            object_p->last_nearest_player = -1;
        }

        if (object_p->last_nearest_player == -1)
        {
            fx = -rsin(yr) >> 4;
            fz = -rcos(yr) >> 4;
            Find_Nearest_Player(i, fx, fz, &nearest_player, &nearest_dist);
            object_p->last_nearest_player = nearest_player;
        }

        if (object_p->current_move == ATTACK_MOVE || object_p->current_move == GET_UP_MOVE || object_p->current_move == THROW_MOVE
                || object_p->current_move == RECOIL_MOVE || object_p->current_move == FALL_MOVE
                || ((object_p->state & STATE_IN_AIR) && !(object_p->state & 0x20)) || object_p->current_move == LIE_MOVE
                || object_p->current_move == BLOCK_MOVE || object_p->counter_count || object_p->after_counter_count || (object_p->state & 0x1000))
        {
            if (object_p->current_move == ATTACK_MOVE && Can_Turn(object_p))
            {
                if (object_p->hard_line_f
                        || (object_p->last_hard_line_f && anim_p_info[object_p->animation_info.current_animation]->throw_rec_anim))
                {
                    yr = (int) object_p->hard_object_angle;
                }
                else
                {
                    yr = (int) GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);
                }

                if (object_p->animation_info.frame == 0)
                {
                    object_p->yr = yr;
                }

                object_p->last_nearest_count = G_Flags2.turn_delay;
            }
            else
            {
                Find_Nearest_Player(i, 0.0f, 0.0f, &nearest_player, &nearest_dist);
                object_p->last_nearest_player = nearest_player;
            }

            object_p->movement_state = 0;
            Set_Walk_Direction(object_p, -1);
            object_p->buffer_allowed = 1;
            continue;
        }

        fx = -rsin(yr) >> 4;
        fz = -rcos(yr) >> 4;
        Find_Nearest_Player(i, fx, fz, &nearest_player, &nearest_dist);
        object_p->facing_lock_f = 0;

        if (object_p->last_nearest_player != nearest_player)
        {
            object_p->last_nearest_count++;

            if ((object_p->last_nearest_count >= G_Flags2.turn_delay || object_p->current_move == EVADE_MOVE) && !object_p->ai_chase_count)
            {
                object_p->last_nearest_player = nearest_player;
                object_p->last_nearest_count = 0;
            }
            else
            {
                nearest_player = object_p->last_nearest_player;
                nearest_dist = Distance_2D(G_Objects[nearest_player + 1].x, G_Objects[nearest_player + 1].z, object_p->x, object_p->z);
            }
        }
        else
        {
            object_p->last_nearest_count = 0;
        }

        if (object_p->current_move == EVADE_MOVE && (object_p->animation_info.current_animation == nav_anim_lookup[i].step_rt
                    || object_p->animation_info.current_animation == nav_anim_lookup[i].step_lf))
        {
            object_p->yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);
            object_p->slow_turn_f = 0;
        }
        else if (object_p->slow_turn_f)
        {
            yr = (int) GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);

            if (nearest_player != -1 || fabsf(object_p->x) + fabsf(object_p->z) > 600.0f)
            {
                Turn_To2(yr, object_p, (int) nearest_dist);
            }
        }
        else if (object_p->current_move != IDLE_MOVE && object_p->current_move != CROUCH_MOVE && object_p->current_move != RUN_MOVE
                && object_p->current_move != EVADE_MOVE && object_p->sTurn_To_Face_f)
        {
            Turn_To2(GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3), object_p, (int) nearest_dist);
        }

        if (!(object_p->state & STATE_IN_AIR))
        {
            flag[i] = 0;
        }
    }

    // Walking in the second stance
    for (i = 0; i < MAX_PLAYERS; i++)
    {
        int alt_flag;

        alt_flag = 0;

        if (flag[i])
        {
            continue;
        }

        object_p = &G_Objects[i + 1];

        if (object_p->stored_animation_count && !object_p->animation_info.tween_f
                && ((object_p->break_out_f & 4)
                    || (object_p->state == object_p->current_animation_state
                        && (!object_p->stored_cnode_p || (anim_p_info[object_p->stored_cnode_p->animation]->move_state & ~0x200) ==
                            (anim_p_info[object_p->animation_info.current_animation]->move_state & ~0x200)))))
        {
            default_end_anim(i, object_p);
            return;
        }

        if ((object_p->current_move != IDLE_MOVE && object_p->current_move != WALK_MOVE) || !(object_p->state & STATE_ALTERNATE))
        {
            continue;
        }

        padd = object_p->padd;
        walk_flag = object_p->walk_flag;

        if (!walk_flag)
        {
            object_p->time_of_direction = g_game_frame_count;
        }

        if (object_p->animation_info.current_animation == object_p->alternate_stance
                || object_p->animation_info.current_animation == object_p->alternate_forward
                || object_p->animation_info.current_animation == object_p->alternate_backward
                || object_p->animation_info.current_animation == object_p->alternate_left
                || object_p->animation_info.current_animation == object_p->alternate_right)
        {
            alt_flag = 1;
        }

        if (walk_flag && object_p->alternate_forward && object_p->alternate_backward && object_p->alternate_left && object_p->alternate_right
                && ((object_p->animation_info.current_animation == object_p->alternate_stance
                        && object_p->animation_info.frame >= object_p->alternate_idle_start_frame)
                    || object_p->animation_info.current_animation == object_p->alternate_forward
                    || object_p->animation_info.current_animation == object_p->alternate_backward
                    || object_p->animation_info.current_animation == object_p->alternate_left
                    || object_p->animation_info.current_animation == object_p->alternate_right))
        {
            int temp;
            MOVE_SPEEDS *speed_list;

            speed_list = character_speed_list[object_p->character_type];
            object_p->short_dash_dir = object_p->last_b_f_l_r_dir;
            object_p->short_dash_yr = object_p->abs_walk_yr;
            object_p->last_abs_walk_yr = object_p->abs_walk_yr;

            if (object_p->last_b_f_l_r_dir == 2)
            {
                if (object_p->animation_info.current_animation != object_p->alternate_forward
                        && object_p->animation_info.tween_to_animation != object_p->alternate_forward)
                {
                    temp = object_p->alternate_idle_node;

                    if (!alt_flag)
                    {
                        set_to_hip_position(i);
                        object_p->animation_info.tween_from_current = 0xC0;
                    }

                    start_tween_animation(object_p->object_number - 1, object_p->alternate_forward, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    object_p->alternate_idle_node = temp;
                }

                if (object_p->state & STATE_ALTERNATE1)
                {
                    speed = speed_list->alternate_stance_1_forward;
                }
                else
                {
                    speed = speed_list->alternate_stance_2_forward;
                }
            }
            else if (object_p->last_b_f_l_r_dir == 1)
            {
                if (object_p->animation_info.current_animation != object_p->alternate_backward
                        && object_p->animation_info.tween_to_animation != object_p->alternate_backward)
                {
                    temp = object_p->alternate_idle_node;

                    if (!alt_flag)
                    {
                        set_to_hip_position(i);
                        object_p->animation_info.tween_from_current = 0xC0;
                    }

                    start_tween_animation(object_p->object_number - 1, object_p->alternate_backward, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    object_p->alternate_idle_node = temp;
                }

                if (object_p->state & STATE_ALTERNATE1)
                {
                    speed = speed_list->alternate_stance_1_back;
                }
                else
                {
                    speed = speed_list->alternate_stance_2_back;
                }
            }
            else if (object_p->last_b_f_l_r_dir == 3 && object_p->alternate_left != -1)
            {
                if (object_p->animation_info.current_animation != object_p->alternate_left
                        && object_p->animation_info.tween_to_animation != object_p->alternate_left)
                {
                    temp = object_p->alternate_idle_node;

                    if (!alt_flag)
                    {
                        set_to_hip_position(i);
                        object_p->animation_info.tween_from_current = 0xC0;
                    }

                    start_tween_animation(object_p->object_number - 1, object_p->alternate_left, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    object_p->alternate_idle_node = temp;
                }

                if (object_p->state & STATE_ALTERNATE1)
                {
                    speed = speed_list->alternate_stance_1_left;
                }
                else
                {
                    speed = speed_list->alternate_stance_2_left;
                }
            }
            else if (object_p->last_b_f_l_r_dir == 4 && object_p->alternate_right != -1)
            {
                if (object_p->animation_info.current_animation != object_p->alternate_right
                        && object_p->animation_info.tween_to_animation != object_p->alternate_right)
                {
                    temp = object_p->alternate_idle_node;

                    if (!alt_flag)
                    {
                        set_to_hip_position(i);
                        object_p->animation_info.tween_from_current = 0xC0;
                    }

                    start_tween_animation(object_p->object_number - 1, object_p->alternate_right, 0, 8);
                    object_p->current_move = WALK_MOVE;
                    object_p->alternate_idle_node = temp;
                }

                if (object_p->state & STATE_ALTERNATE1)
                {
                    speed = speed_list->alternate_stance_1_right;
                }
                else
                {
                    speed = speed_list->alternate_stance_2_right;
                }
            }

            yr = object_p->abs_walk_yr;

            if (yr == 1024 || yr == -1024)
            {
                // Straight on
                if (yr < 0)
                {
                    vx = speed;
                }
                else
                {
                    vx = -speed;
                }

                if (object_p->move_direction & 2)
                {
                    vxt = vx;
                }
                else
                {
                    vxt = -vx;
                }

                yr = (int) GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3) + 1024;

                if (yr > 2048)
                {
                    yr -= 4096;
                }

                vx = vxt * rcos(yr) / 4096.0f;
                vz = -(vxt * rsin(yr) / 4096.0f);
            }
            else
            {
                // Round the other fighter
                pxVec4f dist_vec;
                float dist;                             // our name
                float rot;

                tgtGet_Sub_Object_Position(object_p, &sub_object, body_part[object_p->object_number - 1][0], 0, 0, 0);

                tgtGet_Sub_Object_Position(&G_Objects[object_p->object_number ^ 3], &sub_object2, body_part[(object_p->object_number ^ 3) - 1][0], 0,
                        0, 0);

                pxMath_SetFVector(dist_vec, sub_object.x - sub_object2.x, 0.0f, sub_object.z - sub_object2.z, 0.0f);
                dist = sqrtf(dist_vec[0] * dist_vec[0] + dist_vec[2] * dist_vec[2]);
                rot = ratan2(dist_vec[2], dist_vec[0]);
                pxMath_SetFVector(dist_vec, rcos(rot) * dist / 4096.0f, 0.0f, rsin(rot) * dist / 4096.0f, 0.0f);
                rot = ratan2(speed * 0.5f, dist) * 6.28318548f / 4096.0f;
                rot *= 2.0f;

                if (object_p->walk_dir < 0)
                {
                    if (((yr > -512 && yr < 512) || (yr < -1536 || yr > 1536)) && object_p->last_b_f_l_r_dir == 4)
                    {
                        rot = -rot;
                    }
                }
                else
                {
                    if ((!object_p->flipped_f && (object_p->walk_dir >= 1 && object_p->walk_dir <= 3))
                            || (object_p->flipped_f == 1 && (object_p->walk_dir >= 5 && object_p->walk_dir <= 7)))
                    {
                        rot = -rot;
                    }
                }

                Rotate2DCoords(rot, dist_vec, dist_vec);
                vx = dist_vec[0] + sub_object2.x - sub_object.x;
                vz = dist_vec[2] + sub_object2.z - sub_object.z;
            }

            CheckCharacterSeperation(object_p, &G_Objects[object_p->object_number ^ 3], character_seperation, vx, vz);
        }
        else if (object_p->animation_info.current_animation != object_p->alternate_stance
                && object_p->animation_info.tween_to_animation != object_p->alternate_stance)
        {
            temp = object_p->alternate_idle_node;

            if (!alt_flag)
            {
                set_to_hip_position(i);
                object_p->animation_info.tween_from_current = 0xC0;
            }

            start_tween_animation(i, object_p->alternate_stance, object_p->alternate_idle_start_frame, 10);
            object_p->current_move = IDLE_MOVE;
            object_p->alternate_idle_node = temp;
        }

        flag[i] = 1;
    }

    // Standing, walking, running and dashing
    for (i = 0; i < MAX_PLAYERS; i++)
    {
        if (flag[i])
        {
            continue;
        }

        object_p = &G_Objects[i + 1];
        padd = object_p->padd;
        walk_flag = object_p->walk_flag;
        direction = object_p->direction;

        if (!walk_flag)
        {
            object_p->time_of_direction = g_game_frame_count;
        }

        if (walk_flag)
        {
            if (object_p->movement_state != 9 && object_p->movement_state != 10 && object_p->movement_state != 17
                    && object_p->movement_state != 13
                    && (object_p->movement_state == 0 || object_p->current_move == EVADE_MOVE || object_p->current_move == CROUCH_MOVE
                        || object_p->current_move == IDLE_MOVE || object_p->current_move == RUN_MOVE
                        || object_p->animation_info.tween_to_move == WALK_MOVE))
            {
                object_p->short_dash_dir = object_p->last_b_f_l_r_dir;
                object_p->short_dash_yr = object_p->abs_walk_yr;
                object_p->last_abs_walk_yr = object_p->abs_walk_yr;

                if ((object_p->padd & joy_toggle) && (object_p->padd & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft)))
                {
                    object_p->movement_state = 18;
                }
                else if (object_p->last_b_f_l_r_dir == 2 && object_p->movement_state != 4 && object_p->movement_state != 2)
                {
                    object_p->movement_state = 1;

                    if (object_p->current_move == EVADE_MOVE)
                    {
                        object_p->animation_info.tween_from_current = 1;
                    }

                    object_p->time_of_last_direction = object_p->time_of_direction;
                }
                else if (object_p->last_b_f_l_r_dir == 1 && (object_p->movement_state != 7 || object_p->animation_info.frame >= iBack_Dash_Frames))
                {
                    object_p->movement_state = 5;

                    if (object_p->current_move == EVADE_MOVE)
                    {
                        object_p->animation_info.tween_from_current = 1;
                    }

                    object_p->time_of_last_direction = object_p->time_of_direction;
                }
                else if (((object_p->move_direction & 2) && object_p->last_b_f_l_r_dir == 4)
                        || ((object_p->move_direction & 1) && object_p->last_b_f_l_r_dir == 3))
                {
                    if (object_p->cIdle_Step_Direction == 3 && object_p->animation_info.frame < 14)
                    {
                        object_p->sDash_Delay = 10;
                    }

                    object_p->last_walk_dir = 2;
                    object_p->movement_state = 14;
                    object_p->time_of_last_direction = object_p->time_of_direction;
                }
                else if (((object_p->move_direction & 2) && object_p->last_b_f_l_r_dir == 3)
                        || ((object_p->move_direction & 1) && object_p->last_b_f_l_r_dir == 4))
                {
                    if (object_p->cIdle_Step_Direction == 2 && object_p->animation_info.frame < 14)
                    {
                        object_p->sDash_Delay = 10;
                    }

                    object_p->last_walk_dir = 2;
                    object_p->movement_state = 8;
                    object_p->time_of_last_direction = object_p->time_of_direction;
                }
            }
        }
        else
        {
            if ((object_p->padd & joy_toggle) && (object_p->movement_state == 0 || object_p->current_move == IDLE_MOVE))
            {
                object_p->movement_state = 17;
            }

            if (object_p->buffer_allowed && g_game_frame_count - object_p->time_of_last_walk < 10
                    && (object_p->movement_state == 0 || object_p->current_move == IDLE_MOVE) && !(object_p->padd & joy_toggle))
            {
                object_p->short_dash_dir = object_p->last_b_f_l_r_dir;
                object_p->short_dash_yr = object_p->abs_walk_yr;
                object_p->buffer_allowed = 0;

                if (((object_p->move_direction & 2) && object_p->last_b_f_l_r_dir == 4)
                        || ((object_p->move_direction & 1) && object_p->last_b_f_l_r_dir == 3))
                {
                    object_p->movement_state = 16;
                    object_p->time_of_last_direction = object_p->time_of_direction;
                }
                else if (((object_p->move_direction & 2) && object_p->last_b_f_l_r_dir == 3)
                        || ((object_p->move_direction & 1) && object_p->last_b_f_l_r_dir == 4))
                {
                    object_p->movement_state = 12;
                    object_p->time_of_last_direction = object_p->time_of_direction;
                }
            }
        }

        switch (object_p->movement_state)
        {
        case 1:
            if (!walk_flag)
            {
                if (g_game_frame_count - object_p->time_of_last_walk < 10 && object_p->last_walk_dir == object_p->walk_dir)
                {
                    object_p->movement_state = 3;
                }
                else
                {
                    object_p->last_walk_dir = object_p->walk_dir;
                    object_p->movement_state = 0;
                }
            }
            else
            {
                if (g_game_frame_count - object_p->time_of_last_walk < 20
                        && object_p->time_of_last_walk - object_p->time_of_previous_walk < 20
                        && object_p->last_abs_walk_yr == object_p->abs_walk_yr && object_p->last_walk_dir == object_p->walk_dir)
                {
                    object_p->movement_state = 4;

                    if (!(object_p->break_out_f & 4) && !object_p->switch_sides_timer)
                    {
                        object_p->yr = GetOpponentDirection(object_p->object_number, object_p->object_number ^ 3);
                    }
                }
                else if (object_p->last_b_f_l_r_dir == 2)
                {
                    // guess: what stood here left no instruction, only the comparison in front of it
                    yr = object_p->yr;
                }
            }

            break;

        case 3:
            if (g_game_frame_count - object_p->time_of_last_walk < 20)
            {
                if (object_p->time_of_last_walk - object_p->time_of_previous_walk < 20
                        && object_p->last_abs_walk_yr == object_p->abs_walk_yr)
                {
                    object_p->movement_state = 4;
                }
            }
            else
            {
                object_p->movement_state = 0;
            }

            break;

        case 4:
            if (walk_flag)
            {
                if (object_p->animation_info.current_animation == nav_anim_lookup[i].dash_ft && object_p->animation_info.frame >= 2
                        && g_game_frame_count - object_p->time_of_last_walk >= 10 && object_p->last_b_f_l_r_dir == 2)
                {
                    object_p->movement_state = 2;
                }
                else if (object_p->last_b_f_l_r_dir == 1)
                {
                    object_p->movement_state = 5;
                    object_p->animation_info.tween_from_current = 5;
                }
            }
            else if (object_p->current_move == IDLE_MOVE && !(object_p->break_out_f & 4))
            {
                object_p->movement_state = 0;
            }

            break;

        case 5:
            if (!walk_flag)
            {
                if (g_game_frame_count - object_p->time_of_last_walk < 10 && object_p->last_walk_dir == object_p->walk_dir)
                {
                    object_p->movement_state = 6;
                }
                else
                {
                    object_p->last_walk_dir = object_p->walk_dir;
                    object_p->movement_state = 0;
                }
            }
            else
            {
                if (g_game_frame_count - object_p->time_of_last_walk < 20
                        && object_p->time_of_last_walk - object_p->time_of_previous_walk < 20
                        && object_p->last_abs_walk_yr == object_p->abs_walk_yr && object_p->last_walk_dir == object_p->walk_dir)
                {
                    object_p->movement_state = 7;
                }
            }

            break;

        case 6:
            if (g_game_frame_count - object_p->time_of_last_walk < 20)
            {
                if (object_p->time_of_last_walk - object_p->time_of_previous_walk < 20
                        && object_p->last_abs_walk_yr == object_p->abs_walk_yr)
                {
                    object_p->movement_state = 7;
                }
            }
            else if (object_p->current_move == IDLE_MOVE)
            {
                object_p->movement_state = 0;
            }

            break;

        case 7:
            if (walk_flag)
            {
                if (object_p->last_b_f_l_r_dir == 2)
                {
                    object_p->movement_state = 1;
                    object_p->animation_info.tween_from_current = 5;
                }
            }
            else if (object_p->current_move == IDLE_MOVE && !(object_p->break_out_f & 4))
            {
                object_p->movement_state = 0;
            }

            break;

        case 8:
            if (object_p->animation_info.current_animation == moves_to_anims[object_p->character_type][LAND_MOVE])
            {
                object_p->movement_state = 9;
            }
            else
            {
                if ((object_p->break_out_f & 4) && anim_p_info[object_p->animation_info.current_animation]->flip)
                {
                    object_p->flipped_f = 1 - object_p->flipped_f;
                }

                if (object_p->sDash_Delay)
                {
                    object_p->movement_state = 13;
                }
                else
                {
                    start_tween_move(i, LAND_MOVE, 0, 8);
                    object_p->current_move = EVADE_MOVE;
                    object_p->animation_info.tween_to_move = JUMP_MOVE;
                    object_p->movement_state = 9;
                    object_p->stored_animation = 0;
                }
            }

            break;

        case 9:
            if (!walk_flag)
            {
                if (g_game_frame_count - object_p->time_of_last_walk < 10)
                {
                    object_p->movement_state = 11;
                    object_p->current_move = IDLE_MOVE;
                }
                else
                {
                    object_p->movement_state = 0;
                }
            }
            else if (g_game_frame_count - object_p->time_of_last_walk >= 8)
            {
                object_p->movement_state = 13;
            }

            break;

        case 10:
            if (!walk_flag)
            {
                object_p->movement_state = 0;
            }
            else if (object_p->padd & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft))
            {
                object_p->movement_state = 0;
            }

            break;

        case 11:
            if (object_p->current_move == IDLE_MOVE && !(object_p->break_out_f & 4))
            {
                object_p->movement_state = 10;
            }

            break;

        case 12:
            object_p->movement_state = 11;
            break;

        case 14:
            if (!walk_flag)
            {
                if (g_game_frame_count - object_p->time_of_last_walk < 10)
                {
                    if (!object_p->sDash_Delay)
                    {
                        object_p->movement_state = 15;
                        object_p->current_move = BODGE_MOVE;
                    }
                }
                else if (object_p->current_move == IDLE_MOVE)
                {
                    object_p->movement_state = 0;
                }
            }
            else if ((((object_p->move_direction & 2) && object_p->last_b_f_l_r_dir != 4)
                        || ((object_p->move_direction & 1) && object_p->last_b_f_l_r_dir != 3))
                    && object_p->current_move == IDLE_MOVE)
            {
                object_p->movement_state = 0;
            }

            break;

        case 15:
            if ((g_game_frame_count - object_p->time_of_last_walk >= 20 || object_p->last_abs_walk_yr != object_p->abs_walk_yr)
                    && object_p->current_move == IDLE_MOVE && !(object_p->break_out_f & 4))
            {
                object_p->movement_state = 0;
            }

            break;

        case 16:
            object_p->movement_state = 15;
            break;

        case 17:
            if (walk_flag)
            {
                object_p->movement_state = 18;
            }
            else if (!(object_p->padd & joy_toggle))
            {
                object_p->movement_state = 0;
            }

            break;

        case 2:
        case 18:
            if (!walk_flag)
            {
                object_p->movement_state = 0;
            }

            break;
        }

        object_p->short_dash_f = 0;

        // What navigation_choose_move is to start: 0 stand, 1 walk, 2 run, 3 dash or step
        switch (object_p->movement_state)
        {
        case 2:
            movement = 2;
            object_p->ending_combo_f = 0;
            break;

        case 4:
        case 7:
            movement = 3;

            if (object_p->break_out_f & 4)
            {
                movement = -1;
            }

            break;

        case 8:
        case 9:
        case 13:
        case 14:
            movement = -1;
            break;

        case 11:
        case 12:
        case 15:
        case 16:
            if (object_p->break_out_f & 4)
            {
                movement = -1;
            }
            else
            {
                movement = 3;
                object_p->short_dash_f = 1;
            }

            break;

        case 1:
        case 5:
        case 18:
            movement = 1;
            break;

        default:
            movement = 0;
            break;
        }

        if (movement == -1)
        {
            continue;
        }

        navigation_choose_move(i, object_p, movement, direction);
        speed = Get_Speed(object_p, object_p->animation_info.current_animation);
        vx = 0.0f;
        vz = 0.0f;

        if (object_p->current_move == RUN_MOVE)
        {
            yr = (int) GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);

            if (fabsf(angle_diff(yr, object_p->yr)) > 1024.0f)
            {
                yr += 2048;
            }

            yr += 1024;

            if (yr > 2048)
            {
                yr -= 4096;
            }
            else if (yr < -2048)
            {
                yr += 4096;
            }

            // A run goes where the fighter looks. The angle in yr isn't used here
            vx = speed * -rsin(object_p->yr) / 4096.0f;
            vz = speed * -rcos(object_p->yr) / 4096.0f;
        }
        else if (object_p->current_move == WALK_MOVE || object_p->current_move == EVADE_MOVE)
        {
            float yr;
            int dir;
            float spiral;

            if (object_p->current_move == WALK_MOVE)
            {
                if (object_p->short_dash_f)
                {
                    walk_flag = 1;
                    yr = object_p->short_dash_yr;
                    dir = object_p->short_dash_dir;
                }
                else
                {
                    yr = object_p->abs_walk_yr;
                    dir = object_p->last_b_f_l_r_dir;
                }
            }
            else
            {
                walk_flag = 1;

                if (object_p->short_dash_f)
                {
                    if (object_p->short_dash_yr == 512 || object_p->short_dash_yr == -512)
                    {
                        yr = 0.0f;
                    }
                    else
                    {
                        yr = object_p->short_dash_yr;
                    }

                    dir = object_p->short_dash_dir;
                }
                else
                {
                    yr = object_p->last_dash_yr;
                    dir = object_p->dash_direction;
                }
            }

            switch (object_p->walk_dir)
            {
            case 2:
                spiral = -6.0f;
                break;

            case 3:
            case 5:
                spiral = 4.0f;
                break;

            case 1:
            case 7:
                spiral = -12.0f;
                break;

            default:
                spiral = -4.0f;
                break;
            }

            if (yr > 2048.0f)
            {
                yr -= 4096.0f;
            }

            if (yr < -2048.0f)
            {
                yr += 4096.0f;
            }

            if ((object_p->walk_dir < 0 && ((yr > 512.0f && yr < 1536.0f) || (yr < -512.0f && yr > -1536.0f))) || object_p->walk_dir == 0
                    || object_p->walk_dir == 4)
            {
                // Straight on
                if (yr - 0.0f < -0.5f)
                {
                    vx += speed;
                }
                else
                {
                    vx -= speed;
                }

                if (object_p->move_direction & 2)
                {
                    vxt = vx;
                }
                else
                {
                    vxt = -vx;
                }

                if (object_p->current_move == EVADE_MOVE)
                {
                    yr = object_p->initial_dash_yr;
                }
                else if (object_p->sTurn_To_Face_f)
                {
                    yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3) + 1024.0f;
                }
                else
                {
                    yr = object_p->fLast_Character_Face_Yr;
                }

                if (yr > 2048.0f)
                {
                    yr -= 4096.0f;
                }

                if (yr < -2048.0f)
                {
                    yr += 4096.0f;
                }

                object_p->fLast_Character_Face_Yr = yr;
                vx = vxt * rcos(yr) / 4096.0f;
                vz = -(vxt * rsin(yr) / 4096.0f);

                // A dash goes where the fighter looks
                if (object_p->animation_info.current_animation == dash_ft_list[object_p->character_type])
                {
                    vx = speed * -rsin(object_p->yr) / 4096.0f;
                    vz = speed * -rcos(object_p->yr) / 4096.0f;
                }
                else if (object_p->animation_info.current_animation == dash_bk_list[object_p->character_type])
                {
                    float fYr;                  // our name

                    fYr = object_p->yr;
                    fYr += 2048.0f;

                    // BUG: fYr is what has to stay between -2048 and 2048
                    if (yr > 2048.0f)
                    {
                        yr -= 4096.0f;
                    }

                    if (yr < -2048.0f)
                    {
                        yr += 4096.0f;
                    }

                    vx = speed * -rsin(fYr) / 4096.0f;
                    vz = speed * -rcos(fYr) / 4096.0f;
                }
            }
            else
            {
                // Round the other fighter
                pxVec4f dist_vec;
                float dist;
                float rot;

                tgtGet_Sub_Object_Position(object_p, &sub_object, body_part[object_p->object_number - 1][0], 0, 0, 0);

                tgtGet_Sub_Object_Position(&G_Objects[object_p->object_number ^ 3], &sub_object2, body_part[(object_p->object_number ^ 3) - 1][0], 0,
                        0, 0);

                pxMath_SetFVector(dist_vec, sub_object.x - sub_object2.x, 0.0f, sub_object.z - sub_object2.z, 0.0f);
                dist = sqrtf(dist_vec[0] * dist_vec[0] + dist_vec[2] * dist_vec[2]);

                if (character_seperation - dist < 8.0f)
                {
                    dist = character_seperation - 8.0f;
                }
                else
                {
                    dist += spiral;
                }

                if (dist < collision_range[G_Objects[object_p->object_number ^ 3].character_type] + g_Merged_Collision_Offset)
                {
                    dist = (float) collision_range[G_Objects[object_p->object_number ^ 3].character_type] + (float) g_Merged_Collision_Offset;
                }

                rot = ratan2(dist_vec[2], dist_vec[0]);
                pxMath_SetFVector(dist_vec, rcos(rot) * dist / 4096.0f, 0.0f, rsin(rot) * dist / 4096.0f, 0.0f);
                rot = ratan2(speed * 0.5f, dist) * 6.28318548f / 4096.0f;
                rot *= 2.0f;

                if (object_p->walk_dir < 0)
                {
                    if (((yr < 512.0f && yr > -512.0f) || yr > 1536.0f || yr < -1536.0f) && dir == 4)
                    {
                        rot = -rot;
                    }
                }
                else
                {
                    if ((!object_p->flipped_f && (object_p->walk_dir >= 1 && object_p->walk_dir <= 3))
                            || (object_p->flipped_f == 1 && (object_p->walk_dir >= 5 && object_p->walk_dir <= 7)))
                    {
                        rot = -rot;
                    }
                }

                Rotate2DCoords(rot, dist_vec, dist_vec);
                vx = dist_vec[0] + sub_object2.x - sub_object.x;
                vz = dist_vec[2] + sub_object2.z - sub_object.z;
                G_Objects[object_p->object_number ^ 3].slow_turn_f = 0;
            }
        }

        if (walk_flag)
        {
            CheckCharacterSeperation(object_p, &G_Objects[object_p->object_number ^ 3], character_seperation, vx, vz);
        }
    }

    for (i = 0; i < MAX_PLAYERS; i++)
    {
        if (flag[i])
        {
            continue;
        }

        object_p = &G_Objects[i + 1];

        if (G_Flags2.block_type == 1 || ((object_p->padd & SCE_PADLright) && object_p->yr > 0.0f)
                || ((object_p->padd & SCE_PADLleft) && object_p->yr < 0.0f))
        {
            pre_block(i, object_p);
        }
    }
}

/*
================
Update_Analogue_Navigation

Sets the direction in which a player's left stick is moved in *pPad, and SCE_PADL2 with it. Nothing happens while the stick is switched off
================
*/
void Update_Analogue_Navigation(int player, int *pPad)
{
    PAD_CONTROL_DATA *pGPad;

    pGPad = &joypad_data.pad[player];

    if (!pGPad->analog_enabled)
    {
        return;
    }

    if (pGPad->L_Analog_X < 82)
    {
        *pPad |= SCE_PADLleft | SCE_PADL2;
    }
    else if (pGPad->L_Analog_X > 172)
    {
        *pPad |= SCE_PADLright | SCE_PADL2;
    }

    if (pGPad->L_Analog_Y < 82)
    {
        *pPad |= SCE_PADLup | SCE_PADL2;
    }
    else if (pGPad->L_Analog_Y > 172)
    {
        *pPad |= SCE_PADLdown | SCE_PADL2;
    }
}

/*
================
func_0012AB40

Lets the sticks of both players work like the directions of the pad in the menus: at once when a stick is moved, and every tenth frame while it is
held. ProcessJoypad has to come first
================
*/
void func_0012AB40()
{
    static int iStick_Repeat[2] = { 0, 0 };     // our name; frames until the stick counts again
    int iPad[2] = { 0, 0 };                     // our name
    int i;                                      // our name

    for (i = 0; i < 2; i++)
    {
        Update_Analogue_Navigation(i, &iPad[i]);

        iStick_Repeat[i]--;

        if (iStick_Repeat[i] <= 0)
        {
            joypad_data.pad[i].raw |= iPad[i];
            joypad_data.pad[i].debounced |= iPad[i];
            joypad_data.pad[i].repeat |= iPad[i];
            iStick_Repeat[i] = 10;
        }

        if (!iPad[i])
        {
            iStick_Repeat[i] = 0;
        }
    }
}

/*
================
Set_Walk_Direction

Updates a fighter's walk_dir, saving the previous direction into last_walk_dir unless walk_dir was -1 (unset)
================
*/
void Set_Walk_Direction(G_Object_Type *pObject, int iNew_Direction)
{
    if (pObject->walk_dir != -1)
    {
        pObject->last_walk_dir = pObject->walk_dir;
    }

    pObject->walk_dir = iNew_Direction;
}

/*
================
Set_Fly_Navigation_Breakout

Stops a fighter who is on the move in the air (*pSpeed and his velocity become 0) so that he can do something else
================
*/
void Set_Fly_Navigation_Breakout(G_Object_Type *object_p, float *pSpeed)
{
    if (object_p->state & 0xF00000)
    {
        object_p->animation_info.tween_from_current = 1;
        *pSpeed = 0.0f;
        object_p->vx = 0.0f;
        object_p->vz = 0.0f;
        object_p->vy = 0.0f;
        object_p->state &= ~0xF00000;
        object_p->fDash_Friction = character_speed_list[object_p->character_type]->fDash_Friction;
    }
}

/*
================
Set_Analogue_Walk_Speed

Returns fSpeed, scaled by how far the fighter's analogue sticks are pushed; the stick that is furthest out counts. When neither is, the arrows are
used, and they are full speed. With iWalk_Dir_Flag the speed is lower
================
*/
float Set_Analogue_Walk_Speed(G_Object_Type *pObject, float fSpeed, int iWalk_Dir_Flag)
{
    int ii;
    int Analogue[4];
    PAD_CONTROL_DATA *pGPad;

    pGPad = &joypad_data.pad[pObject->object_number - 1];

    Analogue[0] = abs(pGPad->L_Analog_X - 128);
    Analogue[1] = abs(pGPad->L_Analog_Y - 128);
    Analogue[2] = abs(pGPad->R_Analog_X - 128);
    Analogue[3] = abs(pGPad->R_Analog_Y - 128);

    for (ii = 1; ii < 4; ii++)
    {
        if (Analogue[ii] > Analogue[0])
        {
            Analogue[0] = Analogue[ii];
        }
    }

    if (Analogue[0] >= 45)
    {
        if (Analogue[0] < 60)
        {
            Analogue[0] = 60;
        }

        if (!iWalk_Dir_Flag)
        {
            fSpeed = fSpeed * Analogue[0] / 128.0f;
        }
        else
        {
            fSpeed = fSpeed * Analogue[0] / 178.0f;
        }
    }
    else
    {
        if (!iWalk_Dir_Flag)
        {
            fSpeed = fSpeed * 128.0f / 128.0f;
        }
        else
        {
            fSpeed = fSpeed * 128.0f / 178.0f;
        }
    }

    return fSpeed;
}

/*
================
Super_Meter_Transfer

Lets a player pour the other super meters into one of them, until it is full: L1 with triangle, circle or square chooses which. The buttons are
mirrored between the two players, as their meters are. iPad has the buttons that are held
================
*/
void Super_Meter_Transfer(G_Object_Type *pObject, int iPad)
{
    int iPlayer;
    int iFlag;
    int iTotal;

    iFlag = 0;
    iPlayer = pObject->object_number - 1;

    if (pObject->sSuper_Lock_Timer)
    {
        return;
    }

    if (!pObject->human_f)
    {
        return;
    }

    if (iPad & SCE_PADL1)
    {
        Do_Transfer_Icons(iPlayer);

        if (iPad & SCE_PADRleft)
        {
            if (iPlayer == 0)
            {
                iFlag = 1;
            }
            else
            {
                iFlag = 3;
            }
        }
        else if (iPad & SCE_PADRright)
        {
            if (iPlayer == 0)
            {
                iFlag = 3;
            }
            else
            {
                iFlag = 1;
            }
        }
        else if (iPad & SCE_PADRup)
        {
            iFlag = 2;
        }
    }

    switch (iFlag)
    {
    case 1:
        iTotal = pObject->super1 + pObject->super2;

        if (iTotal > 0x1400)
        {
            pObject->super1 = 0x1400;
            pObject->super2 = iTotal - 0x1400;
        }
        else
        {
            iTotal += pObject->super3;

            if (iTotal > 0x1400)
            {
                pObject->super1 = 0x1400;
                pObject->super2 = 0;
                pObject->super3 = iTotal - 0x1400;
            }
            else
            {
                pObject->super1 = iTotal;
                pObject->super2 = 0;
                pObject->super3 = 0;
            }
        }

        break;

    case 2:
        iTotal = pObject->super2 + pObject->super1;

        if (iTotal > 0x1E00)
        {
            pObject->super2 = 0x1E00;
            pObject->super1 = iTotal - 0x1E00;
        }
        else
        {
            iTotal += pObject->super3;

            if (iTotal > 0x1E00)
            {
                pObject->super2 = 0x1E00;
                pObject->super1 = 0;
                pObject->super3 = iTotal - 0x1E00;
            }
            else
            {
                pObject->super2 = iTotal;
                pObject->super1 = 0;
                pObject->super3 = 0;
            }
        }

        break;

    case 3:
        iTotal = pObject->super3 + pObject->super1;

        if (iTotal > 0x2800)
        {
            pObject->super3 = 0x2800;
            pObject->super1 = iTotal - 0x2800;
        }
        else
        {
            iTotal += pObject->super2;

            if (iTotal > 0x2800)
            {
                pObject->super3 = 0x2800;
                pObject->super1 = 0;
                pObject->super2 = iTotal - 0x2800;
            }
            else
            {
                pObject->super3 = iTotal;
                pObject->super2 = 0;
                pObject->super1 = 0;
            }
        }

        break;
    }
}

/*
================
Check_Large_Rotation

Two steps for an attack that starts while the fighter doesn't face the other one, but should. iFlag 0 returns 1 and remembers it in sLarge_Rotate
when he is more than an eighth of a turn off, iFlag 1 then turns him round at once
================
*/
int Check_Large_Rotation(G_Object_Type *object_p, int iAnim, int iFlag)
{
    float fYr;
    float fDiff;
    G_Object_Type *opp_p;                       // our name

    opp_p = &G_Objects[object_p->last_nearest_player + 1];

    if (!async_info.flag && !in_frontend_f)
    {
        float fX;                               // our name
        float fZ;                               // our name

        // from pelvis to pelvis
        tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[object_p->object_number - 1][0], 0, 0, 0);
        fX = tsobject.x;
        fZ = tsobject.z;
        tgtGet_Sub_Object_Position(opp_p, &tsobject, body_part[opp_p->object_number - 1][0], 0, 0, 0);
        fYr = ratan2(fX - tsobject.x, fZ - tsobject.z);

        switch (iFlag)
        {
        case 0:
            if (anim_p_info[iAnim]->hard_line_f && object_p->current_move != RECOIL_MOVE && object_p->current_move != FALL_MOVE)
            {
                fDiff = fabsf(angle_diff(object_p->yr, fYr));

                if (fDiff > 512.0f)
                {
                    if (!object_p->break_out_f)
                    {
                        set_foot_lock(object_p, 0);
                    }

                    object_p->sLarge_Rotate = 1;
                    return 1;
                }
            }

            break;

        case 1:
            if (object_p->sLarge_Rotate && !(object_p->state & STATE_IN_AIR)
                    && (!(G_Objects[object_p->last_nearest_player + 1].state & STATE_IN_AIR) || !object_p->switch_sides_timer))
            {
                object_p->yr = fYr;
                object_p->hard_object_angle = fYr;
            }

            object_p->sLarge_Rotate = 0;
            break;
        }
    }

    return 0;
}
