// SubObjs.cpp -- the parts of a model: whether the game may animate them, and the boxes around them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../PxDebug.h"

static BOUNDS_TYPE *GetModelBoundsPtr(MODEL_TYPE *model_p, int sub_num);

/*
================
PxAnim_Lock_Sub_Object

Turns the animation of a part off: its animations n become -2 - n, which is less than -1, the value of a part that has none
================
*/
void PxAnim_Lock_Sub_Object(tgt_Object_Type *object_p, int sub_num)
{
    MODEL_TYPE *model_p;

    model_p = &model_info[object_p->object_number];

    if (model_p->animation_usage_p[0][sub_num] >= 0)
    {
        model_p->animation_usage_p[0][sub_num] = -2 - model_p->animation_usage_p[0][sub_num];
        model_p->animation_usage_flipped_p[0][sub_num] = -2 - model_p->animation_usage_flipped_p[0][sub_num];

        model_p->animation_usage_p[1][sub_num] = -2 - model_p->animation_usage_p[1][sub_num];
        model_p->animation_usage_flipped_p[1][sub_num] = -2 - model_p->animation_usage_flipped_p[1][sub_num];
    }
}

/*
================
PxAnim_UnLock_Sub_Object

Turns it on again
================
*/
void PxAnim_UnLock_Sub_Object(tgt_Object_Type *object_p, int sub_num)
{
    MODEL_TYPE *model_p;

    model_p = &model_info[object_p->object_number];

    if (model_p->animation_usage_p[0][sub_num] < -1)
    {
        model_p->animation_usage_p[0][sub_num] = -2 - model_p->animation_usage_p[0][sub_num];
        model_p->animation_usage_flipped_p[0][sub_num] = -2 - model_p->animation_usage_flipped_p[0][sub_num];

        model_p->animation_usage_p[1][sub_num] = -2 - model_p->animation_usage_p[1][sub_num];
        model_p->animation_usage_flipped_p[1][sub_num] = -2 - model_p->animation_usage_flipped_p[1][sub_num];
    }
}

/*
================
PxAnim_Get_Sub_Object_Local_Bound

Copies the eight corners of the box around a part to bounds_p, four floats for each. Does nothing without an object, a place for them or a part
================
*/
void PxAnim_Get_Sub_Object_Local_Bound(tgt_Object_Type *object_p, float *bounds_p, int sub_num)
{
    int i;
    MODEL_TYPE *model_p;    // our name
    BOUNDS_TYPE *b;         // our name

    if (!object_p)
    {
        return;
    }
    if (!bounds_p)
    {
        return;
    }
    if (sub_num < 0)
    {
        return;
    }

    model_p = &model_info[object_p->object_number];
    b = GetModelBoundsPtr(model_p, sub_num);

    for (i = 0; i < 8; i++)
    {
        bounds_p[i * 4 + 0] = b->vecs[i][0];
        bounds_p[i * 4 + 1] = b->vecs[i][1];
        bounds_p[i * 4 + 2] = b->vecs[i][2];
        bounds_p[i * 4 + 3] = 1.0f;
    }
}

/*
================
GetModelBoundsPtr

The box around a part of a model
================
*/
static BOUNDS_TYPE *GetModelBoundsPtr(MODEL_TYPE *model_p, int sub_num)
{
    MODEL_SECTION_TYPE *section_p;    // our name

    section_p = &model_p->top_sections_p[sub_num];

    return &section_p->bounds;
}

/*
================
PxAnim_Get_Sub_Object_Volume

The volume of that box
================
*/
float PxAnim_Get_Sub_Object_Volume(tgt_Object_Type *object_p, int sub_num)
{
    MODEL_TYPE *model_p;
    MODEL_SECTION_TYPE *section_p;
    float volume;    // our name

    model_p = &model_info[object_p->object_number];
    section_p = &model_p->top_sections_p[sub_num];

    volume = (section_p->bounds.max_x - section_p->bounds.min_x) * (section_p->bounds.max_y - section_p->bounds.min_y) *
             (section_p->bounds.max_z - section_p->bounds.min_z);

    return volume;
}
