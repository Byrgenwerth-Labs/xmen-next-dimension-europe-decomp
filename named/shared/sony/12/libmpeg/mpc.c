/* MPEG motion compensation, slice decoding and picture output. */
#include "libmpeg.h"

static void _updateTempTackData(MpegSys *sys, int temporal);
static void dmaRefImage(MpegSys *sys);
static void receiveDataFromIPU(void *dst, int size);

/* Command classes that invalidate the bit cache, and display durations in fields. */
int _isDirty[10] = { 1, 1, 0, 0, 0, 1, 1, 1, 1, 1 };
u_int _showCount[16] = { 2, 0, 2, 0, 2, 3, 2, 3, 0, 0, 0, 0, 2, 4, 0, 6 };

static RefFunc _rix[8] = {
    _rix_000, _rix_001, _rix_010, _rix_011,
    _rix_100, _rix_101, _rix_110, _rix_111
};
static RefFunc _ri0[8] = {
    _ri0_000, _ri0_001, _ri0_010, _ri0_011,
    _ri0_100, _ri0_101, _ri0_110, _ri0_111
};

/* Sets up motion compensation DMA and macroblock destination state for the current work slot. */
static int _motionComp0(MpegSys *sys, int address, int increment, int mbType,
                        int motionType, Predictors pmv,
                        FieldSelect motionVertFieldSel, int *dmvector)
{
    int x = address % sys->widthMB;
    int y = address / sys->widthMB;
    int px = x << 4;
    int py = y << 4;
    int intra = mbType & MB_INTRA;

    if (intra) {
        while (DMA_ACTIVE(eeRead32(&D9_CHCR))) {
        }
        MB(sys).predict = 0;
    } else {
        if (motionType < MOTION_FIELD || motionType > MOTION_DMV) {
            _Error1(sys, "Invalid modion type -- ignored(%d)", motionType);
            sys->isError = 1;
            return 0;
        }
        _getAllRefs(sys, px, py, mbType, motionType, pmv, motionVertFieldSel, dmvector);
        while (DMA_ACTIVE(eeRead32(&D9_CHCR))) {
        }
        dmaRefImage(sys);
        MB(sys).predict = 1;
    }

    if (increment == 1 && (mbType & MB_PATTERN)) {
        MB(sys).pattern = 1;
    } else {
        MB(sys).pattern = 0;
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

/* Select the reference fields for forward, backward and dual-prime prediction. */
void _getAllRefs(MpegSys *dec, int x, int y, int type, int motion,
                 Predictors pmv, FieldSelect select, int *dmv)
{
    int blend = 0;
    /* Frame prediction uses alternate scanlines for each field.
     * For field pictures select the reference pair instead. */
    int field = 1;
    int derived[2][2];
    RefImage *fields[2][2];
    int parity;
    MB(dec).count = 0;
    if ((type & MB_FORWARD) || dec->pictureCodingType == P_PICTURE) {
        if (dec->pictureStructure == FRAME_PICTURE) {
            if (motion == MOTION_FRAME || !(type & MB_FORWARD)) {
                _getRef0(dec, dec->refs[0].forw, 0, 0, 0, MB_HEIGHT, x, y,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motion == MOTION_FIELD) {
                _getRef0(dec, dec->refs[0].forw, select[0][0], 0, 0, FIELD_ROWS, x, y,
                         pmv[0][0][0], pmv[0][0][1] >> 1, field, 0);
                _getRef0(dec, dec->refs[0].forw, select[1][0], 1, 0, FIELD_ROWS, x, y,
                         pmv[1][0][0], pmv[1][0][1] >> 1, field, 0);
            } else if (motion == MOTION_DMV) {
                _dualPrimeVector(dec, derived, dmv, pmv[0][0][0], pmv[0][0][1] >> 1);
                _getRef0(dec, dec->refs[0].forw, 0, 0, 0, FIELD_ROWS, x, y,
                         pmv[0][0][0], pmv[0][0][1] >> 1, field, 0);
                _getRef0(dec, dec->refs[0].forw, 1, 0, 0, FIELD_ROWS, x, y,
                         derived[0][0], derived[0][1], field, 1);
                _getRef0(dec, dec->refs[0].forw, 1, 1, 0, FIELD_ROWS, x, y,
                         pmv[0][0][0], pmv[0][0][1] >> 1, field, 0);
                _getRef0(dec, dec->refs[0].forw, 0, 1, 0, FIELD_ROWS, x, y,
                         derived[1][0], derived[1][1], field, 1);
            } else {
                _Error1(dec, "(a) invalid motion_type(%d)-0", motion);
            }
        } else {
            parity = dec->pictureStructure == BOTTOM_FIELD;
            fields[0][0] = dec->refs[1].forw;
            fields[0][1] = dec->refs[2].forw;
            fields[1][0] = dec->refs[1].back;
            fields[1][1] = dec->refs[2].back;
            if (dec->pictureCodingType == P_PICTURE && dec->secondField &&
                parity != select[0][0]) {
                field = 1;
            } else {
                field = 0;
            }
            if (motion == MOTION_FIELD || !(type & MB_FORWARD)) {
                _getRef0(dec, fields[field][select[0][0]], 0, 0, 0, MB_HEIGHT, x, y,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motion == MOTION_16X8) {
                _getRef0(dec, fields[field][select[0][0]], 0, 0, 0, FIELD_ROWS, x, y,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
                field = dec->pictureCodingType == P_PICTURE && dec->secondField &&
                        parity != select[1][0];
                _getRef0(dec, fields[field][select[1][0]], 0, 0, FIELD_ROWS, FIELD_ROWS, x, y,
                         pmv[1][0][0], pmv[1][0][1], 0, 0);
            } else if (motion == MOTION_DMV) {
                if (dec->secondField) field = 1;
                else field = 0;
                _dualPrimeVector(dec, derived, dmv, pmv[0][0][0], pmv[0][0][1]);
                _getRef0(dec, fields[0][parity], 0, 0, 0, MB_HEIGHT, x, y,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
                _getRef0(dec, fields[field][!parity], 0, 0, 0, MB_HEIGHT, x, y,
                         derived[0][0], derived[0][1], 0, 1);
            } else {
                _Error1(dec, "(b) invalid motion_type(%d)-1", motion);
            }
        }
        blend = 1;
    }
    if (type & MB_BACKWARD) {
        if (dec->pictureStructure == FRAME_PICTURE) {
            field = 1;
            if (motion == MOTION_FRAME) {
                _getRef0(dec, dec->refs[0].back, 0, 0, 0, MB_HEIGHT, x, y,
                         pmv[0][1][0], pmv[0][1][1], 0, blend);
            } else {
                _getRef0(dec, dec->refs[0].back, select[0][1], 0, 0, FIELD_ROWS, x, y,
                         pmv[0][1][0], pmv[0][1][1] >> 1, field, blend);
                _getRef0(dec, dec->refs[0].back, select[1][1], 1, 0, FIELD_ROWS, x, y,
                         pmv[1][1][0], pmv[1][1][1] >> 1, field, blend);
            }
        } else if (motion == MOTION_FIELD) {
            _getRef0(dec, select[0][1] ? dec->refs[2].back : dec->refs[1].back,
                     0, 0, 0, MB_HEIGHT, x, y,
                     pmv[0][1][0], pmv[0][1][1], 0, blend);
        } else if (motion == MOTION_16X8) {
            _getRef0(dec, select[0][1] ? dec->refs[2].back : dec->refs[1].back,
                     0, 0, 0, FIELD_ROWS, x, y,
                     pmv[0][1][0], pmv[0][1][1], 0, blend);
            _getRef0(dec, select[1][1] ? dec->refs[2].back : dec->refs[1].back,
                     0, 0, FIELD_ROWS, FIELD_ROWS, x, y,
                     pmv[1][1][0], pmv[1][1][1], 0, blend);
        } else {
            _Error1(dec, "(c) invalid motion_type(%d)-2", motion);
        }
    }
}

/* Split a prediction between adjacent tiles. A vertical half-pel
 * filter also needs the next row. The helper name is ours. */
static __inline__ void splitRows(RefArgs *window, int row, int height,
                                 int size, int field, int halfY)
{
    if (halfY) {
        if (row + (height << field) >= size) {
            window->cu = (size >> field) - (row >> field) - 1;
            window->cd = height - window->cu;
        } else {
            window->cu = height;
            window->cd = 0;
        }
    } else if (row + (height << field) > size) {
        window->cu = (size >> field) - (row >> field);
        window->cd = height - window->cu;
    } else {
        window->cu = height;
        window->cd = 0;
    }
}

/* Locate adjacent tiles, select filters and prepare the luma/chroma windows. */
void _getRef0(MpegSys *dec, RefImage *ref, int sourceField, int destField,
              int offset, int height, int x, int y, int dx, int dy, int field, int blend)
{
    sceIpuRAW16 *predict = dec->scratch;
    int index = MB(dec).count;
    RefArgs *luma = &MB(dec).y[index];
    RefArgs *chroma = &MB(dec).uv[index];
    int halfX, halfY;
    int px = (dx >> 1) + x;
    int py, column, row, tile;
    int cColumn, cRow, filter, tileDelta;
    sceIpuRAW8 *base;

    if (field) {
        py = (dy >> 1) * 2 + y + (offset + sourceField);
    } else {
        py = (dy >> 1) + y + (offset + sourceField);
    }
    column = px >> 4;
    row = py >> 4;
    tile = column * ref->heightMB + row;
    py -= row * MB_HEIGHT;
    luma->fx_int = px - column * MB_WIDTH;
    luma->c = predict->y + (destField + offset) * MB_WIDTH;
    halfX = dx & 1;
    halfY = dy & 1;
    splitRows(luma, py, height, MB_HEIGHT, field, halfY);
    base = (sceIpuRAW8 *)MB(dec).scratch + index * 4;
    luma->left = base->y + py * MB_WIDTH;
    luma->sadd = MB_WIDTH << field;
    luma->right = base[2].y + py * MB_WIDTH;
    filter = (blend << 2) | (halfX << 1) | halfY;

    /* Chroma has half the resolution. Round the motion toward zero. */
    dx /= 2;
    dy /= 2;
    height >>= 1;
    offset >>= 1;
    px = (dx >> 1) + (x >> 1);
    if (field) {
        py = (dy >> 1) * 2 + (y >> 1) + (offset + sourceField);
    } else {
        py = (dy >> 1) + (y >> 1) + (offset + sourceField);
    }
    cColumn = px >> 3;
    cRow = py >> 3;
    py -= cRow * C_WIDTH;
    chroma->fx_int = px - cColumn * C_WIDTH;
    chroma->c = predict->cb + (destField + offset) * C_WIDTH;
    halfX = dx & 1;
    halfY = dy & 1;
    splitRows(chroma, py, height, C_WIDTH, field, halfY);
    chroma->sadd = C_WIDTH << field;
    tileDelta = (cColumn - column) * 2 + (cRow - row);
    MB(dec).luma[index] = _rix[filter];
    base += tileDelta;
    chroma->left = base->cb + py * C_WIDTH;
    chroma->right = base[2].cb + py * C_WIDTH;
    MB(dec).chroma[index] = _ri0[(blend << 2) | (halfX << 1) | halfY];
    MB(dec).left[index] = ref->data + tile;
    MB(dec).right[index] = ref->data + (tile + ref->heightMB);
    ++MB(dec).count;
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
    while (eeRead32(&D3_QWC) && !(IPU_CTRL & IPU_ECD)) {
        if (D4_QWC == 0 && !(D4_CHCR & DMA_START)) {
            cbNodata.type = sceMpegCbNodata;
            _dispatchMpegCallback(sys->owner, &cbNodata);
        }
    }

    bp = IPU_BP;
    top = eeRead64(&IPU_TOP);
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
        eeWrite32(&D3_CHCR, 0);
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
            if (sys->mpeg2 && next == 15) {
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
    while (DMA_ACTIVE(eeRead32(&D9_CHCR))) {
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
    sys->resetDC = 1;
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
    sys->resetDC = 1;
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
        if (sys->mpeg2) {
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
        if (sys->mpeg2) {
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
                        (sys->resetDC << 26) | (*dct << 25) |
                        (sys->quantScale << 16));
    } else {
        MB(sys).skip = 1;
    }
    sys->resetDC = 0;
    if (sys->isError) {
        return 0;
    }
    if (!(*type & MB_INTRA)) {
        sys->resetDC = 1;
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

    while ((eeRead32(&IPU_CTRL) & (IPU_BUSY | IPU_ECD)) == IPU_BUSY) {
        if (count++ > MPEG_TIMEOUT) {
            _dispatchMpegCbNodata(sys->owner);
            count = 0;
        }
    }
}

/* Write the command and mark the cached lookahead according to its opcode. */
static __inline__ void issueCommand(MpegSys *sys, u_int cmd)
{
    IPU_CMD = cmd;
    sys->isTop32dirty = _isDirty[cmd >> IPU_CMD_ID];
}

/* Issues an FDEC command to advance by bits and refreshes the 32-bit lookahead cache. */
static __inline__ void fetchBits(MpegSys *sys, u_int bits)
{
    u_int cmd = IPU_FDEC | bits;

    issueCommand(sys, cmd);
    sys->top32 = (u_int)_waitIpuIdle64(sys);
    sys->top32len = 32;
}

/* Writes an IPU command word and updates the lookahead dirty flag from the command table. */
void _sendIpuCommand(MpegSys *sys, u_int cmd)
{
    issueCommand(sys, cmd);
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

    while ((val = eeRead64(&IPU_CMD64)) < 0 && !(IPU_CTRL & IPU_ECD)) {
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
    u_int cmd;
    long result;
    long top;
    u_int bp;
    int count = 0;

    waitCommand(sys);
    cmd = IPU_VDEC | (table << 26);
    issueCommand(sys, cmd);
    while ((result = eeRead64(&IPU_CMD64)) < 0) {
        if (count++ > MPEG_TIMEOUT) {
            _dispatchMpegCbNodata(sys->owner);
            count = 0;
        }
    }
    bp = IPU_BP;
    top = eeRead64(&IPU_TOP);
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
        issueCommand(sys, IPU_FDEC);
        sys->top32 = (u_int)_waitIpuIdle64(sys);
    }
    value = sys->top32 >> (32 - bits);
    sys->top32len = 32;
    cmd = IPU_FDEC | bits;
    issueCommand(sys, cmd);
    sys->top32 = (u_int)_waitIpuIdle64(sys);
    return value;
}

/* Byte-aligns the IPU bitstream and advances until the next 24-bit MPEG start code prefix. */
void _nextStartCode(MpegSys *sys)
{
    int skip;

    _waitIpuIdle(sys);
    skip = (-(IPU_BP & 7)) & 7;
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
    int temporal = _nextBit(sys, TEMPORAL_BITS);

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

/* Read frame/field flags and update the IPU quantizer and scan controls. */
void _pictureCodingExtension(MpegSys *dec)
{
    u_int value;

    dec->fCode[0][0] = _nextBit(dec, 4);
    dec->fCode[0][1] = _nextBit(dec, 4);
    dec->fCode[1][0] = _nextBit(dec, 4);
    dec->fCode[1][1] = _nextBit(dec, 4);
    value = _nextBit(dec, 2);
    IPU_CTRL = (IPU_CTRL & ~(3 << IPU_IDP)) | (value << IPU_IDP);
    dec->pictureStructure = _nextBit(dec, 2);
    if (!dec->firstField) dec->firstField = dec->pictureStructure;
    dec->topFieldFirst = _nextBit(dec, 1);
    dec->framePredFrameDct = _nextBit(dec, 1);
    dec->concealmentMotionVectors = _nextBit(dec, 1);
    value = _nextBit(dec, 1);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_QST)) | (value << IPU_QST);
    value = _nextBit(dec, 1);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_IVF)) | (value << IPU_IVF);
    value = _nextBit(dec, 1);
    IPU_CTRL = (IPU_CTRL & ~(1 << IPU_AS)) | (value << IPU_AS);
    dec->repeatFirstField = _nextBit(dec, 1);
    _nextBit(dec, 1); /* chroma_420_type */
    dec->progressiveFrame = _nextBit(dec, 1);
    if (_nextBit(dec, 1)) {
        /* composite display parameters */
        _nextBit(dec, 1);
        _nextBit(dec, 3);
        _nextBit(dec, 1);
        _nextBit(dec, 7);
        _nextBit(dec, 8);
    }
}

/* Track temporal references. The original resets both locals on entry and
 * still compares with the updated reference before adding the wrap period. */
static void _updateTempTackData(MpegSys *sys, int temporal)
{
    int lastReference = 0;
    int wrap = 0;

    if (sys->pictureCodingType != B_PICTURE && temporal != lastReference) {
        if (temporal < lastReference && !sys->newGop) {
            wrap = 1;
        }
        sys->newGop = 0;
        lastReference = temporal;
    }
    sys->temporalIndex = sys->temporalBase + temporal;
    if (wrap && temporal <= lastReference) {
        sys->temporalIndex += 1 << TEMPORAL_BITS;
    }
    sys->maxTemporalIndex = (sys->temporalIndex > sys->maxTemporalIndex)
        ? sys->temporalIndex : sys->maxTemporalIndex;
}

/* Parses an MPEG group-of-pictures header, resetting temporal tracking and GOP flags. */
void _groupOfPicturesHeader(MpegSys *sys)
{
    sys->broken = 0;
    sys->temporalBase = sys->maxTemporalIndex + 1;
    sys->newGop = 1;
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
void _cpr8(MpegSys *sys, RefImage *image)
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
            eeWrite32(&D9_CHCR, DMA_START | DMA_TO_DEVICE);
            EIntr();
            while (eeRead32(&D9_CHCR) & DMA_START) {
            }
            DIntr();
            D8_SADR = 0;
            D8_MADR = dstCol;
            D8_QWC = qwc;
            eeWrite32(&D8_CHCR, DMA_START);
            EIntr();
            while (eeRead32(&D8_CHCR) & DMA_START) {
            }
            while (eeRead32(&D8_QWC)) {
            }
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
    if (sys->interpolatePts && image->pts < 0 && sys->previousPts >= 0) {
        int fields = sys->displayFields;
        int carry = (fields & 1) * (sys->framePeriod & 1) * (sys->halfTicks & 1);
        int delta = (sys->framePeriod * fields) >> 1;

        *pts = sys->previousPts + (delta + carry);
        if ((fields & 1) * (sys->framePeriod & 1)) {
            sys->halfTicks++;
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
    *flags = ((u_long)image->progressiveSeq << FLAG_PROGRESSIVE_SEQ)
           | ((u_long)image->progressiveFrame << FLAG_PROGRESSIVE_FRAME)
           | ((u_long)image->topFirst << FLAG_TOP_FIRST)
           | ((u_long)image->repeat << FLAG_REPEAT)
           | ((u_long)image->structure << FLAG_STRUCTURE) | image->type;
}

/* Populates frame output metadata and converts or copies a frame reference image to the output buffer. */
void _dispRefImage(MpegSys *sys, RefImage *image, int frame)
{
    u_int displayMode;

    _getPtsDtsFlags(sys, image, &sys->owner->pts, &sys->owner->dts, &sys->owner->flags);
    sys->previousPts = sys->owner->pts;
    displayMode = sys->owner->flags >> FLAG_REPEAT;
    sys->displayFields = _showCount[displayMode & DISPLAY_MASK];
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
    sys->previousPts = sys->owner->pts;
    sys->displayFields = 1;
    _getPtsDtsFlags(sys, second, &sys->owner->pts2nd, &sys->owner->dts2nd, &sys->owner->flags2nd);
    sys->previousPts = sys->owner->pts2nd;
    sys->displayFields = 1;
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

/* Fetch reference pairs into scratchpad. The original uses assembly sync before D9. */
static void dmaRefImage(MpegSys *sys)
{
    static DmaTag _sprtagdata[32] DMA_ALIGN;
    DmaTag *tag = (DmaTag *)UNCACHED(PHYS(_sprtagdata));
    int count = MB(sys).count;
    int i;

    for (i = 0; i < count; i++) {
        int id = i == count - 1 ? DMA_REFE : DMA_REF;

        tag[0].lo = DMA_TAG(PHYS(MB(sys).left[i]), DMA_REF, 2 * MB_QWC);
        tag[1].lo = DMA_TAG(PHYS(MB(sys).right[i]), id, 2 * MB_QWC);
        tag += 2;
    }
    DIntr();
    SYNC();
    D9_SADR = (u_int)MB(sys).scratch;
    D9_TADR = (u_int)_sprtagdata;
    D9_QWC = 0;
    eeWrite32(&D9_CHCR, DMA_START | DMA_CHAIN | DMA_TO_DEVICE);
    EIntr();
}

/* Starts a DMAC channel-3 transfer from the IPU into scratchpad RAM. */
static void receiveDataFromIPU(void *dst, int size)
{
    DIntr();
    D3_MADR = PHYS(dst) | DMA_SPR;
    D3_QWC = size >> 4;
    eeWrite32(&D3_CHCR, DMA_START);
    EIntr();
}
