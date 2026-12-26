// Anim.cpp -- one frame of the fighters' animations: transitions between them, combos, what follows an animation, falling, landing and sliding

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

int slomo_f = 0;
int abs_to_rel_anim[3705];

/*
================
NullSpecialEffects

Does nothing
================
*/
int NullSpecialEffects()
{
    return 1;
}

/*
================
Update_Animations

Moves the animations of the fighters on by one frame. In a fight, the stored next hits of the combos follow
================
*/
void Update_Animations()
{
    upd_anim1();

    upd_anim2();

    if (!in_frontend_f)
    {
        check_natural();
    }
}

/*
================
check_natural2

Starts the next hit of a combo that was stored while the current animation runs, as soon as one of the ways that this animation has into it allows it:
the frame lies in its range, the character's hits were as long ago as it asks for, and the opponent was not blocking. Pays the super bars that the hit
costs. Returns 1 when the hit was started
================
*/
int check_natural2(G_Object_Type *object_p)
{
    int i;
    int j;
    int canim;
    int t;
    int to_frame;
    int tween_steps;
    int flip;
    int flag;
    int nnat;
    int offset;
    int time;
    int fail;
    int new_anim;

    flag = 0;
    to_frame = 0;
    tween_steps = 0;
    flip = 0;
    canim = object_p->animation_info.current_animation;
    i = object_p->object_number - 1;

    if (object_p->stored_animation && !combo_store[i][object_p->combo_ind_play])
    {
        offset = anim_p_info[canim]->natural_offset;
        nnat = anim_p_info[canim]->natural_num;

        for (j = 0; j < nnat; j++)
        {
            time = 94 - (object_p->natural_p[offset + j].natural_from_frame2 - object_p->natural_p[offset + j].natural_from_frame1);
            fail = 0;

            if (object_p->natural_p[offset + j].natural_continue_if_hit == 1)
            {
                if (time >= object_p->combo_last_hit_timer && time >= object_p->last_was_blocked_count)
                {
                    fail = 1;
                }
            }
            else if (object_p->natural_p[offset + j].natural_continue_if_hit == 2)
            {
                if (time >= object_p->combo_last_hit_timer)
                {
                    fail = 1;
                }

                if (object_p->last_nearest_player != -1 && G_Objects[object_p->last_nearest_player + 1].y < 0.0f)
                {
                    fail = 1;
                }
            }

            if (!fail && object_p->natural_p[offset + j].natural_to_anim == object_p->stored_animation)
            {
                if (object_p->animation_info.tween_f
                        || (object_p->animation_info.frame > object_p->natural_p[offset + j].natural_from_frame1
                            && object_p->animation_info.frame <= object_p->natural_p[offset + j].natural_from_frame2)
                        || (object_p->hold_frame_cnt && object_p->hold_frame_cnt < object_p->natural_p[offset + j].natural_delay))
                {
                    if (!object_p->animation_info.tween_f
                            || object_p->animation_info.tween_steps_count < object_p->natural_p[offset + j].natural_delay)
                    {
                        flag = 1;
                        to_frame = object_p->natural_p[offset + j].natural_to_frame;
                        tween_steps = object_p->natural_p[offset + j].natural_tween_steps;
                        flip = object_p->natural_p[offset + j].natural_flip;
                        break;
                    }
                }
                else
                {
                    object_p->stored_animation_count++;
                }
            }
        }

        if (!flag)
        {
            return 0;
        }

        if (G_Objects[object_p->object_number ^ 3].current_move == RECOIL_MOVE)
        {
            object_p->sCombo_Valid_f = 1;
        }

        object_p->hold_frame_cnt = 0;

        if (anim_p_info[object_p->animation_info.current_animation]->flip != anim_p_info[object_p->stored_animation]->flip)
        {
            object_p->chain_flip_f = 1 - object_p->flipped_f;
            object_p->chain_toflip_f = 1;
        }

        set_to_hip_position(object_p->object_number - 1);
        object_p->animation_info.tween_from_current = 0;

        t = object_p->natural_p[offset + j].natural_locked_part;
        if (!Check_Large_Rotation(object_p, object_p->stored_animation, 0))
        {
            set_foot_lock(object_p, t);
        }

        object_p->animation_info.frame++;
        if (object_p->animation_info.frame > Get_Number_Of_Frames(object_p->animation_info.current_animation) - 1)
        {
            object_p->animation_info.frame = Get_Number_Of_Frames(object_p->animation_info.current_animation) - 1;
        }

        i = object_p->object_number - 1;

        if (object_p->stored_cnode_p->flag & 0x800)
        {
            gSuperBar[i][0].state = 4;
            gSuperBar[i][0].counter = 20;
            object_p->multi_hit_new_f = 1;
            object_p->super1 = 0;
        }

        if (object_p->stored_cnode_p->flag & 0x1000)
        {
            gSuperBar[i][1].state = 4;
            gSuperBar[i][1].counter = 20;
            object_p->multi_hit_new_f = 1;
            object_p->super2 = 0;
        }

        if (object_p->stored_cnode_p->flag & 0x2000)
        {
            gSuperBar[i][2].state = 4;
            gSuperBar[i][2].counter = 20;

            gXMeter[i].action = 3;
            object_p->multi_hit_new_f = 1;
            object_p->super3 = 0;
        }

        if (object_p->stored_cnode_p->flag & 0x4000)
        {
            gSuperBar[i][2].state = 4;
            gSuperBar[i][2].counter = 20;

            gXMeter[i].action = 3;
            object_p->multi_hit_new_f = 1;
            object_p->super1 = 0;
            object_p->super2 = 0;
            object_p->super3 = 0;
        }

        new_anim = CheckForInteraction(object_p, object_p->stored_animation);

        if (new_anim != object_p->stored_animation)
        {
            CalcFrameOffsetAdjust(i, object_p, object_p->animation_info.current_animation, object_p->animation_info.frame, new_anim, 0, 0);

            start_throw_or_tween_animation_immediately(i, new_anim, flip);
        }
        else
        {
            if (anim_p_info[new_anim]->flags & 1)
            {
                set_fly_attack(object_p, new_anim);
            }

            object_p->stored_animation = CheckForGunType(object_p, object_p->stored_node_p, object_p->stored_animation);

            CalcFrameOffsetAdjust(i, object_p, object_p->animation_info.current_animation, object_p->animation_info.frame, object_p->stored_animation,
                    to_frame, tween_steps);

            start_throw_or_tween_animation(object_p->object_number - 1, object_p->stored_animation, to_frame, tween_steps, flip);

            Pre_Scan_Triggers_To_Frame(object_p, object_p->stored_animation, to_frame);
        }

        object_p->natural_counter = 1;
        object_p->stored_animation = 0;
        object_p->stored_animation_count = 0;
        object_p->button_match_count = to_frame - tween_steps - 2;
        object_p->button_play_count = to_frame - tween_steps - 2;

        object_p->current_button_node_p = object_p->stored_node_p;
        object_p->current_buttons_level = object_p->stored_node_level;
        object_p->state = object_p->stored_state;

        if (object_p->current_buttons_level)
        {
            object_p->ending_combo_f = 0;
        }
        else
        {
            object_p->ending_combo_f = 1;
        }
        return 1;
    }

    return 0;
}

/*
================
check_natural

Looks for both fighters whether the next hit of a combo can start now, and counts the hits
================
*/
void check_natural()
{
    int i;
    G_Object_Type *object_p;

    if (!do_kill_f && !intro_f)
    {
        object_p = &G_Objects[1];

        for (i = 0; i < 2; i++)
        {
            if (check_natural2(object_p))
            {
                object_p->sAnim_Combo_Level++;
            }

            object_p++;
        }
    }
}

/*
================
default_end_anim

Goes on when an animation has run out. A move that was stored while it ran starts now, with the super bars that it costs. Otherwise the character
stands, crouches or falls on, and one who has been standing for a while plays one of its idle animations, chosen at random
================
*/
void default_end_anim(int i, G_Object_Type *object_p)
{
    int canim;
    int t;
    int new_anim;
    button_node_tag *cnode_p;

    object_p->state &= ~0x40;

    canim = object_p->animation_info.current_animation;
    if (canim == moves_to_anims[object_p->character_type][IDLE_MOVE])
    {
        object_p->iIdle_Loop_Count++;
        if (object_p->iIdle_Loop_Count > 100)
        {
            object_p->iIdle_Loop_Count = 0;
        }
    }

    if (object_p->throwee != -1)
    {
        G_Objects[object_p->throwee + 1].thrower = -1;
        G_Objects[object_p->throwee + 1].uninteruptable_f = 0;
        object_p->throwee = -1;
        object_p->uninteruptable_f = 0;
    }

    if (object_p->thrower != -1)
    {
        G_Objects[object_p->thrower + 1].throwee = -1;
        G_Objects[object_p->thrower + 1].uninteruptable_f = 0;
        object_p->thrower = -1;
        object_p->uninteruptable_f = 0;
    }

    if (moves_to_anims[object_p->character_type][RISING_ATTACK_TRIANGLE] == object_p->animation_info.current_animation
            || moves_to_anims[object_p->character_type][RISING_ATTACK_CIRCLE] == object_p->animation_info.current_animation
            || moves_to_anims[object_p->character_type][RISING_ATTACK_CROSS] == object_p->animation_info.current_animation
            || moves_to_anims[object_p->character_type][RISING_ATTACK_SQUARE] == object_p->animation_info.current_animation)
    {
        clear_buffered_moves(1 << (object_p->object_number - 1));
    }

    if (object_p->current_move == THROW_MOVE)
    {
        object_p->yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);
    }

    if (object_p->current_move == EVADE_MOVE && (object_p->animation_info.current_animation == nav_anim_lookup[i].dash_ft
                || object_p->animation_info.current_animation == nav_anim_lookup[i].dash_bk))
    {
        object_p->slow_turn_f = 1;
    }

    cnode_p = object_p->stored_cnode_p;

    if (object_p->blocking_to_throw_count && cnode_p && anim_p_info[cnode_p->animation]->throw_rec_anim)
    {
        object_p->stored_animation_count = 0;
    }

    if (object_p->stored_animation_count)
    {
        if (cnode_p->tween_steps)
        {
            object_p->button_play_count = cnode_p->cut_to_frame - (cnode_p->tween_steps - 2);
            object_p->button_match_count = cnode_p->cut_to_frame - (cnode_p->tween_steps - 2);
        }
        else
        {
            object_p->button_play_count = -1;
            object_p->button_match_count = -1;
        }

        if (object_p->animation_info.frame == Get_Number_Of_Frames(object_p->animation_info.current_animation))
        {
            object_p->animation_info.frame--;
        }

        if (!cnode_p)
        {
            start_animation(i, object_p->stored_animation);
            object_p->state |= 0x40;
            object_p->current_move = EVADE_MOVE;
        }
        else
        {
            if (!(object_p->state & STATE_IN_AIR) || (object_p->state & STATE_FLYING))
            {
                if (anim_p_info[object_p->animation_info.current_animation]->hip_move && !object_p->no_move_slide_reset
                        && (!(object_p->break_out_f & 4) || ((object_p->break_out_f & 4) && !(object_p->break_out_f & 2))))
                {
                    set_to_hip_position(object_p->object_number - 1);
                }

                if (cnode_p->tween_steps)
                {
                    if (anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_CROUCHING)
                    {
                        start_move(i, CROUCH_MOVE);
                    }
                    else
                    {
                        start_move(i, IDLE_MOVE);
                    }
                }

                t = 0;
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

                if (object_p->stored_cnode_p->flag & 0x800)
                {
                    gSuperBar[i][0].state = 4;
                    gSuperBar[i][0].counter = 20;
                    object_p->multi_hit_new_f = 1;
                    object_p->super1 = 0;
                }

                if (object_p->stored_cnode_p->flag & 0x1000)
                {
                    gSuperBar[i][1].state = 4;
                    gSuperBar[i][1].counter = 20;
                    object_p->multi_hit_new_f = 1;
                    object_p->super2 = 0;
                }

                if (object_p->stored_cnode_p->flag & 0x2000)
                {
                    gSuperBar[i][2].state = 4;
                    gSuperBar[i][2].counter = 20;

                    gXMeter[i].action = 3;
                    object_p->multi_hit_new_f = 1;
                    object_p->super3 = 0;
                }

                if (object_p->stored_cnode_p->flag & 0x4000)
                {
                    gSuperBar[i][2].state = 4;
                    gSuperBar[i][2].counter = 20;

                    gXMeter[i].action = 3;
                    object_p->multi_hit_new_f = 1;
                    object_p->super1 = 0;
                    object_p->super2 = 0;
                    object_p->super3 = 0;
                }

                if (object_p->hard_line_f)
                {
                    float temp_yr;

                    temp_yr = GetOpponentDirection(object_p->object_number, object_p->object_number ^ 3);

                    if (abs((int) angle_diff(temp_yr, object_p->hard_object_angle)) > 64)
                    {
                        object_p->yr = temp_yr;
                        object_p->hard_line_f = 0;
                    }
                }

                new_anim = CheckForInteraction(object_p, cnode_p->animation);

                if (new_anim != cnode_p->animation)
                {
                    start_throw_or_tween_animation_immediately(i, new_anim, cnode_p->flag);
                }
                else
                {
                    new_anim = CheckForGunType(object_p, cnode_p, new_anim);
                    start_throw_or_tween_animation(i, new_anim, cnode_p->cut_to_frame, cnode_p->tween_steps, cnode_p->flag);

                    if (t)
                    {
                        object_p->animation_info.tween_f = 2;
                    }
                }
            }
        }

        object_p->stored_animation = 0;
        object_p->current_button_node_p = object_p->stored_node_p;
        object_p->current_buttons_level = object_p->stored_node_level;
        object_p->state = object_p->stored_state & ~0x40;
        object_p->last_buttons = object_p->stored_last_buttons;
        object_p->stored_animation_count = 0;

        if (object_p->state & 0x400)
        {
            object_p->state = STATE_CROUCHING;
            set_high_low_state(object_p);
        }

        if (object_p->state & 0x800)
        {
            object_p->state = STATE_STANDING;
            set_high_low_state(object_p);
        }

        if (object_p->current_buttons_level)
        {
            object_p->ending_combo_f = 0;
        }
        else
        {
            object_p->ending_combo_f = 1;
        }
    }
    else
    {
        object_p->ending_combo_f = 0;
        object_p->stored_animation = 0;
        object_p->stored_animation_count = 0;

        if (object_p->state & STATE_FLYING)
        {
            int tween;
            int anim;

            tween = 1;
            anim = -1;

            if (object_p->current_move != JUMP_MOVE)
            {
                anim = moves_to_anims[object_p->character_type][IDLE_MOVE];
                object_p->flying_anim = -1;
                tween = 0;
            }

            if (object_p->state & 0x300000)
            {
                anim = moves_to_anims[object_p->character_type][IDLE_MOVE];
                tween = 0;
            }

            if (object_p->state & 0xC00000)
            {
                anim = moves_to_anims[object_p->character_type][IDLE_MOVE];
                tween = 0;
            }

            if (anim != -1 && anim != object_p->flying_anim)
            {
                set_to_hip_position(i);

                if (tween > 0)
                {
                    start_tween_animation(i, anim, 0, 4);
                }
                else
                {
                    start_animation(i, anim);
                }

                object_p->flying_anim = anim;
                object_p->current_move = JUMP_MOVE;
                object_p->state = STATE_FLYING | STATE_IN_AIR;
            }
        }
        else if (!in_frontend_f && (object_p->y - object_p->floor_height < -0.5f
                    || (anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_IN_AIR))
                && !object_p->animation_info.tween_f)
        {
            if (object_p->animation_info.frame > 0)
            {
                object_p->animation_info.frame--;
            }

            object_p->state = STATE_IN_AIR;
            if (!object_p->interrupt_jump_f)
            {
                object_p->ending_combo_f = 1;
            }

            set_high_low_state(object_p);

            start_tween_move(i, DROP_MOVE, 0, 20);
            object_p->current_move = JUMP_MOVE;
            object_p->animation_info.tween_to_move = JUMP_MOVE + 1;
            return;
        }

        object_p->animation_info.frame = 0;

        if (in_frontend_f)
        {
            return;
        }

        if (object_p->state & STATE_IN_AIR)
        {
            return;
        }

        if ((object_p->padd & joy_crouch) && !(object_p->padd & joy_toggle) && !(object_p->state & STATE_ALTERNATE1)
                && !(object_p->state & STATE_ALTERNATE2))
        {
            set_to_hip_position(i);

            if (anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_CROUCHING)
            {
                start_move(i, CROUCH_MOVE);
            }
            else
            {
                start_move(i, IDLE_MOVE);
                object_p->state = STATE_CROUCHING;

                start_tween_move(i, CROUCH_MOVE, 0, 6);
            }
        }
        else
        {
            if ((anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_CROUCHING) == 0)
            {
                int alt;
                int chance;

                chance = 0;
                if (!intro_f)
                {
                    object_p->idle_timer--;
                }

                if (!object_p->idle_timer && !object_p->idle_loop)
                {
                    for (alt = 0; alt < 4; alt++)
                    {
                        if (object_p->idle_info[alt].anim)
                        {
                            chance += object_p->idle_info[alt].chance;
                        }
                    }

                    if (!chance)
                    {
                        if (!IsCharacterInAnIdleAnimation(object_p))
                        {
                            set_to_hip_position(i);
                        }

                        start_move(i, IDLE_MOVE);

                        object_p->state &= ~0x4000000;
                    }
                    else
                    {
                        chance = rand_pete() % chance;

                        for (alt = 0; alt < 4; alt++)
                        {
                            if (object_p->idle_info[alt].anim)
                            {
                                chance -= object_p->idle_info[alt].chance;

                                if (chance < 0)
                                {
                                    start_animation(i, object_p->idle_info[alt].anim);

                                    object_p->current_move = IDLE_MOVE;

                                    object_p->state |= 0x4000000;

                                    if (!object_p->idle_info[alt].random)
                                    {
                                        object_p->idle_timer = object_p->idle_info[alt].repeat;
                                    }
                                    else
                                    {
                                        object_p->idle_timer =
                                            object_p->idle_info[alt].repeat + rand_pete() % object_p->idle_info[alt].random;
                                    }

                                    if (!object_p->idle_timer)
                                    {
                                        object_p->idle_timer = 1;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                else
                {
                    if (object_p->current_move != IDLE_MOVE)
                    {
                        object_p->idle_timer = 0;

                        ClearHardLineInfo(object_p);
                    }

                    if (!IsCharacterInAnIdleAnimation(object_p))
                    {
                        set_to_hip_position(i);
                    }

                    if (object_p->doing_counter_f)
                    {
                        clear_buffered_moves(1 << i);
                    }

                    if (object_p->state & 0x10000000)
                    {
                        start_tween_move(i, IDLE_MOVE, 0, 4);
                    }
                    else
                    {
                        if (G_Objects[i + 1].current_move == THROW_MOVE)
                        {
                            clear_buffered_moves(1 << (object_p->object_number - 1));
                        }

                        start_move(i, IDLE_MOVE);
                    }

                    object_p->state &= ~0x14000000;
                }
            }
            else
            {
                set_to_hip_position(i);
                start_move(i, CROUCH_MOVE);

                if (anim_p_info[object_p->animation_info.current_animation]->flip)
                {
                    start_tween_move_flip(i, IDLE_MOVE, 0, 6);
                }
                else
                {
                    start_tween_move(i, IDLE_MOVE, 0, 6);
                }
            }
        }
    }
}

/*
================
AdjustYOffsets

Works out y_offset_adjust, by which a character stands higher or lower because its legs are longer or shorter than those of the character whom the
animation was made for. Changes are spread over some frames. Nothing happens in the air and while lying
================
*/
void AdjustYOffsets(G_Object_Type *object_p)
{
    float pelvis_pos;
    float pelvis2;
    float fPelvis_Adjust;
    float fOffset_Adjust;
    float fSteps;

    if (object_p->iPelvis_Height_Offset && !object_p->animation_info.tween_f)
    {
        fPelvis_Adjust = -object_p->iPelvis_Height_Offset;
        object_p->y_offset_adjust = fPelvis_Adjust;
    }
    else if (object_p->animation_info.current_animation != SHARED_SC00_FLT_ANIM
            && object_p->animation_info.current_animation != SHARED_SB00_BNC_ANIM
            && object_p->animation_info.current_animation != SHARED_ZOLD_001_ANIM
            && object_p->animation_info.current_animation != SHARED_ZOLD_002_ANIM
            && object_p->animation_info.current_animation != SHARED_ZOLD_007_ANIM
            && !(anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_IN_AIR))
    {
        if ((object_p->current_move == RECOIL_MOVE || object_p->current_move == GET_UP_MOVE) && object_p->animation_info.tween_f
                && anim_p_info[object_p->animation_info.current_animation]->owner != object_p->character_type
                && anim_p_info[object_p->animation_info.tween_to_animation]->owner == object_p->character_type)
        {
            object_p->y_offset_adjust -= object_p->y_offset_adjust * 0.125f;
        }
        else if ((anim_p_info[object_p->animation_info.current_animation]->iY_Offset_Adjust_f && !object_p->animation_info.tween_f)
                || (object_p->animation_info.tween_f && anim_p_info[object_p->animation_info.tween_to_animation]->iY_Offset_Adjust_f))
        {
            if (!anim_p_info[object_p->animation_info.current_animation]->iY_Offset_Adjust_f)
            {
                fOffset_Adjust = anim_p_info[object_p->animation_info.tween_to_animation]->iY_Offset_Adjust_f;
            }
            else
            {
                fOffset_Adjust = anim_p_info[object_p->animation_info.current_animation]->iY_Offset_Adjust_f;
            }

            object_p->y = object_p->floor_height;

            tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[object_p->object_number - 1][0], 0, 0, 0);

            pelvis_pos = tsobject.y - object_p->floor_height;

            pelvis2 = pelvis_pos * (pelvis_offsets[object_p->character_type] * 582 / fOffset_Adjust) / 65536.0f;

            object_p->y_offset_adjust = (object_p->y_offset_adjust * 3.0f + (pelvis2 - pelvis_pos)) * 0.25f;
        }
        else if ((anim_p_info[object_p->animation_info.current_animation]->owner != object_p->character_type && !object_p->animation_info.tween_f
                    && object_p->y - object_p->floor_height < 0.5f && object_p->y - object_p->floor_height > -0.5f)
                || (anim_p_info[object_p->animation_info.current_animation]->iY_Offset_f && !object_p->animation_info.tween_f))
        {
            object_p->y = object_p->floor_height;

            tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[object_p->object_number - 1][0], 0, 0, 0);

            pelvis_pos = tsobject.y - object_p->floor_height;
            pelvis2 = pelvis_pos * pelvis_offsets[object_p->character_type] / 65536.0f;

            object_p->y_offset_adjust = (object_p->y_offset_adjust * 3.0f + (pelvis2 - pelvis_pos)) * 0.25f;
        }
        else if (object_p->animation_info.tween_f && anim_p_info[object_p->animation_info.current_animation]->shared_end_steps)
        {
            fSteps = anim_p_info[object_p->animation_info.current_animation]->shared_end_steps - 3.0f;
            if (fSteps != 0.0f)
            {
                object_p->y_offset_adjust *= 1.0f - 1.0f / fSteps;
            }
        }
        else
        {
            object_p->y_offset_adjust *= 0.5f;
        }
    }
}

/*
================
upd_anim1

The first part of a frame of animation: adjusts the height, ends the shared animations and calls the function that a character has for its own
animations. Black smoke is left out for a moment while a character dashes on the ground
================
*/
void upd_anim1()
{
    int i;
    G_Object_Type *object_p;
    int animation_type;

    object_p = &G_Objects[1];

    for (i = 0; i < 2; i++, object_p++)
    {
        if ((object_p->hidden_f && !Kill_Time_f && !g_Bamf[i].sDelay) || object_p->dead_f || object_p->character_type == -1)
        {
            continue;
        }

        if (!(loop & 3) && object_p->recent_hits > 0)
        {
            object_p->recent_hits--;
        }

        if (!in_frontend_f)
        {
            AdjustYOffsets(object_p);

            check_shared(i, object_p);

            animation_type = anim_p_info[object_p->animation_info.current_animation]->owner;
        }
        else
        {
            animation_type = object_p->character_type;
        }

        if (!object_p->hold_frame_cnt)
        {
            if (animation_type >= 26)
            {
                SharedAnimControl(object_p, i);
            }
            else if (!in_frontend_f)
            {
                if (object_anim_control[animation_type])
                {
                    object_anim_control[animation_type](object_p, i);
                }
            }
        }

        if (!slomo_f && Living_Players < 3 && (unsigned int) object_p->animation_info.frame < 13
                && (object_p->animation_info.current_animation == dash_bk_list[object_p->character_type]
                    || object_p->animation_info.current_animation == dash_ft_list[object_p->character_type])
                && object_p->y - object_p->floor_height < 0.5f && object_p->y - object_p->floor_height > -0.5f)
        {
            GS_Object_Type mid_object;
            int b_flag;
            int rotation;

            b_flag = black_smoke_f;
            black_smoke_f = 0;

            tgtGet_Sub_Object_Position(object_p, &mid_object, body_part[i][7], 0, 0, 0);

            rotation = (int) (fmodf(object_p->yr, 4096.0f) - 2048.0f);

            // guess: the original tests rotation like this and does nothing more with it. What followed left no code
            if (rotation < 0)
            {
                rotation += 4096;
            }
            else if (rotation > 4096)
            {
                rotation -= 4096;
            }

            if (b_flag)
            {
                black_smoke_f = 1;
            }
        }
    }
}

/*
================
dist_2d

Returns about how long the way (vx, vz) is: the longer part and half of the shorter one
================
*/
float dist_2d(float vx, float vz)
{
    float xv2;
    float zv2;

    xv2 = fabsf(vx);
    zv2 = fabsf(vz);

    if (xv2 > zv2)
    {
        return xv2 + zv2 * 0.5f;
    }

    return zv2 + xv2 * 0.5f;
}

/*
================
do_apex

Does nothing
================
*/
void do_apex(G_Object_Type *object_p)
{
}

/*
================
check_shared

Looks whether the current animation has come to the frame at which it goes over into crouching, falling or standing, and starts that. Whoever held or
was held is let go. Returns 1 when the animation was changed
================
*/
int check_shared(int i, G_Object_Type *object_p)
{
    int canim;
    int move;
    int x;
    int y;
    int z;

    canim = object_p->animation_info.current_animation;
    if ((object_p->padd & joy_crouch) && anim_p_info[canim]->shared_end_crouch_frame
            && anim_p_info[canim]->shared_end_crouch_frame == object_p->animation_info.frame && !object_p->animation_info.tween_f)
    {
        if (object_p->throwee != -1)
        {
            G_Objects[object_p->throwee + 1].thrower = -1;
            G_Objects[object_p->throwee + 1].uninteruptable_f = 0;
            object_p->throwee = -1;
            object_p->uninteruptable_f = 0;
        }
        if (object_p->thrower != -1)
        {
            G_Objects[object_p->thrower + 1].throwee = -1;
            G_Objects[object_p->thrower + 1].uninteruptable_f = 0;
            object_p->thrower = -1;
            object_p->uninteruptable_f = 0;
        }

        object_p->animation_info.frame++;

        if (anim_p_info[canim]->flip && !anim_p_info[canim]->start_flipped)
        {
            start_tween_move_flip(i, CROUCH_MOVE, 0, anim_p_info[object_p->animation_info.current_animation]->shared_end_crouch_steps);
        }
        else
        {
            start_tween_move(i, CROUCH_MOVE, 0, anim_p_info[object_p->animation_info.current_animation]->shared_end_crouch_steps);
        }

        if (anim_p_info[object_p->animation_info.current_animation]->shared_end_crouch_lock != -1)
        {
            set_foot_lock(object_p, anim_p_info[object_p->animation_info.current_animation]->shared_end_crouch_lock);
        }

        object_p->animation_info.tween_f = 2;
        return 1;
    }

    if ((object_p->y - object_p->floor_height > 0.5f || object_p->y - object_p->floor_height < -0.5f
                || (anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_IN_AIR))
            && ((anim_p_info[canim]->shared_end_fly_frame && anim_p_info[canim]->shared_end_fly_frame == object_p->animation_info.frame)
                || (anim_p_info[canim]->shared_end_fly_flipped
                    && object_p->animation_info.frame == Get_Number_Of_Frames(object_p->animation_info.current_animation) - 2))
            && !object_p->animation_info.tween_f)
    {
        if (object_p->throwee != -1)
        {
            G_Objects[object_p->throwee + 1].thrower = -1;
            G_Objects[object_p->throwee + 1].uninteruptable_f = 0;
            object_p->throwee = -1;
            object_p->uninteruptable_f = 0;
        }
        if (object_p->thrower != -1)
        {
            G_Objects[object_p->thrower + 1].throwee = -1;
            G_Objects[object_p->thrower + 1].uninteruptable_f = 0;
            object_p->thrower = -1;
            object_p->uninteruptable_f = 0;
        }

        tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][0], 0, 0, 0);

        if (object_p->fall_gravity)
        {
            move = DROP_MOVE;
        }
        else
        {
            move = FLY_MOVE;
        }

        object_p->state = STATE_IN_AIR;
        object_p->animation_info.tween_from_current = 0;
        object_p->jump_past_apex_f = 1;

        if (anim_p_info[canim]->shared_end_fly_flipped)
        {
            tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][0], 0, 0, 0);

            tgtGet_Frame_Offsets((tgt_Object_Type *) object_p, SHARED_ZOLD_003_ANIM, object_p->animation_info.tween_to_frame, &x, &y, &z);
            object_p->y = tsobject.y - y;
            object_p->yr += 2048.0f;
            start_animation(i, SHARED_ZOLD_003_ANIM);
            tgtAnimate_Object((tgt_Object_Type *) object_p);
            object_p->animation_info.tween_from_current = 7;
        }
        else
        {
            object_p->y = tsobject.y;
            object_p->animation_info.tween_f = 0;
            object_p->animation_info.tween_steps_count = 0;
            object_p->animation_info.animate_f = 2;
            object_p->animation_info.tween_to_animation = 0;
            if (object_p->y != 0.0f && !(anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_IN_AIR))
            {
                object_p->animation_info.locked = 1;
            }
            tgtAnimate_Object((tgt_Object_Type *) object_p);
            object_p->animation_info.locked = 0;
            object_p->tween_lock_part = -1;
            set_to_hip_position(object_p->object_number - 1);
            object_p->animation_info.tween_from_current = 7;
        }

        if (anim_p_info[canim]->flip && !anim_p_info[canim]->start_flipped)
        {
            start_tween_move_flip(i, move, 0, anim_p_info[canim]->shared_end_fly_steps);
        }
        else
        {
            start_tween_move(i, move, 0, anim_p_info[canim]->shared_end_fly_steps);
        }

        object_p->animation_info.tween_to_move = JUMP_MOVE + 1;

        if (anim_p_info[canim]->shared_end_fly_lock != -1)
        {
            set_foot_lock(object_p, anim_p_info[canim]->shared_end_fly_lock);
        }

        object_p->animation_info.tween_f = 2;
        return 1;
    }
    else if (object_p->y - object_p->floor_height < 0.5f && object_p->y - object_p->floor_height > -0.5f
            && ((anim_p_info[canim]->shared_end_frame && anim_p_info[canim]->shared_end_frame == object_p->animation_info.frame)
                || (anim_p_info[canim]->shared_end_flipped
                    && object_p->animation_info.frame == Get_Number_Of_Frames(object_p->animation_info.current_animation) - 1))
            && !object_p->animation_info.tween_f)
    {
        set_to_hip_position(object_p->object_number - 1);
        object_p->animation_info.tween_from_current = 192;

        if (object_p->throwee != -1)
        {
            G_Objects[object_p->throwee + 1].thrower = -1;
            G_Objects[object_p->throwee + 1].uninteruptable_f = 0;
            object_p->throwee = -1;
            object_p->uninteruptable_f = 0;
        }

        if (object_p->thrower != -1)
        {
            G_Objects[object_p->thrower + 1].throwee = -1;
            G_Objects[object_p->thrower + 1].uninteruptable_f = 0;
            object_p->thrower = -1;
            object_p->uninteruptable_f = 0;
        }

        move = IDLE_MOVE;

        if (anim_p_info[canim]->shared_end_flipped)
        {
            object_p->yr += 2048.0f;
            start_animation(i, SHARED_SA60_BAS_ANIM);

            tgtAnimate_Object((tgt_Object_Type *) object_p);
        }
        else
        {
            if (!slomo_f)
            {
                object_p->animation_info.frame++;
            }
        }

        if (anim_p_info[canim]->flip && !anim_p_info[canim]->start_flipped)
        {
            start_tween_move_flip(i, move, 0, anim_p_info[canim]->shared_end_steps);
        }
        else
        {
            start_tween_move(i, move, 0, anim_p_info[canim]->shared_end_steps);
        }

        if (move == DROP_MOVE || move == FLY_MOVE)
        {
            object_p->animation_info.tween_to_move = JUMP_MOVE + 1;
            object_p->current_move = JUMP_MOVE;
        }

        if (anim_p_info[canim]->shared_end_lock != -1)
        {
            set_foot_lock(object_p, anim_p_info[canim]->shared_end_lock);
        }

        object_p->animation_info.tween_f = 2;
        return 1;
    }

    return 0;
}

/*
================
sign

Returns -1, 0 or 1 for a number below zero, zero and above
================
*/
int sign(int t)
{
    if (t < 0)
    {
        return -1;
    }
    return t > 0;
}

/*
================
DoRisingAttack

Returns 0. guess: Do_Rising_Attack took its place
================
*/
int DoRisingAttack(G_Object_Type *object_p)
{
    return 0;
}

/*
================
IsCharacterInAnIdleAnimation

Returns 1 while object_p stands in its own idle animation, in one of the others for idling or in the sliding one
================
*/
int IsCharacterInAnIdleAnimation(G_Object_Type *object_p)
{
    int flag;

    if (object_p->animation_info.tween_f)
    {
        return 0;
    }

    flag = object_p->animation_info.current_animation == moves_to_anims[object_p->character_type][IDLE_MOVE];

    flag |= (object_p->state >> 26) & 1;

    flag |= object_p->animation_info.current_animation == SHARED_SAA0_SLD_ANIM;

    return flag;
}

int AIR_COMBO_PELVIS_OFFSET = 600;

/*
================
upd_anim2

The second part of a frame of animation. Reads the buttons that count while a character is hit, moves the frame or the transition between two
animations on, and when an animation has run out calls what follows it. Then lets the character fall, rise or fly, lands it and slides it along the
ground
================
*/
void upd_anim2()
{
    int i;
    int anim;
    float foot_y;
    G_Object_Type *object_p;
    int ox;
    int oy;
    int oz;
    int animation_type;

    object_p = &G_Objects[1];

    for (i = 0; i < 2; i++, object_p++)
    {
        // Nightcrawler's hold on a frame runs out while he is gone, too
        if (object_p->character_type == 10 && object_p->hidden_f && object_p->hold_frame_cnt > 0)
        {
            object_p->hold_frame_cnt--;
        }

        if ((object_p->hidden_f && !Kill_Time_f) || object_p->dead_f || object_p->character_type == -1)
        {
            continue;
        }

        anim = object_p->animation_info.current_animation;

        if (!in_frontend_f)
        {
            if (object_p->animation_info.frame > anim_p_info[anim]->hit_on_frame - 6
                    && object_p->animation_info.frame < anim_p_info[anim]->hit_on_frame
                    && object_p->unthrowable_f != 1 && anim_p_info[anim]->range != 1500)
            {
                object_p->unthrowable_f = 2;
            }
        }

        if ((object_p->current_move == RECOIL_MOVE || object_p->current_move == FALL_MOVE) && object_p->padd
                && !object_p->reaction_counter_timer)
        {
            if (object_p->padd == SCE_PADR2)
            {
                if ((object_p->state & STATE_IN_AIR) || object_p->current_move == FALL_MOVE)
                {
                    object_p->reaction_counter_move = COUNTER1B_MOVE;
                }
                else
                {
                    object_p->reaction_counter_move = COUNTER1A_MOVE;
                }
                object_p->reaction_counter_timer = 100;
            }
            else if (((object_p->move_direction & 2) && object_p->padd == (SCE_PADLleft | SCE_PADR2))
                    || ((object_p->move_direction & 1) && object_p->padd == (SCE_PADLright | SCE_PADR2)))
            {
                object_p->reaction_counter_move = COUNTER2_MOVE;
                object_p->reaction_counter_timer = 100;
            }
            else if (((object_p->move_direction & 2) && object_p->padd == (SCE_PADLright | SCE_PADR2))
                    || ((object_p->move_direction & 1) && object_p->padd == (SCE_PADLleft | SCE_PADR2)))
            {
                object_p->reaction_counter_move = COUNTER3_MOVE;
                object_p->reaction_counter_timer = 100;
            }
            else if (((object_p->move_direction & 2) || (object_p->move_direction & 1)) && object_p->padd == (SCE_PADLdown | SCE_PADR2))
            {
                object_p->reaction_counter_move = COUNTER1C_MOVE;
                object_p->reaction_counter_timer = 100;
            }
        }

        if (object_p->padd && object_p->current_move == RECOIL_MOVE && object_p->animation_info.frame == object_p->break_out_frame)
        {
            object_p->current_move = IDLE_MOVE;

            object_p->break_out_f |= 4;
        }

        if (gRoundEnd.sequence != -1 && object_p->end_round_frame_hold)
        {
            object_p->animation_info.frame--;
        }

        if (object_p->state & 0x8000000)
        {
            if (object_p->animation_info.current_animation != SHARED_SAA0_SLD_ANIM)
            {
                start_animation(i, SHARED_SAA0_SLD_ANIM);

                object_p->yr = GetOpponentDirection(object_p->object_number, object_p->object_number ^ 3);
            }
        }
        else
        {
            if (object_p->animation_info.current_animation == SHARED_SAA0_SLD_ANIM && object_p->current_move == IDLE_MOVE)
            {
                start_move(i, IDLE_MOVE);
            }
        }

        if (object_p->air_combo_starter_f)
        {
            tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][0], 0, 0, 0);
            object_p->y = tsobject.y + AIR_COMBO_PELVIS_OFFSET;

            set_to_hip_position(i);

            start_animation_at_frame(i, moves_to_anims[object_p->character_type][JUMP_MOVE], 23);

            object_p->ending_combo_f = 0;
            object_p->current_move = JUMP_MOVE;
            object_p->state = STATE_IN_AIR;
            object_p->vy = 0.0f;
            object_p->fall_gravity = 20;
            clear_buffered_moves(1 << i);
            set_high_low_state(object_p);
        }

        if (object_p->current_move == IDLE_MOVE && object_p->idle_end_frame && object_p->animation_info.frame == object_p->idle_end_frame)
        {
            if (object_p->idle_loop)
            {
                object_p->animation_info.frame = object_p->idle_start_frame;

                object_p->idle_loop--;
            }
        }

        if (object_p->alternate_idle_node && (object_p->current_move == CROUCH_MOVE || object_p->current_move == IDLE_MOVE))
        {
            if (object_p->animation_info.frame == object_p->alternate_idle_end_frame)
            {
                object_p->animation_info.frame = object_p->alternate_idle_start_frame - 1;
            }

            if (object_p->animation_info.current_animation == object_p->alternate_stance
                    && object_p->animation_info.frame >= object_p->idle_move_start && object_p->animation_info.frame < object_p->idle_move_end)
            {
                float yr;
                float vx;
                float vz;           // our name

                yr = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);

                yr += 1024.0f;

                if (yr > 2048.0f)
                {
                    yr -= 4096.0f;
                }
                else if (yr < -2048.0f)
                {
                    yr += 4096.0f;
                }

                vx = object_p->idle_move_dist * rcos(yr) / 4096.0f;
                vz = -(object_p->idle_move_dist * rsin(yr) / 4096.0f);

                CheckCharacterSeperation(object_p, &G_Objects[object_p->object_number ^ 3], character_seperation, vx, vz);
            }
        }

        if (object_p->floating)
        {
            object_p->floating = 1;

            if ((object_p->animation_info.current_animation == SHARED_SA30_REC_ANIM && object_p->animation_info.frame == 54)
                    || (object_p->animation_info.current_animation == SHARED_SA40_WAL_ANIM && object_p->animation_info.frame == 30)
                    || (object_p->animation_info.current_animation == SHARED_SA41_WAL_ANIM && object_p->animation_info.frame == 60)
                    || (object_p->animation_info.current_animation == SHARED_SC00_FLT_ANIM && object_p->animation_info.frame == 118)
                    || (object_p->animation_info.current_animation == SHARED_SC10_FLT_ANIM && object_p->animation_info.frame == 38)
                    || (object_p->animation_info.current_animation == 64 && object_p->animation_info.frame == 38)      // no text names this one
                    || (object_p->animation_info.current_animation == SHARED_SC20_FLT_ANIM && object_p->animation_info.frame == 40)
                    || (object_p->animation_info.current_animation == SHARED_SC30_FLT_ANIM && object_p->animation_info.frame == 36)
                    || (object_p->animation_info.current_animation == SHARED_SC42_FLT_ANIM && object_p->animation_info.frame == 43)
                    || (object_p->animation_info.current_animation == SHARED_SC50_FLT_ANIM && object_p->animation_info.frame == 62)
                    || (object_p->animation_info.current_animation == SHARED_SC52_FLT_ANIM && object_p->animation_info.frame == 62)
                    || (object_p->animation_info.current_animation == SHARED_SC54_FLT_ANIM && object_p->animation_info.frame == 62)
                    || (object_p->animation_info.current_animation == SHARED_SC56_FLT_ANIM && object_p->animation_info.frame == 62)
                    || (object_p->animation_info.current_animation == SHARED_SC62_FLT_ANIM && object_p->animation_info.frame == 90)
                    || (object_p->animation_info.current_animation == SHARED_SD00_FKN_ANIM && object_p->animation_info.frame == 26)
                    || (object_p->animation_info.current_animation == SHARED_SD10_FKN_ANIM && object_p->animation_info.frame == 60)
                    || (object_p->animation_info.current_animation == SHARED_SD30_FKN_ANIM && object_p->animation_info.frame == 37)
                    || (object_p->animation_info.current_animation == SHARED_SD31_FKN_ANIM && object_p->animation_info.frame == 37)
                    || (object_p->animation_info.current_animation == SHARED_SD32_FKN_ANIM && object_p->animation_info.frame == 37)
                    || (object_p->animation_info.current_animation == SHARED_SD33_FKN_ANIM && object_p->animation_info.frame == 37)
                    || (object_p->animation_info.current_animation == SHARED_SD50_FKN_ANIM && object_p->animation_info.frame == 28)
                    || (object_p->animation_info.current_animation == SHARED_SE10_FBS_ANIM && object_p->animation_info.frame == 30)
                    || (object_p->animation_info.current_animation == SHARED_SF00_FML_ANIM && object_p->animation_info.frame == 57)
                    || (object_p->animation_info.current_animation == SHARED_SF10_FML_ANIM && object_p->animation_info.frame == 57)
                    || (object_p->animation_info.current_animation == SHARED_SI10_STP_ANIM && object_p->animation_info.frame == 22)
                    || (object_p->animation_info.current_animation == SHARED_SI11_STP_ANIM && object_p->animation_info.frame == 22)
                    || (object_p->animation_info.current_animation == SHARED_SJ40_NEW_ANIM && object_p->animation_info.frame == 87)
                    || (object_p->animation_info.current_animation == SHARED_SJ41_NEW_ANIM && object_p->animation_info.frame == 87)
                    || (object_p->animation_info.current_animation == SHARED_SJ42_NEW_ANIM && object_p->animation_info.frame == 87)
                    || (object_p->animation_info.current_animation == SHARED_SJ43_NEW_ANIM && object_p->animation_info.frame == 87)
                    || (object_p->animation_info.current_animation == SHARED_SJ70_NEW_ANIM && object_p->animation_info.frame == 118))
            {
                object_p->animation_info.frame--;
            }
        }

        if (object_p->combo_anim_f < 0 || in_game_combo_flag[i] < 0)
        {
            if (object_p->linear_tween_delay)
            {
                object_p->linear_tween_delay--;
            }

            if (object_p->hold_frame_cnt > 0)
            {
                object_p->hold_frame_cnt--;
            }
            else
            {
                if (!object_p->animation_info.tween_f || (!object_p->linear_tween_delay && object_p->linear_tween))
                {
                    if (slomo_f)
                    {
                        Global_Half_Frame = loop & 1;
                        if (!Global_Half_Frame)
                        {
                            object_p->animation_info.frame++;
                        }
                    }
                    else
                    {
                        if (object_p->linear_tween)
                        {
                            if (object_p->linear_tween >= 16)
                            {
                                int frames;

                                frames = Get_Number_Of_Frames(object_p->animation_info.current_animation);

                                object_p->linear_tween_value += object_p->linear_tween;

                                if (!object_p->linear_hit_flag || object_p->linear_hit)
                                {
                                    object_p->animation_info.frame += object_p->linear_tween_value >> 4;

                                    if (object_p->animation_info.frame > frames)
                                    {
                                        object_p->animation_info.frame = frames;
                                    }
                                }
                                else
                                {
                                    object_p->animation_info.frame++;
                                }

                                object_p->linear_tween_value &= 0xF;
                            }
                            else
                            {
                                int frames;

                                frames = Get_Number_Of_Frames(object_p->animation_info.current_animation);

                                if (object_p->animation_info.tween_f && object_p->animation_info.tween_steps_count > 1)
                                {
                                    object_p->animation_info.tween_current += object_p->animation_info.tween_step;
                                    object_p->animation_info.tween_step += object_p->tween_accel;
                                    object_p->animation_info.tween_steps_count--;
                                    if (object_p->animation_info.tween_steps_count == 1)
                                    {
                                        Scan_Triggers_To_Frame(object_p, object_p->animation_info.current_animation,
                                                object_p->animation_info.frame, object_p->animation_info.frame + 1);
                                        object_p->animation_info.frame++;
                                        object_p->animation_info.tween_f = 0;
                                    }
                                }
                                else
                                {
                                    if (object_p->linear_tween && object_p->animation_info.frame + 1 < frames)
                                    {
                                        int count;

                                        count = 0;
                                        do
                                        {
                                            object_p->linear_tween_value += object_p->linear_tween;
                                            count++;
                                        }
                                        while (object_p->linear_tween_value < 16);

                                        object_p->linear_tween_value &= 0xF;

                                        if ((!object_p->linear_hit_flag || object_p->linear_hit) && count > 1)
                                        {
                                            start_tween_no_resets_animation(object_p->object_number - 1,
                                                    object_p->animation_info.current_animation,
                                                    object_p->animation_info.frame + 1, count);
                                        }
                                        else
                                        {
                                            object_p->animation_info.frame++;
                                        }
                                    }
                                    else
                                    {
                                        object_p->animation_info.frame++;
                                    }
                                }
                            }
                        }
                        else
                        {
                            object_p->animation_info.frame++;
                        }
                    }
                }
                else
                {
                    object_p->animation_info.tween_current += object_p->animation_info.tween_step;
                    object_p->animation_info.tween_step += object_p->tween_accel;
                    object_p->animation_info.tween_steps_count--;
                    if (object_p->animation_info.tween_steps_count <= 0)
                    {
                        object_p->uninteruptable_f = anim_p_info[object_p->animation_info.tween_to_animation]->uninteruptable;
                        if (object_p->animation_info.tween_to_flip)
                        {
                            object_p->flipped_f = 1 - object_p->flipped_f;
                        }
                        if (object_p->animation_info.locked)
                        {
                            object_p->animation_info.locked = 0;
                            set_to_hip_position(i);
                        }
                        if (object_p->animation_info.tween_f == 2)
                        {
                            object_p->tween_lock_part = -2 - object_p->tween_lock_part;
                        }
                        else
                        {
                            object_p->tween_lock_part = -1;
                        }

                        if ((object_p->y - object_p->floor_height > 0.5f || object_p->y - object_p->floor_height < -0.5f)
                                && (anim_p_info[object_p->animation_info.tween_to_animation]->move_state & STATE_IN_AIR))
                        {
                            tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][0], 0, 0, 0);
                            tgtGet_Frame_Offsets((tgt_Object_Type *) object_p, object_p->animation_info.tween_to_animation,
                                    object_p->animation_info.tween_to_frame, &ox, &oy, &oz);
                            object_p->y = tsobject.y - oy;
                        }

                        object_p->animation_info.tween_f = 0;
                        object_p->animation_info.current_animation = object_p->animation_info.tween_to_animation;
                        object_p->animation_info.frame = object_p->animation_info.tween_to_frame;

                        if (Get_Number_Of_Frames(object_p->animation_info.current_animation) > object_p->animation_info.frame + 1
                                && !object_p->linear_tween)
                        {
                            object_p->animation_info.frame++;
                        }

                        Scan_Triggers_To_Frame(object_p, object_p->animation_info.current_animation, -1, object_p->animation_info.tween_to_frame);

                        if (object_p->reaction_stage)
                        {
                            switch (object_p->reaction_stage)
                            {
                            case 1:
                                object_p->no_move_slide_reset = 1;
                                start_tween_move(i, object_p->reaction_move2, 0, object_p->reaction_tween1);
                                object_p->no_move_slide_reset = 0;

                                object_p->animation_info.frame = 0;

                                object_p->reaction_stage++;

                                object_p->animation_info.tween_to_move = 0;
                                break;
                            case 2:
                                object_p->no_move_slide_reset = 1;
                                if (object_p->y - object_p->floor_height < -0.5f)
                                {
                                    start_tween_move(i, DROP_MOVE, 0, object_p->reaction_tween2);
                                    object_p->current_move = JUMP_MOVE;
                                    object_p->animation_info.tween_to_move = JUMP_MOVE + 1;
                                }
                                else if (anim_p_info[object_p->animation_info.current_animation]->move_state & STATE_CROUCHING)
                                {
                                    start_tween_move(i, CROUCH_MOVE, 0, object_p->reaction_tween2);
                                }
                                else
                                {
                                    start_tween_move(i, IDLE_MOVE, 0, object_p->reaction_tween2);
                                }
                                object_p->no_move_slide_reset = 0;
                                object_p->animation_info.frame = 0;
                                object_p->reaction_move2 = IDLE_MOVE;

                                object_p->reaction_stage = 0;
                                break;
                            }
                        }
                        else if (object_p->animation_info.tween_to_move)
                        {
                            object_p->current_move = (MOVE_ENUM) (object_p->animation_info.tween_to_move - 1);

                            object_p->animation_info.tween_to_move = 0;

                            if (object_p->current_move == IDLE_MOVE)
                            {
                                default_end_anim(i, object_p);
                            }
                            if (object_p->current_move == CROUCH_MOVE)
                            {
                                default_end_anim(i, object_p);
                            }
                        }

                        if (object_p->tween_to_throw_reaction)
                        {
                            float tx;
                            float tz;
                            G_Object_Type *thrower_p;

                            thrower_p = &G_Objects[object_p->thrower + 1];
                            if (object_p->animation_info.current_animation == SHARED_ZOLD_005_ANIM)
                            {
                                start_animation(i, SHARED_ZOLD_006_ANIM);
                            }
                            else
                            {
                                start_animation(i, object_p->tween_to_throw_reaction);
                            }

                            start_tween_animation(i, object_p->tween_to_throw_reaction, 16, 8);
                            anim = object_p->animation_info.current_animation;

                            object_p->x = thrower_p->x;
                            object_p->y = thrower_p->y;
                            object_p->z = thrower_p->z;
                            object_p->xr = thrower_p->xr;
                            object_p->yr = thrower_p->yr;
                            object_p->zr = thrower_p->zr;

                            tgtGet_Frame_Offsets((tgt_Object_Type *) object_p, thrower_p->animation_info.current_animation,
                                    thrower_p->animation_info.frame, &ox, &oy, &oz);

                            tx = -((oz * rcos(thrower_p->yr) - ox * rsin(thrower_p->yr)) / 4096.0f);
                            tz = (ox * rcos(thrower_p->yr) + oz * rsin(thrower_p->yr)) / 4096.0f;

                            object_p->x = thrower_p->x + tx;
                            object_p->z = thrower_p->z + tz;

                            ox = (rcos(object_p->yr + 1024.0f) * oz) >> 12;
                            oz = (-rsin(object_p->yr + 1024.0f) * oz) >> 12;
                            tgtlib_set_to_hip((tgt_Object_Type *) object_p, -ox, -oz);

                            object_p->flipped_f = thrower_p->flipped_f;
                            object_p->chain_toflip_f = 1;
                            tgtAnimate_Object((tgt_Object_Type *) object_p);

                            object_p->tween_to_throw_reaction = 0;

                            object_p->uncollideable_f = 1;
                            thrower_p->uncollideable_f = 1;

                            object_p->thrower = thrower_p->object_number - 1;
                            thrower_p->throwee = object_p->object_number - 1;
                        }
                    }
                }
            }
        }

        if (object_p->current_move == BLOCK_MOVE && (object_p->state & STATE_IN_AIR)
                && (object_p->animation_info.frame >= 20
                    || object_p->animation_info.frame >= Get_Number_Of_Frames(object_p->animation_info.current_animation)))
        {
            object_p->animation_info.frame--;
        }

        if (object_p->animation_info.frame >= Get_Number_Of_Frames(object_p->animation_info.current_animation))
        {
            if (object_p->transition_f)
            {
                int pos1;
                int pos2;

                FindStartPoints(&pos1, &pos2);

                tgtGet_Sub_Object_Position(&G_Objects[0], &sub_object, pos1, 0, 0, 0);

                object_p->y = sub_object.y;
                object_p->floor_height = object_p->y;
            }

            if (object_p->block_stage)
            {
                if (object_p->state & STATE_IN_AIR)
                {
                    from_blk_jump(object_p->object_number - 1, object_p);
                }
                else if (object_p->state & STATE_CROUCHING)
                {
                    from_blk_low(object_p->object_number - 1, object_p);
                }
                else
                {
                    from_blk_high(object_p->object_number - 1, object_p);
                }

                object_p->block_stage = 0;
                continue;
            }

            if (!in_frontend_f)
            {
                if (anim_p_info[anim]->rotate)
                {
                    if (!object_p->flipped_f)
                    {
                        object_p->yr += anim_p_info[anim]->rotate;
                    }
                    else
                    {
                        object_p->yr -= anim_p_info[anim]->rotate;
                    }
                }

                if (object_p->yr > 2048.0f)
                {
                    object_p->yr -= 4096.0f;
                }
                else if (object_p->yr < -2048.0f)
                {
                    object_p->yr += 4096.0f;
                }
            }

            if (object_p->landing_state != -1)
            {
                int anim;

                do
                {
                    anim = object_p->land_anims[object_p->landing_state];

                    if (object_p->sDef_Landing_f == 1 && object_p->landing_state == 0)
                    {
                        anim = object_p->land_anim;
                        object_p->sDef_Landing_f = 0;
                    }

                    if (object_p->sDef_Get_Up_f == 1 && object_p->landing_state == 1)
                    {
                        anim = object_p->get_up_anim;
                        object_p->sDef_Get_Up_f = 0;
                    }

                    if (anim != -1 && (object_p->landing_state != 1 || object_p->energy_meter))
                    {
                        if (anim == 0)
                        {
                            anim = SHARED_SB40_GUP_ANIM;
                        }

                        start_animation_at_frame(i, anim, 0);

                        if (object_p->landing_state == 0)
                        {
                            object_p->current_move = LIE_MOVE;
                            object_p->ending_combo_f = 0;
                            object_p->floating = 0;
                            object_p->last_b_f_l_r_dir = 0;
                        }
                        else
                        {
                            object_p->flipped_f = object_p->chain_flip_f;
                            object_p->current_move = GET_UP_MOVE;
                            object_p->state = STATE_STANDING;
                            object_p->ending_combo_f = 1;
                        }
                    }

                    if (object_p->landing_state == 1 && !object_p->energy_meter)
                    {
                        DEATH_REC Death_Rec;

                        Death_Rec.iAnim = anim;
                        Death_Reaction(object_p->object_number - 1, &Death_Rec, 1);
                        break;
                    }

                    object_p->landing_state++;

                    if (object_p->landing_state == 2)
                    {
                        object_p->landing_state = -1;
                    }
                }
                while (anim == -1 && object_p->landing_state != -1);

                set_high_low_state(object_p);
                clear_buffered_moves(1 << i);
                continue;
            }

            if (!in_frontend_f && ((anim_p_info[anim]->landing & 2) || (anim_p_info[anim]->landing & 4)) && object_p->energy_meter)
            {
                if (anim_p_info[anim]->self_down_time)
                {
                    object_p->down_time = anim_p_info[anim]->self_down_time;
                }
                if (anim_p_info[anim]->landing & 2)
                {
                    start_move(i, GET_UP_MOVE);
                }
                else if (anim_p_info[anim]->landing & 4)
                {
                    start_animation_at_frame(i, SHARED_SB00_BNC_ANIM, 0);

                    object_p->get_up_anim = 0;
                }

                object_p->current_move = LIE_MOVE;
                object_p->ending_combo_f = 0;
                object_p->floating = 0;

                set_high_low_state(object_p);
                object_p->last_b_f_l_r_dir = 0;
                clear_buffered_moves(1 << i);
                continue;
            }

            object_p->trigger_index = 0;
            if (!in_frontend_f)
            {
                animation_type = anim_p_info[object_p->animation_info.current_animation]->owner;
            }
            else
            {
                animation_type = object_p->character_type;
            }

            if (!(object_p->state & STATE_FLYING) && (object_p->y - object_p->floor_height > 0.5f || object_p->y - object_p->floor_height < -0.5f))
            {
                object_p->animation_info.frame--;
            }
            else
            {
                if (object_p->current_move == WALK_MOVE || object_p->current_move == RUN_MOVE)
                {
                    object_p->animation_info.frame = 0;
                }
                else
                {
                    if (animation_type >= 26)
                    {
                        SharedEndAnimControl(object_p, i);
                    }
                    else
                    {
                        if (object_end_anim_control[animation_type])
                        {
                            object_end_anim_control[animation_type](object_p, i);
                        }
                    }
                }
            }

            if (object_p->std_reaction_continuation)
            {
                start_animation(i, object_p->std_reaction_continuation);
                object_p->std_reaction_continuation = 0;
            }
        }

        do_apex(object_p);

        if (object_p->freeze_move_f && object_p->fall_delay)
        {
            if (object_p->vy - 0.0f > 0.5f || object_p->vy - 0.0f < -0.5f)
            {
                object_p->y += object_p->vy * 0.25f;
            }

            object_p->vy += object_p->fall_gravity >> 2;

            if (object_p->y - object_p->floor_height > -0.5f)
            {
                object_p->y -= object_p->vy * 0.25f;
                object_p->vy = 0.0f;
            }

            object_p->x += object_p->vx * 0.25f;
            object_p->vx -= sign((int) object_p->vx);

            if (object_p->fall_delay == 1)
            {
                while (object_p->vy < 0.0f)
                {
                    object_p->vy += object_p->fall_gravity;
                }
            }
        }

        if (object_p->interrupt_jump_f)
        {
            if (object_p->interrupt_jump_step)
            {
                if (object_p->current_move == FALL_MOVE)
                {
                    object_p->y = object_p->interrupt_height - object_p->interrupt_bodge_height;
                }
            }
            else
            {
                if (!object_p->interrupt_jump_count)
                {
                    if (object_p->fall_gravity < object_p->interrupt_gravity_max)
                    {
                        object_p->fall_gravity += object_p->interrupt_gravity_step;

                        if (object_p->fall_gravity > object_p->interrupt_gravity_max)
                        {
                            object_p->fall_gravity = object_p->interrupt_gravity_max;
                        }
                    }
                }
                else
                {
                    object_p->interrupt_jump_count--;
                }
            }
        }

        if (!object_p->fall_delay && !object_p->flyback_f)
        {
            if (slomo_f)
            {
                object_p->y += object_p->vy * 0.5f;

                object_p->vy += object_p->fall_gravity >> 1;
            }
            else
            {
                if (object_p->state & STATE_FLYING)
                {
                    if (object_p->flying_dir)
                    {
                        if (object_p->vy < -48.0f)
                        {
                            object_p->y += -48.0f;
                        }
                        else if (object_p->vy > 48.0f)
                        {
                            object_p->y += 48.0f;
                        }
                        else
                        {
                            object_p->y += object_p->vy;
                        }

                        if (object_p->flying_dir < 0)
                        {
                            object_p->vy -= 16.0f;
                        }
                        else if (object_p->flying_dir > 0)
                        {
                            object_p->vy += 16.0f;
                        }

                        if (object_p->vy <= -96.0f)
                        {
                            object_p->flying_dir = 1;
                        }
                        else if (object_p->vy >= 96.0f)
                        {
                            object_p->flying_dir = -1;
                        }
                        else if (object_p->vy == 0.0f)
                        {
                            object_p->flying_dir = 0;
                        }
                    }
                    else
                    {
                        object_p->y += object_p->vy;

                        if (object_p->y - (object_p->floor_height + -128.0f) > 0.5f)
                        {
                            object_p->y = object_p->floor_height + -128.0f;
                        }
                        else if (object_p->y - (object_p->floor_height + (FAST_FALL_TRANSITION_HEIGHT + 1.0f)) < -0.5f)
                        {
                            object_p->y = object_p->floor_height + (FAST_FALL_TRANSITION_HEIGHT + 1.0f);
                        }
                    }
                }
                else
                {
                    if (!object_p->interrupt_jump_f || !object_p->interrupt_jump_step)
                    {
                        if (object_p->vy != 0.0f)
                        {
                            object_p->y += object_p->vy * 0.5f;
                        }

                        object_p->vy += object_p->fall_gravity >> 1;
                    }
                }
            }
        }

        tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][3], 0, 0, 0);
        foot_y = tsobject.y;
        tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][6], 0, 0, 0);
        if (tsobject.y > foot_y)
        {
            foot_y = tsobject.y;
        }

        tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][0], 0, 0, 0);
        if (tsobject.y > foot_y)
        {
            foot_y = tsobject.y;
        }

        foot_y += object_p->vy;

        Do_Tech_Roll(object_p);
        Do_Rising_Attack(object_p);

        if (foot_y - object_p->floor_height > 0.5f && object_p->current_move == ATTACK_MOVE && (object_p->state & STATE_IN_AIR)
                && (object_p->fall_delay
                    || (anim_p_info[object_p->animation_info.current_animation]->attacker_freeze
                        && object_p->animation_info.frame < anim_p_info[object_p->animation_info.current_animation]->hit_on_frame)))
        {
            object_p->y -= object_p->vy;
            foot_y -= object_p->vy;
        }

        if ((foot_y - object_p->floor_height > 0.5f && object_p->vy != 0.0f && !object_p->transition_time)
                || (object_p->freeze_move_f && object_p->y - object_p->floor_height > 0.5f
                    && (!object_p->fall_delay
                        || object_p->animation_info.frame == Get_Number_Of_Frames(object_p->animation_info.current_animation) - 1)))
        {
            int c;

            object_p->y = object_p->floor_height;
            object_p->vy = 0.0f;
            object_p->flyback_f = 0;
            object_p->fall_gravity = 0;
            object_p->fall_grav_bodge = 0;
            object_p->stored_animation = 0;
            object_p->stored_animation_count = 0;
            object_p->last_wall_hit_count = 0;
            object_p->last_wall_stick = 0;
            object_p->wall_stick = 0;
            object_p->floating = 0;

            object_p->flying_dir = 0;
            object_p->interrupt_jump_f = 0;

            for (c = 0; c < 5; c++)
            {
                G_Objects[object_p->object_number ^ 3].class_info[c] = 0;
            }
            G_Objects[object_p->object_number ^ 3].override_max_f = 0;

            anim = object_p->animation_info.current_animation;

            if (anim_p_info[anim]->rotate)
            {
                if (!object_p->flipped_f)
                {
                    object_p->yr += anim_p_info[anim]->rotate;
                }
                else
                {
                    object_p->yr -= anim_p_info[anim]->rotate;
                }
            }

            if ((object_p->state & STATE_IN_AIR) || (anim_p_info[anim]->landing & 1))
            {
                set_to_hip_position(object_p->object_number - 1);
                clear_buffered_moves(1 << i);

                start_move(i, LAND_MOVE);

                object_p->last_land_time = g_game_frame_count;

                if (!object_p->energy_meter)
                {
                    DEATH_REC Death_Rec;

                    Death_Reaction(i, &Death_Rec, 5);
                }
                else if (object_p->padd & joy_crouch)
                {
                    start_tween_move(i, CROUCH_MOVE, 0, 8);

                    object_p->current_move = CROUCH_MOVE;
                    object_p->slow_turn_f = 1;
                }
                else if (object_p->padd & joy_jump)
                {
                    start_tween_move(i, IDLE_MOVE, 0, 4);
                }
                else
                {
                    start_tween_move(i, IDLE_MOVE, 0, 12);
                    object_p->current_move = IDLE_MOVE;

                    object_p->slow_turn_f = 1;
                }

                object_p->block_stage = 0;
                object_p->slide_steps = 0;
                object_p->start_jump_f = 0;
                object_p->ending_combo_f = 0;
                object_p->state = STATE_STANDING;
                set_high_low_state(object_p);
                object_p->animation_info.tween_from_current = 0;
                Land_Sound(object_p);
            }
            else if (object_p->current_move == FALL_MOVE || (anim_p_info[anim]->landing & 4) || (anim_p_info[anim]->landing & 8))
            {
                object_p->slide_steps = 0;
                object_p->last_wall_hit_count = 0;
                object_p->ground_from_fall_count = 12;

                if (!DoRisingAttack(object_p))
                {
                    if (object_p->get_up_anim > 0 || (object_p->get_up_anim < 0 && object_p->energy_meter))
                    {
                        set_to_hip_position(object_p->object_number - 1);
                        start_animation(i, object_p->land_anim);

                        if (object_p->land_anim == SHARED_SN11_WAL_ANIM)
                        {
                            object_p->yr += 2048.0f;
                            if (object_p->yr > 2048.0f)
                            {
                                object_p->yr -= 4096.0f;
                            }
                            else if (object_p->yr < -2048.0f)
                            {
                                object_p->yr += 4096.0f;
                            }
                        }

                        if (object_p->get_up_anim < 0)
                        {
                            object_p->current_move = GET_UP_MOVE;
                            object_p->state = STATE_STANDING;
                            get_up_count = 0;
                        }
                        else
                        {
                            object_p->delay_to_ground2 = 30;
                            object_p->current_move = LIE_MOVE;
                            object_p->state = STATE_STANDING;
                            get_up_count = 0;
                        }
                    }
                }

                object_p->floating = 0;

                object_p->start_jump_f = 0;
                object_p->ending_combo_f = 0;
                set_high_low_state(object_p);
                object_p->last_b_f_l_r_dir = 0;
                clear_buffered_moves(1 << i);
                Fall_Sound(object_p);
            }
            else if (anim_p_info[anim]->landing & 2)
            {
                if (anim_p_info[anim]->rotate)
                {
                    if (!object_p->flipped_f)
                    {
                        object_p->yr += anim_p_info[anim]->rotate;
                    }
                    else
                    {
                        object_p->yr -= anim_p_info[anim]->rotate;
                    }
                }
                start_animation(i, SHARED_ZOLD_001_ANIM);

                object_p->floating = 0;
                object_p->current_move = LIE_MOVE;
                object_p->start_jump_f = 0;
                object_p->ending_combo_f = 0;
                set_high_low_state(object_p);
                object_p->last_b_f_l_r_dir = 0;
            }

            object_p->fall_gravity = 0;
        }

        if (object_p->flyback_f)
        {
            object_p->slide_friction = -3;
            object_p->slide_steps = 4;
        }

        if ((object_p->y - object_p->floor_height < -0.5f || object_p->current_move == JUMP_MOVE || object_p->slide_steps)
                && !object_p->slide_delay)
        {
            object_p->slide_steps--;

            if (object_p->slide_steps < 0)
            {
                object_p->slide_steps = 0;
            }

            if (!object_p->slide_steps && !(object_p->state & STATE_FLYING))
            {
                object_p->vx = 0.0f;
                object_p->vz = 0.0f;
            }

            if (object_p->state & STATE_IN_AIR)
            {
                CheckCharacterSeperation(object_p, &G_Objects[object_p->object_number ^ 3], character_seperation, object_p->vx, object_p->vz);
            }
            else
            {
                CheckCharacterSeperation(object_p, &G_Objects[object_p->object_number ^ 3], character_seperation, object_p->vx, object_p->vz);
            }

            if (object_p->slide_steps || object_p->floating)
            {
                switch (object_p->slide_friction)
                {
                case -2:
                    object_p->vx -= object_p->vx * 0.015625f;
                    object_p->vz -= object_p->vz * 0.015625f;
                    break;
                case -1:
                    object_p->vx -= object_p->vx * 0.03125f;
                    object_p->vz -= object_p->vz * 0.03125f;
                    break;
                case 0:
                    object_p->vx -= object_p->vx * 0.0625f;
                    object_p->vz -= object_p->vz * 0.0625f;
                    break;
                case 1:
                    object_p->vx -= object_p->vx * 0.125f;
                    object_p->vz -= object_p->vz * 0.125f;
                    break;
                case 2:
                    object_p->vx -= object_p->vx * 0.25f;
                    object_p->vz -= object_p->vz * 0.25f;
                    break;
                case 4:
                    if (object_p->slide_steps > 16)
                    {
                        if (object_p->slide_steps > 21)
                        {
                            object_p->vx = 0.0f;
                            object_p->vz = 0.0f;
                        }
                        object_p->vx += 30.0f;
                        object_p->vz += 30.0f;
                        break;
                    }
                    // falls through
                case 3:
                    object_p->vx -= object_p->vx * 0.5f;
                    object_p->vz -= object_p->vz * 0.5f;
                    break;
                }

                object_p->vx -= sign((int) object_p->vx);
                object_p->vz -= sign((int) object_p->vz);
            }
            else if (object_p->y - object_p->floor_height < 0.5f && object_p->y - object_p->floor_height > -0.5f
                    && object_p->current_move == RECOIL_MOVE)
            {
                object_p->vx -= object_p->vx * 0.125f;
                object_p->vz -= object_p->vz * 0.125f;
                object_p->vx -= sign((int) object_p->vx);
                object_p->vz -= sign((int) object_p->vz);
            }
        }
    }
}

/*
================
from_blk_high

Ends a block while standing: back to idling after a counter, on with blocking while the button is held, or idling
================
*/
void from_blk_high(int i, G_Object_Type *object_p)
{
    if (object_p->counter_count || object_p->after_counter_count)
    {
        start_tween_move(i, IDLE_MOVE, 0, 18);
    }
    else if (object_p->padd & joy_block)
    {
        start_tween_move(i, BLOCK_MOVE, 0, 12);

        if (object_p->blocking_count > 12)
        {
            object_p->hold_frame_cnt = object_p->blocking_count - 12;
        }

        object_p->animation_info.tween_to_move = BLOCK_MOVE + 1;
        object_p->current_move = BLOCK_MOVE;
    }
    else
    {
        object_p->animation_info.frame = 0;
        start_move(i, IDLE_MOVE);
        set_to_hip_position(i);

        if (object_p->blocking_count > 12)
        {
            object_p->hold_frame_cnt = object_p->blocking_count - 12;
        }
    }

    object_p->no_counter_anim_f = 0;
}

/*
================
from_blk_low

Ends a block while crouching: back to crouching after a counter, on with blocking while the button is held, or crouching
================
*/
void from_blk_low(int i, G_Object_Type *object_p)
{
    object_p->animation_info.frame = 0;

    if (object_p->counter_count || object_p->after_counter_count)
    {
        start_tween_move(i, CROUCH_MOVE, 0, 18);

        object_p->current_move = RECOIL_MOVE;
        if (object_p->blocking_count > 18)
        {
            object_p->hold_frame_cnt = object_p->blocking_count - 18;
        }
    }
    else if (object_p->padd & joy_block)
    {
        start_tween_move(i, BLOCK_LOW_MOVE, 0, 12);

        object_p->animation_info.tween_to_move = BLOCK_MOVE + 1;
        object_p->current_move = BLOCK_MOVE;
        if (object_p->blocking_count > 12)
        {
            object_p->hold_frame_cnt = object_p->blocking_count - 12;
        }
    }
    else
    {
        set_to_hip_position(i);
        start_move(i, CROUCH_MOVE);

        if (object_p->blocking_count > 12)
        {
            object_p->hold_frame_cnt = object_p->blocking_count - 12;
        }
    }

    object_p->no_counter_anim_f = 0;
}

/*
================
from_blk_jump

Ends a block in the air: while the button is held, the block for the opponent's direction starts again
================
*/
void from_blk_jump(int i, G_Object_Type *object_p)
{
    object_p->animation_info.frame = 0;

    if (object_p->counter_count || object_p->after_counter_count)
    {
        do_apex(object_p);
        object_p->current_move = RECOIL_MOVE;
    }
    else if (object_p->padd & joy_block)
    {
        int direction;          // our name

        direction = get_reaction_direction(i ^ 1, i);
        start_move(i, (MOVE_ENUM) moves_to_anims[object_p->character_type][block_air_list[direction]]);

        object_p->current_move = BLOCK_MOVE;
    }
    else
    {
        do_apex(object_p);
    }

    object_p->no_counter_anim_f = 0;
}

/*
================
Do_Tech_Roll

Lets a fighter who hits the ground roll away in the direction of the pad: up and down to the sides, left and right forward and back. The animation can
allow it, and after a blow it goes without that, as long as the opponent's attack isn't a throw or one of several hits. The directions are those for
somebody who faces the opponent, so they are exchanged for one who turns the back
================
*/
void Do_Tech_Roll(G_Object_Type *pObject)
{
    int iPlayer;
    int iAnim;                  // our name
    int iMove;                  // our name
    int iBack_f;                // our name
    float x;                    // our name
    float z;                    // our name
    float yr;                   // our name
    G_Object_Type *pOpp;        // our name

    iPlayer = pObject->object_number - 1;
    pOpp = &G_Objects[pObject->last_nearest_player + 1];
    iAnim = 0;
    iMove = -1;

    if ((pObject->bTech_Roll_f == true
                || (pObject->iGround_React_f && !pObject->sStop_Infinite_f && pObject->current_move == RECOIL_MOVE && !pObject->no_tech_roll_f
                    && !G_Objects[pObject->last_nearest_player + 1].sFirst_Hit_Of_Attack_f))
            && (pObject->padd & (SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft)) && pObject->energy_meter)
    {
        tgtGet_Sub_Object_Position(pObject, &tsobject, body_part[iPlayer][0], 0, 0, 0);
        x = tsobject.x;
        z = tsobject.z;
        tgtGet_Sub_Object_Position(pOpp, &tsobject, body_part[pOpp->object_number - 1][0], 0, 0, 0);
        yr = ratan2(x - tsobject.x, z - tsobject.z);

        if (fabsf(angle_diff(yr, pObject->yr)) > 1024.0f)
        {
            iBack_f = 1;
        }
        else
        {
            iBack_f = 0;
        }

        if (pObject->move_direction & 2)
        {
            if (pObject->padd & SCE_PADLup)
            {
                iAnim = !pObject->flipped_f ? SHARED_SA60_RLL_ANIM : SHARED_SA70_RLR_ANIM;
            }
            else if (pObject->padd & SCE_PADLdown)
            {
                iAnim = !pObject->flipped_f ? SHARED_SA70_RLR_ANIM : SHARED_SA60_RLL_ANIM;
            }
            else if (pObject->padd & SCE_PADLleft)
            {
                iMove = TECH_ROLLB_MOVE;
            }
            else
            {
                iMove = TECH_ROLLF_MOVE;
            }
        }
        else
        {
            if (pObject->padd & SCE_PADLup)
            {
                iAnim = !pObject->flipped_f ? SHARED_SA70_RLR_ANIM : SHARED_SA60_RLL_ANIM;
            }
            else if (pObject->padd & SCE_PADLdown)
            {
                iAnim = !pObject->flipped_f ? SHARED_SA60_RLL_ANIM : SHARED_SA70_RLR_ANIM;
            }
            else if (pObject->padd & SCE_PADLleft)
            {
                iMove = TECH_ROLLF_MOVE;
            }
            else
            {
                iMove = TECH_ROLLB_MOVE;
            }
        }

        if (iAnim)
        {
            if (iBack_f)
            {
                if (iAnim == SHARED_SA60_RLL_ANIM)
                {
                    iAnim = SHARED_SA70_RLR_ANIM;
                }
                else
                {
                    iAnim = SHARED_SA60_RLL_ANIM;
                }
            }
            start_animation(iPlayer, iAnim);
        }
        else if (iMove != -1)
        {
            if (iBack_f)
            {
                if (iMove == TECH_ROLLF_MOVE)
                {
                    iMove = TECH_ROLLB_MOVE;
                }
                else
                {
                    iMove = TECH_ROLLF_MOVE;
                }
            }
            start_move(iPlayer, (MOVE_ENUM) iMove);
        }

        pObject->current_move = GET_UP_MOVE;
        pObject->state = STATE_STANDING;
        set_high_low_state(pObject);
        clear_buffered_moves(1 << (pObject->object_number - 1));
        pObject->landing_state = -1;
    }
}

/*
================
Do_Rising_Attack

Lets a character who lies on the ground get up with an attack, one for each of the four buttons if the character has it
================
*/
void Do_Rising_Attack(G_Object_Type *pObject)
{
    int iFlag;
    int iPlayer;            // never read. guess: the name and the value are those of Do_Tech_Roll; something loads object_number here

    iFlag = 0;
    iPlayer = pObject->object_number - 1;

    if (pObject->energy_meter)
    {
        if (pObject->bRising_Attack_f == true)
        {
            if ((pObject->padd & SCE_PADRup) && moves_to_anims[pObject->character_type][RISING_ATTACK_TRIANGLE] != -1)
            {
                start_move(pObject->object_number - 1, RISING_ATTACK_TRIANGLE);
                iFlag = 1;
            }
            else if ((pObject->padd & SCE_PADRright) && moves_to_anims[pObject->character_type][RISING_ATTACK_CIRCLE] != -1)
            {
                start_move(pObject->object_number - 1, RISING_ATTACK_CIRCLE);
                iFlag = 1;
            }
            else if ((pObject->padd & SCE_PADRdown) && moves_to_anims[pObject->character_type][RISING_ATTACK_CROSS] != -1)
            {
                start_move(pObject->object_number - 1, RISING_ATTACK_CROSS);
                iFlag = 1;
            }
            else if ((pObject->padd & SCE_PADRleft) && moves_to_anims[pObject->character_type][RISING_ATTACK_SQUARE] != -1)
            {
                start_move(pObject->object_number - 1, RISING_ATTACK_SQUARE);
                iFlag = 1;
            }

            if (iFlag)
            {
                pObject->current_move = ATTACK_MOVE;
                pObject->state = STATE_STANDING;
                set_high_low_state(pObject);
                clear_buffered_moves(1 << (pObject->object_number - 1));
                pObject->landing_state = -1;
            }
        }
    }
}
