// Anim_for.cpp -- what Forge does beside the common animations: his weapon changes hands when he is mirrored, and his super stance

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

_FORGE_SUPER_STANCE Super_Stance[2] = {
    { 360, 72, 96, 68, 0.8f, 360, { 0, 255, 32 }, 0 },
    { 360, 566, 96, -60, 0.8f, 360, { 0, 255, 32 }, 0 }
};

/*
================
ForgeAnimControl

Is called every frame while an animation of Forge's own runs. When the animation mirrors the model, what he holds (part 115) goes from one hand to the
other, and chain_flip_f says in which it is. Nothing happens to another fighter who plays the animation
================
*/
void ForgeAnimControl(G_Object_Type *object_p, int i)
{
    int anim;
    int frame;

    if (object_p->character_type == 12)
    {
        anim = object_p->animation_info.current_animation;
        frame = object_p->animation_info.frame;

        if ((anim_p_info[anim]->flip && anim_p_info[anim]->flip == frame) || object_p->chain_toflip_f)
        {
            if (object_p->chain_toflip_f)
            {
                // The model itself has been mirrored already
                object_p->chain_toflip_f = 0;
                object_p->chain_flip_f = object_p->flipped_f;
            }
            else
            {
                object_p->chain_flip_f = 1 - object_p->flipped_f;
            }

            if (object_p->chain_flip_f)
            {
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 85, 115);
                tgtMirror_Limb_Offset((tgt_Object_Type *) object_p, 115);
            }
            else
            {
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 72, 115);
                tgtReset_Limb_Offset((tgt_Object_Type *) object_p, 115);
            }
        }
    }
}

/*
================
ForgeEndAnimControl

Is called when an animation of Forge's own has run out
================
*/
void ForgeEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}

/*
================
Forge_Super_Stance

Returns the buttons that Forge's player holds, iPadd for all others and most of the time. While Forge is in his super stance, the seconds that are
left stand on the screen. When they are over, cross and circle are pressed for the player in every other frame, until the stance ends
================
*/
int Forge_Super_Stance(G_Object_Type *pObject, int iPadd)
{
    int iPlayer;
    int iColor;
    char pcTime[4];
    int iTime;                  // our name

    iPlayer = pObject->object_number - 1;

    if (pObject->character_type == 12)
    {
        if (pObject->state & STATE_ALTERNATE1)
        {
            // A negative brightness is an RGB colour
            iColor = -((Super_Stance[iPlayer].iRgb[0] << 16) + (Super_Stance[iPlayer].iRgb[1] << 8) + Super_Stance[iPlayer].iRgb[2]);

            PrintStringCenteredScaled(Super_Stance[iPlayer].iXPos1, Super_Stance[iPlayer].iYPos, iColor, 1, "STATE", Super_Stance[iPlayer].fScale,
                    Super_Stance[iPlayer].fScale);

            iTime = Super_Stance[iPlayer].iTime / 60;
            sprintf(pcTime, "%d", iTime);
            PrintStringCenteredScaled(Super_Stance[iPlayer].iXPos1 + Super_Stance[iPlayer].iXPos2, Super_Stance[iPlayer].iYPos, iColor, 1, pcTime,
                    Super_Stance[iPlayer].fScale, Super_Stance[iPlayer].fScale);

            Super_Stance[iPlayer].iTime--;
            if (Super_Stance[iPlayer].iTime < 0)
            {
                Super_Stance[iPlayer].iTime = 0;

                Super_Stance[iPlayer].iMash_Toggle = 1 - Super_Stance[iPlayer].iMash_Toggle;
                if (Super_Stance[iPlayer].iMash_Toggle)
                {
                    return 0;
                }
                else
                {
                    return SCE_PADRright | SCE_PADRdown;
                }
            }
        }
        else
        {
            Super_Stance[iPlayer].iTime = Super_Stance[iPlayer].iBase_Time;
        }
    }

    return iPadd;
}
