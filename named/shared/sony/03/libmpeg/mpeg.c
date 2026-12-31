/* MPEG decoder API. Original mpeg.c. */
#include "mpeg.h"
#include "ipu.h"

static char __ps2_libinfo__[16] = "PsIIlibmpeg 2800";

#define IMAGE_ADDR(p) UNCACHED((u_int)(p) & DMA_PHYSICAL)
#define IPU_SCRATCH ((void *)0x70003600)
static int _getpic(sceMpeg *);
static int _decodeOrSkip(sceMpeg *, int, int);
static int _decodeOrSkipField(sceMpeg *, int, int);

/* Stop both IPU DMA channels via their hardware registers before initialization. */
int sceMpegInit(void)
{
    int enabled = DIntr();
    WRITE_HW(D_ENABLEW, *D_ENABLER | DMA_SUSPEND);
    WRITE_HW(D3_CHCR, *D3_CHCR & ~DMA_STR);
    WRITE_HW(D4_CHCR, *D4_CHCR & ~DMA_STR);
    WRITE_HW(D_ENABLEW, *D_ENABLER & ~DMA_SUSPEND);
    if (enabled)
        EIntr();
    *D3_QWC = 0;
    *D4_QWC = 0;
    sceIpuInit();
    return 1;
}

/* Lay out the decoder, stream handlers and reference images in caller storage. */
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
    sys->image = 0;
    sys->outputWidth = 0;
    sys->outputHeight = 0;
    sys->blocks = 0;
    sys->broken = 0;
    sys->ptm = NO_PTS;
    sys->hasPtm = 0;
    sys->callbacks[sceMpegCbError].func = 0;
    sys->callbacks[sceMpegCbNodata].func = 0;
    sys->callbacks[sceMpegCbStopDMA].func = _defStopDMA;
    sys->callbacks[sceMpegCbRestartDMA].func = _defRestartDMA;
    sys->callbacks[sceMpegCbBackground].func = 0;
    sys->callbacks[sceMpegCbTimeStamp].func = 0;
    sys->callbacks[sceMpegCbStr].func = 0;
    sys->streams = _alalcAlloc(sys, &sys->arena, STREAM_COUNT * sizeof(MpegStream), 8);
    sys->nstreams = 0;
    sys->unknown114[0] = 0;
    sys->unknown114[1] = 0;
    sys->unknown114[2] = 0;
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
    sys->refs[0].first = &sys->pictures[0];
    sys->refs[0].second = &sys->pictures[1];
    sys->refs[0].frame = &sys->pictures[2];
    sys->refs[1].first = &sys->pictures[3];
    sys->refs[1].second = &sys->pictures[4];
    sys->refs[1].frame = &sys->pictures[5];
    sys->refs[2].first = &sys->pictures[6];
    sys->refs[2].second = &sys->pictures[7];
    sys->refs[2].frame = &sys->pictures[8];
    _alalcSetDynamic(&sys->arena);
    sys->unknown868 = -1;
    sys->unknown864 = 0;
    sys->scratch = IPU_SCRATCH;
    sys->unknown86c = 0;
    return 1;
}

/* The caller owns all storage. */
int sceMpegDelete(sceMpeg *mp)
{
    return 1;
}

/* Submit the bitstream including four extra bytes, rounded up to a quadword. */
int sceMpegAddBs(sceMpeg *mp, u_char *data, int size)
{
    _sendDataToIPU(mp->sys, data, (size + 4 + 15) / 16 * 16);
    return 1;
}

/* Request RGB32 output. */
int sceMpegGetPicture(sceMpeg *mp, sceIpuRGB32 *image, int mbcount)
{
    MpegSys *sys = mp->sys;
    sys->image = IMAGE_ADDR(image);
    sys->blocks = mbcount;
    sys->outputWidth = 0;
    sys->outputHeight = 0;
    sys->rgb = 1;
    return _getpic(mp);
}

/* Request raw 8-bit output. */
int sceMpegGetPictureRAW8(sceMpeg *mp, sceIpuRAW8 *image, int mbcount)
{
    MpegSys *sys = mp->sys;
    sys->image = IMAGE_ADDR(image);
    sys->outputWidth = 0;
    sys->rgb = 0;
    sys->outputHeight = 0;
    sys->blocks = mbcount;
    return _getpic(mp);
}

/* Request raw 8-bit output with explicit macroblock dimensions. */
int sceMpegGetPictureRAW8xy(sceMpeg *mp, sceIpuRAW8 *image, int mbx, int mby)
{
    MpegSys *sys = mp->sys;
    sys->rgb = 0;
    sys->image = IMAGE_ADDR(image);
    sys->blocks = mbx * mby;
    sys->outputWidth = mbx * 16;
    sys->outputHeight = mby * 16;
    return _getpic(mp);
}

/* Request cancellation at the next decoder checkpoint. */
void sceMpegGetPictureAbort(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    sys->abort = 1;
}

/* Set the number of I, P and B pictures to decode. */
void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb)
{
    MpegSys *sys = mp->sys;
    sys->ni = ni;
    sys->np = np;
    sys->nb = nb;
}

/* Return the picture selection limits. */
void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb)
{
    MpegSys *sys = mp->sys;
    *ni = sys->ni;
    *np = sys->np;
    *nb = sys->nb;
}

/* Test for end of sequence. */
int sceMpegIsEnd(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    return sys->end;
}

/* Test whether there is any buffered reference output. */
int sceMpegIsRefBuffEmpty(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    return sys->pending == 0;
}

/* Reset sequence state while preserving the work area and callbacks. */
int sceMpegReset(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    sys->abort = 0;
    sys->end = 0;
    sys->pending = 0;
    sys->started = 0;
    mp->frameCount = 0;
    sys->frameBase = 0;
    sys->lastFrame = -1;
    _clearEach(sys);
    sys->frameCount = 0;
    _initSeqAgain(sys);
    return 1;
}

/* Invalidate both field references in each reference set. */
int sceMpegClearRefBuff(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    if (sys->refs[0].first)
        sys->refs[0].first->valid = 0;
    if (sys->refs[1].first)
        sys->refs[1].first->valid = 0;
    if (sys->refs[2].first)
        sys->refs[2].first->valid = 0;
    if (sys->refs[0].second)
        sys->refs[0].second->valid = 0;
    if (sys->refs[1].second)
        sys->refs[1].second->valid = 0;
    if (sys->refs[2].second)
        sys->refs[2].second->valid = 0;
    return 1;
}

/* Register a callback with the caller's EE gp register. */
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, sceMpegCbType type, sceMpegCallback func, void *data)
{
    MpegSys *sys = mp->sys;
    sceMpegCallback old = sys->callbacks[type].func;
    void *gp;
    sys->callbacks[type].func = func;
    sys->callbacks[type].data = data;
    __asm__("move %0,$gp" : "=r"(gp) : : "memory");
    sys->callbacks[type].gp = gp;
    return old;
}

/* Switch the special gp register for the duration of the callback. */
int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cb)
{
    MpegSys *sys;
    sceMpegCallback func;
    void *gp;
    int result = 0;
    if (mp && (sys = mp->sys) && (func = sys->callbacks[cb->type].func)) {
        void *context = sys->callbacks[cb->type].gp;
        __asm__("move %0,$gp" : "=r"(gp) : : "memory");
        __asm__("move $gp,%0" : : "r"(context) : "memory");
        result = func(mp, cb, sys->callbacks[cb->type].data);
        __asm__("move $gp,%0" : : "r"(gp) : "memory");
    }
    return result;
}

/* Signal that the decoder needs more input. */
int _dispatchMpegCbNodata(sceMpeg *mp)
{
    sceMpegCbData cb;
    cb.type = sceMpegCbNodata;
    _dispatchMpegCallback(mp, &cb);
    return 1;
}

/* Enable a caller-provided presentation timestamp interval. */
int sceMpegSetDefaultPtsGap(sceMpeg *mp, long gap)
{
    MpegSys *sys = mp->sys;
    sys->useGap = 1;
    sys->gap = gap;
    return 1;
}

/* Clear the default timestamp interval. */
int sceMpegResetDefaultPtsGap(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    sys->useGap = 0;
    sys->gap = 0;
    return 1;
}

/* Replace the image destination. */
int sceMpegSetImageBuff(sceMpeg *mp, void *image)
{
    MpegSys *sys = mp->sys;
    sys->image = image;
    return 1;
}

/* Return the display width. */
int sceMpegDispWidth(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    return sys->width;
}

/* Return the display height. */
int sceMpegDispHeight(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    return sys->height;
}

/* Return the display centre offset array (both accessors have the same base). */
int * sceMpegDispCenterOffX(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    return sys->center;
}

/* Return the display centre offset array (both accessors have the same base). */
int * sceMpegDispCenterOffY(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    return sys->center;
}

/* Exchange the broken-link flag. */
int sceSetBrokenLink(sceMpeg *mp, int broken)
{
    MpegSys *sys = mp->sys;
    int old = sys->broken;
    sys->broken = broken;
    return old;
}

/* Record a presentation time and mark it present. */
int sceSetPtm(sceMpeg *mp, long ptm)
{
    MpegSys *sys = mp->sys;
    sys->ptm = ptm;
    sys->hasPtm = 1;
    return 1;
}

/* Start with the whole region available. */
void _alalcInit(MpegArena *arena, u_char *base, u_int size)
{
    arena->base = base;
    arena->size = size;
    arena->next = base;
    arena->dynamic = base;
}

/* Retain allocations up to this point across a free. */
void _alalcSetDynamic(MpegArena *arena)
{
    arena->dynamic = arena->next;
}

/* Rewind the dynamic part of the arena. */
void _alalcFree(MpegArena *arena)
{
    arena->next = arena->dynamic;
}

/* Allocate at the next multiple of alignment, checking against the limit. */
void *_alalcAlloc(MpegSys *sys, MpegArena *arena, u_int size, u_int alignment)
{
    u_char *p = (u_char *)((((u_int)arena->next + alignment - 1) / alignment) * alignment);
    if (p + size <= arena->base + arena->size) {
        arena->next = p + size;
        return p;
    }
    _Error(sys, "work area size is too small");
    return 0;
}

/* Return unused bytes. */
u_int _alalcRest(MpegArena *arena)
{
    return arena->base + arena->size - arena->next;
}

/* Read picture headers until output is ready, the sequence ends or decoding stops. */
static int _getpic(sceMpeg *mp)
{
    MpegSys *sys = mp->sys;
    int result = 0, type = I_PICTURE;
    sys->end = 0;
    if ((u_int)sys->image & (CACHE_LINE_SIZE - 1)) {
        _Error1(sys, "image buffer needs to be aligned to 64byte boundary(0x%08x)", (u_int)sys->image);
        return -1;
    }
    if (sys->abort) {
        scePrintf("Need to re-setup libipu since sceMpegGetPicture was aborted\n");
        return -1;
    }
    sys->outputReady = 0;
    for (;;) {
        if (result != -1) {
            do {
                type = _nextHeader(sys);
                if (type < 0)
                    return -1;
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
        if (sys->abort) {
            scePrintf("sceMpegGetPicture is aborted\n");
            return -1;
        }
        if (sys->outputReady || sys->end)
            break;
    }
    return 1;
}

/* Decode a selected frame or advance the reference buffers past a skipped one. */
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
    if (sys->abort)
        return 0;
    _outputFrame(sys, sys->frameCount, sys->pending);
    if (sys->pictureStructure != FRAME && !skipped)
        sys->secondField = !sys->secondField;
    mp->frameCount = sys->frameCount - sys->frameBase;
    if (!sys->secondField) {
        sys->frameCount++;
        sys->pending++;
    }
    return result;
}

/* Select paired-field or full-frame decoding. */
static int _decodeOrSkip(sceMpeg *mp, int count, int limit)
{
    MpegSys *sys = mp->sys;
    if (sys->pictureStructure != FRAME)
        return _decodeOrSkipField(mp, count, limit);
    return _decodeOrSkipFrame(mp, count, limit);
}

/* Process a field pair, leaving a mismatched second header for the caller. */
static int _decodeOrSkipField(sceMpeg *mp, int count, int limit)
{
    MpegSys *sys = mp->sys;
    int decode = 0, result, second, updated;
    sys->secondField = 0;
    if (limit == DECODE_ALL || count < limit)
        decode = 1;
    if (!sys->started) {
        mp->frameCount = 0;
        sys->started = 1;
    }
    if (_updateRefImage(sys, 0) && decode)
        _decPicture(sys);
    if (sys->abort)
        return 0;
    sys->secondField = 1;
    if (!_nextHeader(sys)) {
        _sceMpegFlush(mp);
        sys->end = 1;
        return 0;
    }
    second = sys->firstField == TOP_FIELD ? BOTTOM_FIELD : TOP_FIELD;
    if (sys->pictureStructure != second)
        return -1;
    updated = 0;
    if (_updateRefImage(sys, 1))
        updated = 1;
    result = updated && decode && _decPicture(sys);
    if (sys->abort)
        return 0;
    _outputFrame(sys, sys->frameCount, sys->pending);
    sys->secondField = 0;
    mp->frameCount = sys->frameCount - sys->frameBase;
    sys->frameCount++;
    sys->pending++;
    if (!decode)
        _dispatchMpegCbNodata(mp);
    return result;
}

/* Output the final buffered frame if decoding has started. */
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
