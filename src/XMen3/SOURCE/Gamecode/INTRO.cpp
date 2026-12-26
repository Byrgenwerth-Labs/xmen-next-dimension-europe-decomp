// INTRO.cpp -- what happens before a fight: the flight through the arena, the poses of the fighters, and the doors that open in the X-mansion

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

#include "graphlib.h"

int intro_f = 1;                                // 1 while an introduction runs
int intro_ending_f = 0;                         // 1 in its last part, when both fighters stand in their places
// Nothing uses these three
int begin_time = 0;
int ready_flag = 0;
int character_id_flag = 0;
int frameNum = 0;                               // the frame of the introduction
// For each arena the sub-object that the flight of the camera starts from; -1: from the middle of the arena
int g_Cam_Ref_Lookup[8] = { 719, 518, -1, 1038, 543, 337, 313, 58 };

int door_open_effect_channel_1;
int door_open_effect_channel_2;
int door_slide_effect_channel_1;
int door_slide_effect_channel_2;
int end_intro_end_frame;                        // our name; the frame that ends the introduction

/*
================
StartCourtDoorsOpeningSound

Plays the sound of the X-mansion's doors as they burst open, and keeps the channels that it plays on
================
*/
void StartCourtDoorsOpeningSound()
{
    pxVec4f pos;

    pxMath_SetFVector(pos, G_Camera.x, G_Camera.y, G_Camera.z, 0.0f);

    PlayPositionalSound(XMANSION_MAN_BB02_SOUND, 74, 80, 0, 0, pos);

    door_open_effect_channel_1 = effect_channel_1;
    door_open_effect_channel_2 = effect_channel_2;
}

/*
================
StartCourtDoorsSlidingSound

Plays the sound of the X-mansion's doors as they slide, and keeps the channels that it plays on
================
*/
void StartCourtDoorsSlidingSound()
{
    pxVec4f pos;

    pxMath_SetFVector(pos, G_Camera.x, G_Camera.y, G_Camera.z, 0.0f);

    PlayPositionalSound(XMANSION_MAN_BB01_SOUND, 100, 10, 0, 0, pos);

    door_slide_effect_channel_1 = effect_channel_1;
    door_slide_effect_channel_2 = effect_channel_2;
}

/*
================
StartCourtDoorsOpening

Starts the event that opens the doors of the X-mansion, with its sound. Returns whether the event could be started
================
*/
int StartCourtDoorsOpening()
{
    int flag = GameEvents_StartEventViaID(1);

    StartCourtDoorsOpeningSound();

    return flag;
}

/*
================
UpdateCourtDoorsOpening

Lets the events of the arena go on, which otherwise wait until the introduction is over
================
*/
void UpdateCourtDoorsOpening()
{
    intro_f = 0;

    GameEvents_Update(NULL);

    intro_f = 1;
}

/*
================
FinishCourtDoorsOpening

Lets the fighters through the doors when they are open
================
*/
void FinishCourtDoorsOpening()
{
    SetArenaCollision(0);
}

/*
================
GameIntroductionMini

One frame of the introduction of a later round. There is something to see only in the courtyard of the X-mansion, whose doors open when they are still
shut. Then the fighters stand in their places for two seconds, and the round begins
================
*/
void GameIntroductionMini()
{
    static int start_intro_end_frame;
    static char *cam_seq;

    if (no_intro_f || params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE
            || isStory_Timed_Survival_Round(G_Match_Number) == true)
    {
        intro_f = 0;

        return;
    }

    if (frameNum < 3)
    {
        GameTimer_Pause_f = 1;
    }

    if (frameNum == 0)
    {
        // Arena 6 is the X-mansion, its part 2 the courtyard
        if (params2.game_mode != GAME_MODE_STORY && Camera_Sequence_Addrs[1] && Background_Number == 6 && Background_Sub_Number == 2
                && g_xmansion_court_f == 0 && StartCourtDoorsOpening())
        {
            cam_seq = Camera_Sequence_Addrs[1];

            start_intro_end_frame = Get_Camera_Length(cam_seq);
        }
        else
        {
            start_intro_end_frame = 0;
        }

        end_intro_end_frame = start_intro_end_frame + 2 * 60;

        start_move(0, IDLE_MOVE);
        start_move(1, IDLE_MOVE);

        G_Objects[1].hidden_f = 0;
        G_Objects[2].hidden_f = 0;
        G_Objects[1].chain_toflip_f = 1;
        G_Objects[2].chain_toflip_f = 1;

        G_Objects[1].current_move = ATTACK_MOVE;
        G_Objects[2].current_move = ATTACK_MOVE;

        G_Objects[1].hidden_f = 1;
        G_Objects[2].hidden_f = 1;
    }

    if (frameNum == 30 && g_xmansion_court_f == 0 && Background_Number == 6 && Background_Sub_Number == 2)
    {
        StartCourtDoorsSlidingSound();
    }

    if (frameNum < start_intro_end_frame)
    {
        if (cam_seq && frameNum < start_intro_end_frame)
        {
            float x;
            float y;
            float z;
            float yr;
            int frame;
            int dir;

            dir = 1;

            if (frameNum < start_intro_end_frame)
            {
                frame = frameNum;

                tgtGet_Sub_Object_Position(G_Objects, &tsobject, 1018, 0, 0, 0);

                x = tsobject.x;
                y = tsobject.y;
                z = tsobject.z;
                yr = 3072.0f;
            }

            if (yr > 2048.0f)
            {
                yr -= 4096.0f;
            }
            else
            {
                if (yr < -2048.0f)
                {
                    yr += 4096.0f;
                }
            }

            New_Update_Camera_Sequence_Relative(frame, x, y, z, yr, dir, cam_seq);
        }
    }
    else
    {
        if (frameNum < end_intro_end_frame)
        {
            if (frameNum == start_intro_end_frame)
            {
                G_Objects[1].hidden_f = 0;
                G_Objects[2].hidden_f = 0;

                SlideWideScreenOff();

                if (params2.game_mode != GAME_MODE_STORY && Camera_Sequence_Addrs[1] && Background_Number == 6 && Background_Sub_Number == 2
                        && g_xmansion_court_f == 0)
                {
                    FinishCourtDoorsOpening();
                }

                SetCharacterPositions(1);

                intro_ending_f = 1;
            }
        }
    }

    if (Camera_Sequence_Addrs[1] && Background_Number == 6 && Background_Sub_Number == 2 && g_xmansion_court_f == 0)
    {
        UpdateCourtDoorsOpening();
    }

    frameNum++;

    input_disabled = 15;

    if (frameNum >= end_intro_end_frame)
    {
        input_disabled = 0;
        intro_f = 0;
        frameNum = 0;
        GameTimer_Pause_f = 0;
        intro_ending_f = 0;

        clear_buffered_moves(1);
        clear_buffered_moves(2);
    }
}

/*
================
GameIntroduction

One frame of the introduction of a match: the camera flies through the arena, whose name is shown in story mode, then each fighter has its pose,
and at last both stand in their places for two seconds. The cross and the start button skip to that. Outside of story mode, later rounds have the
short GameIntroductionMini
================
*/
void GameIntroduction()
{
    int skip_f = 0;
    static int start_intro_end_frame;
    static int player_1_end_frame;
    static int player_2_end_frame;
    static char *cam_seq;
    static int iPal_Offset = 32;    // our name; the arena's name stands lower in PAL mode

    if (frameNum == 0)
    {
        func_0011E610(&G_Objects[1]);
        func_0011E610(&G_Objects[2]);

        func_00164B68();
    }

    if (no_intro_f || params2.game_mode == GAME_MODE_ACADEMY || params2.game_mode == GAME_MODE_PRACTICE
            || isStory_Timed_Survival_Round(G_Match_Number) == true)
    {
        intro_f = 0;
        fade_active_f = 0;

        G_Flags.Visibility = 1;

        GameTimer_Pause_f = 0;

        SetArenaCollision(1);

        return;
    }

    if (gCurrentRound && params2.game_mode != GAME_MODE_STORY)
    {
        GameIntroductionMini();

        return;
    }

    if (frameNum == 0)
    {
        SetArenaCollision(1);
    }

    if (frameNum < 3)
    {
        SetWideScreenOn();

        GameTimer_Pause_f = 1;
        skip_f = 0;

        cam_seq = Camera_Sequence_Addrs[0];

        start_intro_end_frame = Get_Camera_Length(cam_seq);

        G_Objects[1].hidden_f = 1;
        G_Objects[2].hidden_f = 1;

        player_1_end_frame = -1;
        player_2_end_frame = -1;
        end_intro_end_frame = -1;
    }
    else
    {
        if (frameNum == 3 && iNo_Map_Camera_Intro_f)
        {
            if (start_intro_end_frame > 3)
            {
                frameNum = start_intro_end_frame;
            }

            iNo_Map_Camera_Intro_f = 0;
        }
    }

    if (frameNum < 21)
    {
        fade_active_f = 1;

        fade_brightness = 128 - frameNum * 6;

        if (fade_brightness <= 0)
        {
            fade_brightness = 1;
        }
    }
    else
    {
        fade_active_f = 0;
    }

    if (frameNum == start_intro_end_frame && intro_ending_f == 0)
    {
        G_Objects[1].flipped_f = 0;
        G_Objects[1].chain_toflip_f = 1;

        start_move(0, INTRO_MOVE);

        G_Objects[1].current_move = ATTACK_MOVE;

        G_Objects[1].hidden_f = 0;
        G_Objects[2].hidden_f = 1;

        cam_seq = check_for_canned_camera(&G_Objects[1], 0, G_Objects[1].animation_info.current_animation);

        player_1_end_frame = Get_Camera_Length(cam_seq) + frameNum;
    }

    if (frameNum == player_1_end_frame && intro_ending_f == 0)
    {
        if (G_Objects[2].character_type == 9)    // Magneto
        {
            G_Objects[2].flipped_f = 0;
        }
        else
        {
            G_Objects[2].flipped_f = 1;
        }
        G_Objects[2].chain_toflip_f = 1;

        start_move(1, INTRO_MOVE);

        G_Objects[2].current_move = ATTACK_MOVE;

        G_Objects[1].hidden_f = 1;
        G_Objects[2].hidden_f = 0;

        cam_seq = check_for_canned_camera(&G_Objects[2], 0, G_Objects[2].animation_info.current_animation);

        player_2_end_frame = Get_Camera_Length(cam_seq) + frameNum;
    }

    if (frameNum > 10)
    {
        if (joypad_data.general.raw & (SCE_PADRdown | SCE_PADstart))
        {
            skip_f = 1;

            ClearAllFX();
        }
    }

    if (frameNum == player_2_end_frame || (skip_f && end_intro_end_frame == -1))
    {
        player_2_end_frame = -1;
        end_intro_end_frame = frameNum + 2 * 60;

        start_move(0, IDLE_MOVE);
        start_move(1, IDLE_MOVE);

        G_Objects[1].hidden_f = 0;
        G_Objects[2].hidden_f = 0;
        G_Objects[1].flipped_f = 0;
        G_Objects[1].chain_toflip_f = 1;
        G_Objects[2].flipped_f = 1;
        G_Objects[2].chain_toflip_f = 1;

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

        SetCharacterPositions(1);

        SlideWideScreenOff();

        intro_ending_f = 1;
    }

    if (frameNum < start_intro_end_frame && intro_ending_f == 0)
    {
        // While the camera flies through the arena, all of its parts are drawn, not only those that can be seen from the fighters' one. Arena 7, the
        // danger room, is an exception
        if (Background_Number != 7)
        {
            G_Flags.Visibility = 0;
        }
        else
        {
            G_Flags.Visibility = 1;
        }
    }
    else
    {
        G_Flags.Visibility = 1;
    }

    if (cam_seq && intro_ending_f == 0
            && (frameNum < start_intro_end_frame || frameNum < player_1_end_frame || frameNum < player_2_end_frame))
    {
        float x;
        float y;
        float z;
        float yr;
        int frame;
        int dir;

        dir = 1;

        if (frameNum < start_intro_end_frame)
        {
            frame = frameNum;

            if (g_Cam_Ref_Lookup[Background_Number - FIRST_ARENA] != -1)
            {
                tgtGet_Sub_Object_Position(G_Objects, &tsobject, g_Cam_Ref_Lookup[Background_Number - FIRST_ARENA], 0, 0, 0);
                x = tsobject.x;
                y = tsobject.y;
                z = tsobject.z;
            }
            else
            {
                x = 0.0f;
                y = 0.0f;
                z = 0.0f;
            }

            yr = 3072.0f;

            if (params2.game_mode == GAME_MODE_STORY && iNo_Map_Camera_Intro_f == 0)
            {
                int iOffset_y = 0;    // our name

                if (G_Pal_Flag)
                {
                    iOffset_y = iPal_Offset;
                }

                PrintStringCentered(320, 456 - BORDER_HEIGHT / 2 + iOffset_y, 128, 1, in_game_text[Background_Number - FIRST_ARENA]);
            }
        }
        else
        {
            if (frameNum < player_1_end_frame)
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
        }

        if (yr > 2048.0f)
        {
            yr -= 4096.0f;
        }
        else
        {
            if (yr < -2048.0f)
            {
                yr += 4096.0f;
            }
        }

        New_Update_Camera_Sequence_Relative(frame, x, y, z, yr, dir, cam_seq);

        ProcessCameraLineOfSight();
    }

    frameNum++;

    input_disabled = 15;

    if (end_intro_end_frame > 0 && frameNum >= end_intro_end_frame)
    {
        input_disabled = 0;
        intro_f = 0;
        frameNum = 0;
        GameTimer_Pause_f = 0;
        intro_ending_f = 0;

        G_Flags.Visibility = 1;

        // BUG: never true, because end_intro_end_frame is above 0 here
        if (skip_f && end_intro_end_frame == -1)
        {
            start_move(0, IDLE_MOVE);
            start_move(1, IDLE_MOVE);

            G_Objects[1].hidden_f = 0;
            G_Objects[2].hidden_f = 0;

            clear_buffered_moves(1);
            clear_buffered_moves(2);

            SlideWideScreenOff();

            SetCharacterPositions(1);
        }
    }
}
