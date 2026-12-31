#include "mpeg.h"
#include "dma.h"
#include "graph.h"

#define SCRATCHPAD ((u_char *)0x70000000)
#define SCRATCH_BYTES 0x1800
#define WORK_BYTES 0x300
#define DMA_AREA_BYTES (SCRATCH_BYTES + WORK_BYTES)
#define IPU_MAX_TRANSFER 0xfff40
#define MAX_VERTICAL_SIZE 2800
#define CHROMA_420 1
#define MATRIX_BT470BG 5

static void _initRefImages(RefImage *frame0, RefImage *frame1, RefImage *frame2,
                           RefImage *top0, RefImage *top1, RefImage *top2,
                           RefImage *bottom0, RefImage *bottom1, RefImage *bottom2,
                           sceIpuRAW8 *buf0, sceIpuRAW8 *buf1, sceIpuRAW8 *buf2,
                           int width, int height);

/* Start a new sequence in MPEG-1 mode until an extension says otherwise. */
void _initSeqAgain(MpegSys *sys)
{
    sys->mpeg2 = 0;
    _ipuSetMPEG1(1);
}

/* Drain the last delayed reference frame or report an incomplete field pair. */
void _lastFrame(MpegSys *sys)
{
    int frame = sys->frameNumber;
    if (sys->secondField)
        _Error(sys, "the second field is missing");
    else if (sys->pictureStructure == FRAME_PICTURE)
        _dispRefImage(sys, sys->frame.backward, frame - 1);
    else
        _dispRefImageField(sys, sys->top.backward, sys->bottom.backward, frame - 1);
    sys->secondField = 0;
}

/* Partition scratchpad into the two DMA and work areas. */
void _clearOnce(MpegSys *sys)
{
    u_char *scratch = SCRATCHPAD;
    _ipuSetMPEG1(1);
    sys->dma[0].scratch = scratch;
    sys->dma[0].work = scratch + SCRATCH_BYTES;
    sys->dma[1].scratch = scratch + DMA_AREA_BYTES;
    sys->dma[1].work = scratch + DMA_AREA_BYTES + SCRATCH_BYTES;
    sys->dmaIndex = 0;
}

/* Invalidate the bit cache and clear the DC reset flag. Use EE register
   assembly to stop both IPU channels and scratchpad input before IPU reset. */
void _clearEach(MpegSys *sys)
{
    int intr;
    sys->bitCacheDirty = 1;
    sys->dcReset = 0;
    intr = DIntr();
    WRITE_DMA(D_ENABLEW, readEEReg(&D_ENABLER) | DMA_SUSPEND);
    WRITE_DMA(D3_CHCR, 0);
    WRITE_DMA(D4_CHCR, 0);
    WRITE_DMA(D9_CHCR, 0);
    WRITE_DMA(D_ENABLEW, readEEReg(&D_ENABLER) & ~DMA_SUSPEND);
    if (intr)
        EIntr();
    WRITE_DMA(D3_QWC, 0);
    WRITE_DMA(D4_QWC, 0);
    WRITE_DMA(D9_QWC, 0);
    writeEEReg(&IPU_CTRL, IPU_RESET);
    sceIpuSync(0, 0);
}

/* Print a decoder diagnostic on the EE console. */
void _ErrMessage(char *message)
{
    scePrintf("[MPEG ERROR]%s\n", message);
}

/* Format an error containing a single integer argument. */
void _Error1(MpegSys *sys, char *format, int value)
{
    char message[ERROR_LENGTH];
    sprintf(message, format, value);
    _Error(sys, message);
}

/* Deliver errors to the callback or console. The original requires a valid
   context since it reads the owner before testing the context itself. */
void _Error(MpegSys *sys, char *message)
{
    sceMpegCbDataError error;
    sceMpeg *mp = sys->mp;

    if (mp && sys && sys->callbacks[sceMpegCbError].func) {
        error.errMessage = message;
        error.type = sceMpegCbError;
        _dispatchMpegCallback(mp, (sceMpegCbData *)&error);
    } else {
        _ErrMessage(message);
    }
}

/* Build the IPU source chain used by sceMpegAddBs. The EE sync assembly
   completes the tag store before the next transfer can be issued. */
void _sendDataToIPU(MpegSys *sys, u_char *data, int bytes)
{
    u_int start = ((u_int)sys->ipuTags + QWORD_BYTES - 1) / QWORD_BYTES * QWORD_BYTES;
    MpegDmaTag *tag = (MpegDmaTag *)start;
    int intr;

    while (bytes > 0) {
        int chunk = bytes > IPU_MAX_TRANSFER ? IPU_MAX_TRANSFER : bytes;
        int kind;
        u_int count;
        bytes -= chunk;
        kind = bytes ? TAG_REF : TAG_REFE;
        count = (chunk + QWORD_BYTES - 1) / QWORD_BYTES;
        tag->tag = ((u_long)PHYSICAL(data) << 32) | ((u_long)kind << 28) | count;
        __asm__("sync.l" ::: "memory");
        data += chunk;
        tag++;
    }
    FlushCache(WRITEBACK_DCACHE);
    intr = DIntr();
    WRITE_DMA(D4_TADR, PHYSICAL(start));
    WRITE_DMA(D4_QWC, 0);
    WRITE_DMA(D4_CHCR, DMA_CHAIN | DMA_FROM_MEM | DMA_START);
    if (intr)
        EIntr();
}

/* Record the pixel dimensions and their macroblock equivalents. */
static int _RefImageInit(RefImage *image, int width, int height)
{
    image->width = width;
    image->height = height;
    image->mbWidth = width >> 4;
    image->mbHeight = height >> 4;
    return 1;
}

/* Read the sequence dimensions, rate and optional quantizer matrices. */
void _sequenceHeader(MpegSys *sys)
{
    u_int bits;
    sys->codingFlags = 0;
    bits = _nextBit(sys, 32);
    sys->width = bits >> 20;
    sys->height = (bits >> 8) & 0xfff;
    if (sys->height > MAX_VERTICAL_SIZE)
        _Error(sys, "vertical size > 2800");

    bits = _nextBit(sys, 30);
    sys->bitRate = bits >> 12;
    sys->vbvSize = (bits >> 1) & 0x3ff;

    sys->loadIntra = _nextBit(sys, 1);
    if (sys->loadIntra)
        LOAD_QM(sys, SETIQ_INTRA)
    else
        _setDefaultQM(sys, SETIQ_INTRA, _defIQM);
    sys->loadNonIntra = _nextBit(sys, 1);
    if (sys->loadNonIntra)
        LOAD_QM(sys, SETIQ_NON_INTRA)
    else
        _setDefaultQM(sys, SETIQ_NON_INTRA, _defNIQM);
    _extensionAndUserData(sys);
    _initSeq(sys->mp);
}

/* Round to complete macroblocks and rebuild the reference pool on a size change. */
void _initSeq(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    int width, height;
    u_int bytes;

    if (!sys->mpeg2) {
        sys->progressiveSequence = 1;
        sys->chromaFormat = CHROMA_420;
        sys->pictureStructure = FRAME_PICTURE;
        sys->progressiveFrame = 1;
        sys->framePredFrameDct = 1;
        sys->matrixCoefficients = MATRIX_BT470BG;
    }
    sys->mbWidth = (sys->width + 15) >> 4;
    sys->mbHeight = sys->mpeg2 && !sys->progressiveSequence ?
                    ((sys->height + 31) >> 5) << 1 : (sys->height + 15) >> 4;
    width = sys->mbWidth << 4;
    height = sys->mbHeight << 4;
    if (width != mp->width || height != mp->height) {
        mp->width = width;
        mp->height = height;
        _alalcFree(&sys->allocator);
        bytes = MB_BYTES * width * height / MB_PIXELS;
        sys->buffers[0] = _alalcAlloc(sys, &sys->allocator, bytes, DMA_ALIGNMENT);
        sys->buffers[1] = _alalcAlloc(sys, &sys->allocator, bytes, DMA_ALIGNMENT);
        sys->buffers[2] = _alalcAlloc(sys, &sys->allocator, bytes, DMA_ALIGNMENT);
        _initRefImages(&sys->frames[0], &sys->frames[1], &sys->frames[2],
                       &sys->topFields[0], &sys->topFields[1], &sys->topFields[2],
                       &sys->bottomFields[0], &sys->bottomFields[1], &sys->bottomFields[2],
                       sys->buffers[0], sys->buffers[1], sys->buffers[2], width, height);
        _RefImageInit(&sys->frames[0], width, height);
        _RefImageInit(&sys->frames[1], width, height);
        _RefImageInit(&sys->frames[2], width, height);
        _RefImageInit(&sys->topFields[0], width, height >> 1);
        _RefImageInit(&sys->topFields[1], width, height >> 1);
        _RefImageInit(&sys->topFields[2], width, height >> 1);
        _RefImageInit(&sys->bottomFields[0], width, height >> 1);
        _RefImageInit(&sys->bottomFields[1], width, height >> 1);
        _RefImageInit(&sys->bottomFields[2], width, height >> 1);
    }
}

/* Each field occupies half of the corresponding uncached frame buffer. */
static void _initRefImages(RefImage *frame0, RefImage *frame1, RefImage *frame2,
                           RefImage *top0, RefImage *top1, RefImage *top2,
                           RefImage *bottom0, RefImage *bottom1, RefImage *bottom2,
                           sceIpuRAW8 *buf0, sceIpuRAW8 *buf1, sceIpuRAW8 *buf2,
                           int width, int height)
{
    int blocks = width * height / (2 * MB_PIXELS);
    frame0->data = UNCACHED(buf0);
    frame1->data = UNCACHED(buf1);
    frame2->data = UNCACHED(buf2);
    top0->data = UNCACHED(buf0);
    top1->data = UNCACHED(buf1);
    top2->data = UNCACHED(buf2);
    bottom0->data = UNCACHED(buf0 + blocks);
    bottom1->data = UNCACHED(buf1 + blocks);
    bottom2->data = UNCACHED(buf2 + blocks);
}
