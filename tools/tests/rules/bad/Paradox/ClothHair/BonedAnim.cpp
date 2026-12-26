// BonedAnim.cpp -- examples for tools/rules.c: planted violations in an unoptimised file, where the compiler leaves nothing out. Each marked line must
// be reported, and nothing else

#include "types.h"
#include "functions.h"
#include "globals.h"

int cloak_vert_widest;    //! R2 match
extern "C" int no_such_function(int a);    //! R25

/*
================
tgtSet_Deflectors

What leaves no code can't be shown here either
================
*/
void tgtSet_Deflectors(int character, int deflector_type, tDeflector *deflector)
{
    int spare;    //! R17 match
    const tDeflector *pCopy = deflector;    //! R20, R7

    character;    //! R17 match
    {    //! R17 match
    }
    {    //! R17
        gDeflectors_p[character][deflector_type] = (tDeflector *) pCopy;
    }
    if (0) {    //! R17 match
        character = 1;
    }
    if (deflector_type) {
        ;    //! R17 match
    }
    *(volatile int *) 0x1000A000 = character;    //! R11
    return;
    character = 2;    //! R17 match
}

/*
================
tgtSet_Cloth_Params

One static that the original doesn't have
================
*/
static void tgtSet_Cloth_Params(int character, int cloth_type, CLOTH_HAIR *cloth_param_p)    //! R25
{
    static int calls = 0;    //! R7

    calls++;
    gCloth_Params[character][cloth_type] = cloth_param_p;
}
