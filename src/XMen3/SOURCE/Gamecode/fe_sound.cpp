// fe_sound.cpp -- the sounds of the menus

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
IsFrontEndSoundPlaying

Always says yes. The sound isn't looked at, and nothing in the game calls this
================
*/
bool IsFrontEndSoundPlaying(int theSoundNum)
{
    return true;
}
