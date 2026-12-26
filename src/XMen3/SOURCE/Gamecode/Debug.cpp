// Debug.cpp -- throws: who can be thrown, and starting the animations of both fighters; and what an assert prints

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

int ed_event_ind = 0;
int ed_what_ind = 0;
int c_char = 0;
int c_anim = 0;
int c_frame = 0;
int single_step_f = 1;
int gUnpause_assert = 0;
hide_type hide;
int hide_text_f;

/*
================
assert_m

Prints where an assert failed, and stops the program: the loop never ends, unless gUnpause_assert was set from outside, with a debugger
================
*/
void assert_m(char *string1, char *file, char *func, int lin)
{
    volatile int padd;                          // volatile: so the loop stays in an optimised build. It changes nothing

    printf("\nAssert: %s \nFile %s \nFunc %s \nLine %d\n", string1, file, func, lin);

    while (!gUnpause_assert)
    {
        padd = loop;
        loop = padd;
    }
}

/*
================
clear_stuff

Ends what the fighter was doing: holding or being held, throwing, freezing after a hit, waiting for buttons
================
*/
void clear_stuff(int i, G_Object_Type *object_p)
{
    object_p->std_reaction_opp_continuation = 0;
    object_p->std_reaction_continuation = 0;
    object_p->post_attack_f = 0;
    object_p->button_out_f = 0;

    object_p->hitter_freeze = 0;
    object_p->hittee_freeze = 0;
    object_p->tween_lock_part = -1;

    object_p->facing_lock_f = 0;

    if (object_p->throw_hld_hitee != -1)
    {
        G_Objects[object_p->throw_hld_hitee + 1].throw_hld_hitter = -1;
        object_p->throw_hld_hitee = -1;
    }

    if (object_p->throwee != -1)
    {
        G_Objects[object_p->throwee].thrower = -1;      // BUG: the player is the object behind this one, as above
        object_p->throwee = -1;
    }
    if (object_p->thrower != -1)
    {
        G_Objects[object_p->thrower].throwee = -1;      // BUG: the same
        object_p->thrower = -1;
    }

    object_p->tween_to_throw_reaction = 0;
    object_p->throw_anim = 0;
    object_p->body_part_attacking &= 0x10000;

    clear_buffered_moves(1 << i);
}

/*
================
check_air_throw

Whether the throw can be used: the other fighter is high enough and the animation is for throws in the air
================
*/
int check_air_throw(G_Object_Type *object_p, G_Object_Type *throwee_p, int anim)
{
    if (throwee_p->y - (throwee_p->floor_height - 300.0f) < -0.5f && (anim_p_info[anim]->move_state & 0x100))
    {
        return 1;
    }
    return 0;
}

/*
================
check_throw

Looks after throws, once in a frame. An animation with throw_type 2 takes the nearest fighter along when it comes to its throw frame. A fighter who
has begun to grab (throw_anim) picks whom to grab, moves closer for the first 18 frames (10 in the air), and then either throws or
misses. When both grab each other, both are pushed off ("throw break"). The Blob can't be thrown: who tries is pushed off
================
*/
void check_throw()
{
    int anim;
    int i;
    int yr;
    int dx;
    int dz;
    int nearest_player;
    float nearest_dist = 0.0f;
    G_Object_Type *object_p;
    G_Object_Type *throwee_p;
    int ox;
    int oy;
    int oz;
    int ox2;
    int oy2;
    int oz2;
    int throw_frame;
    int opp;
    int height_check_f;

    if (G_Flags2.show_animations)
    {
        return;
    }

    object_p = &G_Objects[1];

    for (i = 0; i < 2; i++, object_p++)
    {
        anim = object_p->animation_info.current_animation;
        throw_frame = anim_p_info[anim]->throw_frame;

        if (anim_p_info[anim]->throw_type == 2)
        {
            Find_Nearest_Player(i, 0.0f, 0.0f, &opp, &nearest_dist);

            if (opp != -1 && throw_frame == object_p->animation_info.frame)
            {
                start_animation_at_frame(opp, anim_p_info[anim]->throw_rec_anim, throw_frame);

                G_Objects[opp + 1].thrower = i;
                G_Objects[opp + 1].animation_info.tween_to_move = 0;
                G_Objects[i + 1].throwee = opp;

                tgtGet_Frame_Offsets((tgt_Object_Type *) object_p, object_p->animation_info.current_animation, object_p->animation_info.frame,
                        &ox, &oy, &oz);

                G_Objects[i + 1].uncollideable_f = 1;
                G_Objects[opp + 1].uncollideable_f = 1;
                G_Objects[opp + 1].x = G_Objects[i + 1].x + (rcos(object_p->yr + 1024.0f) * oz >> 12);
                G_Objects[opp + 1].y = G_Objects[i + 1].y;
                G_Objects[opp + 1].z = G_Objects[i + 1].z + (-rsin(object_p->yr + 1024.0f) * oz >> 12);
                G_Objects[opp + 1].fall_gravity = G_Objects[i + 1].fall_gravity;
                G_Objects[opp + 1].fall_grav_bodge = G_Objects[i + 1].fall_grav_bodge;
                G_Objects[opp + 1].vx = G_Objects[i + 1].vx;
                G_Objects[opp + 1].vy = G_Objects[i + 1].vy;
                G_Objects[opp + 1].vz = G_Objects[i + 1].vz;
                G_Objects[opp + 1].slide_friction = G_Objects[i + 1].slide_friction;
                G_Objects[opp + 1].yr = G_Objects[i + 1].yr;
                G_Objects[opp + 1].flipped_f = G_Objects[i + 1].flipped_f;
            }
        }
    }

    object_p = &G_Objects[1];

    for (i = 0; i < 2; i++, object_p++)
    {
        if (!object_p->throw_anim)
        {
            continue;
        }

        anim = object_p->throw_anim;

        if (object_p->character_type == 5 && object_p->y - object_p->floor_height < 0.5f && object_p->y - object_p->floor_height > -0.5f
                && gpGamePhysic->MindControlStart(object_p))    // Phoenix, on the ground
        {
            anim = PHOENIX_S00_INTR_ANIM;
        }

        anim = CheckForInteraction(object_p, anim);

        if (object_p->attempt_throwee == -1)
        {
            Find_Nearest_Player_Ahead(i, &nearest_player, &nearest_dist);

            object_p->attempt_back_throw_f = 0;

            if (nearest_player != -1
                    && (anim_p_info[anim]->throw_guarantee
                        || (object_p->animation_info.frame < 18
                            && nearest_dist < anim_p_info[anim]->throw_dist2
                            + g_Throw_Range_Offset[G_Objects[nearest_player + 1].character_type]
                            [G_Objects[nearest_player + 1].iFace_Relative_f])))
            {
                object_p->attempt_throwee = nearest_player;
            }
        }

        nearest_player = object_p->attempt_throwee;
        throwee_p = &G_Objects[nearest_player + 1];

        // A throw on the ground needs somebody on the ground, one in the air somebody in the air
        height_check_f = (!(anim_p_info[anim]->move_state & 0x100)
                ? (throwee_p->y - throwee_p->floor_height < 0.5f && throwee_p->y - throwee_p->floor_height > -0.5f)
                : (throwee_p->y - throwee_p->floor_height > 0.5f || throwee_p->y - throwee_p->floor_height < -0.5f)) ? 1 : 0;

        if (object_p->attempt_throwee == -1)
        {
            continue;
        }
        if (object_p->attempt_back_throw_f)
        {
            anim = anim_p_info[anim]->back_throw_anim;
        }

        if (nearest_player != -1 && G_Objects[nearest_player + 1].throw_anim
                && nearest_dist < anim_p_info[anim]->throw_dist2
                + g_Throw_Range_Offset[G_Objects[nearest_player + 1].character_type][G_Objects[nearest_player + 1].iFace_Relative_f])
        {
            int breaker;    // our name; who grabbed later

            if (G_Objects[1].animation_info.frame > G_Objects[2].animation_info.frame)
            {
                breaker = 1;
            }
            else
            {
                breaker = 0;
            }

            func_00164A98(InGame_Text[134], callout_green, breaker);    // "throw break"

            if (!(G_Objects[i + 1].state & STATE_IN_AIR))
            {
                start_animation(i, SHARED_SA20_THW_ANIM);
            }
            else
            {
                start_animation(i, 39);     // the same in the air. The constant is new in this release
            }

            if (!(G_Objects[nearest_player + 1].state & STATE_IN_AIR))
            {
                start_animation(nearest_player, SHARED_SA20_THW_ANIM);
            }
            else
            {
                start_animation(nearest_player, 39);     // the same in the air. The constant is new in this release
            }

            G_Objects[i + 1].current_move = RECOIL_MOVE;
            G_Objects[nearest_player + 1].current_move = RECOIL_MOVE;
            clear_buffered_moves((1 << i) + (1 << nearest_player));

            func_00107928(i, 0, 3);
            func_00107928(nearest_player, 0, 3);
            return;
        }

        if (nearest_dist < anim_p_info[anim]->throw_dist2
                + g_Throw_Range_Offset[G_Objects[nearest_player + 1].character_type][G_Objects[nearest_player + 1].iFace_Relative_f]
                && !anim_p_info[anim]->throw_guarantee && height_check_f
                && ((object_p->animation_info.frame < 18 && !(object_p->state & STATE_IN_AIR))
                    || (object_p->animation_info.frame < 10 && (object_p->state & STATE_IN_AIR))))
        {
            yr = ratan2(throwee_p->x - object_p->x, throwee_p->z - object_p->z);

            tgtGet_Frame_Offsets((tgt_Object_Type *) object_p, anim, 18, &ox, &oy, &oz);
            tgtGet_Frame_Offsets((tgt_Object_Type *) throwee_p, anim_p_info[anim]->throw_rec_anim, 18, &ox2, &oy2, &oz2);
            oz2 -= oz;

            ox = rcos(yr + 1024.0f) * oz2 >> 12;
            oz = -rsin(yr + 1024.0f) * oz2 >> 12;

            tgtGet_Sub_Object_Position(throwee_p, &tsobject, 0, 0, 0, 0);
            ox2 = (int) tsobject.x;
            tgtGet_Sub_Object_Position(object_p, &tsobject, 0, 0, 0, 0);
            ox2 -= (int) tsobject.x;

            dx = ox2 - ox;
            dz = 0;

            if (object_p->animation_info.frame < 18)
            {
                dx = dx / (18 - object_p->animation_info.frame);
                dz = dz / (18 - object_p->animation_info.frame);
            }

            if (!object_p->hold_frame_cnt)
            {
                object_p->x += dx;
                object_p->z += dz;

                object_p->vx = 0.0f;
                object_p->vz = 0.0f;
            }
            continue;
        }

        object_p->throw_anim = 0;
        object_p->attempt_throwee = -1;

        if ((object_p->state & 0x1000) || anim_p_info[anim]->throw_guarantee
                || (!(Kill_Time_f && Killer == nearest_player) && nearest_player != -1 && nearest_dist >= anim_p_info[anim]->throw_dist
                    && nearest_dist < anim_p_info[anim]->throw_dist2
                    + g_Throw_Range_Offset[G_Objects[nearest_player + 1].character_type][G_Objects[nearest_player + 1].iFace_Relative_f]
                    && !throwee_p->uninteruptable_f && !throwee_p->unthrowable_f && !throwee_p->doing_counter_f && throwee_p->thrower == -1
                    && throwee_p->throwee == -1 && height_check_f && !G_Objects[nearest_player + 1].iGround_React_f
                    && (throwee_p->current_move == RUN_MOVE || throwee_p->current_move == IDLE_MOVE || throwee_p->current_move == WALK_MOVE
                        || throwee_p->current_move == BLOCK_MOVE || throwee_p->current_move == EVADE_MOVE || throwee_p->current_move == ATTACK_MOVE
                        || check_air_throw(object_p, throwee_p, anim)
                        || throwee_p->current_move == CROUCH_MOVE || throwee_p->current_move == RECOIL_MOVE)))
        {
            if (throwee_p->character_type == 23)    // Blob
            {
                func_00164A98("unthrowable", callout_white, throwee_p->object_number - 1);

                if (!(object_p->state & STATE_IN_AIR))
                {
                    start_animation(object_p->object_number - 1, SHARED_SA20_THW_ANIM);
                }
                else
                {
                    start_animation(object_p->object_number - 1, 39);     // the same in the air. The constant is new in this release
                }

                object_p->current_move = RECOIL_MOVE;
                clear_buffered_moves(1 << object_p->object_number - 1);

                func_00107928(object_p->object_number - 1, 0, 3);
                return;
            }

            func_00107928(object_p->object_number - 1, 0, 2);

            if (throwee_p->current_move == FALL_MOVE || (throwee_p->state & STATE_STUNNED))
            {
                if (anim_p_info[object_p->animation_info.current_animation]->pad)
                {
                    object_p->multi_hits++;
                }
                else
                {
                    object_p->combo_hits++;
                }
            }
            else
            {
                if (anim_p_info[object_p->animation_info.current_animation]->pad)
                {
                    object_p->multi_hits = 1;
                }
                else
                {
                    object_p->combo_hits = 1;
                }
                object_p->combo_hits_timer = 100;
            }

            object_p->button_play_count = 0;
            object_p->button_match_count = 0;

            throwee_p->yr = GetFaceCharacterAngle(throwee_p->object_number, object_p->object_number);

            gEvadeTimer = 0;

            object_p->vx = 0.0f;
            object_p->vz = 0.0f;

            G_Objects[nearest_player + 1].vx = 0.0f;
            G_Objects[nearest_player + 1].vz = 0.0f;
            G_Objects[nearest_player + 1].counter_f = 0;
            G_Objects[nearest_player + 1].counter_count = 0;

            object_p->vy = 0.0f;
            object_p->fall_gravity = 0;

            object_p->state = STATE_STANDING;
            object_p->interrupt_jump_f = 0;

            throwee_p->vy = 0.0f;
            throwee_p->fall_gravity = 0;

            throwee_p->state = STATE_STANDING;
            throwee_p->interrupt_jump_f = 0;

            object_p->block_stage = 0;
            throwee_p->block_stage = 0;

            if (!(anim_p_info[anim]->move_state & 0x2000))
            {
                hit_total[i] = 0;
                hit_power[i] = 0;
            }

            clear_stuff(nearest_player, throwee_p);

            throwee_p->y = throwee_p->floor_height;
            object_p->y = object_p->floor_height;

            throwee_p->last_hit_with = object_p->animation_info.current_animation;

            for (int c = 0; c < 5; c++)
            {
                object_p->class_info[c] = 0;
            }

            object_p->override_max_f = 0;

            start_canned_animation(i, nearest_player, anim, anim_p_info[anim]->throw_rec_anim);

            if (object_p->character_type == 5 && anim == PHOENIX_S00_INTR_ANIM)
            {
                gpGamePhysic->MindControlSuccess();
            }
            throwee_p->down_time = anim_p_info[anim]->down_time;

            throwee_p->doing_throw_reaction_f = 1;

            if (object_p->interaction_f > 0)
            {
                object_p->interaction_f = -object_p->interaction_f;
            }

            func_0011E610(throwee_p);
            func_00176BF0(throwee_p);
            continue;
        }

        if (anim_p_info[anim]->move_state & 0x100)
        {
            start_move(i, AIR_THROW_MISS_MOVE);
        }
        else
        {
            start_move(i, THROW_MISS_MOVE);
        }

        object_p->current_move = RECOIL_MOVE;

        object_p->interaction_f = 0;
    }
}

/*
================
ForceThrowPositioning

Puts a fighter who is thrown where the thrower is, with the same speed and facing the same way. A thrower in the air is brought to the ground first
================
*/
void ForceThrowPositioning(G_Object_Type *thrower_p, G_Object_Type *throwee_p)
{
    if (thrower_p->state & STATE_IN_AIR)
    {
        thrower_p->y = thrower_p->floor_height;

        thrower_p->fall_gravity = 0;
        thrower_p->fall_grav_bodge = 0;

        thrower_p->interrupt_jump_f = 0;

        thrower_p->vx = 0.0f;
        thrower_p->vy = 0.0f;
        thrower_p->vz = 0.0f;

        thrower_p->slide_friction = 0;

        thrower_p->state = STATE_STANDING;
    }

    throwee_p->x = thrower_p->x;
    throwee_p->y = thrower_p->y;
    throwee_p->z = thrower_p->z;
    throwee_p->fall_gravity = thrower_p->fall_gravity;
    throwee_p->fall_grav_bodge = thrower_p->fall_grav_bodge;
    throwee_p->vx = thrower_p->vx;
    throwee_p->vy = thrower_p->vy;
    throwee_p->vz = thrower_p->vz;
    throwee_p->slide_friction = thrower_p->slide_friction;
    throwee_p->yr = thrower_p->yr;
    throwee_p->flipped_f = thrower_p->flipped_f;
    throwee_p->interrupt_jump_f = 0;

    throwee_p->slide_steps = 0;
    throwee_p->floating = 0;
    throwee_p->current_move = RECOIL_MOVE;
    throwee_p->state = STATE_STANDING;
}

/*
================
start_throw_or_tween_animation

Starts an animation of the player i that may be a throw. A throw begins with the grab, THROW_MISS_MOVE; with flag 0x40, or when the animation can't
miss, both fighters start at once. Any other animation is reached in `steps` steps from the one that runs, or at `frame` right away when steps is 0
flag: 1 turns the animation round, 0x1E marks a counter attack
================
*/
void start_throw_or_tween_animation(int i, int anim, int frame, int steps, int flag)
{
    G_Object_Type *object_p;
    int throwee;

    object_p = &G_Objects[i + 1];

    ASSERT_M(anim>-2, 1036);

    anim = Check_Rogue_Steal(object_p, anim);
    anim = Swap_Bishop_Charge_Attack(object_p, anim);

    object_p->rol_count = 0;
    object_p->block_stage = 0;
    object_p->reaction_stage = 0;
    object_p->landing_state = -1;

    if (anim_p_info[anim]->throw_type == 2)
    {
        throwee = G_Objects[i + 1].last_nearest_player;

        if (throwee != -1)
        {
            G_Objects[throwee + 1].flipped_f = G_Objects[i + 1].flipped_f;
        }
    }

    if ((flag & 0x40) && (object_p->current_move != THROW_MOVE
                || object_p->animation_info.current_animation == moves_to_anims[object_p->character_type][THROW_MISS_MOVE]))
    {
        return;
    }

    if (anim_p_info[anim]->throw_rec_anim && !anim_p_info[anim]->throw_type)
    {
        if (object_p->blocking_to_throw_count)
        {
            return;
        }

        if ((flag & 0x40) || anim_p_info[anim]->throw_guarantee)
        {
            if (anim_p_info[anim]->throw_guarantee)
            {
                throwee = (object_p->object_number ^ 3) - 1;
            }
            else
            {
                throwee = object_p->throwee;
            }

            object_p->no_move_slide_reset = 1;
            G_Objects[throwee + 1].no_move_slide_reset = 1;
            start_animation(i, anim);
            start_animation(throwee, anim_p_info[anim]->throw_rec_anim);
            object_p->no_move_slide_reset = 0;
            G_Objects[throwee + 1].no_move_slide_reset = 0;
            G_Objects[throwee + 1].thrower = i;
            G_Objects[throwee + 1].animation_info.tween_to_move = 0;
            object_p->throwee = throwee;
            G_Objects[throwee + 1].uncollideable_f = 1;
            G_Objects[i + 1].uncollideable_f = 1;

            Pre_Scan_Triggers_To_Frame(object_p, object_p->animation_info.current_animation, 1);

            if (anim_p_info[anim]->throw_guarantee)
            {
                ForceThrowPositioning(object_p, &G_Objects[throwee + 1]);
            }
        }
        else
        {
            if (anim_p_info[anim]->move_state & 0x100)
            {
                start_move(i, AIR_THROW_MISS_MOVE);
            }
            else
            {
                start_move(i, THROW_MISS_MOVE);
            }
            object_p->throw_anim = anim;
            object_p->current_move = THROW_MOVE;
            object_p->attempt_throwee = -1;
        }
    }
    else
    {
        object_p->previous_move = object_p->current_move;
        object_p->current_move = ATTACK_MOVE;

        if (!steps)
        {
            start_animation_at_frame(i, anim, frame);
        }
        else
        {
            if (flag & 0x1E)
            {
                if (object_p->state & STATE_CROUCHING)
                {
                    object_p->current_move = CROUCH_MOVE;
                }
                else
                {
                    object_p->current_move = IDLE_MOVE;
                }

                if (!object_p->counter_count)
                {
                    object_p->counter_f = flag;
                    object_p->counter_count = 16;
                }
            }
            if (object_p->animation_info.tween_f)
            {
                if (!object_p->animation_info.tween_current)
                {
                    tgtAnimate_Object((tgt_Object_Type *) object_p);
                }

                object_p->animation_info.tween_from_current = 5;
            }

            if (flag & 1)
            {
                object_p->node_flip_f = 1;

                start_tween_animation_flip(i, anim, frame, steps);
            }
            else
            {
                start_tween_animation(i, anim, frame, steps);
            }
        }
    }

    if (object_p->state & STATE_LYING)
    {
        object_p->state = STATE_STANDING;
        set_high_low_state(object_p);
    }
}

/*
================
start_throw_or_tween_animation_immediately

The same without steps between the animations
================
*/
void start_throw_or_tween_animation_immediately(int i, int anim, int flag)
{
    G_Object_Type *object_p;
    int throwee;

    object_p = &G_Objects[i + 1];

    ASSERT_M(anim>-2, 1339);

    object_p->rol_count = 0;
    object_p->block_stage = 0;
    object_p->reaction_stage = 0;
    object_p->landing_state = -1;

    if (anim_p_info[anim]->throw_type == 2)
    {
        throwee = G_Objects[i + 1].last_nearest_player;

        if (throwee != -1)
        {
            G_Objects[throwee + 1].flipped_f = G_Objects[i + 1].flipped_f;
        }
    }

    if ((flag & 0x40) && (object_p->current_move != THROW_MOVE
                || object_p->animation_info.current_animation == moves_to_anims[object_p->character_type][THROW_MISS_MOVE]))
    {
        return;
    }

    if (anim_p_info[anim]->throw_rec_anim && !anim_p_info[anim]->throw_type)
    {
        if (object_p->blocking_to_throw_count)
        {
            return;
        }

        if (flag & 0x40)
        {
            throwee = object_p->throwee;
            object_p->no_move_slide_reset = 1;
            G_Objects[throwee + 1].no_move_slide_reset = 1;
            start_animation(i, anim);
            start_animation(throwee, anim_p_info[anim]->throw_rec_anim);
            object_p->no_move_slide_reset = 0;
            G_Objects[throwee + 1].no_move_slide_reset = 0;
            G_Objects[throwee + 1].thrower = i;
            G_Objects[throwee + 1].animation_info.tween_to_move = 0;
            object_p->throwee = throwee;
            G_Objects[throwee + 1].uncollideable_f = 1;
            G_Objects[i + 1].uncollideable_f = 1;
        }
        else
        {
            if (anim_p_info[anim]->move_state & 0x100)
            {
                start_move(i, AIR_THROW_MISS_MOVE);
            }
            else
            {
                start_move(i, THROW_MISS_MOVE);
            }
            object_p->throw_anim = anim;
            object_p->current_move = THROW_MOVE;
            object_p->attempt_throwee = -1;
        }
    }
    else
    {
        object_p->previous_move = object_p->current_move;
        object_p->current_move = ATTACK_MOVE;

        if (flag & 0x1E)
        {
            if (object_p->state & STATE_CROUCHING)
            {
                object_p->current_move = CROUCH_MOVE;
            }
            else
            {
                object_p->current_move = IDLE_MOVE;
            }

            if (!object_p->counter_count)
            {
                object_p->counter_f = flag;
                object_p->counter_count = 16;
            }
        }

        if (flag & 1)
        {
            object_p->node_flip_f = 1;
            start_animation(i, anim);
            object_p->flipped_f = 1;
        }
        else
        {
            start_animation(i, anim);
        }
    }

    if (object_p->state & STATE_LYING)
    {
        object_p->state = STATE_STANDING;
        set_high_low_state(object_p);
    }
}
