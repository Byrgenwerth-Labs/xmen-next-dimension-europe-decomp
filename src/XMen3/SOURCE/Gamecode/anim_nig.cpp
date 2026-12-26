// anim_nig.cpp -- what Nightcrawler does beside the common animations: he vanishes and comes back elsewhere ("bamf"), and his greatest super move

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "graphlib.h"

NIG_LEVEL4 g_Nig4;
_BAMF g_Bamf[2];

// How the opponent reels in the second half of the move, one after the other
int g_Nig4_Anim_Lookup[3] = { SHARED_SG00_SST_ANIM, SHARED_SG30_SST_ANIM, SHARED_SG33_SST_ANIM };

/*
================
NightCrAnimControl

Is called every frame while an animation of Nightcrawler's own runs. Four of them make him vanish and come back, two on the ground and two in the air.
When the animation mirrors the model, part 128 goes from one side to the other, and chain_flip_f says on which it is. Nothing happens to another
fighter who plays the animation
================
*/
void NightCrAnimControl(G_Object_Type *object_p, int i)
{
    int anim;
    int frame;

    if (object_p->character_type == 10)
    {
        anim = object_p->animation_info.current_animation;
        frame = object_p->animation_info.frame;

        switch (anim)
        {
        case NIGHTCR_L00_SPCL_ANIM:
        case NIGHTCR_L10_SPCL_ANIM:
            g_Bamf[i].sHeight = 0;
            Nightcrawler_Bamf(object_p, anim, frame);
            break;
        case NIGHTCR_L01_SPCL_ANIM:
        case NIGHTCR_L11_SPCL_ANIM:
            g_Bamf[i].sHeight = 1;
            Nightcrawler_Bamf(object_p, anim, frame);
            break;
        default:
            break;
        }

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
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 97, 128);
                tgtMirror_Limb_Offset((tgt_Object_Type *) object_p, 128);
            }
            else
            {
                tgtSet_Limb_Join((tgt_Object_Type *) object_p, (tgt_Object_Type *) object_p, 71, 128);
                tgtReset_Limb_Offset((tgt_Object_Type *) object_p, 128);
            }
        }
    }
}

/*
================
NightCrEndAnimControl

Is called when an animation of Nightcrawler's own has run out. Two of them belong to his greatest super move: the end of the first one starts it, the
end of the other, which the opponent plays, stops the counting of its hits
================
*/
void NightCrEndAnimControl(G_Object_Type *object_p, int i)
{
    switch (object_p->animation_info.current_animation)
    {
    case NIGHTCR_M33_SUPR_ANIM:
        Start_Nightcrawler_Level_4_Super(object_p->object_number - 1);
        break;
    case NIGHTCR_M32_SUPR_ANIM:
        Update_Nightcrawler_Level_4_Super(3, 0, 0, 0);
        default_end_anim(i, object_p);
        break;
    default:
        default_end_anim(i, object_p);
        break;
    }
}

/*
================
Nightcrawler_Bamf

Lets a fighter vanish at frame 15 of iAnim and come back near the opponent 19 frames later, facing them. Meanwhile the pad says where: towards the
opponent is behind them, every other direction in front of them. The places at their two sides (2 and 3) are never chosen. g_Bamf[].sHeight has to be
set by the caller: 0 comes back with an attack on the ground, 1 in the air, falling. Rogue uses it, too, when she has stolen Nightcrawler's power
================
*/
void Nightcrawler_Bamf(G_Object_Type *pObject, int iAnim, int iFrame)
{
    int iPlayer;
    float xDiff;
    float zDiff;
    pxVec4f tVec;
    pxVec4f tVec2;              // it is set, but nothing uses it
    G_Object_Type *pOpp;
    PAD_CONTROL_DATA *pGPad;

    iPlayer = pObject->object_number - 1;
    pOpp = &G_Objects[pObject->object_number ^ 3];

    switch (g_Bamf[iPlayer].sStage)
    {
    case 0:     // still there
        if (iFrame == 15)
        {
            pObject->hidden_f = 1;
            pObject->uninteruptable_f = 1;
            pObject->uncollideable_f = 1;
            g_Bamf[iPlayer].sPosition = 0;
            g_Bamf[iPlayer].sDelay = 20;
            g_Bamf[iPlayer].sStage = 1;
            pObject->animation_info.frame++;

            if (g_Bamf[iPlayer].sHeight == 1)
            {
                pObject->y = pObject->floor_height + -1000.0f;
            }
        }
        break;

    case 1:     // away
        g_Bamf[iPlayer].sDelay--;
        if (g_Bamf[iPlayer].sDelay == 1)
        {
            g_Bamf[iPlayer].sStage = 2;
        }
        else
        {
            pGPad = &joypad_data.pad[iPlayer];

            if (pGPad->raw & SCE_PADLright)
            {
                if (pObject->move_direction & 1)
                {
                    g_Bamf[iPlayer].sPosition = 0;
                }
                else
                {
                    g_Bamf[iPlayer].sPosition = 1;
                }
            }
            else if (pGPad->raw & SCE_PADLleft)
            {
                if (pObject->move_direction & 1)
                {
                    g_Bamf[iPlayer].sPosition = 1;
                }
                else
                {
                    g_Bamf[iPlayer].sPosition = 0;
                }
            }
            else if ((pGPad->raw & SCE_PADLup) || (pGPad->raw & SCE_PADLdown))
            {
                g_Bamf[iPlayer].sPosition = 0;
            }
        }
        break;

    case 2:     // comes back
        g_Bamf[iPlayer].sDelay = 0;
        pObject->hidden_f = 0;
        pObject->uninteruptable_f = 0;
        pObject->uncollideable_f = 0;

        xDiff = pObject->x - pOpp->x;
        zDiff = pObject->z - pOpp->z;

        if (g_Bamf[iPlayer].sHeight == 0)
        {
            pObject->y = pObject->floor_height;
            pObject->vy = 0.0f;
            pObject->fall_gravity = 0;
            pObject->slide_steps = 0;
            pObject->current_move = ATTACK_MOVE;
            Change_Character_State(pObject, STATE_STANDING);

            if (pObject->character_type == 11)
            {
                start_animation_at_frame(iPlayer, ROGUE_KN2_MISC_ANIM, 1);
            }
            else
            {
                start_animation_at_frame(iPlayer, NIGHTCR_L20_SPCL_ANIM, 10);
            }
        }
        else if (g_Bamf[iPlayer].sHeight == 1)
        {
            pObject->y = pObject->floor_height + -1000.0f;
            pObject->vy = 0.0f;
            pObject->fall_gravity = 10;
            pObject->current_move = JUMP_MOVE;
            pObject->ending_combo_f = 0;
            pObject->button_match_count = 0;
            pObject->combo_record_ahead = 0;
            pObject->stored_animation = 0;
            Change_Character_State(pObject, STATE_IN_AIR);
            start_animation(iPlayer, moves_to_anims[pObject->character_type][JUMP_MOVE]);
            g_Bamf[iPlayer].cAir_Bamf_f = 1;
        }

        switch (g_Bamf[iPlayer].sPosition)
        {
        case 0:     // in front of the opponent
            tVec[0] = xDiff;
            tVec[1] = 0.0f;
            tVec[2] = zDiff;
            tVec[3] = 0.0f;
            pxMath_Normalize(tVec, tVec);
            pxMath_ScaleVector(tVec, tVec, 500.0f);
            pObject->x = pOpp->x + tVec[0];
            pObject->z = pOpp->z + tVec[2];
            break;
        case 1:     // behind
            tVec[0] = xDiff;
            tVec[1] = 0.0f;
            tVec[2] = zDiff;
            tVec[3] = 0.0f;
            pxMath_Normalize(tVec, tVec);
            pxMath_ScaleVector(tVec, tVec, -1400.0f);
            pObject->x = pOpp->x + tVec[0];
            pObject->z = pOpp->z + tVec[2];
            break;
        case 2:     // one side
            tVec[0] = zDiff;
            tVec[1] = 0.0f;
            tVec[2] = -xDiff;
            tVec[3] = 0.0f;
            tVec2[0] = xDiff;
            tVec2[1] = 0.0f;
            tVec2[2] = zDiff;
            tVec2[3] = 0.0f;
            pxMath_Normalize(tVec, tVec);
            pxMath_ScaleVector(tVec, tVec, 1200.0f);
            pObject->x = pOpp->x + tVec[0];
            pObject->z = pOpp->z + tVec[2];
            break;
        case 3:     // the other side
            tVec[0] = zDiff;
            tVec[1] = 0.0f;
            tVec[2] = -xDiff;
            tVec[3] = 0.0f;
            pxMath_ScaleVector(tVec, tVec, -1.0f);
            tVec2[0] = xDiff;
            tVec2[1] = 0.0f;
            tVec2[2] = zDiff;
            tVec2[3] = 0.0f;
            pxMath_Normalize(tVec, tVec);
            pxMath_ScaleVector(tVec, tVec, 1200.0f);
            pObject->x = pOpp->x + tVec[0];
            pObject->z = pOpp->z + tVec[2];
            break;
        }

        // Face the opponent
        pObject->yr = ratan2(pObject->x - pOpp->x, pObject->z - pOpp->z);
        if (pObject->yr > 2048.0f)
        {
            pObject->yr -= 4096.0f;
        }
        else if (pObject->yr < -2048.0f)
        {
            pObject->yr += 4096.0f;
        }

        if (pObject->animation_info.current_animation == moves_to_anims[pObject->character_type][JUMP_MOVE])
        {
            ProcessEffectTrigger(pObject, 0, pObject->animation_info.current_animation, 1, CHARACTER_FX_LIMB_PARTICLE, 0, 2, 0, 1);
            ProcessEffectTrigger(pObject, 0, pObject->animation_info.current_animation, 1, CHARACTER_FX_LIMB_PARTICLE, 0, 1, 0, 1);
        }

        g_Bamf[iPlayer].sStage = 0;
        break;
    }
}

/*
================
func_001F1A68

Has pObject vanished and come back in the air already, so that he can't do it once more before he lands? iAnim is the animation that he is about to
start; the answer is false for all but the two in which he vanishes from the air. do_combo asks for each move whose buttons fit
================
*/
bool func_001F1A68(G_Object_Type *pObject, int iAnim)
{
    if ((iAnim == NIGHTCR_L10_SPCL_ANIM || iAnim == NIGHTCR_L11_SPCL_ANIM) && (pObject->state & STATE_IN_AIR)
            && g_Bamf[pObject->object_number - 1].cAir_Bamf_f)
    {
        return true;
    }

    return false;
}

/*
================
Start_Nightcrawler_Level_4_Super

Starts Nightcrawler's greatest super move: he strikes from all sides while the opponent can only take it. Until it ends,
Update_Nightcrawler_Level_4_Super keeps the account
================
*/
void Start_Nightcrawler_Level_4_Super(int iPlayer)
{
    G_Object_Type *pObject;
    G_Object_Type *pOpp;
    int i;                      // our name

    for (i = 0; i < 2; i++)
    {
        pObject = &G_Objects[i + 1];
        pObject->thrower = -1;
        pObject->throwee = -1;
        pObject->ending_throw_f = 1;
        pObject->uninteruptable_f = 0;
        pObject->ending_combo_f = 0;
        pObject->button_match_count = 0;
        pObject->combo_record_ahead = 0;
        pObject->stored_animation = 0;
    }

    pObject = &G_Objects[iPlayer + 1];
    pObject->current_move = ATTACK_MOVE;
    start_animation_at_frame(iPlayer, NIGHTCR_L20_SPCL_ANIM, 10);

    pOpp = &G_Objects[(1 - iPlayer) + 1];
    start_animation_at_frame(1 - iPlayer, NIGHTCR_M32_SUPR_ANIM, 0);
    pOpp->current_move = RECOIL_MOVE;
    pOpp->uninteruptable_f = 1;
    pOpp->uncollideable_f = 1;

    // The opponent faces Nightcrawler
    pOpp->yr = ratan2(pOpp->x - pObject->x, pOpp->z - pObject->z);
    if (pOpp->yr > 2048.0f)
    {
        pOpp->yr -= 4096.0f;
    }
    else if (pOpp->yr < -2048.0f)
    {
        pOpp->yr += 4096.0f;
    }

    g_Nig4.iAttacker_Id = iPlayer;
    g_Nig4.iOpponent_Id = 1 - iPlayer;
    g_Nig4.iDamage = 0;
    g_Nig4.iHit_Count = 0;
    g_Nig4.iAnim_Index = 0;
    g_Nig4.iState = 1;
}

/*
================
Update_Nightcrawler_Level_4_Super

Everything that the game does and asks about Nightcrawler's greatest super move, which has two halves: first each hit is only counted (g_Nig4.iState
1), then the opponent staggers from blow to blow, loses the energy, and Nightcrawler isn't seen (iState 2). iFlag says what is wanted:
0: may the hits of the fighters be worked out as usual? 1: does the move run? 2: a hit; iApart is the part of Nightcrawler that has hit, iHeight_Part
the part of the opponent. 3: the first half is over. 4: every frame. 5: is iPlayer the victim, who can't do anything? 6: does the second half run?
================
*/
int Update_Nightcrawler_Level_4_Super(int iFlag, int iApart, int iHeight_Part, int iPlayer)
{
    G_Object_Type *pObject;
    G_Object_Type *pOpp;
    pxVec4f tVec;

    pObject = &G_Objects[g_Nig4.iAttacker_Id + 1];
    pOpp = &G_Objects[g_Nig4.iOpponent_Id + 1];

    switch (iFlag)
    {
    case 0:
        if (g_Nig4.iState == 1)
        {
            return 0;
        }
        else
        {
            return 1;
        }

    case 1:
        if (g_Nig4.iState)
        {
            return 1;
        }
        break;

    case 2:
        if (g_Nig4.iState == 1)
        {
            int iYTemp;

            // The sparks fly where he hits, at the height of what he has hit
            tgtGet_Sub_Object_Position(pObject, &tsobject, body_part[g_Nig4.iAttacker_Id][iApart], 0, 0, 0);
            iYTemp = tsobject.y;
            tgtGet_Sub_Object_Position(pOpp, &tsobject, iHeight_Part, 0, 0, 0);
            StartHitParticle1Effect(tsobject.x, iYTemp, tsobject.z, 0);
            PlayStandardSound(11, 10, 60);

            g_Nig4.iHit_Count++;
            g_Nig4.iDamage += anim_p_info[pObject->animation_info.current_animation]->power;
        }
        break;

    case 3:
        pOpp->uninteruptable_f = 1;
        pOpp->uncollideable_f = 1;
        g_Nig4.iState = 2;

        // From here on, iDamage is what one hit takes
        if (g_Nig4.iHit_Count)
        {
            g_Nig4.iDamage /= g_Nig4.iHit_Count;
        }
        break;

    case 4:
        if (g_Nig4.iState == 2)
        {
            pObject->hidden_f = 1;

            if (pOpp->animation_info.frame == 5)
            {
                update_kill_meter(g_Nig4.iAttacker_Id, g_Nig4.iDamage, g_Nig4.iOpponent_Id, 0,
                        anim_p_info[pOpp->animation_info.current_animation]->pad);

                pOpp->animation_info.frame = 0;
                pOpp->current_move = RECOIL_MOVE;
                pOpp->uninteruptable_f = 1;
                pOpp->uncollideable_f = 1;

                if (anim_p_info[pObject->animation_info.current_animation]->pad)
                {
                    pObject->multi_hits++;
                }
                else
                {
                    pObject->combo_hits++;
                }
                pObject->combo_hits_timer = 100;
                pObject->combo_last_hit_timer = 100;

                g_Nig4.iHit_Count--;
                if (g_Nig4.iHit_Count < 0)
                {
                    // The last one: the opponent falls, and Nightcrawler is there again
                    pOpp->get_up_anim = SHARED_SB40_GUP_ANIM;
                    pOpp->land_anim = -1;
                    pOpp->sDef_Get_Up_f = 0;
                    start_animation(g_Nig4.iOpponent_Id, SHARED_SG50_SST_ANIM);

                    pObject->hidden_f = 0;
                    pObject->y = pObject->floor_height;
                    pObject->vy = 0.0f;
                    pObject->fall_gravity = 0;
                    pObject->slide_steps = 0;
                    pObject->current_move = ATTACK_MOVE;
                    Change_Character_State(pObject, STATE_STANDING);
                    start_animation_at_frame(g_Nig4.iAttacker_Id, NIGHTCR_L20_SPCL_ANIM, 10);

                    g_Nig4.iState = 0;
                    return 0;
                }

                g_Nig4.iAnim_Index++;
                g_Nig4.iAnim_Index %= 3;
                start_animation(g_Nig4.iOpponent_Id, g_Nig4_Anim_Lookup[g_Nig4.iAnim_Index]);

                StartHitParticle1Effect(pOpp->x, (int) pOpp->y - g_Nig4.iAnim_Index * 200, pOpp->z, 0);

                // Smoke somewhere around the opponent, by two of Nightcrawler's particle effects
                tVec[0] = rand_pete() % 1200 - 600;
                tVec[1] = rand_pete() % 1200 - 600;
                tVec[2] = 0.0f;

                pOpp->sUse_Opp_Effect_Data = 10;
                ProcessEffectTrigger(pOpp, 0, pOpp->animation_info.current_animation, 1, CHARACTER_FX_LIMB_PARTICLE, 0, 69, 0, 1);
                ProcessEffectTrigger(pOpp, 0, pOpp->animation_info.current_animation, 1, CHARACTER_FX_SET_PARTICLE_OFFSET, 0, tVec[0], tVec[1],
                        tVec[2]);
                ProcessEffectTrigger(pOpp, 0, pOpp->animation_info.current_animation, 3, CHARACTER_FX_LIMB_PARTICLE, 0, 70, 0, 1);
                ProcessEffectTrigger(pOpp, 0, pOpp->animation_info.current_animation, 3, CHARACTER_FX_SET_PARTICLE_OFFSET, 0, tVec[0], tVec[1],
                        tVec[2]);
                pOpp->sUse_Opp_Effect_Data = pOpp->character_type;
            }
        }
        break;

    case 5:
        if (g_Nig4.iState && iPlayer == g_Nig4.iOpponent_Id)
        {
            return 1;
        }
        break;

    case 6:
        if (g_Nig4.iState == 2)
        {
            return 1;
        }
        break;
    }

    return 0;
}
