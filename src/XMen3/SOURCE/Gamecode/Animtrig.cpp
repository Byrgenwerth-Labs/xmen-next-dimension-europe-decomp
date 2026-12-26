// Animtrig.cpp -- the events that stand in the lists of the animations: when an animation reaches their frame, they are carried out here

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "graphlib.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int trig_last_frame[] = { -1, -1 };
int XAWhenFreePlay = -1;
int XAWaitingForFreeStarted = 0;
int right_left_flip[23] = { 0, 4, 5, 6, 1, 2, 3, 7, 11, 12, 13, 8, 9, 10, 14, 15, 16, 17, 19, 18 };
int show_anim_once_f;

/*
================
Pre_Scan_Triggers_To_Frame

An animation is going to start at frame cframe. Carries out those events of the frames before that must not get lost: freezing, places of the arena
that the attack uses, and the end of a frozen move
================
*/
void Pre_Scan_Triggers_To_Frame(G_Object_Type *object_p, int anim, int cframe)
{
    int frame;
    int event;
    long value;

    ASSERT_M(anim > -2, 151);

    // guess: the 1. The loop tests event at its head and the first test was left out, so event isn't 0 here
    event = 1;

    object_p->trigger_index = 0;

    for (; event; object_p->trigger_index++)
    {
        frame = event_pointers[anim][object_p->trigger_index].frame;
        event = event_pointers[anim][object_p->trigger_index].event;
        value = event_pointers[anim][object_p->trigger_index].value;

        if (frame == -2)
        {
            frame = Get_Number_Of_Frames(anim) - 1;
        }

        if (cframe < frame || frame == -1)
        {
            continue;
        }

        switch (event)
        {
        case INTERACTION_TRIGGER:
            if (object_p->interaction_count < 87)
            {
                object_p->interaction_list[object_p->interaction_count] = value;

                object_p->interaction_count++;
            }
            else
            {
                printf("Interaction buffer overflow!!!\n");
                PX_ASSERT(1==0, 198);
            }
            break;
        case ATTACKER_FREEZE_TRIGGER:
            if (!object_p->hold_frame_cnt)
            {
                object_p->hold_frame_cnt = (value >> 8) & 0xFF;
            }
            object_p->slide_delay = (value >> 16) & 0xFF;
            object_p->fall_delay = (value >> 24) & 0xFF;

            if (!object_p->animation_info.tween_f)
            {
                if (value & 0xFF)
                {
                    start_tween_no_resets_animation(object_p->object_number - 1, object_p->animation_info.current_animation,
                            object_p->animation_info.frame + 1, value & 0xFF);
                }
            }
            break;
        case FREEZE_MOVE_TRIGGER:
            object_p->freeze_move_f = value;
            break;
        }
    }
}

/*
================
Scan_Triggers_To_Frame

Carries out the events of an animation between the frames lframe and cframe, for example when a transition between two animations has skipped them
================
*/
void Scan_Triggers_To_Frame(G_Object_Type *object_p, int anim, int lframe, int cframe)
{
    int frame;
    int event;
    long value;

    ASSERT_M(anim>-2, 286);

    // guess: the 1. The loop tests event at its head and the first test was left out, so event isn't 0 here
    event = 1;

    object_p->trigger_index = 0;

    for (; event; object_p->trigger_index++)
    {
        frame = event_pointers[anim][object_p->trigger_index].frame;
        event = event_pointers[anim][object_p->trigger_index].event;
        value = event_pointers[anim][object_p->trigger_index].value;

        if (frame == -2)
        {
            frame = Get_Number_Of_Frames(anim) - 1;
        }

        if (lframe >= frame || cframe < frame || frame == -1)
        {
            continue;
        }

        general_triggers(object_p, event, value, cframe);

        switch (event)
        {
        case HIT_TRANSITION_TRIGGER:
        {
            int i;

            if (anim != object_p->hit_transition_anim)
            {
                object_p->hit_transition_count = 0;
            }

            for (i = 0; i < object_p->hit_transition_count; i++)
            {
                if (object_p->hit_transitions[i] == value)
                {
                    break;
                }
            }

            ASSERT_M(object_p->hit_transition_count < MAX_HIT_TRANSITIONS, 345);

            if (i == object_p->hit_transition_count)
            {
                object_p->hit_transitions[i] = value;
                object_p->hit_transition_count++;
            }
            break;
        }
        case SUPERMETER_TRIGGER:
            if (frame == 0)
            {
                object_p->inc_supers_on_hit = value << 7;
            }
            break;
        case SUPERMETER256_TRIGGER:
            if (frame == 0)
            {
                object_p->inc_supers_on_hit = (short) value >> 1;
            }
            break;
        case UNLINK_TRIGGER:
            if (object_p->no_energy_f != 1)
            {
                if (object_p->throwee != -1)
                {
                    G_Objects[object_p->throwee + 1].thrower = -1;
                    G_Objects[object_p->throwee + 1].uninteruptable_f = 0;
                    G_Objects[object_p->throwee + 1].ending_throw_f = 1;
                    object_p->throwee = -1;
                }

                if (object_p->thrower != -1)
                {
                    G_Objects[object_p->thrower + 1].throwee = -1;
                    G_Objects[object_p->thrower + 1].uninteruptable_f = 0;
                    object_p->ending_throw_f = 1;
                    object_p->thrower = -1;
                }
            }
            break;
        }
    }
}

/*
================
Copy_Triggers

Hands the triggers that an attack has collected for its opponent over to the opponent
================
*/
void Copy_Triggers(G_Object_Type *attacker_p, G_Object_Type *opp_p)
{
    opp_p->trigger_active = 1;
    opp_p->trigger_count = attacker_p->trigger_count;
    opp_p->trigger_pointer = 0;

    opp_p->trigger_list = attacker_p->trigger_list;
}

/*
================
Do_Triggers

Carries out the events of the frame that a player's animation has just reached: first what the opponent has handed over, then the list of the
animation. general_triggers gets each event too; the kinds that are done here belong to the moment itself, such as sounds, freezing, trails, hit
sprites and shaking pads
================
*/
void Do_Triggers(int character)
{
    int anim;
    int frame;
    int cframe;             // our name
    int event;
    int buzz;
    int shock;
    long value;
    long value2;
    G_Object_Type *object_p;

    if (display_character_animations_f)
    {
        return;
    }

    object_p = &G_Objects[character + 1];

    if (object_p->animation_info.frame == trig_last_frame[character])
    {
        return;
    }
    trig_last_frame[character] = object_p->animation_info.frame;

    if (object_p->animation_info.tween_f || (slomo_f && Global_Half_Frame))
    {
        return;
    }

    cframe = trig_last_frame[character];
    anim = object_p->animation_info.current_animation;
    // guess: the 1. The loop tests event at its head and the first test was left out, so event isn't 0 here
    event = 1;

    if (object_p->trigger_active)
    {
        TRIGGER_INFO *trigger_p;

        trigger_p = &object_p->trigger_list[object_p->trigger_pointer];

        while (object_p->trigger_pointer < object_p->trigger_count)
        {
            if (trigger_p->frame > cframe)
            {
                break;
            }

            general_triggers(object_p, trigger_p->trigger, trigger_p->value, cframe);

            trigger_p++;
            object_p->trigger_pointer++;
        }
    }

    object_p->trigger_index = 0;
    for (; event; object_p->trigger_index++)
    {
        frame = event_pointers[anim][object_p->trigger_index].frame;
        event = event_pointers[anim][object_p->trigger_index].event;

        if (frame == -2)
        {
            frame = Get_Number_Of_Frames(anim) - 1;
        }

        if (frame != cframe || frame == -1)
        {
            continue;
        }

        value = event_pointers[anim][object_p->trigger_index].value;

        general_triggers(object_p, event, value, cframe);

        switch (event)
        {
        case ATTACKER_FREEZE_TRIGGER:
            if (!object_p->hold_frame_cnt)
            {
                object_p->hold_frame_cnt = (value >> 8) & 0xFF;
            }
            object_p->slide_delay = (value >> 16) & 0xFF;
            object_p->fall_delay = (value >> 24) & 0xFF;

            if (!object_p->animation_info.tween_f)
            {
                if (value & 0xFF)
                {
                    start_tween_no_resets_animation(object_p->object_number - 1, object_p->animation_info.current_animation,
                            object_p->animation_info.frame + 1, value & 0xFF);
                }
            }
            break;
        case OPPONENT_FREEZE_TRIGGER:
        {
            G_Object_Type *opp_p;

            if (object_p->last_nearest_player != -1)
            {
                opp_p = &G_Objects[object_p->last_nearest_player + 1];
                opp_p->hold_frame_cnt = value & 0xFF;
                opp_p->slide_delay = (value >> 16) & 0xFF;
                opp_p->fall_delay = (value >> 24) & 0xFF;
            }
            break;
        }
        case ENTER_FLY_TRIGGER:
            object_p->sFlying_Enter_f = value;
            break;
        case EXIT_FLY_TRIGGER:
            object_p->sFlying_Exit_f = value;
            break;
        case COMBO_HITS_TRIGGER:
        {
            static int iLast_Combo_Trig_Frame = 0;

            if (object_p->combo_hits + (short) value < 0 || object_p->combo_hits + (short) value >= 31000)
            {
                object_p->combo_hits = 0;
            }
            else if (g_game_frame_count != iLast_Combo_Trig_Frame)
            {
                object_p->combo_hits += value;
                object_p->combo_hits_timer = 100;
                object_p->combo_last_hit_timer = 100;
            }

            iLast_Combo_Trig_Frame = g_game_frame_count;
            break;
        }
        case ALTERNATE_STANCE_TRIGGER:
            object_p->alternate_stance = (value >> 24) & 0xFFFF;
            object_p->alternate_idle_start_frame = value & 0xFF;
            object_p->alternate_idle_end_frame = (value >> 8) & 0xFF;
            object_p->alternate_idle_node = (value >> 16) & 0xFF;

            if (object_p->alternate_idle_node == 5)
            {
                object_p->state &= ~STATE_ALTERNATE;
                object_p->state |= STATE_ALTERNATE1;

                if (object_p->alternate_stance == object_p->animation_info.current_animation)
                {
                    if (anim_p_info[object_p->alternate_stance]->move_state & STATE_CROUCHING)
                    {
                        object_p->current_move = CROUCH_MOVE;
                    }
                    else
                    {
                        object_p->current_move = IDLE_MOVE;
                    }
                }
            }
            else if (object_p->alternate_idle_node == 6)
            {
                object_p->state &= ~STATE_ALTERNATE;
                object_p->state |= STATE_ALTERNATE2;

                if (object_p->alternate_stance == object_p->animation_info.current_animation)
                {
                    if (anim_p_info[object_p->alternate_stance]->move_state & STATE_CROUCHING)
                    {
                        object_p->current_move = CROUCH_MOVE;
                    }
                    else
                    {
                        object_p->current_move = IDLE_MOVE;
                    }
                }
            }
            else
            {
                object_p->state &= ~STATE_ALTERNATE;
            }

            object_p->alternate_idle_change = 1;

            clear_buffered_moves(1 << (object_p->object_number - 1));
            set_high_low_state(object_p);
            break;
        case DANGER_TRANSITION_TRIGGER:
        {
            short start;                // our name

            start = value;

            if (start)
            {
                if (!g_Dan_Tran.iState)
                {
                    g_Dan_Tran.iState = 1;
                }
            }
            break;
        }
        case TR_ON_OFF_TRIGGER:
            if (!(int) ((value >> 8) & 0xFF))
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.iActive_f = 0;
                g_TR_Trail[character][value & 0xFF].Trail_Data.iCount = 0;
                g_TR_Trail[character][value & 0xFF].Trail_Data.iStart = 0;
                g_TR_Trail[character][value & 0xFF].Trail_Data.iOffset_Index = 0;
                g_TR_Trail[character][value & 0xFF].Trail_Data.iOffset_Count = 0;
                g_TR_Trail[character][value & 0xFF].Trail_Data.iDecay_Count = 0;
                g_TR_Trail[character][value & 0xFF].Trail_Data.iKill_f = 0;
            }
            else
            {
                if (!g_TR_Trail[character][value & 0xFF].Trail_Data.iActive_f)
                {
                    g_TR_Trail[character][value & 0xFF].Trail_Data.iActive_f = 1;
                    g_TR_Trail[character][value & 0xFF].Trail_Data.iCount = 0;
                    g_TR_Trail[character][value & 0xFF].Trail_Data.iStart = 0;
                    g_TR_Trail[character][value & 0xFF].Trail_Data.iOffset_Index = 0;
                    g_TR_Trail[character][value & 0xFF].Trail_Data.iOffset_Count = 0;
                    g_TR_Trail[character][value & 0xFF].Trail_Data.iDecay_Count = 0;
                    g_TR_Trail[character][value & 0xFF].Trail_Data.iKill_f = 0;
                }
            }
            break;
        case TR_BODY_PART_TRIGGER:
            g_TR_Trail[character][value & 0xFF].Trail_Data.iBody_Part[0] = (value >> 8) & 0xFF;
            g_TR_Trail[character][value & 0xFF].Trail_Data.iBody_Part[1] = (value >> 16) & 0xFF;
            break;
        case TR_BODY_PART_FLIP_TRIGGER:
            g_TR_Trail[character][value & 0xFF].Trail_Data.iBody_Part_Flip[0] = (value >> 8) & 0xFF;
            g_TR_Trail[character][value & 0xFF].Trail_Data.iBody_Part_Flip[1] = (value >> 16) & 0xFF;
            break;
        case TR_OFFSET_X_OUT_TRIGGER:
            if (!((int) (value >> 8) & 0xFF))
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Out[0] = -((value >> 16) & 0xFFFF);
            }
            else
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Out[0] = (value >> 16) & 0xFFFF;
            }
            break;
        case TR_OFFSET_Y_OUT_TRIGGER:
            if (!((int) (value >> 8) & 0xFF))
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Out[1] = -((value >> 16) & 0xFFFF);
            }
            else
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Out[1] = (value >> 16) & 0xFFFF;
            }
            break;
        case TR_OFFSET_Z_OUT_TRIGGER:
            if (!((int) (value >> 8) & 0xFF))
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Out[2] = -((value >> 16) & 0xFFFF);
            }
            else
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Out[2] = (value >> 16) & 0xFFFF;
            }
            break;
        case TR_OFFSET_X_INN_TRIGGER:
            if (!((int) (value >> 8) & 0xFF))
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Inn[0] = -((value >> 16) & 0xFFFF);
            }
            else
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Inn[0] = (value >> 16) & 0xFFFF;
            }
            break;
        case TR_OFFSET_Y_INN_TRIGGER:
            if (!((int) (value >> 8) & 0xFF))
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Inn[1] = -((value >> 16) & 0xFFFF);
            }
            else
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Inn[1] = (value >> 16) & 0xFFFF;
            }
            break;
        case TR_OFFSET_Z_INN_TRIGGER:
            if (!((int) (value >> 8) & 0xFF))
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Inn[2] = -((value >> 16) & 0xFFFF);
            }
            else
            {
                g_TR_Trail[character][value & 0xFF].Trail_Data.fPart_Offset_Inn[2] = (value >> 16) & 0xFFFF;
            }
            break;
        case TR_DECAY_TRIGGER:
            g_TR_Trail[character][value & 0xFF].Trail_Data.iDecay_Delay = (value >> 8) & 0xFF;
            g_TR_Trail[character][value & 0xFF].Trail_Data.iDecay_Amount = (value >> 16) & 0xFF;
            break;
        case TR_TEXTURE_ID_TRIGGER:
            g_TR_Trail[character][value & 0xFFFF].Trail_Data.iTex_Number = (value >> 16) & 0xFFFF;
            break;
        case TR_TEXTURE_STRETCH_TRIGGER:
            g_TR_Trail[character][value & 0xFFFF].Trail_Data.iTex_Stretch = (value >> 16) & 0xFFFF;
            break;
        case TR_RGB_OUT_TRIGGER:
            g_TR_Trail[character][value & 0xFF].Trail_Data.iColor_Out[0] = (value >> 8) & 0xFF;
            g_TR_Trail[character][value & 0xFF].Trail_Data.iColor_Out[1] = (value >> 16) & 0xFF;
            g_TR_Trail[character][value & 0xFF].Trail_Data.iColor_Out[2] = (value >> 24) & 0xFF;
            break;
        case TR_RGB_INN_TRIGGER:
            g_TR_Trail[character][value & 0xFF].Trail_Data.iColor_Inn[0] = (value >> 8) & 0xFF;
            g_TR_Trail[character][value & 0xFF].Trail_Data.iColor_Inn[1] = (value >> 16) & 0xFF;
            g_TR_Trail[character][value & 0xFF].Trail_Data.iColor_Inn[2] = (value >> 24) & 0xFF;
            break;
        case FREEZE_MOVE_TRIGGER:
            object_p->freeze_move_f = value;
            break;
        case SUPERMETER_TRIGGER:
            if (object_p->animation_info.frame)
            {
                int iPlayer;            // our name
                int iOpp;
                short inc_supers;       // our name

                iPlayer = object_p->object_number - 1;
                iOpp = object_p->last_nearest_player;

                inc_supers = object_p->inc_supers_on_hit;
                object_p->inc_supers_on_hit = value << 7;

                update_kill_meter(iPlayer, 0, iOpp, 0);

                object_p->inc_supers_on_hit = inc_supers;
            }
            break;
        case BUTTON_OUT_ON_TRIGGER:
            object_p->button_out_f = 1;
            object_p->button_out_steps = value;
            break;
        case BUTTON_OUT_OFF_TRIGGER:
            object_p->button_out_f = 0;
            break;
        case BLUR_EFFECT_TRIGGER:
            gBlurEffect.active_f = 1;
            gBlurEffect.count = value & 0xFF;
            value = value >> 8;
            gBlurEffect.speed = value & 0xFF;
            value = value >> 8;
            gBlurEffect.max_alpha = value & 0xFF;
            value = value >> 8;
            gBlurEffect.expand = value;

            object_p->super_blur_f = 1;
            break;
        case COUNTER_ATTACKER_FREEZE_TRIGGER:
            if (object_p->doing_counter_f)
            {
                if (object_p->hold_frame_cnt)
                {
                    object_p->hold_frame_cnt = (value >> 8) & 0xFF;
                }
                object_p->slide_delay = (value >> 16) & 0xFF;
                object_p->fall_delay = (value >> 24) & 0xFF;

                if (!object_p->animation_info.tween_f)
                {
                    if (value & 0xFF)
                    {
                        start_tween_no_resets_animation(object_p->object_number - 1, object_p->animation_info.current_animation,
                                object_p->animation_info.frame + 1, value & 0xFF);
                    }
                }
            }
            break;
        case COUNTER_OPPONENT_FREEZE_TRIGGER:
            if (object_p->doing_counter_f)
            {
                G_Object_Type *opp_p;

                if (object_p->last_nearest_player != -1)
                {
                    opp_p = &G_Objects[object_p->last_nearest_player + 1];
                    opp_p->hold_frame_cnt = value & 0xFF;
                    opp_p->slide_delay = (value >> 8) & 0xFF;
                    opp_p->fall_delay = (value >> 16) & 0xFF;
                }
            }
            break;
        case COUNTER_UNINTERUPTABLE_TRIGGER:
            if (object_p->doing_counter_f)
            {
                object_p->uninteruptable_f = value;
            }
            break;
        case THROW_POWER_TRIGGER:
            if (character == 0)
            {
                update_kill_meter(character, value << 8, 1, 0);
            }
            else
            {
                update_kill_meter(character, value << 8, 0, 0);
            }
            break;
        case HIT_SPRITE_TRIGGER:
            value2 = value & 0xFFFF;
            if (object_p->flipped_f)
            {
                value2 = right_left_flip[value2 & 0xFF];
            }

            tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[object_p->object_number - 1][value2 & 0xFF], 0, 0, 0);

            StartHitParticle1Effect((int) tsobject.x, (int) tsobject.y, (int) tsobject.z, value >> 16);
            break;
        case HIT_SPRITE_TYPE_TRIGGER:
            object_p->hit_sprite_group = value & 0xFFFF;
            object_p->hit_sprite_type = (value >> 16) & 0xFFFF;
            break;
        case LAUNCH_TRIGGER:
            if (object_p->padd & SCE_PADLup)
            {
                object_p->current_move = IDLE_MOVE;
                check_jump(character, object_p, 4);
                return;
            }
            break;
        case GEN_HITTER_FREEZE_TRIGGER:
        {
            long freeze;
            int freeze_tween;

            if (object_p->post_attack_f && object_p->last_nearest_player != -1)
            {
                int type;

                type = (value >> 24) & 0x1FFFFFF;

                if ((type >> get_reaction_type(object_p->last_nearest_player)) & 1)
                {
                    freeze = value << 40;
                    freeze = freeze >> 40;
                    freeze_tween = freeze & 0x3F;

                    if (freeze_tween)
                    {
                        start_tween_no_resets_animation(object_p->object_number - 1, object_p->animation_info.current_animation,
                                object_p->animation_info.frame + 1, freeze_tween);
                    }

                    object_p->slide_delay = (freeze >> 12) & 0x3F;
                    object_p->fall_delay = (freeze >> 18) & 0x3F;
                    object_p->hold_frame_cnt = (freeze >> 6) & 0x3F;
                }
            }
            break;
        }
        case GEN_SKIP_POST_ATTACK_TRIGGER:
            if (object_p->post_attack_f && object_p->last_nearest_player != -1)
            {
                int type;

                type = (value >> 24) & 0x1FFFFFF;

                if ((type >> get_reaction_type(object_p->last_nearest_player)) & 1)
                {
                    value = value & 0xFF;
                    value += object_p->animation_info.frame;

                    if (value > Get_Number_Of_Frames(anim) - 1)
                    {
                        value = Get_Number_Of_Frames(anim) - 1;
                    }

                    while (object_p->animation_info.frame < value)
                    {
                        object_p->animation_info.frame++;

                        if (check_natural2(object_p))
                        {
                            return;
                        }
                    }
                }
            }
            break;
        case GEN_OPPONENT_FRAME_SKIP_TRIGGER:
        {
            TRIGGER_INFO *trigger_p;

            ASSERT_M(object_p->trigger_count < MAX_TRIGGER_COUNT, 1450);

            if (object_p->trigger_ref_frame != cframe)
            {
                object_p->trigger_count = 0;
                object_p->trigger_pointer = 0;
                object_p->trigger_ref_frame = cframe;
            }

            trigger_p = &object_p->trigger_list[object_p->trigger_count];
            trigger_p->trigger = GEN_FRAME_SKIP_TRIGGER;
            trigger_p->frame = (value >> 25) & 0xFF;
            trigger_p->value = value;

            object_p->trigger_count++;
            break;
        }
        case BREAK_OUT_TRIGGER:
            object_p->break_out_f = value;
            break;
        case OPPONENT_BREAK_OUT_TRIGGER:
            object_p->break_out_frame = value;
            break;
        case AIR_COMBO_STARTER_TRIGGER:
            object_p->air_combo_starter_f = value;
            break;
        case HIT_TRANSITION_TRIGGER:
        {
            int i;

            for (i = 0; i < object_p->hit_transition_count; i++)
            {
                if (object_p->hit_transitions[i] == value)
                {
                    break;
                }
            }

            ASSERT_M(object_p->hit_transition_count < MAX_HIT_TRANSITIONS, 1560);

            if (i == object_p->hit_transition_count)
            {
                object_p->hit_transitions[i] = value;

                object_p->hit_transition_count++;
            }
            break;
        }
        case SKIP_TRIGGER:
            object_p->animation_info.frame += value & 0xFF;

            if (object_p->animation_info.frame > Get_Number_Of_Frames(anim) - 1)
            {
                object_p->animation_info.frame = Get_Number_Of_Frames(anim) - 1;
            }
            break;
        case SOUND_TRIGGER:
        {
            int soundNum;
            int pitch;
            int chance;
            int vol;
            pxVec4f pos;

            if (!hide_trigger_sound_f)
            {
                soundNum = value & 0xFF;
                soundNum |= ((value >> 24) & 3) << 8;

                pitch = (value >> 8) & 0xFF;

                vol = (((value >> 16) & 0xFF) * 100) / 128;

                chance = (value >> 26) & 0x3F;

                if (chance == 1 || (rand_pete() & 0x3F) >= chance)
                {
                    if (!object_p->sound_mask || loop - object_p->sound_mask >= 4)
                    {
                        if (!pitch)
                        {
                            pitch = 21;
                        }

                        pxMath_SetFVector((float *) &pos, Spheres[object_p->object_number - 1][0].x,
                                Spheres[object_p->object_number - 1][0].y, Spheres[object_p->object_number - 1][0].z, 0.0f);

                        PlayPositionalSound(soundNum, vol, pitch, 0, 0, (float *) &pos);

                        object_p->sound_mask = 0;
                    }
                }
            }
            break;
        }
        case RANDOM_SOUND_TRIGGER:
        {
            int i;
            int count;
            int soundNum;
            int sounds[4];
            int pitch;
            int vol;
            pxVec4f pos;
            long temp;

            if (!hide_trigger_sound_f)
            {
                count = 0;

                for (i = 0; i < 4; i++)
                {
                    switch (i)
                    {
                    case 0:
                        temp = (int) (value & 0x3FF);
                        break;
                    case 1:
                        temp = (int) ((value >> 10) & 0x3FF);
                        break;
                    case 2:
                        temp = (int) ((value >> 20) & 0x3FF);
                        break;
                    case 3:
                        temp = (int) ((value >> 30) & 0x3FF);
                        break;
                    }

                    temp = temp << 54;
                    temp = temp >> 54;

                    if (temp >= 0)
                    {
                        sounds[count] = temp;
                        count++;
                    }
                }

                pitch = (value >> 40) & 0xFF;

                vol = (((value >> 48) & 0xFF) * 100) / 128;

                if (count)
                {
                    soundNum = sounds[rand_pete() % count];

                    if (!pitch)
                    {
                        pitch = 21;
                    }

                    pxMath_SetFVector((float *) &pos, Spheres[object_p->object_number - 1][0].x, Spheres[object_p->object_number - 1][0].y,
                            Spheres[object_p->object_number - 1][0].z, 0.0f);

                    PlayPositionalSound(soundNum, vol, pitch, 0, 0, (float *) &pos);
                }
            }
            break;
        }
        case LOOPED_SOUND_TRIGGER:
            // guess: what stands under the `if`. The original makes this test and does nothing with it. The compiler leaves that only when two
            // values were assigned there; so nothing more is written here than BLUR_EFFECT_TRIGGER does between two parts of value
            if (!hide_trigger_sound_f)
            {
                value = value >> 8;
                value = value >> 8;
            }
            break;
        case HIT_SOUND_TRIGGER:
            if (!hide_trigger_sound_f)
            {
                if (object_p->hit_sound_count < 10)
                {
                    object_p->hit_sound[object_p->hit_sound_count++] = value;
                }
                else
                {
                    if (G_Message_Level > 0)
                    {
                        printf("Err Potential sound buffer overflow\n");
                    }
                }
            }
            break;
        case BLOCK_SOUND_TRIGGER:
            if (!hide_trigger_sound_f)
            {
                if (object_p->block_sound_count < 10)
                {
                    object_p->block_sound[object_p->block_sound_count++] = value;
                }
                else
                {
                    if (G_Message_Level > 0)
                    {
                        printf("Err Potential sound buffer overflow\n");
                    }
                }
            }
            break;
        case JUMP_TRIGGER:
            object_p->vy = -(value & 0xFF) * 2;
            object_p->fall_gravity = value >> 8;
            break;
        case SHAKE_TRIGGER:
            Camera_Shake = value;
            break;
        case SHOCK_TRIGGER:
            tgtGet_Sub_Object_Position(object_p, &sub_object, body_part[object_p->object_number - 1][value & 0xFF], 0, 0, 0);

            if (object_p->human_f)
            {
                JoyPad_SetShockValue(control_list[character], -1, 180, 5);
            }
            break;
        case JOY_SHOCK_TRIGGER:
            buzz = (value >> 16) & 0xFF;
            if (!buzz)
            {
                buzz = -1;
            }
            shock = (value >> 8) & 0xFF;
            if (!shock)
            {
                shock = -1;
            }
            if (object_p->human_f)
            {
                JoyPad_SetShockValue(control_list[character], buzz, shock, value & 0xFF);
            }
            break;
        case UNLINK_TRIGGER:
            if (object_p->no_energy_f != 1)
            {
                if (object_p->throwee != -1)
                {
                    G_Objects[object_p->throwee + 1].thrower = -1;
                    G_Objects[object_p->throwee + 1].uninteruptable_f = 0;
                    G_Objects[object_p->throwee + 1].ending_throw_f = 1;
                    object_p->throwee = -1;
                }

                if (object_p->thrower != -1)
                {
                    G_Objects[object_p->thrower + 1].throwee = -1;
                    G_Objects[object_p->thrower + 1].uninteruptable_f = 0;
                    object_p->ending_throw_f = 1;
                    object_p->thrower = -1;
                }
            }
            break;
        case ADSR_SOUND_TRIGGER:
            break;
        case EFFECTS_SYSTEM_TRIGGER:
        {
            int effect;             // our name
            int arg1;               // our name
            int arg2;               // our name
            int arg3;               // our name
            int arg4;

            if (G_Objects[1].character_type == object_p->sUse_Opp_Effect_Data
                    || G_Objects[2].character_type == object_p->sUse_Opp_Effect_Data)
            {
                effect = value & 0xFF;
                arg1 = (value >> 8) & 0xFF;
                arg2 = (value >> 16) & 0xFFFF;
                arg3 = (value >> 32) & 0xFFFF;
                arg4 = (value >> 48) & 0xFFFF;

                ProcessEffectTrigger(object_p, 0, anim, cframe, effect, arg1, arg2, arg3, arg4);
            }
            break;
        }
        }
    }

    set_always_fly(character);
}

/*
================
DoBarclaySounds

Plays one of the sounds of a character for a hit of the given type, never the same one twice in a row. Type 1 keeps an account of its own. Pitch and
volume vary a little
================
*/
void DoBarclaySounds(G_Object_Type *object_p, int type)
{
    int sound;
    int num;
    int pitch;
    int volume;
    HITDEF *ptr;
    static int last_hit_sound = -1;
    static int last_high_hit_sound = -1;
    pxVec4f pos;

    ptr = charact_hit_sounds[object_p->character_type];
    ptr = &ptr[type];

    num = ptr->count;
    while (1)
    {
        sound = ptr->sounds[rand_pete() % num];
        if (type == 1)
        {
            if (last_high_hit_sound != sound)
            {
                last_high_hit_sound = sound;
                break;
            }
        }
        else
        {
            if (last_hit_sound != sound)
            {
                last_hit_sound = sound;
                break;
            }
        }
    }

    pitch = ptr->pitch + rand_pete() % ptr->pitch_mod;
    volume = ptr->volume + rand_pete() % ptr->volume_mod;

    volume = volume * 100 / 127;

    pxMath_SetFVector((float *) &pos, object_p->x, object_p->y, object_p->z, 0.0f);

    PlayPositionalSound(sound, volume, pitch, 0, 0, (float *) &pos);
}

/*
================
setup_events

Forgets where the events and the data of all animations are
================
*/
void setup_events()
{
    int i;

    for (i = 0; i < MAX_GAME_ANIMATIONS; i++)
    {
        event_pointers[i] = NULL;
        anim_p_info[i] = NULL;
    }
}

/*
================
general_triggers

Carries out an event of an animation that sets something for the hits, the movement or the state of the fighter who plays it. value holds the parts
that belong to the kind of event. For the GEN_ kinds its upper bits choose which of the opponent's reactions it counts for: bits 0 to 16 of type the
kind of reaction, bits 17 to 20 the opponent's state, bits 21 to 24 the same four states in the second half of the tables. Anything that isn't known
here goes to the particles and to the effects
================
*/
void general_triggers(G_Object_Type *object_p, int event, long value, int cframe)
{
    int type;
    int type2;
    long value2;
    int state;

    type = (value >> 24) & 0x1FFFFFF;

    value2 = value << 40;
    value2 = value2 >> 40;

    switch (event)
    {
    case BLOCK_TRIGGER:
        object_p->unblockable_height = (value >> 8) & 0xFF;
        object_p->block_reaction_height = value & 0xFF;
        break;
    case BLOCK_DELAY_TRIGGER:
        object_p->block_delay = value;
        break;
    case BLOCK_TO_THROW_DELAY_TRIGGER:
        object_p->block_to_throw_delay = value;
        break;
    case COLLISION_RANGE_TRIGGER:
        object_p->collision_range = value;
        break;
    case COLLISION_Y_RANGE_TRIGGER:
        object_p->collision_yh_range = (value >> 16) & 0xFFFF;
        object_p->collision_yl_range = value & 0xFFFF;
        break;
    case COUNTER_STATE_TRIGGER:
        object_p->counter_f = value & 0x1E;
        if (value)
        {
            object_p->counter_count = 200;
        }
        else
        {
            object_p->counter_count = 0;
        }
        break;
    case NO_REACTION_COUNTER_TRIGGER:
        object_p->iNo_Reaction_Counter_f = value;
        break;
    case ENVIRONMENT_ELEMENTAL_TRIGGER:
        object_p->elemental_type = value >> 8;
        object_p->force_type = value % 256;
        break;
    case GEN_POSITION_RELATIVE_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_position_relative_f[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_position_relative_f[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_position_relative_f[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_position_relative_f[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_position_relative_f[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_position_relative_f[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_DISTANCE_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_distance[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_distance[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_distance[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_distance[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_distance[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_distance[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_Y_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_fly_h[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_fly_h[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_fly_h[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_fly_h[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_fly_h[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_fly_h[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_VY_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_fly_v[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_fly_v[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    if (type2 == 8)
                                    {
                                        tsobject.x = 1.0f;          // guess: a place to stop in the debugger
                                    }
                                    object_p->gen_fly_v[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_fly_v[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                if (type2 == 8)
                                {
                                    tsobject.x = 1.0f;          // guess: a place to stop in the debugger
                                }
                                object_p->gen_fly_v[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_fly_v[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_GRAVITY_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_fly_g[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_fly_g[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_fly_g[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_fly_g[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_fly_g[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_fly_g[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_REACTION_TRIGGER:
        value2 = value & 0xFFFFFF;
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_reaction_required[state + 4][type2] = value2;
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_reaction_required[s][type2] = value2;
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_reaction_required[state][type2] = value2;
                            }
                        }
                    }
                }
            }
            ASSERT_M(value2>=0, 3650);
            ASSERT_M((value2 & reaction_anim_mask) < MAX_GAME_ANIMATIONS, 3651);
        }
        break;
    case GEN_SLIDE_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_slide[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_slide[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_slide[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_slide[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_slide[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_slide[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_SLIDE_FRICTION_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_slide_friction[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_slide_friction[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_slide_friction[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_slide_friction[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_slide_friction[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_slide_friction[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_SLIDE_STEPS_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_slide_steps[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_slide_steps[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_slide_steps[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_slide_steps[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_slide_steps[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_slide_steps[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_FLOAT_RECOVERY_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_float_recovery[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_float_recovery[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_float_recovery[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_float_recovery[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_float_recovery[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_float_recovery[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_HITTER_FREEZE_TRIGGER:
        if (type & 0x1E00000)
        {
            if (!object_p->post_attack_f)
            {
                for (state = 0; state < 4; state++)
                {
                    if ((type >> (state + 21)) & 1)
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_hitter_freeze[state + 4][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_hitter_freeze[state + 4][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        else
        {
            if (!object_p->post_attack_f)
            {
                for (state = 0; state < 4; state++)
                {
                    if ((type >> (state + 17)) & 1)
                    {
                        if (state == 0)
                        {
                            int s;

                            for (s = 0; s < 4; s++)
                            {
                                for (type2 = 0; type2 < 17; type2++)
                                {
                                    if ((type >> type2) & 1)
                                    {
                                        object_p->gen_hitter_freeze[s][type2] = value2;
                                        if (type2 == 2)
                                        {
                                            object_p->gen_hitter_freeze[s][3] = value2;
                                        }
                                    }
                                }
                            }
                            break;
                        }
                        else
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_hitter_freeze[state][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_hitter_freeze[state][3] = value2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_HITTEE_FREEZE_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_hittee_freeze[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_hittee_freeze[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_hittee_freeze[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_hittee_freeze[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_hittee_freeze[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_hittee_freeze[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_ATTACK_ANGLE_REACTION_ONLY_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_attack_angle_reaction_only[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_attack_angle_reaction_only[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_attack_angle_reaction_only[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_attack_angle_reaction_only[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_attack_angle_reaction_only[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_attack_angle_reaction_only[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_ATTACK_ANGLE_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_attack_angle[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_attack_angle[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_attack_angle[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_attack_angle[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_attack_angle[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_attack_angle[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_LANDING_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_landing_required[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_landing_required[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_landing_required[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_landing_required[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_landing_required[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_landing_required[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_GET_UP_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_get_up_required[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_get_up_required[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_get_up_required[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_get_up_required[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_get_up_required[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_get_up_required[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case GEN_SNAP_TO_FACE_TRIGGER:
        if (type & 0x1E00000)
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 21)) & 1)
                {
                    for (type2 = 0; type2 < 17; type2++)
                    {
                        if ((type >> type2) & 1)
                        {
                            object_p->gen_snap_to_face[state + 4][type2] = value2;
                            if (type2 == 2)
                            {
                                object_p->gen_snap_to_face[state + 4][3] = value2;
                            }
                        }
                    }
                }
            }
        }
        else
        {
            for (state = 0; state < 4; state++)
            {
                if ((type >> (state + 17)) & 1)
                {
                    if (state == 0)
                    {
                        int s;

                        for (s = 0; s < 4; s++)
                        {
                            for (type2 = 0; type2 < 17; type2++)
                            {
                                if ((type >> type2) & 1)
                                {
                                    object_p->gen_snap_to_face[s][type2] = value2;
                                    if (type2 == 2)
                                    {
                                        object_p->gen_snap_to_face[s][3] = value2;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    else
                    {
                        for (type2 = 0; type2 < 17; type2++)
                        {
                            if ((type >> type2) & 1)
                            {
                                object_p->gen_snap_to_face[state][type2] = value2;
                                if (type2 == 2)
                                {
                                    object_p->gen_snap_to_face[state][3] = value2;
                                }
                            }
                        }
                    }
                }
            }
        }
        break;
    case HIT_POWER_TRIGGER:
        object_p->hit_damage = value << 8;
        break;
    case HIT_POWER256_TRIGGER:
        object_p->hit_damage = -value;
        break;
    case GUARD_DAMAGE_TRIGGER:
        object_p->guard_damage = value << 8;
        break;
    case GUARD_DAMAGE256_TRIGGER:
        object_p->guard_damage = value;
        break;
    case IN_AIR_TRIGGER:
        object_p->in_air_f = value;
        break;
    case MAKE_GAME_FASTER_TRIGGER:
        tgtSetLowerBonset((tgt_Object_Type *) object_p, value);
        break;
    case POSITION_PART_TRIGGER:
        value2 = value >> 32;
        value = value & 0xFFFFFFFF;
        tgtSet_Position_Parts((tgt_Object_Type *) object_p, value, value2);
        break;
    case REACTION_ROTATE_TRIGGER:
        object_p->reaction_rotate = value;
        break;
    case STD_HARD_HIT_TRIGGER:
        object_p->std_hardhit = value;
        break;
    case STD_RAY_HIT_TRIGGER:
        object_p->std_rayhit = value;
        break;
    case STD_REACTION_TWEEN_TRIGGER2:
        object_p->std_reaction_tween1 = value & 0xFF;
        object_p->std_reaction_tween2 = (value >> 8) & 0xFF;
        break;
    case COUNTERHITABLE_TRIGGER2:
        object_p->counterhitable = value;
        break;
    case HIT_ON_TRIGGER:
        if (!object_p->dying_f && !object_p->no_energy_f)
        {
            if (!object_p->std_reaction_required)
            {
                object_p->std_reaction_required = (unsigned int) (value & 0xFFFF) >> 8;
            }
            ASSERT_M(object_p->std_reaction_required>=0, 4834);
            ASSERT_M(object_p->std_reaction_required<MAX_GAME_ANIMATIONS, 4835);

            if (object_p->flipped_f)
            {
                value = right_left_flip[value & 0xFF];
            }

            object_p->body_part_attacking |= 1 << (value & 0xFF);
        }
        break;
    case HIT_OFF_TRIGGER:
        if (object_p->flipped_f)
        {
            value = right_left_flip[value & 0xFF];
        }

        object_p->body_part_attacking &= ~(1 << (value & 0xFF));
        if (object_p->unthrowable_f == 2)
        {
            object_p->unthrowable_f = 0;
        }
        break;
    case HIT_RANGE_TRIGGER:
        object_p->hit_range = value;
        break;
    case HIT_RANGE_Y_TRIGGER:
        object_p->hit_y_range = value;
        break;
    case HIT_RANGE_Z_TRIGGER:
        object_p->hit_z_range = value;
        break;
    case UNCOLLIDEABLE_TRIGGER:
        object_p->uncollideable_f = value;
        break;
    case UNINTERUPTABLE_TRIGGER:
        object_p->uninteruptable_f = value;
        break;
    case UNTHROWABLE_TRIGGER:
        object_p->unthrowable_f = value;
        break;
    case GROUND_STATE_TRIGGER:
        object_p->iGround_React_f = value;
        break;
    case HIT_SHAKE_TRIGGER:
        object_p->hit_shake = value;

        if (object_p->post_attack_f && object_p->last_nearest_player != -1
                && G_Objects[object_p->last_nearest_player + 1].current_move != BLOCK_MOVE)
        {
            Camera_Shake = object_p->hit_shake;
        }
        break;
    case BLOCK_SHAKE_TRIGGER:
        object_p->block_shake = value;

        if (object_p->post_attack_f && object_p->last_nearest_player != -1
                && G_Objects[object_p->last_nearest_player + 1].current_move == BLOCK_MOVE)
        {
            Camera_Shake = object_p->block_shake;
        }
        break;
    case OPPONENT_HIT_SPRITE_TRIGGER:
        object_p->hit_sprite_object = value & 0xFF;
        break;
    case USE_OPPONENT_EFFECT_DATA_TRIGGER:
        object_p->sUse_Opp_Effect_Data = value;
        break;
    case NO_DEFAULT_HIT_SPRITE_TRIGGER:
        object_p->No_Hit_Sprite_f = 1;
        break;
    case LOCK_HIT_SPRITE_TO_ATTACK_HEIGHT_TRIGGER:
        object_p->Hit_Sprite_Height_f = 1;
        break;
    case GEN_FRAME_SKIP_TRIGGER:
    {
        int state;

        state = (int) value & 0x1FFFFFF;
        if ((state >> get_reaction_type(object_p->object_number - 1)) & 1)
        {
            int num_frames;

            num_frames = Get_Number_Of_Frames(object_p->animation_info.current_animation) - 1;
            value = (value >> 33) & 0xFF;
            value += object_p->animation_info.frame;
            if (value > num_frames)
            {
                value = num_frames;
            }

            object_p->animation_info.frame = value;
        }
        break;
    }
    case GEN_LINEAR_FRAME_SKIP_TRIGGER:
    {
        int mask;
        int state;

        if (object_p->animation_info.tween_f)
        {
            object_p->linear_tween_delay = object_p->animation_info.tween_steps_count + 1;
        }

        object_p->linear_hit_flag = (value >> 25) & 0xFF;
        object_p->linear_tween = (value >> 33) & 0xFF;
        if (!object_p->linear_tween)
        {
            object_p->linear_tween_value = 0;
        }

        if (object_p->linear_hit_flag)
        {
            if (object_p->post_attack_f && object_p->last_nearest_player != -1)
            {
                state = value & 0x1FFFFFF;

                mask = 1 << (get_reaction_direction(object_p->object_number - 1, object_p->last_nearest_player) + 17);
                mask |= 1 << get_reaction_type(object_p->last_nearest_player);

                if ((state & mask) == mask)
                {
                    object_p->linear_hit = 1;
                }
            }
        }
        break;
    }
    case GEN_LINEAR_OPPONENT_FRAME_SKIP2_TRIGGER:
    {
        int mask;
        int state;

        state = value & 0x1FFFFFF;

        mask = 1 << (get_reaction_direction((object_p->object_number ^ 3) - 1, object_p->object_number - 1) + 17);
        mask |= 1 << get_reaction_type(object_p->object_number - 1);

        if ((state & mask) == mask)
        {
            object_p->linear_hit_flag = (value >> 25) & 0xFF;
            object_p->linear_tween = (value >> 33) & 0xFF;
            if (!object_p->linear_tween)
            {
                object_p->linear_tween_value = 0;
            }
        }
        break;
    }
    case HARD_LINE_TRIGGER:
        if (!object_p->last_hard_line_f && value)
        {
            float fHard_Line;
            float fDiff;
            static float fDist = 0.0f;

            fHard_Line = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);

            fDiff = fabsf(angle_diff(object_p->yr, fHard_Line));

            tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[object_p->object_number - 1][0], 0, 0, 0);

            fDist = fabsf(Distance_2D(object_p->x, object_p->z, tsobject.x, tsobject.z));

            if (fDiff > 512.0f && fDist < 400.0f)
            {
                object_p->hard_object_angle = fHard_Line;
            }
            else
            {
                object_p->hard_object_angle = object_p->yr;
            }
            object_p->yr = object_p->hard_object_angle;

            object_p->hard_movement_angle = object_p->hard_object_angle + 1024.0f;
            if (object_p->hard_movement_angle > 2048.0f)
            {
                object_p->hard_movement_angle -= 4096.0f;
            }
            else if (object_p->hard_movement_angle < -2048.0f)
            {
                object_p->hard_movement_angle += 4096.0f;
            }
        }

        object_p->hard_line_f = value;
        break;
    case HARD_LINE_REACTION_TRIGGER:
        if (!object_p->last_hard_line_f && value)
        {
            object_p->hard_object_angle = GetFaceCharacterAngle(object_p->object_number, object_p->object_number ^ 3);

            object_p->hard_movement_angle = object_p->hard_object_angle + 1024.0f;
            if (object_p->hard_movement_angle > 2048.0f)
            {
                object_p->hard_movement_angle -= 4096.0f;
            }
            else if (object_p->hard_movement_angle < -2048.0f)
            {
                object_p->hard_movement_angle += 4096.0f;
            }
        }

        object_p->hard_line_f = value;
        break;
    case GEN_LINEAR_OPPONENT_FRAME_SKIP_TRIGGER:
    {
        TRIGGER_INFO *trigger_p;

        ASSERT_M(object_p->trigger_count < MAX_TRIGGER_COUNT, 5354);

        if (object_p->trigger_ref_frame != cframe)
        {
            object_p->trigger_count = 0;
            object_p->trigger_pointer = 0;
            object_p->trigger_ref_frame = cframe;
        }

        trigger_p = &object_p->trigger_list[object_p->trigger_count];
        trigger_p->trigger = GEN_LINEAR_OPPONENT_FRAME_SKIP2_TRIGGER;
        trigger_p->frame = (value >> 25) & 0xFF;
        trigger_p->value = value;

        object_p->trigger_count++;
        break;
    }
    case ALTERNATE_NAVIGATION_TRIGGER:
        object_p->alternate_forward = value & 0xFFFF;
        object_p->alternate_backward = (value >> 16) & 0xFFFF;
        object_p->alternate_left = (value >> 32) & 0xFFFF;
        object_p->alternate_right = (value >> 48) & 0xFFFF;
        break;
    case ALTERNATE_STANCE_MOVE_TRIGGER:
    {
        int start;
        int end;
        int count;

        start = value & 0xFF;
        end = (value >> 8) & 0xFF;
        count = end - start;
        object_p->idle_move_dist = value >> 16;

        object_p->idle_move_start = start;
        object_p->idle_move_end = end;

        object_p->idle_move_dist /= count;
        break;
    }
    case IDLE_BASE_TRIGGER:
    {
        int fixed_time;
        int random_time;

        fixed_time = value & 0xFF;
        random_time = (value >> 8) & 0xFF;

        if (!object_p->idle_timer)
        {
            if (!random_time)
            {
                object_p->idle_timer = fixed_time;
            }
            else
            {
                object_p->idle_timer = fixed_time + rand_pete() % random_time;
            }
        }
        break;
    }
    case IDLE_ALT_TRIGGER:
    {
        int index;
        int anim;
        int chance;
        int repeat;
        int random;

        index = value & 3;
        anim = (value >> 2) & 0xFFFF;
        chance = (value >> 18) & 0xFF;
        repeat = (value >> 26) & 0xFF;
        random = (value >> 34) & 0xFF;

        object_p->idle_info[index].anim = anim;
        object_p->idle_info[index].chance = chance;
        object_p->idle_info[index].repeat = repeat;
        object_p->idle_info[index].random = random;
        break;
    }
    case IDLE_LOOP_TRIGGER:
    {
        int start;
        int end;
        int repeat;
        int random;

        start = value & 0xFF;
        end = (value >> 8) & 0xFF;
        repeat = (value >> 16) & 0xFF;
        random = (value >> 24) & 0xFF;

        if (!object_p->idle_loop)
        {
            if (!random)
            {
                object_p->idle_loop = repeat;
            }
            else
            {
                object_p->idle_loop = repeat + rand_pete() % random;
            }

            object_p->idle_start_frame = start;
            object_p->idle_end_frame = end;
        }
        break;
    }
    case UNINTERRUPTABLE_OVERRIDE_TRIGGER:
        object_p->override_class = value & 0xFFFF;
        object_p->override_count = (value >> 16) & 0xFFFF;
        break;
    case CAMERA_OFFSET_TRIGGER:
        object_p->iCamera_Offset = value;
        break;
    case INTERRUPT_WITH_JUMP_TRIGGER:
        if (!Update_Nightcrawler_Level_4_Super(1, 0, 0, 0))
        {
            object_p->interrupt_f = value & 0xFFFF;

            object_p->interrupt_after_hit_frame = (value >> 16) & 0xFFFF;
        }
        break;
    case GEN_INTERRUPT_STEPS_TRIGGER:
        object_p->interrupt_steps_trigger = value;
        break;
    case GEN_INTERRUPT_COUNT_TRIGGER:
        object_p->interrupt_steps_count = value;
        break;
    case GEN_INTERRUPT_HEIGHT_TRIGGER:
        object_p->interrupt_height = value + object_p->floor_height;
        break;
    case GEN_INTERRUPT_HEIGHT_BODGE_TRIGGER:
        object_p->interrupt_bodge_height = value;
        break;
    case GEN_INTERRUPT_DIST_TRIGGER:
        object_p->interrupt_dist = value;
        break;
    case GEN_INTERRUPT_GRAVITY_INIT_TRIGGER:
        object_p->interrupt_gravity_init = value;
        break;
    case GEN_INTERRUPT_GRAVITY_STEP_TRIGGER:
        object_p->interrupt_gravity_step = value;
        break;
    case GEN_INTERRUPT_GRAVITY_MAX_TRIGGER:
        object_p->interrupt_gravity_max = value;
        break;
    case HIDE_OPPONENT_TRIGGER:
        G_Objects[object_p->object_number ^ 3].invisible_f = value;
        break;
    case REVERSE_CONTROLS_TRIGGER:
        object_p->reverse_controls_count = value;
        break;
    case DIZZY_DAMAGE_TRIGGER:
        object_p->dizzy_damage_f = value;
        break;
    case SUPER_DAMAGE_TRIGGER:
        object_p->super_damage_f = value;
        break;
    case END_OF_ROUND_FRAME_HOLD_TRIGGER:
        object_p->end_round_frame_hold = value;
        break;
    case LANDING_TRIGGER:
    {
        long react_anim;
        long get_up_anim;

        if (object_p->landing_state == -1)
        {
            react_anim = value << 48;
            react_anim = react_anim >> 48;
            object_p->land_anims[0] = react_anim;

            get_up_anim = (value >> 16) << 48;
            get_up_anim = get_up_anim >> 48;
            object_p->land_anims[1] = get_up_anim;

            object_p->landing_state = 0;
        }
        break;
    }
    case HIT_CAMERA_TRIGGER:
        object_p->camera_control = value;
        break;
    case BACK_HIT_TRIGGER:
        object_p->back_hit_f = value;
        break;
    case DISABLE_BOUNDARY_TRIGGER:
        object_p->disable_boundary_f = value;
        break;
    case LINE_OF_SIGHT_TRIGGER:
        object_p->line_of_sight_f = value;
        break;
    case ARMOR_TRIGGER:
    {
        long start_frame;
        long end_frame;
        long strength;
        long delay;

        start_frame = value & 0xFFFF;
        object_p->armor_start_frame = start_frame;

        end_frame = (value >> 16) & 0xFFFF;
        object_p->armor_end_frame = end_frame;

        strength = (value >> 32) & 0xFFFF;
        object_p->armor_strength = strength;

        delay = (value >> 48) & 0xFFFF;
        object_p->armor_delay = delay;
        break;
    }
    case PROJECTILE_SHIELD_TRIGGER:
        object_p->sPS_Count = value;
        break;
    case CHARACTER_HEIGHT_OFFSET_TRIGGER:
    {
        unsigned char character;        // our name
        unsigned short offset;          // our name

        character = value & 0xFF;
        offset = (value >> 8) & 0xFFFF;

        if (character == object_p->character_type)
        {
            object_p->uiCharacter_Height_Offset = offset;
        }
        break;
    }
    case SUPER_LOCK_TRIGGER:
        object_p->sSuper_Lock_Value = value;
        break;
    case ROGUE_STOLEN_POWER_TRIGGER:
        object_p->bRogue_Steal_f = value;
        break;
    case ROTATE_ON_FRAME_TRIGGER:
        object_p->sRotate_On_Frame = value;
        break;
    case TECH_ROLL_TRIGGER:
        object_p->bTech_Roll_f = value;
        break;
    case RISING_ATTACK_TRIGGER:
        object_p->bRising_Attack_f = value;
        break;
    case NO_OPP_WALL_REACT_TRIGGER:
        object_p->bNo_Opp_Wall_React_f = value;
        break;
    case FRAME_TRANSITION_TRIGGER:
    {
        int i;

        object_p->Transition_On_Frame_f = 1;

        for (i = 0; i < object_p->hit_transition_count; i++)
        {
            if (object_p->hit_transitions[i] == value)
            {
                break;
            }
        }

        ASSERT_M(object_p->hit_transition_count < MAX_HIT_TRANSITIONS, 5743);

        if (i == object_p->hit_transition_count)
        {
            object_p->hit_transitions[i] = value;

            object_p->hit_transition_count++;
        }
        break;
    }
    case HEALTH_TRIGGER:
        value = value << 8;

        object_p->energy_meter += value;

        if (object_p->energy_meter > MAX_ENERGY)
        {
            object_p->energy_meter = MAX_ENERGY;
        }

        if (object_p->energy_meter > object_p->recoverable_meter)
        {
            object_p->recoverable_meter = object_p->energy_meter;
        }
        break;
    case DAMAGE_MULTIPLIER_TRIGGER:
        object_p->damage_multiplier = value & 0xFFFF;

        object_p->damage_timer = (value >> 16) & 0xFFFF;
        break;
    case EMPATHY_TRIGGER:
        object_p->empathy_timer = value;
        break;
    case SWAP_WEAPON_VISIBILITY_TRIGGER:
        switch (object_p->character_type)
        {
        case 10:                    // nightcrawler
            if (value == 0)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][128] = 0;
                    Hidden_Pieces[object_p->object_number][129] = 1;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][128] = 0;
                    Hidden_Pieces[object_p->object_number][130] = 1;
                }
            }
            else if (value == 1)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][128] = 1;
                    Hidden_Pieces[object_p->object_number][129] = 0;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][128] = 1;
                    Hidden_Pieces[object_p->object_number][130] = 0;
                }
            }
            else if (value == 2)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][128] = 1;
                    Hidden_Pieces[object_p->object_number][130] = 0;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][128] = 1;
                    Hidden_Pieces[object_p->object_number][129] = 0;
                }
            }
            else
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][130] = 0;
                    Hidden_Pieces[object_p->object_number][129] = 1;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][130] = 1;
                    Hidden_Pieces[object_p->object_number][129] = 0;
                }
            }
            break;
        case 14:                    // psylocke
            if (value == 0)
            {
                Hidden_Pieces[object_p->object_number][116] = 0;
            }
            else
            {
                Hidden_Pieces[object_p->object_number][116] = 1;
            }
            break;
        case 18:                    // bishop
            if (value == 0)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][117] = 1;
                    Hidden_Pieces[object_p->object_number][116] = 0;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][118] = 1;
                    Hidden_Pieces[object_p->object_number][115] = 0;
                }
            }
            else if (value == 1)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][117] = 0;
                    Hidden_Pieces[object_p->object_number][116] = 1;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][118] = 0;
                    Hidden_Pieces[object_p->object_number][115] = 1;
                }
            }
            else if (value == 3)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][118] = 1;
                    Hidden_Pieces[object_p->object_number][115] = 0;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][117] = 1;
                    Hidden_Pieces[object_p->object_number][116] = 0;
                }
            }
            else if (value == 4)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][118] = 0;
                    Hidden_Pieces[object_p->object_number][115] = 1;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][117] = 0;
                    Hidden_Pieces[object_p->object_number][116] = 1;
                }
            }
            else if (value == 5)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][117] = 1;
                    Hidden_Pieces[object_p->object_number][115] = 0;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][118] = 1;
                    Hidden_Pieces[object_p->object_number][116] = 0;
                }
            }
            else if (value == 6)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][117] = 0;
                    Hidden_Pieces[object_p->object_number][115] = 1;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][118] = 0;
                    Hidden_Pieces[object_p->object_number][116] = 1;
                }
            }
            else if (value == 8)
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][117] = 1;
                    Hidden_Pieces[object_p->object_number][116] = 1;
                    Hidden_Pieces[object_p->object_number][119] = 0;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][118] = 1;
                    Hidden_Pieces[object_p->object_number][115] = 1;
                    Hidden_Pieces[object_p->object_number][119] = 0;
                }
            }
            else
            {
                if (object_p->flipped_f)
                {
                    Hidden_Pieces[object_p->object_number][116] = 0;
                    Hidden_Pieces[object_p->object_number][119] = 1;
                }
                else
                {
                    Hidden_Pieces[object_p->object_number][115] = 0;
                    Hidden_Pieces[object_p->object_number][119] = 1;
                }
            }
            break;
        }
        break;
    case BACKGROUND_TRIGGER:
        G_Objects[0].hidden_f = value;
        G_Flags.Shadows.on = 1 - value;
        break;
    case HAND_TRIGGER:
    case HIDE_PART_TRIGGER:
        break;
    default:
        Particle_Trigger_Event(object_p, event, value);
        EffectSystem_Trigger_Event(object_p, event, value);
        break;
    }
}

/*
================
Swap_Character_Animation

Returns the animation that a fighter plays in place of iAnim: some animations have another one for certain characters, given by a
SWAP_ANIMATION_TRIGGER
================
*/
int Swap_Character_Animation(int iPlayer, int iAnim)
{
    long value;
    G_Object_Type *object_p;
    int event;

    object_p = &G_Objects[iPlayer + 1];

    // guess: the 1. The loop tests event at its head and the first test was left out, so event isn't 0 here
    event = 1;

    for (object_p->trigger_index = 0; event; object_p->trigger_index++)
    {
        event = event_pointers[iAnim][object_p->trigger_index].event;
        value = event_pointers[iAnim][object_p->trigger_index].value;

        if (event == SWAP_ANIMATION_TRIGGER)
        {
            unsigned char character;        // our name
            unsigned short swap_anim;       // our name

            character = value & 0xFF;
            swap_anim = (value >> 8) & 0xFFFF;

            if (character == object_p->character_type)
            {
                iAnim = swap_anim;
                break;
            }
        }
    }

    return iAnim;
}
