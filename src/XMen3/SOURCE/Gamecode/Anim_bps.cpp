// Anim_bps.cpp -- what black Psylocke does beside the common animations: a test that takes parts of her model away

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

int gTest_face = 1;

/*
================
BPsylocAnimControl

Is called every frame while an animation of black Psylocke's own runs. Shows the parts 25 to 119 of the model, or hides them when gTest_face is 0;
nothing in the release sets it
================
*/
void BPsylocAnimControl(G_Object_Type *object_p, int i)
{
    int ii;

    if (gTest_face == 0)
    {
        for (ii = 25; ii < 120; ii++)
        {
            tgtDisable_Sub_Object((tgt_Object_Type *) object_p, ii);
        }
    }
    else
    {
        for (ii = 25; ii < 120; ii++)
        {
            tgtEnable_Sub_Object((tgt_Object_Type *) object_p, ii);
        }
    }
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
