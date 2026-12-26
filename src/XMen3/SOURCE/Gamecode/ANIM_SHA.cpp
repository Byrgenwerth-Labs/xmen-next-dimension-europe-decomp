// ANIM_SHA.cpp -- the animations that all fighters share, and those of the arenas: what happens while they run and at their end

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

/*
================
SharedAnimControl

Is called every frame while an animation runs that belongs to no single fighter
================
*/
void SharedAnimControl(G_Object_Type *object_p, int i)
{
    int anim;
    int frame;

    anim = object_p->animation_info.current_animation;
    frame = object_p->animation_info.frame;

    switch (anim)
    {
    case XMANSION_SJA0_TNZ_ANIM:
        if (frame == 0)
        {
            SetObjectsGroupVisibility(1258, 0);
        }
        break;

    case SHARED_ZOLD_002_ANIM:
        // Slide on, forwards or backwards
        if (object_p->flipped_f)
        {
            object_p->x += rcos(G_Objects[i + 1].yr + 2048.0f) * 60 >> 12;
            object_p->z += -(rsin(G_Objects[i + 1].yr + 2048.0f) * 60) >> 12;
        }
        else
        {
            object_p->x += rcos(G_Objects[i + 1].yr + 0.0f) * 60 >> 12;
            object_p->z += -(rsin(G_Objects[i + 1].yr + 0.0f) * 60) >> 12;
        }
        break;

    case SHARED_SB00_BNC_ANIM:
        object_p->tech_roll = 0;
        break;
    }
}

/*
================
SharedEndAnimControl

Is called when an animation that belongs to no single fighter has run out, and says what the fighter does next. An animation without a rule of its own
goes on with default_end_anim. The end of any of them ends a change to another part of the arena, too
================
*/
void SharedEndAnimControl(G_Object_Type *object_p, int i)
{
    G_Object_Type *opp_p;
    DEATH_REC Death_Rec;
    int iPlayer;

    iPlayer = object_p->object_number - 1;

    switch (object_p->animation_info.current_animation)
    {
    case SHARED_SAA0_SLD_ANIM:
        object_p->animation_info.frame = 0;
        break;

    case SHARED_SA00_END_ANIM:
    case SHARED_SA01_END_ANIM:
    case SHARED_SA02_END_ANIM:
    case SHARED_SA03_END_ANIM:
        Death_Reaction(iPlayer, &Death_Rec, 2);
        break;

    case SHARED_SA90_AIR_ANIM:
    {
        // A throw in the air was broken off: the two fighters part and fall
        float yr;

        opp_p = &G_Objects[object_p->object_number ^ 3];
        yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3) + 1024.0f;
        object_p->x = opp_p->x - (float) object_p->interrupt_dist * rcos(yr) / 4096.0f;
        object_p->z = opp_p->z + (float) object_p->interrupt_dist * rsin(yr) / 4096.0f;
        object_p->y = object_p->interrupt_height;
        object_p->vy = 0.0f;
        object_p->fall_gravity = object_p->interrupt_gravity_init;
        start_animation(i, moves_to_anims[object_p->character_type][JUMP_MOVE]);
        object_p->interrupt_jump_step = 0;
        object_p->interrupt_jump_count = 16;

        opp_p->y = object_p->interrupt_height - object_p->interrupt_bodge_height;
        opp_p->vy = 0.0f;
        opp_p->fall_gravity = object_p->interrupt_gravity_init;
        opp_p->interrupt_jump_step = 0;
        opp_p->interrupt_jump_count = 16;

        campos_init = -1;
        break;
    }

    case MANHATTAN_SJ00_TNZ_ANIM:
    case XMANSION_SJ00_TNZ_ANIM:
        start_move(i, LAND_MOVE);
        break;

    case MANHATTAN_SJ01_TNZ_ANIM:
    case MANHATTAN_SJ11_TNZ_ANIM:
    case XMANSION_SJ01_TNZ_ANIM:
    case XMANSION_SJ71_TNZ_ANIM:
        start_move(i, GET_UP_MOVE);
        break;

    case SHARED_SM31_SEQ_ANIM:
        start_animation(i, SHARED_SB61_GUP_ANIM);
        object_p->current_move = GET_UP_MOVE;
        break;

    case SHARED_SA40_WAL_ANIM:
        object_p->animation_info.frame--;
        break;

    case SHARED_ZOLD_002_ANIM:
        object_p->last_b_f_l_r_dir = 0;
        object_p->delay_to_ground2 = 0;
        object_p->down_time = 0;
        start_animation(i, SHARED_ZOLD_001_ANIM);
        object_p->current_move = LIE_MOVE;
        clear_buffered_moves(1 << i);
        break;

    case SHARED_SA80_EOR_ANIM:
    case SHARED_SC10_FLT_ANIM:
        start_animation(i, SHARED_ZOLD_001_ANIM);
        object_p->last_b_f_l_r_dir = 0;
        object_p->floated_from_ground_count = 0;
        break;

    case SHARED_SB00_BNC_ANIM:
    case SHARED_SB10_BNC_ANIM:
    case SHARED_SB20_BNC_ANIM:
    case SHARED_SB21_BNC_ANIM:
    case SHARED_SB30_BNC_ANIM:
        if (!Death_Reaction(iPlayer, &Death_Rec, 3))
        {
            // Somebody who isn't beaten gets up again
            switch (object_p->animation_info.current_animation)
            {
            case SHARED_SB00_BNC_ANIM:
            case SHARED_SB10_BNC_ANIM:
            case SHARED_SB20_BNC_ANIM:
            case SHARED_SB30_BNC_ANIM:
                start_animation_at_frame(iPlayer, SHARED_SB40_GUP_ANIM, 0);
                break;
            case SHARED_SB21_BNC_ANIM:
                start_animation_at_frame(iPlayer, SHARED_SB60_GUP_ANIM, 0);
                break;
            }

            object_p->flipped_f = object_p->chain_flip_f;
            object_p->current_move = GET_UP_MOVE;
            object_p->state = STATE_STANDING;
            object_p->ending_combo_f = 1;
        }
        break;

    case SHARED_SAB0_LIE_ANIM:
    case SHARED_ZOLD_001_ANIM:
        Death_Reaction(iPlayer, &Death_Rec, 4);
        break;

    case SHARED_SB40_GUP_ANIM:
        object_p->state = STATE_STANDING;
        set_high_low_state(object_p);
        // On to the next case
    case MANHATTAN_SJ10_TNZ_ANIM:
    case MANHATTAN_SJ30_TNZ_ANIM:
    case MANHATTAN_SJ31_TNZ_ANIM:
    case XMANSION_SJ70_TNZ_ANIM:
        start_move(i, IDLE_MOVE);
        break;

    default:
        default_end_anim(i, object_p);
        break;
    }

    if (G_Transition_f)
    {
        EndTransition(object_p);
    }
}
