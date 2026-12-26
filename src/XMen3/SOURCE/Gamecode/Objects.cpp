// Objects.cpp -- the sprites and small models of a level: handing them out, drawing them, freeing them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

/*
================
SetObjectInformation

Gives an object its place, x, y and z, and its model, and sets everything else to what a new object has. Counts on x, object and model for the next
one
================
*/
void SetObjectInformation(GS_Object_Type *object_p, int *model, int *object, int *x, int *y, int *z, int adjust)
{
    // the models before MAX_OBJECT belong to the arena and the players
    PX_ASSERT(*model>=MAX_OBJECT, 69);

    if (*object >= 250)
    {
        printf("Err MAX_SOBJECT %d \n", *object);
        *object = 249;
    }

    object_p->x = *x;
    object_p->y = *y;
    object_p->z = *z;

    object_p->x_scn = *x;
    object_p->y_scn = *y;

    object_p->yr = 0.0f;
    object_p->xr = 0.0f;
    object_p->zr = 0.0f;

    object_p->flipped_f = 0;

    object_p->xs = 1.0f;
    object_p->ys = 1.0f;
    object_p->zs = 1.0f;

    object_p->model_number = *model;
    object_p->sort_adjust = adjust;

    Set_Sprite_RGB_Object(object_p, 128, 128, 128);

    object_p->end_if_hit_f = 0;

    *x += 256;
    *object += 1;
    *model += 1;

    object_p->hidden_f = 0;

    object_p->red = 128;
    object_p->green = 128;
    object_p->blue = 128;

    object_p->arena_sub_obj_f = 0;
    object_p->arena_sub_obj_num = 0;
    object_p->UpdateRoutine = NULL;
    object_p->stable_f = 0;
    object_p->pinned_f = 0;
    object_p->grounded_f = 0;

    object_p->pEffect = NULL;
    object_p->pHitEffect = NULL;
}

/*
================
GetAvailableObject

A new object at the origin. NULL when all are in use
================
*/
GS_Object_Type *GetAvailableObject()
{
    int temp;
    int tmodel = 5, tobject = 0, tx = 0, ty = 0, tz = 0;
    GS_Object_Type *object_p;
    static int neededReset = 0;                 // nothing uses these two in the release
    static int oldLoop = 0;

    object_p = (GS_Object_Type *) Array_GetNewMember(&New_GS_Objects, 0, NULL, 0);
    if (!object_p)
    {
        if (G_Message_Level >= 4)
        {
            printf("No free objects available !!!!\n");
        }

        PX_ASSERT(1==0, 159);
    }
    else
    {
        temp = (char *) object_p - (char *) New_GS_Objects.header.mem_ptr;
        temp /= New_GS_Objects.header.size;

        object_p->object_number = temp + 5;

        SetObjectInformation(object_p, &tmodel, &tobject, &tx, &ty, &tz, 0);
    }
    return object_p;
}

/*
================
FreeAllObjects

Marks all objects as free. The array manager removes them from the list later
================
*/
void FreeAllObjects()
{
    GS_Object_Type *sobject_p;

    sobject_p = (GS_Object_Type *) New_GS_Objects.header.used;

    while (sobject_p)
    {
        sobject_p->header.free = 1;
        sobject_p = (GS_Object_Type *) sobject_p->header.next;
    }
}

/*
================
Draw_All_GSObjects
================
*/
void Draw_All_GSObjects()
{
    GS_Object_Type *pList;

    pList = (GS_Object_Type *) New_GS_Objects.header.used;

    while (pList)
    {
        if (!pList->hidden_f)
        {
            tgtDraw_Object((tgt_Object_Type *) pList);
        }

        pList = (GS_Object_Type *) pList->header.next;
    }
}

/*
================
Update_All_GSObjects

Calls the routine of each object that has one
================
*/
void Update_All_GSObjects()
{
    GS_Object_Type *pList;

    pList = (GS_Object_Type *) New_GS_Objects.header.used;

    while (pList)
    {
        if (pList->UpdateRoutine)
        {
            pList->UpdateRoutine(pList);
        }

        pList = (GS_Object_Type *) pList->header.next;
    }
}

/*
================
GS_Object_Destructor

The array manager calls it when an object goes. Destroys the particle generators that are still tied to the object
================
*/
void GS_Object_Destructor(void *pData)
{
    CParticleGenerator *pGen;

    ((GS_Object_Type *) pData)->pLinkmain = NULL;

    pGen = Particle_Find_Generator((G_Object_Type *) pData);

    while (pGen)
    {
        Particle_Destroy_Generator(pGen);
        pGen = Particle_Find_Generator((G_Object_Type *) pData);
    }
}
