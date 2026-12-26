// Opponent.cpp -- what the computer's player has to know about the moves of both characters

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

int in_game_combo_flag[2] = { 0, 0 };

/*
================
find_distancing

Finds out what the computer's player has to know about each move of a character: the frames in which it hits, how far and how high it reaches, and in
reaction_length the frames that its hit freezes. For this it plays every animation of the character frame by frame and looks at its events. The
current animation is put back at the end. i is 0 or 1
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
    int value;
    int tanim;
    int tframe;
    float t;
    int range;
    int hit_on_f;
    float x;
    float z;
    int attacking_part;
    int got_hittee_trigger_f;       // set, but never looked at
    int got_hitter_trigger_f;

    if (object_p->character_type == -1)
    {
        return;
    }

    start = absolute_anim_ranges_start[object_p->character_type];
    end = absolute_anim_ranges_end[object_p->character_type];

    tanim = object_p->animation_info.current_animation;
    tframe = object_p->animation_info.frame;

    for (anim = start; anim < end; anim++)
    {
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
        got_hittee_trigger_f = 0;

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
                    case 49:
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
                    case 74:
                        anim_p_info[anim]->iNo_Added_Gravity_f = value;

                        break;
                    case 57:
                        if (anim_p_info[anim]->hit_on_frame)
                        {
                            int type;

                            type = (value >> 24) & 0x1FFFFFF;       // set, but never looked at

                            // The original jumps over the next two statements without any test
                            if (0)
                            {
                                value &= 0xFF;
                                frames_change -= value;
                            }
                        }
                        break;
                    case 80:
                        range = value;
                        break;
                    case 135:
                        anim_p_info[anim]->iY_Offset_f = value;
                        break;
                    case 68:
                        anim_p_info[anim]->hard_line_f = (char) value;
                        break;
                    case 136:
                        anim_p_info[anim]->iY_Offset_Adjust_f = value;
                        break;
                    case 20:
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
                    case 76:
                        hit_on_f = 1;
                        if (anim_p_info[anim]->hit_on_frame == 0)
                        {
                            anim_p_info[anim]->hit_on_frame = frame;
                        }
                        value &= 0xFF;
                        attacking_part = value;

                        anim_p_info[anim]->attacking_part = attacking_part;

                        break;
                    case 77:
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
                        PX_ASSERT(attacking_part < 17, 238);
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
