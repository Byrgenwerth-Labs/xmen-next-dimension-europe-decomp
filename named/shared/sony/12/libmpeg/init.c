/* MPEG sequence setup, bitstream DMA and error handling. */
#include "libmpeg.h"

static void _setDefaultQM(MpegSys *sys, u_int cmd, u_char *qm);

/* Resets MPEG-2 sequence state back to default MPEG-1 mode. */
void _initSeqAgain(MpegSys *sys)
{
    sys->mpeg2 = 0;
    _ipuSetMPEG1(1);
}

/* Outputs the last buffered reference frame or field pair, reporting an error if a field is missing. */
void _lastFrame(MpegSys *sys)
{
    int frame = sys->frameCount;

    if (sys->secondField) {
        _Error(sys, "the second field is missing");
    } else if (sys->pictureStructure == FRAME_PICTURE) {
        _dispRefImage(sys, sys->refs[0].back, frame - 1);
    } else {
        _dispRefImageField(sys, sys->refs[1].back, sys->refs[2].back, frame - 1);
    }
    sys->secondField = 0;
}

/* Initializes double-buffered scratchpad macroblock pointers and defaults IPU to MPEG-1 mode. */
void _clearOnce(MpegSys *sys)
{
    u_char *scratch = (u_char *)SPR_BASE;

    _ipuSetMPEG1(1);
    sys->mbcont.work[0].scratch = scratch;
    sys->mbcont.work[0].decoded = (sceIpuRAW16 *)(scratch + MB_SCRATCH_BYTES);
    sys->mbcont.work[1].scratch = scratch + MB_AREA_BYTES;
    sys->mbcont.work[1].decoded = (sceIpuRAW16 *)(scratch + MB_AREA_BYTES + MB_SCRATCH_BYTES);
    sys->mbcont.index = 0;
}

/* Stops IPU/SPR DMA channels, clears bitstream cache flags, and resets the IPU hardware. */
void _clearEach(MpegSys *sys)
{
    sys->isTop32dirty = 1;
    sys->resetDC = 0;
    DIntr();
    eeWrite32(&D_ENABLEW, D_ENABLER | DMA_SUSPEND);
    D3_CHCR = 0;
    D4_CHCR = 0;
    D9_CHCR = 0;
    D_ENABLEW = eeRead32(&D_ENABLER) & ~DMA_SUSPEND;
    EIntr();
    D3_QWC = 0;
    D4_QWC = 0;
    D9_QWC = 0;
    eeWrite32(&IPU_CTRL, IPU_RESET);
    sceIpuSync(0, 0);
}

/* Dispatches an error message to the registered error callback or falls back to _ErrMessage. */
void _Error(MpegSys *sys, char *msg)
{
    sceMpeg *mp = sys->owner;
    sceMpegCbDataError error;

    /* The original loads the owner before testing both pointers. */
    if (mp && sys && sys->callbacks[sceMpegCbError].func) {
        error.errMessage = msg;
        error.type = sceMpegCbError;
        _dispatchMpegCallback(mp, (sceMpegCbData *)&error);
    } else {
        _ErrMessage(msg);
    }
}

/* Feed the bitstream to channel 4. The original uses assembly sync after each tag. */
void _sendDataToIPU(MpegSys *sys, u_char *data, int size)
{
    DmaTag *tag = (DmaTag *)((((u_int)sys->dmaTagBuf + 15) / 16) * 16);
    DmaTag *tagp = tag;
    u_char *p = data;
    int rest = size;

    while (rest > 0) {
        int chunk = (rest > MAX_DMA_CHUNK) ? MAX_DMA_CHUNK : rest;
        u_int addr = PHYS(p);
        int id;

        rest -= chunk;
        id = rest ? DMA_REF : DMA_REFE;
        tagp->lo = DMA_TAG(addr, id, (chunk + 15) / 16);
        SYNC();
        p += chunk;
        tagp++;
    }
    FlushCache(WRITEBACK_DCACHE);
    DIntr();
    D4_TADR = PHYS(tag);
    D4_QWC = 0;
    eeWrite32(&D4_CHCR, DMA_START | DMA_CHAIN | DMA_TO_DEVICE);
    EIntr();
}

/* Parses an MPEG sequence header, loads quantization matrices, and initializes sequence buffers. */
void _sequenceHeader(MpegSys *sys)
{
    u_int bits;

    sys->firstField = 0;
    bits = _nextBit(sys, 32);
    sys->horizontalSize = bits >> 20;
    sys->verticalSize = (bits >> 8) & 0xfff;
    if (sys->verticalSize > MAX_VERTICAL_SIZE) {
        _Error(sys, "vertical size > 2800");
    }

    bits = _nextBit(sys, 30);
    sys->bitRate = bits >> 12;
    sys->vbvBufferSize = (bits >> 1) & 0x3ff;

    sys->loadIntraQM = _nextBit(sys, 1);
    if (sys->loadIntraQM) {
        _waitIpuIdle(sys);
        _sendIpuCommand(sys, IPU_SETIQ);
        _waitIpuIdle(sys);
    } else {
        _setDefaultQM(sys, IPU_SETIQ, _defIQM);
    }

    sys->loadNonIntraQM = _nextBit(sys, 1);
    if (sys->loadNonIntraQM) {
        _waitIpuIdle(sys);
        _sendIpuCommand(sys, IPU_SETNIQ);
        _waitIpuIdle(sys);
    } else {
        _setDefaultQM(sys, IPU_SETNIQ, _defNIQM);
    }

    _extensionAndUserData(sys);
    _initSeq(sys->owner);
}

/* Finalizes sequence dimensions and allocates and initializes reference image buffers if size changed. */
void _initSeq(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    int width, height;
    int frameSize;

    if (!sys->mpeg2) {
        sys->progressiveSequence = 1;
        sys->chromaFormat = CHROMA_420;
        sys->progressiveFrame = 1;
        sys->pictureStructure = FRAME_PICTURE;
        sys->framePredFrameDct = 1;
        sys->matrixCoefficients = DEFAULT_MATRIX_COEFF;
    }

    sys->widthMB = (sys->horizontalSize + 15) >> 4;
    sys->heightMB = (sys->mpeg2 && !sys->progressiveSequence)
        ? (((sys->verticalSize + 31) >> 5) * 2)
        : ((sys->verticalSize + 15) >> 4);

    height = sys->heightMB * 16;
    width = sys->widthMB * 16;
    if (width != mp->width || height != mp->height) {
        mp->width = width;
        mp->height = height;
        frameSize = sizeof(sceIpuRAW8) * width * height / 256;
        _alalcFree(&sys->arena);
        sys->frames[0] = _alalcAlloc(sys, &sys->arena, frameSize, 64);
        sys->frames[1] = _alalcAlloc(sys, &sys->arena, frameSize, 64);
        sys->frames[2] = _alalcAlloc(sys, &sys->arena, frameSize, 64);
        _initRefImages(&sys->pictures[0], &sys->pictures[1], &sys->pictures[2],
                       &sys->pictures[3], &sys->pictures[4], &sys->pictures[5],
                       &sys->pictures[6], &sys->pictures[7], &sys->pictures[8],
                       sys->frames[0], sys->frames[1], sys->frames[2],
                       width, height);
        _RefImageInit(&sys->pictures[0], width, height);
        _RefImageInit(&sys->pictures[1], width, height);
        _RefImageInit(&sys->pictures[2], width, height);
        _RefImageInit(&sys->pictures[3], width, height >> 1);
        _RefImageInit(&sys->pictures[4], width, height >> 1);
        _RefImageInit(&sys->pictures[5], width, height >> 1);
        _RefImageInit(&sys->pictures[6], width, height >> 1);
        _RefImageInit(&sys->pictures[7], width, height >> 1);
        _RefImageInit(&sys->pictures[8], width, height >> 1);
    }
}

/* Uploads a 64-byte default quantization matrix to the IPU via DMA channel 4 while pausing bitstream DMA. */
static void _setDefaultQM(MpegSys *sys, u_int cmd, u_char *qm)
{
    sceMpegCbData cbData;

    cbData.type = sceMpegCbStopDMA;
    _dispatchMpegCallback(sys->owner, &cbData);
    _waitIpuIdle(sys);
    IPU_CMD = IPU_BCLR;
    _waitIpuIdle(sys);
    DIntr();
    D4_MADR = PHYS(qm);
    D4_QWC = QM_QWC;
    eeWrite32(&D4_CHCR, DMA_START | DMA_TO_DEVICE);
    EIntr();
    _sendIpuCommand(sys, cmd);
    _waitIpuIdle(sys);
    cbData.type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(sys->owner, &cbData);
}

/* Parses an MPEG-2 sequence extension header and extends sequence dimensions, bitrate, and VBV size. */
void _sequenceExtension(MpegSys *sys)
{
    u_int bits, profileLevel, horizontal, vertical, rate, vbv;

    sys->mpeg2 = 1;
    _ipuSetMPEG1(0);
    bits = _nextBit(sys, 28);
    rate = (bits >> 1) & 0xfff;
    vertical = (bits >> 13) & 3;
    horizontal = (bits >> 15) & 3;
    sys->chromaFormat = (bits >> 17) & 3;
    if (sys->chromaFormat != CHROMA_420) {
        _Error(sys, "_chroma_format needs to be 1: 420");
    }
    sys->progressiveSequence = (bits >> 19) & 1;
    profileLevel = bits >> 20;
    vbv = _nextBit(sys, 16) >> 8;
    if (profileLevel != PROFILE_MAIN_MAIN &&
        profileLevel != PROFILE_SIMPLE_MAIN &&
        profileLevel != PROFILE_MAIN_HIGH) {
        _Error(sys, "Unsupported profile/level");
    }

    sys->horizontalSize = (horizontal << 12) | (sys->horizontalSize & 0xfff);
    sys->verticalSize = (vertical << 12) | (sys->verticalSize & 0xfff);
    sys->bitRate += rate << 18;
    sys->vbvBufferSize += vbv << 10;
}

/* Parses an MPEG-2 sequence display extension header for matrix coefficients and display size. */
void _sequenceDisplayExtension(MpegSys *sys)
{
    _nextBit(sys, 3);
    if (_nextBit(sys, 1)) {
        _nextBit(sys, 8);
        _nextBit(sys, 8);
        sys->matrixCoefficients = _nextBit(sys, 8);
    }
    sys->displayHorizontalSize = _nextBit(sys, 14);
    _nextBit(sys, 1);
    sys->displayVerticalSize = _nextBit(sys, 14);
}
