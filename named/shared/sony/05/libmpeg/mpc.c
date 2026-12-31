#include "mpeg.h"
#include "dma.h"

#define TEMPORAL_PERIOD 1024
#define DISPLAY_MASK 15

u_int _showCount[16] = {2, 0, 2, 0, 2, 3, 2, 3, 0, 0, 0, 0, 2, 4, 0, 6};

/* Discard extra information bytes up to the terminating zero bit. */
void _extrainfo(MpegSys *sys)
{
    while (_nextBit(sys, 1))
        _flushBuf(sys, 8);
}

/* Track the greatest temporal index across groups. The reference used for
   rollover starts at zero on each call in this build (role is a guess). */
static void _updateTempTackData(MpegSys *sys, int temporal)
{
    int prev = 0;
    int wrap = 0;

    if (sys->pictureType != B_TYPE && temporal != prev) {
        if (temporal < prev)
            wrap = !sys->newGop;
        sys->newGop = 0;
        prev = temporal;
    }
    sys->temporalIndex = sys->temporalBase + temporal;
    /* The decoder compares against the updated reference at 0x21b3d0. */
    if (wrap && temporal <= prev)
        sys->temporalIndex += TEMPORAL_PERIOD;
    sys->maxTemporalIndex = (sys->temporalIndex > sys->maxTemporalIndex)
        ? sys->temporalIndex : sys->maxTemporalIndex;
}

/* Skip the GOP time code and record its two reference flags. */
void _groupOfPicturesHeader(MpegSys *sys)
{
    sys->forceBrokenLink = 0;
    sys->temporalBase = sys->maxTemporalIndex + 1;
    sys->newGop = 1;
    _nextBit(sys, 1);  /* drop frame */
    _nextBit(sys, 5);  /* hours */
    _nextBit(sys, 6);  /* minutes */
    _nextBit(sys, 1);  /* marker */
    _nextBit(sys, 6);  /* seconds */
    _nextBit(sys, 6);  /* pictures */
    sys->closedGop = _nextBit(sys, 1);
    sys->brokenLink = _nextBit(sys, 1);
    _extensionAndUserData(sys);
}

/* Send updated quantizer matrices to the IPU and flag unsupported chroma tables. */
void _quantMatrixExtension(MpegSys *sys)
{
    sys->loadIntra = _nextBit(sys, 1);
    if (sys->loadIntra)
        LOAD_QM(sys, SETIQ_INTRA)
    sys->loadNonIntra = _nextBit(sys, 1);
    if (sys->loadNonIntra)
        LOAD_QM(sys, SETIQ_NON_INTRA)
    if (_nextBit(sys, 1))
        _Error(sys, "load_chroma_intra_quantizer_matrix == 1");
    if (_nextBit(sys, 1))
        _Error(sys, "load_chroma_non_intra_quantizer_matrix == 1");
}

/* Read the display center offsets for each presentation of this picture. */
void _pictureDisplayExtension(MpegSys *sys)
{
    int count, i;
    if (sys->progressiveSequence) {
        if (sys->repeatFirstField)
            count = sys->topFieldFirst ? 3 : 2;
        else
            count = 1;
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

/* Consume the copyright extension, including the three marker bits. */
void _copyrightExtension(MpegSys *sys)
{
    _nextBit(sys, 1);   /* copyright flag */
    _nextBit(sys, 8);   /* identifier */
    _nextBit(sys, 1);   /* original or copy */
    _nextBit(sys, 7);   /* reserved */
    _nextBit(sys, 1);
    _nextBit(sys, 20);
    _nextBit(sys, 1);
    _nextBit(sys, 22);
    _nextBit(sys, 1);
    _nextBit(sys, 22);
}

/* Select the current frame or field and mark it valid after successful decoding. */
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
        image = sys->frame.current;
        break;
    case TOP_FIELD:
        image = sys->top.current;
        break;
    case BOTTOM_FIELD:
        image = sys->bottom.current;
        break;
    default:
        image = sys->frame.current;
        _Error(sys, "unknown picture sutructure");
        break;
    }
    result = _pictureData0(sys);
    if (result)
        image->valid = 1;
    return result;
}

/* Display B pictures immediately and other pictures from the previous reference. */
void _outputFrame(MpegSys *sys, int frame, int output)
{
    if (output) {
        if (sys->pictureStructure == FRAME_PICTURE) {
            _dispRefImage(sys, sys->pictureType == B_TYPE ?
                          sys->frame.aux : sys->frame.forward, frame - 1);
        } else {
            RefImage *top, *bottom;
            if (sys->pictureType == B_TYPE) {
                top = sys->top.aux;
                bottom = sys->bottom.aux;
            } else {
                top = sys->top.forward;
                bottom = sys->bottom.forward;
            }
            _dispRefImageField(sys, top, bottom, frame - 1);
        }
    }
    if (sys->ptmState == PTM_PENDING)
        sys->ptmState = PTM_READY;
}

/* Rotate the reference buffers, check prediction dependencies and save
   display metadata on the image about to be decoded. */
int _updateRefImage(MpegSys *sys, int secondField)
{
    RefImage *image = 0;
    int canDecode = 0;
    int needed = sys->pictureStructure == FRAME_PICTURE ? 2 : 4;

    if (sys->pictureType == B_TYPE) {
        sys->frame.current = sys->frame.aux;
        sys->top.current = sys->top.aux;
        sys->bottom.current = sys->bottom.aux;
        if (sys->pictureCounts[I_TYPE - 1] + sys->pictureCounts[P_TYPE - 1] >= needed) {
            sys->forceBrokenLink = 0;
            sys->brokenLink = 0;
            sys->closedGop = 0;
        }
        if ((sys->forceBrokenLink || sys->brokenLink) && !sys->closedGop) {
            sys->frame.forward->valid = 0;
            sys->top.forward->valid = 0;
            sys->bottom.forward->valid = 0;
        }
        sys->forceBrokenLink = 0;
        sys->brokenLink = 0;
        if (sys->pictureStructure == FRAME_PICTURE) {
            if ((sys->frame.forward->valid == 1 || sys->closedGop) &&
                sys->frame.backward->valid == 1)
                canDecode = 1;
        } else if (((sys->top.forward->valid == 1 && sys->bottom.forward->valid == 1)
                    || sys->closedGop) && sys->top.backward->valid == 1 &&
                   sys->bottom.backward->valid == 1) {
            canDecode = 1;
        }
    } else {
        if (!secondField) {
            RefImage *swap = sys->frame.forward;
            sys->frame.forward = sys->frame.backward;
            sys->frame.backward = swap;
            swap = sys->top.forward;
            sys->top.forward = sys->top.backward;
            sys->top.backward = swap;
            swap = sys->bottom.forward;
            sys->bottom.forward = sys->bottom.backward;
            sys->bottom.backward = swap;
        }
        sys->frame.current = sys->frame.backward;
        sys->top.current = sys->top.backward;
        sys->bottom.current = sys->bottom.backward;
        if (sys->pictureStructure == FRAME_PICTURE) {
            if (sys->pictureType != P_TYPE || sys->frame.forward->valid == 1)
                canDecode = 1;
        } else {
            RefImage *other = sys->pictureStructure == TOP_FIELD ?
                              sys->bottom.current : sys->top.current;
            if (sys->pictureType != P_TYPE || (secondField && other->valid == 1) ||
                (sys->top.forward->valid == 1 && sys->bottom.forward->valid == 1))
                canDecode = 1;
        }
    }

    switch (sys->pictureStructure) {
    case FRAME_PICTURE:
        image = sys->frame.current;
        break;
    case TOP_FIELD:
        image = sys->top.current;
        break;
    case BOTTOM_FIELD:
        image = sys->bottom.current;
        break;
    }
    image->valid = 0;
    image->pts = sys->pts;
    image->dts = sys->dts;
    image->pictureType = sys->pictureType;
    image->pictureStructure = sys->pictureStructure;
    image->progressiveSequence = sys->progressiveSequence;
    image->progressiveFrame = sys->progressiveFrame;
    image->topFieldFirst = sys->topFieldFirst;
    image->repeatFirstField = sys->repeatFirstField;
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

/* Validate a rectangular output area or a capacity expressed in macroblocks. */
static int _isOutSizeOK(MpegSys *sys, RefImage *image)
{
    char message[ERROR_LENGTH];
    int ok;
    if (sys->outHeight)
        ok = sys->outWidth >= image->width && sys->outHeight >= image->height;
    else
        ok = sys->outBlocks >= image->mbWidth * image->mbHeight;
    if (!ok) {
        sprintf(message, "Too small buffer size for %dx%d picture\n", image->width, image->height);
        _Error(sys, message);
    }
    return ok;
}

/* Copy columns through scratchpad. Use assembly to poll EE DMA registers
   between transfers and before reusing the scratchpad. */
void _cpr8(MpegSys *sys, RefImage *image)
{
    u_int source = PHYSICAL(image->data);
    int bytes, qwc, stride, passes, field, col;
    u_int base = PHYSICAL(sys->output);

    if (sys->pictureStructure == FRAME_PICTURE || !sys->outHeight) {
        bytes = image->mbHeight * MB_BYTES;
        qwc = bytes >> 4;
        stride = sys->outHeight ? (sys->outHeight >> 4) * MB_BYTES : bytes;
        passes = 1;
    } else {
        bytes = (image->mbHeight >> 1) * MB_BYTES;
        qwc = bytes >> 4;
        stride = (sys->outHeight >> 4) * (MB_BYTES / 2);
        passes = 2;
    }
    for (field = 0; field < passes; field++) {
        u_int dest = base;
        for (col = 0; col < image->mbWidth; col++) {
            int intr = DIntr();
            START_SPR(D9, source, qwc, DMA_START | DMA_FROM_MEM);
            if (intr)
                EIntr();
            while (readEEReg(&D9_CHCR) & DMA_START)
                ;

            intr = DIntr();
            START_SPR(D8, dest, qwc, DMA_START);
            if (intr)
                EIntr();
            while (readEEReg(&D8_CHCR) & DMA_START)
                ;
            while (readEEReg(&D8_QWC))
                ;
            dest += stride;
            source += bytes;
        }
        base += sys->outBlocks * (MB_BYTES / 2);
    }
}

/* Remember the first frame delivered and signal that output is available. */
static void _markOutput(MpegSys *sys)
{
    if (sys->outputState != OUTPUT_DONE) {
        sys->outputState = OUTPUT_DONE;
        sys->outputFrame = sys->frameNumber;
    }
    sys->hasOutput = 1;
}

/* Interpolate missing PTS values in half-frame units, alternating the
   rounding of odd products. A pending presentation time takes precedence. */
static void _getPtsDtsFlags(MpegSys *sys, RefImage *image, long *pts, long *dts,
                            u_long *flags)
{
    if (sys->useDefaultGap && image->pts < 0 && sys->lastPts >= 0) {
        int last = sys->lastPts;
        int count = sys->showCount;
        int rounding = sys->rounding;
        int odd = count & 1;
        int roundUp = rounding & 1;
        long gap = sys->ptsGap;
        int extra = (odd & roundUp) & (gap & 1L);
        int delta = (gap * count) >> 1;
        *pts = last + (delta + extra);
        if (odd & sys->ptsGap)
            sys->rounding = rounding + 1;
    } else {
        *pts = image->pts;
    }
    if (sys->ptmState == PTM_READY && sys->ptm >= 0) {
        *pts = sys->ptm;
        sys->ptmState = 0;
        sys->ptm = -1;
    }
    *dts = image->dts;
    *flags = ((u_long)image->progressiveSequence << FLAG_PROGRESSIVE_SEQ) |
             ((u_long)image->progressiveFrame << FLAG_PROGRESSIVE) |
             ((u_long)image->topFieldFirst << FLAG_TOP_FIRST) |
             ((u_long)image->repeatFirstField << FLAG_REPEAT) |
             ((u_long)image->pictureStructure << FLAG_STRUCTURE) |
             image->pictureType;
}

/* Publish frame timing and display geometry, then output a valid frame. */
void _dispRefImage(MpegSys *sys, RefImage *image, int frame)
{
    u_int displayMode;
    _getPtsDtsFlags(sys, image, &sys->mp->pts, &sys->mp->dts, &sys->mp->flags);
    sys->lastPts = sys->mp->pts;
    displayMode = sys->mp->flags >> FLAG_REPEAT;
    sys->showCount = _showCount[displayMode & DISPLAY_MASK];
    sys->displayWidth = image->displayWidth;
    sys->displayHeight = image->displayHeight;
    sys->centerX[0] = image->centerX[0];
    sys->centerX[1] = image->centerX[1];
    sys->centerX[2] = image->centerX[2];
    sys->centerY[0] = image->centerY[0];
    sys->centerY[1] = image->centerY[1];
    sys->centerY[2] = image->centerY[2];
    if (_isOutSizeOK(sys, image) && image->valid == 1) {
        if (sys->convertColor)
            _csc_storeRefImage(sys, image);
        else
            _cpr8(sys, image);
        _markOutput(sys);
    }
}

/* Record timestamps in display order and output two adjacent fields as one frame. */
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
    _getPtsDtsFlags(sys, first, &sys->mp->pts, &sys->mp->dts, &sys->mp->flags);
    sys->lastPts = sys->mp->pts;
    sys->showCount = 1;
    _getPtsDtsFlags(sys, second, &sys->mp->pts2nd, &sys->mp->dts2nd, &sys->mp->flags2nd);
    sys->lastPts = sys->mp->pts2nd;
    sys->showCount = 1;
    sys->mp->flags |= topFirst;
    sys->mp->flags2nd |= topFirst;
    sys->displayWidth = first->displayWidth;
    sys->displayHeight = first->displayHeight;
    sys->centerX[0] = first->centerX[0];
    sys->centerX[1] = second->centerX[1];
    sys->centerY[0] = first->centerY[0];
    sys->centerY[1] = second->centerY[1];

    if (_isOutSizeOK(sys, top) && top->valid == 1 && bottom->valid == 1) {
        top->mbHeight <<= 1;
        if (sys->convertColor)
            _csc_storeRefImage(sys, top);
        else
            _cpr8(sys, top);
        top->mbHeight >>= 1;
        _markOutput(sys);
    }
}

/* End paired REF tags with REFE. Use EE assembly for the store barrier
   and the scratchpad channel registers. */
static void dmaRefImage(MpegSys *sys)
{
    static MpegDmaTag _sprtagdata[32] __attribute__((aligned(DMA_ALIGNMENT)));
    MpegDmaTag *tag = UNCACHED(_sprtagdata);
    int index = sys->dmaIndex;
    int count = sys->dma[index].count;
    int i, intr;

    for (i = 0; i < count; i++) {
        u_char *forward = sys->dma[index].forward[i];
        u_char *backward = sys->dma[index].backward[i];
        int last = i == count - 1 ? TAG_REFE : TAG_REF;
        tag[0].tag = ((u_long)PHYSICAL(forward) << 32) | (TAG_REF << 28) |
                      (2 * MB_BYTES / QWORD_BYTES);
        tag[1].tag = ((u_long)PHYSICAL(backward) << 32) | ((u_long)last << 28) |
                      (2 * MB_BYTES / QWORD_BYTES);
        tag += 2;
    }
    intr = DIntr();
    __asm__("sync.l" ::: "memory");
    WRITE_DMA(D9_SADR, (u_int)sys->dma[sys->dmaIndex].scratch);
    WRITE_DMA(D9_TADR, (u_int)_sprtagdata);
    WRITE_DMA(D9_QWC, 0);
    WRITE_DMA(D9_CHCR, DMA_START | DMA_CHAIN | DMA_FROM_MEM);
    if (intr)
        EIntr();
}
