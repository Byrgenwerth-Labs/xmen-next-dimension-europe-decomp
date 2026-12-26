// params.cpp -- the parameters of a game, and what the player has unlocked

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

param_tag params2;

/*
================
UnLockChar

Bit n of the mask is the character with number n
================
*/
void UnLockChar(int unlock_f)
{
    params2.unlockedChar |= unlock_f;
}

/*
================
UnLockMap
================
*/
void UnLockMap(int unlock_f)
{
    params2.unlockedMap |= unlock_f;
}

/*
================
UnLockSkin

A skin is an outfit of the characters
================
*/
void UnLockSkin(int unlock_f)
{
    params2.unlockedSkin |= unlock_f;
}
