// anim_jug.cpp -- what the Juggernaut does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
JuggernAnimControl

Is called every frame while an animation of the Juggernaut's own runs. There is nothing to do
================
*/
void JuggernAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
JuggernEndAnimControl

Is called when an animation of the Juggernaut's own has run out
================
*/
void JuggernEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
