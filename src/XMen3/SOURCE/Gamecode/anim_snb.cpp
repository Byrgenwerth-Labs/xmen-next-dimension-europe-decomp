// anim_snb.cpp -- what Sentinel B does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
SentinBAnimControl

Is called every frame while an animation of Sentinel B's own runs. There is nothing to do
================
*/
void SentinBAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
SentinBEndAnimControl

Is called when an animation of Sentinel B's own has run out
================
*/
void SentinBEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
