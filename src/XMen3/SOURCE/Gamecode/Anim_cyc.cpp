// Anim_cyc.cpp -- what Cyclops does beside the common animations: part 116 of his model stays hidden

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

int gTest_Hand_frame;
int gTest_Hand_on;
int gTest_Head;

/*
================
CyclopsAnimControl

Is called every frame while an animation of Cyclops's own runs. Hides part 116 of the model, unless another fighter plays the animation
================
*/
void CyclopsAnimControl(G_Object_Type *object_p, int i)
{
    if (object_p->character_type == 0)
    {
        Hidden_Pieces[object_p->object_number][116] = 1;
    }
}

/*
================
CyclopsEndAnimControl

Is called when an animation of Cyclops's own has run out
================
*/
void CyclopsEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
