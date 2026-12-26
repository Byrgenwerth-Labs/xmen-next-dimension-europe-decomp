// Opponent.cpp -- what the computer's player has to know about the moves of both characters

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

int in_game_combo_flag[2] = { 0, 0 };

/*
================
find_distancing

Finds out what the computer's player has to know about each move of a character: the frames in which it hits, how far and how high it reaches, and in
reaction_length the frames that its hit freezes. For this it plays every animation of the character frame by frame and looks at its events. On the way
it collects the character's own counter moves and the colours that the trails of its costumes have. The current animation is put back at the end.
i is 0 or 1
================
*/
void find_distancing(int i)
{
    G_Object_Type *object_p = &G_Objects[i + 1];
    int index;
    int frames_change;
    int start;
    int end;
    int anim;
    int frame;
    int event;
    long value;
    int tanim;
    int tframe;
    float t;
    int range;
    int hit_on_f;
    float x;
    float z;
    int attacking_part;
    int got_hitter_trigger_f;

    if (object_p->character_type == -1)
    {
        return;
    }

    start = absolute_anim_ranges_start[object_p->character_type];
    end = absolute_anim_ranges_end[object_p->character_type];

    tanim = object_p->animation_info.current_animation;
    tframe = object_p->animation_info.frame;

    func_0017CAA0(i);

    for (anim = start; anim < end; anim++)
    {
        // the character's own counters take the place of the common ones
        if (anim_p_info[anim]->counter_low)
        {
            moves_to_anims[object_p->character_type][COUNTER1C_MOVE] = anim_p_info[anim]->counter_low;
        }
        else if (anim_p_info[anim]->counter_punch)
        {
            moves_to_anims[object_p->character_type][COUNTER3_MOVE] = anim_p_info[anim]->counter_punch;
        }
        else if (anim_p_info[anim]->counter_kick)
        {
            moves_to_anims[object_p->character_type][COUNTER2_MOVE] = anim_p_info[anim]->counter_kick;
        }

        object_p->animation_info.current_animation = anim;
        object_p->animation_info.frame = 0;

        anim_p_info[anim]->hit_on_frame = 0;
        anim_p_info[anim]->hit_off_frame = 0;
        attacking_part = 0;
        hit_on_f = 0;
        range = hit_range[G_Objects[i + 1].character_type];

        // the place of the first part of the body at the start; the reach is measured from here
        tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][0], 0, 0, 0);

        x = tsobject.x;
        z = tsobject.z;

        frames_change = 0;
        got_hitter_trigger_f = 0;

        for (frame = 0; frame < Get_Number_Of_Frames(anim); frame++)
        {
            object_p->animation_info.frame = frame;
            event = event_pointers[anim]->event;
            for (index = 0; event; index++)
            {
                event = event_pointers[anim][index].event;

                if (frame == event_pointers[anim][index].frame)
                {
                    value = event_pointers[anim][index].value;

                    switch (event)
                    {
                    case GEN_HITTER_FREEZE_TRIGGER:
                        if (got_hitter_trigger_f == 0)
                        {
                            int freeze;
                            int type;

                            type = (value >> 24) & 0x1FFFFFF;

                            if (type & 1)
                            {
                                // two times of 6 bits each
                                freeze = value & 0xFFFFFF;
                                freeze <<= 8;
                                freeze >>= 8;
                                frames_change += freeze & 0x3F;
                                frames_change += (freeze >> 6) & 0x3F;
                                got_hitter_trigger_f = 1;
                            }
                        }
                        break;
                    case NO_ADDED_GRAVITY_TRIGGER:
                        anim_p_info[anim]->iNo_Added_Gravity_f = value;
                        break;
                    case GEN_SKIP_POST_ATTACK_TRIGGER:
                        if (anim_p_info[anim]->hit_on_frame)
                        {
                            int type;   // never read

                            type = (value >> 24) & 0x1FFFFFF;       // guess: what this case did has left no code. type is never read
                        }
                        break;
                    case ATTACKER_FREEZE_TRIGGER:
                        anim_p_info[anim]->attacker_freeze = (value >> 24) & 0xFF;
                        break;
                    case INTERRUPT_WITH_JUMP_TRIGGER:
                        anim_p_info[anim]->interrupt_with_jump_f = 1;
                        break;
                    case HIT_RANGE_TRIGGER:
                        range = value;
                        break;
                    case TR_SUB_CHAR_RGB_OUT_TRIGGER:
                        {
                            int trail = value & 0xFF;               // our name
                            int sub_type = (value >> 32) & 0xFF;    // our name
                            int r = (value >> 8) & 0xFF;            // our name
                            int g = (value >> 16) & 0xFF;           // our name
                            int b = (value >> 24) & 0xFF;           // our name

                            g_Sub_Char_Trail_RGBS[object_p->character_type][sub_type][trail][TR_OUTER][0] = r;
                            g_Sub_Char_Trail_RGBS[object_p->character_type][sub_type][trail][TR_OUTER][1] = g;
                            g_Sub_Char_Trail_RGBS[object_p->character_type][sub_type][trail][TR_OUTER][2] = b;
                        }
                        break;
                    case TR_SUB_CHAR_RGB_INN_TRIGGER:
                        {
                            int trail = value & 0xFF;               // our name
                            int sub_type = (value >> 32) & 0xFF;    // our name
                            int r = (value >> 8) & 0xFF;            // our name
                            int g = (value >> 16) & 0xFF;           // our name
                            int b = (value >> 24) & 0xFF;           // our name

                            g_Sub_Char_Trail_RGBS[object_p->character_type][sub_type][trail][TR_INNER][0] = r;
                            g_Sub_Char_Trail_RGBS[object_p->character_type][sub_type][trail][TR_INNER][1] = g;
                            g_Sub_Char_Trail_RGBS[object_p->character_type][sub_type][trail][TR_INNER][2] = b;
                        }
                        break;
                    case Y_OFFSET_TRIGGER:
                        anim_p_info[anim]->iY_Offset_f = value;
                        break;
                    case HARD_LINE_TRIGGER:
                        anim_p_info[anim]->hard_line_f = (char) value;
                        break;
                    case Y_OFFSET_ADJUST_TRIGGER:
                        anim_p_info[anim]->iY_Offset_Adjust_f = value;
                        break;
                    case COUNTER_STATE_TRIGGER:
                        if (value)
                        {
                            anim_p_info[anim]->hit_on_frame = frame;

                            anim_p_info[anim]->range = 1500;
                        }
                        else
                        {
                            anim_p_info[anim]->hit_off_frame = frame;
                        }
                        break;
                    case HIT_ON_TRIGGER:
                        hit_on_f = 1;
                        if (anim_p_info[anim]->hit_on_frame == 0)
                        {
                            anim_p_info[anim]->hit_on_frame = frame;
                        }
                        value &= 0xFF;
                        attacking_part = value;

                        anim_p_info[anim]->attacking_part = attacking_part;

                        break;
                    case HIT_OFF_TRIGGER:
                        hit_on_f = 0;
                        anim_p_info[anim]->hit_off_frame = frame;
                        break;
                    }
                }

                if (hit_on_f)
                {
                    tgtAnimate_Object((tgt_Object_Type *) object_p);

                    // 17 is a weapon (Character_Is_Hit_Weapon), 16 guess: a projectile. Both get a fixed distance below
                    if (attacking_part != 16 && attacking_part != 17)
                    {
                        PX_ASSERT(attacking_part < 17, 264);
                        tgtGet_Sub_Object_Position(object_p, &tsobject, body_part[i][attacking_part], 0, 0, 0);
                    }

                    t = Distance_2D(x, z, tsobject.x, tsobject.z) + range;

                    if (attacking_part == 17)
                    {
                        t = 600.0f;
                    }

                    if (attacking_part == 16)
                    {
                        t = 5000.0f;
                    }

                    t += 100.0f;

                    if (anim_p_info[anim]->range < t)
                    {
                        anim_p_info[anim]->range = (int) t;
                        anim_p_info[anim]->height = (int) -tsobject.y;

                        if (t > 1000.0f)
                        {
                            tsobject.x = 0.0f;
                        }
                    }
                }
            }
        }
        anim_p_info[anim]->reaction_length = frames_change;
    }

    object_p->animation_info.current_animation = tanim;
    object_p->animation_info.frame = tframe;

    tgtResetBonePositions(object_p->object_number);
}

/*
================
init_opps

Works out the reach of the moves of both players' characters
================
*/
void init_opps()
{
    int i;

    for (i = 0; i < 2; i++)
    {
        find_distancing(i);
    }
}
