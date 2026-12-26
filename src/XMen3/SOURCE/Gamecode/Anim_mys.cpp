// Anim_mys.cpp -- what Mystique does beside the common animations: what she holds changes hands when she is mirrored

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

/*
================
MystiquAnimControl

Is called every frame while an animation of Mystique's own runs. When the animation mirrors the model, what she holds (the parts 116 to 120) goes from
one hand to the other, and chain_flip_f says in which it is. Nothing happens to another fighter who plays the animation
================
*/
void MystiquAnimControl(G_Object_Type *object_p, int i)
{
    int anim;
    int frame;

    if (object_p->character_type == 7)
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
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 85, 116);
                tgtMirror_Limb_Offset((tgt_Object_Type *) object_p, 116);

                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 85, 117);
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 85, 118);
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 85, 119);
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 85, 120);

                tgtMirror_Limb_Offset((tgt_Object_Type *) object_p, 117);
                tgtMirror_Limb_Offset((tgt_Object_Type *) object_p, 118);
                tgtMirror_Limb_Offset((tgt_Object_Type *) object_p, 119);
                tgtMirror_Limb_Offset((tgt_Object_Type *) object_p, 120);
            }
            else
            {
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 72, 116);
                tgtReset_Limb_Offset((tgt_Object_Type *) object_p, 116);

                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 72, 117);
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 72, 118);
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 72, 119);
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 72, 120);

                tgtReset_Limb_Offset((tgt_Object_Type *) object_p, 117);
                tgtReset_Limb_Offset((tgt_Object_Type *) object_p, 118);
                tgtReset_Limb_Offset((tgt_Object_Type *) object_p, 119);
                tgtReset_Limb_Offset((tgt_Object_Type *) object_p, 120);
            }
        }
    }
}

/*
================
MystiquEndAnimControl

Is called when an animation of Mystique's own has run out
================
*/
void MystiquEndAnimControl(G_Object_Type *object_p, int i)
{
    default_end_anim(i, object_p);
}
