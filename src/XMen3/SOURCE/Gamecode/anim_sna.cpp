// anim_sna.cpp -- what Sentinel A does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
SentinAAnimControl

Is called every frame while an animation of Sentinel A's own runs. There is nothing to do
================
*/
void SentinAAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
SentinAEndAnimControl

Is called when an animation of Sentinel A's own has run out
================
*/
void SentinAEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
