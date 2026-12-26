// rounds.cpp -- the end of a round: who has won, the sequences that show it, and getting ready for the next round

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int gNumOfRounds = 3;
int gTimer = 99;
ROUND_END_INFO gRoundEnd = { -1, 0, 0, 0, 0 };
int story_lost_f = 0;                               // our name; fight 23 of the story was lost
char own_defeat_anims_f[NUM_CHARACTERS] = {         // our name; Juggernaut, the first Sentinel and Blob have their own, animations 35 to 37
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0
};
int Will_Exit;

/*
================
CheckForRoundEnd

Ends the round when a fighter has no energy left or the time is over: counts the win and picks the sequence that shows the end. The last round of a
match sets Will_Exit
================
*/
void CheckForRoundEnd()
{
    int perfect;

    perfect = 0;

    if (gRoundEnd.sequence == -1 && !G_Transition_f)
    {
        if (params2.game_mode != GAME_MODE_ACADEMY && params2.game_mode != GAME_MODE_PRACTICE)
        {
            if (!G_Objects[1].energy_meter)
            {
                if (!G_Objects[2].energy_meter)
                {
                    RoundDraw(3);
                }
                else
                {
                    perfect = G_Objects[2].energy_meter == MAX_ENERGY;

                    G_Objects[2].wins++;

                    if (G_Objects[2].wins > gNumOfRounds / 2)
                    {
                        Will_Exit = 2;
                    }

                    G_Objects[1].recoverable_meter = 0;

                    EndRound(1, 0, perfect);
                }
            }
            else if (!G_Objects[2].energy_meter)
            {
                perfect = G_Objects[1].energy_meter == MAX_ENERGY;

                G_Objects[1].wins++;

                if (G_Objects[1].wins > gNumOfRounds / 2)
                {
                    Will_Exit = 2;
                }

                G_Objects[2].recoverable_meter = 0;

                EndRound(0, 0, perfect);
            }

            if (gTimer <= 0 && !IsTransitionActive() && G_Objects[1].current_move != THROW_MOVE && G_Objects[2].current_move != THROW_MOVE)
            {
                if (G_Objects[1].energy_meter == G_Objects[2].energy_meter)
                {
                    RoundDraw(3);
                }
                else if (G_Objects[1].energy_meter <= G_Objects[2].energy_meter)
                {
                    if (G_Objects[2].energy_meter == MAX_ENERGY)
                    {
                        perfect = 1;
                    }

                    G_Objects[2].wins++;

                    if (G_Objects[2].wins > gNumOfRounds / 2)
                    {
                        Will_Exit = 2;
                    }

                    EndRound(1, 2, perfect);
                }
                else if (G_Objects[1].energy_meter >= G_Objects[2].energy_meter)
                {
                    if (G_Objects[1].energy_meter == MAX_ENERGY)
                    {
                        perfect = 1;
                    }

                    G_Objects[1].wins++;

                    if (G_Objects[1].wins > gNumOfRounds / 2)
                    {
                        Will_Exit = 2;
                    }

                    EndRound(0, 2, perfect);
                }
            }
        }
    }
}

/*
================
ResetHealth

Full energy for both. In a survival match the fighters keep what they have. In a fight of the story against the clock it only comes when the player
has lost, and then the clock starts again as well
================
*/
void ResetHealth()
{
    if ((params2.game_mode != GAME_MODE_SURVIVAL && !isStory_Timed_Survival(G_Match_Number))
            || (isStory_Timed_Survival(G_Match_Number) && gRoundEnd.winner != human_player - 1))
    {
        G_Objects[1].energy_meter = MAX_ENERGY;
        G_Objects[2].energy_meter = MAX_ENERGY;
        G_Objects[1].recoverable_meter = MAX_ENERGY;
        G_Objects[2].recoverable_meter = MAX_ENERGY;
        G_Objects[1].energy_loss_count = 0;
        G_Objects[2].energy_loss_count = 0;
    }

    if (isStory_Timed_Survival(G_Match_Number) && gRoundEnd.winner != human_player - 1)
    {
        SS_Time.iTime[0] = SS_Time.iTime_Reset[0];
        SS_Time.iTime[1] = SS_Time.iTime_Reset[1];
        SS_Time.iTime[2] = SS_Time.iTime_Reset[2];
        SS_Time.iTime[3] = SS_Time.iTime_Reset[3];
    }
}

/*
================
ResetRound

Makes everything ready for the next round. After the last round of a match it sets Exit_Set instead, which leaves the fight
================
*/
void ResetRound()
{
    int ii;

    gSkipOutro_f = 0;

    if (Will_Exit)
    {
        Exit_Set = Will_Exit;
        Will_Exit = 0;
    }

    ResetHealth();
    ResetComboCounter();
    ResetComboRating();

    set_round_length();

    start_move(0, IDLE_MOVE);
    start_move(1, IDLE_MOVE);

    SetCharacterPositions(1);

    for (ii = 0; ii < 2; ii++)
    {
        clear_buffered_moves(1 << ii);
    }

    G_Objects[1].padd = 0;
    G_Objects[2].padd = 0;
    G_Objects[1].hold_frame_cnt = 0;
    G_Objects[2].hold_frame_cnt = 0;

    G_Objects[1].state = STATE_STANDING;
    G_Objects[2].state = STATE_STANDING;

    G_Objects[1].flipped_f = 0;
    G_Objects[2].flipped_f = 1;

    G_Objects[1].invisible_f = 0;
    G_Objects[2].invisible_f = 0;

    G_Objects[1].sSuper_Lock_Timer = 0;
    G_Objects[2].sSuper_Lock_Timer = 0;

    AI[0].Learn.iCounter_Count = 0;
    AI[1].Learn.iCounter_Count = 0;

    G_Objects[1].iPelvis_Height_Offset = 0;
    G_Objects[2].iPelvis_Height_Offset = 0;

    G_Flags2.auto_get_up = 1;

    if (!no_intro_f)
    {
        intro_f = 1;
        frameNum = 0;
    }

    input_disabled = 0;

    gRoundEnd.sequence = -1;
    gRoundEnd.step = 0;
    gRoundEnd.counter = 0;

    g_Nig4.iState = 0;

    // the fog of the danger room as it was before a transition that isn't over yet
    if (g_Dan_Tran.iState && Background_Number == 7)
    {
        *gFog_p = g_Dan_Tran.Fog_Backup;
        g_Dan_Tran.iState = 0;
    }

    G_Flags.Shadows.on = 1;
    g_Bamf[0].sStage = 0;
    g_Bamf[1].sStage = 0;
    G_Objects[0].hidden_f = 0;

    ClearAllFX();

    gCurrentRound++;

    G_Objects[1].landing_state = -1;
    G_Objects[2].landing_state = -1;
    G_Objects[1].reverse_controls_count = 0;
    G_Objects[2].reverse_controls_count = 0;

    AI_Flag_Manage(0, AI_CLEAR_RECORD | AI_CLEAR_ALL_SEQ);
    AI_Flag_Manage(1, AI_CLEAR_RECORD | AI_CLEAR_ALL_SEQ);

    G_Objects[1].uninteruptable_f = 0;
    G_Objects[2].uninteruptable_f = 0;

    g_last_transition = -1;
    G_Transition_f = 0;
}

/*
================
ResetPlayersEndRound

Puts both fighters back to their places for the animations at the end of a round. The game goes on with gRoundEnd as it is
================
*/
void ResetPlayersEndRound()
{
    start_move(0, IDLE_MOVE);
    start_move(1, IDLE_MOVE);

    SetCharacterPositions(1);

    G_Objects[1].vx = 0.0f;
    G_Objects[1].vy = 0.0f;
    G_Objects[1].vz = 0.0f;
    G_Objects[1].interrupt_f = 0;
    G_Objects[1].interrupt_jump_f = 0;
    G_Objects[1].thrower = -1;
    G_Objects[1].throwee = -1;

    G_Objects[2].vx = 0.0f;
    G_Objects[2].vy = 0.0f;
    G_Objects[2].vz = 0.0f;
    G_Objects[2].interrupt_f = 0;
    G_Objects[2].interrupt_jump_f = 0;
    G_Objects[2].thrower = -1;
    G_Objects[2].throwee = -1;

    G_Objects[1].invisible_f = 0;
    G_Objects[2].invisible_f = 0;


    G_Objects[1].padd = 0;
    G_Objects[2].padd = 0;
    G_Objects[1].hold_frame_cnt = 0;
    G_Objects[2].hold_frame_cnt = 0;

    G_Objects[1].state = STATE_STANDING;
    G_Objects[2].state = STATE_STANDING;

    G_Objects[1].flipped_f = 0;
    G_Objects[2].flipped_f = 1;

    if (G_Objects[1].character_type == 8)    // Sabretooth
    {
        G_Objects[1].powered_up_count = 0;
    }

    if (G_Objects[2].character_type == 8)
    {
        G_Objects[2].powered_up_count = 0;
    }

    G_Objects[1].start_jump_f = 0;
    G_Objects[2].start_jump_f = 0;

    G_Objects[1].current_button_node_p = Node_Types[G_Objects[1].character_type][1];
    G_Objects[2].current_button_node_p = Node_Types[G_Objects[2].character_type][1];

    G_Objects[1].landing_state = -1;
    G_Objects[2].landing_state = -1;

    clear_buffered_moves(1);
    clear_buffered_moves(2);

    G_Objects[0].hidden_f = 0;
    G_Flags.Shadows.on = 1;

    G_Objects[1].sSuper_Lock_Timer = 0;
    G_Objects[2].sSuper_Lock_Timer = 0;

    G_Objects[1].landing_state = -1;
    G_Objects[2].landing_state = -1;
}

/*
================
EndRound

Starts the end of a round that somebody has won. winner: 0 or 1. type: 0 by knocking the other one out, 2 because the time is over
================
*/
void EndRound(int winner, int type, int perfect_f)
{
    gRoundEnd.counter = 0;
    gRoundEnd.winner = winner;
    gRoundEnd.sequence = type;
    gRoundEnd.step = 0;

    gRoundEnd.perfect_f = perfect_f;

    GameTimer_Pause_f = 1;

    if (no_intro_f)
    {
        ResetRound();
    }
}

/*
================
RoundDraw

The same for a round that nobody has won. type: 3
================
*/
void RoundDraw(int type)
{
    gRoundEnd.winner = -1;
    gRoundEnd.counter = 0;
    gRoundEnd.sequence = type;
    gRoundEnd.step = 0;

    GameTimer_Pause_f = 1;

    if (no_intro_f)
    {
        ResetRound();
    }
}

/*
================
EndGame

Does nothing
================
*/
void EndGame(int winner, int perfect_f)
{
}

/*
================
EndRoundSequence

Runs in every frame. Goes on with the sequence that shows the end of the round; the cross button skips the rest of it and stops the voices of both
fighters
================
*/
void EndRoundSequence()
{
    int padd0;
    int padd1;
    int t_input_disabled;

    if (gRoundEnd.sequence != -1)
    {
        t_input_disabled = input_disabled;

        // Reads the pads although the sequences take the control from the players
        input_disabled = 0;
        Update_Joysticks(9);
        padd0 = Read_Joystick(0, 9);
        padd1 = Read_Joystick(1, 9);

        if (((padd0 & SCE_PADRdown) || (padd1 & SCE_PADRdown)) && gRoundEnd.step > 0 && gRoundEnd.counter >= 30)
        {
            gSkipOutro_f = 1;

            if (G_Objects[1].sound_voice != 0xFFFFFFFF)
            {
                pxSoundStopVoice(G_Objects[1].sound_voice);
                G_Objects[1].sound_voice = -1;
            }

            if (G_Objects[2].sound_voice != 0xFFFFFFFF)
            {
                pxSoundStopVoice(G_Objects[2].sound_voice);
                G_Objects[2].sound_voice = -1;
            }
        }

        input_disabled = t_input_disabled;
    }

    switch (gRoundEnd.sequence)
    {
    case 0:
        RoundEndNormalSequence();
        break;

    case 2:
        RoundEndTimerSequence();
        break;

    case 3:
        RoundDrawTimerSequence();
        break;
    }
}

/*
================
RoundEndNormalSequence

The end of a round by a knock-out, frame by frame. First the word KO or PERFECT, until the loser lies on the floor (or for 300 frames), then the
winner's name and the animation of the victory. Between two rounds the loser is shown, too; after the last one the picture fades out, and the front
end's or the story's question whether to go on comes up. 1000000 as sequence_end_frame means that the loser is still to be shown
================
*/
void RoundEndNormalSequence()
{
    int loser;
    int iType;
    WS_START_DEF Val;
    static int player_1_end_frame;
    static int player_2_end_frame;
    static int sequence_end_frame;
    static char *cam_seq;

    if (gRoundEnd.winner == 0)
    {
        loser = 1;
    }
    else if (gRoundEnd.winner == 1)
    {
        loser = 0;
    }

    G_Flags2.auto_get_up = 0;

    // The loser can't move any more
    input_disabled = 1 << control_list[loser];

    if (gRoundEnd.step == 0)
    {
        if (gRoundEnd.counter == 0)
        {
            if (!gRoundEnd.perfect_f)
            {
                Val = g_WS_Move.WS_Gen[KO01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
                Start_Word_Slide(KO01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);
            }
            else
            {
                Val = g_WS_Move.WS_Gen[PERFEC01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
                Start_Word_Slide(PERFEC01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);
            }
        }

        if ((gRoundEnd.counter >= 300 && !IsTransitionActive() && G_Objects[1].current_move != THROW_MOVE && G_Objects[2].current_move != THROW_MOVE
                && !anim_p_info[G_Objects[1].animation_info.current_animation]->pad
                && !anim_p_info[G_Objects[2].animation_info.current_animation]->pad)
                || G_Objects[loser + 1].animation_info.current_animation == SHARED_ZOLD_001_ANIM
                || G_Objects[loser + 1].animation_info.current_animation == SHARED_SAB0_LIE_ANIM)
        {
            gRoundEnd.step++;
            gRoundEnd.counter = 0;

            Clear_Word_Slides();

            iType = G_Objects[gRoundEnd.winner + 1].character_type;
            Val = g_WS_Move.WS_Char;
            Start_Word_Slide(g_Char_Pres_Lookup[iType].iModel_Id, Val.iDir, Val.fHeight, g_Char_Pres_Lookup[iType].fScale, Val.iFade_Delay,
                    Val.iStart_Delay);

            Val = g_WS_Move.WS_Gen[WINS01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
            Start_Word_Slide(WINS01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);

            JoyPad_StopAllShocks();
            return;
        }
    }
    else if (gRoundEnd.step == 1)
    {
        if (!isStory_Timed_Survival(G_Match_Number)
                || (isStory_Timed_Survival(G_Match_Number) && params2.param_player_info[gRoundEnd.winner].computer_f))
        {
            SetWideScreenOn();
        }

        input_disabled = 15;

        if (gRoundEnd.counter == 0)
        {
            ClearAllFX();

            ResetPlayersEndRound();

            G_Objects[gRoundEnd.winner + 1].flipped_f = 0;
            G_Objects[gRoundEnd.winner + 1].chain_toflip_f = 1;
            start_move(gRoundEnd.winner, VICTORY_MOVE);
            G_Objects[gRoundEnd.winner + 1].current_move = ATTACK_MOVE;
            G_Objects[gRoundEnd.winner + 1].hidden_f = 0;

            G_Objects[loser + 1].hidden_f = 1;

            cam_seq = check_for_canned_camera(&G_Objects[gRoundEnd.winner + 1], 0, G_Objects[gRoundEnd.winner + 1].animation_info.current_animation);
            player_1_end_frame = Get_Camera_Length(cam_seq) + gRoundEnd.counter;

            if (Will_Exit)
            {
                sequence_end_frame = player_1_end_frame;
            }
            else
            {
                sequence_end_frame = 1000000;
            }
        }

        if (gRoundEnd.counter == player_1_end_frame && gRoundEnd.counter < sequence_end_frame)
        {
            G_Objects[loser + 1].flipped_f = 1;
            G_Objects[loser + 1].chain_toflip_f = 1;

            if (!own_defeat_anims_f[G_Objects[loser + 1].character_type])
            {
                start_animation(loser, SHARED_SA80_EOR_ANIM);
            }
            else
            {
                start_animation(loser, 37);
            }

            G_Objects[loser + 1].current_move = ATTACK_MOVE;
            G_Objects[loser + 1].hidden_f = 0;

            G_Objects[gRoundEnd.winner + 1].hidden_f = 1;

            cam_seq = check_for_canned_camera(&G_Objects[loser + 1], 0, G_Objects[loser + 1].animation_info.current_animation);
            player_2_end_frame = Get_Camera_Length(cam_seq) + gRoundEnd.counter;

            sequence_end_frame = player_2_end_frame;

            Clear_Word_Slides();
        }

        if (cam_seq && (gRoundEnd.counter < player_1_end_frame || gRoundEnd.counter < player_2_end_frame))
        {
            float x;
            float y;
            float z;
            float yr;
            int frame;
            int dir;

            dir = 1;

            if (gRoundEnd.counter < player_1_end_frame)
            {
                frame = G_Objects[gRoundEnd.winner + 1].animation_info.frame;

                x = G_Objects[gRoundEnd.winner + 1].x;
                y = G_Objects[gRoundEnd.winner + 1].y;
                z = G_Objects[gRoundEnd.winner + 1].z;
                yr = G_Objects[gRoundEnd.winner + 1].yr + 3072.0f;

                if (G_Objects[gRoundEnd.winner + 1].flipped_f)
                {
                    dir = 0;
                }
            }
            else
            {
                frame = G_Objects[loser + 1].animation_info.frame;

                x = G_Objects[loser + 1].x;
                y = G_Objects[loser + 1].y;
                z = G_Objects[loser + 1].z;
                yr = G_Objects[loser + 1].yr + 3072.0f;

                if (G_Objects[loser + 1].flipped_f)
                {
                    dir = 0;
                }
            }

            if (yr > 2048.0f)
            {
                yr -= 4096.0f;
            }
            else if (yr < -2048.0f)
            {
                yr += 4096.0f;
            }

            New_Update_Camera_Sequence_Relative(frame, x, y, z, yr, dir, cam_seq);

            ProcessCameraLineOfSight();
        }

        if (gSkipOutro_f)
        {
            if (sequence_end_frame == 1000000)
            {
                sequence_end_frame = player_1_end_frame;
            }

            if (Will_Exit)
            {
                if (gRoundEnd.counter < sequence_end_frame - 24)
                {
                    gRoundEnd.counter = sequence_end_frame - 24;
                }
            }
            else
            {
                gRoundEnd.counter = sequence_end_frame;
            }
        }

        if (Will_Exit && gRoundEnd.counter >= sequence_end_frame - 24)
        {
            // fight 23 of the story can't be lost: the player goes on as the winner
            if (params2.game_mode == GAME_MODE_STORY && G_Match_Number == 23 && gRoundEnd.winner == dummy_player - 1)
            {
                story_lost_f = 1;
                gRoundEnd.winner = human_player - 1;
            }

            if (params2.param_player_info[gRoundEnd.winner].computer_f == 1 && !fade_active_f
                    && (params2.game_mode == GAME_MODE_STORY || params2.game_mode == GAME_MODE_SURVIVAL || params2.game_mode == GAME_MODE_ARCADE))
            {
                switch (params2.game_mode)
                {
                case GAME_MODE_ARCADE:
                    Update_Story_Continue(0);
                    break;

                case GAME_MODE_STORY:
                    Update_Story_Continue(0);

                    // the player goes on: full energy, and the clock starts again
                    if (!Exit_Set)
                    {
                        if (G_Objects[1].human_f)
                        {
                            G_Objects[1].energy_meter = MAX_ENERGY;
                            G_Objects[1].recoverable_meter = MAX_ENERGY;
                            G_Objects[1].energy_loss_count = 0;
                        }
                        else
                        {
                            G_Objects[2].energy_meter = MAX_ENERGY;
                            G_Objects[2].recoverable_meter = MAX_ENERGY;
                            G_Objects[2].energy_loss_count = 0;
                        }

                        SS_Time.iTime[0] = SS_Time.iTime_Reset[0];
                        SS_Time.iTime[1] = SS_Time.iTime_Reset[1];
                        SS_Time.iTime[2] = SS_Time.iTime_Reset[2];
                        SS_Time.iTime[3] = SS_Time.iTime_Reset[3];

                        ResetRound();
                    }
                    break;

                case GAME_MODE_SURVIVAL:
                    Do_Survival_Game_Over_Screen();
                    break;
                }
            }

            if (((g_StoryMatchInfo[G_Match_Number].iSpecial_Match_f & SPECIAL_SURVIVAL) == 0 || SS_Time.bTime_Over_f)
                    && !params2.param_player_info[gRoundEnd.winner].computer_f && !fade_active_f && params2.game_mode == GAME_MODE_STORY)
            {
                Check_Story_Char_Select();
            }

            if (!fade_active_f && params2.game_mode == GAME_MODE_VERSUS)
            {
                Update_Story_Continue(1);
            }

            if (Story_Survival_Change_Opp())
            {
                return;
            }

            fade_active_f = 1;

            fade_brightness = 128 - (sequence_end_frame - gRoundEnd.counter - 4) * 6;
            if (fade_brightness <= 0)
            {
                fade_brightness = 1;
            }
            if (fade_brightness > 128)
            {
                fade_brightness = 128;
            }
        }

        if (gRoundEnd.counter >= sequence_end_frame)
        {
            G_Objects[gRoundEnd.winner + 1].hidden_f = 0;
            G_Objects[loser + 1].hidden_f = 0;

            Clear_Word_Slides();

            ResetRound();
        }
    }

    gRoundEnd.counter++;
}

/*
================
RoundEndTimerSequence

The same for a round that ends because the time is over: TIME OVER, and PERFECT below it, for 100 frames; then the winner, then the loser with one of
two animations of defeat
================
*/
void RoundEndTimerSequence()
{
    int loser;
    static int player_1_end_frame;
    static int player_2_end_frame;
    static int sequence_end_frame;
    static char *cam_seq;
    int iType;
    WS_START_DEF Val;

    if (gRoundEnd.winner == 0)
    {
        loser = 1;
    }
    else if (gRoundEnd.winner == 1)
    {
        loser = 0;
    }

    input_disabled = 15;

    if (gRoundEnd.step == 0)
    {
        if (gRoundEnd.counter == 0)
        {
            if (!gRoundEnd.perfect_f)
            {
                Val = g_WS_Move.WS_Gen[TIMEOV01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
                Start_Word_Slide(TIMEOV01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);
            }
            else
            {
                Val = g_WS_Move.WS_Gen[TIMEOV01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
                Start_Word_Slide(TIMEOV01_PRES_MESH, Val.iDir, Val.fHeight - 60.0f, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);

                Val = g_WS_Move.WS_Gen[PERFEC01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
                Start_Word_Slide(PERFEC01_PRES_MESH, Val.iDir, Val.fHeight + 20.0f, Val.fScale - 0.1f, Val.iFade_Delay, Val.iStart_Delay);
            }
        }

        if (gRoundEnd.counter >= 100 && !IsTransitionActive() && G_Objects[1].current_move != THROW_MOVE && G_Objects[2].current_move != THROW_MOVE
                && !anim_p_info[G_Objects[1].animation_info.current_animation]->pad
                && !anim_p_info[G_Objects[2].animation_info.current_animation]->pad)
        {
            gRoundEnd.step++;
            gRoundEnd.counter = 0;

            Clear_Word_Slides();

            iType = G_Objects[gRoundEnd.winner + 1].character_type;
            Val = g_WS_Move.WS_Char;
            Start_Word_Slide(g_Char_Pres_Lookup[iType].iModel_Id, Val.iDir, Val.fHeight, g_Char_Pres_Lookup[iType].fScale,
                    Val.iFade_Delay, Val.iStart_Delay);

            Val = g_WS_Move.WS_Gen[WINS01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
            Start_Word_Slide(WINS01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);

            JoyPad_StopAllShocks();
            return;
        }
    }
    else if (gRoundEnd.step == 1)
    {
        SetWideScreenOn();

        input_disabled = 15;

        if (gRoundEnd.counter == 0)
        {
            ClearAllFX();

            ResetPlayersEndRound();

            G_Objects[gRoundEnd.winner + 1].flipped_f = 0;
            G_Objects[gRoundEnd.winner + 1].chain_toflip_f = 1;
            start_move(gRoundEnd.winner, VICTORY_MOVE);
            G_Objects[gRoundEnd.winner + 1].current_move = ATTACK_MOVE;
            G_Objects[gRoundEnd.winner + 1].hidden_f = 0;

            G_Objects[loser + 1].hidden_f = 1;

            cam_seq = check_for_canned_camera(&G_Objects[gRoundEnd.winner + 1], 0, G_Objects[gRoundEnd.winner + 1].animation_info.current_animation);
            player_1_end_frame = Get_Camera_Length(cam_seq) + gRoundEnd.counter;

            if (Will_Exit)
            {
                sequence_end_frame = player_1_end_frame;
            }
            else
            {
                sequence_end_frame = 1000000;
            }
        }

        if (gRoundEnd.counter == player_1_end_frame && gRoundEnd.counter < sequence_end_frame)
        {
            G_Objects[loser + 1].flipped_f = 1;
            G_Objects[loser + 1].chain_toflip_f = 1;

            if (G_Objects[loser + 1].character_type == 7)    // Mystique
            {
                start_animation(loser, SHARED_SA11_LOS_ANIM);
            }
            else if (G_Objects[loser + 1].character_type == 2)    // Gambit
            {
                start_animation(loser, SHARED_SA10_LOS_ANIM);
            }
            else
            {
                if (rand_pete() & 1)
                {
                    if (!own_defeat_anims_f[G_Objects[loser + 1].character_type])
                    {
                        start_animation(loser, SHARED_SA10_LOS_ANIM);
                    }
                    else
                    {
                        start_animation(loser, 35);
                    }
                }
                else
                {
                    if (!own_defeat_anims_f[G_Objects[loser + 1].character_type])
                    {
                        start_animation(loser, SHARED_SA11_LOS_ANIM);
                    }
                    else
                    {
                        start_animation(loser, 36);
                    }
                }
            }

            G_Objects[loser + 1].current_move = ATTACK_MOVE;
            G_Objects[loser + 1].hidden_f = 0;

            G_Objects[gRoundEnd.winner + 1].hidden_f = 1;

            cam_seq = check_for_canned_camera(&G_Objects[loser + 1], 0, G_Objects[loser + 1].animation_info.current_animation);
            player_2_end_frame = Get_Camera_Length(cam_seq) + gRoundEnd.counter;

            sequence_end_frame = player_2_end_frame;

            Clear_Word_Slides();
        }

        if (cam_seq && (gRoundEnd.counter < player_1_end_frame || gRoundEnd.counter < player_2_end_frame))
        {
            float x;
            float y;
            float z;
            float yr;
            int frame;
            int dir;

            dir = 1;

            if (gRoundEnd.counter < player_1_end_frame)
            {
                frame = G_Objects[gRoundEnd.winner + 1].animation_info.frame;

                x = G_Objects[gRoundEnd.winner + 1].x;
                y = G_Objects[gRoundEnd.winner + 1].y;
                z = G_Objects[gRoundEnd.winner + 1].z;
                yr = G_Objects[gRoundEnd.winner + 1].yr + 3072.0f;

                if (G_Objects[gRoundEnd.winner + 1].flipped_f)
                {
                    dir = 0;
                }
            }
            else
            {
                frame = G_Objects[loser + 1].animation_info.frame;

                x = G_Objects[loser + 1].x;
                y = G_Objects[loser + 1].y;
                z = G_Objects[loser + 1].z;
                yr = G_Objects[loser + 1].yr + 3072.0f;

                if (G_Objects[loser + 1].flipped_f)
                {
                    dir = 0;
                }
            }

            if (yr > 2048.0f)
            {
                yr -= 4096.0f;
            }
            else if (yr < -2048.0f)
            {
                yr += 4096.0f;
            }

            New_Update_Camera_Sequence_Relative(frame, x, y, z, yr, dir, cam_seq);

            ProcessCameraLineOfSight();
        }

        if (gSkipOutro_f)
        {
            if (sequence_end_frame == 1000000)
            {
                sequence_end_frame = player_1_end_frame;
            }

            if (Will_Exit)
            {
                if (gRoundEnd.counter < sequence_end_frame - 24)
                {
                    gRoundEnd.counter = sequence_end_frame - 24;
                }
            }
            else
            {
                gRoundEnd.counter = sequence_end_frame;
            }
        }

        if (Will_Exit && gRoundEnd.counter >= sequence_end_frame - 24)
        {
            // fight 23 of the story can't be lost: the player goes on as the winner
            if (params2.game_mode == GAME_MODE_STORY && G_Match_Number == 23 && gRoundEnd.winner == dummy_player - 1)
            {
                story_lost_f = 1;
                gRoundEnd.winner = human_player - 1;
            }

            if (params2.param_player_info[gRoundEnd.winner].computer_f == 1 && !fade_active_f
                    && (params2.game_mode == GAME_MODE_STORY || params2.game_mode == GAME_MODE_SURVIVAL || params2.game_mode == GAME_MODE_ARCADE))
            {
                switch (params2.game_mode)
                {
                case GAME_MODE_STORY:
                case GAME_MODE_ARCADE:
                    Update_Story_Continue(0);
                    break;

                case GAME_MODE_SURVIVAL:
                    Do_Survival_Game_Over_Screen();
                    break;
                }
            }

            if (!params2.param_player_info[gRoundEnd.winner].computer_f && !fade_active_f && params2.game_mode == GAME_MODE_STORY)
            {
                Check_Story_Char_Select();
            }

            if (!fade_active_f && params2.game_mode == GAME_MODE_VERSUS)
            {
                Update_Story_Continue(1);
            }

            fade_active_f = 1;

            fade_brightness = 128 - (player_1_end_frame - gRoundEnd.counter - 4) * 6;
            if (fade_brightness <= 0)
            {
                fade_brightness = 1;
            }
            if (fade_brightness > 128)
            {
                fade_brightness = 128;
            }
        }

        if (gRoundEnd.counter >= sequence_end_frame)
        {
            G_Objects[gRoundEnd.winner + 1].hidden_f = 0;
            G_Objects[loser + 1].hidden_f = 0;

            Clear_Word_Slides();

            ResetRound();
        }
    }

    gRoundEnd.counter++;
}

/*
================
RoundDrawTimerSequence

The same for a round that nobody has won: TIME OVER and DRAW, then one fighter after the other in the animation of defeat
================
*/
void RoundDrawTimerSequence()
{
    static int player_1_end_frame;
    static int player_2_end_frame;
    static int sequence_end_frame;
    static char *cam_seq;
    WS_START_DEF Val;

    input_disabled = 15;

    if (gRoundEnd.step == 0)
    {
        if (gRoundEnd.counter == 0)
        {
            Val = g_WS_Move.WS_Gen[TIMEOV01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
            Start_Word_Slide(TIMEOV01_PRES_MESH, Val.iDir, Val.fHeight - 60.0f, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);

            Val = g_WS_Move.WS_Gen[DRAW01_PRES_MESH - FIRST_GENERAL_PRES_MESH];
            Start_Word_Slide(DRAW01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);
        }

        if (gRoundEnd.counter >= 100 && !IsTransitionActive() && G_Objects[1].current_move != THROW_MOVE && G_Objects[2].current_move != THROW_MOVE
                && !anim_p_info[G_Objects[1].animation_info.current_animation]->pad
                && !anim_p_info[G_Objects[2].animation_info.current_animation]->pad)
        {
            gRoundEnd.step++;
            gRoundEnd.counter = 0;

            Clear_Word_Slides();

            JoyPad_StopAllShocks();
            return;
        }
    }
    else if (gRoundEnd.step == 1)
    {
        SetWideScreenOn();

        input_disabled = 15;

        if (gRoundEnd.counter == 0)
        {
            ClearAllFX();

            ResetPlayersEndRound();

            G_Objects[1].flipped_f = 0;
            G_Objects[1].chain_toflip_f = 1;

            if (G_Objects[1].character_type == 7)    // Mystique
            {
                start_animation(0, SHARED_SA11_LOS_ANIM);
            }
            else
            {
                if (!own_defeat_anims_f[G_Objects[1].character_type])
                {
                    start_animation(0, SHARED_SA10_LOS_ANIM);
                }
                else
                {
                    start_animation(0, 35);
                }
            }

            G_Objects[1].current_move = ATTACK_MOVE;
            G_Objects[1].hidden_f = 0;

            G_Objects[2].hidden_f = 1;

            cam_seq = check_for_canned_camera(&G_Objects[1], 0, G_Objects[1].animation_info.current_animation);
            player_1_end_frame = Get_Camera_Length(cam_seq) + gRoundEnd.counter;

            sequence_end_frame = 1000000;
        }

        if (gRoundEnd.counter == player_1_end_frame && gRoundEnd.counter < sequence_end_frame)
        {
            G_Objects[2].flipped_f = 1;
            G_Objects[2].chain_toflip_f = 1;

            if (G_Objects[2].character_type == 2)    // Gambit
            {
                start_animation(1, SHARED_SA10_LOS_ANIM);
            }
            else
            {
                // BUG: the character of the first fighter, although the second one is animated
                if (!own_defeat_anims_f[G_Objects[1].character_type])
                {
                    start_animation(1, SHARED_SA11_LOS_ANIM);
                }
                else
                {
                    start_animation(1, 36);
                }
            }

            G_Objects[2].current_move = ATTACK_MOVE;
            G_Objects[2].hidden_f = 0;

            G_Objects[1].hidden_f = 1;

            cam_seq = check_for_canned_camera(&G_Objects[2], 0, G_Objects[2].animation_info.current_animation);
            player_2_end_frame = Get_Camera_Length(cam_seq) + gRoundEnd.counter;

            Clear_Word_Slides();

            sequence_end_frame = player_2_end_frame;
        }

        if (cam_seq && (gRoundEnd.counter < player_1_end_frame || gRoundEnd.counter < player_2_end_frame))
        {
            float x;
            float y;
            float z;
            float yr;
            int frame;
            int dir;

            dir = 1;

            if (gRoundEnd.counter < player_1_end_frame)
            {
                frame = G_Objects[1].animation_info.frame;

                x = G_Objects[1].x;
                y = G_Objects[1].y;
                z = G_Objects[1].z;
                yr = G_Objects[1].yr + 3072.0f;

                if (G_Objects[1].flipped_f)
                {
                    dir = 0;
                }
            }
            else
            {
                frame = G_Objects[2].animation_info.frame;

                x = G_Objects[2].x;
                y = G_Objects[2].y;
                z = G_Objects[2].z;
                yr = G_Objects[2].yr + 3072.0f;

                if (G_Objects[2].flipped_f)
                {
                    dir = 0;
                }
            }

            if (yr > 2048.0f)
            {
                yr -= 4096.0f;
            }
            else if (yr < -2048.0f)
            {
                yr += 4096.0f;
            }

            New_Update_Camera_Sequence_Relative(frame, x, y, z, yr, dir, cam_seq);

            ProcessCameraLineOfSight();
        }

        if (gSkipOutro_f)
        {
            if (sequence_end_frame == 1000000)
            {
                sequence_end_frame = player_1_end_frame;
            }
            else
            {
                sequence_end_frame = player_2_end_frame;
            }

            gRoundEnd.counter = sequence_end_frame;
        }

        if (gRoundEnd.counter >= sequence_end_frame)
        {
            G_Objects[1].hidden_f = 0;
            G_Objects[2].hidden_f = 0;

            Clear_Word_Slides();

            ResetRound();
        }
    }

    gRoundEnd.counter++;
}
