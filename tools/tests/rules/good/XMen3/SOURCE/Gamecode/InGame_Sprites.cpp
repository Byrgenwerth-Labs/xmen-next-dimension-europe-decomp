// InGame_Sprites.cpp -- the sprites of the menu in a fight
// Example for tools/rules.c: this file has a version of its own of a struct, which the debug info shows, so it declares it

#include "types.h"
#include "functions.h"
#include "globals.h"

struct FE_TEXTURE_INFO {
    int name;
    int type;
};

/*
================
HideInGameSprite
================
*/
void HideInGameSprite(int iSprIdx)
{
    GS_Object_Type *sobject_p;

    sobject_p = widescreen_list[iSprIdx].sobject_p;
    if (sobject_p) {
        sobject_p->hidden_f = 1;
    }
}
