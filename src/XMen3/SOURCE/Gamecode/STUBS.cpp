// STUBS.cpp -- animating the arena and the players, counting the players that are still in the game

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

G_Flags2_tag G_Flags2 = {
    1, 0, 15, 0, 2, 0, 1, 0, 1, 0, 1, 0, 2048, 1024, 2, 0, 60, 8, 1, 0, 60, 6, 60, 1, 60, 16, 1, 0, 20, 0, 1, 0, 3, 0, 3, 0, 9000, 9000, 5000, 500,
    1000, 800, 1, 0, 1000, 1, 1000, 500, 0, 0
};

/*
================
AnimationMovementBodge

Keeps two fighters whose animations move them within character_seperation of each other: one that is too far away is pulled back, with the shadow and
the places that the camera and the hits look at. Nothing happens while one of the two goes over from one animation to the next
================
*/
static void AnimationMovementBodge(G_Object_Type *object1_p, GS_Object_Type *pelvis_p)
{
    float vx;
    float vz;
    float rot;
    float dist;
    GS_Object_Type *pelvis1_p;
    GS_Object_Type *pelvis2_p;
    G_Object_Type *object2_p = &G_Objects[object1_p->object_number ^ 3];       // our name

    pelvis1_p = &pelvis_p[object1_p->object_number - 1];
    pelvis2_p = &pelvis_p[(object1_p->object_number ^ 3) - 1];

    vx = pelvis1_p->x - pelvis2_p->x;
    vz = pelvis1_p->z - pelvis2_p->z;

    dist = SquareRoot0(vx * vx + vz * vz);

    if (dist > character_seperation && !object1_p->animation_info.tween_f && !object2_p->animation_info.tween_f)
    {
        dist = character_seperation - 8.0f;

        rot = ratan2(vz, vx);

        vx = rcos(rot) * dist / 4096.0f;
        vz = rsin(rot) * dist / 4096.0f;

        vx += pelvis2_p->x;
        vz += pelvis2_p->z;

        vx -= pelvis1_p->x;
        vz -= pelvis1_p->z;

        object1_p->x += vx;
        object1_p->z += vz;
        pelvis1_p->x += vx;
        pelvis1_p->z += vz;
        Spheres[object1_p->object_number - 1][0].x += vx;
        Spheres[object1_p->object_number - 1][0].z += vz;
        otfoot[object1_p->object_number - 1].x += vx;
        otfoot[object1_p->object_number - 1].z += vz;
    }
}

/*
================
Count_Living_Players

How many players are still in the game; also in Living_Players. A player without energy counts as long as there are lives left
================
*/
int Count_Living_Players()
{
    int i;
    int count;
    int lives;

    count = 0;

    for (i = 0; i < 2; i++)
    {
        lives = G_Objects[i + 1].lives;

        if (!G_Objects[i + 1].dead_f && (!G_Objects[i + 1].no_energy_f || lives >= 2))
        {
            count++;
        }
    }

    Living_Players = count;
    return count;
}

/*
================
check_release_holdee

Lets go of the opponent whom this fighter holds: both stand and recoil
================
*/
void check_release_holdee(G_Object_Type *object_p)
{
    int thrower;
    int throwee;                                // our name

    if (object_p->throwee != -1)
    {
        throwee = object_p->throwee;
        object_p = &G_Objects[throwee + 1];
        thrower = G_Objects[throwee + 1].thrower;

        G_Objects[throwee + 1].state = STATE_STANDING;
        G_Objects[thrower + 1].state = STATE_STANDING;
        G_Objects[throwee + 1].current_move = RECOIL_MOVE;
        G_Objects[thrower + 1].current_move = RECOIL_MOVE;
        set_high_low_state(object_p);
        set_high_low_state(&G_Objects[thrower + 1]);
    }
}

/*
================
Animate_All

Animates the arena and the two players. An animation can carry a player too far away from the other; AnimationMovementBodge puts that right
================
*/
void Animate_All()
{
    int i;
    int o;
    G_Object_Type *object_p;
    GS_OBJECT_STRUCT pelvis_pos[2];
    float fYTemp;

    object_p = G_Objects;

    for (i = 0; i < 3; i++)
    {
        fYTemp = object_p->y;
        object_p->y += object_p->y_offset_adjust;

        if (i)
        {
            Do_Ceiling_Collision(i);
        }

        tgtAnimate_Object((tgt_Object_Type *) object_p);

        if (i)
        {
            for (o = i; o < 3; o++)
            {
                tgtGet_Sub_Object_Position(&G_Objects[o], &pelvis_pos[o - 1], body_part[o - 1][0], 0, 0, 0);
            }
        }

        if (i > 0 && !intro_f && !G_Transition_f && !world_coords && !object_p->transition_time
                && !G_Objects[object_p->object_number ^ 3].transition_time && !object_p->disable_boundary_f
                && !G_Objects[object_p->object_number ^ 3].disable_boundary_f && ObjectMoving(object_p) && object_p->tween_lock_part == -1)
        {
            AnimationMovementBodge(object_p, pelvis_pos);
        }

        object_p->y = fYTemp;
        object_p++;
    }
}
