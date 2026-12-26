// ps2Movie.cpp -- plays a film of the disc on the whole screen: memory, reading, the threads and the end (from Sony's sample film player)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"
#include "header_inline.h"

// our name: a buffer that a film needs
typedef struct {
    char **buffer;                                  // 0x0, where its address is kept
    int size;                                       // 0x4
    int type;                                       // 0x8, the memory block that it was taken from
} MOVIE_BUFFER;    // 0xC bytes

const int NUM_PICTURES = 2;         // our name: the pictures that voBuf has room for
const int NUM_MOVIE_BUFFERS = 12;   // our name

static unsigned int movie(char *name);
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file);
static int isAudioOK();
static int initAll(char *bsfilename);
static void termAll();
static void defMain(void *);

int movie_width = 512;          // our name: the size of the film's pictures
int movie_height = 320;         // our name
int isWithAudio = 1;
char *commandname = NULL;
char *VERSION = "1.2";
unsigned int g_SndVol;
int frd;
unsigned int controller_val;
ReadBuf *readBuf;
unsigned char *readBufData;
unsigned char *mpegWork;
u_long128 *viBufData;
u_long128 *viBufTag;
TimeStamp *timeStamp;
unsigned char *audioBuff;
VoData voBufData[NUM_PICTURES];
VoTag *voBufTag;
char *defStack;
int defaultTh;
char *videoDecStack;
int videoDecTh;
sceGsDBuff db;
VoBuf voBuf;
VideoDec videoDec;
StrFile infile;
AudioDec audioDec;

// our name: all that a film needs. The first three are set anew by mpegmovie
MOVIE_BUFFER movie_buffers[NUM_MOVIE_BUFFERS] = {
    { (char **) &voBufData[0].v, movie_width * movie_height * 4 },
    { (char **) &voBufData[1].v, movie_width * movie_height * 4 },
    { (char **) &mpegWork, movie_width * movie_height * 9 / 2 + 5992 },
    { (char **) &readBufData, 320 * 1024 },
    { (char **) &voBufTag, NUM_PICTURES * sizeof(VoTag) },
    { (char **) &viBufTag, (64 + 1) * sizeof(u_long128) },
    { (char **) &viBufData, 64 * 2048 },
    { (char **) &timeStamp, 128 * sizeof(TimeStamp) },
    { (char **) &audioBuff, 48 * 1024 },
    { &defStack, 2048 },
    { &videoDecStack, 16 * 1024 },
    { (char **) &readBuf, sizeof(ReadBuf) }
};

/*
================
Alloc_Buf

Gets the film's memory: each buffer comes from the first block that has room for it, low memory or one of the user blocks, and is cleared
================
*/
void Alloc_Buf()
{
    int total_size = 0;    // our name; Free_Buf has it
    int type;              // our name
    int size;              // our name

    for (int i = 0; i < NUM_MOVIE_BUFFERS; i++)
    {
        size = movie_buffers[i].size;

        if (size < Memory_Available(LOW_MEM))
        {
            *movie_buffers[i].buffer = Memory_CurrentBlock(LOW_MEM);
            movie_buffers[i].type = LOW_MEM;
        }
        else if (size < Memory_Available(USER1_MEM))
        {
            *movie_buffers[i].buffer = Memory_CurrentBlock(USER1_MEM);
            movie_buffers[i].type = USER1_MEM;
        }
        else if (size < Memory_Available(USER2_MEM))
        {
            *movie_buffers[i].buffer = Memory_CurrentBlock(USER2_MEM);
            movie_buffers[i].type = USER2_MEM;
        }
        else if (size < Memory_Available(USER3_MEM))
        {
            *movie_buffers[i].buffer = Memory_CurrentBlock(USER3_MEM);
            movie_buffers[i].type = USER3_MEM;
        }
        else
        {
            printf("No Memory left for Movie Play\n");
            PX_ASSERT(1 == 0, 199);
        }

        type = movie_buffers[i].type;
        MEMORY_ALLOC(type, size, 204);
        memset(*movie_buffers[i].buffer, 0, size);

        total_size += size;
    }

    printf("Alloc_Buff allocate total memory = %d\n", total_size / 1024);
}

/*
================
Free_Buf

Frees it.
BUG: the pieces of a block have to be freed in the opposite order. With this one the sum is right, but not the address that Memory_FreeBlock returns
in between
================
*/
void Free_Buf()
{
    int total_size = 0;
    int type;              // our name
    int size;              // our name

    for (int i = 0; i < NUM_MOVIE_BUFFERS; i++)
    {
        type = movie_buffers[i].type;
        size = movie_buffers[i].size;
        MEMORY_FREE(type, size, 227);

        total_size += size;
    }

    printf("Free_Buff free memory = %d\n", total_size / 1024);
}

/*
================
mpegmovie

Plays a film whose pictures have width by height points. Returns 2 if it was ended with the start button, 1 with cross, or else 0
================
*/
int mpegmovie(char *name, unsigned int volume, int width, int height)     // the last two are our names
{
    unsigned int ret;
    int unknown_14;         // unused
    int unknown_18 = 0;     // never read

    movie_width = width;
    movie_height = height;

    // the three buffers that depend on the size of the picture
    movie_buffers[0].size = movie_width * movie_height * 4;
    movie_buffers[1].size = movie_width * movie_height * 4;
    movie_buffers[2].size = movie_width * movie_height * 9 / 2 + 5992;

    if (G_Pal_Flag)
    {
        DISP_HEIGHT = 512;
    }

    SaveImageFromVram();
    Alloc_Buf();

    ChangeThreadPriority(GetThreadId(), 1);

    sceGsResetPath();
    sceDmaReset(1);

    clearGsMem(0, 0, 0, 640, DISP_HEIGHT);

    sceGsSetDefDBuff(&db, SCE_GS_PSMCT32, 640, DISP_HEIGHT / 2, 0, 0, SCE_GS_CLEAR);
    FlushCache(WRITEBACK_DCACHE);

    g_SndVol = volume;
    ret = movie(name);

    clearGsMem(0, 0, 0, 640, DISP_HEIGHT);

    sceGsResetPath();
    sceDmaReset(1);

    Free_Buf();

    if (DISP_HEIGHT > 240)
    {
        LoadImageToVram();
    }

    if (ret == SCE_PADstart)
    {
        return 2;
    }
    else if (ret == SCE_PADRdown)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/*
================
movie

Plays the film with all that belongs to it. Returns the buttons that were pressed at the end
================
*/
static unsigned int movie(char *name)
{
    static int count = 0;

    controller_val = 0;

    printf("========================== decode MPEG2 ============= %d ===========\n", count++);

    if (initAll(name))
    {
        readMpeg(&videoDec, readBuf, &infile);
    }

    termAll();

    gPacketInvalidate = 2;

    return controller_val;
}

int (*movie_callback)(int) = NULL;    // our name: what func_001B7270 was given

/*
================
func_001B7270

The same as mpegmovie, but callback is asked in each round whether the film goes on. It gets the number of pictures so far, and ends the film with 3,
as cross does, or with 4, as start does
================
*/
int func_001B7270(char *name, unsigned int volume, int width, int height, int (*callback)(int))
{
    int ret;

    movie_callback = callback;
    ret = mpegmovie(name, volume, width, height);
    movie_callback = NULL;

    return ret;
}

/*
================
readMpeg

The loop of the film: reads the file, hands it to the decoders and starts the display. Start, square, cross or circle of either pad ends it,
or movie_callback, if there is one: then the pads aren't read here
================
*/
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file)
{
    unsigned int end_buttons = SCE_PADstart | SCE_PADRleft | SCE_PADRdown | SCE_PADRright;    // our name
    unsigned char *put_ptr;
    unsigned char *get_ptr;
    int putsize;
    int getsize;
    int readrest;
    int writerest;
    int count;
    int proceed;
    int isStarted;
    unsigned int button_old;
    unsigned int pushed;
    unsigned char cdata[32];
    int endless;            // our name: it stays 0

    readrest = file->size;
    writerest = file->size;
    isStarted = 0;
    button_old = 0;
    pushed = 0;
    endless = 0;

    while (endless || (writerest > 4 && videoDecGetState(vd) != 3))
    {
        if (movie_callback)
        {
            int result = (*movie_callback)(vd->mpeg.frameCount);    // our name

            if (result == 3)
            {
                pushed = 1;
                controller_val = SCE_PADRdown;
            }
            else if (result == 4)
            {
                pushed = 1;
                controller_val = SCE_PADstart;
            }
        }
        else
        {
            for (int i = 0; i < 2; i++)
            {
                controller_val = 0;

                if (scePadRead(i, 0, cdata) > 0)
                {
                    controller_val = 0xFFFF ^ ((cdata[2] << 8) | cdata[3]);

                    pushed = (button_old ^ controller_val) & controller_val & end_buttons;
                    button_old = controller_val;

                    if (controller_val)
                    {
                        break;
                    }
                }
            }
        }

        if (pushed && vd->mpeg.frameCount > 10)
        {
            videoDecAbort(&videoDec);
        }

        putsize = readBufBeginPut(rb, &put_ptr);
        if (readrest > 0 && putsize >= 65536)
        {
            count = strFileRead(file, put_ptr, 65536);
            readBufEndPut(rb, count);
            readrest -= count;
        }

        switchThread();

        getsize = readBufBeginGet(rb, &get_ptr);
        if (getsize > 0)
        {
            proceed = sceMpegDemuxPssRing(&vd->mpeg, get_ptr, getsize, rb->data, rb->size);
            readBufEndGet(rb, proceed);
            writerest -= proceed;
        }

        proceedAudio();

        // wait until the pictures' ring is full and the I/O processor has enough sound
        if (!isStarted && voBufIsFull(&voBuf) && isAudioOK())
        {
            startDisplay(1);
            if (isWithAudio)
            {
                audioDecStart(&audioDec);
            }
            isStarted = 1;
        }
    }

    while (!videoDecFlush(vd))
    {
        switchThread();
    }

    while (!videoDecIsFlushed(vd) && videoDecGetState(vd) != 3)
    {
        switchThread();
    }

    endDisplay();
    if (isWithAudio)
    {
        audioDecReset(&audioDec);
    }

    return 1;
}

/*
================
switchThread

Lets the other threads run
================
*/
void switchThread()
{
    RotateThreadReadyQueue(1);
}

/*
================
isAudioOK

Whether there is enough sound to start
================
*/
static int isAudioOK()
{
    return isWithAudio ? audioDecIsPreset(&audioDec) : 1;
}

/*
================
initAll

Prepares the decoders, starts the threads and opens the file. Returns 0 if it can't be opened
================
*/
static int initAll(char *bsfilename)
{
    ThreadParam th_param;

    *D_CTRL |= 0x3;
    *D_STAT = 0x4;

    readBufCreate(readBuf, readBufData);

    sceMpegInit();
    videoDecCreate(&videoDec, mpegWork, movie_width * movie_height * 9 / 2 + 5992, viBufData, viBufTag, 64, timeStamp, 128);
    audioDecCreate(&audioDec, audioBuff, 48 * 1024, 24 * 1024);

    // BUG: the callbacks want the ring itself, not the address of its pointer. They take the pointer for the ring's memory and defaultTh for its
    // size, and so go wrong when a piece lies over the ring's end
    videoDecSetStream(&videoDec, sceMpegStrM2V, 0, (sceMpegCallback) videoCallback, &readBuf);
    if (isWithAudio)
    {
        videoDecSetStream(&videoDec, sceMpegStrPCM, 0, (sceMpegCallback) pcmCallback, &readBuf);
    }

    voBufCreate(&voBuf, (VoData *) UncAddr(voBufData), voBufTag, NUM_PICTURES);

    // a thread that runs when the others wait
    th_param.entry = defMain;
    th_param.stack = defStack;
    th_param.stackSize = 2048;
    th_param.initPriority = 1;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    defaultTh = CreateThread(&th_param);
    StartThread(defaultTh, NULL);

    // and one for the decoder
    th_param.entry = videoDecMain;
    th_param.stack = videoDecStack;
    th_param.stackSize = 16 * 1024;
    th_param.initPriority = 1;
    th_param.gpReg = &_gp;
    th_param.option = 0;
    videoDecTh = CreateThread(&th_param);
    StartThread(videoDecTh, &videoDec);

    videoDec.hid_vblank = AddIntcHandler(INTC_VBLANK_S, vblankHandler, 0);
    EnableIntc(INTC_VBLANK_S);

    videoDec.hid_endimage = AddDmacHandler(DMAC_GIF, handler_endimage, 0);
    EnableDmac(DMAC_GIF);

    if (!strFileOpen(&infile, bsfilename))
    {
        printf("Can't Open file %s\n", bsfilename);
        return 0;
    }

    return 1;
}

/*
================
termAll

Ends all that
================
*/
static void termAll()
{
    *D_CTRL &= ~0x2;

    readBufDelete(readBuf);
    voBufDelete(&voBuf);

    TerminateThread(videoDecTh);
    DeleteThread(videoDecTh);

    TerminateThread(defaultTh);
    DeleteThread(defaultTh);

    DisableDmac(DMAC_GIF);
    RemoveDmacHandler(DMAC_GIF, videoDec.hid_endimage);

    DisableIntc(INTC_VBLANK_S);
    RemoveIntcHandler(INTC_VBLANK_S, videoDec.hid_vblank);

    videoDecDelete(&videoDec);
    audioDecDelete(&audioDec);

    strFileClose(&infile);
}

/*
================
defMain

The thread that runs when the others wait
================
*/
static void defMain(void *)
{
    while (1)
    {
        switchThread();
    }
}

/*
================
ErrMessage

Prints an error
================
*/
void ErrMessage(char *message)
{
    printf("[ Error ] %s\n", message);
}

/*
================
proceedAudio

Sends sound to the I/O processor
================
*/
void proceedAudio()
{
    audioDecSendToIOP(&audioDec);
}

/*
================
SetAudioPlayFlag

Whether the next film has sound
================
*/
void SetAudioPlayFlag(bool bWithAudio)
{
    isWithAudio = bWithAudio;
}
