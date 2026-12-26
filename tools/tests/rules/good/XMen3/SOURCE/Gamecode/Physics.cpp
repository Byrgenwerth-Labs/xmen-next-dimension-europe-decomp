// Physics.cpp -- the objects of the arena that can move and break
// Example for tools/rules.c: nothing here breaks a rule. The body is made up, only names and types are the game's

#include "types.h"
#include "functions.h"
#include "globals.h"

/*
================
GamePhysic::ShouldObjectBreak

A bit field turns into an int by itself, so a cast to its own type says something
================
*/
bool GamePhysic::ShouldObjectBreak(PHYSIC_INFO *pPhysicInfo, G_Object_Type *pPlayer, float fVelocity)
{
    if (!pPlayer || (void *) this == NULL) {
        return false;
    }
    return (unsigned int) pPhysicInfo->iBitFlgs.bitMovable < 1 && GetMaterialDensity((int) fVelocity) > 0.5f;
}
