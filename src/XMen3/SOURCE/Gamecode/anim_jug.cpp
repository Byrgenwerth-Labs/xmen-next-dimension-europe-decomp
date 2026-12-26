// anim_jug.cpp -- what the Juggernaut does beside the common animations: two parts of his body are held still

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
JuggernAnimControl

Is called every frame while an animation of the Juggernaut's own runs. Two parts of his body are locked: the animation doesn't move them
================
*/
void JuggernAnimControl(G_Object_Type *object_p, int i)
{
    if (object_p->character_type == 13)
    {
        tgtLock_Sub_Object((tgt_Object_Type *) object_p, 4);
        tgtLock_Sub_Object((tgt_Object_Type *) object_p, 6);
    }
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
