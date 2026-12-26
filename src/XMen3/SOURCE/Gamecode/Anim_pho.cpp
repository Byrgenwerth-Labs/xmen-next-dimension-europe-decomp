// Anim_pho.cpp -- what Phoenix does beside the common animations: nothing special

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
PhoenixAnimControl

Is called every frame while an animation of Phoenix's own runs. There is nothing to do
================
*/
void PhoenixAnimControl(G_Object_Type *object_p, int i)
{
}

/*
================
PhoenixEndAnimControl

Is called when an animation of Phoenix's own has run out
================
*/
void PhoenixEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}

// The cloak stays this far away from the middle of these parts of the body
_deflector cloak_subset_phoenix[16] = {
    { 31, 50.0f },
    { 0, 140.0f },
    { 31, 100.0f },
    { 30, 100.0f },
    { 29, 80.0f },
    { 4, 80.0f },
    { 85, 80.0f },
    { 2, 100.0f },
    { 1, 100.0f },
    { 5, 50.0f },
    { 86, 50.0f },
    { 6, 50.0f },
    { 87, 50.0f },
    { 8, 70.0f },
    { 89, 70.0f },
    { -1, 0.0f }
};
