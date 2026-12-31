#include "mpegpriv.h"
#include "eeio.h"
#include "eeintr.h"

#define IPU_IMAGE(p) UNCACHED((u_int)(p) & 0x0fffffff)
enum { DMAC_HOLD = 0x10000, DMA_START = 0x100, IMAGE_ALIGNMENT = 64 };
enum { SEQUENCE_END, I_PICTURE, P_PICTURE, B_PICTURE, D_PICTURE };

static int _getpic(sceMpeg *);
static int _decodeOrSkip(sceMpeg *, int, int);
static int _decodeOrSkipField(sceMpeg *, int, int);

/* Halt both IPU DMA channels with EE interrupt and device instructions. */
void sceMpegInit(void)
{
    DI();
    DPUT_W(D_ENABLEW, DGET_W(D_ENABLER) | DMAC_HOLD);
    DPUT_W(D3_CHCR, DGET_W(D3_CHCR) & ~DMA_START);
    DPUT_W(D4_CHCR, DGET_W(D4_CHCR) & ~DMA_START);
    DPUT_W(D_ENABLEW, DGET_W(D_ENABLER) & ~DMAC_HOLD);
    EI();
    DPUT_W(D3_QWC, 0);
    DPUT_W(D4_QWC, 0);
    sceIpuInit();
}

/* Build the decoder state and stream registry in the supplied work area.
 * The game declares int but videoDecCreate ignores the result. Guess: only
 * the error path has an explicit return. Success tail-calls _alalcSetDynamic. */
int sceMpegCreate(sceMpeg *mp, u_char *work, int size)
{
    MpegSystem *sys = (MpegSystem *)(((u_int)work + 3) / 4 * 4);
    size -= (u_char *)sys - work;
    if (size >= sizeof(*sys)) {
        mp->sys = sys;
        _alalcInit(&sys->arena, (u_char *)(sys + 1), size - sizeof(*sys));
        mp->width = 0;
        mp->height = 0;
        mp->frameCount = 0;
        mp->pts = -1;
        mp->dts = -1;
        mp->flags = 0;
        mp->pts2nd = -1;
        mp->dts2nd = -1;
        mp->flags2nd = 0;
        sys->center[0] = 0;
        sys->center[1] = 0;
        sys->center[2] = 0;
        sys->center[3] = 0;
        sys->center[4] = 0;
        sys->center[5] = 0;
        sys->dispWidth = 0;
        sys->dispHeight = 0;
        sys->structure = 0;
        sys->image = NULL;
        sys->width = 0;
        sys->height = 0;
        sys->mbcount = 0;
        sys->brokenLink = 0;
        sys->usePtm = 0;
        sys->ptm = -1;
        sys->callback[sceMpegCbError].func = NULL;
        sys->callback[sceMpegCbNodata].func = NULL;
        sys->callback[sceMpegCbStopDMA].func = _defStopDMA;
        sys->callback[sceMpegCbRestartDMA].func = _defRestartDMA;
        sys->callback[sceMpegCbBackground].func = NULL;
        sys->callback[sceMpegCbTimeStamp].func = NULL;
        sys->callback[sceMpegCbStr].func = NULL;
        sys->streams = _alalcAlloc(&sys->arena, MAX_STREAMS * sizeof(MpegStream), 8);
        sys->nstreams = 0;
        sys->sequence[0] = 0;
        sys->sequence[1] = 0;
        sys->sequence[2] = 0;
        sys->useGap = 0;
        sys->gap = 0;
        sys->lastPts = 0;
        sys->flags = 0;
        sys->skipped = 0;
        sys->lastIndex = -1;
        sys->rgb = 1;
        sys->ni = DECODE_ALL;
        sys->np = DECODE_ALL;
        sys->nb = DECODE_ALL;
        _theSceMpeg = mp;
        _clearOnce();
        sceMpegReset(mp);
        sceMpegClearRefBuff(mp);
        _forwFrame = &_refFrame0;
        _backFrame = &_refFrame1;
        _zFrame = &_refFrame2;
        _forwTop = &_refTop0;
        _backTop = &_refTop1;
        _zTop = &_refTop2;
        _forwBot = &_refBot0;
        _backBot = &_refBot1;
        _zBot = &_refBot2;
        _alalcSetDynamic(&sys->arena);
    } else {
        _Error("The size of work area is too small");
        return 0;
    }
}

/* Submit the bitstream plus a word of padding, rounded to quadwords. */
void sceMpegAddBs(sceMpeg *mp, u_char *data, int size)
{
    _bsDatap = data;
    _bsDataSize = (size + 4 + 15) / 16 * 16;
    _sendDataToIPU(_bsDatap, _bsDataSize);
}

/* Request a decoded RGB picture in uncached memory. */
int sceMpegGetPicture(sceMpeg *mp, sceIpuRGB32 *rgb32, int mbcount)
{
    MpegSystem *sys = mp->sys;
    sys->rgb = 1;
    sys->image = IPU_IMAGE(rgb32);
    sys->mbcount = mbcount;
    sys->width = sys->height = 0;
    return _getpic(mp);
}

/* Request raw YCbCr macroblocks with the stream's dimensions. */
int sceMpegGetPictureRAW8(sceMpeg *mp, sceIpuRAW8 *raw, int mbcount)
{
    MpegSystem *sys = mp->sys;
    sys->rgb = 0;
    sys->image = IPU_IMAGE(raw);
    sys->mbcount = mbcount;
    sys->width = sys->height = 0;
    return _getpic(mp);
}

/* Set explicit output dimensions in macroblocks for a raw picture. */
int sceMpegGetPictureRAW8xy(sceMpeg *mp, sceIpuRAW8 *raw, int x, int y)
{
    MpegSystem *sys = mp->sys;
    sys->rgb = 0;
    sys->image = IPU_IMAGE(raw);
    sys->mbcount = x * y;
    sys->width = x * MB_SIZE;
    sys->height = y * MB_SIZE;
    return _getpic(mp);
}

/* Set the number of I, P and B pictures to decode per group. */
void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb)
{
    MpegSystem *sys = mp->sys;
    sys->ni = ni;
    sys->np = np;
    sys->nb = nb;
}

/* Return the three picture limits. */
void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb)
{
    MpegSystem *sys = mp->sys;
    *ni = sys->ni;
    *np = sys->np;
    *nb = sys->nb;
}

/* Test whether a sequence end has been encountered. */
int sceMpegIsEnd(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    return sys->end;
}

/* The reference queue is empty until a frame has been decoded. */
int sceMpegIsRefBuffEmpty(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    return !sys->frames;
}

/* Reset per-sequence state without discarding callbacks. */
void sceMpegReset(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    sys->end = 0;
    sys->frames = 0;
    sys->started = 0;
    mp->frameCount = 0;
    sys->lastIndex = -1;
    sys->skipped = 0;
    _clearEach();
    _totalFrames = 0;
    _initSeqAgain();
}

/* Invalidate the forward and backward frame and field references. */
int sceMpegClearRefBuff(sceMpeg *mp)
{
    if (_forwFrame) _forwFrame->valid = 0;
    if (_forwTop) _forwTop->valid = 0;
    if (_forwBot) _forwBot->valid = 0;
    if (_backFrame) _backFrame->valid = 0;
    if (_backTop) _backTop->valid = 0;
    if (_backBot) _backBot->valid = 0;
    return 1;
}

/* Replace one callback and return the previous function. */
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, sceMpegCbType type,
                                   sceMpegCallback callback, void *arg)
{
    MpegSystem *sys = mp->sys;
    sceMpegCallback old = sys->callback[type].func;
    sys->callback[type].func = callback;
    sys->callback[type].arg = arg;
    return old;
}

/* Deliver an event when both decoder and handler are available. */
int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *data)
{
    MpegSystem *sys;
    sceMpegCallback func;
    int result = 0;
    if (mp && (sys = mp->sys) && (func = sys->callback[data->type].func))
        result = func(mp, data, sys->callback[data->type].arg);
    return result;
}

/* Notify the application that the decoder needs more input. */
int _dispatchMpegCbNodata(sceMpeg *mp)
{
    sceMpegCbData data;
    data.type = sceMpegCbNodata;
    return _dispatchMpegCallback(mp, &data);
}

/* Enable the supplied default presentation interval. */
void sceMpegSetDefaultPtsGap(sceMpeg *mp, long gap)
{
    MpegSystem *sys = mp->sys;
    sys->useGap = 1;
    sys->gap = gap;
}

/* Disable the default presentation interval. */
void sceMpegResetDefaultPtsGap(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    sys->useGap = 0;
    sys->gap = 0;
}

/* Replace the active decoder's image buffer. */
void sceMpegSetImageBuff(void *image)
{
    MpegSystem *sys = _theSceMpeg->sys;
    sys->image = image;
}

/* Return the display width. */
int sceMpegDispWidth(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    return sys->dispWidth;
}

/* Return the display height. */
int sceMpegDispHeight(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    return sys->dispHeight;
}

/* Return the display center offsets. */
int *sceMpegDispCenterOffX(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    return sys->center;
}

/* The Y entry returns the same base address in this release. */
int *sceMpegDispCenterOffY(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    return sys->center;
}

/* Exchange the broken-link flag. */
int sceSetBrokenLink(sceMpeg *mp, int broken)
{
    MpegSystem *sys = mp->sys;
    int old = sys->brokenLink;
    sys->brokenLink = broken;
    return old;
}

/* Set the presentation time and mark it available. */
void sceSetPtm(sceMpeg *mp, long ptm)
{
    MpegSystem *sys = mp->sys;
    sys->ptm = ptm;
    sys->usePtm = 1;
}

/* Initialize both work-area cursors at the beginning of the arena. */
void _alalcInit(MpegArena *arena, u_char *base, int size)
{
    arena->base = (u_int)base;
    arena->size = size;
    arena->next = (u_int)base;
    arena->dynamic = (u_int)base;
}

/* Mark the first temporary allocation. Returning its address is a guess. */
int _alalcSetDynamic(MpegArena *arena)
{
    arena->dynamic = arena->next;
    return arena->dynamic;
}

/* Discard all temporary allocations together. */
void _alalcFree(MpegArena *arena)
{
    arena->next = arena->dynamic;
}

/* Allocate an aligned region and leave the cursor unchanged on failure. */
void *_alalcAlloc(MpegArena *arena, u_int size, u_int alignment)
{
    u_int p = (arena->next + alignment - 1) / alignment * alignment;
    if (p + size <= arena->base + arena->size) {
        arena->next = p + size;
        return (void *)p;
    }
    _Error("work area size is too small");
    return NULL;
}

/* Return remaining space in bytes. */
u_int _alalcRest(MpegArena *arena)
{
    return arena->base + arena->size - arena->next;
}

/* Read headers until an output picture becomes available. */
static int _getpic(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    int type = I_PICTURE, result = 0;
    sys->end = 0;
    if ((u_int)sys->image & (IMAGE_ALIGNMENT - 1)) {
        _Error1("image buffer needs to be aligned to 64byte boundary(0x%08x)", sys->image);
        return -1;
    }
    _isOutputPicture = 0;
    do {
        if (result != -1) {
            do {
                type = _nextHeader();
            } while (type && _picture_structure != sys->structure);
        }
        switch (type) {
        case SEQUENCE_END:
            _sceMpegFlush(mp);
            sys->end = 1;
            break;
        case I_PICTURE:
            sys->icount = sys->pcount = sys->bcount = 0;
            result = _decodeOrSkip(mp, sys->icount, sys->ni);
            sys->icount++;
            break;
        case P_PICTURE:
            result = _decodeOrSkip(mp, sys->pcount, sys->np);
            sys->pcount++;
            break;
        case B_PICTURE:
        case D_PICTURE:
            result = _decodeOrSkip(mp, sys->bcount, sys->nb);
            sys->bcount++;
            break;
        }
    } while (!_isOutputPicture);
    return 1;
}

/* Decode or skip one picture, then advance the frame counters. */
static int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit)
{
    MpegSystem *sys = mp->sys;
    int skip = 0, result;
    if (limit == DECODE_ALL || count < limit) {
        if (!sys->started) {
            mp->frameCount = 0;
            sys->started = 1;
        }
        result = _updateRefImage(0);
        result = result && _decPicture(_totalFrames, sys->frames);
    } else {
        result = _updateRefImage(0);
        _dispatchMpegCbNodata(mp);
        skip = 1;
    }
    _outputFrame(_totalFrames, sys->frames);
    if (_picture_structure != FRAME_PICTURE && !skip)
        _isSecondField = !_isSecondField;
    mp->frameCount = _totalFrames - sys->skipped;
    if (!_isSecondField) {
        _totalFrames++;
        sys->frames++;
    }
    return result;
}

/* Select frame or paired-field decoding. */
static int _decodeOrSkip(sceMpeg *mp, int count, int limit)
{
    if (_picture_structure != FRAME_PICTURE)
        return _decodeOrSkipField(mp, count, limit);
    return _decodeOrSkipFrame(mp, count, limit);
}

/* Pair complementary fields and report a missing or mismatched second field. */
static int _decodeOrSkipField(sceMpeg *mp, int count, int limit)
{
    MpegSystem *sys = mp->sys;
    int decode = 0, result, second, updated;
    _isSecondField = 0;
    if (limit == DECODE_ALL || count < limit)
        decode = 1;
    if (!sys->started) {
        mp->frameCount = 0;
        sys->started = 1;
    }
    if (_updateRefImage(0) && decode)
        _decPicture(_totalFrames, sys->frames);
    _isSecondField = 1;
    if (!_nextHeader()) {
        _sceMpegFlush(mp);
        sys->end = 1;
        return 0;
    }
    second = sys->structure == TOP_FIELD ? BOTTOM_FIELD : TOP_FIELD;
    if (_picture_structure != second)
        return -1;
    updated = 0;
    if (_updateRefImage(1))
        updated = 1;
    result = 0;
    if (updated && decode && _decPicture(_totalFrames, sys->frames))
        result = 1;
    _outputFrame(_totalFrames, sys->frames);
    _isSecondField = 0;
    mp->frameCount = _totalFrames - sys->skipped;
    _totalFrames++;
    sys->frames++;
    if (!decode)
        _dispatchMpegCbNodata(mp);
    return result;
}

/* Output a buffered final frame, if present. */
int _sceMpegFlush(sceMpeg *mp)
{
    MpegSystem *sys = mp->sys;
    int flushed = 0;
    if (sys->frames && sys->started) {
        _lastFrame(_totalFrames);
        mp->frameCount = _totalFrames - sys->skipped;
        sys->frames = 0;
        flushed = 1;
    }
    return flushed;
}
