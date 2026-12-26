// Anim_pho.cpp -- what Phoenix does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
PhoenixAnimControl

Is called every frame while an animation of Phoenix's own runs. There is nothing to do
================
*/
void PhoenixAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
PhoenixEndAnimControl

Is called when an animation of Phoenix's own has run out
================
*/
void PhoenixEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
