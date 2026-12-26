// ps2model.h -- what happens when a model and the list of an arena's lights are made, and when the list ends

#ifndef PS2MODEL_H
#define PS2MODEL_H

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
MODEL_STRUCT::MODEL_STRUCT

Does nothing, but the program calls it for every model at the start
================
*/
inline MODEL_STRUCT::MODEL_STRUCT()
{
}

/*
================
ARENA_LIGHT_DEFS::ARENA_LIGHT_DEFS

No lights yet
================
*/
inline ARENA_LIGHT_DEFS::ARENA_LIGHT_DEFS()
{
    globalLightType = numDirectionals = numSpots = numOmnis = 0;
}

/*
================
ARENA_LIGHT_DEFS::~ARENA_LIGHT_DEFS
================
*/
inline ARENA_LIGHT_DEFS::~ARENA_LIGHT_DEFS()
{
}

#endif
