// do_combo of control.cpp, between playback_combo and uncrouch
//
// OPEN: 0 of 697 instructions differ, but only with two places whose statements leave no code, and the evidence for them isn't equally good.
// - Good: lines 4763, 4765 and 4772 of the original (0x12B06C, `lbu v0,9218(s0)`, `addiu v0,v0,-17`, `sltiu v0,v0,2`) ask whether movement_state is
//   17 or 18 and do nothing with the answer. The compiler leaves that behind for an `if` and an `else` whose statements were thrown away late,
//   assignments to locals that nobody reads any more. Without it 21 differ. What they were can't be seen; two locals stand for them.
// - Weak: `if (found_possible_f)` in front of line 5461. No instruction of it is left, only the registers speak for it: without it i is in s4 and
//   found_possible_f in s5, and the original has them the other way round (15 differ). One more mention of found_possible_f in the loop puts it
//   right, and `!found_possible_f`, or the `if` behind the line, match as well. The original has 28 lines without code there. About 60 other forms
//   without such an `if` didn't help.
// It stays open until something better is found for the second place.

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

    move_set_f = 0;
    bCrouch_State_f = 0;

    if (do_kill_f || (intro_f && params2.game_mode != GAME_MODE_ACADEMY && gRoundEnd.sequence != -1))
    {
        return;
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
            walk_flag = 0;                      // both stand for a statement that left no code, see above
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

            if (moves_to_anims[object_p->character_type][RISING_ATTACK_TRIANGLE] == object_p->animation_info.current_animation
                    || moves_to_anims[object_p->character_type][RISING_ATTACK_CIRCLE] == object_p->animation_info.current_animation
                    || moves_to_anims[object_p->character_type][RISING_ATTACK_CROSS] == object_p->animation_info.current_animation
                    || moves_to_anims[object_p->character_type][RISING_ATTACK_SQUARE] == object_p->animation_info.current_animation)
            {
                set_to_hip_position(i);
            }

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
                }

                if (!fail)
                {
                    found_possible_f = 1;
                    object_p->button_match_count = 0;

                    if (!object_p->ending_combo_f)
                    {
                        PX_ASSERT(cnode_p->animation>-2, 5365);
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
                        object_p->stored_animation = anim;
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

        if (found_possible_f)
        {
            walk_flag = 0;                      // both stand for statements that left no code, see above
            anim = 0;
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
