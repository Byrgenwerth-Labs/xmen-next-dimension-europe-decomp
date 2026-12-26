// BonedAnim.cpp -- hair and cloaks that follow the bones
// Example for tools/rules.c: nothing here breaks a rule. The bodies are made up, only names and types are the game's

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

int pjjVec4f::count = 0;
_CloakLoad gCloakLoad;

/*
================
pjjVec4f::pjjVec4f
================
*/
pjjVec4f::pjjVec4f(pxVec4f *vec)
{
    inst[0] = (*vec)[0];
    inst[1] = (*vec)[1];
    pjjVec4f::count++;
    happy();
}

/*
================
pjjVec4f::operator[]
================
*/
float &pjjVec4f::operator[](int i)
{
    return inst[i];
}

/*
================
mytest_func
================
*/
void mytest_func(pjjVec4f parm)
{
    printf("%f %f\n", parm[0], (float) (int) parm[1]);
}

/*
================
cloak_verts_priority_cmp

For qsort: the higher vertex first
================
*/
int cloak_verts_priority_cmp(const void *p1, const void *p2)
{
    const cloak_vert_type *pa = (const cloak_vert_type *) p1;
    const cloak_vert_type *pb;

    pb = (const cloak_vert_type *) p2;
    if (pa == pb) {
        return 0;
    }
    return memcmp(pa, pb, sizeof(*pa)) < 0 ? -1 : 1;
}

/*
================
tgtResetHairAndCloth
================
*/
void tgtResetHairAndCloth()
{
    for (int ii = 0; ii < 2; ii++) {
        gCloth_Params[ii][0] = NULL;
        gCloth_Params[ii][1] = gCloth_Params[ii][0];
    }
    for (int ii = 0; ii < 10; ii++) {
        ;
    }
}
