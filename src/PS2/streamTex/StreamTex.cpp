// StreamTex.cpp -- textures that move: small films in memory, whose pictures the IPU decodes into a texture. After the sample for the IPU by Sony

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

#define MAX_TEX_BLOCKS 256                      // our name: room for a picture of 256 by 256 pixels, in blocks of 16 by 16
#define PATH3_TAG_SIZE (MAX_TEX_BLOCKS * 0xC0 + 0x100)    // our name: bytes of the packet that loads a picture
#define CSC_BUFF_SIZE 0x80000                   // our name: bytes for a decoded picture
#define MAX_DMA_SIZE 0xFFFF0                    // our name: bytes that one DMA tag can send
#define BS_BUFFER_SIZE (MAX_DMA_SIZE * 4)       // our name: bytes of a file that openFileForStreamRead reads

static void setLoadImageTagsGeneral(unsigned int *tags, void *image, int skip, IDEC_MOVIE movie);
static void setDMAscTag(unsigned int *p, unsigned int spr, void *addr, unsigned int irq, unsigned int id,
        unsigned int pce, unsigned int qwc);
static void setGIFtag(unsigned int *p, unsigned long regs, unsigned int nreg, unsigned int flg, unsigned int prim,
        unsigned int pre, unsigned int eop, unsigned int nloop);
static void setBITBLTBUF(unsigned int *p, unsigned int dbp, unsigned int dbw, unsigned int dpsm);
static void setTRXPOS(unsigned int *p, unsigned int dir, unsigned int dsax, unsigned int dsay);
static void setTRXREG(unsigned int *p, unsigned int rrw, unsigned int rrh);
static void setTRXDIR(unsigned int *p, unsigned int xdir);

sceIpuRGB32 *g_pCscBuff = NULL;
ASYNC_FILE_DEF g_FileInfo;

/*
================
scTag

Writes a DMA tag: address, kind (id) and number of quadwords
================
*/
inline void scTag(unsigned int *p, void *addr, unsigned int id, unsigned int qwc)    // our name
{
    *(unsigned long *) p = ((unsigned long) (unsigned int) addr << 32) | ((unsigned long) id << 28) | (unsigned long) qwc;
}

/*
================
LoadStreamTexFile

Loads a film into low memory, with the packet and the DMA tags for it. InitStreamTex must have been called
================
*/
int LoadStreamTexFile(int iFileId, IDEC_MOVIE *pMovieInfo)
{
    char cBsName[128];    // unused, but recorded
    int size;
    int result;    // our name

    pMovieInfo->path3tag = (unsigned int *) Memory_CurrentBlock(LOW_MEM);
    printf("path3tag( LOW_MEM ) = %x\n", pMovieInfo->path3tag);

    MEMORY_ALLOC(LOW_MEM, PATH3_TAG_SIZE, 112);
    printf("path3tag size = %d\n", PATH3_TAG_SIZE);

    pMovieInfo->cscBuff = g_pCscBuff;

    result = readFile(iFileId, pMovieInfo, &pMovieInfo->datasize);

    if (!result)
    {
        printf("Failed to load file");
        ASSERT(1 == 0, 130);
    }

    pMovieInfo->bsTags = (unsigned int *) Memory_CurrentBlock(LOW_MEM);
    printf("bsTags( LOW_MEM ) = %x\n", pMovieInfo->bsTags);

    size = pMovieInfo->datasize / MAX_DMA_SIZE + 1;
    size *= 16;
    MEMORY_ALLOC(LOW_MEM, size, 138);
    printf("bsTags size = %d\n", size);

    ReadIPUHeader(pMovieInfo, pMovieInfo->bsData, pMovieInfo->iTex);
}

/*
================
InitStreamTex

Prepares the IPU, and the memory for the picture, which all films share
================
*/
void InitStreamTex()
{
    sceIpuInit();

    if (!g_pCscBuff)
    {
        g_pCscBuff = (sceIpuRGB32 *) Memory_CurrentBlock(LOW_MEM);
        printf("cscBuff( LOW_MEM ) = %x\n", g_pCscBuff);

        MEMORY_ALLOC(LOW_MEM, CSC_BUFF_SIZE, 159);
        printf("cscBuff size = %d\n", CSC_BUFF_SIZE);
    }
}

/*
================
DeInitStreamTex
================
*/
void DeInitStreamTex()
{
    if (g_pCscBuff)
    {
        MEMORY_FREE(LOW_MEM, CSC_BUFF_SIZE, 173);
        g_pCscBuff = NULL;
    }
}

/*
================
DestroyStreamTex

Frees what LoadStreamTexFile took
================
*/
void DestroyStreamTex(IDEC_MOVIE *pMovieInfo)
{
    if (pMovieInfo->datasize)
    {
        MEMORY_FREE(LOW_MEM, pMovieInfo->datasize, 188);

        MEMORY_FREE(LOW_MEM, (pMovieInfo->datasize / MAX_DMA_SIZE + 1) * 16, 192);

        MEMORY_FREE(LOW_MEM, PATH3_TAG_SIZE, 196);

        printf("Free stream texture memory, Memory Pointer = %d \n", Memory_CurrentBlock(LOW_MEM));

        pMovieInfo->datasize = 0;
    }
}

/*
================
SetStreamTexInfo

Makes the packet for the picture and the DMA tags for the data, which begin behind a header of 16 bytes
================
*/
void SetStreamTexInfo(IDEC_MOVIE *pMovieInfo)
{
    setLoadImageTags(pMovieInfo->path3tag, pMovieInfo->cscBuff, *pMovieInfo);

    setToIPUtags(pMovieInfo->bsTags, pMovieInfo->bsData + 16, pMovieInfo->datasize);
}

/*
================
RestartStreamTex

Resets the IPU, sets its tables, and begins with the film's first picture
================
*/
void RestartStreamTex(IDEC_MOVIE *pMovieInfo)
{
    *IPU_CTRL = 0x40000000;
    sceIpuSync(0, 0);

    *IPU_CMD = 0;
    sceIpuSync(0, 0);

    *IPU_CMD = 0x90100002;
    sceIpuSync(0, 0);

    setDMAtoIPU(pMovieInfo->bsTags);

    pMovieInfo->frame_cnt = 0;
}

/*
================
StartDecTex

Starts the decoding of the next picture. EndDecTex waits for it
================
*/
void StartDecTex(IDEC_MOVIE *pMovieInfo)
{
    unsigned int flag;

    if (pMovieInfo->frame_cnt)
    {
        sceIpuRestartDMA(&pMovieInfo->env);
    }
    else
    {
        RestartStreamTex(pMovieInfo);
    }

    pMovieInfo->frame_cnt++;

    setDMAfromIPU(pMovieInfo->cscBuff, pMovieInfo->mbx * pMovieInfo->mby);

    flag = getFlags();

    *IPU_CTRL = (flag & ~4) << 16;

    *IPU_CMD = 0x10010000 | ((flag >> 2) & 1) << 24;
}

/*
================
EndDecTex

Waits until the picture is decoded, keeps the state of the IPU for the next one, and loads the texture
================
*/
void EndDecTex(IDEC_MOVIE *pMovieInfo)
{
    sceIpuSync(0, 0);

    while ((*D3_CHCR >> 8) & 1)
    {
    }

    *IPU_CMD = 0x40000020;
    sceIpuSync(0, 0);

    sceIpuStopDMA(&pMovieInfo->env);

    sceGsSyncPath(0, 0);

    loadImage(pMovieInfo->path3tag);
}

/*
================
openFileForStreamRead

Opens a film that is read from the disc piece by piece, and reads the first. Returns 0 if it can't
================
*/
int openFileForStreamRead(int iFileId, IDEC_MOVIE *pMovieInfo)
{
    int fd;
    int readcount;
    char cBsName[128];
    int size;

    CreateFileName(cBsName, iFileId, 3);

    pMovieInfo->fd = -1;
    pMovieInfo->readsize = 0;
    pMovieInfo->freebuflen = 0;
    pMovieInfo->freebufnum = -1;

    // BUG: the number of the file is only in pMovieInfo->fd. fd, which all that follows takes, never gets a value
    pMovieInfo->fd = sceOpen(cBsName, SCE_RDONLY);
    if (pMovieInfo->fd < 0)
    {
        printf("Cannot open %s\n", cBsName);
        pMovieInfo->fd = -1;
        return 0;
    }

    pMovieInfo->datasize = sceLseek(fd, 0, SCE_SEEK_END);
    if (pMovieInfo->datasize < 0)
    {
        printf("sceLseek() fails (%s)\n", cBsName);
        sceClose(fd);
        pMovieInfo->fd = -1;
        return 0;
    }

    if (sceLseek(fd, 0, SCE_SEEK_SET) < 0)
    {
        printf("sceLseek() fails (%s)\n", cBsName);
        sceClose(fd);
        pMovieInfo->fd = -1;
        return 0;
    }

    pMovieInfo->bsData = (unsigned char *) Memory_CurrentBlock(LOW_MEM);
    printf("bsData( LOW_MEM ) = %x\n", pMovieInfo->bsData);

    size = BS_BUFFER_SIZE;
    MEMORY_ALLOC(LOW_MEM, size, 343);
    printf("bsData ring buffer size = %d\n", size);

    printf("read %s(%dbytes) ... wait ...\n", cBsName, size);

    readcount = sceRead(fd, pMovieInfo->bsData, size);
    if (readcount != size)
    {
        MEMORY_FREE(LOW_MEM, size, 353);
        printf("Cannot read %s\n", cBsName);
        sceClose(fd);
        pMovieInfo->fd = -1;
        return 0;
    }

    pMovieInfo->readsize = readcount;
    printf("ready to read\n");

    return 1;
}

/*
================
resetOpenFile

Begins with such a film again
================
*/
int resetOpenFile(IDEC_MOVIE *pMovieInfo)
{
    int fd = pMovieInfo->fd;
    int readcount;
    int size;

    pMovieInfo->readsize = 0;
    pMovieInfo->freebuflen = 0;
    pMovieInfo->freebufnum = -1;

    if (fd < 0)
    {
        return 0;
    }

    if (sceLseek(fd, 0, SCE_SEEK_SET) < 0)
    {
        sceClose(fd);
        pMovieInfo->fd = -1;
        return 0;
    }

    size = BS_BUFFER_SIZE;
    printf("read (%dbytes) ... wait ...\n", size);

    readcount = sceRead(fd, pMovieInfo->bsData, size);
    if (readcount != size)
    {
        MEMORY_FREE(LOW_MEM, size, 405);
        sceClose(fd);
        pMovieInfo->fd = -1;
        return 0;
    }

    pMovieInfo->readsize = readcount;
    printf("ready to read\n");

    return 1;
}

/*
================
readDataToBuf

Does nothing. guess: it was to read the next piece
================
*/
int readDataToBuf(IDEC_MOVIE *pMovieInfo)
{
}

/*
================
readFile

Loads a film into low memory, and waits for it
================
*/
int readFile(int fileId, IDEC_MOVIE *pMovieInfo, int *filesize)
{
    Async_InitList();
    Async_AddToLoadList(fileId, NULL, LOW_MEM, NULL, ProcessLoadedIPU, (ASYNC_FLAGS) 0);
    Async_InitLoad();
    Async_BlockDataLoad();

    pMovieInfo->bsData = (unsigned char *) g_FileInfo.ptr;
    printf("bsData( LOW_MEM ) = %x\n", pMovieInfo->bsData);

    *filesize = g_FileInfo.length;
    printf("bsData size = %d\n", *filesize);

    return 1;
}

/*
================
ProcessLoadedIPU

Is called when the file is there, and keeps where it is
================
*/
int ProcessLoadedIPU(ASYNC_FILE_DEF *file_info_p)
{
    memset(&g_FileInfo, 0, sizeof(g_FileInfo));

    g_FileInfo.length = file_info_p->length;
    g_FileInfo.ptr = file_info_p->ptr;
}

/*
================
setToIPUtags

Makes the chain of DMA tags that sends a film to the IPU
================
*/
void setToIPUtags(unsigned int *tag, unsigned char *p, int size)
{
    int chunksize;
    unsigned char *dmap = p;

    while (size > 0)
    {
        chunksize = size > MAX_DMA_SIZE ? MAX_DMA_SIZE : size;
        size -= chunksize;

        scTag(tag, dmap, size ? 3 : 0, (chunksize + 15) / 16);

        dmap += chunksize;
        tag += 4;
    }
}

/*
================
setDMAtoIPU

Starts the chain
================
*/
void setDMAtoIPU(unsigned int *tag)
{
    *D4_TADR = (unsigned int) tag;
    *D4_QWC = 0;
    *D4_CHCR = 0x105;
}

/*
================
setDMAfromIPU

Where count decoded blocks go
================
*/
void setDMAfromIPU(sceIpuRGB32 *rgb32, int count)
{
    *D3_MADR = (unsigned int) rgb32;
    *D3_QWC = count * sizeof(sceIpuRGB32) / 16;
    *D3_CHCR = 0x100;
}

/*
================
setDMAfromIPU16Bit

The same for pictures with 16 bits for each pixel
================
*/
void setDMAfromIPU16Bit(sceIpuRGB16 *rgb16, int count)
{
    *D3_MADR = (unsigned int) rgb16;
    *D3_QWC = count * sizeof(sceIpuRGB16) / 16;
    *D3_CHCR = 0x100;
}

/*
================
ReadIPUHeader

Takes the size and the number of the pictures from a film's header, and the place of the texture. tw and th are the logarithms of its size
================
*/
void ReadIPUHeader(IDEC_MOVIE *movie, unsigned char *fileData, unsigned int texbp)
{
    movie->width = ((unsigned short *) fileData)[4];
    movie->height = ((unsigned short *) fileData)[5];
    movie->nframes = ((unsigned int *) fileData)[3];
    movie->mbx = movie->width >> 4;
    movie->mby = movie->height >> 4;
    movie->origin_x = 0;
    movie->origin_y = 0;
    movie->texbp = texbp;
    movie->texbw = movie->width >> 6;

    if (movie->width > 512)
    {
        printf("too big width\n");
        ASSERT(1 == 0, 596);
    }

    // BUG: these four keep their values from call to call, so after a small film a larger one gets the small one's tw and th
    while (1)
    {
        static int half = 512;
        static int tw = 10;

        if (movie->width > half)
        {
            movie->tw = tw;
            break;
        }
        half >>= 1;
        tw--;
    }

    if (movie->height > 256)
    {
        printf("too big HEIGHT\n");
        ASSERT(1 == 0, 612);
    }

    while (1)
    {
        static int half = 256;
        static int th = 9;

        if (movie->height > half)
        {
            movie->th = th;
            break;
        }
        half >>= 1;
        th--;
    }
}

/*
================
getFlags

The first byte of a picture has the IPU's flags. The command FDEC reads it
================
*/
unsigned int getFlags()
{
    unsigned int ret;

    *IPU_CMD = 0x40000000;
    sceIpuSync(0, 0);

    ret = *IPU_CMD;
    ret >>= 24;
    sceIpuSync(0, 0);

    *IPU_CMD = 0x40000008;
    sceIpuSync(0, 0);

    return ret;
}

/*
================
setLoadImageTags

Makes the packet that loads a decoded picture into its texture
================
*/
void setLoadImageTags(unsigned int *tags, void *image, IDEC_MOVIE movie)
{
    setLoadImageTagsGeneral(tags, image, sizeof(sceIpuRGB32), movie);
}

/*
================
setLoadImageTagsGeneral

The same for blocks that are skip bytes apart: one of 16 by 16 pixels at a time, line by line
================
*/
static void setLoadImageTagsGeneral(unsigned int *tags, void *image, int skip, IDEC_MOVIE movie)
{
    unsigned int *p;
    unsigned int dbp;
    unsigned int dbw;
    int mbx;
    int mby;
    int i;
    int j;

    mbx = movie.width >> 4;
    mby = movie.height >> 4;

    dbp = movie.texbp;
    dbw = movie.texbw;

    p = (unsigned int *) ((unsigned int) tags | 0x20000000);

    setDMAscTag(p, 0, NULL, 0, 1, 0, 3);
    p += 4;
    setGIFtag(p, SCE_GIF_PACKED_AD, 1, 0, 0, 0, 0, 2);
    p += 4;
    setBITBLTBUF(p, dbp, dbw, SCE_GS_PSMCT32);
    p += 4;
    setTRXREG(p, 16, 16);
    p += 4;

    for (j = 0; j < mby; j++)
    {
        for (i = 0; i < mbx; i++)
        {
            int eop = j == mby - 1 && i == mbx - 1 ? 1 : 0;

            setDMAscTag(p, 0, NULL, 0, 1, 0, 4);
            p += 4;
            setGIFtag(p, SCE_GIF_PACKED_AD, 1, 0, 0, 0, 0, 2);
            p += 4;
            setTRXPOS(p, 0, i * 16, j * 16);
            p += 4;
            setTRXDIR(p, 0);
            p += 4;
            setGIFtag(p, 0, 0, 2, 0, 0, eop, 64);
            p += 4;
            setDMAscTag(p, 0, image, 0, 3, 0, 64);
            p += 4;

            image = (char *) image + skip;
        }
    }

    setDMAscTag(p, 0, NULL, 0, 7, 0, 0);
}

/*
================
setDMAscTag

Writes a tag of a DMA chain
================
*/
static void setDMAscTag(unsigned int *p, unsigned int spr, void *addr, unsigned int irq, unsigned int id, unsigned int pce, unsigned int qwc)
{
    *(unsigned long *) p = ((unsigned long) spr << 63) | ((unsigned long) ((unsigned int) addr & 0xFFFFFFF0) << 32) | ((unsigned long) irq << 31)
            | ((unsigned long) id << 28) | ((unsigned long) pce << 26) | (unsigned long) qwc;
}

/*
================
setGIFtag

Writes a tag for the graphics interface
================
*/
static void setGIFtag(unsigned int *p, unsigned long regs, unsigned int nreg, unsigned int flg, unsigned int prim, unsigned int pre, unsigned int eop,
        unsigned int nloop)
{
    p[0] = (eop << 15) | nloop;
    p[1] = (pre << 14) | (prim << 15) | (flg << 26) | (nreg << 28);
    p[2] = regs & 0xFFFFFFFF;
    p[3] = regs >> 32;
}

/*
================
setGIFad

Writes a register of the GS and its value
================
*/
static void setGIFad(unsigned int *p, unsigned int reg, unsigned long value)
{
    p[0] = value & 0xFFFFFFFF;
    p[1] = value >> 32;
    p[2] = reg;
    p[3] = 0;
}

/*
================
setBITBLTBUF

Writes the register for the place in the video memory
================
*/
static void setBITBLTBUF(unsigned int *p, unsigned int dbp, unsigned int dbw, unsigned int dpsm)
{
    unsigned long value = ((unsigned long) dpsm << 56) | ((unsigned long) dbw << 48) | ((unsigned long) dbp << 32);    // our name

    setGIFad(p, SCE_GS_BITBLTBUF, value);
}

/*
================
setTRXPOS

Writes the register for the position there
================
*/
static void setTRXPOS(unsigned int *p, unsigned int dir, unsigned int dsax, unsigned int dsay)
{
    unsigned long value = ((unsigned long) dir << 59) | ((unsigned long) dsay << 48) | ((unsigned long) dsax << 32);    // our name

    setGIFad(p, SCE_GS_TRXPOS, value);
}

/*
================
setTRXREG

Writes the register for the size
================
*/
static void setTRXREG(unsigned int *p, unsigned int rrw, unsigned int rrh)
{
    unsigned long value = ((unsigned long) rrh << 32) | (unsigned long) rrw;    // our name

    setGIFad(p, SCE_GS_TRXREG, value);
}

/*
================
setTRXDIR

Writes the register that starts the transfer
================
*/
static void setTRXDIR(unsigned int *p, unsigned int xdir)
{
    setGIFad(p, SCE_GS_TRXDIR, xdir);
}

/*
================
loadImage

Sends the packet that setLoadImageTags made
================
*/
void loadImage(unsigned int *tags)
{
    *D2_TADR = (unsigned int) tags;
    *D2_QWC = 0;
    *D2_CHCR = 0x105;
}

/*
================
loadTexture

Loads a picture of 256 by 256 pixels that is stored line by line
================
*/
void loadTexture(IDEC_MOVIE *pMovieInfo, u_long128 *pBuff)
{
    sceGsLoadImage loadImage;
    sceGsStoreImage storeImage;    // unused, but recorded

    sceGsSetDefLoadImage(&loadImage, pMovieInfo->texbp, 4, SCE_GS_PSMCT32, 0, 0, 256, 256);
    FlushCache(WRITEBACK_DCACHE);
    sceGsExecLoadImage(&loadImage, pBuff);
    sceGsSyncPath(0, 0);
}

/*
================
SetStreamTexSprInfo

Where the film is drawn on the screen
================
*/
void SetStreamTexSprInfo(IDEC_MOVIE *pMovieInfo, int x, int y, int w, int h)
{
    pMovieInfo->spr_x = x;
    pMovieInfo->spr_y = y;
    pMovieInfo->spr_w = w;
    pMovieInfo->spr_h = h;
}
