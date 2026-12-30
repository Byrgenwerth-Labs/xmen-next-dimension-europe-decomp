/* MPEG-2 decoder control and picture decode loop. File name is ours. */
#include "libmpeg.h"

static int _getpic(sceMpeg *mp);
static int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit);
static int _decodeOrSkip(sceMpeg *mp, int count, int limit);
static int _decodeOrSkipField(sceMpeg *mp, int count, int limit);

/* Halts IPU DMA channels 3 and 4 under disabled interrupts and initializes the IPU. */
void sceMpegInit(void)
{
    DIntr();
    D_ENABLEW = D_ENABLER | DMA_SUSPEND;
    D3_CHCR &= ~DMA_START;
    D4_CHCR &= ~DMA_START;
    D_ENABLEW = D_ENABLER & ~DMA_SUSPEND;
    EIntr();
    D3_QWC = 0;
    D4_QWC = 0;
    sceIpuInit();
}

/* Initializes an MPEG decoder instance in the caller-supplied work buffer; returns 0 if too small. */
int sceMpegCreate(sceMpeg *mp, u_char *work, int size)
{
    MpegSys *sys;
    u_int rest;

    memset(work, 0, size);
    sys = (MpegSys *)((((u_int)work + 3) / 4) * 4);
    rest = size - ((u_char *)sys - work);
    if (rest < sizeof(*sys)) {
        _Error(sys, "The size of work area is too small");
        return 0;
    }
    mp->sys = sys;
    _alalcInit(&sys->arena, (u_char *)(sys + 1), rest - sizeof(*sys));
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = NO_PTS;
    mp->dts = NO_PTS;
    mp->flags = 0;
    mp->pts2nd = NO_PTS;
    mp->dts2nd = NO_PTS;
    mp->flags2nd = 0;
    sys->center[0] = 0;
    sys->center[1] = 0;
    sys->center[2] = 0;
    sys->center[3] = 0;
    sys->center[4] = 0;
    sys->center[5] = 0;
    sys->width = 0;
    sys->height = 0;
    sys->firstField = 0;
    sys->image = NULL;
    sys->outputWidth = 0;
    sys->outputHeight = 0;
    sys->blocks = 0;
    sys->broken = 0;
    sys->ptm = NO_PTS;
    sys->hasPtm = 0;
    sys->callbacks[sceMpegCbError].func = NULL;
    sys->callbacks[sceMpegCbNodata].func = NULL;
    sys->callbacks[sceMpegCbStopDMA].func = _defStopDMA;
    sys->callbacks[sceMpegCbRestartDMA].func = _defRestartDMA;
    sys->callbacks[sceMpegCbBackground].func = NULL;
    sys->callbacks[sceMpegCbTimeStamp].func = NULL;
    sys->callbacks[sceMpegCbStr].func = NULL;
    sys->streams = _alalcAlloc(sys, &sys->arena, STREAM_COUNT * sizeof(MpegStream), 8);
    sys->nstreams = 0;
    sys->frames[0] = NULL;
    sys->frames[1] = NULL;
    sys->frames[2] = NULL;
    sys->useGap = 0;
    sys->gap = 0;
    sys->lastFrame = -1;
    sys->time = 0;
    sys->timeValid = 0;
    sys->frameBase = 0;
    sys->ni = DECODE_ALL;
    sys->np = DECODE_ALL;
    sys->nb = DECODE_ALL;
    sys->owner = mp;
    sys->rgb = 1;
    _clearOnce(sys);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);
    sys->refs[0].forw = &sys->pictures[0];
    sys->refs[0].back = &sys->pictures[1];
    sys->refs[0].cur = &sys->pictures[2];
    sys->refs[1].forw = &sys->pictures[3];
    sys->refs[1].back = &sys->pictures[4];
    sys->refs[1].cur = &sys->pictures[5];
    sys->refs[2].forw = &sys->pictures[6];
    sys->refs[2].back = &sys->pictures[7];
    sys->refs[2].cur = &sys->pictures[8];
    _alalcSetDynamic(&sys->arena);
    sys->unknown850 = -1;
    sys->unknown84c = 0;
    sys->scratch = IPU_SCRATCH;
    sys->unknown854 = 0;
}

/* Feeds bitstream bytes (padded up to a 16-byte multiple) to the IPU input channel. */
void sceMpegAddBs(sceMpeg *mp, u_char *data, int size)
{
    _sendDataToIPU(mp->sys, data, (size + 4 + 15) / 16 * 16);
}

/* Resets decoder playback state and restarts sequence decoding. */
void sceMpegReset(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;

    sys->end = 0;
    sys->pending = 0;
    sys->started = 0;
    mp->frameCount = 0;
    sys->frameBase = 0;
    sys->lastFrame = -1;
    _clearEach(sys);
    sys->frameCount = 0;
    _initSeqAgain(sys);
}

/* Marks all forward and backward reference picture buffers invalid; returns 1. */
int sceMpegClearRefBuff(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;

    if (sys->refs[0].forw) {
        sys->refs[0].forw->valid = 0;
    }
    if (sys->refs[1].forw) {
        sys->refs[1].forw->valid = 0;
    }
    if (sys->refs[2].forw) {
        sys->refs[2].forw->valid = 0;
    }
    if (sys->refs[0].back) {
        sys->refs[0].back->valid = 0;
    }
    if (sys->refs[1].back) {
        sys->refs[1].back->valid = 0;
    }
    if (sys->refs[2].back) {
        sys->refs[2].back->valid = 0;
    }
    return 1;
}

/* Sets the destination image buffer pointer for decoded picture output. */
void sceMpegSetImageBuff(sceMpeg *mp, void *image)
{
    MpegSys *sys = mp->sys;

    sys->image = image;
}

/* Parses headers and decodes or skips pictures until one frame is ready or sequence ends. */
static int _getpic(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    int result = 0, type = I_PICTURE;

    sys->end = 0;
    if ((u_int)sys->image & 63) {
        _Error1(sys, "image buffer needs to be aligned to 64byte boundary(0x%08x)",
                (u_int)sys->image);
        return -1;
    }
    sys->outputReady = 0;
    for (;;) {
        if (result != -1) {
            do {
                type = _nextHeader(sys);
            } while (type && sys->pictureStructure != sys->firstField && sys->fieldMode);
        }
        switch (type) {
        case END_SEQUENCE:
            _sceMpegFlush(mp);
            sys->end = 1;
            break;
        case I_PICTURE:
            sys->countI = sys->countP = sys->countB = 0;
            result = _decodeOrSkip(mp, sys->countI, sys->ni);
            sys->countI++;
            break;
        case P_PICTURE:
            result = _decodeOrSkip(mp, sys->countP, sys->np);
            sys->countP++;
            break;
        case B_PICTURE:
        case D_PICTURE:
            result = _decodeOrSkip(mp, sys->countB, sys->nb);
            sys->countB++;
            break;
        }
        if (sys->outputReady || sys->end) {
            break;
        }
    }
    return 1;
}

/* Decodes or skips a frame picture (or single field in frame mode) and advances counters. */
static int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit)
{
    MpegSys *sys = mp->sys;
    int skipped = 0, result;

    if (limit == DECODE_ALL || count < limit) {
        if (!sys->started) {
            mp->frameCount = 0;
            sys->started = 1;
        }
        result = _updateRefImage(sys, 0);
        result = result && _decPicture(sys);
    } else {
        result = _updateRefImage(sys, 0);
        skipped = 1;
        _dispatchMpegCbNodata(mp);
    }
    _outputFrame(sys, sys->frameCount, sys->pending);
    if (sys->pictureStructure != FRAME_PICTURE && !skipped) {
        sys->secondField = !sys->secondField;
    }
    mp->frameCount = sys->frameCount - sys->frameBase;
    if (!sys->secondField) {
        sys->frameCount++;
        sys->pending++;
    }
    return result;
}

/* Dispatches picture decoding/skipping to field or frame handler by picture structure. */
static int _decodeOrSkip(sceMpeg *mp, int count, int limit)
{
    MpegSys *sys = mp->sys;

    if (sys->pictureStructure != FRAME_PICTURE) {
        return _decodeOrSkipField(mp, count, limit);
    }
    return _decodeOrSkipFrame(mp, count, limit);
}

/* Decodes or skips a pair of field pictures, outputting one frame after the second field. */
static int _decodeOrSkipField(sceMpeg *mp, int count, int limit)
{
    MpegSys *sys = mp->sys;
    int decode = 0, result, second, updated;

    sys->secondField = 0;
    if (limit == DECODE_ALL || count < limit) {
        decode = 1;
    }
    if (!sys->started) {
        mp->frameCount = 0;
        sys->started = 1;
    }
    if (_updateRefImage(sys, 0) && decode) {
        _decPicture(sys);
    }
    sys->secondField = 1;
    if (!_nextHeader(sys)) {
        _sceMpegFlush(mp);
        sys->end = 1;
        return 0;
    }
    second = sys->firstField == TOP_FIELD ? BOTTOM_FIELD : TOP_FIELD;
    if (sys->pictureStructure != second) {
        return -1;
    }
    updated = 0;
    if (_updateRefImage(sys, 1)) {
        updated = 1;
    }
    result = 0;
    if (updated && decode && _decPicture(sys)) {
        result = 1;
    }
    _outputFrame(sys, sys->frameCount, sys->pending);
    sys->secondField = 0;
    mp->frameCount = sys->frameCount - sys->frameBase;
    sys->frameCount++;
    sys->pending++;
    if (!decode) {
        _dispatchMpegCbNodata(mp);
    }
    return result;
}

/* Flushes the final pending reference frame at end of sequence; returns 1 if flushed. */
int _sceMpegFlush(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    int flushed = 0;

    if (sys->pending && sys->started) {
        _lastFrame(sys);
        mp->frameCount = sys->frameCount - sys->frameBase;
        sys->pending = 0;
        flushed = 1;
    }
    return flushed;
}

/* Resets MPEG-2 sequence state back to default MPEG-1 mode. */
void _initSeqAgain(MpegSys *sys)
{
    sys->fieldMode = 0;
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
    sys->isOutputPicture = 0;
    DIntr();
    D_ENABLEW = D_ENABLER | DMA_SUSPEND;
    D3_CHCR = 0;
    D4_CHCR = 0;
    D9_CHCR = 0;
    D_ENABLEW = D_ENABLER & ~DMA_SUSPEND;
    EIntr();
    D3_QWC = 0;
    D4_QWC = 0;
    D9_QWC = 0;
    IPU_CTRL = IPU_RESET;
    sceIpuSync(0, 0);
}

/* Dispatches an error message to the registered error callback or falls back to _ErrMessage. */
void _Error(MpegSys *sys, char *msg)
{
    sceMpegCbDataError error;

    if (sys->owner && sys && sys->callbacks[sceMpegCbError].func) {
        error.errMessage = msg;
        error.type = sceMpegCbError;
        _dispatchMpegCallback(sys->owner, (sceMpegCbData *)&error);
    } else {
        _ErrMessage(msg);
    }
}

/* Builds a chained DMA tag list for bitstream data and starts channel 4 transfer to the IPU. */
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
        tagp->lo = ((u_long)addr << 32) | ((u_long)id << 28) | (u_int)((chunk + 15) / 16);
        SYNC();
        p += chunk;
        tagp++;
    }
    FlushCache(0);
    DIntr();
    D4_TADR = PHYS(tag);
    D4_QWC = 0;
    D4_CHCR = DMA_START | DMA_CHAIN | DMA_TO_DEVICE;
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

    if (!sys->fieldMode) {
        sys->progressiveSequence = 1;
        sys->chromaFormat = CHROMA_420;
        sys->progressiveFrame = 1;
        sys->pictureStructure = FRAME_PICTURE;
        sys->framePredFrameDct = 1;
        sys->matrixCoefficients = DEFAULT_MATRIX_COEFF;
    }

    sys->widthMB = (sys->horizontalSize + 15) >> 4;
    sys->heightMB = (sys->fieldMode && !sys->progressiveSequence)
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
void _setDefaultQM(MpegSys *sys, u_int cmd, u_char *qm)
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
    D4_CHCR = DMA_START | DMA_TO_DEVICE;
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

    sys->fieldMode = 1;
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

/* Sets up motion compensation DMA and macroblock destination state for the current work slot. */
static int _motionComp0(MpegSys *sys, int address, int dctType, int mbType,
                        int motionType, Predictors pmv,
                        FieldSelect motionVertFieldSel, int *dmvector)
{
    int x = address % sys->widthMB;
    int y = address / sys->widthMB;
    int px = x << 4;
    int py = y << 4;
    int intra = mbType & MB_INTRA;

    if (intra) {
        while ((D9_CHCR >> 8) & 1) {
        }
        MB(sys).predict = 0;
    } else {
        if (motionType < MOTION_FIELD || motionType > MOTION_DMV) {
            _Error1(sys, "Invalid modion type -- ignored(%d)", motionType);
            sys->isError = 1;
            return 0;
        }
        _getAllRefs(sys, px, py, mbType, motionType, pmv, motionVertFieldSel, dmvector);
        while ((D9_CHCR >> 8) & 1) {
        }
        dmaRefImage(sys);
        MB(sys).predict = 1;
    }

    if (dctType == 1 && (mbType & MB_PATTERN)) {
        MB(sys).fieldDct = 1;
    } else {
        MB(sys).fieldDct = 0;
    }
    MB(sys).intra = intra;

    if (sys->pictureStructure == FRAME_PICTURE) {
        RefImage *frame = sys->refs[0].z;
        MB(sys).dest = frame->data + (x * frame->heightMB + y);
    } else {
        RefImage *frame = (sys->pictureStructure == BOTTOM_FIELD)
            ? sys->refs[2].z : sys->refs[1].z;
        MB(sys).dest = frame->data + (x * frame->heightMB + y);
    }
    return 1;
}

/* Collects all forward and backward reference prediction passes for a macroblock. */
void _getAllRefs(MpegSys *sys, int bx, int by, int mbType, int motionType,
                 Predictors pmv, FieldSelect motionVertFieldSel, int *dmvector)
{
    int averageFlag = 0;
    int dmv[2][2];

    MB(sys).count = 0;
    if ((mbType & MB_FORWARD) || sys->pictureCodingType == P_PICTURE) {
        if (sys->pictureStructure == FRAME_PICTURE) {
            if (motionType == MOTION_FRAME || !(mbType & MB_FORWARD)) {
                _getRef0(sys, sys->refs[0].forw, 0, 0, 0, 16, bx, by,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motionType == MOTION_FIELD) {
                _getRef0(sys, sys->refs[0].forw, motionVertFieldSel[0][0], 0, 0, 8, bx, by,
                         pmv[0][0][0], pmv[0][0][1] >> 1, 1, 0);
                _getRef0(sys, sys->refs[0].forw, motionVertFieldSel[1][0], 1, 0, 8, bx, by,
                         pmv[1][0][0], pmv[1][0][1] >> 1, 1, 0);
            } else if (motionType == MOTION_DMV) {
                _dualPrimeVector(sys, dmv, dmvector, pmv[0][0][0], pmv[0][0][1] >> 1);
                _getRef0(sys, sys->refs[0].forw, 0, 0, 0, 8, bx, by,
                         pmv[0][0][0], pmv[0][0][1] >> 1, 1, 0);
                _getRef0(sys, sys->refs[0].forw, 1, 0, 0, 8, bx, by,
                         dmv[0][0], dmv[0][1], 1, 1);
                _getRef0(sys, sys->refs[0].forw, 1, 1, 0, 8, bx, by,
                         pmv[0][0][0], pmv[0][0][1] >> 1, 1, 0);
                _getRef0(sys, sys->refs[0].forw, 0, 1, 0, 8, bx, by,
                         dmv[1][0], dmv[1][1], 1, 1);
            } else {
                _Error1(sys, "invalid motion_type(1): %d", motionType); /* guess: message text */
            }
        } else {
            RefImage *ref[2][2];
            int curField = (sys->pictureStructure == BOTTOM_FIELD);
            int useBack;

            ref[0][0] = sys->refs[1].forw;
            ref[0][1] = sys->refs[2].forw;
            ref[1][0] = sys->refs[1].back;
            ref[1][1] = sys->refs[2].back;
            useBack = (sys->pictureCodingType == P_PICTURE && sys->secondField &&
                       curField != motionVertFieldSel[0][0]);

            if (motionType == MOTION_FIELD || !(mbType & MB_FORWARD)) {
                _getRef0(sys, ref[useBack][motionVertFieldSel[0][0]], 0, 0, 0, 16, bx, by,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motionType == MOTION_FRAME) {
                _getRef0(sys, ref[useBack][motionVertFieldSel[0][0]], 0, 0, 0, 8, bx, by,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
                useBack = (sys->pictureCodingType == P_PICTURE && sys->secondField &&
                           curField != motionVertFieldSel[1][0]);
                _getRef0(sys, ref[useBack][motionVertFieldSel[1][0]], 0, 0, 8, 8, bx, by,
                         pmv[1][0][0], pmv[1][0][1], 0, 0);
            } else if (motionType == MOTION_DMV) {
                if (sys->secondField) {
                    useBack = 1;
                } else {
                    useBack = 0;
                }
                _dualPrimeVector(sys, dmv, dmvector, pmv[0][0][0], pmv[0][0][1]);
                _getRef0(sys, ref[0][curField], 0, 0, 0, 16, bx, by,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
                _getRef0(sys, ref[useBack][!curField], 0, 0, 0, 16, bx, by,
                         dmv[0][0], dmv[0][1], 0, 1);
            } else {
                _Error1(sys, "invalid motion_type(2): %d", motionType); /* guess: message text */
            }
        }
        averageFlag = 1;
    }

    if (mbType & MB_BACKWARD) {
        if (sys->pictureStructure == FRAME_PICTURE) {
            if (motionType == MOTION_FRAME) {
                _getRef0(sys, sys->refs[0].back, 0, 0, 0, 16, bx, by,
                         pmv[0][1][0], pmv[0][1][1], 0, averageFlag);
            } else {
                _getRef0(sys, sys->refs[0].back, motionVertFieldSel[0][1], 0, 0, 8, bx, by,
                         pmv[0][1][0], pmv[0][1][1] >> 1, 1, averageFlag);
                _getRef0(sys, sys->refs[0].back, motionVertFieldSel[1][1], 1, 0, 8, bx, by,
                         pmv[1][1][0], pmv[1][1][1] >> 1, 1, averageFlag);
            }
        } else {
            if (motionType == MOTION_FIELD) {
                RefImage *ref = motionVertFieldSel[0][1]
                    ? sys->refs[2].back : sys->refs[1].back;
                _getRef0(sys, ref, 0, 0, 0, 16, bx, by,
                         pmv[0][1][0], pmv[0][1][1], 0, averageFlag);
            } else if (motionType == MOTION_FRAME) {
                RefImage *ref = motionVertFieldSel[0][1]
                    ? sys->refs[2].back : sys->refs[1].back;
                _getRef0(sys, ref, 0, 0, 0, 8, bx, by,
                         pmv[0][1][0], pmv[0][1][1], 0, averageFlag);
                ref = motionVertFieldSel[1][1]
                    ? sys->refs[2].back : sys->refs[1].back;
                _getRef0(sys, ref, 0, 0, 8, 8, bx, by,
                         pmv[1][1][0], pmv[1][1][1], 0, averageFlag);
            } else {
                _Error1(sys, "invalid motion_type(3): %d", motionType); /* guess: message text */
            }
        }
    }
}

/* Prepares one luma/chroma reference block descriptor and function pointers in the current MBWork. */
void _getRef0(MpegSys *sys, RefImage *ref, int sfield, int dfield,
              int yoff, int h, int bx, int by,
              int dx, int dy, int fieldFlag, int averageFlag)
{
    sceIpuRAW16 *pred = sys->scratch;
    int n = MB(sys).count;
    RefArgs *yArgs = &MB(sys).y[n];
    RefArgs *uvArgs = &MB(sys).uv[n];
    int lx = (dx >> 1) + bx;
    int ly;
    int mbx, mby, mbIdx, fyInt, hx, hy;
    sceIpuRAW8 *sp;
    int lumaIdx;
    int cdx, cdy, chx, chy, cx, cy, ch, cmbx, cmby, cfyInt;
    sceIpuRAW8 *csp;

    if (fieldFlag) {
        ly = ((dy >> 1) << 1) + by + (yoff + sfield);
    } else {
        ly = (dy >> 1) + by + (yoff + sfield);
    }
    mbx = lx >> 4;
    mby = ly >> 4;
    mbIdx = mbx * ref->heightMB + mby;
    fyInt = ly - (mby << 4);
    hx = dx & 1;
    hy = dy & 1;

    yArgs->fx_int = lx - (mbx << 4);
    yArgs->c = &pred->y[(dfield + yoff) * 16];
    if (hy && fyInt + (h << fieldFlag) >= 16) {
        yArgs->cu = (16 >> fieldFlag) - (fyInt >> fieldFlag) - 1;
        yArgs->cd = h - yArgs->cu;
    } else if (!hy && fyInt + (h << fieldFlag) > 16) {
        yArgs->cu = (16 >> fieldFlag) - (fyInt >> fieldFlag);
        yArgs->cd = h - yArgs->cu;
    } else {
        yArgs->cu = h;
        yArgs->cd = 0;
    }
    sp = (sceIpuRAW8 *)MB(sys).scratch + n * 4;
    yArgs->left = sp->y + fyInt * 16;
    yArgs->sadd = 16 << fieldFlag;
    yArgs->right = (sp + 2)->y + fyInt * 16;
    lumaIdx = (averageFlag << 2) | (hx << 1) | hy;

    cdx = dx / 2;
    cdy = dy / 2;
    cx = (cdx >> 1) + (bx >> 1);
    ch = h >> 1;
    if (fieldFlag) {
        cy = ((cdy >> 1) << 1) + (by >> 1) + ((yoff >> 1) + sfield);
    } else {
        cy = (cdy >> 1) + (by >> 1) + ((yoff >> 1) + sfield);
    }
    cmbx = cx >> 3;
    cmby = cy >> 3;
    cfyInt = cy - (cmby << 3);
    chx = cdx & 1;
    chy = cdy & 1;

    uvArgs->fx_int = cx - (cmbx << 3);
    uvArgs->c = &pred->cb[(dfield + (yoff >> 1)) * 8];
    if (chy && cfyInt + (ch << fieldFlag) >= 8) {
        uvArgs->cu = (8 >> fieldFlag) - (cfyInt >> fieldFlag) - 1;
        uvArgs->cd = ch - uvArgs->cu;
    } else if (!chy && cfyInt + (ch << fieldFlag) > 8) {
        uvArgs->cu = (8 >> fieldFlag) - (cfyInt >> fieldFlag);
        uvArgs->cd = ch - uvArgs->cu;
    } else {
        uvArgs->cu = ch;
        uvArgs->cd = 0;
    }
    uvArgs->sadd = 8 << fieldFlag;
    csp = sp + (((cmbx - mbx) << 1) + (cmby - mby));
    uvArgs->left = csp->cb + cfyInt * 8;
    uvArgs->right = (csp + 2)->cb + cfyInt * 8;
    MB(sys).luma[n] = _rix[lumaIdx];
    MB(sys).chroma[n] = _ri0[(averageFlag << 2) | (chx << 1) | chy];
    MB(sys).left[n] = &ref->data[mbIdx];
    MB(sys).right[n] = &ref->data[mbIdx + ref->heightMB];
    MB(sys).count++;
}

/* Executes motion prediction passes for a work slot and writes the reconstructed macroblock to dest. */
static void _doMC(MpegSys *sys, int slot)
{
    int i;

    if (sys->mbcont.work[slot].predict) {
        for (i = 0; i < sys->mbcont.work[slot].count; i++) {
            sys->mbcont.work[slot].luma[i](&sys->mbcont.work[slot].y[i]);
            sys->mbcont.work[slot].chroma[i](&sys->mbcont.work[slot].uv[i]);
        }
    }
    if (sys->mbcont.work[slot].intra && sys->mbcont.work[slot].skip) {
        _Error(sys, "intra && skip MB");
    }
    if (sys->mbcont.work[slot].intra) {
        _copyRefImage(sys->mbcont.work[slot].dest, sys->mbcont.work[slot].decoded);
    } else if (sys->mbcont.work[slot].skip) {
        _copyRefImage(sys->mbcont.work[slot].dest, sys->scratch);
    } else {
        _copyAddRefImage(sys->mbcont.work[slot].dest, sys->scratch, sys->mbcont.work[slot].decoded);
    }
}

/* Waits for BDEC DMA output to finish, updates cached top bits, and recovers from IPU ECD errors. */
int _waitBdecOut(MpegSys *sys)
{
    sceMpegCbData cbNodata;
    sceMpegCbData cbDma;
    int ret = 1;
    long top;
    u_int bp;

    _waitIpuIdle(sys);
    while (D3_QWC && !(IPU_CTRL & IPU_ECD)) {
        if (D4_QWC == 0 && !(D4_CHCR & DMA_START)) {
            cbNodata.type = sceMpegCbNodata;
            _dispatchMpegCallback(sys->owner, &cbNodata);
        }
    }

    top = IPU_TOP;
    bp = IPU_BP;
    sys->top32 = (u_int)top;
    if (top < 0) {
        u_int bits = bp & 0x1f;
        sys->top32len = bits ? (32 - bits) : 0;
    } else {
        sys->top32len = 32;
    }

    if (IPU_CTRL & IPU_ECD) {
        _Error(sys, "Error code detected(BDEC)");
        ret = 0;
        cbDma.type = sceMpegCbStopDMA;
        _dispatchMpegCallback(sys->owner, &cbDma);
        IPU_CTRL = IPU_RESET;
        cbDma.type = sceMpegCbRestartDMA;
        _dispatchMpegCallback(sys->owner, &cbDma);
        DIntr();
        D_ENABLEW = D_ENABLER | DMA_SUSPEND;
        D3_CHCR = 0;
        D_ENABLEW = D_ENABLER & ~DMA_SUSPEND;
        EIntr();
        D3_QWC = 0;
    }
    return ret;
}

/* Derives dual-prime motion vectors for opposite-parity fields from a base vector and differential MV. */
void _dualPrimeVector(MpegSys *sys, int derived[2][2], int *dmv, int x, int y)
{
    if (sys->pictureStructure == FRAME_PICTURE) {
        if (sys->topFieldFirst) {
            derived[0][0] = HALF_MV(x) + dmv[0];
            derived[0][1] = HALF_MV(y) + dmv[1] - 1;
            derived[1][0] = THREE_HALVES(x) + dmv[0];
            derived[1][1] = THREE_HALVES(y) + dmv[1] + 1;
        } else {
            derived[0][0] = THREE_HALVES(x) + dmv[0];
            derived[0][1] = THREE_HALVES(y) + dmv[1] - 1;
            derived[1][0] = HALF_MV(x) + dmv[0];
            derived[1][1] = HALF_MV(y) + dmv[1] + 1;
        }
    } else {
        derived[0][0] = HALF_MV(x) + dmv[0];
        derived[0][1] = HALF_MV(y) + dmv[1];
        if (sys->pictureStructure == TOP_FIELD) {
            derived[0][1]--;
        } else {
            derived[0][1]++;
        }
    }
}

/* Decodes macroblock_address_increment via IPU VDEC, handling escape and MPEG-2 stuffing codes. */
int _mbAddressIncrement(MpegSys *sys)
{
    int increment = 0;
    int again;

    do {
        u_int code = _ipuVdec(sys, MBAI_TABLE);
        switch (code) {
        case MB_ESCAPE:
            again = 1;
            increment += 33;
            break;
        case 0: {
            u_int next = _peepBit(sys, 11);
            if (sys->fieldMode && next == 15) {
                _flushBuf(sys, 11);
                again = 1;
                break;
            }
            _Error1(sys, "Invalid macroblock_address_increment code(0x%08x)", code);
            sys->isError = 1;
            return 1;
        }
        case MB_STUFFING:
            again = 1;
            break;
        default:
            increment += code;
            again = 0;
            break;
        }
    } while (again);
    return increment;
}

static int _sliceA0(MpegSys *sys, int total, int *address, int *increment, Predictors pmv);
static int _slice0(MpegSys *sys, int total);
static int _skipMB0(MpegSys *sys, Predictors pmv, int *motion, FieldSelect select, int *type);
static int _decMB0(MpegSys *sys, int *type, int *motion, int *dct,
                   Predictors pmv, FieldSelect select, int *dmv);

/* Decodes all slices of a picture, flushes the final macroblock MC pass, and reports errors. */
int _pictureData0(MpegSys *sys)
{
    int result, total;

    sys->mbcont.index = 0;
    sys->mbcont.pending = 0;
    total = sys->widthMB * sys->heightMB;
    if (sys->pictureStructure != FRAME_PICTURE) {
        total >>= 1;
    }
    do {
        result = _slice0(sys, total);
    } while (result == SLICE_RETRY || result == SLICE_NEXT);
    _waitIpuIdle(sys);
    if (!_waitBdecOut(sys)) {
        result = SLICE_ERROR;
    }
    while ((D9_CHCR >> 8) & 1) {
    }
    if (result == SLICE_DONE) {
        _doMC(sys, !sys->mbcont.index);
    }
    if (result == SLICE_RETRY || result == SLICE_ERROR) {
        _Error(sys, "= Skip to the next picture =");
    }
    return result == SLICE_DONE;
}

/* Parses a slice header, initializes the first macroblock address, and resets DC/MV predictors. */
static int _sliceA0(MpegSys *sys, int total, int *address, int *increment, Predictors pmv)
{
    u_int code;
    int extension;

    sys->isError = 0;
    _nextStartCode(sys);
    code = _peepBit(sys, 32);
    if (code < SLICE_FIRST || code > SLICE_LAST) {
        _Error1(sys, "slice_start_code(0x%08x) out of range", code);
        return SLICE_ERROR;
    }
    _flushBuf(sys, 32);
    extension = _sliceB(sys);
    *increment = _mbAddressIncrement(sys);
    if (sys->isError) {
        _Error(sys, "_sliceA0(): error happens");
        return SLICE_RETRY;
    }
    *address = (((extension << 7) + (code & 255) - 1) * sys->widthMB) + *increment - 1;
    *increment = 1;
    sys->isOutputPicture = 1;
    pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
    pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    return SLICE_DONE;
}

/* Decodes all macroblocks in a single slice, pipelining BDEC output with motion compensation. */
static int _slice0(MpegSys *sys, int total)
{
    Predictors pmv;
    FieldSelect select;
    int dmv[2];
    int address = 0, increment = 0;
    int type, motion, dct;
    int result = _sliceA0(sys, total, &address, &increment, pmv);

    if (result) {
        return result;
    }
    sys->isError = 0;
    for (;;) {
        if (address >= total) {
            return SLICE_DONE;
        }
        MB(sys).skip = 0;
        if (!_waitBdecOut(sys)) {
            return SLICE_ERROR;
        }
        if (increment == 0) {
            if (!_peepBit(sys, 23) || sys->isError) {
                sys->isError = 0;
                return SLICE_NEXT;
            }
            increment = _mbAddressIncrement(sys);
            if (sys->isError) {
                sys->isError = 0;
                return SLICE_RETRY;
            }
        }
        if (address >= total) {
            _Error(sys, "Too many macroblocks in picture");
            return SLICE_ERROR;
        }
        if (increment == 1) {
            if (!_decMB0(sys, &type, &motion, &dct, pmv, select, dmv)) {
                sys->isError = 0;
                return SLICE_RETRY;
            }
        } else if (!_skipMB0(sys, pmv, &motion, select, &type)) {
            sys->isError = 0;
            return SLICE_ERROR;
        }
        if (!_motionComp0(sys, address, increment, type, motion, pmv, select, dmv)) {
            sys->isError = 0;
            return SLICE_ERROR;
        }
        if (address) {
            _doMC(sys, sys->mbcont.index ^ 1);
        }
        sys->mbcont.index ^= 1;
        ++address;
        --increment;
    }
}

/* Handles a skipped macroblock by resetting DC/MV predictors and setting default motion mode. */
static int _skipMB0(MpegSys *sys, Predictors pmv, int *motion, FieldSelect select, int *type)
{
    int ok = 1;

    MB(sys).skip = 1;
    sys->isOutputPicture = 1;
    if (sys->pictureCodingType == P_PICTURE) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
    }
    if (sys->pictureStructure == FRAME_PICTURE) {
        *motion = MOTION_FRAME;
    } else {
        *motion = MOTION_FIELD;
        select[0][0] = select[0][1] = sys->pictureStructure == BOTTOM_FIELD;
    }
    if (sys->pictureCodingType == I_PICTURE) {
        _Error(sys, "skiped macroblock in I picure is not allowed");
        ok = 0;
    }
    *type &= ~MB_INTRA;
    return ok;
}

/* Decodes a macroblock header, motion vectors, and residual blocks via IPU VDEC/BDEC. */
static int _decMB0(MpegSys *sys, int *type, int *motion, int *dct,
                   Predictors pmv, FieldSelect select, int *dmv)
{
    int count, format, dual, scale;

    IPU_CTRL = (IPU_CTRL & ~(7 << IPU_PCT)) | (sys->pictureCodingType << IPU_PCT);
    *type = _ipuVdec(sys, MBTYPE_TABLE);
    if (!*type) {
        _Error(sys, "Invalid macroblock_type code: 0");
        sys->isError = 1;
        return 0;
    }
    if (*type & (MB_FORWARD | MB_BACKWARD)) {
        if (sys->pictureStructure == FRAME_PICTURE && sys->framePredFrameDct) {
            *motion = MOTION_FRAME;
        } else {
            *motion = _nextBit(sys, 2);
        }
    } else if ((*type & MB_INTRA) && sys->concealmentMotionVectors) {
        *motion = sys->pictureStructure == FRAME_PICTURE ? MOTION_FRAME : MOTION_FIELD;
    }
    if (sys->pictureStructure == FRAME_PICTURE) {
        count = *motion == MOTION_FIELD ? 2 : 1;
        format = *motion == MOTION_FRAME ? MV_FRAME : MV_FIELD;
    } else {
        count = *motion == MOTION_16X8 ? 2 : 1;
        format = MV_FIELD;
    }
    dual = *motion == MOTION_DMV;
    scale = format == MV_FIELD && sys->pictureStructure == FRAME_PICTURE;
    *dct = sys->pictureStructure == FRAME_PICTURE && !sys->framePredFrameDct &&
           (*type & (MB_INTRA | MB_PATTERN)) ? _nextBit(sys, 1) : 0;
    if (*type & MB_QUANT) {
        sys->quantScale = _nextBit(sys, 5);
    }

    if ((*type & MB_FORWARD) || ((*type & MB_INTRA) && sys->concealmentMotionVectors)) {
        if (sys->fieldMode) {
            _motionVectors(sys, pmv, dmv, select, 0, count, format,
                           sys->fCode[0][0] - 1, sys->fCode[0][1] - 1, dual, scale);
        } else {
            _motionVector(sys, pmv[0][0], dmv, sys->forwardFCode - 1,
                          sys->forwardFCode - 1, 0, 0, sys->fullPelForward);
        }
    }
    if (sys->isError) {
        return 0;
    }
    if (*type & MB_BACKWARD) {
        if (sys->fieldMode) {
            _motionVectors(sys, pmv, dmv, select, 1, count, format,
                           sys->fCode[1][0] - 1, sys->fCode[1][1] - 1, 0, scale);
        } else {
            _motionVector(sys, pmv[0][1], dmv, sys->backwardFCode - 1,
                          sys->backwardFCode - 1, 0, 0, sys->fullPelBackward);
        }
    }
    if (sys->isError) {
        return 0;
    }
    if ((*type & MB_INTRA) && sys->concealmentMotionVectors) {
        _flushBuf(sys, 1);
    }
    if (*type & (MB_INTRA | MB_PATTERN)) {
        receiveDataFromIPU(MB(sys).decoded, sizeof(sceIpuRAW16));
        _waitIpuIdle(sys);
        _sendIpuCommand(sys, IPU_BDEC | ((*type & MB_INTRA) << 27) |
                        (sys->isOutputPicture << 26) | (*dct << 25) |
                        (sys->quantScale << 16));
    } else {
        MB(sys).skip = 1;
    }
    sys->isOutputPicture = 0;
    if (sys->isError) {
        return 0;
    }
    if (!(*type & MB_INTRA)) {
        sys->isOutputPicture = 1;
    }
    if ((*type & MB_INTRA) && !sys->concealmentMotionVectors) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    }
    if (sys->pictureCodingType == P_PICTURE && !(*type & (MB_INTRA | MB_FORWARD))) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        if (sys->pictureStructure == FRAME_PICTURE) {
            *motion = MOTION_FRAME;
        } else {
            *motion = MOTION_FIELD;
            select[0][0] = sys->pictureStructure == BOTTOM_FIELD;
        }
    }
    return 1;
}

/* Waits for the current IPU command to finish or detect an error code, dispatching nodata on timeout. */
static __inline__ void waitCommand(MpegSys *sys)
{
    int count = 0;

    while ((IPU_CTRL & (IPU_BUSY | IPU_ECD)) == IPU_BUSY) {
        if (count++ > MPEG_TIMEOUT) {
            _dispatchMpegCbNodata(sys->owner);
            count = 0;
        }
    }
}

/* Issues an FDEC command to advance by bits and refreshes the 32-bit lookahead cache. */
static __inline__ void fetchBits(MpegSys *sys, u_int bits)
{
    u_int cmd = IPU_FDEC | bits;

    IPU_CMD = cmd;
    sys->isTop32dirty = _isDirty[cmd >> IPU_CMD_ID];
    sys->top32 = (u_int)_waitIpuIdle64(sys);
    sys->top32len = 32;
}

/* Writes an IPU command word and updates the lookahead dirty flag from the command table. */
void _sendIpuCommand(MpegSys *sys, u_int cmd)
{
    IPU_CMD = cmd;
    sys->isTop32dirty = _isDirty[cmd >> IPU_CMD_ID];
}

/* Waits until the IPU is no longer busy (or has detected an error code). */
void _waitIpuIdle(MpegSys *sys)
{
    waitCommand(sys);
}

/* Waits for the 64-bit IPU_CMD busy bit to clear (or ECD to set) and returns the command result. */
long _waitIpuIdle64(MpegSys *sys)
{
    int count = 0;
    long val;

    while ((val = IPU_CMD64) < 0 && !(IPU_CTRL & IPU_ECD)) {
        if (count++ > MPEG_TIMEOUT) {
            _dispatchMpegCbNodata(sys->owner);
            count = 0;
        }
    }
    return val;
}

/* Executes an IPU VDEC command for the given VLC table, refreshes top32/top32len, and returns the signed code. */
int _ipuVdec(MpegSys *sys, int table)
{
    int cmd;
    long result;
    long top;
    u_int bp;
    int count = 0;

    waitCommand(sys);
    cmd = IPU_VDEC | (table << 26);
    IPU_CMD = cmd;
    sys->isTop32dirty = _isDirty[cmd >> IPU_CMD_ID];
    while ((result = IPU_CMD64) < 0) {
        if (count++ > MPEG_TIMEOUT) {
            _dispatchMpegCbNodata(sys->owner);
            count = 0;
        }
    }
    top = IPU_TOP;
    bp = IPU_BP;
    sys->top32 = (u_int)top;
    if (top < 0) {
        sys->top32len = (32 - (bp & 0x1f)) & 0x1f;
    } else {
        sys->top32len = 32;
    }
    sys->isError = ((int)result == 0);
    return (short)result;
}

/* Returns the next n bits from the bitstream lookahead without advancing the bit pointer. */
u_int _peepBit(MpegSys *sys, int bits)
{
    if (sys->isTop32dirty || sys->top32len < bits) {
        waitCommand(sys);
        fetchBits(sys, 0);
    }
    return sys->top32 >> (32 - bits);
}

/* Advances the IPU bitstream pointer by the specified number of bits and refreshes top32. */
void _flushBuf(MpegSys *sys, int bits)
{
    waitCommand(sys);
    fetchBits(sys, bits);
}

/* Reads and consumes the next n bits from the IPU bitstream, refreshing the 32-bit lookahead cache. */
u_int _nextBit(MpegSys *sys, int bits)
{
    u_int value;
    u_int cmd;

    waitCommand(sys);
    if (sys->isTop32dirty || sys->top32len < bits) {
        IPU_CMD = IPU_FDEC;
        sys->isTop32dirty = _isDirty[IPU_FDEC >> IPU_CMD_ID];
        sys->top32 = (u_int)_waitIpuIdle64(sys);
    }
    value = sys->top32 >> (32 - bits);
    sys->top32len = 32;
    cmd = IPU_FDEC | bits;
    IPU_CMD = cmd;
    sys->isTop32dirty = _isDirty[cmd >> IPU_CMD_ID];
    sys->top32 = (u_int)_waitIpuIdle64(sys);
    return value;
}

/* Byte-aligns the IPU bitstream and advances until the next 24-bit MPEG start code prefix. */
void _nextStartCode(MpegSys *sys)
{
    int skip;

    _waitIpuIdle(sys);
    skip = (-(IPU_BP_REG->bp & 7)) & 7;
    if (skip) {
        _flushBuf(sys, skip);
    }
    while (_peepBit(sys, 24) != PSS_START_PREFIX) {
        _flushBuf(sys, 8);
    }
}

/* Parses slice quantizer scale and optional intra-slice / extra slice info; returns 0. */
int _sliceB(MpegSys *sys)
{
    sys->quantScale = _nextBit(sys, 5);
    if (_nextBit(sys, 1)) {
        _nextBit(sys, 1);
        _flushBuf(sys, 7);
        _extrainfo(sys);
    }
    return 0;
}

/* Scans MPEG headers until a picture header (returns picture coding type) or sequence end (returns 0). */
int _nextHeader(MpegSys *sys)
{
    sceMpegCbData cb;

    for (;;) {
        _nextStartCode(sys);
        switch (_nextBit(sys, 32)) {
        case SEQUENCE_HEADER:
            _sequenceHeader(sys);
            break;
        case GOP_START:
            _groupOfPicturesHeader(sys);
            break;
        case PICTURE_START:
            _pictureHeader(sys);
            cb.type = sceMpegCbTimeStamp;
            cb.ts.dts = cb.ts.pts = NO_PTS;
            _dispatchMpegCallback(sys->owner, &cb);
            sys->pts = cb.ts.pts;
            sys->dts = cb.ts.dts;
            return sys->pictureCodingType;
        case SEQUENCE_END:
            return END_SEQUENCE;
        }
    }
}

/* Parses an MPEG picture header, reads extensions, and updates temporal reference tracking. */
void _pictureHeader(MpegSys *sys)
{
    int temporal = _nextBit(sys, 10);

    sys->pictureCodingType = _nextBit(sys, 3);
    _nextBit(sys, 16);
    if (sys->pictureCodingType == P_PICTURE || sys->pictureCodingType == B_PICTURE) {
        sys->fullPelForward = _nextBit(sys, 1);
        sys->forwardFCode = _nextBit(sys, 3);
    }
    if (sys->pictureCodingType == B_PICTURE) {
        sys->fullPelBackward = _nextBit(sys, 1);
        sys->backwardFCode = _nextBit(sys, 3);
    }
    _extrainfo(sys);
    _extensionAndUserData(sys);
    _updateTempTackData(sys, temporal);
}

/* Parses an MPEG-2 picture coding extension and updates IPU_CTRL decoding flags. */
void _pictureCodingExtension(MpegSys *sys)
{
    sys->fCode[0][0] = _nextBit(sys, 4);
    sys->fCode[0][1] = _nextBit(sys, 4);
    sys->fCode[1][0] = _nextBit(sys, 4);
    sys->fCode[1][1] = _nextBit(sys, 4);
    IPU_CTRL = (IPU_CTRL & ~(3 << IPU_IDP)) | (_nextBit(sys, 2) << IPU_IDP);
    sys->pictureStructure = _nextBit(sys, 2);
    if (!sys->firstField) {
        sys->firstField = sys->pictureStructure;
    }
    sys->topFieldFirst = _nextBit(sys, 1);
    sys->framePredFrameDct = _nextBit(sys, 1);
    sys->concealmentMotionVectors = _nextBit(sys, 1);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_QST)) | (_nextBit(sys, 1) << IPU_QST);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_IVF)) | (_nextBit(sys, 1) << IPU_IVF);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_AS)) | (_nextBit(sys, 1) << IPU_AS);
    sys->repeatFirstField = _nextBit(sys, 1);
    _nextBit(sys, 1);
    sys->progressiveFrame = _nextBit(sys, 1);
    if (_nextBit(sys, 1)) {
        _nextBit(sys, 1);
        _nextBit(sys, 3);
        _nextBit(sys, 1);
        _nextBit(sys, 7);
        _nextBit(sys, 8);
    }
}

/* Updates picture temporal index and maximum temporal index across GOPs (guess: prev/wrap locals from non-reentrant version). */
void _updateTempTackData(MpegSys *sys, int temporal)
{
    int prev = 0;
    int wrap = 0;

    if (sys->pictureCodingType != B_PICTURE) {
        if (temporal != prev) {
            if (temporal < prev) {
                if (!sys->unknown854) {
                    wrap = 1;
                }
            }
            sys->unknown854 = 0;
            prev = temporal;
        }
    }
    sys->temporalIndex = sys->unknown84c + temporal;
    if (wrap && temporal <= prev) {
        sys->temporalIndex += 1024;
    }
    sys->unknown850 = (sys->temporalIndex > sys->unknown850)
        ? sys->temporalIndex : sys->unknown850;
}

/* Parses an MPEG group-of-pictures header, resetting temporal tracking and GOP flags. */
void _groupOfPicturesHeader(MpegSys *sys)
{
    sys->broken = 0;
    sys->unknown84c = sys->unknown850 + 1;
    sys->unknown854 = 1;
    _nextBit(sys, 1);
    _nextBit(sys, 5);
    _nextBit(sys, 6);
    _nextBit(sys, 1);
    _nextBit(sys, 6);
    _nextBit(sys, 6);
    sys->closedGop = _nextBit(sys, 1);
    sys->brokenLink = _nextBit(sys, 1);
    _extensionAndUserData(sys);
}

/* Parses an MPEG-2 quant matrix extension and uploads luma matrices to the IPU. */
void _quantMatrixExtension(MpegSys *sys)
{
    sys->loadIntraQM = _nextBit(sys, 1);
    if (sys->loadIntraQM) {
        _waitIpuIdle(sys);
        _sendIpuCommand(sys, IPU_SETIQ);
        _waitIpuIdle(sys);
    }
    sys->loadNonIntraQM = _nextBit(sys, 1);
    if (sys->loadNonIntraQM) {
        _waitIpuIdle(sys);
        _sendIpuCommand(sys, IPU_SETNIQ);
        _waitIpuIdle(sys);
    }
    if (_nextBit(sys, 1)) {
        _Error(sys, "load_chroma_intra_quantizer_matrix == 1");
    }
    if (_nextBit(sys, 1)) {
        _Error(sys, "load_chroma_non_intra_quantizer_matrix == 1");
    }
}

/* Parses an MPEG-2 picture display extension and stores frame center offsets. */
void _pictureDisplayExtension(MpegSys *sys)
{
    int count, i;

    if (sys->progressiveSequence) {
        if (sys->repeatFirstField) {
            count = sys->topFieldFirst ? 3 : 2;
        } else {
            count = 1;
        }
    } else if (sys->pictureStructure != FRAME_PICTURE) {
        count = 1;
    } else {
        count = sys->repeatFirstField ? 3 : 2;
    }
    for (i = 0; i < count; i++) {
        sys->frameCenterX[i] = _nextBit(sys, 16);
        _nextBit(sys, 1);
        sys->frameCenterY[i] = _nextBit(sys, 16);
        _nextBit(sys, 1);
    }
}

/* Selects the target reference image for the current picture structure, decodes picture data, and marks it valid. */
int _decPicture(MpegSys *sys)
{
    RefImage *image;
    int result;

    if (sys->pictureStructure == FRAME_PICTURE && sys->secondField) {
        _Error(sys, "odd number of field pictures");
        sys->secondField = 0;
    }
    switch (sys->pictureStructure) {
    case FRAME_PICTURE:
        image = sys->refs[0].z;
        break;
    case TOP_FIELD:
        image = sys->refs[1].z;
        break;
    case BOTTOM_FIELD:
        image = sys->refs[2].z;
        break;
    default:
        image = sys->refs[0].z;
        _Error(sys, "unknown picture sutructure");
        break;
    }
    result = _pictureData0(sys);
    if (result) {
        image->valid = 1;
    }
    return result;
}

/* Outputs the ready reference frame or field pair and advances the pending PTM state. */
void _outputFrame(MpegSys *sys, int frameCount, int pending)
{
    if (pending) {
        if (sys->pictureStructure == FRAME_PICTURE) {
            _dispRefImage(sys, sys->pictureCodingType == B_PICTURE
                          ? sys->refs[0].cur : sys->refs[0].forw, frameCount - 1);
        } else {
            RefImage *top, *bottom;

            if (sys->pictureCodingType == B_PICTURE) {
                top = sys->refs[1].cur;
                bottom = sys->refs[2].cur;
            } else {
                top = sys->refs[1].forw;
                bottom = sys->refs[2].forw;
            }
            _dispRefImageField(sys, top, bottom, frameCount - 1);
        }
    }
    if (sys->hasPtm == PTM_PENDING) {
        sys->hasPtm = PTM_READY;
    }
}

/* Rotates reference picture slots, checks reference validity, and populates metadata on the destination RefImage. */
int _updateRefImage(MpegSys *sys, int isSecond)
{
    RefImage *image = NULL;
    int canDecode = 0;
    int needed = sys->pictureStructure == FRAME_PICTURE ? 2 : 4;

    if (sys->pictureCodingType == B_PICTURE) {
        sys->refs[0].z = sys->refs[0].cur;
        sys->refs[1].z = sys->refs[1].cur;
        sys->refs[2].z = sys->refs[2].cur;
        if (sys->countI + sys->countP >= needed) {
            sys->broken = 0;
            sys->brokenLink = 0;
            sys->closedGop = 0;
        }
        if ((sys->broken || sys->brokenLink) && !sys->closedGop) {
            sys->refs[0].forw->valid = 0;
            sys->refs[1].forw->valid = 0;
            sys->refs[2].forw->valid = 0;
        }
        sys->broken = 0;
        sys->brokenLink = 0;
        if (sys->pictureStructure == FRAME_PICTURE) {
            if ((sys->refs[0].forw->valid == 1 || sys->closedGop) &&
                sys->refs[0].back->valid == 1) {
                canDecode = 1;
            }
        } else if (((sys->refs[1].forw->valid == 1 && sys->refs[2].forw->valid == 1) ||
                    sys->closedGop) &&
                   sys->refs[1].back->valid == 1 &&
                   sys->refs[2].back->valid == 1) {
            canDecode = 1;
        }
    } else {
        if (!isSecond) {
            RefImage *swap = sys->refs[0].forw;
            sys->refs[0].forw = sys->refs[0].back;
            sys->refs[0].back = swap;
            swap = sys->refs[1].forw;
            sys->refs[1].forw = sys->refs[1].back;
            sys->refs[1].back = swap;
            swap = sys->refs[2].forw;
            sys->refs[2].forw = sys->refs[2].back;
            sys->refs[2].back = swap;
        }
        sys->refs[0].z = sys->refs[0].back;
        sys->refs[1].z = sys->refs[1].back;
        sys->refs[2].z = sys->refs[2].back;
        if (sys->pictureStructure == FRAME_PICTURE) {
            if (sys->pictureCodingType != P_PICTURE || sys->refs[0].forw->valid == 1) {
                canDecode = 1;
            }
        } else {
            RefImage *other = sys->pictureStructure == TOP_FIELD
                ? sys->refs[2].z : sys->refs[1].z;
            if (sys->pictureCodingType != P_PICTURE ||
                (isSecond && other->valid == 1) ||
                (sys->refs[1].forw->valid == 1 && sys->refs[2].forw->valid == 1)) {
                canDecode = 1;
            }
        }
    }

    switch (sys->pictureStructure) {
    case FRAME_PICTURE:
        image = sys->refs[0].z;
        break;
    case TOP_FIELD:
        image = sys->refs[1].z;
        break;
    case BOTTOM_FIELD:
        image = sys->refs[2].z;
        break;
    }
    image->valid = 0;
    image->pts = sys->pts;
    image->dts = sys->dts;
    image->type = sys->pictureCodingType;
    image->structure = sys->pictureStructure;
    image->progressiveSeq = sys->progressiveSequence;
    image->progressiveFrame = sys->progressiveFrame;
    image->topFirst = sys->topFieldFirst;
    image->repeat = sys->repeatFirstField;
    image->centerX[0] = sys->frameCenterX[0];
    image->centerX[1] = sys->frameCenterX[1];
    image->centerX[2] = sys->frameCenterX[2];
    image->centerY[0] = sys->frameCenterY[0];
    image->centerY[1] = sys->frameCenterY[1];
    image->centerY[2] = sys->frameCenterY[2];
    image->displayWidth = sys->displayHorizontalSize;
    image->displayHeight = sys->displayVerticalSize;
    return canDecode;
}

/* Checks whether the caller's output buffer is large enough for the decoded picture. */
static int _isOutSizeOK(MpegSys *sys, RefImage *image)
{
    char message[ERROR_LENGTH];
    int ok;

    if (sys->outputHeight) {
        ok = sys->outputWidth >= image->width && sys->outputHeight >= image->height;
    } else {
        ok = sys->blocks >= image->widthMB * image->heightMB;
    }
    if (!ok) {
        sprintf(message, "Too small buffer size for %dx%d picture\n",
                image->width, image->height);
        _Error(sys, message);
    }
    return ok;
}

/* Copies a decoded RAW8 reference image column by column into the output buffer via SPR DMA. */
static void _cpr8(MpegSys *sys, RefImage *image)
{
    u_int src = PHYS(image->data);
    u_int dst = PHYS(sys->image);
    int srcStep, dstStep, qwc, passes;
    int field, x;

    if (sys->pictureStructure == FRAME_PICTURE || sys->outputHeight == 0) {
        srcStep = image->heightMB * sizeof(sceIpuRAW8);
        qwc = srcStep >> 4;
        if (sys->outputHeight != 0) {
            dstStep = (sys->outputHeight >> 4) * sizeof(sceIpuRAW8);
        } else {
            dstStep = srcStep;
        }
        passes = 1;
    } else {
        srcStep = (image->heightMB >> 1) * sizeof(sceIpuRAW8);
        qwc = srcStep >> 4;
        dstStep = (sys->outputHeight >> 4) * (sizeof(sceIpuRAW8) / 2);
        passes = 2;
    }

    for (field = 0; field < passes; field++) {
        u_int dstCol = dst;

        for (x = 0; x < image->widthMB; x++) {
            DIntr();
            D9_SADR = 0;
            D9_MADR = src;
            D9_QWC = qwc;
            D9_CHCR = DMA_START | DMA_TO_DEVICE;
            EIntr();
            WAIT_WHILE(D9_CHCR & DMA_START);
            DIntr();
            D8_SADR = 0;
            D8_MADR = dstCol;
            D8_QWC = qwc;
            D8_CHCR = DMA_START;
            EIntr();
            WAIT_WHILE(D8_CHCR & DMA_START);
            WAIT_WHILE(D8_QWC);
            dstCol += dstStep;
            src += srcStep;
        }
        dst += sys->blocks * (sizeof(sceIpuRAW8) / 2);
    }
}

/* Records the first output frame index and signals that a decoded picture is ready. */
static void _markOutput(MpegSys *sys)
{
    if (sys->started != OUTPUT_DONE) {
        sys->started = OUTPUT_DONE;
        sys->frameBase = sys->frameCount;
    }
    sys->outputReady = 1;
}

/* Computes output PTS (interpolating or applying pending PTM if needed), DTS, and packed picture flags. */
static void _getPtsDtsFlags(MpegSys *sys, RefImage *image,
                            long *pts, long *dts, u_long *flags)
{
    if (sys->useGap && image->pts < 0 && sys->lastFrame >= 0) {
        int fields = sys->time;
        int carry = (fields & 1) * (sys->gap & 1) * (sys->timeValid & 1);
        int delta = (int)((sys->gap * fields) >> 1) + carry;

        *pts = sys->lastFrame + delta;
        if ((fields & 1) * (sys->gap & 1)) {
            sys->timeValid++;
        }
    } else {
        *pts = image->pts;
    }
    if (sys->hasPtm == PTM_READY && sys->ptm >= 0) {
        *pts = sys->ptm;
        sys->hasPtm = 0;
        sys->ptm = NO_PTS;
    }
    *dts = image->dts;
    *flags = ((u_long)image->type)
           | ((u_long)image->structure << 3)
           | ((u_long)image->repeat << 5)
           | ((u_long)image->topFirst << 6)
           | ((u_long)image->progressiveFrame << 7)
           | ((u_long)image->progressiveSeq << 8);
}

/* Populates frame output metadata and converts or copies a frame reference image to the output buffer. */
void _dispRefImage(MpegSys *sys, RefImage *image, int frame)
{
    u_int displayMode;

    _getPtsDtsFlags(sys, image, &sys->owner->pts, &sys->owner->dts, &sys->owner->flags);
    sys->lastFrame = sys->owner->pts;
    displayMode = sys->owner->flags >> FLAG_REPEAT;
    sys->time = _showCount[displayMode & DISPLAY_MASK];
    sys->width = image->displayWidth;
    sys->height = image->displayHeight;
    sys->center[0] = image->centerX[0];
    sys->center[1] = image->centerX[1];
    sys->center[2] = image->centerX[2];
    sys->center[3] = image->centerY[0];
    sys->center[4] = image->centerY[1];
    sys->center[5] = image->centerY[2];
    if (_isOutSizeOK(sys, image) && image->valid == 1) {
        if (sys->rgb) {
            _csc_storeRefImage(sys, image);
        } else {
            _cpr8(sys, image);
        }
        _markOutput(sys);
    }
}

/* Populates paired-field output metadata and converts or copies top and bottom field images to output. */
void _dispRefImageField(MpegSys *sys, RefImage *top, RefImage *bottom, int frame)
{
    RefImage *first, *second;
    int topFirst = 0;

    if (sys->pictureStructure == BOTTOM_FIELD) {
        first = top;
        second = bottom;
        topFirst = 1 << FLAG_TOP_FIRST;
    } else {
        first = bottom;
        second = top;
    }
    _getPtsDtsFlags(sys, first, &sys->owner->pts, &sys->owner->dts, &sys->owner->flags);
    sys->lastFrame = sys->owner->pts;
    sys->time = 1;
    _getPtsDtsFlags(sys, second, &sys->owner->pts2nd, &sys->owner->dts2nd, &sys->owner->flags2nd);
    sys->lastFrame = sys->owner->pts2nd;
    sys->time = 1;
    sys->owner->flags |= topFirst;
    sys->owner->flags2nd |= topFirst;
    sys->width = first->displayWidth;
    sys->height = first->displayHeight;
    sys->center[0] = first->centerX[0];
    sys->center[1] = second->centerX[1];
    sys->center[3] = first->centerY[0];
    sys->center[4] = second->centerY[1];
    if (_isOutSizeOK(sys, top) && top->valid == 1 && bottom->valid == 1) {
        top->heightMB <<= 1;
        if (sys->rgb) {
            _csc_storeRefImage(sys, top);
        } else {
            _cpr8(sys, top);
        }
        top->heightMB >>= 1;
        _markOutput(sys);
    }
}

/* Builds a DMAC channel-9 chain to fetch reference macroblock pairs into scratchpad RAM. */
void dmaRefImage(MpegSys *sys)
{
    static DmaTag _sprtagdata[8] __attribute__((aligned(64)));
    DmaTag *tag = (DmaTag *)UNCACHED(PHYS(_sprtagdata));
    int count = MB(sys).count;
    int i;

    for (i = 0; i < count; i++) {
        tag[0].lo = DMA_TAG(MB(sys).left[i], DMA_REF, 2 * MB_QWC);
        tag[1].lo = DMA_TAG(MB(sys).right[i], (i == count - 1) ? DMA_REFE : DMA_REF, 2 * MB_QWC);
        tag += 2;
    }
    DIntr();
    SYNC();
    D9_SADR = (u_int)MB(sys).scratch;
    D9_TADR = (u_int)_sprtagdata;
    D9_QWC = 0;
    D9_CHCR = DMA_START | DMA_CHAIN | DMA_TO_DEVICE;
    EIntr();
}

/* Starts a DMAC channel-3 transfer from the IPU into scratchpad RAM. */
void receiveDataFromIPU(void *dst, int size)
{
    DIntr();
    D3_MADR = PHYS(dst) | DMA_SPR;
    D3_QWC = size >> 4;
    D3_CHCR = DMA_START;
    EIntr();
}

/* Runs a single IPU color-space conversion into dst for up to 1023 macroblocks. */
void _doCSC(MpegSys *sys, void *dst, int mbc)
{
    sceMpegCbData cb;

    WAIT_WHILE(IPU_CTRL & IPU_BUSY);
    DIntr();
    D3_MADR = PHYS(dst);
    D3_QWC = mbc * MB_RGB_QWC;
    D3_CHCR = DMA_START;
    EIntr();
    _sendIpuCommand(sys, IPU_CSC | mbc);
    cb.type = sceMpegCbBackground;
    _dispatchMpegCallback(sys->owner, &cb);
    WAIT_WHILE((D3_CHCR >> 8) & 1);
    WAIT_WHILE(IPU_CTRL & IPU_BUSY);
}

/* DMAC channel-3 interrupt handler that chains remaining 1023-macroblock IPU CSC transfers. */
static int _ch3dmaCSC(int ch, void *arg, void *addr)
{
    CscDmaState *state = arg;

    D_STAT = 1 << DMA_IPU_FROM;
    state->count++;
    if (D3_QWC || (D3_CHCR & DMA_START)) {
        state->error = 1;
        return 0;
    }
    if (state->count < state->total - 1) {
        DIntr();
        D3_MADR = state->madr;
        D3_QWC = CSC_MAX_MB * MB_RGB_QWC;
        D3_CHCR = DMA_START;
        EIntr();
        IPU_CMD = IPU_CSC | CSC_MAX_MB;
        state->madr = PHYS(state->madr + CSC_MAX_MB * sizeof(sceIpuRGB32));
    } else if (state->count == state->total - 1) {
        state->mbc -= state->count * CSC_MAX_MB;
        DIntr();
        D3_MADR = state->madr;
        D3_QWC = state->mbc * MB_RGB_QWC;
        D3_CHCR = DMA_START;
        EIntr();
        IPU_CMD = IPU_CSC | state->mbc;
    }
    ExitHandler();
    return 0;
}

/* Runs an interrupt-chained IPU color-space conversion into dst for more than 1023 macroblocks. */
void _doCSC2(MpegSys *sys, void *dst, int mbc)
{
    sceMpegCbData cb;
    CscDmaState state;
    int handlerId;

    state.mbc = mbc;
    state.madr = PHYS((u_int)dst + CSC_MAX_MB * sizeof(sceIpuRGB32));
    state.error = 0;
    state.count = 0;
    state.total = mbc / CSC_MAX_MB + 1;

    WAIT_WHILE(IPU_CTRL & IPU_BUSY);
    handlerId = AddDmacHandler2(DMA_IPU_FROM, _ch3dmaCSC, 0, &state);
    D_STAT = 1 << DMA_IPU_FROM;
    EnableDmac(DMA_IPU_FROM);
    DIntr();
    D3_MADR = PHYS(dst);
    D3_QWC = CSC_MAX_MB * MB_RGB_QWC;
    D3_CHCR = DMA_START;
    EIntr();
    IPU_CMD = IPU_CSC | CSC_MAX_MB;
    cb.type = sceMpegCbBackground;
    _dispatchMpegCallback(sys->owner, &cb);
    WAIT_WHILE(state.count < state.total);
    if (state.error) {
        _Error(sys, "CSC handler error\n");
    }
    WAIT_WHILE(IPU_CTRL & IPU_BUSY);
    DisableDmac(DMA_IPU_FROM);
    RemoveDmacHandler(DMA_IPU_FROM, handlerId);
}

/* DMAC channel-4 interrupt handler that feeds large buffers to the IPU in 65535-quadword chunks. */
int _ch4dma(int ch, void *arg, void *addr)
{
    Ch4DmaState *state = arg;

    D_STAT = 1 << DMA_IPU_TO;
    if (state->qwc == 0) {
        return 1;
    }
    if (state->qwc > MAX_DMA_QWC) {
        DIntr();
        D4_MADR = state->madr;
        D4_QWC = MAX_DMA_QWC;
        D4_CHCR = DMA_START | DMA_TO_DEVICE;
        EIntr();
        state->qwc -= MAX_DMA_QWC;
        state->madr = PHYS(state->madr + MAX_DMA_QWC * 16);
    } else {
        DIntr();
        D4_MADR = state->madr;
        D4_QWC = state->qwc;
        D4_CHCR = DMA_START | DMA_TO_DEVICE;
        EIntr();
        state->qwc = 0;
    }
    return 0;
}

/* Converts a RAW8 reference image to RGB32 via IPU CSC, using channel-4 DMA chaining for large frames. */
void _csc_storeRefImage(MpegSys *sys, RefImage *image)
{
    sceMpegCbData cb;
    Ch4DmaState state;
    int mbc;

    mbc = image->widthMB * image->heightMB;
    cb.type = sceMpegCbStopDMA;
    _dispatchMpegCallback(sys->owner, &cb);
    if (IPU_CTRL & IPU_ECD) {
        IPU_CTRL = IPU_RESET;
    }
    do {
    } while ((int)IPU_CTRL < 0);
    _sendIpuCommand(sys, IPU_BCLR);
    do {
    } while ((int)IPU_CTRL < 0);

    state.madr = PHYS(image->data);
    state.qwc = mbc * MB_QWC;
    if (state.qwc > MAX_DMA_QWC) {
        int handlerId = AddDmacHandler2(DMA_IPU_TO, _ch4dma, 0, &state);

        D_STAT = 1 << DMA_IPU_TO;
        EnableDmac(DMA_IPU_TO);
        DIntr();
        D4_MADR = state.madr;
        D4_QWC = MAX_DMA_QWC;
        D4_CHCR = DMA_START | DMA_TO_DEVICE;
        EIntr();
        state.madr = PHYS(state.madr + MAX_DMA_QWC * 16);
        state.qwc -= MAX_DMA_QWC;
        if (mbc <= CSC_MAX_MB) {
            _doCSC(sys, sys->image, mbc);
        } else {
            _doCSC2(sys, sys->image, mbc);
        }
        DisableDmac(DMA_IPU_TO);
        RemoveDmacHandler(DMA_IPU_TO, handlerId);
    } else {
        DIntr();
        D4_MADR = PHYS(image->data);
        D4_QWC = state.qwc;
        D4_CHCR = DMA_START | DMA_TO_DEVICE;
        EIntr();
        state.qwc = 0;
        if (mbc <= CSC_MAX_MB) {
            _doCSC(sys, sys->image, mbc);
        } else {
            _doCSC2(sys, sys->image, mbc);
        }
    }
    cb.type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(sys->owner, &cb);
}
