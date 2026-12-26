// newcharacter.cpp -- hits by the sprites that a character throws, and what the test for hits needs to know about the parts of a body

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

static int g_nPartIterator = 0;

/*
================
NewChar_Is_Hit_Effect

Looks for a thrown object that does damage and has touched the opponent. The attacker then takes the hit from the triggers of the object's animation.
Returns 0 for any part but the last one, which stands for the thrown objects; 1 when none has hit, 2 when one has
================
*/
int NewChar_Is_Hit_Effect(G_Object_Type *attacker_p, G_Object_Type *opponent_p, int attacking_part, int defending_part)
{
    PHYSICS_MODEL *pPM;
    char *p1;
    char *p2;
    int hasHit;

    hasHit = 1;

    if (attacking_part != 16)
    {
        return 0;
    }
    pPM = g_pPMActive;

    while (pPM)
    {
        if (!pPM->bitFlgs.iBitPaused
                && ((pPM->bitFlgs.iBitHitChar1 && opponent_p->object_number == 1) || (pPM->bitFlgs.iBitHitChar2 && opponent_p->object_number == 2))
                && pPM->iAnimID != -1 && pPM->bitFlgs.iBitDoesDamage && !pPM->bitFlgs.iBitDestroy)
        {
            attack_part.x = pPM->vecCollPos[0];
            attack_part.y = pPM->vecCollPos[1];
            attack_part.z = pPM->vecCollPos[2];
            g_hit_part = defending_part;
            p1 = (char *) attacker_p->gen_distance;
            p2 = (char *) &attacker_p->gen_end;
            memset(p1, 0, p2 - p1);
            Scan_Triggers_To_Frame(attacker_p, pPM->iAnimID, -1, Get_Number_Of_Frames(pPM->iAnimID));

            attacker_p->last_attack_anim = pPM->iAnimID;
            attacker_p->last_attack_type = 1;
            pPM->bitFlgs.iBitDoesDamage = 0;

            hasHit = 2;
        }

        pPM = pPM->pNext;
    }
    return hasHit;
}

/*
================
New_Char_Reset_Part_Itr

Starts New_Char_Get_Next_Part again
================
*/
void New_Char_Reset_Part_Itr()
{
    g_nPartIterator = 0;
}

/*
================
New_Char_Get_Next_Part

The numbers 0 to 15, one with each call, then -1: all parts of a body, for the test for hits
================
*/
int New_Char_Get_Next_Part()
{
    if (g_nPartIterator == 16)
    {
        return -1;
    }

    return g_nPartIterator++;
}

/*
================
New_Char_Get_Tolerance

How near an attack has to come to hit the player `target`, in x, y and z. The range depends on who attacks, and is another one while the target
recoils
================
*/
void New_Char_Get_Tolerance(int target, float *tolerance)
{
    G_Object_Type *opponent_p;

    opponent_p = &G_Objects[target + 1];

    tolerance[1] = 300.0f;

    if (opponent_p->current_move == RECOIL_MOVE)
    {
        tolerance[0] = hit_range_recoil[G_Objects[(target + 1) ^ 3].character_type];
    }
    else
    {
        tolerance[0] = hit_range[G_Objects[(target + 1) ^ 3].character_type];
    }

    tolerance[2] = tolerance[0];
}

/*
================
New_Char_Get_Part_Position

Where a part of the player `target` is
================
*/
void New_Char_Get_Part_Position(int target, int part, float *position)
{
    position[0] = Spheres[target][part].x;
    position[1] = Spheres[target][part].y;
    position[2] = Spheres[target][part].z;
    position[3] = 1.0f;
}
