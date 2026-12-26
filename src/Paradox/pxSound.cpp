// pxSound.cpp -- the game's sound calls, which hand everything to the PS2's sound code

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "PxDebug.h"

/*
================
pxSoundInitialise

Starts the sound system for that many samples, and with room for a copy of player_sample_count of them for each player
================
*/
void pxSoundInitialise(int sample_count, int player_sample_count)       // the second one is our name
{
    PS2SoundSystemInitialise(sample_count, player_sample_count);
}

/*
================
pxSoundUnInitialise

Ends it
================
*/
void pxSoundUnInitialise()
{
    PS2SoundSystemUnInitialise();
}

/*
================
pxSoundAddSample

Gives a sample a number, and puts it into a block of sound memory
================
*/
int pxSoundAddSample(void *sample_ptr, int sample_id, int memory_id)
{
    int result;    // our name

    result = PS2SoundAddSample(sample_ptr, sample_id, memory_id);

    return result;
}

/*
================
pxSoundUpdateSystem

Once in each frame
================
*/
void pxSoundUpdateSystem()
{
    PS2SoundUpdateSystem();
}

/*
================
pxSoundSetMode
================
*/
void pxSoundSetMode(SOUND_MODE sound_mode)
{
    PS2SoundSetMode(sound_mode);
}

/*
================
pxSoundEffectVolume

How loud the effects are
================
*/
void pxSoundEffectVolume(int volume)
{
    PS2SoundEffectVolume(volume);
}

/*
================
pxSoundStreamVolume

How loud the music and speech from the disc are
================
*/
void pxSoundStreamVolume(int volume)
{
    PS2SoundStreamVolume(volume);
}

/*
================
pxSoundMasterVolume

How loud all is
================
*/
void pxSoundMasterVolume(int volume)
{
    PS2SoundMasterVolume(volume);
}

/*
================
pxSoundVoiceVolume

How loud one voice is on both sides
================
*/
void pxSoundVoiceVolume(unsigned int voice_id, short left_volume, short right_volume)
{
    PS2SoundVoiceVolume(voice_id, left_volume, right_volume);
}

/*
================
pxSoundVoicePitch
================
*/
void pxSoundVoicePitch(unsigned int voice_id, unsigned short pitch)
{
    PS2SoundVoicePitch(voice_id, pitch);
}

/*
================
pxSoundVoiceADSR

How a voice swells and fades: attack, decay, sustain and release in one number
================
*/
void pxSoundVoiceADSR(unsigned int voice_id, unsigned int adsr)
{
    PS2SoundVoiceADSR(voice_id, adsr);
}

/*
================
pxSoundVoiceDelay
================
*/
void pxSoundVoiceDelay(unsigned int voice_id, unsigned short delay)
{
    PS2SoundVoiceDelay(voice_id, delay);
}

/*
================
pxSoundStartVoice

Plays a sample. A negative pitch and an adsr of 0 leave the sample's own. Returns the number of the voice, negative when none is free
================
*/
int pxSoundStartVoice(unsigned int sample_id, short pitch, short left_volume, short right_volume, unsigned int adsr, unsigned short delay)
{
    int voice;

    voice = AssignSoundToVoice(sample_id);

    if (voice >= 0)
    {
        if (pitch >= 0)
        {
            PS2SoundVoicePitch(voice, pitch);
        }

        PS2SoundVoiceVolume(voice, left_volume, right_volume);

        if (adsr)
        {
            PS2SoundVoiceADSR(voice, adsr);
        }

        PS2SoundVoiceDelay(voice, delay);
    }

    return voice;
}

/*
================
pxSoundStatusVoice

0 when the voice is silent
================
*/
int pxSoundStatusVoice(unsigned int voice_id)
{
    int result;    // our name

    result = PS2SoundStatusVoice(voice_id);

    return result;
}

/*
================
pxSoundStatusAllVoices

0 when all voices are silent
================
*/
int pxSoundStatusAllVoices()
{
    int result;    // our name

    result = PS2SoundStatusAllVoices();

    return result;
}

/*
================
pxSoundStopVoice
================
*/
void pxSoundStopVoice(unsigned int voice_id)
{
    PS2SoundStopVoice(voice_id);
}

/*
================
pxSoundStopAllVoices
================
*/
void pxSoundStopAllVoices()
{
    PS2SoundStopAllVoices();
}

/*
================
pxSoundStopLoopingVoices

Does nothing on the PS2
================
*/
void pxSoundStopLoopingVoices()
{
}

/*
================
pxSoundStreamMedia

What the streams come from
================
*/
void pxSoundStreamMedia(MEDIA_TYPE media)
{
    PS2SoundStreamMedia(media);
}

/*
================
pxSoundInitStreamSystem
================
*/
void pxSoundInitStreamSystem()
{
    PS2SoundInitStream();
}

/*
================
pxSoundUnInitStreamSystem
================
*/
void pxSoundUnInitStreamSystem()
{
    PS2SoundUnInitStream();
}

/*
================
pxSoundPlayStream

Plays a file from the disc
================
*/
void pxSoundPlayStream(int file_id)
{
    PS2SoundPlayStream(file_id);
}

/*
================
pxSoundCueStream

Prepares one, so that it can start at once
================
*/
void pxSoundCueStream(int file_id)
{
    PS2SoundCueStream(file_id);
}

/*
================
pxSoundStopStream
================
*/
void pxSoundStopStream()
{
    PS2SoundStopStream();
}

/*
================
pxSoundPauseStream

Holds the stream and sets its volume in percent
================
*/
void pxSoundPauseStream(int volume)     // our name
{
    PS2SoundPauseStream();
    PS2SoundStreamVolume(volume);
}

/*
================
pxSoundUnPauseStream

Lets the stream go on, with this volume in percent
================
*/
void pxSoundUnPauseStream(int volume)   // our name
{
    PS2SoundUnPauseStream();
    PS2SoundStreamVolume(volume);
}

/*
================
pxSoundLoopStream

Whether the stream begins again at its end
================
*/
void pxSoundLoopStream(int flag)
{
    PS2SoundLoopStream(flag);
}

/*
================
func_0018D180

Returns 1 while the stream is playing, otherwise 0
================
*/
int func_0018D180()
{
    return func_001C0000();
}

/*
================
pxSoundWaitForVoicesToEnd

Lets the voices play to their end
================
*/
void pxSoundWaitForVoicesToEnd()
{
    pxSoundStopLoopingVoices();

    while (pxSoundStatusAllVoices())
    {
        pxSoundUpdateSystem();
        WaitForAFrame();
    }

    while (pxSoundStatusAllVoices())
    {
    }
}

/*
================
pxSound_ReleaseAllVoices

Waits until all voices are silent, and with bForceStop stops them first
================
*/
void pxSound_ReleaseAllVoices(bool bForceStop)
{
    if (bForceStop)
    {
        pxSoundStopAllVoices();
    }
    pxSoundWaitForVoicesToEnd();
}

/*
================
func_0018D228

Keeps a copy of the entries of a player's samples, for func_0018D248
================
*/
void func_0018D228(int player, int first_sample, int count)
{
    PS2SoundBackupPlayerSounds(player, first_sample, count);
}

/*
================
func_0018D248

Writes that copy back
================
*/
void func_0018D248(int player, int first_sample, int count)
{
    PS2SoundRestorePlayerSounds(player, first_sample, count);
}
