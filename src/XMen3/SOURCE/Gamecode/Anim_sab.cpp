// Anim_sab.cpp -- what Sabretooth does beside the common animations: he turns dark when he is powered up

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
SabretoAnimControl

Is called every frame while an animation of Sabretooth's own runs. While he is powered up, the ambient light on him is black
================
*/
void SabretoAnimControl(G_Object_Type *object_p, int i)
{
    static int torso_scale;     // nothing uses it

    if (object_p->powered_up_count)
    {
        G_Lights[i + 1].ra = 0;
        G_Lights[i + 1].ga = 0;
        G_Lights[i + 1].ba = 0;
    }
}

/*
================
SabretoEndAnimControl

Is called when an animation of Sabretooth's own has run out
================
*/
void SabretoEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
