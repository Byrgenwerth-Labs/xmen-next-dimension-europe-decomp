// Anim_mag.cpp -- what Magneto does beside the common animations, and the balls that keep his cloak off his body

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
MagnetoAnimControl

Is called every frame while an animation of Magneto's own runs. Four parts of his model are seen in his intro only
================
*/
void MagnetoAnimControl(G_Object_Type *object_p, int i)
{
    if (object_p->character_type == 9)
    {
        switch (object_p->animation_info.current_animation)
        {
        case MAGNETO_T00_NTRO_ANIM:
            Hide_And_Unhide_Parts(object_p->object_number, -1, false);
            break;
        default:
            Hide_And_Unhide_Parts(object_p->object_number, -1, true);
            break;
        }
    }
}

/*
================
MagnetoEndAnimControl

Is called when an animation of Magneto's own has run out
================
*/
void MagnetoEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}

// The cloak stays this far away from the middle of these parts of the body
_deflector cloak_subset_magneto[10] = {
    { 0, 140.0f },
    { 2, 120.0f },
    { 1, 120.0f },
    { 101, 130.0f },
    { 109, 130.0f },
    { 103, 200.0f },
    { 110, 200.0f },
    { 106, 200.0f },
    { 111, 200.0f },
    { -1, 0.0f }
};
