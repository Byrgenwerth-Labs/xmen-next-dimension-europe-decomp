// Anim_wol.cpp -- what Wolverine does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
WolveriAnimControl

Is called every frame while an animation of Wolverine's own runs. There is nothing to do
================
*/
void WolveriAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
WolveriEndAnimControl

Is called when an animation of Wolverine's own has run out
================
*/
void WolveriEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
