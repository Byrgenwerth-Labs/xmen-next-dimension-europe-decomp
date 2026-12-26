// anim_dar.cpp -- what Dark Phoenix does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
DarkPhoAnimControl

Is called every frame while an animation of Dark Phoenix's own runs. There is nothing to do
================
*/
void DarkPhoAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
DarkPhoEndAnimControl

Is called when an animation of Dark Phoenix's own has run out
================
*/
void DarkPhoEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
