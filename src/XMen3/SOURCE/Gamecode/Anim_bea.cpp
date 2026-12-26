// Anim_bea.cpp -- what Beast does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
BeastAnimControl

Is called every frame while an animation of Beast's own runs. There is nothing to do
================
*/
void BeastAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
BeastEndAnimControl

Is called when an animation of Beast's own has run out
================
*/
void BeastEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
