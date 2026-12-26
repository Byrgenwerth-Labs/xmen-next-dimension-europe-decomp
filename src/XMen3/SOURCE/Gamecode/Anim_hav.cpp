// Anim_hav.cpp -- what Havok does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
HavokAnimControl

Is called every frame while an animation of Havok's own runs. There is nothing to do
================
*/
void HavokAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
HavokEndAnimControl

Is called when an animation of Havok's own has run out
================
*/
void HavokEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
