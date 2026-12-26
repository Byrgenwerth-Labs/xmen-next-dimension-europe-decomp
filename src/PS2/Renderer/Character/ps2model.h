// ps2model.h -- making and ending the list of an arena's lights

#ifndef PS2MODEL_H
#define PS2MODEL_H

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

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
