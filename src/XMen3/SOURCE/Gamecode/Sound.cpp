// Sound.cpp -- the sounds of the fight and of the menus: which one, how loud, and from where

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

tBlockSoundInfo block_sound_info[] = { { 4, 60 } };
int effect_channel_1;
int effect_channel_2;

/*
================
PlayFrontEndSound

Plays a sound of the menus, with one of the three volumes of the settings. thePitch counts only when it is negative, and then without its sign: all
others get the normal pitch, 64. Returns 0 when iVolType is no volume, otherwise 1
================
*/
int PlayFrontEndSound(int theSoundNum, int thePitch, short iVolType)
{
    if (iVolType >= 3)
    {
        return 0;
    }

    int volume = g_sAudioSettingInfo.iSoundVol[iVolType];    // our name

    if (thePitch < 0)
    {
        thePitch = -thePitch;
    }
    else
    {
        thePitch = 64;
    }

    PlayStandardSound(theSoundNum, thePitch, volume);

    return 1;
}

/*
================
DoHitAllSound

The sound of a hit: those that the attacker's move brings along, or else what the one who is hit says
================
*/
void DoHitAllSound(int attacker, int opp, int part, int level)
{
    if (G_Objects[attacker + 1].hit_sound_count)
    {
        DoHitSounds(attacker, opp);
    }
    else
    {
        switch (level)
        {
        case 3:
            DoBarclaySounds(&G_Objects[opp + 1], 1);
            break;
        case 4:
        case 5:
        case 11:
        case 12:
            DoBarclaySounds(&G_Objects[opp + 1], 0);
            break;
        case 6:
        case 7:
            DoBarclaySounds(&G_Objects[opp + 1], 0);
            break;
        }
    }
}

/*
================
DoPainSounds

In 35 of 100 cases a fighter cries out, with one of the sounds that belong to the character
================
*/
void DoPainSounds(int character)
{
    int theChar;
    int first;
    int last;
    int soundNum;
    pxVec4f pos;
    int volume;    // our name

    theChar = G_Objects[character].character_type;

    if (rand_pete() % 100 < 35)
    {
        first = pain_sound_list[theChar].start;
        last = first + pain_sound_list[theChar].count;

        if (last != 0)
        {
            soundNum = first + rand_pete() % (last - first);

            volume = 100;
            volume = volume * 100 / 127;

            pxMath_SetFVector(pos, G_Objects[character].x, G_Objects[character].y, G_Objects[character].z, 0.0f);
            PlayPositionalSound(soundNum, volume, 60, 0, 0, pos);
        }
    }
}

/*
================
DoBlockSounds

The sounds of a blocked hit. In a move they are packed into one number each: the sound in bits 0 to 7, 24 and 25, the pitch in bits 8 to 15, the
volume in bits 16 to 23, and in the six highest how often it is left out
================
*/
void DoBlockSounds(int attacker, int opp)
{
    int hc;
    int value;
    int pitch;
    int chance;
    int volume;
    int soundNum;
    pxVec4f pos;
    G_Object_Type *object_p;

    object_p = &G_Objects[attacker + 1];

    pxMath_SetFVector(pos, object_p->x, object_p->y, object_p->z, 0.0f);

    if (object_p->block_sound_count == 0)
    {
        soundNum = 0;
        volume = 60;
        volume = volume * 100 / 127;

        PlayPositionalSound(block_sound_info[soundNum].sound, volume, block_sound_info[soundNum].pitch, 0, 0, pos);
    }

    for (hc = 0; hc < object_p->block_sound_count; hc++)
    {
        value = object_p->block_sound[hc];

        soundNum = value & 0xFF;
        soundNum |= ((value >> 24) & 3) << 8;
        pitch = (value >> 8) & 0xFF;
        chance = (value >> 26) & 0x3F;
        volume = ((value >> 16) & 0xFF) * 100 / 128;

        if ((rand_pete() & 0x3F) < chance)
        {
            continue;
        }

        PlayPositionalSound(soundNum, volume, pitch ? pitch : 60, 0, 0, pos);
    }

    G_Objects[opp + 1].sound_mask = loop;
}

/*
================
Calculate3DVolumes

How loud a sound at pos is on each speaker. It is full up to min_dist and gone from max_dist on; both 0 stand for 4096 and 32768. Prologic has no
speakers of its own for the rear: they are in the two front channels, with opposite signs
================
*/
void Calculate3DVolumes(int volume, float *pos, float min_dist, float max_dist, int *front_left_volume, int *front_right_volume,
        int *rear_left_volume, int *rear_right_volume)
{
    float yr;
    float dist;
    pxVec4f dist_vec;
    pxVec4f dist_vec2;
    float front_left;
    float front_right;
    float rear_left;
    float rear_right;
    float min_dist_val;
    float max_dist_val;
    float front_vol;
    float rear_vol;

    front_right = 0.0f;
    front_left = 0.0f;
    rear_right = 0.0f;
    rear_left = 0.0f;

    if (volume != 0)
    {
        pxMath_SetFVector(dist_vec, pos[0] - G_Camera.vx, pos[1] - G_Camera.vy, pos[2] - G_Camera.vz, 0.0f);

        yr = G_Camera.yr;
        if (yr > 2048.0f)
        {
            yr -= 4096.0f;
        }
        else if (yr < -2048.0f)
        {
            yr += 4096.0f;
        }

        OldRotate2DCoords(-yr, dist_vec, dist_vec2);
        dist_vec2[0] = -dist_vec2[0];
        dist_vec2[1] = dist_vec[1];
        dist_vec2[3] = dist_vec[3];

        dist = pxMath_VectorLength(dist_vec2);

        if (min_dist != 0.0f || max_dist != 0.0f)
        {
            min_dist_val = min_dist;
            max_dist_val = max_dist;
        }
        else
        {
            min_dist_val = 4096.0f;
            max_dist_val = 32768.0f;
        }

        if (dist < max_dist_val)
        {
            if (dist > min_dist_val)
            {
                volume -= (int) ((float) volume * (dist - min_dist_val) / (max_dist_val - min_dist_val));
            }

            dist_vec2[1] = 0.0f;
            dist_vec2[3] = 0.0f;
            pxMath_Normalize(dist_vec2, dist_vec2);

            switch (params2.audio_mode)
            {
            case Sound_Mono:
                front_right = volume / 2;
                front_left = front_right;
                break;
            case Sound_Stereo:
                dist = (dist_vec2[0] + 1.0f) * 0.5f;

                front_left = (float) volume * dist;
                front_right = (float) volume * (1.0f - dist);
                break;
            case Sound_Prologic:
                dist = (dist_vec2[2] + 1.0f) * 0.5f;

                front_vol = (float) volume * dist;
                rear_vol = (float) volume * (1.0f - dist);

                dist = (dist_vec2[0] + 1.0f) * 0.5f;

                front_left = front_vol * dist;
                front_right = front_vol * (1.0f - dist);

                // BUG: dist is from 0 to 1 here, so it is always this side
                if (dist >= 0.0f)
                {
                    rear_left = -rear_vol;
                    rear_right = rear_vol;
                }
                else
                {
                    rear_left = rear_vol;
                    rear_right = -rear_vol;
                }
                break;
            case Sound_Digital:
                dist = (dist_vec2[2] + 1.0f) * 0.5f;

                front_vol = (float) volume * dist;
                rear_vol = (float) volume * (1.0f - dist);

                dist = (dist_vec2[0] + 1.0f) * 0.5f;

                front_left = front_vol * dist;
                front_right = front_vol * (1.0f - dist);

                rear_left = rear_vol * dist;
                rear_right = rear_vol * (1.0f - dist);
                break;
            }
        }
    }

    *front_left_volume = (int) front_left;
    *front_right_volume = (int) front_right;
    *rear_left_volume = (int) rear_left;
    *rear_right_volume = (int) rear_right;
}

/*
================
PlayPositionalSound

Plays a sound that comes from pos. With a mode for four speakers it takes a second voice for the rear. The numbers of the voices are in
effect_channel_1 and effect_channel_2, -1 without any
================
*/
void PlayPositionalSound(int sound, int volume, int pitch, int min_dist, int max_dist, float *pos)
{
    int front_left_volume;
    int front_right_volume;
    int rear_left_volume;
    int rear_right_volume;

    Calculate3DVolumes(volume, pos, (float) min_dist, (float) max_dist, &front_left_volume, &front_right_volume, &rear_left_volume,
            &rear_right_volume);

    if (front_left_volume || front_right_volume
            || ((params2.audio_mode == Sound_Prologic || params2.audio_mode == Sound_Digital) && (rear_left_volume || rear_right_volume)))
    {
        effect_channel_1 = pxSoundStartVoice(sound, pitch, front_left_volume, front_right_volume, 0, 0);

        if (params2.audio_mode == Sound_Prologic || params2.audio_mode == Sound_Digital)
        {
            effect_channel_2 = pxSoundStartVoice(sound, pitch, rear_left_volume, rear_right_volume, 0, 0);
        }
        else
        {
            effect_channel_2 = -1;
        }
    }
    else
    {
        effect_channel_1 = -1;
        effect_channel_2 = -1;
    }
}

/*
================
UpdatePositionalSound

Sets the volume of a sound that is still playing on these two voices, because it or the camera has moved
================
*/
void UpdatePositionalSound(int voice1, int voice2, int volume, int min_dist, int max_dist, float *pos)
{
    int front_left_volume;
    int front_right_volume;
    int rear_left_volume;
    int rear_right_volume;

    ASSERT_M(volume <= 100, 633);

    volume = volume * params2.effect_vol / 100;

    Calculate3DVolumes(volume, pos, (float) min_dist, (float) max_dist, &front_left_volume, &front_right_volume, &rear_left_volume,
            &rear_right_volume);

    if (!front_left_volume && !front_right_volume && !rear_left_volume && !rear_right_volume)
    {
        effect_channel_1 = -1;
        effect_channel_2 = -1;
    }
    else
    {
        if (voice1 != 0xFFFFFFFF)
        {
            pxSoundVoiceVolume(voice1, front_left_volume, front_right_volume);
            effect_channel_1 = voice1;
        }

        if (voice2 != 0xFFFFFFFF)
        {
            pxSoundVoiceVolume(voice2, rear_left_volume, rear_right_volume);
            effect_channel_2 = voice2;
        }
    }
}

/*
================
PlayStandardSound

Plays a sound as loud on the left as on the right
================
*/
void PlayStandardSound(int sound, int pitch, int volume)
{
    pxSoundStartVoice(sound, pitch, volume, volume, 0, 0);
}

/*
================
WallHitSound

A fighter hits the wall
================
*/
void WallHitSound(G_Object_Type *object_p)
{
    static int sound = 15;
    static int volume = 51;
    static int pitch = 50;
    pxVec4f pos;

    pxMath_SetFVector(pos, object_p->x, object_p->y, object_p->z, 0.0f);
    PlayPositionalSound(sound, volume, pitch, 0, 0, pos);
}

/*
================
Jump_Sound

A fighter jumps
================
*/
void Jump_Sound(G_Object_Type *object_p)
{
    static int sound = 26;
    static int volume = 15;
    static int pitch = 40;
    pxVec4f pos;

    pxMath_SetFVector(pos, object_p->x, object_p->y, object_p->z, 0.0f);
    PlayPositionalSound(sound, volume, pitch, 0, 0, pos);
}

/*
================
Land_Sound

A fighter comes down from a jump
================
*/
void Land_Sound(G_Object_Type *object_p)
{
    static int sound = 9;
    static int volume = 27;
    static int pitch = 60;
    pxVec4f pos;

    pxMath_SetFVector(pos, object_p->x, object_p->y, object_p->z, 0.0f);
    PlayPositionalSound(sound, volume, pitch, 0, 0, pos);
}

/*
================
Fall_Sound

A fighter falls to the ground
================
*/
void Fall_Sound(G_Object_Type *object_p)
{
    static int sound = 24;
    static int volume = 27;
    static int pitch = 60;
    pxVec4f pos;

    pxMath_SetFVector(pos, object_p->x, object_p->y, object_p->z, 0.0f);
    PlayPositionalSound(sound, volume, pitch, 0, 0, pos);
}

/*
================
WaitForSoundsToEnd

Lets all sounds play to their end
================
*/
void WaitForSoundsToEnd()
{
    do
    {
        pxSoundUpdateSystem();
        WaitForAFrame();
    }
    while (pxSoundStatusAllVoices());
}

/*
================
StopGameSounds

For the pause: stops the sounds of the arena and of the fight, and holds the music, except in the front end
================
*/
void StopGameSounds()
{
    UpdateArenaSFX(1);
    func_00176C48();
    pxSoundStopAllVoices();

    if (!in_frontend_f)
    {
        pxSoundPauseStream(0);
    }
}

/*
================
RestartGameSounds

The pause is over: the music goes on
================
*/
void RestartGameSounds()
{
    if (!in_frontend_f)
    {
        pxSoundUnPauseStream(params2.music_vol);
    }
}

/*
================
func_00176B78

Forgets the voices of the fighters' own sounds that are over. Called in each frame
================
*/
void func_00176B78()
{
    G_Object_Type *object_p = &G_Objects[1];    // our name

    for (int i = 0; i < MAX_PLAYERS; i++, object_p++)
    {
        if (object_p->sound_voice != 0xFFFFFFFF && !pxSoundStatusVoice(object_p->sound_voice))
        {
            object_p->sound_voice = -1;
        }
    }
}

/*
================
func_00176BF0

Stops the fighter's own sound, if it still plays
================
*/
void func_00176BF0(G_Object_Type *object_p)
{
    if (object_p->sound_voice != 0xFFFFFFFF && pxSoundStatusVoice(object_p->sound_voice))
    {
        pxSoundStopVoice(object_p->sound_voice);
        object_p->sound_voice = -1;
    }
}

/*
================
func_00176C48

Stops the own sounds of both fighters
================
*/
void func_00176C48()
{
    G_Object_Type *object_p = &G_Objects[1];    // our name

    for (int i = 0; i < MAX_PLAYERS; i++, object_p++)
    {
        func_00176BF0(object_p);
    }
}
