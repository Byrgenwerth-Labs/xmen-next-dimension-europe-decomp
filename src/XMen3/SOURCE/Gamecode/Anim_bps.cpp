// Anim_bps.cpp -- what black Psylocke does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

int gTest_face = 1;             // nothing reads it

/*
================
BPsylocAnimControl

Is called every frame while an animation of black Psylocke's own runs. There is nothing to do
================
*/
void BPsylocAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
BPsylocEndAnimControl

Is called when an animation of black Psylocke's own has run out
================
*/
void BPsylocEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
