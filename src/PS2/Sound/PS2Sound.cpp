// PS2Sound.cpp -- the sound driver: samples go to the sound chip, and the state of all voices and of the music stream to the second processor

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"
#include "wad.h"

sceSifClientData IOP_Audio_Handle;
SPU_TRANS_DEF spu_transfer_info;    // volatile: its state, which Sound_AsyncCallback changes when the sound library calls it
unsigned char DataToIOP[1024];
void *iop_buffer;
int max_player_sounds;          // how many entries each of player_sounds has room for
SOUND_INFO *soundList;
SOUND_INFO *player_sounds[2];   // our name: what PS2SoundBackupPlayerSounds has copied, for each player
SOUND_INFO_DEF effects_info_list;

/*
================
Send_To_IOP_Audio

Sends a command with at most 1024 bytes of data to the sound program of the second processor, whose answer is written over them. ptr and size
have to be multiples of 16. With retry it waits while the last command is still running. Always returns 0, even when nothing was sent
================
*/
int Send_To_IOP_Audio(void *ptr, int size, int command, int flag, int retry)
{
    int ret;    // never read
    int CurrentStatus;

    do
    {
        CurrentStatus = sceSifCheckStatRpc(&IOP_Audio_Handle.rpcd);

        if (CurrentStatus == 0)
        {
            ret = sceSifCallRpc(&IOP_Audio_Handle, command, flag, ptr, size, ptr, size, NULL, NULL);
            break;
        }
    }
    while (retry);

    return 0;
}

/*
================
Sound_AsyncCallback

Called by the sound library when a transfer to the sound chip has ended: Sound_ProcessAsyncUpload goes on with the next step
================
*/
void Sound_AsyncCallback(void *)
{
    spu_transfer_info.state++;
}

/*
================
PS2SoundSystemInitialise

Reserves memory of the second processor, connects to its sound program and makes the list for effect_count samples. For each of the
two players there is room for a copy of player_sound_count entries of it (PS2SoundBackupPlayerSounds)
================
*/
void PS2SoundSystemInitialise(int effect_count, int player_sound_count)    // the second one is our name
{
    int i;

    if (sceSifInitIopHeap() < 0)
    {
        printf("Failed to init IOP Heap\n");
    }

    iop_buffer = sceSifAllocIopHeap(0x80000);
    Memory_SetBlock(IOP_MEM, (char *) iop_buffer, 0x80000, 1, 0);

    if (sceSdRemoteInit() == -1)
    {
        printf("Error Initialising sound\n");
        return;
    }

    while (1)
    {
        if (sceSifBindRpc(&IOP_Audio_Handle, 0x12345, 0) < 0)
        {
            printf("error: sceSifBindRpc \n");
            ASSERT_M(1==0, 385);
        }

        // Give the second processor time before asking again
        i = 10000;
        while (i--)
        {
        }

        if (IOP_Audio_Handle.serve)
        {
            break;
        }
    }

    Send_To_IOP_Audio(DataToIOP, sizeof(DataToIOP), 1, 0, 1);

    Memory_SetBlock(SPU1_MEM, (char *) 0x5010, 0x1BAFF0, 1, 0);

    spu_transfer_info.state = 0;

    sceSdCallBack(Sound_AsyncCallback);

    soundList = (SOUND_INFO *) MEMORY_ALLOC(PROTECTED_LOW_MEM, effect_count * sizeof(SOUND_INFO), 480);

    max_player_sounds = player_sound_count;

    for (i = 0; i < 2; i++)
    {
        player_sounds[i] = (SOUND_INFO *) MEMORY_ALLOC(PROTECTED_LOW_MEM, max_player_sounds * sizeof(SOUND_INFO), 492);
    }
}

/*
================
PS2SoundSystemUnInitialise

Frees the memory of the second processor
================
*/
void PS2SoundSystemUnInitialise()
{
    sceSifFreeIopHeap(iop_buffer);
}

/*
================
Sound_GetPitchValue

The pitch with which the sound chip plays a sample at its own frequency: 0x1000 is 48000 Hz
================
*/
int Sound_GetPitchValue(VAG_HEADER *VagHdr)
{
    int type = 0;
    int value;

    if (type == 0)
    {
        value = SWAP_BYTES(VagHdr->sampleFreq) * 0x1000 / 48000;
    }
    else
    {
        value = VagHdr->sampleFreq * 0x1000 / 48000;
    }

    return value;
}

/*
================
Sound_StartAsyncUpload

Prepares the transfer of a sample to the sound chip, into the block mem. Writes its pitch to *pitch. buffer has to stay until
Sound_ProcessAsyncUpload is through
================
*/
void Sound_StartAsyncUpload(char *buffer, unsigned short *pitch, int size, int mem)
{
    VAG_HEADER *vag_ptr = (VAG_HEADER *) buffer;

    *pitch = Sound_GetPitchValue(vag_ptr);

    spu_transfer_info.size = size;
    spu_transfer_info.ee_buffer = buffer + sizeof(VAG_HEADER);
    spu_transfer_info.spu_mem = mem;
    spu_transfer_info.spu_buffer = NULL;
    spu_transfer_info.state = 1;
}

/*
================
Sound_ProcessAsyncUpload

Does the next step of a transfer: reserve memory, copy the sample to the second processor, from there to the sound chip, free the memory between.
Returns the address in the sound chip's memory when all is done, 0 as long as it isn't
================
*/
int Sound_ProcessAsyncUpload()
{
    int size;
    int value = 0;
    char *ptr;

    switch (spu_transfer_info.state)
    {
    case 0:
        value = (int) spu_transfer_info.spu_buffer;
        break;
    case 1:
        spu_transfer_info.iop_buffer = MEMORY_ALLOC(IOP_MEM, spu_transfer_info.size, 796);
        spu_transfer_info.spu_buffer = MEMORY_ALLOC(spu_transfer_info.spu_mem, spu_transfer_info.size, 800);
        spu_transfer_info.state++;
        break;
    case 2:
        ptr = MEMORY_ALLOC(HIGH_MEM, spu_transfer_info.size, 817);
        memcpy(ptr, spu_transfer_info.ee_buffer, spu_transfer_info.size);
        FlushCache(0);

        sceSdTransToIOP(ptr, spu_transfer_info.iop_buffer, spu_transfer_info.size, 1);

        ptr = MEMORY_FREE(HIGH_MEM, spu_transfer_info.size, 841);

        // The copy is made already, so state 3, waiting for it, is left out
        spu_transfer_info.state += 2;
        break;
    case 3:
        break;
    case 4:
        FlushCache(0);

        size = (spu_transfer_info.size + 63) & ~0x3F;

        // Wait for the transfer before this one, start this one, and wait for it
        if (sceSdRemote(1, rSdVoiceTransStatus, 0, 1) == -1)
        {
            printf("Complete SPU2 Transfer Failed\n");
        }

        if (sceSdRemote(1, rSdVoiceTrans, 0, 0, spu_transfer_info.iop_buffer, spu_transfer_info.spu_buffer, size) == -1)
        {
            printf("Failed to Transfer to SPU2\n");
        }

        if (sceSdRemote(1, rSdVoiceTransStatus, 0, 1) == -1)
        {
            printf("Complete SPU2 Transfer Failed\n");
        }

        // And so state 5 isn't needed either
        spu_transfer_info.state += 2;
        break;
    case 5:
        break;
    case 6:
        spu_transfer_info.iop_buffer = MEMORY_FREE(IOP_MEM, spu_transfer_info.size, 940);
        spu_transfer_info.state = 0;
        break;
    }

    return value;
}

/*
================
AddSoundToList

Enters a sample under its number. Always returns true
================
*/
bool AddSoundToList(SOUND_INFO *theSound, int sound)
{
    memcpy(&soundList[sound], theSound, sizeof(soundList[sound]));

    return true;
}

/*
================
AssignSoundToVoice

Takes the first free voice for a sample, with the sample's own pitch. Returns the voice, or -1 when all 48 are in use
================
*/
int AssignSoundToVoice(unsigned int theSoundNum)
{
    unsigned int voiceNum;
    SOUND_INFO *sound_p;
    VOICE_INFO_DEF *voice_p = effects_info_list.voices;

    for (voiceNum = 0; voiceNum < 48; voiceNum++)
    {
        if ((voice_p->flags & 1) == 0)
        {
            memset(voice_p, 0, sizeof(*voice_p));
            voice_p->flags |= 1;
            break;
        }

        voice_p++;
    }

    if (voiceNum == 48)
    {
        return -1;
    }

    sound_p = &soundList[theSoundNum];

    voice_p->address = sound_p->soundAddr;
    voice_p->pitch = sound_p->pitch;
    voice_p->adsr = 0xF1FC0;

    return voiceNum;
}

/*
================
PS2SoundAddSample

Copies a sample to the sound chip, into the block mem, and enters it under the number sound. Waits until it is there. Returns 1, or 0 when it
couldn't be entered
================
*/
int PS2SoundAddSample(void *buffer, int sound, int mem)
{
    int length;
    VAG_HEADER *theHeader = (VAG_HEADER *) buffer;
    SOUND_INFO theSound;

    length = SWAP_BYTES(theHeader->dataSize);

    Sound_StartAsyncUpload((char *) buffer, &theSound.pitch, length, mem);

    do
    {
        theSound.soundAddr = Sound_ProcessAsyncUpload();
    }
    while (theSound.soundAddr == 0);

    if (!AddSoundToList(&theSound, sound))
    {
        return 0;
    }

    return 1;
}

/*
================
PS2SoundUpdateSystem

Sends the state of all voices and of the stream to the second processor and gets back what has changed there. What the functions below set has no
effect before
================
*/
void PS2SoundUpdateSystem()
{
    Send_To_IOP_Audio(&effects_info_list, sizeof(effects_info_list), 2, 0, 1);
}

/*
================
PS2SoundSetMode
================
*/
void PS2SoundSetMode(SOUND_MODE mode)
{
    effects_info_list.general.audio_mode = mode;
}

/*
================
PS2SoundEffectVolume

The volume of all effects in percent. It counts for the voices whose volume is set afterwards
================
*/
void PS2SoundEffectVolume(int volume)
{
    effects_info_list.general.effect_volume = volume;
}

/*
================
PS2SoundStreamVolume

The volume of the music stream in percent. 100 is half of the sound chip's highest volume; a negative one counts twice as much
================
*/
void PS2SoundStreamVolume(int volume)
{
    if (volume >= 0)
    {
        volume = volume * 0x1FFF / 100;
    }
    else
    {
        volume = volume * 0x3FFF / 100;
    }

    effects_info_list.general.stream_volume = volume;
}

/*
================
PS2SoundMasterVolume

The volume of everything in percent
================
*/
void PS2SoundMasterVolume(int volume)
{
    volume = volume * 0x3FFF / 100;

    effects_info_list.general.master_volume = volume;
}

/*
================
ScaleEffectChannelVolume

Turns the volume of a voice from percent, -100 to 100, to the numbers of the sound chip, with the volume of all effects in it
================
*/
void ScaleEffectChannelVolume(short *volume)
{
    int temp = *volume;

    temp = temp * effects_info_list.general.effect_volume / 100;
    temp = temp * 0x3FFF / 100;
    temp &= 0x7FFF;

    *volume = temp;
}

/*
================
PS2SoundVoiceVolume

Sets the volume of a voice in percent, -100 to 100. In mono both sides get the mean
================
*/
void PS2SoundVoiceVolume(unsigned int voiceNum, short left_volume, short right_volume)
{
    int temp;
    VOICE_INFO_DEF *voice;

    if (left_volume < -100 || left_volume > 100 || right_volume < -100 || right_volume > 100)
    {
        ASSERT_M(1==0, 1268);
    }

    voice = &effects_info_list.voices[voiceNum];

    ScaleEffectChannelVolume(&left_volume);
    ScaleEffectChannelVolume(&right_volume);

    if (effects_info_list.general.audio_mode == Sound_Mono)
    {
        temp = (left_volume + right_volume) / 2;
        left_volume = temp;
        right_volume = temp;
    }

    voice->left_volume = left_volume;
    voice->right_volume = right_volume;
}

/*
================
PS2SoundVoicePitch

Sets the pitch of a voice. 128 is 48000 Hz
================
*/
void PS2SoundVoicePitch(unsigned int voiceNum, unsigned short pitch)
{
    VOICE_INFO_DEF *voice = &effects_info_list.voices[voiceNum];

    voice->pitch = pitch << 5;
}

/*
================
PS2SoundVoiceADSR

Sets how the volume of a voice rises and falls (attack, decay, sustain, release), in the packed form of the sound chip
================
*/
void PS2SoundVoiceADSR(int voice, unsigned int adsr)
{
    VOICE_INFO_DEF *voice_p = &effects_info_list.voices[voice];

    voice_p->adsr = adsr;
}

/*
================
PS2SoundVoiceDelay

Sets how long a voice waits before it starts
================
*/
void PS2SoundVoiceDelay(int voice, unsigned short delay)
{
    VOICE_INFO_DEF *voice_p = &effects_info_list.voices[voice];

    voice_p->start_delay = delay;
}

/*
================
PS2SoundStatusVoice

Returns 1 while the voice is playing. guess: 8 in the flags means that it has ended
================
*/
int PS2SoundStatusVoice(int voice)
{
    int flag;
    VOICE_INFO_DEF *voice_p = &effects_info_list.voices[voice];

    if (!(voice_p->flags & 8))
    {
        flag = 1;
    }
    else
    {
        flag = 0;
    }

    return flag;
}

/*
================
PS2SoundStatusAllVoices

Returns 1 while any voice is playing, otherwise 0
================
*/
int PS2SoundStatusAllVoices()
{
    int i;
    int flag = 0;
    VOICE_INFO_DEF *voice_p;

    voice_p = effects_info_list.voices;

    for (i = 0; i < 48; i++)
    {
        if (voice_p->flags && !(voice_p->flags & 8))
        {
            flag |= 1;
        }

        voice_p++;
    }

    return flag;
}

/*
================
PS2SoundStopVoice

Asks the second processor to stop the voice
================
*/
void PS2SoundStopVoice(int voice)
{
    VOICE_INFO_DEF *voice_p = &effects_info_list.voices[voice];

    voice_p->flags |= 0x10;
}

/*
================
PS2SoundStopAllVoices

Asks the second processor to stop all voices
================
*/
void PS2SoundStopAllVoices()
{
    int i;

    for (i = 0; i < 48; i++)
    {
        PS2SoundStopVoice(i);
    }
}

/*
================
PS2SoundStreamMedia

Tells the stream whether the disc is a CD or a DVD
================
*/
void PS2SoundStreamMedia(MEDIA_TYPE media)
{
    effects_info_list.stream.media = media;
}

/*
================
PS2SoundInitStream
================
*/
void PS2SoundInitStream()
{
    effects_info_list.stream.flags |= 1;
}

/*
================
PS2SoundUnInitStream
================
*/
void PS2SoundUnInitStream()
{
    effects_info_list.stream.flags &= ~1;
}

/*
================
PS2SoundPlayStream

Plays the file as the music stream
================
*/
void PS2SoundPlayStream(int file_id)
{
    GetAsyncFileSize(file_id);

    effects_info_list.stream.start_sector = cd_load_info.sector;
    effects_info_list.stream.sector_length = cd_load_info.length;
    effects_info_list.stream.flags |= 2;
}

/*
================
PS2SoundCueStream

Prepares the file as the music stream without playing it yet
================
*/
void PS2SoundCueStream(int file_id)
{
    GetAsyncFileSize(file_id);

    effects_info_list.stream.start_sector = cd_load_info.sector;
    effects_info_list.stream.sector_length = cd_load_info.length;
    effects_info_list.stream.flags |= 8;
}

/*
================
PS2SoundStopStream
================
*/
void PS2SoundStopStream()
{
    effects_info_list.stream.flags &= ~2;
}

/*
================
PS2SoundPauseStream
================
*/
void PS2SoundPauseStream()
{
    effects_info_list.stream.flags |= 0x20;
}

/*
================
PS2SoundUnPauseStream
================
*/
void PS2SoundUnPauseStream()
{
    effects_info_list.stream.flags &= ~0x20;
}

/*
================
PS2SoundLoopStream

Whether the stream starts again at its end
================
*/
void PS2SoundLoopStream(int flag)
{
    if (flag == 0)
    {
        effects_info_list.stream.flags &= ~0x40;
    }
    else
    {
        effects_info_list.stream.flags |= 0x40;
    }
}

/*
================
func_001C0000

Returns 1 while the stream is playing, otherwise 0. 2 in the flags is set by PS2SoundPlayStream; guess: 4 comes from the second processor when it has begun
================
*/
int func_001C0000()
{
    return (effects_info_list.stream.flags & 6) != 0;
}

/*
================
PS2SoundBackupPlayerSounds

Keeps a copy of the entries of a player's samples, count of them from first_sound on, for PS2SoundRestorePlayerSounds
================
*/
void PS2SoundBackupPlayerSounds(int player, int first_sound, int count)
{
    PX_ASSERT(count <= max_player_sounds, 1674);

    memcpy(player_sounds[player], &soundList[first_sound], count * sizeof(SOUND_INFO));
}

/*
================
PS2SoundRestorePlayerSounds

Writes the copy back into the list. first_sound can be another number than before
================
*/
void PS2SoundRestorePlayerSounds(int player, int first_sound, int count)
{
    PX_ASSERT(count <= max_player_sounds, 1684);

    memcpy(&soundList[first_sound], player_sounds[player], count * sizeof(SOUND_INFO));
}
