// anim_blo.cpp -- what the Blob does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
BlobAnimControl

Is called every frame while an animation of the Blob's own runs. There is nothing to do
================
*/
void BlobAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
BlobEndAnimControl

Is called when an animation of the Blob's own has run out
================
*/
void BlobEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
