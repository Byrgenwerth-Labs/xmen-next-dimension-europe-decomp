/* MPEG decoder control and picture loop. */
#include "libmpeg.h"

static int _getpic(sceMpeg *mp);
static int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit);
static int _decodeOrSkip(sceMpeg *mp, int count, int limit);
static int _decodeOrSkipField(sceMpeg *mp, int count, int limit);

/* Halts IPU DMA channels 3 and 4 under disabled interrupts and initializes the IPU. */
void sceMpegInit(void)
{
    DIntr();
    eeWrite32(&D_ENABLEW, D_ENABLER | DMA_SUSPEND);
    D3_CHCR &= ~DMA_START;
    D4_CHCR &= ~DMA_START;
    D_ENABLEW = eeRead32(&D_ENABLER) & ~DMA_SUSPEND;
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
    sys->interpolatePts = 0;
    sys->framePeriod = 0;
    sys->previousPts = -1;
    sys->displayFields = 0;
    sys->halfTicks = 0;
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
    sys->maxTemporalIndex = -1;
    sys->temporalBase = 0;
    sys->scratch = IPU_SCRATCH;
    sys->newGop = 0;
    /* No explicit success result is visible in the original. */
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
    sys->previousPts = -1;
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
            } while (type && sys->pictureStructure != sys->firstField && sys->mpeg2);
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
