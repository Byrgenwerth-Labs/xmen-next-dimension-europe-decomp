// Anim_sto.cpp -- what Storm does beside the common animations, and the balls that keep her cloak off her body

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
StormAnimControl

Is called every frame while an animation of Storm's own runs. There is nothing to do
================
*/
void StormAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
StormEndAnimControl

Is called when an animation of Storm's own has run out
================
*/
void StormEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}

// The cloak stays this far away from the middle of these parts of the body
_deflector cloak_subset_storm[16] = {
    { 5, 50.0f },
    { 0, 140.0f },
    { 5, 100.0f },
    { 4, 100.0f },
    { 3, 100.0f },
    { 24, 100.0f },
    { 79, 100.0f },
    { 2, 120.0f },
    { 1, 120.0f },
    { 25, 110.0f },
    { 82, 110.0f },
    { 26, 120.0f },
    { 83, 120.0f },
    { 28, 130.0f },
    { 85, 130.0f },
    { -1, 0.0f }
};
