// collide.cpp -- fighters against the walls, the ceiling and each other

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"
#include "names.h"

int g_Last_Collision_Offset;
int g_Merged_Collision_Offset;
float wall_collision_angle[2];
static int wall_hit_x;
static int wall_hit_z;

/*
================
DoWallShock

Stops a fighter that hit a wall, with a sound and a shock of the pad
================
*/
void DoWallShock(G_Object_Type *object_p)
{
    tgtGet_Sub_Object_Position(object_p, &sub_object, body_part[object_p->object_number - 1][14], 0, 0, 150);

    // Nothing sets wall_hit_x and wall_hit_z, so only the last arm is used. All of them do the same
    if (wall_hit_x == 0xACDCACE)
    {
        if (object_p->vz < object_p->vx)
        {
            if (object_p->human_f)
            {
                JoyPad_SetShockValue(control_list[object_p->object_number - 1], -1, 250, 5);
            }
            WallHitSound(object_p);
        }
        else
        {
            if (object_p->human_f)
            {
                JoyPad_SetShockValue(control_list[object_p->object_number - 1], -1, 250, 5);
            }
            WallHitSound(object_p);
        }
        object_p->vx = 0.0f;
        object_p->vz = 0.0f;
    }
    else if (wall_hit_z == 0xACDCACE)
    {
        if (object_p->vx < object_p->vz)
        {
            if (object_p->human_f)
            {
                JoyPad_SetShockValue(control_list[object_p->object_number - 1], -1, 250, 5);
            }
            WallHitSound(object_p);
        }
        else
        {
            if (object_p->human_f)
            {
                JoyPad_SetShockValue(control_list[object_p->object_number - 1], -1, 250, 5);
            }
            WallHitSound(object_p);
        }
        object_p->vx = 0.0f;
        object_p->vz = 0.0f;
    }
    else
    {
        object_p->vx = 0.0f;
        object_p->vz = 0.0f;
        if (object_p->human_f)
        {
            JoyPad_SetShockValue(control_list[object_p->object_number - 1], -1, 250, 5);
        }
        WallHitSound(object_p);
    }
}

/*
================
check_wall_animation

Starts the reaction of a fighter who was thrown or knocked against a wall. flags are those of the wall: one with any flag makes a fighter who recoils
or falls stick to it. vel isn't used
================
*/
void check_wall_animation(G_Object_Type *object_p, int vel, int flags)
{
    G_Object_Type *opp_p;

    opp_p = &G_Objects[object_p->last_nearest_player + 1];
    object_p->hit_wall_f = 0;
    object_p->flyback_f = 0;

    if (object_p->throwee != -1)
    {
        return;
    }
    if (object_p->thrower != -1)
    {
        return;
    }
    if (g_Nig4.iState)
    {
        return;
    }
    if (object_p->iGround_React_f || object_p->current_move == LIE_MOVE || object_p->current_move == GET_UP_MOVE
            || opp_p->animation_info.current_animation == SHARED_SB00_BNC_ANIM || opp_p->animation_info.current_animation == SHARED_SB10_BNC_ANIM
            || opp_p->animation_info.current_animation == SHARED_SB20_BNC_ANIM || opp_p->animation_info.current_animation == SHARED_SB21_BNC_ANIM
            || opp_p->animation_info.current_animation == SHARED_SN11_WAL_ANIM)
    {
        return;
    }
    if (CCC_p)
    {
        return;
    }
    if (opp_p->bNo_Opp_Wall_React_f)
    {
        return;
    }

    if (!(object_p->state & 0x10000000) && object_p->energy_meter && !object_p->doing_throw_reaction_f && flags)
    {
        float fYr;

        fYr = ratan2(object_p->x - G_Objects[object_p->object_number ^ 3].x, object_p->z - G_Objects[object_p->object_number ^ 3].z);

        if (object_p->current_move == RECOIL_MOVE
                && object_p->animation_info.current_animation != moves_to_anims[object_p->character_type][AIR_THROW_MISS_MOVE]
                && object_p->animation_info.current_animation != moves_to_anims[object_p->character_type][THROW_MISS_MOVE]
                && object_p->animation_info.current_animation != moves_to_anims[object_p->character_type][IDLE_MOVE]
                && object_p->uninteruptable_f != 4)
        {
            start_animation(object_p->object_number - 1, SHARED_SN00_WAL_ANIM);
            Process_Stun_Reaction(STUN_CHECK_COUNTER, object_p->last_nearest_player, object_p->object_number - 1, 0);
            object_p->landing_state = -1;
            object_p->yr = fYr;
            object_p->state |= 0x10000000;
        }
        else if (object_p->current_move == FALL_MOVE)
        {
            start_animation(object_p->object_number - 1, SHARED_SN10_WAL_ANIM);
            object_p->yr = fYr;
            object_p->state |= 0x10000000;
            object_p->land_anim = SHARED_SN11_WAL_ANIM;
            object_p->get_up_anim = SHARED_SB61_GUP_ANIM;
        }
    }
    else if (object_p->wall_stick && object_p->y - (object_p->floor_height - 100.0f) < -0.5f)
    {
        if (object_p->wall_stick == 1)
        {
            start_animation(object_p->object_number - 1, SHARED_SA40_WAL_ANIM);
            if (object_p->y - (object_p->floor_height - 650.0f) > 0.5f)
            {
                object_p->y = object_p->floor_height - 650.0f;
            }
            object_p->vy = -10.0f;
            object_p->fall_gravity = 4;
            object_p->uninteruptable_f = 1;
        }
        else
        {
            start_animation(object_p->object_number - 1, SHARED_SA41_WAL_ANIM);
            if (object_p->y - (object_p->floor_height - 650.0f) > 0.5f)
            {
                object_p->y = object_p->floor_height - 650.0f;
            }
            object_p->vy = -15.0f;
            object_p->fall_gravity = 10;
            object_p->uninteruptable_f = 1;
        }

        object_p->last_wall_stick = object_p->wall_stick;
        object_p->wall_stick = 0;
        object_p->yr = Get_Nearest_Wall_Angle(object_p);
        Camera_Shake = -30;
        object_p->current_move = FALL_MOVE;
        DoWallShock(object_p);
    }
}

/*
================
found_collision

Moves a fighter by dx and dz out of a wall, with everything that knows where the fighter is, and with the one that this fighter throws or is thrown
by. flags are those of the wall
================
*/
void found_collision(G_Object_Type *object_p, float dx, float dz, int flags)
{
    int i;

    if (intro_f)
    {
        return;
    }

    i = object_p->object_number - 1;

    if (object_p->tween_lock_part == -1)
    {
        object_p->x += dx;
        object_p->z += dz;
        Spheres[i][0].x += dx;
        Spheres[i][0].z += dz;
        otfoot[i].x += dx;
        otfoot[i].z += dz;
    }

    for (int iPartID = 0; iPartID < PHYSIC_BODY_PARTS_MAX; iPartID++)
    {
        object_p->fPartPos[iPartID][0] += dx;
        object_p->fPartPos[iPartID][2] += dz;
    }

    Slide_Attacker_Away_From_Wall(object_p->last_nearest_player, object_p->object_number - 1);

    if (object_p->fall_gravity == 1)
    {
        object_p->fall_gravity = 2;
    }

    check_wall_animation(object_p, (int) dist_2d(object_p->vx, object_p->vz), flags);

    if (object_p->throwee != -1)
    {
        G_Objects[object_p->throwee + 1].x += dx;
        G_Objects[object_p->throwee + 1].z += dz;
    }
    if (object_p->thrower != -1)
    {
        G_Objects[object_p->thrower + 1].x += dx;
        G_Objects[object_p->thrower + 1].z += dz;
    }

    object_p->last_wall_hit_count = 90;
}

/*
================
Get_Nearest_Wall_Angle

The direction away from the middle of the arena along one of the axes, as an angle of 0 to 4096 for a circle
================
*/
int Get_Nearest_Wall_Angle(G_Object_Type *object_p)
{
    float x;
    float z;

    x = object_p->x;
    z = object_p->z;

    if (fabsf(x) > fabsf(z))
    {
        if (x > 0.0f)
        {
            return 1024;
        }
        else
        {
            return -1024;
        }
    }
    else
    {
        if (z > 0.0f)
        {
            return 0;
        }
        else
        {
            return 2048;
        }
    }
}

/*
================
Update_Collision_Spheres

Takes over the places of the parts of both fighters' bodies for the tests of this frame
================
*/
void Update_Collision_Spheres()
{
    int i;
    int j;
    G_OBJECT_STRUCT *object_p;
    sphere_tag *sphere_p;

    object_p = &G_Objects[1];

    for (i = 0; i < 2; i++, object_p++)
    {
        gpGamePhysic->UpdateAllCharacterPositions(i);

        if (object_p->dead_f)
        {
            continue;
        }

        sphere_p = Spheres[i];

        for (j = 0; j < 16; j++)
        {
            tgtGet_Sub_Object_Position(object_p, &sub_object, body_part[i][j], 0, 0, 0);

            sphere_p->x = sub_object.x;
            sphere_p->y = sub_object.y;
            sphere_p->z = sub_object.z;
            if (j == 14)
            {
                sphere_p->y -= 80.0f;
            }
            sphere_p++;
        }
    }
}

/*
================
check_perimeter2

guess: said how far a fighter is from the edge of the arena. In the release it only makes sure that the arena is one of the nine, and returns 0
================
*/
int check_perimeter2(int i, int range)
{
    switch (Background_Number)
    {
    case 4:
        return 0;
    case 5:
        return 0;
    case 6:
        return 0;
    case 7:
        return 0;
    case 8:
        return 0;
    case 9:
        return 0;
    case 10:
        return 0;
    case 11:
        return 0;
    case 12:
        return 0;
    default:
        ASSERT_M(1==0, 711);
        break;
    }
    return 0;
}

/*
================
check_perimeter

Moves a fighter, 0 or 1, out of the walls of the arena
================
*/
void check_perimeter(int i)
{
    pxVec4f point1;
    pxVec4f vecPrevPoint;   // our name
    unsigned int wall_flags;

    tgtGet_Sub_Object_Position(&G_Objects[i + 1], &sub_object, body_part[i][0], 0, 0, 0);

    pxMath_SetFVector(point1, sub_object.x, 0.0f, sub_object.z, 1.0f);
    pxMath_SetFVector(vecPrevPoint, G_Objects[i + 1].fPartPrevPos[0][0], 0.0f, G_Objects[i + 1].fPartPrevPos[0][2], 1.0f);

    if (!G_Objects[i + 1].transition_time)
    {
        if (CheckPointToWallProximity(point1, vecPrevPoint, character_radius[G_Objects[i + 1].character_type], 1, &wall_flags))
        {
            found_collision(&G_Objects[i + 1], point1[0] - sub_object.x, point1[2] - sub_object.z, wall_flags);
            G_Objects[i + 1].at_wall_f = 1;
        }
    }
}

/*
================
CheckUninterruptable

Returns 1 when the attacker's hit doesn't interrupt what the opponent is doing. A hit counts only so often in a combo, by its class
================
*/
int CheckUninterruptable(G_Object_Type *attacker_p, G_Object_Type *opp_p)
{
    int flag;

    flag = 0;

    if (opp_p->uninteruptable_f == 1)
    {
        if (attacker_p->override_class >= 0)
        {
            if (attacker_p->combo_hits + attacker_p->multi_hits > 1)
            {
                if (attacker_p->combo_hits_timer >= 90 || attacker_p->class_info[attacker_p->override_class] < attacker_p->override_count)
                {
                    flag = 0;
                }
                else
                {
                    flag = 1;
                }
            }
            else
            {
                if (attacker_p->class_info[attacker_p->override_class] < attacker_p->override_count)
                {
                    flag = 0;
                }
                else
                {
                    flag = 1;
                }
            }
        }
        else
        {
            flag = 1;
        }
    }
    return flag;
}

/*
================
Uncollide

Pushes the two fighters apart when they stand in each other: how close they may come depends on their characters, what they are doing and how they
face each other. Who attacks pushes the other one away, along the direction in which the attacker looks
================
*/
void Uncollide()
{
    int i;
    int j;
    int k;
    int unc_i;
    int unc_k;
    GS_OBJECT_STRUCT sub[2];
    float x;
    float z;                    // our name
    float pos_x;                // our name
    float pos_z;                // our name
    int y_diff;
    float vx;
    float vz;
    float dist;
    float ang;
    int flag;
    int cdist;
    int tmp1;
    int tmp2;
    int iDist;
    int iTemp_Offset;

    if (Victim_f)
    {
        return;
    }

    for (i = 0; i < 2; i++)
    {
        tgtGet_Sub_Object_Position(&G_Objects[i + 1], &sub[i], body_part[i][0], 0, 0, 0);
    }

    for (j = 0; j < 1; j++)
    {
        for (i = 0; i < 2; i++)
        {
            if (G_Objects[i + 1].character_type == -1)
            {
                continue;
            }

            for (k = i + 1; k < 2; k++)
            {
                if (G_Objects[k + 1].character_type == -1)
                {
                    continue;
                }

                // How far apart the two have to stay
                flag = 0;

                if (G_Objects[i + 1].state & STATE_CROUCHING)
                {
                    tmp1 = collision_range_crouch[G_Objects[i + 1].character_type];
                }
                else if (G_Objects[i + 1].flipped_f != G_Objects[k + 1].flipped_f)
                {
                    tmp1 = collision_range_toes[G_Objects[i + 1].character_type];
                }
                else
                {
                    tmp1 = collision_range[G_Objects[i + 1].character_type];
                }

                if (G_Objects[k + 1].state & STATE_CROUCHING)
                {
                    tmp2 = collision_range_crouch[G_Objects[k + 1].character_type];
                }
                else if (G_Objects[i + 1].flipped_f != G_Objects[k + 1].flipped_f)
                {
                    tmp2 = collision_range_toes[G_Objects[k + 1].character_type];
                }
                else
                {
                    tmp2 = collision_range[G_Objects[k + 1].character_type];
                }

                if (G_Objects[i + 1].collision_range && G_Objects[k + 1].collision_range)
                {
                    tmp1 = G_Objects[i + 1].collision_range;
                    tmp2 = G_Objects[k + 1].collision_range;
                    if (tmp1 < tmp2)
                    {
                        cdist = tmp2;
                    }
                    else
                    {
                        cdist = tmp1;
                    }
                }
                else if (G_Objects[i + 1].collision_range)
                {
                    cdist = G_Objects[i + 1].collision_range;
                }
                else if (G_Objects[k + 1].collision_range)
                {
                    cdist = G_Objects[k + 1].collision_range;
                }
                else if (CheckUninterruptable(&G_Objects[k + 1], &G_Objects[i + 1]) || G_Objects[i + 1].current_move == LIE_MOVE)
                {
                    cdist = tmp1;
                }
                else if (CheckUninterruptable(&G_Objects[i + 1], &G_Objects[k + 1]) || G_Objects[k + 1].current_move == LIE_MOVE)
                {
                    cdist = tmp2;
                }
                else
                {
                    if (tmp1 < tmp2)
                    {
                        cdist = tmp1;
                    }
                    else
                    {
                        cdist = tmp2;
                    }
                }

                // It differs with the sides that they turn to each other, and goes over to the new value bit by bit
                G_Objects[i + 1].iFace_Relative_f = Get_Facing_Relative(i, k);
                G_Objects[k + 1].iFace_Relative_f = Get_Facing_Relative(k, i);

                g_Merged_Collision_Offset = g_Collision_Range_Offset[G_Objects[i + 1].character_type][G_Objects[i + 1].iFace_Relative_f];
                iTemp_Offset = g_Collision_Range_Offset[G_Objects[k + 1].character_type][G_Objects[k + 1].iFace_Relative_f];
                g_Merged_Collision_Offset += iTemp_Offset;

                if (g_Merged_Collision_Offset != g_Last_Collision_Offset)
                {
                    iDist = g_Merged_Collision_Offset - g_Last_Collision_Offset;
                    g_Last_Collision_Offset += iDist / 7;
                    g_Merged_Collision_Offset = g_Last_Collision_Offset;
                }
                cdist += g_Merged_Collision_Offset;

                dist = NewDistance_2D(sub[i].x, sub[i].z, sub[k].x, sub[k].z);
                if (dist < cdist)
                {
                    flag = 1;
                }

                // The same for the height
                y_diff = 300;
                if ((G_Objects[i + 1].state & STATE_FLYING) || (G_Objects[k + 1].state & STATE_FLYING))
                {
                    y_diff = 700;
                }
                else if (sub[i].y < sub[k].y)    // i is the upper one
                {
                    if (G_Objects[i + 1].collision_yl_range && G_Objects[k + 1].collision_yh_range)
                    {
                        tmp1 = G_Objects[i + 1].collision_yl_range;
                        tmp2 = G_Objects[k + 1].collision_yh_range;
                        if (tmp1 < tmp2)
                        {
                            y_diff = tmp1;
                        }
                        else
                        {
                            y_diff = tmp2;
                        }
                    }
                    else if (G_Objects[i + 1].collision_yl_range)
                    {
                        y_diff = G_Objects[i + 1].collision_yl_range;
                    }
                    else if (G_Objects[k + 1].collision_yh_range)
                    {
                        y_diff = G_Objects[k + 1].collision_yh_range;
                    }
                }
                else
                {
                    if (G_Objects[i + 1].collision_yh_range && G_Objects[k + 1].collision_yl_range)
                    {
                        tmp1 = G_Objects[i + 1].collision_yh_range;
                        tmp2 = G_Objects[k + 1].collision_yl_range;
                        if (tmp1 < tmp2)
                        {
                            y_diff = tmp1;
                        }
                        else
                        {
                            y_diff = tmp2;
                        }
                    }
                    else if (G_Objects[i + 1].collision_yh_range)
                    {
                        y_diff = G_Objects[i + 1].collision_yh_range;
                    }
                    else if (G_Objects[k + 1].collision_yl_range)
                    {
                        y_diff = G_Objects[k + 1].collision_yl_range;
                    }
                }

                if (flag && fabsf(sub[i].y - sub[k].y) < y_diff)
                {
                    // Each of them goes half the way
                    dist = cdist - dist;
                    dist *= 0.5f;

                    x = sub[i].x - sub[k].x;
                    z = sub[i].z - sub[k].z;
                    ang = ratan2(z, -x);

                    {
                        float temp_ang;

                        if (G_Objects[i + 1].hard_line_f)
                        {
                            temp_ang = G_Objects[i + 1].hard_movement_angle;
                        }
                        else if (G_Objects[k + 1].hard_line_f)
                        {
                            temp_ang = G_Objects[k + 1].hard_movement_angle;
                            temp_ang += 2048.0f;
                        }
                        // BUG: without a hard line at either of them temp_ang has no value
                        if (fabsf(angle_diff(temp_ang, ang)) < 512.0f)
                        {
                            ang = temp_ang;
                        }
                    }

                    if (G_Objects[i + 1].current_move == EVADE_MOVE && G_Objects[i + 1].short_dash_f)
                    {
                        if (G_Objects[i + 1].short_dash_dir == 4)
                        {
                            ang -= 512.0f;
                        }
                        else
                        {
                            ang += 512.0f;
                        }
                    }

                    if (G_Objects[i + 1].movement_state == 18 && G_Objects[i + 1].walk_dir && G_Objects[i + 1].walk_dir != 4)
                    {
                        if (G_Objects[i + 1].walk_dir >= 1 && G_Objects[i + 1].walk_dir <= 3)
                        {
                            ang += 1024.0f;
                        }
                        else
                        {
                            ang -= 1024.0f;
                        }
                    }

                    // guess: the turn back to -2048 to 2048. Nothing reads ang afterwards
                    if (ang > 2048.0f)
                    {
                        ang -= 4096.0f;
                    }
                    else if (ang < -2048.0f)
                    {
                        ang += 4096.0f;
                    }

                    if (G_Objects[i + 1].hard_line_f && anim_p_info[G_Objects[i + 1].animation_info.current_animation]->hit_on_frame)
                    {
                        tgtGet_Sub_Object_Position(&G_Objects[i + 1], &tsobject, body_part[i][0], 0, 0, 0);
                        pos_x = tsobject.x;
                        pos_z = tsobject.z;
                        tgtGet_Sub_Object_Position(&G_Objects[k + 1], &tsobject, body_part[k][0], 0, 0, 0);
                        ang = ratan2(pos_x - tsobject.x, pos_z - tsobject.z);

                        if (fabsf(angle_diff(ang, G_Objects[i + 1].hard_object_angle)) > 1024.0f)
                        {
                            vx = -((int) dist * rsin(fmodf(ang, 4096.0f))) >> 12;
                            vz = -((int) dist * rcos(fmodf(ang, 4096.0f))) >> 12;
                        }
                        else
                        {
                            vx = -((int) dist * rsin(fmodf(G_Objects[i + 1].hard_object_angle, 4096.0f))) >> 12;
                            vz = -((int) dist * rcos(fmodf(G_Objects[i + 1].hard_object_angle, 4096.0f))) >> 12;
                        }
                    }
                    else if (G_Objects[k + 1].hard_line_f && anim_p_info[G_Objects[k + 1].animation_info.current_animation]->hit_on_frame)
                    {
                        tgtGet_Sub_Object_Position(&G_Objects[k + 1], &tsobject, body_part[k][0], 0, 0, 0);
                        pos_x = tsobject.x;
                        pos_z = tsobject.z;
                        tgtGet_Sub_Object_Position(&G_Objects[i + 1], &tsobject, body_part[i][0], 0, 0, 0);
                        ang = ratan2(pos_x - tsobject.x, pos_z - tsobject.z);

                        if (fabsf(angle_diff(ang, G_Objects[k + 1].hard_object_angle)) > 1024.0f)
                        {
                            vx = (int) dist * rsin(fmodf(ang, 4096.0f)) >> 12;
                            vz = (int) dist * rcos(fmodf(ang, 4096.0f)) >> 12;
                        }
                        else
                        {
                            vx = (int) dist * rsin(fmodf(G_Objects[k + 1].hard_object_angle, 4096.0f)) >> 12;
                            vz = (int) dist * rcos(fmodf(G_Objects[k + 1].hard_object_angle, 4096.0f)) >> 12;
                        }
                    }
                    else
                    {
                        float fYr;

                        // Nobody attacks: along the direction of who runs, or else straight away from each other
                        if (G_Objects[i + 1].current_move == RUN_MOVE)
                        {
                            fYr = G_Objects[i + 1].yr;
                        }
                        else if (G_Objects[k + 1].current_move == RUN_MOVE)
                        {
                            fYr = G_Objects[k + 1].yr + 2048.0f;
                        }
                        else if (G_Objects[i + 1].state & STATE_IN_AIR)
                        {
                            tgtGet_Sub_Object_Position(&G_Objects[i + 1], &tsobject, body_part[i][0], 0, 0, 0);
                            pos_x = tsobject.x;
                            pos_z = tsobject.z;
                            tgtGet_Sub_Object_Position(&G_Objects[k + 1], &tsobject, body_part[k][0], 0, 0, 0);
                            fYr = ratan2(pos_x - tsobject.x, pos_z - tsobject.z);
                        }
                        else if (G_Objects[k + 1].state & STATE_IN_AIR)
                        {
                            tgtGet_Sub_Object_Position(&G_Objects[k + 1], &tsobject, body_part[k][0], 0, 0, 0);
                            pos_x = tsobject.x;
                            pos_z = tsobject.z;
                            tgtGet_Sub_Object_Position(&G_Objects[i + 1], &tsobject, body_part[i][0], 0, 0, 0);
                            fYr = ratan2(pos_x - tsobject.x, pos_z - tsobject.z);
                            fYr += 2048.0f;
                        }
                        else
                        {
                            fYr = ratan2(G_Objects[i + 1].x - G_Objects[k + 1].x, G_Objects[i + 1].z - G_Objects[k + 1].z);
                        }

                        if (fYr > 2048.0f)
                        {
                            fYr -= 4096.0f;
                        }
                        else if (fYr < -2048.0f)
                        {
                            fYr += 4096.0f;
                        }

                        vx = -(float) ((int) dist * rsin(fmodf(fYr, 4096.0f)) >> 12);
                        vz = -(float) ((int) dist * rcos(fmodf(fYr, 4096.0f)) >> 12);
                    }

                    unc_i = G_Objects[i + 1].uncollideable_f;
                    unc_k = G_Objects[k + 1].uncollideable_f;

                    if (unc_i == 3 || unc_k == 3)
                    {
                        vx *= 0.125f;
                        vz *= 0.125f;
                    }
                    if (unc_i == 3)
                    {
                        unc_i = 0;
                    }
                    if (unc_k == 3)
                    {
                        unc_k = 0;
                    }

                    if (unc_i == 0 && unc_k != 2)
                    {
                        if (G_Objects[k + 1].at_wall_f)
                        {
                            G_Objects[k + 1].x += vx;
                            G_Objects[k + 1].z += vz;
                            sub[k].x += vx;
                            sub[k].z += vz;
                        }
                        else
                        {
                            G_Objects[i + 1].x -= vx;
                            G_Objects[i + 1].z -= vz;
                            sub[i].x -= vx;
                            sub[i].z -= vz;
                        }
                    }
                    if (unc_k == 0 && unc_i != 2)
                    {
                        if (G_Objects[k + 1].at_wall_f)
                        {
                            G_Objects[i + 1].x -= vx;
                            G_Objects[i + 1].z -= vz;
                            sub[i].x -= vx;
                            sub[i].z -= vz;
                        }
                        else
                        {
                            G_Objects[k + 1].x += vx;
                            G_Objects[k + 1].z += vz;
                            sub[k].x += vx;
                            sub[k].z += vz;
                        }
                    }
                }
                else
                {
                    G_Objects[i + 1].state &= ~0x8000000;
                    G_Objects[k + 1].state &= ~0x8000000;
                }
            }
        }
    }
}

/*
================
Get_Facing_Relative

On which side of a fighter the opponent stands: 0 where the fighter looks, 1 behind, 2 and 3 to the sides. A fighter who is turned round (flipped_f)
has the sides the other way round
================
*/
int Get_Facing_Relative(int iPlayer, int iOpponent)
{
    float fAngle;
    int iDirection;

    fAngle = atan2f(G_Objects[iPlayer + 1].x - G_Objects[iOpponent + 1].x, G_Objects[iPlayer + 1].z - G_Objects[iOpponent + 1].z);
    fAngle = G_Objects[iPlayer + 1].yr * 6.2831855f / 4096.0f - fAngle;

    if (fAngle < -3.1415927f)
    {
        fAngle += 6.2831855f;
    }
    else if (fAngle > 3.1415927f)
    {
        fAngle -= 6.2831855f;
    }

    if (fAngle >= -0.7853982f && fAngle <= 0.7853982f)    // 45 degrees to each side
    {
        iDirection = 0;
    }
    else if (fAngle < -0.7853982f && fAngle > -2.3561945f)    // up to 135 degrees
    {
        if (!G_Objects[iPlayer + 1].flipped_f)
        {
            iDirection = 3;
        }
        else
        {
            iDirection = 2;
        }
    }
    else if (fAngle > 0.7853982f && fAngle < 2.3561945f)
    {
        if (!G_Objects[iPlayer + 1].flipped_f)
        {
            iDirection = 2;
        }
        else
        {
            iDirection = 3;
        }
    }
    else
    {
        iDirection = 1;
    }
    return iDirection;
}

/*
================
Slide_Attacker_Away_From_Wall

When a fighter who recoils is stopped by a wall, the attacker is pushed back instead: the closer the two stand, the further
================
*/
void Slide_Attacker_Away_From_Wall(int iAttacker, int iReactor)
{
    int iSeperation;
    float fAngle;
    float fPercent_Seperation;
    float fBack_Percent_Seperation;
    G_Object_Type *pAttacker;
    G_Object_Type *pReactor;
    GS_OBJECT_STRUCT pTemp[2];

    pAttacker = &G_Objects[iAttacker + 1];
    pReactor = &G_Objects[iReactor + 1];

    if (pReactor->current_move != RECOIL_MOVE)
    {
        return;
    }

    tgtGet_Sub_Object_Position(&G_Objects[1], &pTemp[0], body_part[iAttacker][0], 0, 0, 0);
    tgtGet_Sub_Object_Position(&G_Objects[2], &pTemp[1], body_part[iAttacker][0], 0, 0, 0);

    iSeperation = abs((int) Distance_2D(pTemp[0].x, pTemp[0].z, pTemp[1].x, pTemp[1].z));
    fPercent_Seperation = iSeperation / 1250.0f;
    if (fPercent_Seperation > 1.0f)
    {
        fPercent_Seperation = 1.0f;
    }
    fBack_Percent_Seperation = 1.0f - fPercent_Seperation;

    fAngle = pAttacker->hard_object_angle * 6.2831855f / 4096.0f;
    fAngle -= 3.1415927f;
    if (fAngle > 3.1415927f)
    {
        fAngle -= 6.2831855f;
    }
    if (fAngle < -3.1415927f)
    {
        fAngle += 6.2831855f;
    }

    pAttacker->x += -(fabsf(pReactor->vx) * fBack_Percent_Seperation * 3.0f) * sinf(fAngle);
    pAttacker->z += -(fabsf(pReactor->vz) * fBack_Percent_Seperation * 3.0f) * cosf(fAngle);
}

/*
================
Do_Ceiling_Collision

Keeps a fighter below the ceiling, in the arenas that have one. A jump ends there, and who jumps forwards or back or falls gets the
reaction to a wall. iPlayer_Obj is the fighter's object_number, 1 or 2
================
*/
void Do_Ceiling_Collision(int iPlayer_Obj)
{
    float fHead_To_Top;
    float fHeight;
    GS_Object_Type Head_Pos;
    pxVec4f vecPoint;       // our name
    G_Object_Type *pObject;

    pObject = &G_Objects[iPlayer_Obj];

    if (!g_Do_Ceiling_Collision)
    {
        return;
    }

    pxMath_SetFVector(vecPoint, pObject->x, 0.0f, pObject->z, 0.0f);
    if (func_0015CF58(vecPoint, &fHeight))
    {
        pObject->fCeiling_Height = fHeight;
    }
    else
    {
        pObject->fCeiling_Height = 0.0f;
    }

    if (pObject->fCeiling_Height == 0.0f)
    {
        return;
    }
    if (G_Objects[1].thrower != -1 || G_Objects[1].throwee != -1 || G_Objects[2].thrower != -1 || G_Objects[2].throwee != -1
            || CCC_p || intro_f || G_Transition_f)
    {
        return;
    }

    tgtGet_Sub_Object_Position(pObject, &Head_Pos, body_part[iPlayer_Obj - 1][14], 0, 0, 0);

    fHead_To_Top = Head_Pos.y - pObject->fCeiling_Height;

    if (fHead_To_Top < 0.0f)    // y goes down
    {
        pObject->y -= fHead_To_Top;

        if (((pObject->current_move == JUMP_MOVE || pObject->current_move == JUMPB_MOVE || pObject->current_move == JUMPF_MOVE) && pObject->vy < 0.0f)
                || (pObject->current_move == FALL_MOVE && pObject->animation_info.current_animation != SHARED_SN10_WAL_ANIM))
        {
            pObject->vy = 0.0f;
            pObject->vx = 0.0f;
            pObject->vz = 0.0f;

            if (pObject->current_move != JUMP_MOVE)
            {
                start_animation(pObject->object_number - 1, SHARED_SN10_WAL_ANIM);
                pObject->state |= 0x10000000;
                pObject->land_anim = SHARED_SN11_WAL_ANIM;
                pObject->get_up_anim = SHARED_SB61_GUP_ANIM;
            }
        }
    }
}
