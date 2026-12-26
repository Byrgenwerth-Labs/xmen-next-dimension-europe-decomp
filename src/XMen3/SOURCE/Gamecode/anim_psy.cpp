// anim_psy.cpp -- what Psylocke does beside the common animations: what she holds changes hands when she is mirrored

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
PsylockAnimControl

Is called every frame while an animation of Psylocke's own runs. When the animation mirrors the model, what she holds (part 115) goes from one hand to
the other, and chain_flip_f says in which it is. Nothing happens to another fighter who plays the animation
================
*/
void PsylockAnimControl(G_Object_Type *object_p, int i)
{
    int anim;
    int frame;

    if (object_p->character_type == 14)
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
PsylockEndAnimControl

Is called when an animation of Psylocke's own has run out
================
*/
void PsylockEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
