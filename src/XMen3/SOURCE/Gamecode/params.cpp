// params.cpp -- the parameters of a game, and what the player has unlocked

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "sixty.h"
#include "header_inline.h"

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
func_00164EF8

Takes a mask like its neighbours and does nothing with it. Nothing calls it
================
*/
void func_00164EF8(int unlock_f)
{
}

/*
================
func_00164F20

Bit 0 of the mask is the second set of costumes, for all characters at once
================
*/
void func_00164F20(int unlock_f)
{
    params2.unknown_98 |= unlock_f;
}

/*
================
func_00164F60

Bit n of the mask is the third costume of the character with number n
================
*/
void func_00164F60(int unlock_f)
{
    params2.unknown_9C |= unlock_f;
}

/*
================
UnLockSkin

Bit n of the mask is the fourth costume of the character with number n
================
*/
void UnLockSkin(int unlock_f)
{
    params2.unlockedSkin |= unlock_f;
}
