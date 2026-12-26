// mpegmovie.cpp -- plays a film of the disc on the whole screen: memory, reading, the threads and the end (from Sony's sample film player)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

static unsigned int movie(char *name);
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file);
static int isAudioOK();
static int initAll(char *bsfilename);
static void termAll();
static void defMain();

int isWithAudio = 1;
char *commandname = NULL;
char *VERSION = "1.2";
VoBuf voBuf;
unsigned int g_SndVol;
VoData *voBufData;
VoTag *voBufTag;
u_long128 *viBufTag;
unsigned char *mpegWork;
u_long128 *viBufData;
TimeStamp *timeStamp;
unsigned char *audioBuff;
char *defStack;
char *videoDecStack;
ReadBuf *readBuf;
unsigned char *readBufData;
int videoDecTh;
int defaultTh;
StrFile infile;
VideoDec videoDec;
AudioDec audioDec;
int frd;
unsigned int controller_val;
sceGsDBuff db;

/*
================
Alloc_Buf

Gets the film's memory
================
*/
void Alloc_Buf()
{
    char *start;       // our name
    char *end;         // our name
    int total_size;    // our name; Free_Buf has it

    voBufData = (VoData *) Memory_CurrentBlock(LOW_MEM);
    start = (char *) voBufData;
    printf("LOW_MEM = %x\n", start);
    MEMORY_ALLOC(LOW_MEM, 2 * sizeof(VoData), 121);

    voBufTag = (VoTag *) Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, 2 * sizeof(VoTag), 125);

    viBufTag = (u_long128 *) Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, (64 + 1) * sizeof(u_long128), 129);

    mpegWork = (unsigned char *) Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, 320 * 240 * 9 / 2 + 5992, 133);

    viBufData = (u_long128 *) Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, 64 * 2048, 137);

    timeStamp = (TimeStamp *) Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, 128 * sizeof(TimeStamp), 141);

    audioBuff = (unsigned char *) Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, 48 * 1024, 145);

    defStack = Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, 2048, 149);

    videoDecStack = Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, 16 * 1024, 153);

    readBufData = (unsigned char *) Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, 320 * 1024, 157);

    readBuf = (ReadBuf *) Memory_CurrentBlock(LOW_MEM);
    MEMORY_ALLOC(LOW_MEM, sizeof(ReadBuf), 161);

    end = Memory_CurrentBlock(LOW_MEM);
    total_size = (end - start) / 1024;
    printf("Total assigned memory size = %d k\n", total_size);
}

/*
================
Free_Buf

Frees it, the last piece first
================
*/
void Free_Buf()
{
    int total_size;

    total_size = (int) Memory_CurrentBlock(LOW_MEM);

    MEMORY_FREE(LOW_MEM, sizeof(ReadBuf), 178);
    MEMORY_FREE(LOW_MEM, 320 * 1024, 179);
    MEMORY_FREE(LOW_MEM, 16 * 1024, 180);
    MEMORY_FREE(LOW_MEM, 2048, 181);
    MEMORY_FREE(LOW_MEM, 48 * 1024, 182);
    MEMORY_FREE(LOW_MEM, 128 * sizeof(TimeStamp), 183);
    MEMORY_FREE(LOW_MEM, 64 * 2048, 184);
    MEMORY_FREE(LOW_MEM, 320 * 240 * 9 / 2 + 5992, 185);
    MEMORY_FREE(LOW_MEM, (64 + 1) * sizeof(u_long128), 186);
    MEMORY_FREE(LOW_MEM, 2 * sizeof(VoTag), 187);
    MEMORY_FREE(LOW_MEM, 2 * sizeof(VoData), 188);

    total_size -= (int) Memory_CurrentBlock(LOW_MEM);
    printf("Free_Buff free memory = %d\n", total_size / 1024);
    printf("Freed LOW_MEM = %x\n", Memory_CurrentBlock(LOW_MEM));
}

/*
================
mpegmovie

Plays a film. Returns -1 if it was ended with the start button, or else 0
================
*/
int mpegmovie(char *name, unsigned int volume)
{
    unsigned int ret;

    if (G_Pal_Flag)
    {
        DISP_HEIGHT = 512;
    }

    if (DISP_HEIGHT > 240)
    {
        SaveImageFromVram();
    }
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

    if (ret == 0x800)
    {
        return -1;
    }

    return 0;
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

    printf("========================== decode MPEG2 ============= %d ===========\n", count++);

    if (initAll(name))
    {
        readMpeg(&videoDec, readBuf, &infile);
    }

    termAll();

    gPacketInvalidate = 2;

    return controller_val;
}

/*
================
readMpeg

The loop of the film: reads the file, hands it to the decoders and starts the display. Start, square, cross or circle of either pad ends it
================
*/
static int readMpeg(VideoDec *vd, ReadBuf *rb, StrFile *file)
{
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

    writerest = file->size;
    readrest = file->size;
    isStarted = 0;
    button_old = 0;
    pushed = 0;

    while (writerest > 4 && videoDecGetState(vd) != 3)
    {
        for (int i = 0; i < 2; i++)
        {
            controller_val = 0;

            if (scePadRead(i, 0, cdata) > 0)
            {
                controller_val = 0xFFFF ^ ((cdata[2] << 8) | cdata[3]);

                pushed = (button_old ^ controller_val) & controller_val & 0x8E0;
                button_old = controller_val;

                if (button_old)
                {
                    break;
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
    videoDecCreate(&videoDec, mpegWork, 320 * 240 * 9 / 2 + 5992, viBufData, viBufTag, 64, timeStamp, 128);
    audioDecCreate(&audioDec, audioBuff, 48 * 1024, 24 * 1024);

    // BUG: the callbacks want the ring itself, not the address of its pointer. They take the pointer for the ring's memory and defaultTh for its
    // size, and so go wrong when a piece lies over the ring's end
    videoDecSetStream(&videoDec, sceMpegStrM2V, 0, (sceMpegCallback) videoCallback, &readBuf);
    if (isWithAudio)
    {
        videoDecSetStream(&videoDec, sceMpegStrPCM, 0, (sceMpegCallback) pcmCallback, &readBuf);
    }

    voBufCreate(&voBuf, (VoData *) UncAddr(voBufData), voBufTag, 2);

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
static void defMain()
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
