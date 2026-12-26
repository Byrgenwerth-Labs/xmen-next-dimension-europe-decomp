// Update_Nightcrawler_Level_4_Super of anim_nig.cpp, behind Start_Nightcrawler_Level_4_Super
//
// OPEN: 2 of 303 instructions differ: `sw v0,current_move` and `move a0,pObject` in front of Change_Character_State(pObject, 2), in the branch of
// the last hit, stand the other way round. The compiler puts the argument first, the original the store. Tried: each of the six statements in every
// other place, `--` inside the condition, `break` in place of `else`, `vy = 0`, and the two animations by another number. The same statements in
// Nightcrawler_Bamf match.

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
                update_kill_meter(g_Nig4.iAttacker_Id, g_Nig4.iDamage << 8, g_Nig4.iOpponent_Id, 0);

                pOpp->animation_info.frame = 0;
                pOpp->current_move = RECOIL_MOVE;
                pOpp->uninteruptable_f = 1;
                pOpp->uncollideable_f = 1;

                pObject->combo_hits++;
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
                    Change_Character_State(pObject, 2);
                    start_animation_at_frame(g_Nig4.iAttacker_Id, NIGHTCR_L20_SPCL_ANIM, 10);

                    g_Nig4.iState = 0;
                }
                else
                {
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
