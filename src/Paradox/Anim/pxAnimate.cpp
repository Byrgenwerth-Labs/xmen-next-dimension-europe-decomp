// pxAnimate.cpp -- plays the animations of the models: the pose of a frame, the change from one pose to another, and the table of the animations

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../PxDebug.h"
#include "../PS2/Renderer/Character/Edge.h"
#include "../../PS2/Renderer/Character/ps2model.h"

// Angles are in 4096ths of a circle. The tweens keep them, and places, with 16 more bits behind the point: 0x10000000 is a circle there
MODEL_STRUCT model_info[40];
INITIALIZED_INFO_STRUCT Initialized_Info;
int Global_Half_Frame;

// A copy of a model, to work out a pose without changing the model itself
static MODEL_STRUCT tween_to_model;
static MODEL_TWEEN_STRUCT tween_to_pmds[150];

static char *(*animation_name_table_p)[MAX_GAME_ANIMATIONS];
static anim_struct animation_info[MAX_GAME_ANIMATIONS];
static char *animation_name_table[MAX_GAME_ANIMATIONS];

// Only the parts that an animation turns get a new pose: angles of 0 mean that it leaves the part alone
static int skip_unmoved_parts_f = 0;    // our name

/*
================
RotMatrixTgt

Makes a rotation of three angles in radians
================
*/
void RotMatrixTgt(pxMatrix44 *matrix_p, float *vec)
{
    pxMath_RotMatrix(*matrix_p, g_matUnit, vec);
}

/*
================
RotOnly_MatrixTgt

Gives a matrix a new rotation, of three angles in 4096ths of a circle. The place in it stays
================
*/
void RotOnly_MatrixTgt(pxMatrix44 &matrix_p, int x, int y, int z)
{
    pxVec4f work;       // not used
    pxVec4f obj_rot;
    pxVec4f trans;

    if (skip_unmoved_parts_f && x == 0 && y == 0 && z == 0)
    {
        return;
    }

    // To radians
    obj_rot[0] = x * 6.2831855f / 4096.0f;
    obj_rot[1] = y * 6.2831855f / 4096.0f;
    obj_rot[2] = z * 6.2831855f / 4096.0f;
    obj_rot[3] = 0.0f;

    pxMath_GetTranslation(trans, matrix_p);
    RotMatrixTgt(&matrix_p, obj_rot);
    pxMath_SetTranslation(matrix_p, trans);
}

/*
================
Get_Instance_Model

Returns the model that belongs to an object
================
*/
MODEL_STRUCT *Get_Instance_Model(tgt_Object_Type *object_p)
{
    return (MODEL_STRUCT *) gRenderObjects[object_p->object_number].instance_data;
}

/*
================
simplify_xryrzr_twice

Changes the angles of two rotations so that the way from one to the other is as short as possible. The rotations stay the same
================
*/
static inline void simplify_xryrzr_twice(int *xr, int *yr, int *zr, int *px, int *py, int *pz)
{
    int tx;
    int ty;
    int tz;
    int tpx;
    int tpy;
    int tpz;

    // No more than half a circle apart
    if (*px - *xr >= 2048)
    {
        *xr += 4096;
    }
    if (*py - *yr >= 2048)
    {
        *yr += 4096;
    }
    if (*pz - *zr >= 2048)
    {
        *zr += 4096;
    }
    if (*px - *xr <= -2048)
    {
        *xr -= 4096;
    }
    if (*py - *yr <= -2048)
    {
        *yr -= 4096;
    }
    if (*pz - *zr <= -2048)
    {
        *zr -= 4096;
    }

    // The other three angles that give the same rotation
    tx = *xr + 2048;
    ty = 2048 - *yr;
    tz = *zr + 2048;

    tpx = *px + 2048;
    tpy = 2048 - *py;
    tpz = *pz + 2048;

    if (*px - tx >= 2048)
    {
        tx += 4096;
    }
    if (*py - ty >= 2048)
    {
        ty += 4096;
    }
    if (*pz - tz >= 2048)
    {
        tz += 4096;
    }
    if (*px - tx <= -2048)
    {
        tx -= 4096;
    }
    if (*py - ty <= -2048)
    {
        ty -= 4096;
    }
    if (*pz - tz <= -2048)
    {
        tz -= 4096;
    }

    if (ABS(*px - tx) + ABS(*py - ty) + ABS(*pz - tz) < ABS(*px - *xr) + ABS(*py - *yr) + ABS(*pz - *zr))
    {
        *xr = tx;
        *yr = ty;
        *zr = tz;
    }

    if (tpx - *xr >= 2048)
    {
        tpx -= 4096;
    }
    if (tpy - *yr >= 2048)
    {
        tpy -= 4096;
    }
    if (tpz - *zr >= 2048)
    {
        tpz -= 4096;
    }
    if (tpx - *xr <= -2048)
    {
        tpx += 4096;
    }
    if (tpy - *yr <= -2048)
    {
        tpy += 4096;
    }
    if (tpz - *zr <= -2048)
    {
        tpz += 4096;
    }

    if (ABS(tpx - *xr) + ABS(tpy - *yr) + ABS(tpz - *zr) < ABS(*px - *xr) + ABS(*py - *yr) + ABS(*pz - *zr))
    {
        *px = tpx;
        *py = tpy;
        *pz = tpz;
    }
}

/*
================
simplify_xryrzr

Changes the three angles between two rotations to the smallest ones
================
*/
static inline void simplify_xryrzr(int *xr, int *yr, int *zr)
{
    int tx;
    int ty;
    int tz;

    if (*xr >= 2048)
    {
        *xr -= 4096;
    }
    if (*yr >= 2048)
    {
        *yr -= 4096;
    }
    if (*zr >= 2048)
    {
        *zr -= 4096;
    }
    if (*xr <= -2048)
    {
        *xr += 4096;
    }
    if (*yr <= -2048)
    {
        *yr += 4096;
    }
    if (*zr <= -2048)
    {
        *zr += 4096;
    }

    // All three with half a circle more or less, when that is smaller
    if (*xr < 0)
    {
        tx = *xr + 2048;
        ty = *yr + 2048;
        tz = *zr + 2048;
    }
    else
    {
        tx = *xr - 2048;
        ty = *yr - 2048;
        tz = *zr - 2048;
    }

    if (tx >= 2048)
    {
        tx -= 4096;
    }
    if (ty >= 2048)
    {
        ty -= 4096;
    }
    if (tz >= 2048)
    {
        tz -= 4096;
    }
    if (tx <= -2048)
    {
        tx += 4096;
    }
    if (ty <= -2048)
    {
        ty += 4096;
    }
    if (tz <= -2048)
    {
        tz += 4096;
    }

    if (ABS(tx) + ABS(ty) + ABS(tz) < ABS(*xr) + ABS(*yr) + ABS(*zr))
    {
        *xr = tx;
        *yr = ty;
        *zr = tz;
    }
}

/*
================
func_00181968

Packs a place into a word, the other way round than UNPACK_PLACE: 11 bits, 10 and 11
================
*/
long func_00181968(int x, int y, int z)    // x, y, z: our names
{
    long word;    // our name

    x = (x >> 1) + 1024;
    y = -(y >> 1);
    z = (z >> 1) + 1024;

    word = x << 21;
    word |= y << 11;
    word |= z;

    return word;
}

/*
================
get_num_parts_in_animations

Returns how many parts of the body an animation moves. The number stands in front of its data; 0 there means 30. type isn't used
================
*/
int get_num_parts_in_animations(int type, short *animation_p)
{
    int nparts = animation_p[-1];

    if (nparts == 0)
    {
        nparts = 30;
    }
    return nparts;
}

/*
================
tgtGet_Limb_Offset

Writes to tobj where a limb is, seen from the one it hangs on. Nothing calls it
================
*/
void tgtGet_Limb_Offset(tgt_Object_Type *object_p, int limb, tgt_Object_Type *tobj)
{
    MODEL_STRUCT *model_info_p = Get_Instance_Model(object_p);

    tobj->x = model_info_p->hier_p[limb].local_translation[0];
    tobj->y = model_info_p->hier_p[limb].local_translation[1];
    tobj->z = model_info_p->hier_p[limb].local_translation[2];
}

/*
================
tgtGet_Pelvis_Height

Returns how high the first part of a model, the pelvis, is above the floor
================
*/
float tgtGet_Pelvis_Height(tgt_Object_Type *object_p)
{
    MODEL_STRUCT *model_info_p = Get_Instance_Model(object_p);

    PX_ASSERT(model_info_p->hier_p != NULL, 553);
    return model_info_p->hier_p->bone[1];
}

/*
================
tgtGet_Frame_Offsets

Returns how far an animation has moved the model at a frame, without changing the model
================
*/
void tgtGet_Frame_Offsets(tgt_Object_Type *object_p, int animation, int frame, int *xoffset, int *yoffset, int *zoffset)
{
    MODEL_STRUCT *model_p = Get_Instance_Model(object_p);
    MODEL_HIERARCHY_TYPE temp_seg;

    // With one part only, because the others don't move the model
    memcpy(&tween_to_model, model_p, sizeof(tween_to_model));
    tween_to_model.pmd_sub_top = tween_to_pmds;
    tween_to_model.hier_p = &temp_seg;
    tween_to_model.locked = 0;
    memset(tween_to_pmds, 0, sizeof(tween_to_pmds));
    tween_to_model.nhier = 1;

    SetAnimationMatrix(frame, abs_to_rel_anim[animation], &tween_to_model);

    *xoffset = (int) tween_to_model.hier_p->local_translation[0];
    *yoffset = (int) tween_to_model.hier_p->local_translation[1];
    *zoffset = (int) tween_to_model.hier_p->local_translation[2];
}

/*
================
Transfer_Movement_From_Anim_To_Object

Moves the object by as much as the animation has moved the model since the last call, and puts the model back to the middle
================
*/
void Transfer_Movement_From_Anim_To_Object(tgt_Object_Type *object_p)
{
    float x;
    float z;
    MODEL_HIERARCHY_TYPE *seg_p;
    int obj_index;      // never read
    MODEL_STRUCT *model_info_p;

    if (object_p->animation_info.newanim_f == 0)
    {
        return;
    }

    obj_index = object_p->model_number;
    model_info_p = Get_Instance_Model(object_p);

    seg_p = model_info_p->hier_p;

    x = (seg_p->local_translation[0] * rcos(object_p->yr) + seg_p->local_translation[2] * rsin(object_p->yr)) / 4096.0f;
    z = (seg_p->local_translation[2] * rcos(object_p->yr) - seg_p->local_translation[0] * rsin(object_p->yr)) / 4096.0f;

    seg_p->local_translation[2] = 0.0f;
    seg_p->local_translation[0] = 0.0f;

    object_p->x += x - model_info_p->x;
    object_p->z += z - model_info_p->z;

    model_info_p->ox = object_p->x;
    model_info_p->oz = object_p->z;

    model_info_p->x = x;
    model_info_p->z = z;

    model_info_p->base_hierarchy.world_translation[0] = object_p->x;
    // BUG: this should be world_translation[2]
    model_info_p->base_hierarchy.world_translation[0] = object_p->z;
}

/*
================
func_00181CE0

Gives an object the pose of a frame of an animation, but only the parts that the animation turns; the others and the place stay as they are. Does
nothing for a hidden object or one without a model
================
*/
void func_00181CE0(tgt_Object_Type *object_p, int anim, int frame)    // anim, frame: our names
{
    MODEL_STRUCT *model_info_p;    // our name
    int locked;                    // our name

    if (object_p->hidden_f || object_p->model_number == -1)
    {
        return;
    }
    model_info_p = Get_Instance_Model(object_p);

    locked = model_info_p->locked;
    model_info_p->locked = 1;
    model_info_p->flipped_f = object_p->flipped_f;

    skip_unmoved_parts_f = 1;
    SetAnimationMatrix(frame, abs_to_rel_anim[anim], model_info_p);
    skip_unmoved_parts_f = 0;

    model_info_p->locked = locked;
}

/*
================
tgtAnimate_Object

Works out where an object is and which pose it has in this frame. Does nothing for a hidden one or one without a model
================
*/
void tgtAnimate_Object(tgt_Object_Type *object_p)
{
    int part;
    int body_parts;
    pxVec4f obj_rotation;
    pxVec4f obj_translation;
    MODEL_HIERARCHY_TYPE *base_seg_p;
    MODEL_HIERARCHY_TYPE *seg_p;
    MODEL_STRUCT *model_info_p;

    if (object_p->hidden_f || object_p->model_number == -1)
    {
        return;
    }
    model_info_p = Get_Instance_Model(object_p);

    base_seg_p = &model_info_p->base_hierarchy;

    model_info_p->flipped_f = object_p->flipped_f;

    if (object_p->x != model_info_p->last_x || object_p->y != model_info_p->last_y
            || object_p->z != model_info_p->last_z)
    {
        model_info_p->last_x = object_p->x;
        model_info_p->last_y = object_p->y;
        model_info_p->last_z = object_p->z;

        seg_p = model_info_p->hier_p;
        PX_ASSERT(seg_p != NULL, 695);
        body_parts = model_info_p->nhier;

        for (part = 0; part < body_parts; part++, seg_p++)
        {
            seg_p->transformed_f = 0;
        }
    }

    obj_translation[0] = object_p->x;
    obj_translation[1] = object_p->y;
    obj_translation[2] = object_p->z;
    obj_translation[3] = 0.0f;

    // To radians, from -pi to pi. A second set of angles goes before the usual one
    if (object_p->xr2 != 0.0f || object_p->yr2 != 0.0f || object_p->zr2 != 0.0f)
    {
        obj_rotation[0] = object_p->xr2 * 6.2831855f / 4096.0f;
        obj_rotation[1] = object_p->yr2 * 6.2831855f / 4096.0f;
        obj_rotation[2] = object_p->zr2 * 6.2831855f / 4096.0f;
        obj_rotation[3] = 0.0f;
    }
    else
    {
        obj_rotation[0] = object_p->xr * 6.2831855f / 4096.0f;
        obj_rotation[1] = object_p->yr * 6.2831855f / 4096.0f;
        obj_rotation[2] = object_p->zr * 6.2831855f / 4096.0f;
        obj_rotation[3] = 0.0f;
    }

    while (obj_rotation[0] > 3.1415927f)
    {
        obj_rotation[0] -= 6.2831855f;
    }
    while (obj_rotation[1] > 3.1415927f)
    {
        obj_rotation[1] -= 6.2831855f;
    }
    while (obj_rotation[2] > 3.1415927f)
    {
        obj_rotation[2] -= 6.2831855f;
    }
    while (obj_rotation[0] < -3.1415927f)
    {
        obj_rotation[0] += 6.2831855f;
    }
    while (obj_rotation[1] < -3.1415927f)
    {
        obj_rotation[1] += 6.2831855f;
    }
    while (obj_rotation[2] < -3.1415927f)
    {
        obj_rotation[2] += 6.2831855f;
    }

    model_info_p->foreign_anim_f = object_p->animation_info.foreign_anim_f;

    RotMatrixTgt(&base_seg_p->world_rotation, obj_rotation);

    pxMath_CopyVector(base_seg_p->world_translation, obj_translation);

    if (object_p->xs != 4096.0f)
    {
        base_seg_p->world_rotation[0][0] = base_seg_p->world_rotation[0][0] * object_p->xs / 4096.0f;
        base_seg_p->world_rotation[0][1] = base_seg_p->world_rotation[0][1] * object_p->xs / 4096.0f;
        base_seg_p->world_rotation[0][2] = base_seg_p->world_rotation[0][2] * object_p->xs / 4096.0f;
    }
    if (object_p->ys != 4096.0f)
    {
        base_seg_p->world_rotation[1][0] = base_seg_p->world_rotation[1][0] * object_p->ys / 4096.0f;
        base_seg_p->world_rotation[1][1] = base_seg_p->world_rotation[1][1] * object_p->ys / 4096.0f;
        base_seg_p->world_rotation[1][2] = base_seg_p->world_rotation[1][2] * object_p->ys / 4096.0f;
    }
    if (object_p->zs != 4096.0f)
    {
        base_seg_p->world_rotation[2][0] = base_seg_p->world_rotation[2][0] * object_p->zs / 4096.0f;
        base_seg_p->world_rotation[2][1] = base_seg_p->world_rotation[2][1] * object_p->zs / 4096.0f;
        base_seg_p->world_rotation[2][2] = base_seg_p->world_rotation[2][2] * object_p->zs / 4096.0f;
    }

    if (object_p->animation_info.animate_f == 0)
    {
        return;
    }

    // The pose is there already. animate_f 2 works it out anyway
    if (object_p->animation_info.animate_f != 2
            && !memcmp(&model_info_p->animation_info, &object_p->animation_info, sizeof(model_info_p->animation_info))
            && model_info_p->last_Global_Half_Frame == Global_Half_Frame)
    {
        return;
    }
    object_p->animation_info.animate_f = 1;
    model_info_p->last_Global_Half_Frame = Global_Half_Frame;
    memcpy(&model_info_p->animation_info, &object_p->animation_info, sizeof(model_info_p->animation_info));

    seg_p = model_info_p->hier_p;
    body_parts = model_info_p->nhier;
    for (part = 0; part < body_parts; part++, seg_p++)
    {
        seg_p->transformed_f = 0;
    }

    if (object_p->animation_info.tween_f)
    {
        Animate_Object_Step(object_p, model_info_p);
        return;
    }

    SetAnimationMatrix(object_p->animation_info.frame, abs_to_rel_anim[object_p->animation_info.current_animation],
            model_info_p);

    Transfer_Movement_From_Anim_To_Object(object_p);
}

/*
================
tgtlib_set_to_hip

Sets how far the animation counts as having moved the model already, so that the object doesn't jump when an animation starts in its middle
================
*/
void tgtlib_set_to_hip(tgt_Object_Type *object_p, int x, int z)
{
    MODEL_STRUCT *model_info_p = Get_Instance_Model(object_p);

    model_info_p->x = x;
    model_info_p->z = z;
}

/*
================
Animate_Object_Step

Goes on with the change from one pose to another by one frame, or begins it
================
*/
void Animate_Object_Step(tgt_Object_Type *object_p, MODEL_STRUCT *model_info_p)
{
    int to_frame = object_p->animation_info.tween_to_frame;
    int to_animation = object_p->animation_info.tween_to_animation;
    int step = object_p->animation_info.tween_current;      // never read

    if (object_p->animation_info.animate_f == 1)
    {
        if (object_p->animation_info.tween_start_f)
        {
            object_p->animation_info.tween_start_f = 0;
            AnimateFirstStep(object_p, model_info_p, to_frame, to_animation);
        }

        Set_Tween_Matrix(object_p, model_info_p);
    }
}

/*
================
simplify_scaled_vector2

Brings three angles between two rotations to no more than half a circle
================
*/
void simplify_scaled_vector2(int *vec_p)
{
    if (*vec_p > 0x7FF0000)
    {
        *vec_p -= 0x10000000;
    }
    if (vec_p[1] > 0x7FF0000)
    {
        vec_p[1] -= 0x10000000;
    }
    if (vec_p[2] > 0x7FF0000)
    {
        vec_p[2] -= 0x10000000;
    }
    if (*vec_p < -0x7FF0000)
    {
        *vec_p += 0x10000000;
    }
    if (vec_p[1] < -0x7FF0000)
    {
        vec_p[1] += 0x10000000;
    }
    if (vec_p[2] < -0x7FF0000)
    {
        vec_p[2] += 0x10000000;
    }
}

/*
================
simplify_xryrzr_twice_scaled

As simplify_xryrzr_twice, for the angles of a tween
================
*/
void simplify_xryrzr_twice_scaled(int *xr, int *yr, int *zr, int *px, int *py, int *pz)
{
    int tx;
    int ty;
    int tz;
    int tpx;
    int tpy;
    int tpz;

    if (*px - *xr > 0x7FF0000)
    {
        *xr += 0x10000000;
    }
    if (*py - *yr > 0x7FF0000)
    {
        *yr += 0x10000000;
    }
    if (*pz - *zr > 0x7FF0000)
    {
        *zr += 0x10000000;
    }
    if (*px - *xr < -0x7FF0000)
    {
        *xr -= 0x10000000;
    }
    if (*py - *yr < -0x7FF0000)
    {
        *yr -= 0x10000000;
    }
    if (*pz - *zr < -0x7FF0000)
    {
        *zr -= 0x10000000;
    }

    // The other three angles that give the same rotation
    tx = *xr + 0x8000000;
    ty = 0x8000000 - *yr;
    tz = *zr + 0x8000000;

    tpx = *px + 0x8000000;
    tpy = 0x8000000 - *py;
    tpz = *pz + 0x8000000;

    if (*px - tx > 0x7FF0000)
    {
        tx += 0x10000000;
    }
    if (*py - ty > 0x7FF0000)
    {
        ty += 0x10000000;
    }
    if (*pz - tz > 0x7FF0000)
    {
        tz += 0x10000000;
    }
    if (*px - tx < -0x7FF0000)
    {
        tx -= 0x10000000;
    }
    if (*py - ty < -0x7FF0000)
    {
        ty -= 0x10000000;
    }
    if (*pz - tz < -0x7FF0000)
    {
        tz -= 0x10000000;
    }

    if (abs(*px - tx) + abs(*py - ty) + abs(*pz - tz) < abs(*px - *xr) + abs(*py - *yr) + abs(*pz - *zr))
    {
        *xr = tx;
        *yr = ty;
        *zr = tz;
    }

    if (tpx - *xr > 0x7FF0000)
    {
        tpx -= 0x10000000;
    }
    if (tpy - *yr > 0x7FF0000)
    {
        tpy -= 0x10000000;
    }
    if (tpz - *zr > 0x7FF0000)
    {
        tpz -= 0x10000000;
    }
    if (tpx - *xr < -0x7FF0000)
    {
        tpx += 0x10000000;
    }
    if (tpy - *yr < -0x7FF0000)
    {
        tpy += 0x10000000;
    }
    if (tpz - *zr < -0x7FF0000)
    {
        tpz += 0x10000000;
    }

    if (abs(tpx - *xr) + abs(tpy - *yr) + abs(tpz - *zr) < abs(*px - *xr) + abs(*py - *yr) + abs(*pz - *zr))
    {
        *px = tpx;
        *py = tpy;
        *pz = tpz;
    }
}

/*
================
tgtUpdate_Tween

Moves a model during a tween. Nothing calls it
================
*/
void tgtUpdate_Tween(tgt_Object_Type *object_p, int dx, int dy, int dz)
{
    MODEL_STRUCT *model_p;
    MODEL_TWEEN_TYPE *pmd_p;
    int index = object_p->model_number;      // never read

    model_p = Get_Instance_Model(object_p);
    pmd_p = model_p->pmd_sub_top;

    pmd_p->cur_xt += dx << 16;
    pmd_p->cur_yt += dy << 16;
    pmd_p->cur_zt += dz << 16;
}

/*
================
AnimateFirstStep

Begins the change from the pose of an object to frame to_frame of the animation to_animation: works out how much each part turns in one step.
tween_from_current says from where, and is 0 afterwards
================
*/
void AnimateFirstStep(tgt_Object_Type *object_p, MODEL_STRUCT *model_p, int to_frame, int to_animation)
{
    int i;
    int tx;
    int ty;
    int tz;
    int twx;
    int twy;
    int twz;
    int inv_steps;
    MODEL_TWEEN_TYPE *pmd_p;
    MODEL_HIERARCHY_TYPE *seg_p;

    inv_steps = 0x10000 / object_p->animation_info.tween_steps_count;
    seg_p = model_p->hier_p;
    pmd_p = model_p->pmd_sub_top;

    // Where the tween starts. With 5 and 7 in tween_from_current it is the pose that the model has now
    if (object_p->animation_info.newanim_f && object_p->animation_info.tween_from_current != 5
            && object_p->animation_info.tween_from_current != 7)
    {
        SetAnimationMatrix(object_p->animation_info.frame, abs_to_rel_anim[object_p->animation_info.current_animation],
                model_p);
    }

    if (object_p->animation_info.newanim_f == 0 && !(object_p->animation_info.tween_from_current & 5))
    {
        SetAnimationMatrix(object_p->animation_info.frame, abs_to_rel_anim[object_p->animation_info.current_animation],
                model_p);
    }

    // Where it ends
    memcpy(&tween_to_model, model_p, sizeof(tween_to_model));
    tween_to_model.pmd_sub_top = tween_to_pmds;
    memset(tween_to_pmds, 0, sizeof(tween_to_pmds));

    if (object_p->animation_info.tween_to_flip)
    {
        tween_to_model.flipped_f = 1 - tween_to_model.flipped_f;
    }
    if (object_p->animation_info.tween_from_current == 5)
    {
        tx = pmd_p->cur_xt >> 16;
        ty = pmd_p->cur_yt >> 16;
        tz = pmd_p->cur_zt >> 16;
    }
    else
    {
        tx = (int) seg_p->local_translation[0];
        ty = (int) seg_p->local_translation[1];
        tz = (int) seg_p->local_translation[2];
    }

    SetAnimationMatrix(to_frame, abs_to_rel_anim[to_animation], &tween_to_model);

    twx = (int) tween_to_model.hier_p->local_translation[0];
    twy = (int) tween_to_model.hier_p->local_translation[1];
    twz = (int) tween_to_model.hier_p->local_translation[2];

    pmd_p->cur_dxt = (twx - tx) * inv_steps;
    pmd_p->cur_dyt = (twy - ty) * inv_steps;
    pmd_p->cur_dzt = (twz - tz) * inv_steps;

    // 3 and 6: the new animation doesn't go on from where the old one has moved to
    if (object_p->animation_info.tween_from_current == 3 || object_p->animation_info.tween_from_current == 6)
    {
        pmd_p->cur_dxt = twx * inv_steps;
        pmd_p->cur_dzt = twz * inv_steps;

        model_p->x = 0.0f;
        model_p->z = 0.0f;
        tx = tz = 0;
    }

    pmd_p->cur_xt = tx << 16;
    pmd_p->cur_yt = ty << 16;
    pmd_p->cur_zt = tz << 16;

    // 7: at height 0
    if (object_p->animation_info.tween_from_current == 7)
    {
        pmd_p->cur_dyt = 0;
        pmd_p->cur_yt = 0;
    }

    // 0xC0: at the place of the new animation at once
    if ((object_p->animation_info.tween_from_current & 0x80) && (object_p->animation_info.tween_from_current & 0x40))
    {
        pmd_p->cur_xt = twx << 16;
        pmd_p->cur_zt = twz << 16;

        pmd_p->cur_dxt = 0;
        pmd_p->cur_dzt = 0;
    }

    for (i = 0; i < model_p->nhier; i++, pmd_p++)
    {
        if (model_p->animation_usage_p[1][i] < 0)
        {
            pmd_p->cur_dxr = 0;
            pmd_p->cur_dyr = 0;
            pmd_p->cur_dzr = 0;
            continue;
        }

        // The short way round
        simplify_xryrzr_twice_scaled(&tween_to_model.pmd_sub_top[i].cur_xr, &tween_to_model.pmd_sub_top[i].cur_yr,
                &tween_to_model.pmd_sub_top[i].cur_zr, &pmd_p->cur_xr, &pmd_p->cur_yr, &pmd_p->cur_zr);

        pmd_p->cur_dxr = tween_to_model.pmd_sub_top[i].cur_xr - pmd_p->cur_xr;
        pmd_p->cur_dyr = tween_to_model.pmd_sub_top[i].cur_yr - pmd_p->cur_yr;
        pmd_p->cur_dzr = tween_to_model.pmd_sub_top[i].cur_zr - pmd_p->cur_zr;

        simplify_scaled_vector2(&pmd_p->cur_dxr);

        pmd_p->cur_dxr >>= 16;
        pmd_p->cur_dxr *= inv_steps;

        pmd_p->cur_dyr >>= 16;
        pmd_p->cur_dyr *= inv_steps;

        pmd_p->cur_dzr >>= 16;
        pmd_p->cur_dzr *= inv_steps;
    }

    object_p->animation_info.tween_from_current = 0;
}

/*
================
Set_Tween_Matrix

Sets the pose of the present step of a tween, and goes on to the next one
================
*/
void Set_Tween_Matrix(tgt_Object_Type *object_p, MODEL_STRUCT *model_info_p)
{
    MODEL_HIERARCHY_TYPE *objP;      // never read
    int i;
    int obj_index;      // never read
    MODEL_TWEEN_TYPE *pmd_p;
    MODEL_HIERARCHY_TYPE *seg_p;

    pmd_p = model_info_p->pmd_sub_top;
    objP = model_info_p->hier_p;

    obj_index = object_p->model_number;
    seg_p = model_info_p->hier_p;
    seg_p->local_translation[0] = pmd_p->cur_xt >> 16;
    seg_p->local_translation[1] = pmd_p->cur_yt >> 16;
    seg_p->local_translation[2] = pmd_p->cur_zt >> 16;

    pmd_p->cur_xt += pmd_p->cur_dxt;
    pmd_p->cur_yt += pmd_p->cur_dyt;
    pmd_p->cur_zt += pmd_p->cur_dzt;

    Transfer_Movement_From_Anim_To_Object(object_p);

    for (i = 0; i < model_info_p->nhier; i++)
    {
        if (model_info_p->animation_usage_p[1][i] >= 0)
        {
            seg_p->transformed_f = 0;

            RotOnly_MatrixTgt(seg_p->local_rotation, pmd_p->cur_xr >> 16, pmd_p->cur_yr >> 16, pmd_p->cur_zr >> 16);

            AddFlip(seg_p);

            pmd_p->cur_xr += pmd_p->cur_dxr;
            pmd_p->cur_yr += pmd_p->cur_dyr;
            pmd_p->cur_zr += pmd_p->cur_dzr;

            WRAP_TWEEN_ANGLE(pmd_p->cur_xr);
            WRAP_TWEEN_ANGLE(pmd_p->cur_yr);
            WRAP_TWEEN_ANGLE(pmd_p->cur_zr);
        }

        pmd_p++;
        seg_p++;
    }
}

/*
================
Get_Total_Animations_Loaded

Nothing calls it
================
*/
int Get_Total_Animations_Loaded()
{
    return Initialized_Info.number_of_animations;
}

/*
================
Get_Animation_Name

Returns the name of an animation, for the debug menus
================
*/
char *Get_Animation_Name(int animation)
{
    int t;

    if (No_Names_Flag)
    {
        return "No Names";
    }
    t = abs_to_rel_anim[animation];

    return (*animation_name_table_p)[t];
}

/*
================
Get_Number_Of_Frames
================
*/
int Get_Number_Of_Frames(int animation)
{
    int new_anim = abs_to_rel_anim[animation];

    return animation_info[new_anim].number_of_frames;
}

/*
================
SetAnimationMatrix

Gives a model the pose of a frame of an animation. The number is the one in animation_info, after abs_to_rel_anim
================
*/
void SetAnimationMatrix(int frame, int current_animation, MODEL_STRUCT *model_info_p)
{
    int type = animation_info[current_animation].type;

    switch (type)
    {
    case 1:
        SetAnimTrans(frame, current_animation, model_info_p);
        break;
    case 2:
        printf("Err Compressed animation type no longer supported\n");
        PX_ASSERT(1==0, 1280);
        break;
    case 3:
        SetAnimNoTrans(frame, current_animation, model_info_p);
        break;
    case 4:
        SetAnim_10bit(frame, current_animation, model_info_p);
        break;
    case 5:
        SetAnim_Key(frame, current_animation, model_info_p);
        break;
    case 6:
        SetAnim_Key_10bit(frame, current_animation, model_info_p);
        break;
    case 8:
        SetAnim_Key_ShortRot_FloatTrans(frame, current_animation, model_info_p);
        break;
    default:
        printf("Error unsupported animation type %d\n", type);
        break;
    }
}

/*
================
tgtSet_Swap_Left_Right

Sets which part of an animation moves which part of a model that is mirrored, for the model that is being loaded
================
*/
void tgtSet_Swap_Left_Right(int variation, int *flip)
{
    gModelLoad.current.animation_swap_left_right_p[variation] = flip;
}

/*
================
tgtSet_Animation_Order_List

Sets the names of the parts in the order of the animations, for the model that is being loaded
================
*/
void tgtSet_Animation_Order_List(int animation_order_variation, char **list, int number)
{
    gModelLoad.current.animation_order_ascii_p[animation_order_variation] = list;
    gModelLoad.current.animation_num_channels[animation_order_variation] = number;
}

/*
================
tgtSet_Weapons_to_Animation_List

Sets the names of the weapons, for the model that is being loaded
================
*/
void tgtSet_Weapons_to_Animation_List(char **list, int number)
{
    gModelLoad.current.animation_weapon_ascii_p = list;
    gModelLoad.current.animation_num_weapons = number;
}

/*
================
Set_Animation_Usage

Notes for each part of a model which part of the animations moves it, -1 for none. For a mirrored model left and right change places
================
*/
void Set_Animation_Usage(int animation_order_variation, MODEL_STRUCT *model_info_p, int *use_num, int nlimbs)
{
    int i;

    memset(model_info_p->animation_usage_p[animation_order_variation], -1,
            sizeof(model_info_p->animation_usage_p[animation_order_variation]));
    memset(model_info_p->animation_usage_flipped_p[animation_order_variation], -1,
            sizeof(model_info_p->animation_usage_flipped_p[animation_order_variation]));
    for (i = 0; i < nlimbs; i++)
    {
        if (use_num[i] != -1)
        {
            model_info_p->animation_usage_p[animation_order_variation][i] = use_num[i];

            if (gModelLoad.current.animation_swap_left_right_p[animation_order_variation][use_num[i]] == 0)
            {
                model_info_p->animation_usage_flipped_p[animation_order_variation][i] = use_num[i];
            }
            else
            {
                model_info_p->animation_usage_flipped_p[animation_order_variation][i] =
                        gModelLoad.current.animation_swap_left_right_p[animation_order_variation][use_num[i]];
            }
        }
    }
}

/*
================
tgtMirror_Limb_Offset

Puts a limb to the other side of the one it hangs on, as in a mirror
================
*/
void tgtMirror_Limb_Offset(tgt_Object_Type *object_p, int limb)
{
    MODEL_STRUCT *model_info_p = Get_Instance_Model(object_p);
    MODEL_HIERARCHY_TYPE *seg_p = &model_info_p->hier_p[limb];
    pxMatrix44 matrix;

    if (seg_p->flipped_f == 0)
    {
        seg_p->flipped_f = 1;

        pxMath_CopyMatrix(matrix, g_matUnit);
        matrix[0][0] = -1.0f;
        matrix[1][1] = 1.0f;
        matrix[2][2] = 1.0f;

        pxMath_MulMatrix(seg_p->local_rotation, matrix, seg_p->local_rotation);
    }

    seg_p->bone[0] = -seg_p->original_bone[0];
    seg_p->bone[1] = seg_p->original_bone[1];
    seg_p->bone[2] = seg_p->original_bone[2];

    seg_p->local_translation[0] = seg_p->bone[0];
    seg_p->local_translation[1] = seg_p->bone[1];
    seg_p->local_translation[2] = seg_p->bone[2];

    pxMath_SetTranslation(seg_p->local_rotation, seg_p->local_translation);
    pxMath_MulMatrix(seg_p->world_rotation, seg_p->parent_p->world_rotation, seg_p->local_rotation);
    pxMath_GetTranslation(seg_p->world_translation, seg_p->world_rotation);
}

/*
================
tgtReset_Limb_Offset

Puts a limb back after tgtMirror_Limb_Offset
================
*/
void tgtReset_Limb_Offset(tgt_Object_Type *object_p, int limb)
{
    MODEL_STRUCT *model_info_p = Get_Instance_Model(object_p);
    MODEL_HIERARCHY_TYPE *seg_p = &model_info_p->hier_p[limb];
    pxMatrix44 matrix;

    if (seg_p->flipped_f)
    {
        seg_p->flipped_f = 0;

        pxMath_CopyMatrix(matrix, g_matUnit);
        matrix[0][0] = -1.0f;
        matrix[1][1] = 1.0f;
        matrix[2][2] = 1.0f;

        pxMath_MulMatrix(seg_p->local_rotation, matrix, seg_p->local_rotation);
    }

    seg_p->bone[0] = seg_p->original_bone[0];
    seg_p->bone[1] = seg_p->original_bone[1];
    seg_p->bone[2] = seg_p->original_bone[2];

    seg_p->local_translation[0] = seg_p->bone[0];
    seg_p->local_translation[1] = seg_p->bone[1];
    seg_p->local_translation[2] = seg_p->bone[2];

    pxMath_SetTranslation(seg_p->local_rotation, seg_p->local_translation);
    pxMath_MulMatrix(seg_p->world_rotation, seg_p->parent_p->world_rotation, seg_p->local_rotation);
    pxMath_GetTranslation(seg_p->world_translation, seg_p->world_rotation);
}

/*
================
tgtSet_Limb_Join

Hangs the limb `from` of the second object on the limb `to` of the first one
================
*/
void tgtSet_Limb_Join(tgt_Object_Type *object_p, tgt_Object_Type *object2_p, int to, int from)
{
    MODEL_STRUCT *model_info_p = Get_Instance_Model(object_p);
    MODEL_STRUCT *model_info2_p = Get_Instance_Model(object2_p);
    MODEL_HIERARCHY_TYPE *seg_p;
    MODEL_HIERARCHY_TYPE *seg_p2;

    seg_p = model_info_p->hier_p;
    seg_p2 = model_info2_p->hier_p;

    seg_p2[from].parent_p = &seg_p[to];
}

/*
================
AddFlip

Mirrors a part, when tgtMirror_Limb_Offset has said so
================
*/
void AddFlip(MODEL_HIERARCHY_TYPE *seg_p)
{
    if (seg_p->flipped_f)
    {
        pxMatrix44 matrix;

        matrix = g_matUnit;
        matrix[0][0] = -1.0f;
        matrix[1][1] = 1.0f;
        matrix[2][2] = 1.0f;
        pxMath_MulMatrix(seg_p->local_rotation, seg_p->local_rotation, matrix);
    }
}

/*
================
Get_Animation_Usage_Lookup

Returns the table that says which part of an animation moves which part of the model. There are three: the first is for animations with 110 or more
parts, the last for those of another character
================
*/
int *Get_Animation_Usage_Lookup(MODEL_STRUCT *model_info_p, int type, short *animation_p)
{
    int num_parts = get_num_parts_in_animations(type, animation_p);
    int variation;

    if (model_info_p->foreign_anim_f)
    {
        variation = 2;
    }
    else if (num_parts >= 110)
    {
        variation = 0;
    }
    else
    {
        variation = 1;
    }

    if (model_info_p->flipped_f)
    {
        return model_info_p->animation_usage_flipped_p[variation];
    }
    else
    {
        return model_info_p->animation_usage_p[variation];
    }
}

/*
================
SetAnimTrans

Sets a pose from an animation of type 1: every frame is there, with the angles and the place of every part
================
*/
void SetAnimTrans(int frame, int current_animation, MODEL_STRUCT *model_info_p)
{
    int i;
    MODEL_HIERARCHY_TYPE *objP;
    MODEL_TWEEN_TYPE *pmd_p;
    short *animation_p = animation_info[current_animation].animation_p;
    int type = animation_info[current_animation].type;
    int x;
    int y;
    int z;
    int num_parts;
    register int tt;
    int *use_channel_p;

    num_parts = get_num_parts_in_animations(type, animation_p);

    use_channel_p = Get_Animation_Usage_Lookup(model_info_p, type, animation_p);

    animation_p++;
    objP = model_info_p->hier_p;

    animation_p = &animation_p[frame * (num_parts * 6)];
    pmd_p = model_info_p->pmd_sub_top;

    if (model_info_p->flipped_f)
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            tt = use_channel_p[i];
            if (tt < 0 || tt > num_parts)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
                continue;
            }

            // Six numbers for each part
            tt = (tt << 1) + (tt << 2);
            x = animation_p[tt];
            y = animation_p[tt + 1];
            z = animation_p[tt + 2];

            y = -y;
            z = -z;

            WRAP_ANGLES(x, y, z);

            pmd_p->cur_xr = x << 16;
            pmd_p->cur_yr = y << 16;
            pmd_p->cur_zr = z << 16;

            RotOnly_MatrixTgt(objP->local_rotation, x, y, z);

            AddFlip(objP);

            x = animation_p[tt + 3];
            y = animation_p[tt + 4];
            z = animation_p[tt + 5];

            objP->local_translation[0] = -x;
            objP->local_translation[1] = y;
            objP->local_translation[2] = z;
        }
    }
    else
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            tt = use_channel_p[i];
            if (tt < 0 || tt > num_parts)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
                continue;
            }

            // Six numbers for each part
            tt = (tt << 1) + (tt << 2);
            x = animation_p[tt];
            y = animation_p[tt + 1];
            z = animation_p[tt + 2];

            WRAP_ANGLES(x, y, z);

            pmd_p->cur_xr = x << 16;
            pmd_p->cur_yr = y << 16;
            pmd_p->cur_zr = z << 16;

            RotOnly_MatrixTgt(objP->local_rotation, x, y, z);
            AddFlip(objP);

            x = animation_p[tt + 3];
            y = animation_p[tt + 4];
            z = animation_p[tt + 5];

            objP->local_translation[0] = x;
            objP->local_translation[1] = y;
            objP->local_translation[2] = z;
        }
    }
}

/*
================
SetAnim_10bit

Sets a pose from an animation of type 4: every frame is there, with the three angles of a part in one word, ten bits each
================
*/
void SetAnim_10bit(int frame, int current_animation, MODEL_STRUCT *model_info_p)
{
    int i;
    MODEL_HIERARCHY_TYPE *objP;
    MODEL_TWEEN_TYPE *pmd_p;
    int *long_animation_p;
    int type;
    int num_parts;
    short *hier_p;
    register int tt;
    register unsigned int t;
    register int t2;
    int x;
    int y;
    int z;
    int *use_channel_p;

    type = animation_info[current_animation].type;
    long_animation_p = (int *) animation_info[current_animation].animation_p;

    num_parts = get_num_parts_in_animations(type, (short *) long_animation_p);

    use_channel_p = Get_Animation_Usage_Lookup(model_info_p, type, (short *) long_animation_p);

    hier_p = (short *) long_animation_p;
    hier_p++;
    long_animation_p = (int *) hier_p;

    objP = model_info_p->hier_p;
    pmd_p = model_info_p->pmd_sub_top;

    long_animation_p = &long_animation_p[frame * (num_parts + 1)];

    if (model_info_p->flipped_f)
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            tt = use_channel_p[i];

            // A locked part stays as it is
            if (tt < -1)
            {
                continue;
            }
            // Only the first part moves. The others keep their place on the one before
            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt < 0)
            {
                continue;
            }

            // One word for each part, and a second one for where the first one is
            if (tt > 0)
            {
                tt++;
            }
            t2 = long_animation_p[tt];

            UNPACK_ANGLES(t2, x, y, z);

            WRAP_ANGLES(x, y, z);
            y = -y;
            z = -z;

            pmd_p->cur_xr = x << 16;
            pmd_p->cur_yr = y << 16;
            pmd_p->cur_zr = z << 16;

            RotOnly_MatrixTgt(objP->local_rotation, x, y, z);
            AddFlip(objP);

            if (i == 0)
            {
                t = long_animation_p[1];
                UNPACK_PLACE(t, x, y, z);

                objP->local_translation[0] = -x;
                objP->local_translation[1] = y;
                objP->local_translation[2] = z;
            }
        }
    }
    else
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            tt = use_channel_p[i];

            // A locked part stays as it is
            if (tt < -1)
            {
                continue;
            }
            // Only the first part moves. The others keep their place on the one before
            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt < 0)
            {
                continue;
            }

            // One word for each part, and a second one for where the first one is
            if (tt > 0)
            {
                tt++;
            }
            t2 = long_animation_p[tt];
            UNPACK_ANGLES(t2, x, y, z);

            WRAP_ANGLES(x, y, z);

            pmd_p->cur_xr = x << 16;
            pmd_p->cur_yr = y << 16;
            pmd_p->cur_zr = z << 16;

            RotOnly_MatrixTgt(objP->local_rotation, x, y, z);
            AddFlip(objP);

            if (i == 0)
            {
                t = long_animation_p[1];
                UNPACK_PLACE(t, x, y, z);

                objP->local_translation[0] = x;
                objP->local_translation[1] = y;
                objP->local_translation[2] = z;
            }
        }
    }
}

/*
================
SetAnim_Key_10bit

Sets a pose from an animation of type 6: only some frames are there, with the angles packed as in type 4. The pose is worked out between the two next
to it
================
*/
void SetAnim_Key_10bit(int frame, int current_animation, MODEL_STRUCT *model_info_p)
{
    int i;
    int x;
    int y;
    int z;
    int px;
    int py;
    int pz;
    int num_parts =
            get_num_parts_in_animations(animation_info[current_animation].type,
                    animation_info[current_animation].animation_p);
    int factor;
    MODEL_HIERARCHY_TYPE *objP;
    MODEL_TWEEN_TYPE *pmd_p;
    int *long_animation_p;
    int *long_prev_anim;
    short *hier_p;
    int locked;
    int keys;
    register int tt;
    unsigned int t;
    int t2;
    int small_frm_diff;
    int big_frm_diff;
    int *use_channel_p;

    use_channel_p =
            Get_Animation_Usage_Lookup(model_info_p, animation_info[current_animation].type,
                    animation_info[current_animation].animation_p);

    long_animation_p = (int *) animation_info[current_animation].animation_p;

    hier_p = (short *) long_animation_p;
    hier_p++;
    long_animation_p = (int *) hier_p;

    keys = *long_animation_p++;
    long_prev_anim = long_animation_p;

    for (i = 0; i < keys - 1; i++)
    {
        if (frame < *long_animation_p)
        {
            break;
        }
        long_prev_anim = long_animation_p;
        long_animation_p = &long_animation_p[num_parts + 2];
    }

    big_frm_diff = *long_animation_p - *long_prev_anim;
    small_frm_diff = frame - *long_prev_anim;

    big_frm_diff += big_frm_diff;
    small_frm_diff += small_frm_diff;
    small_frm_diff += Global_Half_Frame;

    if (big_frm_diff == 0 || (*long_prev_anim == frame && Global_Half_Frame == 0))
    {
        big_frm_diff = 0;

        factor = 1;
    }
    else
    {
        factor = (small_frm_diff << 12) / big_frm_diff;
    }

    long_prev_anim++;
    long_animation_p++;

    objP = model_info_p->hier_p;
    pmd_p = model_info_p->pmd_sub_top;
    locked = model_info_p->locked;

    if (model_info_p->flipped_f)
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            objP->transformed_f = 0;

            tt = use_channel_p[i];

            // A locked part stays as it is
            if (tt < -1)
            {
                continue;
            }
            // Only the first part moves. The others keep their place on the one before
            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt < 0 || tt > num_parts)
            {
                continue;
            }

            // One word for each part, and a second one for where the first one is
            if (tt > 0)
            {
                tt++;
            }
            if (big_frm_diff == 0)
            {
                t2 = long_prev_anim[tt];

                UNPACK_ANGLES(t2, x, y, z);
                y = -y;
                z = -z;
            }
            else
            {
                t2 = long_animation_p[tt];
                UNPACK_ANGLES(t2, x, y, z);

                t2 = long_prev_anim[tt];
                UNPACK_ANGLES(t2, px, py, pz);
                simplify_xryrzr_twice(&x, &y, &z, &px, &py, &pz);

                x -= px;
                y = -y + py;
                z = -z + pz;
                simplify_xryrzr(&x, &y, &z);

                x *= factor;
                x >>= 12;
                x += px;
                y *= factor;
                y >>= 12;
                y -= py;
                z *= factor;
                z >>= 12;
                z -= pz;
            }

            WRAP_ANGLES(x, y, z);

            pmd_p->cur_xr = x << 16;
            pmd_p->cur_yr = y << 16;
            pmd_p->cur_zr = z << 16;

            RotOnly_MatrixTgt(objP->local_rotation, x, y, z);
            AddFlip(objP);

            if (i == 0 && locked == 0)
            {
                if (big_frm_diff == 0)
                {
                    t = long_prev_anim[tt + 1];

                    UNPACK_PLACE(t, x, y, z);
                    objP->local_translation[0] = -x;
                    objP->local_translation[1] = y;
                    objP->local_translation[2] = z;
                }
                else
                {
                    t = long_animation_p[tt + 1];
                    UNPACK_PLACE(t, x, y, z);

                    t = long_prev_anim[tt + 1];
                    UNPACK_PLACE(t, px, py, pz);

                    x = -x;
                    x += px;
                    x *= factor;
                    x >>= 12;
                    x -= px;
                    objP->local_translation[0] = x;
                    y -= py;
                    y *= factor;
                    y >>= 12;
                    y += py;
                    objP->local_translation[1] = y;
                    z -= pz;
                    z *= factor;
                    z >>= 12;
                    z += pz;
                    objP->local_translation[2] = z;
                }
            }
        }
    }
    else
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            objP->transformed_f = 0;

            tt = use_channel_p[i];

            // A locked part stays as it is
            if (tt < -1)
            {
                continue;
            }
            // Only the first part moves. The others keep their place on the one before
            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt < 0 || tt > num_parts)
            {
                continue;
            }

            // One word for each part, and a second one for where the first one is
            if (tt > 0)
            {
                tt++;
            }
            if (big_frm_diff == 0)
            {
                t2 = long_prev_anim[tt];

                UNPACK_ANGLES(t2, x, y, z);
            }
            else
            {
                t2 = long_animation_p[tt];
                UNPACK_ANGLES(t2, x, y, z);

                t2 = long_prev_anim[tt];
                UNPACK_ANGLES(t2, px, py, pz);
                simplify_xryrzr_twice(&x, &y, &z, &px, &py, &pz);

                x -= px;
                y -= py;
                z -= pz;
                simplify_xryrzr(&x, &y, &z);

                x *= factor;
                x >>= 12;
                x += px;
                y *= factor;
                y >>= 12;
                y += py;
                z *= factor;
                z >>= 12;
                z += pz;
            }

            WRAP_ANGLES(x, y, z);

            pmd_p->cur_xr = x << 16;
            pmd_p->cur_yr = y << 16;
            pmd_p->cur_zr = z << 16;
            RotOnly_MatrixTgt(objP->local_rotation, x, y, z);
            AddFlip(objP);

            if (i == 0 && locked == 0)
            {
                if (big_frm_diff == 0)
                {
                    t = long_prev_anim[tt + 1];

                    UNPACK_PLACE(t, x, y, z);

                    objP->local_translation[0] = x;
                    objP->local_translation[1] = y;
                    objP->local_translation[2] = z;
                }
                else
                {
                    t = long_animation_p[tt + 1];
                    UNPACK_PLACE(t, x, y, z);

                    t = long_prev_anim[tt + 1];
                    UNPACK_PLACE(t, px, py, pz);

                    x -= px;
                    x *= factor;
                    x >>= 12;
                    x += px;
                    objP->local_translation[0] = x;
                    y -= py;
                    y *= factor;
                    y >>= 12;
                    y += py;
                    objP->local_translation[1] = y;
                    z -= pz;
                    z *= factor;
                    z >>= 12;
                    z += pz;
                    objP->local_translation[2] = z;
                }
            }
        }
    }
}

/*
================
SetAnim_Key_ShortRot_FloatTrans

Sets a pose from an animation of type 8: only some frames are there. As type 5, but the place of the model has 32 bits
================
*/
void SetAnim_Key_ShortRot_FloatTrans(int frame, int current_animation, MODEL_STRUCT *model_info_p)
{
    int i;
    MODEL_HIERARCHY_TYPE *objP;
    short *animation_p = animation_info[current_animation].animation_p;
    short *prev_anim;
    int *long_animation_p;
    int type = animation_info[current_animation].type;
    int num_parts = get_num_parts_in_animations(type, animation_p);
    int locked;
    int keys;
    register int tt;
    int small_frm_diff;
    int big_frm_diff;
    MODEL_TWEEN_TYPE *pmd_p;
    int x;
    int y;
    int z;
    int px;
    int py;
    int pz;
    short vec[3];
    int fvec1[3];
    int fvec2[3];
    int *use_channel_p;

    use_channel_p = Get_Animation_Usage_Lookup(model_info_p, type, animation_p);

    animation_p++;
    long_animation_p = (int *) animation_p;

    keys = *long_animation_p++;
    prev_anim = (short *) long_animation_p;
    animation_p = (short *) long_animation_p;

    for (i = 0; i < keys - 1; i++)
    {
        if (*animation_p >= frame)
        {
            break;
        }
        prev_anim = animation_p;
        animation_p = &animation_p[num_parts * 3 + 7];
    }

    big_frm_diff = *animation_p - *prev_anim;
    small_frm_diff = frame - *prev_anim;

    if (*animation_p == frame && Global_Half_Frame == 0)
    {
        big_frm_diff = 0;
    }

    // BUG: in eighths of a frame Global_Half_Frame would have to count four times
    big_frm_diff += big_frm_diff;
    big_frm_diff += big_frm_diff;
    big_frm_diff += big_frm_diff;
    small_frm_diff += small_frm_diff;
    small_frm_diff += small_frm_diff;
    small_frm_diff += small_frm_diff;
    small_frm_diff += Global_Half_Frame;

    prev_anim++;
    animation_p++;

    objP = model_info_p->hier_p;

    locked = model_info_p->locked;
    pmd_p = model_info_p->pmd_sub_top;

    if (model_info_p->flipped_f)
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            objP->transformed_f = 0;

            tt = use_channel_p[i];

            // A locked part stays as it is
            if (tt < -1)
            {
                continue;
            }
            // Only the first part moves. The others keep their place on the one before
            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt < 0 || tt > num_parts)
            {
                continue;
            }

            if (tt > 0)
            {
                // Three numbers for each part, and the room of six for where the first one is
                tt = tt * 3 + 6;
            }
            if (big_frm_diff == 0)
            {
                vec[0] = animation_p[tt];
                vec[1] = -animation_p[tt + 1];
                vec[2] = -animation_p[tt + 2];
            }
            else
            {
                x = animation_p[tt];
                y = animation_p[tt + 1];
                z = animation_p[tt + 2];
                px = prev_anim[tt];
                py = prev_anim[tt + 1];
                pz = prev_anim[tt + 2];
                simplify_xryrzr_twice(&x, &y, &z, &px, &py, &pz);

                x -= px;
                y = -y + py;
                z = -z + pz;
                simplify_xryrzr(&x, &y, &z);

                vec[0] = px + x * small_frm_diff / big_frm_diff;
                vec[1] = -py + y * small_frm_diff / big_frm_diff;
                vec[2] = -pz + z * small_frm_diff / big_frm_diff;
            }

            WRAP_ANGLES(vec[0], vec[1], vec[2]);

            pmd_p->cur_xr = vec[0] << 16;
            pmd_p->cur_yr = vec[1] << 16;
            pmd_p->cur_zr = vec[2] << 16;

            RotOnly_MatrixTgt(objP->local_rotation, vec[0], vec[1], vec[2]);
            AddFlip(objP);

            if (i == 0 && locked == 0)
            {
                if (big_frm_diff == 0)
                {
                    memcpy(fvec1, animation_p + 3, sizeof(fvec1));
                    objP->local_translation[0] = -fvec1[0];
                    objP->local_translation[1] = fvec1[1];
                    objP->local_translation[2] = fvec1[2];
                }
                else
                {
                    memcpy(fvec1, animation_p + 3, sizeof(fvec1));
                    memcpy(fvec2, prev_anim + 3, sizeof(fvec2));
                    objP->local_translation[0] = -fvec2[0] + (-fvec1[0] + fvec2[0]) * small_frm_diff / big_frm_diff;
                    objP->local_translation[1] = fvec2[1] + (fvec1[1] - fvec2[1]) * small_frm_diff / big_frm_diff;
                    objP->local_translation[2] = fvec2[2] + (fvec1[2] - fvec2[2]) * small_frm_diff / big_frm_diff;
                }
            }
        }
    }
    else
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            objP->transformed_f = 0;

            tt = use_channel_p[i];

            // A locked part stays as it is
            if (tt < -1)
            {
                continue;
            }
            // Only the first part moves. The others keep their place on the one before
            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt < 0 || tt > num_parts)
            {
                continue;
            }

            if (tt > 0)
            {
                // Three numbers for each part, and the room of six for where the first one is
                tt = tt * 3 + 6;
            }
            if (big_frm_diff == 0)
            {
                vec[0] = animation_p[tt];
                vec[1] = animation_p[tt + 1];
                vec[2] = animation_p[tt + 2];
            }
            else
            {
                x = animation_p[tt];
                y = animation_p[tt + 1];
                z = animation_p[tt + 2];
                px = prev_anim[tt];
                py = prev_anim[tt + 1];
                pz = prev_anim[tt + 2];
                simplify_xryrzr_twice(&x, &y, &z, &px, &py, &pz);

                x -= px;
                y -= py;
                z -= pz;
                simplify_xryrzr(&x, &y, &z);

                vec[0] = px + x * small_frm_diff / big_frm_diff;
                vec[1] = py + y * small_frm_diff / big_frm_diff;
                vec[2] = pz + z * small_frm_diff / big_frm_diff;
            }

            WRAP_ANGLES(vec[0], vec[1], vec[2]);

            pmd_p->cur_xr = vec[0] << 16;
            pmd_p->cur_yr = vec[1] << 16;
            pmd_p->cur_zr = vec[2] << 16;

            RotOnly_MatrixTgt(objP->local_rotation, vec[0], vec[1], vec[2]);
            AddFlip(objP);

            if (i == 0 && locked == 0)
            {
                if (big_frm_diff == 0)
                {
                    memcpy(fvec1, animation_p + 3, sizeof(fvec1));
                    objP->local_translation[0] = fvec1[0];
                    objP->local_translation[1] = fvec1[1];
                    objP->local_translation[2] = fvec1[2];
                }
                else
                {
                    memcpy(fvec1, animation_p + 3, sizeof(fvec1));
                    memcpy(fvec2, prev_anim + 3, sizeof(fvec2));
                    objP->local_translation[0] = fvec2[0] + (fvec1[0] - fvec2[0]) * small_frm_diff / big_frm_diff;
                    objP->local_translation[1] = fvec2[1] + (fvec1[1] - fvec2[1]) * small_frm_diff / big_frm_diff;
                    objP->local_translation[2] = fvec2[2] + (fvec1[2] - fvec2[2]) * small_frm_diff / big_frm_diff;
                }
            }
        }
    }
}

/*
================
func_00186168

Gives an object the parts of a pose that the animation turns, see func_00181CE0. HAND_TRIGGER calls it
================
*/
void func_00186168(tgt_Object_Type *object_p, int anim, int frame)    // anim, frame: our names
{
    func_00181CE0(object_p, anim, frame);
}

/*
================
SetAnim_Key

Sets a pose from an animation of type 5: only some frames are there, with 16 bits for each angle. The pose is worked out between the two next to it
================
*/
void SetAnim_Key(int frame, int current_animation, MODEL_STRUCT *model_info_p)
{
    int i;
    MODEL_HIERARCHY_TYPE *objP;
    short *animation_p = animation_info[current_animation].animation_p;
    short *prev_anim;
    int type = animation_info[current_animation].type;
    int num_parts = get_num_parts_in_animations(type, animation_p);
    int locked;
    short keys;
    register int tt;
    int small_frm_diff;
    int big_frm_diff;
    MODEL_TWEEN_TYPE *pmd_p;
    int x;
    int y;
    int z;
    int px;
    int py;
    int pz;
    short vec[3];
    int *use_channel_p;

    use_channel_p = Get_Animation_Usage_Lookup(model_info_p, type, animation_p);

    keys = *animation_p++;
    prev_anim = animation_p;

    for (i = 0; i < keys - 1; i++)
    {
        if (*animation_p >= frame)
        {
            break;
        }
        prev_anim = animation_p;
        animation_p = &animation_p[num_parts * 3 + 4];
    }

    big_frm_diff = *animation_p - *prev_anim;
    small_frm_diff = frame - *prev_anim;

    if (*animation_p == frame && Global_Half_Frame == 0)
    {
        big_frm_diff = 0;
    }

    // BUG: in eighths of a frame Global_Half_Frame would have to count four times
    big_frm_diff += big_frm_diff;
    big_frm_diff += big_frm_diff;
    big_frm_diff += big_frm_diff;
    small_frm_diff += small_frm_diff;
    small_frm_diff += small_frm_diff;
    small_frm_diff += small_frm_diff;
    small_frm_diff += Global_Half_Frame;

    prev_anim++;
    animation_p++;

    objP = model_info_p->hier_p;

    locked = model_info_p->locked;
    pmd_p = model_info_p->pmd_sub_top;

    if (model_info_p->flipped_f)
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            objP->transformed_f = 0;

            tt = use_channel_p[i];

            // A locked part stays as it is
            if (tt < -1)
            {
                continue;
            }
            // Only the first part moves. The others keep their place on the one before
            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt < 0)
            {
                continue;
            }

            if (tt > 0)
            {
                // Three numbers for each part, and three more for where the first one is
                tt = tt * 3 + 3;
            }
            if (big_frm_diff == 0)
            {
                vec[0] = animation_p[tt];
                vec[1] = -animation_p[tt + 1];
                vec[2] = -animation_p[tt + 2];
            }
            else
            {
                x = animation_p[tt];
                y = animation_p[tt + 1];
                z = animation_p[tt + 2];
                px = prev_anim[tt];
                py = prev_anim[tt + 1];
                pz = prev_anim[tt + 2];
                simplify_xryrzr_twice(&x, &y, &z, &px, &py, &pz);

                x -= px;
                y = -y + py;
                z = -z + pz;
                simplify_xryrzr(&x, &y, &z);

                vec[0] = px + x * small_frm_diff / big_frm_diff;
                vec[1] = -py + y * small_frm_diff / big_frm_diff;
                vec[2] = -pz + z * small_frm_diff / big_frm_diff;
            }

            WRAP_ANGLES(vec[0], vec[1], vec[2]);

            pmd_p->cur_xr = vec[0] << 16;
            pmd_p->cur_yr = vec[1] << 16;
            pmd_p->cur_zr = vec[2] << 16;

            RotOnly_MatrixTgt(objP->local_rotation, vec[0], vec[1], vec[2]);
            AddFlip(objP);

            if (i == 0 && locked == 0)
            {
                if (big_frm_diff == 0)
                {
                    objP->local_translation[0] = -animation_p[3];
                    objP->local_translation[1] = animation_p[4];
                    objP->local_translation[2] = animation_p[5];
                }
                else
                {
                    objP->local_translation[0] = -prev_anim[3] + (-animation_p[3] + prev_anim[3]) * small_frm_diff
                            / big_frm_diff;
                    objP->local_translation[1] = prev_anim[4] + (animation_p[4] - prev_anim[4]) * small_frm_diff
                            / big_frm_diff;
                    objP->local_translation[2] = prev_anim[5] + (animation_p[5] - prev_anim[5]) * small_frm_diff
                            / big_frm_diff;
                }
            }
        }
    }
    else
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            objP->transformed_f = 0;

            tt = use_channel_p[i];

            // A locked part stays as it is
            if (tt < -1)
            {
                continue;
            }
            // Only the first part moves. The others keep their place on the one before
            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt < 0)
            {
                continue;
            }

            if (tt > 0)
            {
                // Three numbers for each part, and three more for where the first one is
                tt = tt * 3 + 3;
            }
            if (big_frm_diff == 0)
            {
                vec[0] = animation_p[tt];
                vec[1] = animation_p[tt + 1];
                vec[2] = animation_p[tt + 2];
            }
            else
            {
                x = animation_p[tt];
                y = animation_p[tt + 1];
                z = animation_p[tt + 2];
                px = prev_anim[tt];
                py = prev_anim[tt + 1];
                pz = prev_anim[tt + 2];
                simplify_xryrzr_twice(&x, &y, &z, &px, &py, &pz);

                x -= px;
                y -= py;
                z -= pz;
                simplify_xryrzr(&x, &y, &z);

                vec[0] = px + x * small_frm_diff / big_frm_diff;
                vec[1] = py + y * small_frm_diff / big_frm_diff;
                vec[2] = pz + z * small_frm_diff / big_frm_diff;
            }

            WRAP_ANGLES(vec[0], vec[1], vec[2]);

            pmd_p->cur_xr = vec[0] << 16;
            pmd_p->cur_yr = vec[1] << 16;
            pmd_p->cur_zr = vec[2] << 16;

            RotOnly_MatrixTgt(objP->local_rotation, vec[0], vec[1], vec[2]);
            AddFlip(objP);

            if (i == 0 && locked == 0)
            {
                if (big_frm_diff == 0)
                {
                    objP->local_translation[0] = animation_p[3];
                    objP->local_translation[1] = animation_p[4];
                    objP->local_translation[2] = animation_p[5];
                }
                else
                {
                    objP->local_translation[0] = prev_anim[3] + (animation_p[3] - prev_anim[3]) * small_frm_diff
                            / big_frm_diff;
                    objP->local_translation[1] = prev_anim[4] + (animation_p[4] - prev_anim[4]) * small_frm_diff
                            / big_frm_diff;
                    objP->local_translation[2] = prev_anim[5] + (animation_p[5] - prev_anim[5]) * small_frm_diff
                            / big_frm_diff;
                }
            }
        }
    }
}

/*
================
SetAnimNoTrans

Sets a pose from an animation of type 3: every frame is there, with 16 bits for each angle. Only the first part has a place
================
*/
void SetAnimNoTrans(int frame, int current_animation, MODEL_STRUCT *model_info_p)
{
    int i;
    int vx;
    int vy;
    int vz;
    MODEL_HIERARCHY_TYPE *objP;
    short *animation_p = animation_info[current_animation].animation_p;
    MODEL_TWEEN_TYPE *pmd_p;
    int type = animation_info[current_animation].type;
    int locked;
    register int tt;
    int num_parts;
    int *use_channel_p;

    num_parts = get_num_parts_in_animations(type, animation_p);

    use_channel_p = Get_Animation_Usage_Lookup(model_info_p, type, animation_p);

    animation_p++;

    objP = model_info_p->hier_p;

    animation_p = &animation_p[frame * (num_parts * 3 + 3)];
    locked = model_info_p->locked;
    pmd_p = model_info_p->pmd_sub_top;

    if (model_info_p->flipped_f)
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            objP->transformed_f = 0;

            tt = use_channel_p[i];
            if (tt < 0 || tt >= num_parts)
            {
                if (tt < -1)
                {
                    continue;
                }
                if (skip_unmoved_parts_f)
                {
                    continue;
                }
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
                pmd_p->cur_xr = 0;
                pmd_p->cur_yr = 0;
                pmd_p->cur_zr = 0;
                continue;
            }

            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt > 0)
            {
                // Three numbers for each part, and three more for where the first one is
                tt = tt * 3 + 3;
            }
            vx = animation_p[tt];
            vy = -animation_p[tt + 1];
            vz = -animation_p[tt + 2];

            WRAP_ANGLES(vx, vy, vz);

            if (!skip_unmoved_parts_f || vx != 0 || vy != 0 || vz != 0)
            {
                pmd_p->cur_xr = vx << 16;
                pmd_p->cur_yr = vy << 16;
                pmd_p->cur_zr = vz << 16;
            }

            RotOnly_MatrixTgt(objP->local_rotation, vx, vy, vz);
            AddFlip(objP);

            if (i == 0 && locked == 0)
            {
                objP->local_translation[0] = -animation_p[3];
                objP->local_translation[1] = animation_p[4];
                objP->local_translation[2] = animation_p[5];
            }
        }
    }
    else
    {
        for (i = 0; i < model_info_p->nhier; i++, objP++, pmd_p++)
        {
            objP->transformed_f = 0;

            tt = use_channel_p[i];
            if (tt < 0 || tt >= num_parts)
            {
                if (tt < -1)
                {
                    continue;
                }
                if (skip_unmoved_parts_f)
                {
                    continue;
                }
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
                pmd_p->cur_xr = 0;
                pmd_p->cur_yr = 0;
                pmd_p->cur_zr = 0;
                continue;
            }

            if (i)
            {
                objP->local_translation[0] = objP->bone[0];
                objP->local_translation[1] = objP->bone[1];
                objP->local_translation[2] = objP->bone[2];
            }

            if (tt > 0)
            {
                // Three numbers for each part, and three more for where the first one is
                tt = tt * 3 + 3;
            }
            vx = animation_p[tt];
            vy = animation_p[tt + 1];
            vz = animation_p[tt + 2];

            WRAP_ANGLES(vx, vy, vz);

            if (!skip_unmoved_parts_f || vx != 0 || vy != 0 || vz != 0)
            {
                pmd_p->cur_xr = vx << 16;
                pmd_p->cur_yr = vy << 16;
                pmd_p->cur_zr = vz << 16;
            }

            RotOnly_MatrixTgt(objP->local_rotation, vx, vy, vz);
            AddFlip(objP);

            if (i == 0 && locked == 0)
            {
                objP->local_translation[0] = animation_p[3];
                objP->local_translation[1] = animation_p[4];
                objP->local_translation[2] = animation_p[5];
            }
        }
    }
}

/*
================
init_absolute_to_relative_anim_table

Gives every animation its own number, until make_absolute_to_relative_anim_table changes it
================
*/
void init_absolute_to_relative_anim_table()
{
    int i;

    for (i = 0; i < MAX_GAME_ANIMATIONS; i++)
    {
        abs_to_rel_anim[i] = i;
    }
}

/*
================
make_absolute_to_relative_anim_table

Notes where the animations abs_start to abs_end - 1 of a character are in animation_info. Does nothing when they aren't loaded
================
*/
void make_absolute_to_relative_anim_table(int ch, int abs_start, int abs_end)
{
    int i;
    int offset = model_info[ch].first_animation_index;
    char buff[50];

    if (offset == -1)
    {
        return;
    }
    if (abs_end >= MAX_GAME_ANIMATIONS)
    {
        if (G_Message_Level >= 3)
        {
            sprintf(buff, "Last anim %d\n", abs_end);
            printf(buff);
        }
    }

    PX_ASSERT(abs_end<MAX_GAME_ANIMATIONS, 2841);

    for (i = abs_start; i < abs_end; i++)
    {
        abs_to_rel_anim[i] = i - abs_start + offset;
    }
}

/*
================
Get_Canned_Camera

Returns the way of the camera that belongs to an animation, or NULL when it doesn't have one. It stands behind the data of the animation, and there
may be more than one: cam_no is 0 for the first. It begins with ".CAM", or with ".CML" when its frames have the larger numbers
================
*/
unsigned int *Get_Canned_Camera(int anim, int cam_no)
{
    short *animation_p;
    int number_of_frames;
    int type;
    int animation = abs_to_rel_anim[anim];
    unsigned int *long_animation_p;
    int ind;
    int nparts;
    int temp;
    int frame_size;    // our name

    animation_p = animation_info[animation].animation_p;
    if (!animation_p)
    {
        return NULL;
    }

    number_of_frames = animation_info[animation].number_of_frames;
    type = animation_info[animation].type;
    nparts = get_num_parts_in_animations(type, animation_p);

    switch (type)
    {
    case 1:
        animation_p = &animation_p[nparts * 6 * number_of_frames];
        long_animation_p = (unsigned int *) animation_p;

        break;
    case 2:
        animation_p = &animation_p[nparts * 6 * number_of_frames];
        long_animation_p = (unsigned int *) animation_p;

        break;
    case 3:
        animation_p = &animation_p[(nparts * 3 + 3) * number_of_frames];
        long_animation_p = (unsigned int *) animation_p;

        break;
    case 4:
        animation_p++;
        long_animation_p = (unsigned int *) animation_p;

        long_animation_p = &long_animation_p[(nparts + 1) * number_of_frames];

        break;
    case 5:
        {
            int keys;
            short *anim_p;

            anim_p = animation_p;
            keys = *anim_p++;
            anim_p = &anim_p[(nparts * 3 + 4) * keys];
            long_animation_p = (unsigned int *) anim_p;
        }

        break;
    case 6:
        {
            int keys;
            int *long_anim_p;

            long_anim_p = (int *) (animation_p + 1);
            keys = *long_anim_p++;
            long_anim_p = &long_anim_p[(nparts + 2) * keys];
            long_animation_p = (unsigned int *) long_anim_p;
        }

        break;
    case 8:
        {
            int keys;
            int *long_anim_p;

            long_anim_p = (int *) (animation_p + 1);
            keys = *long_anim_p++;
            animation_p = (short *) long_anim_p;
            animation_p = &animation_p[(nparts * 3 + 7) * keys];
            long_animation_p = (unsigned int *) animation_p;
        }

        break;
    default:
        return NULL;
    }
    temp = (int) long_animation_p;
    temp += 3;
    temp &= ~3;
    long_animation_p = (unsigned int *) temp;

    for (ind = 0; ind < cam_no; ind++)
    {
        if (!strcmp(".CAM", (const char *) long_animation_p) || !strcmp(".CAM", (const char *) (long_animation_p + 1)))
        {
            frame_size = sizeof(CAMERA_FRAME_DEF);
        }
        else if (!strcmp(".CML", (const char *) long_animation_p) || !strcmp(".CML", (const char *) (long_animation_p + 1)))
        {
            frame_size = sizeof(CAMERA_FRAME_DEF_LARGE);
        }
        else
        {
            return NULL;
        }

        temp = (int) long_animation_p;
        temp += number_of_frames * frame_size;
        temp += sizeof(Yong_Camera_Header_tag);
        temp += 3;
        temp &= ~3;
        long_animation_p = (unsigned int *) temp;
    }

    if (!strcmp(".CAM", (const char *) long_animation_p) || !strcmp(".CML", (const char *) long_animation_p))
    {
        return long_animation_p;
    }

    long_animation_p++;
    if (!strcmp(".CAM", (const char *) long_animation_p) || !strcmp(".CML", (const char *) long_animation_p))
    {
        return long_animation_p;
    }

    return NULL;
}

/*
================
tgtLock_Sub_Object

Keeps the animations from moving a part, until tgtUnLock_Sub_Object. Only for animations of the first table
================
*/
void tgtLock_Sub_Object(tgt_Object_Type *object_p, int sub_num)
{
    MODEL_TYPE *model_p = Get_Instance_Model(object_p);
    int i;    // our name

    for (i = 0; i < 3; i++)
    {
        if (model_p->animation_usage_p[i][sub_num] >= 0)
        {
            model_p->animation_usage_p[i][sub_num] = -2 - model_p->animation_usage_p[i][sub_num];
            model_p->animation_usage_flipped_p[i][sub_num] = -2 - model_p->animation_usage_flipped_p[i][sub_num];
        }
    }
}

/*
================
tgtUnLock_Sub_Object

Lets the animations move a part again
================
*/
void tgtUnLock_Sub_Object(tgt_Object_Type *object_p, int sub_num)
{
    MODEL_TYPE *model_p = Get_Instance_Model(object_p);
    int i;    // our name

    for (i = 0; i < 3; i++)
    {
        if (model_p->animation_usage_p[i][sub_num] < -1)
        {
            model_p->animation_usage_p[i][sub_num] = -2 - model_p->animation_usage_p[i][sub_num];
            model_p->animation_usage_flipped_p[i][sub_num] = -2 - model_p->animation_usage_flipped_p[i][sub_num];
        }
    }
}

/*
================
Use_Animations

Enters the animations of a loaded file in animation_info, behind those that are there. *names_pp gets their names. Returns the size of the file, up to
the end of the last name
================
*/
int Use_Animations(char *anim_base_char_p, char **names_pp)
{
    int i;
    int k;
    int *anim_base_p = (int *) anim_base_char_p;
    short *rot_p;
    int j;
    char *end_p;
    unsigned int (*anim_load_p)[];
    unsigned int (*anim_in_p)[];

    i = 0;
    k = Initialized_Info.number_of_animations;

    anim_load_p = (unsigned int (*)[]) ((int) anim_base_p + *anim_base_p);

    while ((*anim_load_p)[i])
    {
        PX_ASSERT(k<MAX_GAME_ANIMATIONS, 3203);
        (*anim_load_p)[i] += (int) anim_load_p;

        rot_p = (short *) (*anim_load_p)[i];

        animation_info[k].type = *rot_p++;
        animation_info[k].number_of_frames = *rot_p++;
        rot_p++;
        animation_info[k].animation_p = rot_p;

        k++;
        i++;
    }

    i = 0;
    j = Initialized_Info.number_of_animations;

    animation_name_table_p = &animation_name_table;
    anim_in_p = (unsigned int (*)[]) ((int) anim_base_p + anim_base_p[1]);
    *names_pp = (char *) anim_in_p;

    while ((*anim_in_p)[i])
    {
        animation_name_table[j] = (char *) ((int) anim_in_p + (*anim_in_p)[i]);
        i++;
        j++;
    }

    Initialized_Info.number_of_animations += i;
    end_p = animation_name_table[j - 1] + strlen(animation_name_table[j - 1]);
    return end_p - anim_base_char_p;
}

/*
================
func_00187DB0

Moves an animation so that it begins at 0 in x and z. Only for types 1 and 3, in which every frame is there
================
*/
void func_00187DB0(int anim)    // anim: our name
{
    int i;                 // these seven: our names
    int animation = abs_to_rel_anim[anim];
    int type = animation_info[animation].type;
    short *animation_p = animation_info[animation].animation_p;
    int number_of_frames = animation_info[animation].number_of_frames;
    int num_parts;
    short x;
    short z;

    num_parts = get_num_parts_in_animations(type, animation_p);

    switch (type)
    {
    case 1:
        animation_p++;
        x = animation_p[3];
        z = animation_p[5];
        for (i = 0; i < number_of_frames; i++)
        {
            animation_p[3] -= x;
            animation_p[5] -= z;
            animation_p += num_parts * 6;
        }
        break;
    case 3:
        animation_p++;
        x = animation_p[3];
        z = animation_p[5];
        for (i = 0; i < number_of_frames; i++)
        {
            animation_p[3] -= x;
            animation_p[5] -= z;
            animation_p += num_parts * 3 + 3;
        }
        break;
    }
}

/*
================
func_00187ED8

Takes the movement in z out of an animation: writes it to z_p, a number for each frame, and leaves 0 in the animation. The number is the one in
animation_info, and z_p has room for maxf frames
================
*/
void func_00187ED8(int animation, int *z_p, int maxf)    // animation, z_p: our names
{
    int i;                  // our name
    int type = animation_info[animation].type;
    short *animation_p = animation_info[animation].animation_p;
    int number_of_frames = animation_info[animation].number_of_frames;
    int num_parts;          // our name
    int x;                  // from here on: our names
    int y;
    int z;
    int t;

    num_parts = get_num_parts_in_animations(type, animation_p);
    ASSERT(number_of_frames<maxf, 3506);

    switch (type)
    {
    case 2:
        for (i = 0; i < number_of_frames; i++)
        {
            *z_p++ = animation_p[5];
            animation_p[5] = 0;
            animation_p += num_parts * 6;
        }
        // BUG: goes on into the next case. The game has no animations of type 2 any more
    case 3:
        animation_p++;
        for (i = 0; i < number_of_frames; i++)
        {
            *z_p++ = animation_p[5];
            animation_p[5] = 0;
            animation_p += num_parts * 3 + 3;
        }
        break;
    case 4:
        {
            int *long_animation_p;

            long_animation_p = (int *) (animation_p + 1);
            for (i = 0; i < number_of_frames; i++)
            {
                t = long_animation_p[1];
                UNPACK_PLACE(t, x, y, z);
                *z_p++ = z;
                long_animation_p[1] = func_00181968(x, y, 0);
                long_animation_p += num_parts + 1;
            }
        }

        break;
    case 5:
        {
            int frame;
            int keys;
            int small_frm_diff;
            int big_frm_diff;
            short *key_p;
            short *prev_p;

            for (frame = 0; frame < number_of_frames; frame++)
            {
                key_p = animation_p;
                keys = *key_p++;
                prev_p = key_p;

                for (i = 0; i < keys - 1; i++)
                {
                    if (*key_p >= frame)
                    {
                        break;
                    }
                    prev_p = key_p;
                    key_p = &key_p[num_parts * 3 + 4];
                }

                big_frm_diff = *key_p - *prev_p;
                small_frm_diff = frame - *prev_p;

                prev_p++;
                key_p++;

                if (big_frm_diff == 0)
                {
                    z = key_p[5];
                }
                else
                {
                    z = prev_p[5] + (key_p[5] - prev_p[5]) * small_frm_diff / big_frm_diff;
                }
                *z_p++ = z;
            }

            key_p = animation_p;
            keys = *key_p++;
            for (i = 0; i < keys; i++)
            {
                key_p[6] = 0;
                key_p = &key_p[num_parts * 3 + 4];
            }
        }

        break;
    case 6:
        {
            int frame;
            int keys;
            int small_frm_diff;
            int big_frm_diff;
            int *long_key_p;
            int *long_prev_p;
            int pz;

            animation_p++;
            for (frame = 0; frame < number_of_frames; frame++)
            {
                long_key_p = (int *) animation_p;
                keys = *long_key_p++;
                long_prev_p = long_key_p;

                for (i = 0; i < keys - 1; i++)
                {
                    if (*long_key_p >= frame)
                    {
                        break;
                    }
                    long_prev_p = long_key_p;
                    long_key_p = &long_key_p[num_parts + 2];
                }

                big_frm_diff = *long_key_p - *long_prev_p;
                small_frm_diff = frame - *long_prev_p;

                long_prev_p++;
                long_key_p++;

                if (big_frm_diff == 0)
                {
                    t = long_key_p[1];
                    UNPACK_PLACE(t, x, y, z);
                }
                else
                {
                    t = long_key_p[1];
                    UNPACK_PLACE(t, x, y, z);
                    t = long_prev_p[1];
                    UNPACK_PLACE(t, x, y, pz);
                    z = pz + (z - pz) * small_frm_diff / big_frm_diff;
                }
                *z_p++ = z;
            }

            long_key_p = (int *) animation_p;
            keys = *long_key_p++;
            long_key_p++;
            for (i = 0; i < keys; i++)
            {
                t = long_key_p[1];
                UNPACK_PLACE(t, x, y, z);
                long_key_p[1] = func_00181968(x, y, 0);
                long_key_p += num_parts + 2;
            }
        }

        break;
    }
}

/*
================
func_001882E8

Takes the movement in z out of an animation, see func_00187ED8. anim is one of three characters; it changes the animation at the same place among
those of the model ch. Nothing calls it
================
*/
void func_001882E8(int anim, int *z_p, int maxf, int ch)    // anim, z_p, ch: our names
{
    int i;            // our name
    int index;
    int animation;    // our name
    int offset;       // our name

    index = 100000;
    animation = abs_to_rel_anim[anim];

    // The character whose animations begin nearest in front of it
    for (i = 0; i < 3; i++)
    {
        if (model_info[i].first_animation_index == -1)
        {
            continue;
        }
        offset = animation - model_info[i].first_animation_index;
        if (offset >= 0 && offset < index)
        {
            index = offset;
        }
    }
    ASSERT(index != 100000, 3691);

    func_00187ED8(index + model_info[ch].first_animation_index, z_p, maxf);
}
