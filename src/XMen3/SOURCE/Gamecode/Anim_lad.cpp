// Anim_lad.cpp -- what Lady Deathstrike does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
LadyDeaAnimControl

Is called every frame while an animation of Lady Deathstrike's own runs. There is nothing to do
================
*/
void LadyDeaAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
LadyDeaEndAnimControl

Is called when an animation of Lady Deathstrike's own has run out
================
*/
void LadyDeaEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
