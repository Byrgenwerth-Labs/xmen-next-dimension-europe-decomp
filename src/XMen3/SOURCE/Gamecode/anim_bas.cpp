// anim_bas.cpp -- what Bastion does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
BastionAnimControl

Is called every frame while an animation of Bastion's own runs. There is nothing to do
================
*/
void BastionAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
BastionEndAnimControl

Is called when an animation of Bastion's own has run out
================
*/
void BastionEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
