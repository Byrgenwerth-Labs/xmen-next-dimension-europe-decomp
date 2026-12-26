// anim_pyr.cpp -- what Pyro does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
PyroAnimControl

Is called every frame while an animation of Pyro's own runs. There is nothing to do
================
*/
void PyroAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
PyroEndAnimControl

Is called when an animation of Pyro's own has run out
================
*/
void PyroEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
