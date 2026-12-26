// Anim_toa.cpp -- what Toad does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
ToadAnimControl

Is called every frame while an animation of Toad's own runs. There is nothing to do
================
*/
void ToadAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
ToadEndAnimControl

Is called when an animation of Toad's own has run out
================
*/
void ToadEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
