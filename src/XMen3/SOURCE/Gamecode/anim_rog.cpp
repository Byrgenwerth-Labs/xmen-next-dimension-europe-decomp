// anim_rog.cpp -- what Rogue does beside the common animations: she uses the powers that she has stolen

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

// The animation in which she uses the power of the opponent, by the opponent's character_type. For the bosses and herself it is one of her own
int Rogue_Steal_List[25] = {
    ROGUE_KCY_MISC_ANIM, ROGUE_KWO_MISC_ANIM, ROGUE_KGA_MISC_ANIM, ROGUE_KST_MISC_ANIM, ROGUE_KBE_MISC_ANIM, ROGUE_KPH_MISC_ANIM,
    ROGUE_KTO_MISC_ANIM, ROGUE_KM1_MISC_ANIM, ROGUE_KSA_MISC_ANIM, ROGUE_KMA_MISC_ANIM, ROGUE_KN1_MISC_ANIM, ROGUE_G01_A0_S_ANIM,
    ROGUE_KFO_MISC_ANIM, ROGUE_KJU_MISC_ANIM, ROGUE_KPA_MISC_ANIM, ROGUE_KHA_MISC_ANIM, ROGUE_G01_A0_S_ANIM, ROGUE_KP1_MISC_ANIM,
    ROGUE_KBI_MISC_ANIM, ROGUE_KDP_MISC_ANIM, ROGUE_G01_A0_S_ANIM, ROGUE_G01_A0_S_ANIM, ROGUE_G01_A0_S_ANIM, ROGUE_KBL_MISC_ANIM,
    ROGUE_G01_A0_S_ANIM
};

/*
================
RogueAnimControl

Is called every frame while an animation of Rogue's own runs. With Nightcrawler's power she vanishes and comes back at the opponent, as he does
================
*/
void RogueAnimControl(G_Object_Type *object_p, int i)
{
    int anim;
    int frame;

    anim = object_p->animation_info.current_animation;
    frame = object_p->animation_info.frame;
    switch (anim)
    {
    case ROGUE_KN1_MISC_ANIM:
        g_Bamf[i].sHeight = 0;
        Nightcrawler_Bamf(object_p, anim, frame);
        break;
    default:
        break;
    }
}

/*
================
RogueEndAnimControl

Is called when an animation of Rogue's own has run out
================
*/
void RogueEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}

/*
================
Check_Rogue_Steal

Returns the animation that Rogue plays in place of iAnim. ROGUE_KCY_MISC_ANIM stands for the use of a stolen power: it becomes the one for this
opponent if she has stolen one, otherwise the attack that steals it. All other animations, and those of the other fighters, stay
================
*/
int Check_Rogue_Steal(G_Object_Type *pObject, int iAnim)
{
    G_Object_Type *pOpp;

    if (pObject->character_type != 11)
    {
        return iAnim;
    }

    pOpp = &G_Objects[pObject->last_nearest_player + 1];
    if (iAnim == ROGUE_KCY_MISC_ANIM)
    {
        if (pObject->bRogue_Steal_f == true)
        {
            iAnim = Rogue_Steal_List[pOpp->character_type];
        }
        else
        {
            iAnim = ROGUE_G00_A0_S_ANIM;
        }
    }
    return iAnim;
}
