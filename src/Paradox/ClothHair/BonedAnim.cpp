// BonedAnim.cpp -- moves hair and cloaks with wind and gravity, and keeps them out of the body

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../PxDebug.h"
#include "../PS2/Renderer/Character/Edge.h"
#include "../../PS2/Maths/ps2vector.h"
#include "../../PS2/Renderer/ps2Timer.h"

// Angles are in radians here, and in 4096ths of a circle in the objects
float cloak_vert_widest;
float cloak_vert_highest_y;
float cloak_vert_lowest_y;
_CloakLoad gCloakLoad;
tDeflector *gDeflectors_p[2][2];
CLOTH_HAIR *gCloth_Params[2][2];
float gTest_ang_limit = 0.7853982f;     // pi / 4: how far a strand of hair may bend at one part
float gCloth_time;    // our name; how long the last hair or cloak took
int gNum_collision_checks;
float gCloth_rand_wind;
pxVec4f cloak_bones[30];
VU_VECTOR hair_pos[2][14];
VU_VECTOR hair_vel[2][14];

/*
================
pxAnim_SlowReverseLookup

Finds the number in the model of a part that the animations know as `part`. -1 when the model doesn't have it
================
*/
int pxAnim_SlowReverseLookup(tgt_Object_Type *object_p, int part)
{
    int kk;
    int ind;
    int *list;
    MODEL_TYPE *model_p = Get_Instance_Model(object_p);

    list = model_p->animation_usage_p[0];

    for (kk = 0; kk < 150; kk++)
    {
        // -2, -3 and so on stand for 0, 1 and so on
        ind = list[kk];
        if (ind < -1)
        {
            ind = -2 - ind;
        }
        if (ind == part)
        {
            return kk;
        }
    }

    return -1;
}

/*
================
tgtSet_Deflectors

Sets the parts of a character's body that push its cloak or its hair away. character is 0 or 1, deflector_type 0 for the cloak and 1 for the hair.
The list ends with an index of -1
================
*/
void tgtSet_Deflectors(int character, int deflector_type, tDeflector *deflector)
{
    PX_ASSERT(character==0 || character==1, 268);
    gDeflectors_p[character][deflector_type] = deflector;
}

/*
================
tgtSet_Cloth_Params

Sets how a character's cloak or hair moves. character is 0 or 1, cloth_type 0 for the cloak and 1 for the hair
================
*/
void tgtSet_Cloth_Params(int character, int cloth_type, CLOTH_HAIR *cloth_param_p)
{
    gCloth_Params[character][cloth_type] = cloth_param_p;
}

/*
================
Get_Bones_Pos_For_Deflection

Notes in cloak_bones where the parts of the body are now that push the cloak or the hair away
================
*/
void Get_Bones_Pos_For_Deflection(int ch, int type, tgt_Object_Type *object_p)
{
    int ii;
    tDeflector *def_p = gDeflectors_p[ch][type];
    tgt_Object_Type tsobject;

    gNum_collision_checks = 0;

    for (ii = 0; def_p[ii].index != -1; ii++)
    {
        gNum_collision_checks++;
        tgtGet_Sub_Object_Position(object_p, &tsobject, def_p[ii].index, 0, 0, 0);

        // The fourth number is the size of the part
        *(VU_VECTOR *) cloak_bones[ii] = VU_SetVector(tsobject.x, tsobject.y, tsobject.z, def_p[ii].dist);
    }
}

/*
================
VU_check_against_limbs    // our name

Pushes a point out of the parts of the body that Get_Bones_Pos_For_Deflection has noted. With more than one it moves by the mean
================
*/
inline VU_VECTOR VU_check_against_limbs(VU_VECTOR point)
{
    int ii;
    VU_VECTOR sum_vec = 0;
    int repel_count = 0;

    for (ii = 0; ii < gNum_collision_checks; ii++)
    {
        // vf6 the size of the part, vf30 the way from it to the point. Is it shorter than the size, the point moves out to it
        __asm__ __volatile__(
            "lqc2         vf4, 0(%3)\n"
            "vaddw.x      vf6, vf0, vf4w\n"
            "vmul.xyzw    vf7, vf6, vf6\n"
            "vsub.xyz     vf30, %2, vf4\n"
            "vmul.xyz     vf31, vf30, vf30\n"
            "vaddy.x      vf31, vf31, vf31y\n"
            "vaddz.x      vf31, vf31, vf31z\n"
            "qmfc2        $3, vf31\n"
            "mtc1         $3, $f3\n"
            "qmfc2        $4, vf7\n"
            "mtc1         $4, $f4\n"
            "c.olt.s      $f3, $f4\n"
            "bc1fl        1f\n"
            "nop\n"
            "vrsqrt       Q, vf6x, vf31x\n"
            "vwaitq\n"
            "vmulq.xyzw   vf29, vf30, Q\n"
            "vsub.xyz     vf29, vf29, vf30\n"
            "vadd.xyz     %0, %0, vf29\n"
            "addi         %1, %1, 1\n"
            "1:\n"
            : "=j"(sum_vec), "=r"(repel_count) : "j"(point), "r"(cloak_bones[ii]), "0"(sum_vec), "1"(repel_count)
            : "$3", "$4", "$6", "$f3", "$f4", "vf4", "vf6", "vf7", "vf29", "vf30", "vf31");
    }

    if (repel_count)
    {
        if (repel_count != 1)
        {
            sum_vec = VU_ScaleVector(sum_vec, 1.0f / repel_count);
        }

        point = VU_AddVectorW1(point, sum_vec);
    }

    return point;
}

/*
================
Update_Boned_Hair

Moves a character's hair by one frame: the ends of its parts fly on, with wind and gravity, and the parts before them are turned to point there.
Does nothing for a character without hair of this kind. Nightcrawler's hair is his tail: when an animation moves that
(NIGHTCRAWLER_TRIGGER), the parts follow the animation after 12 frames, and only the places are kept
================
*/
void Update_Boned_Hair(tgt_Object_Type *object_p)
{
    static int num_animated_frames[3];    // our name; for how many frames the animation has moved the tail

    MODEL_TYPE *model_p;
    int *hair_bones_p;    // our name
    int ii;
    int model_part;
    int parent;
    int grandparent;
    float yr;
    float wind_x;
    float wind_z;
    float momentum;    // our name
    float lowest_y;    // our name
    VU_VECTOR nature;
    VU_VECTOR pos;    // our name
    VU_VECTOR old_pos;
    VU_VECTOR parent_pos;    // our name
    VU_VECTOR vel;    // our name
    VU_VECTOR trans;
    VU_VECTOR res;
    pxVec4f temp;    // our name
    pxMatrix44 inv_matrix;
    pxVec4f rot;
    float length;
    float ang;
    float ang2;
    CLOTH_HAIR *Cloth_param_p;
    G_Object_Type *player_p = (G_Object_Type *) object_p;    // our name

    if (object_p->object_number >= 3)
    {
        return;
    }

    Cloth_param_p = gCloth_Params[object_p->object_number - 1][1];
    if (!Cloth_param_p)
    {
        return;
    }

    momentum = Cloth_param_p->fMomentum;
    model_p = Get_Instance_Model(object_p);
    hair_bones_p = model_p->hair_bones_p;

    if (player_p->character_type == 10 && player_p->tail_anim_f)
    {
        Update_Position(model_p);

        for (ii = 0; ii < model_p->num_hair_bones && (model_part = hair_bones_p[ii]) != 1e6; ii++)
        {
            tgtUnLock_Sub_Object(object_p, model_part);

            if (object_p->animation_info.frame < 12)
            {
                // From where it was to the place in the animation
                Update_Sub_Position_Forced(object_p, model_part);
                pos = hair_pos[object_p->object_number - 1][ii];
                trans = VU_GetTranslation(model_p->hier_p[model_part].world_rotation);
                trans = VU_ScaleVector(trans, 0.2f);
                pos = VU_ScaleVector(pos, 0.8f);
                pos = VU_AddVector(pos, trans);
                hair_pos[object_p->object_number - 1][ii] = pos;
            }
            else
            {
                Update_Sub_Position_Forced(object_p, model_part);
                pos = VU_GetTranslation(model_p->hier_p[model_part].world_rotation);
                hair_pos[object_p->object_number - 1][ii] = pos;
            }
        }

        num_animated_frames[object_p->object_number]++;
        if (num_animated_frames[object_p->object_number] >= 12)
        {
            return;
        }
    }
    else
    {
        num_animated_frames[object_p->object_number] = 0;
    }

    Get_Bones_Pos_For_Deflection(object_p->object_number - 1, 1, object_p);

    if (object_p->flipped_f)
    {
        yr = object_p->yr * (2.0f * 3.1415927f) / 4096.0f - 3.1415927f / 2.0f + Cloth_param_p->fWindAngle;
    }
    else
    {
        yr = object_p->yr * (2.0f * 3.1415927f) / 4096.0f - 3.1415927f / 2.0f - Cloth_param_p->fWindAngle;
    }

    wind_x = cosf(yr);
    wind_z = -sinf(yr);

    wind_x *= gCloth_rand_wind * Cloth_param_p->fWind / 100.0f;
    wind_z *= gCloth_rand_wind * Cloth_param_p->fWind / 100.0f;

    nature = VU_SetVector(wind_x, Cloth_param_p->fGravity, wind_z, 0.0f);

    for (ii = 0; ii < model_p->num_hair_bones && (model_part = hair_bones_p[ii]) != 1e6; ii++)
    {
        if (player_p->character_type == 10 && player_p->tail_anim_f)
        {
            parent = hair_bones_p[ii - 1];
            grandparent = hair_bones_p[ii - 2];

            Update_Sub_Position_Forced(object_p, model_part);

            pos = hair_pos[object_p->object_number - 1][ii];
            parent_pos = hair_pos[object_p->object_number - 1][ii - 1];
            if (ii < 2)
            {
                continue;
            }

            length = VU_VectorLength(VU_LoadVector(model_p->hier_p[model_part].bone));
        }
        else
        {
            tgtLock_Sub_Object(object_p, model_part);

            parent = hair_bones_p[ii - 1];
            grandparent = hair_bones_p[ii - 2];

            Update_Sub_Position_Forced(object_p, model_part);

            // The first two parts of the hair move with the head
            if (ii < 2)
            {
                hair_pos[object_p->object_number - 1][ii] =
                        VU_GetTranslation(model_p->hier_p[model_part].world_rotation);
                continue;
            }

            res = VU_GetTranslation(model_p->hier_p[parent].world_rotation);
            parent_pos = hair_pos[object_p->object_number - 1][ii - 1];
            parent_pos = VU_InterpolateVector(res, parent_pos, Cloth_param_p->fPlasticity);

            // Move the end of this part, but keep it at its distance from the one before, and out of the body
            pos = hair_pos[object_p->object_number - 1][ii];
            old_pos = pos;
            vel = hair_vel[object_p->object_number - 1][ii];
            hair_pos[object_p->object_number - 1][ii - 1] = parent_pos;
            res = VU_ScaleVector(vel, momentum);
            pos = VU_AddVector(pos, res);
            pos = VU_AddVector(pos, nature);

            length = VU_VectorLength(VU_LoadVector(model_p->hier_p[model_part].bone));
            pos = VU_Limit_Distance_From(pos, parent_pos, length * 1.2f);
            pos = VU_SetW1(pos);

            vel = VU_SubVector(pos, old_pos);
            if (VU_LengthSquaredVector(vel) > Cloth_param_p->fFriction * Cloth_param_p->fFriction)
            {
                vel = VU_ScaleVector(VU_Normalize(vel), Cloth_param_p->fFriction);
            }
            hair_vel[object_p->object_number - 1][ii] = vel;
        }

        pos = VU_Limit_Closeness_To(pos, parent_pos, length * 0.6f);
        pos = VU_check_against_limbs(pos);

        // Not into the floor, but it may hang down where there is none
        *(VU_VECTOR *) temp = pos;
        lowest_y = object_p->floor_height - 50.0f;
        if (temp[1] > lowest_y && temp[1] < object_p->floor_height + 400.0f)
        {
            temp[1] = lowest_y;
            pos = VU_SetVector(temp[0], temp[1], temp[2], temp[3]);
        }

        // Turn the part before it so that it points there
        pxMath_InverseMatrix(inv_matrix, model_p->hier_p[grandparent].world_rotation);
        res = VU_ApplyMatrix(inv_matrix, pos);
        *(VU_VECTOR *) temp = res;

        ang = -atan2f(temp[1], temp[2]);
        ang2 = atan2f(temp[0], temp[2]);

        if (ang > 3.1415927f)
        {
            ang -= 2.0f * 3.1415927f;
        }
        if (ang < -3.1415927f)
        {
            ang += 2.0f * 3.1415927f;
        }

        if (ii == 2)
        {
            if (ang > 3.1415927f / 2.0f)
            {
                ang = 3.1415927f / 2.0f;
            }
            if (ang < -3.1415927f / 2.0f)
            {
                ang = -3.1415927f / 2.0f;
            }
        }
        else
        {
            if (ang > gTest_ang_limit)
            {
                ang = gTest_ang_limit;
            }
            if (ang < -gTest_ang_limit)
            {
                ang = -gTest_ang_limit;
            }
        }

        if (ang2 > 3.1415927f)
        {
            ang2 -= 2.0f * 3.1415927f;
        }
        if (ang2 < -3.1415927f)
        {
            ang2 += 2.0f * 3.1415927f;
        }

        if (ang2 > gTest_ang_limit)
        {
            ang2 = gTest_ang_limit;
        }
        if (ang2 < -gTest_ang_limit)
        {
            ang2 = -gTest_ang_limit;
        }

        rot[0] = ang;
        rot[1] = ang2;
        rot[2] = 0.0f;
        rot[3] = 1.0f;

        if (ii >= 3 || player_p->character_type != 10)
        {
            trans = VU_GetTranslation(model_p->hier_p[parent].local_rotation);
            pxMath_RotMatrix(model_p->hier_p[parent].local_rotation, g_matUnit, rot);
            *(VU_VECTOR *) model_p->hier_p[parent].local_rotation[3] = trans;
        }

        hair_pos[object_p->object_number - 1][ii] = pos;
    }

    gCloth_time = ReadPC0() * 1000.0f / 300000000.0f;       // milliseconds, at 300 MHz
}

/*
================
cloak_verts_priority_cmp

For qsort: the highest priority first
================
*/
int cloak_verts_priority_cmp(const void *p1, const void *p2)
{
    cloak_vert_type *pa = (cloak_vert_type *) p1;
    cloak_vert_type *pb = (cloak_vert_type *) p2;

    if (pa->priority < pb->priority)
    {
        return 1;
    }
    else
    {
        return -1;
    }
}

/*
================
cloak_verts_cmp

For qsort: from top to bottom, at the same height from the middle to the sides, and in the same place the larger nz first. Nothing uses it
================
*/
int cloak_verts_cmp(const void *p1, const void *p2)
{
    cloak_vert_type *pa = (cloak_vert_type *) p1;
    cloak_vert_type *pb = (cloak_vert_type *) p2;

    if (fabsf(pa->pos[1] - pb->pos[1]) < 40.0f)
    {
        if (fabsf(pa->pos[0] - pb->pos[0]) < 10.0f)
        {
            if (pa->nz < pb->nz)
            {
                return 1;
            }
            else
            {
                return -1;
            }
        }
        else
        {
            if (fabsf(pa->pos[0]) > fabsf(pb->pos[0]))
            {
                return 1;
            }
            else
            {
                return -1;
            }
        }
    }
    else
    {
        if (pa->pos[1] > pb->pos[1])
        {
            return 1;
        }
        else if (pa->pos[1] < pb->pos[1])
        {
            return -1;
        }
        return 0;
    }
}

/*
================
choose_cloak_vert_parent

Finds out what each vertex of a new cloak hangs on: a parent above it, a sibling beside it, or a clone in the same place. Then sorts them, so that
Update_Cloak can go through them once. model_p isn't used
================
*/
void choose_cloak_vert_parent(MODEL_TYPE *model_p)
{
    int ii;
    int jj;
    float nearest_x;
    float nearest_y;
    float dist;
    int dad;
    int flag;
    int num_passes;    // our name

    if (gCloakLoad.cloak_vert_num == 0)
    {
        return;
    }

    for (ii = 0; ii < gCloakLoad.cloak_vert_num; ii++)
    {
        gCloakLoad.cloak_verts[ii].clone = -1;
        gCloakLoad.cloak_verts[ii].sibling = -1;
        gCloakLoad.cloak_verts[ii].parent = -1;
    }

    // Vertices in the same place are clones of the first one
    for (ii = 0; ii < gCloakLoad.cloak_vert_num - 1; ii++)
    {
        for (jj = 0; jj < gCloakLoad.cloak_vert_num; jj++)
        {
            if (ii == jj || gCloakLoad.cloak_verts[ii].clone != -1 || gCloakLoad.cloak_verts[jj].clone != -1)
            {
                continue;
            }

            if (fabsf(gCloakLoad.cloak_verts[ii].pos[0] - gCloakLoad.cloak_verts[jj].pos[0]) < 10.0f
                    && fabsf(gCloakLoad.cloak_verts[ii].pos[1] - gCloakLoad.cloak_verts[jj].pos[1]) < 10.0f
                    && fabsf(gCloakLoad.cloak_verts[ii].pos[2] - gCloakLoad.cloak_verts[jj].pos[2]) < 10.0f
                    && gCloakLoad.cloak_verts[ii].nz > 0.0f)
            {
                gCloakLoad.cloak_verts[jj].clone = ii;
            }
        }
    }

    // The parent is the nearest one above it. A distance to the side counts more than one down
    for (ii = 0; ii < gCloakLoad.cloak_vert_num; ii++)
    {
        nearest_y = 100000000.0f;

        for (jj = 0; jj < gCloakLoad.cloak_vert_num; jj++)
        {
            if (ii == jj || gCloakLoad.cloak_verts[ii].clone != -1 || gCloakLoad.cloak_verts[jj].clone != -1
                    || gCloakLoad.cloak_verts[ii].pos[1] - gCloakLoad.cloak_verts[jj].pos[1] < 50.0f
                    || fabsf(gCloakLoad.cloak_verts[ii].pos[0] - gCloakLoad.cloak_verts[jj].pos[0]) > 150.0f
                    || fabsf(gCloakLoad.cloak_verts[ii].pos[2] - gCloakLoad.cloak_verts[jj].pos[2]) > 50.0f)
            {
                continue;
            }

            dist = (gCloakLoad.cloak_verts[ii].pos[0] - gCloakLoad.cloak_verts[jj].pos[0]) * 4.0f
                    * (gCloakLoad.cloak_verts[ii].pos[0] - gCloakLoad.cloak_verts[jj].pos[0])
                    + (gCloakLoad.cloak_verts[ii].pos[1] - gCloakLoad.cloak_verts[jj].pos[1])
                    * (gCloakLoad.cloak_verts[ii].pos[1] - gCloakLoad.cloak_verts[jj].pos[1])
                    + (gCloakLoad.cloak_verts[ii].pos[2] - gCloakLoad.cloak_verts[jj].pos[2])
                    * (gCloakLoad.cloak_verts[ii].pos[2] - gCloakLoad.cloak_verts[jj].pos[2]);

            if (dist < nearest_y)
            {
                nearest_y = dist;
                gCloakLoad.cloak_verts[ii].parent = jj;
            }
        }

        if (gCloakLoad.cloak_verts[ii].parent != -1)
        {
            jj = gCloakLoad.cloak_verts[ii].parent;

            gCloakLoad.cloak_verts[ii].parent_dist =
                    sqrtf((gCloakLoad.cloak_verts[ii].pos[0] - gCloakLoad.cloak_verts[jj].pos[0])
                            * (gCloakLoad.cloak_verts[ii].pos[0] - gCloakLoad.cloak_verts[jj].pos[0])
                            + (gCloakLoad.cloak_verts[ii].pos[1] - gCloakLoad.cloak_verts[jj].pos[1])
                            * (gCloakLoad.cloak_verts[ii].pos[1] - gCloakLoad.cloak_verts[jj].pos[1])
                            + (gCloakLoad.cloak_verts[ii].pos[2] - gCloakLoad.cloak_verts[jj].pos[2])
                            * (gCloakLoad.cloak_verts[ii].pos[2] - gCloakLoad.cloak_verts[jj].pos[2]));
        }
    }

    // The sibling is the nearest one at the same height and on the same side of the cloth that is closer to the middle
    for (ii = 0; ii < gCloakLoad.cloak_vert_num; ii++)
    {
        nearest_x = 10000.0f;

        if (gCloakLoad.cloak_verts[ii].clone != -1)
        {
            continue;
        }
        for (jj = 0; jj < gCloakLoad.cloak_vert_num; jj++)
        {
            if (ii == jj || gCloakLoad.cloak_verts[jj].clone != -1)
            {
                continue;
            }

            if (fabsf(gCloakLoad.cloak_verts[ii].pos[1] - gCloakLoad.cloak_verts[jj].pos[1]) < 40.0f
                    && fabsf(gCloakLoad.cloak_verts[ii].pos[2] - gCloakLoad.cloak_verts[jj].pos[2]) < 70.0f
                    && fabsf(gCloakLoad.cloak_verts[ii].pos[0] - gCloakLoad.cloak_verts[jj].pos[0]) < nearest_x
                    && fabsf(gCloakLoad.cloak_verts[ii].pos[0]) > fabsf(gCloakLoad.cloak_verts[jj].pos[0])
                    && ((gCloakLoad.cloak_verts[ii].nz < 0.0f && gCloakLoad.cloak_verts[jj].nz < 0.0f)
                        || (gCloakLoad.cloak_verts[ii].nz > 0.0f && gCloakLoad.cloak_verts[jj].nz > 0.0f)))
            {
                // BUG: for a negative x this is negative, and then no nearer one is found any more
                nearest_x = gCloakLoad.cloak_verts[ii].pos[0] - gCloakLoad.cloak_verts[jj].pos[0];
                gCloakLoad.cloak_verts[ii].sibling = jj;
                gCloakLoad.cloak_verts[ii].sibling_dist = fabsf(nearest_x);
            }
        }
    }

    for (ii = 0; ii < gCloakLoad.cloak_vert_num; ii++)
    {
        gCloakLoad.cloak_verts[ii].priority = 0;
        gCloakLoad.cloak_verts[ii].processed = 0;
        gCloakLoad.cloak_verts[ii].number = ii;
    }

    // Every vertex has to come behind those that it depends on. Two that depend on each other would go on for ever
    num_passes = 0;
    do
    {
        num_passes++;
        flag = 0;

        for (ii = 0; ii < gCloakLoad.cloak_vert_num; ii++)
        {
            if (gCloakLoad.cloak_verts[ii].parent != -1)
            {
                dad = gCloakLoad.cloak_verts[ii].parent;
                if (gCloakLoad.cloak_verts[dad].priority <= gCloakLoad.cloak_verts[ii].priority)
                {
                    flag = 1;
                    gCloakLoad.cloak_verts[dad].priority = gCloakLoad.cloak_verts[ii].priority + 1;
                }
            }
            if (gCloakLoad.cloak_verts[ii].sibling != -1)
            {
                dad = gCloakLoad.cloak_verts[ii].sibling;
                if (gCloakLoad.cloak_verts[dad].priority <= gCloakLoad.cloak_verts[ii].priority)
                {
                    flag = 1;
                    gCloakLoad.cloak_verts[dad].priority = gCloakLoad.cloak_verts[ii].priority + 1;
                }
            }
            if (gCloakLoad.cloak_verts[ii].clone != -1)
            {
                dad = gCloakLoad.cloak_verts[ii].clone;
                if (gCloakLoad.cloak_verts[dad].priority <= gCloakLoad.cloak_verts[ii].priority)
                {
                    flag = 1;
                    gCloakLoad.cloak_verts[dad].priority = gCloakLoad.cloak_verts[ii].priority + 1;
                }
            }
        }
    }
    while (flag && num_passes < 1000);

    qsort(gCloakLoad.cloak_verts, gCloakLoad.cloak_vert_num, sizeof(cloak_vert_type), cloak_verts_priority_cmp);

    // The vertices have new numbers now
    for (ii = 0; ii < gCloakLoad.cloak_vert_num; ii++)
    {
        for (jj = 0; jj < gCloakLoad.cloak_vert_num; jj++)
        {
            if (gCloakLoad.cloak_verts[ii].sibling == gCloakLoad.cloak_verts[jj].number)
            {
                gCloakLoad.cloak_verts[ii].sibling = jj;
                break;
            }
        }
        for (jj = 0; jj < gCloakLoad.cloak_vert_num; jj++)
        {
            if (gCloakLoad.cloak_verts[ii].parent == gCloakLoad.cloak_verts[jj].number)
            {
                gCloakLoad.cloak_verts[ii].parent = jj;
                break;
            }
        }
        for (jj = 0; jj < gCloakLoad.cloak_vert_num; jj++)
        {
            if (gCloakLoad.cloak_verts[ii].clone == gCloakLoad.cloak_verts[jj].number)
            {
                gCloakLoad.cloak_verts[ii].clone = jj;
                break;
            }
        }
    }
}

/*
================
Update_Cloak

Moves the vertices of a character's cloak by one frame, with wind and gravity, and writes them into the model. Does nothing for a character without
a cloak
================
*/
void Update_Cloak(tgt_Object_Type *object_p)
{
    MODEL_TYPE *model_p;
    CLOTH_HAIR *Cloth_param_p;
    float yr;
    float wind_x;
    float wind_z;
    float lowest_y;    // our name
    int ii;
    int dad;
    int sib;
    VU_VECTOR point;    // our name
    VU_VECTOR vel;    // our name
    VU_VECTOR res;
    VU_VECTOR old_pos;
    VU_VECTOR parent_pos;    // our name
    VU_VECTOR nature;
    pxMatrix44 inv_matrix;
    pxVec4f temp;    // our name
    pxVec4f dest;    // our name
    int cloak_vert_num;
    cloak_vert_type *cloak_verts;
    cloak_vert_type *cloak_verts_p;

    if (object_p->object_number >= 3)
    {
        return;
    }

    model_p = Get_Instance_Model(object_p);

    cloak_verts = model_p->cloak_verts;
    cloak_vert_num = model_p->cloak_vert_num;

    if (cloak_vert_num == 0)
    {
        return;
    }

    Cloth_param_p = gCloth_Params[object_p->object_number - 1][0];
    if (!Cloth_param_p)
    {
        return;
    }

    // The cloak ends a little above the floor, or above the character's place when the floor is far from there
    if (model_p->hier_p->world_translation[1] < object_p->floor_height - 2000.0f
            || model_p->hier_p->world_translation[1] > object_p->floor_height + 100.0f)
    {
        lowest_y = model_p->hier_p->world_translation[1] - 20.0f;
    }
    else
    {
        lowest_y = object_p->floor_height - 20.0f;
    }

    Update_Sub_Position_Forced(object_p, cloak_verts->bone);
    Get_Bones_Pos_For_Deflection(object_p->object_number - 1, 0, object_p);

    if (object_p->flipped_f)
    {
        yr = object_p->yr * (2.0f * 3.1415927f) / 4096.0f - 3.1415927f / 2.0f + Cloth_param_p->fWindAngle;
    }
    else
    {
        yr = object_p->yr * (2.0f * 3.1415927f) / 4096.0f - 3.1415927f / 2.0f - Cloth_param_p->fWindAngle;
    }

    wind_x = cosf(yr);
    wind_z = -sinf(yr);

    wind_x *= gCloth_rand_wind * Cloth_param_p->fWind / 100.0f;
    wind_z *= gCloth_rand_wind * Cloth_param_p->fWind / 100.0f;

    nature = VU_SetVector(wind_x, Cloth_param_p->fGravity, wind_z, 0.0f);

    pxMath_InverseMatrix(inv_matrix, model_p->hier_p[cloak_verts->bone].world_rotation);

    cloak_verts_p = cloak_verts;
    for (ii = 0; ii < cloak_vert_num; ii++, cloak_verts_p++)
    {
        if (cloak_verts_p->clone != -1)
        {
            float t1;
            float t2;
            float t3;

            sib = cloak_verts_p->clone;

            t1 = cloak_verts[sib].dest_p->x;
            t2 = cloak_verts[sib].dest_p->y;
            t3 = cloak_verts[sib].dest_p->z;
            cloak_verts_p->dest_p->x = t1;
            cloak_verts_p->dest_p->y = t2;
            cloak_verts_p->dest_p->z = t3;

            continue;
        }

        old_pos = VU_LoadVector(cloak_verts_p->curr_pos);

        // One without a parent hangs on the body
        if (cloak_verts_p->parent == -1)
        {
            point = VU_LoadVector(cloak_verts_p->pos);
            point = VU_ApplyMatrix(model_p->hier_p[cloak_verts_p->bone].world_rotation, point);
            *(VU_VECTOR *) cloak_verts_p->curr_pos = point;
            continue;
        }

        point = VU_LoadVector(cloak_verts_p->curr_pos);
        dad = cloak_verts_p->parent;
        parent_pos = VU_LoadVector(cloak_verts[dad].curr_pos);

        vel = VU_LoadVector(cloak_verts_p->vel);
        res = VU_ScaleVector(vel, Cloth_param_p->fMomentum);
        point = VU_AddVector(point, res);
        point = VU_AddVector(point, nature);
        point = VU_Limit_Distance_From(point, parent_pos, cloak_verts_p->parent_dist);

        vel = VU_LoadVector(cloak_verts_p->vel);        // read once more, and not used
        vel = VU_SubVector(point, old_pos);
        if (VU_LengthSquaredVector(vel) > Cloth_param_p->fFriction * Cloth_param_p->fFriction)
        {
            vel = VU_ScaleVector(VU_Normalize(vel), Cloth_param_p->fFriction);
        }
        *(VU_VECTOR *) cloak_verts_p->vel = vel;
        cloak_verts_p->vel[3] = 0.0f;

        point = VU_check_against_limbs(point);

        if (cloak_verts_p->sibling != -1)
        {
            dad = cloak_verts_p->sibling;
            parent_pos = VU_LoadVector(cloak_verts[dad].curr_pos);
            point = VU_Limit_Distance_From(point, parent_pos, cloak_verts_p->sibling_dist);
        }

        *(VU_VECTOR *) temp = point;
        if (temp[1] > lowest_y)
        {
            temp[1] = lowest_y;
            point = VU_SetVector(temp[0], temp[1], temp[2], temp[3]);
        }

        point = VU_SetW1(point);
        *(VU_VECTOR *) cloak_verts_p->curr_pos = point;
        res = VU_ApplyMatrix(inv_matrix, point);
        *(VU_VECTOR *) dest = res;

        cloak_verts_p->dest_p->x = (short) dest[0];
        cloak_verts_p->dest_p->y = (short) dest[1];
        cloak_verts_p->dest_p->z = (short) dest[2];
    }

    gCloth_time = ReadPC0() * 1000.0f / 300000000.0f;       // milliseconds, at 300 MHz
}

/*
================
tgtResetHairAndCloth

Moves the cloaks at once after the characters were put somewhere else
================
*/
void tgtResetHairAndCloth()
{
    int ii;

    // BUG: the characters are the objects 1 and 2. This does the arena and the first character
    for (ii = 0; ii < 2; ii++)
    {
        Update_Cloak((tgt_Object_Type *) &G_Objects[ii]);
    }
}
