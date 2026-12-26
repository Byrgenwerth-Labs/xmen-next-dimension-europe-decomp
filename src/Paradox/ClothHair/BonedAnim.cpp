// BonedAnim.cpp -- moves hair and cloaks with wind and gravity, and keeps them out of the body

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../PxDebug.h"

// Angles are in radians here, and in 4096ths of a circle in the objects
float cloak_vert_widest;
float cloak_vert_highest_y;
float cloak_vert_lowest_y;
float hair_vert_highest_y;
float hair_vert_lowest_y;
_CloakLoad gCloakLoad;
float gCloth_rand_wind;
pxVec4f hair_pos[2][10];
pxVec4f hair_vel[2][10];
tDeflector *gDeflectors_p[2][2];
CLOTH_HAIR *gCloth_Params[2][2];
int gDeflectors_Num[2][2];
int gNum_collision_checks;
pxVec4f cloak_bones[30];

/*
================
pjjVec4f::pjjVec4f
================
*/
inline pjjVec4f::pjjVec4f(pxVec4f *vec)
{
    memcpy(this, *vec, sizeof(*this));
}

/*
================
pjjVec4f::operator[]
================
*/
float &pjjVec4f::operator[](int i)
{
    return inst[i];
}

/*
================
pjjVec4f::happy

A test, as lst and mytest_func
================
*/
void pjjVec4f::happy()
{
}

/*
================
lst
================
*/
void lst()
{
    pjjVec4f::happy();
}

pxVec4f vectest = { 3.0f, 4.0f, 5.0f, 6.0f };

/*
================
mytest_func
================
*/
void mytest_func(pjjVec4f parm)
{
    printf("%f,%f,%f\n", parm.inst[0], parm.inst[1], parm.inst[2]);
}

float gTest_ang_limit = 0.7853982f;     // pi / 4: how far a strand of hair may bend at one part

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
    // Left over from a test: it only prints three numbers
    mytest_func(pjjVec4f(&vectest));

    PX_ASSERT(character==0 || character==1, 247);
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

Notes in cloak_bones where the parts of the body are now that push the cloak or the hair away, for new_check_against_limbs_simple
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

        cloak_bones[ii][0] = tsobject.x;
        cloak_bones[ii][1] = tsobject.y;
        cloak_bones[ii][2] = tsobject.z;

        // The fourth number is the size of the part
        cloak_bones[ii][3] = def_p[ii].dist;
    }
}

/*
================
new_check_against_limbs_simple

Pushes a point out of the parts of the body that Get_Bones_Pos_For_Deflection has noted. With more than one it moves by the mean.
model_p isn't used
================
*/
void new_check_against_limbs_simple(MODEL_TYPE *model_p, pxVec4f *point_p)
{
    int ii;
    pxVec4f sum_vec;
    float repel_count = 0.0f;

    // vf5 the point, vf8 the sum, vf9 the count
    __asm__ __volatile__(
        "lqc2       $vf5, 0(%0)\n"
        "vsub.xyzw  $vf8, $vf8, $vf8\n"
        "vsub.xyzw  $vf9, $vf9, $vf9\n"
        : : "r" (point_p));

    for (ii = 0; ii < gNum_collision_checks; ii++)
    {
        // vf6 the size of the part, vf30 the way from it to the point. Is it shorter than the size, the point moves out to it
        __asm__ __volatile__(
            "lqc2       $vf4, 0(%0)\n"
            "vaddw.x    $vf6, $vf0, $vf4w\n"
            "vmul.xyzw  $vf7, $vf6, $vf6\n"
            "vsub.xyz   $vf30, $vf5, $vf4\n"
            "vmul.xyz   $vf31, $vf30, $vf30\n"
            "vaddy.x    $vf31, $vf31, $vf31y\n"
            "vaddz.x    $vf31, $vf31, $vf31z\n"
            "qmfc2      $3, $vf31\n"
            "mtc1       $3, $f3\n"
            "qmfc2      $4, $vf7\n"
            "mtc1       $4, $f4\n"
            "c.olt.s    $f3, $f4\n"
            "bc1fl      1f\n"
            "nop\n"
            "vrsqrt     Q, $vf6x, $vf31x\n"
            "vwaitq\n"
            "vmulq.xyzw $vf29, $vf30, Q\n"
            "vsub.xyz   $vf29, $vf29, $vf30\n"
            "vadd.xyz   $vf8, $vf8, $vf29\n"
            "vaddw.x    $vf9, $vf9, $vf0w\n"
            "sqc2       $vf8, 0(%1)\n"
            "qmfc2      $3, $vf9\n"
            "sw         $3, 0(%2)\n"
            "1:\n"
            : : "r" (cloak_bones[ii]), "r" (sum_vec), "r" (&repel_count) : "$3", "$4", "$6", "$f3", "$f4");
    }

    if (repel_count)
    {
        if (repel_count == 1.0f)
        {
            pxMath_AddVector(*point_p, *point_p, sum_vec);
        }
        else
        {
            pxMath_ScaleVector(sum_vec, sum_vec, 1.0f / repel_count);
            pxMath_AddVector(*point_p, *point_p, sum_vec);
        }

        (*point_p)[3] = 1.0f;
    }
}

/*
================
check_against_limbs

Pushes a point away from the first five bones of a model, to a distance of at least min_dist. parent_point isn't used. Nothing calls it;
new_check_against_limbs_simple has taken its place
================
*/
void check_against_limbs(MODEL_TYPE *model_p, float *point, float *parent_point, float min_dist)
{
    int ii;
    int flag;
    MODEL_HIERARCHY_TYPE *hier_p;
    pxVec4f intersection;
    pxVec4f vec;
    pxVec4f sum_vec;
    tDeflector *def_p;      // never read
    float dist;
    int repel_count = 0;
    int ch;
    int type;

    // Zero
    pxMath_SubVector(sum_vec, sum_vec, sum_vec);

    ch = 0;
    type = 0;
    def_p = gDeflectors_p[ch][type];

    hier_p = model_p->hier_p;

    for (ii = 0; ii < 5; ii++, hier_p++)
    {
        if (!hier_p->parent_p)
        {
            continue;
        }

        dist = tgtPoint2LineLimitedSquared(point, hier_p->world_translation, hier_p->parent_p->world_translation,
                intersection, 3, &flag);

        if (min_dist * min_dist > dist)
        {
            dist = min_dist - sqrtf(dist);

            pxMath_SubVector(vec, point, intersection);
            pxMath_Normalize(vec, vec);
            pxMath_ScaleVector(vec, vec, dist);
            pxMath_AddVector(sum_vec, sum_vec, vec);
            repel_count++;
        }
    }

    if (repel_count)
    {
        pxMath_ScaleVector(sum_vec, sum_vec, 1.0f / repel_count);
        pxMath_AddVector(point, point, sum_vec);
    }
}

/*
================
Update_Boned_Hair

Moves a character's hair by one frame: the ends of its parts fly on, with wind and gravity, and the parts before them are turned to point there.
Does nothing for a character without hair of this kind
================
*/
void Update_Boned_Hair(tgt_Object_Type *object_p)
{
    MODEL_TYPE *model_p;
    int *general_parts_p = gModelLoad.current.elements[5].parts;
    int ii;
    int model_part;
    int parent;
    int grandparent;
    float yr;
    float wind_x;
    float wind_z;
    pxVec4f nature;
    pxVec4f *pos_p;
    pxVec4f old_pos;
    pxVec4f res;
    pxVec4f *parent_pos_p;
    pxVec4f *vel_p;
    pxVec4f diff;
    pxVec4f trans;
    pxVec4f rot;
    pxMatrix44 inv_matrix;
    float length;
    float ang;
    float ang2;
    CLOTH_HAIR *Cloth_param_p;

    if (object_p->object_number >= 3)
    {
        return;
    }
    Cloth_param_p = gCloth_Params[object_p->object_number - 1][1];
    if (!Cloth_param_p)
    {
        return;
    }
    model_p = Get_Instance_Model(object_p);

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

    nature[0] = wind_x;
    nature[1] = Cloth_param_p->fGravity;
    nature[2] = wind_z;
    nature[3] = 0.0f;

    for (ii = 0; ii < 9; ii++)
    {
        model_part = pxAnim_SlowReverseLookup(object_p, general_parts_p[ii]);
        if (model_part == -1)
        {
            continue;
        }

        tgtLock_Sub_Object(object_p, model_part);

        // The first two parts of the hair move with the head
        if (ii < 2)
        {
            Update_Sub_Position_Forced(object_p, model_part);
            pxMath_GetTranslation(hair_pos[object_p->object_number - 1][ii],
                    model_p->hier_p[model_part].world_rotation);
            continue;
        }

        parent = pxAnim_SlowReverseLookup(object_p, general_parts_p[ii - 1]);
        grandparent = pxAnim_SlowReverseLookup(object_p, general_parts_p[ii - 2]);

        Update_Sub_Position_Forced(object_p, model_part);

        pos_p = &hair_pos[object_p->object_number - 1][ii];
        vel_p = &hair_vel[object_p->object_number - 1][ii];

        pxMath_GetTranslation(res, model_p->hier_p[parent].world_rotation);
        pxMath_InterpolateVector(hair_pos[object_p->object_number - 1][ii - 1],
                hair_pos[object_p->object_number - 1][ii - 1], res, Cloth_param_p->fPlasticity);

        parent_pos_p = &hair_pos[object_p->object_number - 1][ii - 1];

        // Move the end of this part, but keep it at its distance from the one before, and out of the body
        pxMath_CopyVector(old_pos, *pos_p);
        pxMath_ScaleVector(res, *vel_p, Cloth_param_p->fMomentum);
        pxMath_AddVector(*pos_p, *pos_p, res);

        pxMath_AddVector(*pos_p, *pos_p, nature);

        length = sqrtf(pxMath_LengthSquaredVector(model_p->hier_p[model_part].bone));
        pxMath_Limit_Distance_From(*pos_p, *parent_pos_p, length * 1.2f);

        (*pos_p)[3] = 1.0f;

        pxMath_SubVector(*vel_p, *pos_p, old_pos);
        if (pxMath_LengthSquaredVector(*vel_p) > Cloth_param_p->fFriction * Cloth_param_p->fFriction)
        {
            pxMath_Normalize(*vel_p, *vel_p);
            pxMath_ScaleVector(*vel_p, *vel_p, Cloth_param_p->fFriction);
        }

        pxMath_Limit_Closeness_To(*pos_p, model_p->hier_p[parent].world_translation, length * 0.6f);

        new_check_against_limbs_simple(model_p, pos_p);

        // Turn the part before it so that it points there
        pxMath_InverseMatrix(inv_matrix, model_p->hier_p[grandparent].world_rotation);
        pxMath_ApplyMatrix(diff, inv_matrix, *pos_p);

        ang = -atan2f(diff[1], diff[2]);
        ang2 = atan2f(diff[0], diff[2]);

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

        pxMath_GetTranslation(trans, model_p->hier_p[parent].local_rotation);
        pxMath_RotMatrix(model_p->hier_p[parent].local_rotation, g_matUnit, rot);
        pxMath_SetTranslation(model_p->hier_p[parent].local_rotation, trans);
    }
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

    // Every vertex has to come behind those that it depends on
    do
    {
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
    while (flag);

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

    for (ii = 0; ii < gCloakLoad.cloak_vert_num; ii++)
    {
        if (gCloakLoad.cloak_verts[ii].sibling != -1)
        {
            PX_ASSERT(gCloakLoad.cloak_verts[ii].sibling<ii, 1214);
        }
        if (gCloakLoad.cloak_verts[ii].parent != -1)
        {
            PX_ASSERT(gCloakLoad.cloak_verts[ii].parent<ii, 1219);
        }
        if (gCloakLoad.cloak_verts[ii].clone != -1)
        {
            int dupeof;

            PX_ASSERT(gCloakLoad.cloak_verts[ii].clone<ii, 1225);
            dupeof = gCloakLoad.cloak_verts[ii].clone;
            if (gCloakLoad.cloak_verts[dupeof].parent != -1)
            {
                PX_ASSERT(gCloakLoad.cloak_verts[dupeof].parent<ii, 1230);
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
    int ii;
    int dad;
    int sib;
    pxVec4f res;
    pxVec4f old_pos;
    pxMatrix44 inv_matrix;
    pxVec4f nature;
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

    nature[0] = wind_x;
    nature[1] = Cloth_param_p->fGravity;
    nature[2] = wind_z;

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

        // One without a parent hangs on the body
        pxMath_CopyVector(old_pos, cloak_verts_p->curr_pos);

        if (cloak_verts_p->parent == -1)
        {
            pxMath_ApplyMatrix(cloak_verts_p->curr_pos, model_p->hier_p[cloak_verts_p->bone].world_rotation,
                    cloak_verts_p->pos);
            continue;
        }
        else
        {
            pxMath_ScaleVector(res, cloak_verts_p->vel, Cloth_param_p->fMomentum);
            pxMath_AddVector(cloak_verts_p->curr_pos, cloak_verts_p->curr_pos, res);

            pxMath_AddVector(cloak_verts_p->curr_pos, cloak_verts_p->curr_pos, nature);

            dad = cloak_verts_p->parent;
            pxMath_Limit_Distance_From(cloak_verts_p->curr_pos, cloak_verts[dad].curr_pos, cloak_verts_p->parent_dist);

            pxMath_SubVector(cloak_verts_p->vel, cloak_verts_p->curr_pos, old_pos);
            if (pxMath_LengthSquaredVector(cloak_verts_p->vel) > Cloth_param_p->fFriction * Cloth_param_p->fFriction)
            {
                pxMath_Normalize(cloak_verts_p->vel, cloak_verts_p->vel);
                pxMath_ScaleVector(cloak_verts_p->vel, cloak_verts_p->vel, Cloth_param_p->fFriction);
            }

            new_check_against_limbs_simple(model_p, &cloak_verts_p->curr_pos);

            if (cloak_verts_p->sibling != -1)
            {
                dad = cloak_verts_p->sibling;
                pxMath_Limit_Distance_From(cloak_verts_p->curr_pos, cloak_verts[dad].curr_pos,
                        cloak_verts_p->sibling_dist);
            }
        }

        cloak_verts_p->curr_pos[3] = 1.0f;
        pxMath_ApplyMatrix(res, inv_matrix, cloak_verts_p->curr_pos);

        // Keep the two sides of the cloth apart
        if (cloak_verts_p->nz < 0.0f)
        {
            res[2] += 5.0f;
        }

        cloak_verts_p->dest_p->x = res[0];
        cloak_verts_p->dest_p->y = res[1];
        cloak_verts_p->dest_p->z = res[2];
    }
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
