// GameEvents.cpp -- the events of an arena
// Example for tools/rules.c: nothing here breaks a rule. objGS is used only in a macro with a function's name, and there that name is the function

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "graphlib.h"

/*
================
GameEvents_SetGSRotation

Gives an object the matrix in_matrix, turned by fRotSpeed around the axes that eEOFlags names, but without its translation. in_matrix is changed
meanwhile and has its translation again at the end
================
*/
void GameEvents_SetGSRotation(float (*in_matrix)[4], int iSubObjectID, float fRotSpeed, PMEVar_EventObjectFlags eEOFlags)
{
    GS_Object_Type objGS;
    pxMatrix44 matrix;
    pxMatrix44 rot_matrix;
    pxMatrix44 unit_matrix;
    pxVec4f pfTrans;
    pxVec4f zero_trans = { 0.0f };
    pxVec4f pfvRot2;

    if (eEOFlags.bitRotX) {
        pfvRot2[0] = fRotSpeed;
    } else {
        pfvRot2[0] = 0.0f;
    }
    if (eEOFlags.bitRotY) {
        pfvRot2[1] = fRotSpeed;
    } else {
        pfvRot2[1] = 0.0f;
    }
    if (eEOFlags.bitRotZ) {
        pfvRot2[2] = fRotSpeed;
    } else {
        pfvRot2[2] = 0.0f;
    }
    pfvRot2[3] = 1.0f;

    pxMath_UnitMatrix(unit_matrix);
    pxMath_RotMatrix(rot_matrix, unit_matrix, pfvRot2);

    pxMath_GetTranslation(pfTrans, in_matrix);

    pxMath_SetTranslation(in_matrix, zero_trans);

    pxMath_MulMatrix(matrix, in_matrix, rot_matrix);

    pxMath_SetTranslation(in_matrix, pfTrans);

    tgtSet_Sub_Object_Matrix(G_Objects, &matrix, iSubObjectID);

    tgtGet_Sub_Object_Position(G_Objects, &objGS, iSubObjectID, 0, 0, 0);
}
