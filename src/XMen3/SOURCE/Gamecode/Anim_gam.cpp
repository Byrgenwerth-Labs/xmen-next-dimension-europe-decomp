// Anim_gam.cpp -- what Gambit does beside the common animations: his staff changes hands when he is mirrored

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
GambitAnimControl

Is called every frame while an animation of Gambit's own runs. When the animation mirrors the model, what he holds (part 115) goes from one hand to
the other, and chain_flip_f says in which it is. The part is locked while that lasts. Nothing happens to another fighter who plays the animation
================
*/
void GambitAnimControl(G_Object_Type *object_p, int i)
{
    int anim;
    int frame;

    if (object_p->character_type == 2)
    {
        anim = object_p->animation_info.current_animation;
        frame = object_p->animation_info.frame;

        if ((anim_p_info[anim]->flip && frame >= anim_p_info[anim]->flip && !object_p->animation_info.tween_f) || object_p->chain_toflip_f)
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

            PxAnim_Lock_Sub_Object((tgt_Object_Type *) object_p, 115);
        }
        else
        {
            PxAnim_UnLock_Sub_Object((tgt_Object_Type *) object_p, 115);
        }
    }
}

/*
================
GambitEndAnimControl

Is called when an animation of Gambit's own has run out
================
*/
void GambitEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}

// The cloak stays this far away from the middle of these parts of the body
_deflector cloak_subset_gambit[8] = {          // our name
    { 0, 140.0f },
    { 101, 130.0f },
    { 109, 130.0f },
    { 103, 200.0f },
    { 110, 200.0f },
    { 106, 180.0f },
    { 111, 180.0f },
    { -1, 0.0f }
};
