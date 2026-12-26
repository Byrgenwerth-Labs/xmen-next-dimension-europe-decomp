// anim_bis.cpp -- what Bishop does beside the common animations: he takes in the opponent's hits as a charge for his own attack

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

// How much a blocked attack, one that hits and the taunt add to the charge; the greatest charge. The first number is for an attack with a
// projectile, the second one and a bare hand or foot the third
BISHOP_CHARGE g_Bis_Charge = { { 10, 15, 5 }, { 20, 30, 10 }, 40, 240, { 0 }, { 0 }, { 0 } };

// His attack at each level of the charge
int pBis_Charge_Lookup[4] = { BISHOP_L00_SPCL_ANIM, BISHOP_L01_SPCL_ANIM, BISHOP_L02_SPCL_ANIM, BISHOP_L03_SPCL_ANIM };

/*
================
BishopAnimControl

Is called every frame while an animation of Bishop's own runs. While he attacks with his charge, it stays empty: what he blocks and hits meanwhile
doesn't count
================
*/
void BishopAnimControl(G_Object_Type *object_p, int i)
{
    switch (object_p->animation_info.current_animation)
    {
    case BISHOP_L01_SPCL_ANIM:
    case BISHOP_L02_SPCL_ANIM:
    case BISHOP_L03_SPCL_ANIM:
        g_Bis_Charge.iCharge[object_p->object_number - 1] = 0;
        g_Bis_Charge.iLevel[object_p->object_number - 1] = 0;
        break;
    }
}

/*
================
BishopEndAnimControl

Is called when an animation of Bishop's own has run out. A taunt that he could finish charges him
================
*/
void BishopEndAnimControl(G_Object_Type *object_p, int i)
{
    if (object_p->animation_info.current_animation == BISHOP_Q00_TANT_ANIM)
    {
        Update_Bishop_Charge(object_p, BIS_TAUNT, 0);
    }

    default_end_anim(i, object_p);
}

/*
================
Update_Bishop_Charge

Adds to the charge of pObject: iType says why, and iAttack_Part which part of the opponent hit or was blocked. From a third, two thirds and all of the
greatest charge on it has level 1, 2 and 3, and the display shows each new level. Do_Hits calls it for every fighter that is hit, so the number counts
for all, though only Bishop uses it
================
*/
void Update_Bishop_Charge(G_Object_Type *pObject, enBIS_CHARGE_TYPE iType, int iAttack_Part)
{
    int iPlayer;
    int iAttack_Type;
    G_Object_Type *pOpp;

    iPlayer = pObject->object_number - 1;
    pOpp = &G_Objects[pObject->last_nearest_player + 1];

    if (iAttack_Part == 16)
    {
        iAttack_Type = 0;
    }
    else if (iAttack_Part == 17 && g_Sort_Weapon_Part2[pOpp->character_type] == 2)
    {
        iAttack_Type = 1;
    }
    else
    {
        iAttack_Type = 2;
    }

    switch (iType)
    {
    case BIS_BLOCK:
        g_Bis_Charge.iCharge[iPlayer] += g_Bis_Charge.iBlock[iAttack_Type];
        break;
    case BIS_HIT:
        g_Bis_Charge.iCharge[iPlayer] += g_Bis_Charge.iHit[iAttack_Type];
        break;
    case BIS_TAUNT:
        g_Bis_Charge.iCharge[iPlayer] += g_Bis_Charge.iTaunt;
        break;
    }

    if (g_Bis_Charge.iCharge[iPlayer] > g_Bis_Charge.iMax_Charge)
    {
        g_Bis_Charge.iCharge[iPlayer] = g_Bis_Charge.iMax_Charge;
    }

    g_Bis_Charge.iLast_Level[iPlayer] = g_Bis_Charge.iLevel[iPlayer];

    g_Bis_Charge.iLevel[iPlayer] = 0;
    if (g_Bis_Charge.iCharge[iPlayer] >= g_Bis_Charge.iMax_Charge / 3)
    {
        g_Bis_Charge.iLevel[iPlayer] = 1;
    }
    if (g_Bis_Charge.iCharge[iPlayer] >= g_Bis_Charge.iMax_Charge * 2 / 3)
    {
        g_Bis_Charge.iLevel[iPlayer] = 2;
    }
    if (g_Bis_Charge.iCharge[iPlayer] >= g_Bis_Charge.iMax_Charge)
    {
        g_Bis_Charge.iLevel[iPlayer] = 3;
    }

    if (g_Bis_Charge.iLevel[iPlayer] != g_Bis_Charge.iLast_Level[iPlayer] && g_Bis_Charge.iLevel[iPlayer])
    {
        Start_Bishop_Charge_Display(iPlayer, g_Bis_Charge.iLevel[iPlayer]);
    }
}

/*
================
Swap_Bishop_Charge_Attack

Returns the animation that Bishop plays in place of iAnim. For BISHOP_L00_SPCL_ANIM that is the attack of the level his charge has reached, and the
charge is spent. All other animations, and those of the other fighters, stay
================
*/
int Swap_Bishop_Charge_Attack(G_Object_Type *pObject, int iAnim)
{
    int iPlayer;

    iPlayer = pObject->object_number - 1;

    if (pObject->character_type != 18)
    {
        return iAnim;
    }

    if (iAnim == BISHOP_L00_SPCL_ANIM)
    {
        iAnim = pBis_Charge_Lookup[g_Bis_Charge.iLevel[iPlayer]];
        g_Bis_Charge.iCharge[iPlayer] = 0;
    }
    return iAnim;
}
