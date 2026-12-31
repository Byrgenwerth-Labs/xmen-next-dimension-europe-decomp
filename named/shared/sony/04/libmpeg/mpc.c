/* mpc.c. MPEG motion compensation, slice decoding and IPU bitstream.
 * This part of the object ends at _pictureCodingExtension. */
#include "ipu_wait.h"

static RefFilter _rix[8] = {
    _rix_000, _rix_001, _rix_010, _rix_011,
    _rix_100, _rix_101, _rix_110, _rix_111
};
static RefFilter _ri0[8] = {
    _ri0_000, _ri0_001, _ri0_010, _ri0_011,
    _ri0_100, _ri0_101, _ri0_110, _ri0_111
};

/* Queue the reference DMA and record the output tile for this macroblock. */
static int _motionComp0(MpegDecoder *dec, int address, int increment, int type,
                 int motion, MotionVectors pmv, FieldSelect select, int *dmv)
{
    int x = address % dec->mbWidth;
    int y = address / dec->mbWidth;
    int px = x << 4, py = y << 4;
    int intra = type & MB_INTRA;
    if (intra) {
        while ((TO_SPR_CHCR >> 8) & 1) {
        }
        dec->block[dec->current].predict = 0;
    } else {
        if (motion < MC_FIELD || motion > MC_DMV) {
            _Error1(dec, "Invalid modion type -- ignored(%d)", motion);
            dec->error = 1;
            return 0;
        }
        _getAllRefs(dec, px, py, type, motion, pmv, select, dmv);
        while ((TO_SPR_CHCR >> 8) & 1) {
        }
        dmaRefImage(dec);
        dec->block[dec->current].predict = 1;
    }
    if (increment == 1 && (type & MB_PATTERN)) {
        dec->block[dec->current].pattern = 1;
    } else {
        dec->block[dec->current].pattern = 0;
    }
    dec->block[dec->current].intra = intra;
    if (dec->pictureStructure == FRAME_PICTURE) {
        RefFrame *frame = dec->frame[2];
        dec->block[dec->current].output = frame->pixels + (x * frame->mbHeight + y) * MB_SIZE;
    } else {
        RefFrame *frame = dec->pictureStructure == BOTTOM_FIELD ? dec->bottom[2] : dec->top[2];
        dec->block[dec->current].output = frame->pixels + (x * frame->mbHeight + y) * MB_SIZE;
    }
    return 1;
}

/* Select the reference fields for forward, backward and dual-prime prediction. */
void _getAllRefs(MpegDecoder *dec, int x, int y, int type, int motion,
                 MotionVectors pmv, FieldSelect select, int *dmv)
{
    int blend = 0;
    /* Frame prediction uses alternate scanlines for each field.
     * For field pictures select the reference pair instead. */
    int field = 1;
    int derived[2][2];
    RefFrame *fields[2][2];
    int parity;
    dec->block[dec->current].count = 0;
    if ((type & MB_FORWARD) || dec->pictureType == P_TYPE) {
        if (dec->pictureStructure == FRAME_PICTURE) {
            if (motion == MC_FRAME || !(type & MB_FORWARD)) {
                _getRef0(dec, dec->frame[0], 0, 0, 0, MB_HEIGHT, x, y,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motion == MC_FIELD) {
                _getRef0(dec, dec->frame[0], select[0][0], 0, 0, FIELD_ROWS, x, y,
                         pmv[0][0][0], pmv[0][0][1] >> 1, field, 0);
                _getRef0(dec, dec->frame[0], select[1][0], 1, 0, FIELD_ROWS, x, y,
                         pmv[1][0][0], pmv[1][0][1] >> 1, field, 0);
            } else if (motion == MC_DMV) {
                _dualPrimeVector(dec, derived, dmv, pmv[0][0][0], pmv[0][0][1] >> 1);
                _getRef0(dec, dec->frame[0], 0, 0, 0, FIELD_ROWS, x, y,
                         pmv[0][0][0], pmv[0][0][1] >> 1, field, 0);
                _getRef0(dec, dec->frame[0], 1, 0, 0, FIELD_ROWS, x, y,
                         derived[0][0], derived[0][1], field, 1);
                _getRef0(dec, dec->frame[0], 1, 1, 0, FIELD_ROWS, x, y,
                         pmv[0][0][0], pmv[0][0][1] >> 1, field, 0);
                _getRef0(dec, dec->frame[0], 0, 1, 0, FIELD_ROWS, x, y,
                         derived[1][0], derived[1][1], field, 1);
            } else {
                _Error1(dec, "(a) invalid motion_type(%d)-0", motion);
            }
        } else {
            parity = dec->pictureStructure == BOTTOM_FIELD;
            fields[0][0] = dec->top[0];
            fields[0][1] = dec->bottom[0];
            fields[1][0] = dec->top[1];
            fields[1][1] = dec->bottom[1];
            if (dec->pictureType == P_TYPE && dec->secondField &&
                parity != select[0][0]) {
                field = 1;
            } else {
                field = 0;
            }
            if (motion == MC_FIELD || !(type & MB_FORWARD)) {
                _getRef0(dec, fields[field][select[0][0]], 0, 0, 0, MB_HEIGHT, x, y,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motion == MC_16X8) {
                _getRef0(dec, fields[field][select[0][0]], 0, 0, 0, FIELD_ROWS, x, y,
                         pmv[0][0][0], pmv[0][0][1], 0, 0);
                field = dec->pictureType == P_TYPE && dec->secondField &&
                        parity != select[1][0];
                _getRef0(dec, fields[field][select[1][0]], 0, 0, FIELD_ROWS, FIELD_ROWS, x, y,
                         pmv[1][0][0], pmv[1][0][1], 0, 0);
            } else if (motion == MC_DMV) {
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
            if (motion == MC_FRAME) {
                _getRef0(dec, dec->frame[1], 0, 0, 0, MB_HEIGHT, x, y,
                         pmv[0][1][0], pmv[0][1][1], 0, blend);
            } else {
                _getRef0(dec, dec->frame[1], select[0][1], 0, 0, FIELD_ROWS, x, y,
                         pmv[0][1][0], pmv[0][1][1] >> 1, field, blend);
                _getRef0(dec, dec->frame[1], select[1][1], 1, 0, FIELD_ROWS, x, y,
                         pmv[1][1][0], pmv[1][1][1] >> 1, field, blend);
            }
        } else if (motion == MC_FIELD) {
            _getRef0(dec, select[0][1] ? dec->bottom[1] : dec->top[1],
                     0, 0, 0, MB_HEIGHT, x, y,
                     pmv[0][1][0], pmv[0][1][1], 0, blend);
        } else if (motion == MC_16X8) {
            _getRef0(dec, select[0][1] ? dec->bottom[1] : dec->top[1],
                     0, 0, 0, FIELD_ROWS, x, y,
                     pmv[0][1][0], pmv[0][1][1], 0, blend);
            _getRef0(dec, select[1][1] ? dec->bottom[1] : dec->top[1],
                     0, 0, FIELD_ROWS, FIELD_ROWS, x, y,
                     pmv[1][1][0], pmv[1][1][1], 0, blend);
        } else {
            _Error1(dec, "(c) invalid motion_type(%d)-2", motion);
        }
    }
}

/* Locate adjacent tiles, select filters and prepare the luma/chroma windows. */
void _getRef0(MpegDecoder *dec, RefFrame *ref, int sourceField, int destField,
              int offset, int height, int x, int y, int dx, int dy, int field, int blend)
{
    short *predict = dec->prediction;
    int index = dec->block[dec->current].count;
    RefRegion *luma = &dec->block[dec->current].y[index];
    RefRegion *chroma = &dec->block[dec->current].c[index];
    int halfX, halfY;
    int px = (dx >> 1) + x;
    int py, column, row, tile;
    int cColumn, cRow, filter, tileDelta;
    u_char *base;

    if (field)
        py = (dy >> 1) * 2 + offset + (y + sourceField);
    else
        py = (dy >> 1) + offset + (y + sourceField);
    column = px >> 4;
    row = py >> 4;
    tile = column * ref->mbHeight + row;
    py -= row * MB_HEIGHT;
    halfX = dx & 1;
    halfY = dy & 1;
    luma->x = px - column * MB_WIDTH;
    luma->prediction = predict + (destField + offset) * MB_WIDTH;
    /* The vertical half-pel filter needs an extra row from below. */
    if (halfY) {
        if (py + (height << field) >= MB_HEIGHT) {
            luma->rows = (MB_HEIGHT >> field) - (py >> field) - 1;
            luma->moreRows = height - luma->rows;
        } else {
            luma->rows = height;
            luma->moreRows = 0;
        }
    } else if (py + (height << field) > MB_HEIGHT) {
        luma->rows = (MB_HEIGHT >> field) - (py >> field);
        luma->moreRows = height - luma->rows;
    } else {
        luma->rows = height;
        luma->moreRows = 0;
    }
    base = dec->block[dec->current].tiles + index * (4 * MB_SIZE);
    luma->stride = MB_WIDTH << field;
    luma->left = base + py * MB_WIDTH;
    luma->right = base + 2 * MB_SIZE + py * MB_WIDTH;
    filter = (blend << 2) | (halfX << 1) | halfY;

    /* Chroma has half the resolution. Round the motion toward zero. */
    dx /= 2;
    dy /= 2;
    height >>= 1;
    offset >>= 1;
    px = (dx >> 1) + (x >> 1);
    if (field)
        py = (dy >> 1) * 2 + offset + ((y >> 1) + sourceField);
    else
        py = (dy >> 1) + offset + ((y >> 1) + sourceField);
    cColumn = px >> 3;
    cRow = py >> 3;
    py -= cRow * C_WIDTH;
    halfX = dx & 1;
    halfY = dy & 1;
    chroma->x = px - cColumn * C_WIDTH;
    chroma->prediction = predict + Y_SIZE + (destField + offset) * C_WIDTH;
    if (halfY) {
        if (py + (height << field) >= C_WIDTH) {
            chroma->rows = (C_WIDTH >> field) - (py >> field) - 1;
            chroma->moreRows = height - chroma->rows;
        } else {
            chroma->rows = height;
            chroma->moreRows = 0;
        }
    } else if (py + (height << field) > C_WIDTH) {
        chroma->rows = (C_WIDTH >> field) - (py >> field);
        chroma->moreRows = height - chroma->rows;
    } else {
        chroma->rows = height;
        chroma->moreRows = 0;
    }
    chroma->stride = C_WIDTH << field;
    tileDelta = (cColumn - column) * 2 + (cRow - row);
    dec->block[dec->current].luma[index] = _rix[filter];
    base += tileDelta * MB_SIZE;
    chroma->left = base + Y_SIZE + py * C_WIDTH;
    chroma->right = base + 2 * MB_SIZE + Y_SIZE + py * C_WIDTH;
    dec->block[dec->current].chroma[index] = _ri0[(blend << 2) | (halfX << 1) | halfY];
    dec->block[dec->current].left[index] = ref->pixels + tile * MB_SIZE;
    dec->block[dec->current].right[index] = ref->pixels + (tile + ref->mbHeight) * MB_SIZE;
    ++dec->block[dec->current].count;
}

/* Apply all reference filters, then pack the reconstructed macroblock. */
static void _doMC(MpegDecoder *dec, int slot)
{
    int i;
    if (dec->block[slot].predict) {
        for (i = 0; i < dec->block[slot].count; ++i) {
            dec->block[slot].luma[i](&dec->block[slot].y[i]);
            dec->block[slot].chroma[i](&dec->block[slot].c[i]);
        }
    }
    if (dec->block[slot].intra && dec->block[slot].skip) {
        _Error(dec, "intra && skip MB");
    }
    if (dec->block[slot].intra) {
        _copyRefImage(dec->block[slot].output, dec->block[slot].residual);
    } else if (dec->block[slot].skip) {
        _copyRefImage(dec->block[slot].output, dec->prediction);
    } else {
        _copyAddRefImage(dec->block[slot].output, dec->prediction, dec->block[slot].residual);
    }
}

/* Hand-scheduled R5900 multimedia assembly.
 * $4 points at the motion descriptor. $5/$6 walk adjacent source blocks,
 * $7 counts rows and $14 walks the expanded halfword prediction.
 * MTSAB selects the byte offset for QFSRV. PEXTLB/UB zero-extend pixels.
 * The suffix bits select averaging with the destination, half X, half Y.
 * For chroma the outer loop processes Cb and Cr, eight samples per row.
 * The row loops can continue in the next macroblock below the first one.
 */
__asm__(
    ".text\n"
    ".set noreorder\n"
    ".set nomacro\n"
    /* RefRegion offsets from the mpc.c absolute symbols. */
    ".equ o_c, 0\n"
    ".equ o_fx_int, 4\n"
    ".equ o_cu, 8\n"
    ".equ o_cd, 12\n"
    ".equ o_sadd, 16\n"
    ".equ o_left, 20\n"
    ".equ o_right, 24\n"
);

/* EE MMI assembly. Store integer luma prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _rix_000\n"
    ".ent _rix_000\n"
    "_rix_000:\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $7, o_cu($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $12, o_sadd($4)\n"
    "    sll     $11, $12, 1\n"
    "    addiu   $15, $0, -1\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    ".L_rix_000_row:\n"
    "    lq      $8, 0($5)\n"
    "    addi    $7, $7, -1\n"
    "    lq      $9, 0($6)\n"
    "    addu    $5, $5, $12\n"
    "    qfsrv   $10, $9, $8\n"
    "    pextlb  $8, $0, $10\n"
    "    pextub  $9, $0, $10\n"
    "    sq      $8, 0($14)\n"
    "    addu    $6, $6, $12\n"
    "    sq      $9, 16($14)\n"
    "    bgtz    $7, .L_rix_000_row\n"
    "    addu    $14, $14, $11\n"
    "    addiu   $5, $5, 0x80\n"
    "    addiu   $6, $6, 0x80\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $15, $7\n"
    "    bnez    $10, .L_rix_000_row\n"
    "    daddu   $15, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _rix_000\n"
);

/* EE MMI assembly. Store integer chroma prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _ri0_000\n"
    ".ent _ri0_000\n"
    "_ri0_000:\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $12, o_sadd($4)\n"
    "    sll     $11, $12, 1\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    addiu   $24, $0, -1\n"
    ".L_ri0_000_plane:\n"
    "    lw      $7, o_cu($4)\n"
    "    addiu   $15, $0, -1\n"
    ".L_ri0_000_row:\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    qfsrv   $9, $8, $8\n"
    "    pextlb  $8, $0, $9\n"
    "    sq      $8, 0($14)\n"
    "    addi    $7, $7, -1\n"
    "    addu    $5, $5, $12\n"
    "    addu    $14, $14, $11\n"
    "    bgtz    $7, .L_ri0_000_row\n"
    "    addu    $6, $6, $12\n"
    "    addiu   $5, $5, 0x140\n"
    "    addiu   $6, $6, 0x140\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $15, $7\n"
    "    bnez    $10, .L_ri0_000_row\n"
    "    daddu   $15, $0, $0\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    addiu   $5, $5, 0x40\n"
    "    addiu   $6, $6, 0x40\n"
    "    addiu   $14, $14, 0x80\n"
    "    bnez    $24, .L_ri0_000_plane\n"
    "    daddu   $24, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _ri0_000\n"
);

/* EE MMI assembly. Store vertical half-pel luma prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _rix_001\n"
    ".ent _rix_001\n"
    "_rix_001:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $7, o_cu($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $24, o_sadd($4)\n"
    "    lq      $8, 0($5)\n"
    "    sll     $12, $24, 1\n"
    "    lq      $9, 0($6)\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $10, $9, $8\n"
    "    pextlb  $8, $0, $10\n"
    "    addiu   $11, $0, -1\n"
    "    beqz    $7, .L_rix_001_next\n"
    "    pextub  $9, $0, $10\n"
    ".L_rix_001_row:\n"
    "    addu    $5, $5, $24\n"
    "    addu    $6, $6, $24\n"
    "    lq      $10, 0($5)\n"
    "    lq      $15, 0($6)\n"
    "    qfsrv   $2, $15, $10\n"
    "    pextlb  $10, $0, $2\n"
    "    addi    $7, $7, -1\n"
    "    pextub  $15, $0, $2\n"
    "    paddh   $2, $8, $10\n"
    "    paddh   $3, $9, $15\n"
    "    por     $8, $10, $0\n"
    "    por     $9, $15, $0\n"
    "    paddh   $2, $2, $25\n"
    "    paddh   $3, $3, $25\n"
    "    psrlh   $2, $2, 1\n"
    "    psrlh   $3, $3, 1\n"
    "    sq      $2, 0($14)\n"
    "    sq      $3, 16($14)\n"
    "    bgtz    $7, .L_rix_001_row\n"
    "    addu    $14, $14, $12\n"
    ".L_rix_001_next:\n"
    "    addiu   $5, $5, 0x80\n"
    "    addiu   $6, $6, 0x80\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $11, $7\n"
    "    bnez    $10, .L_rix_001_row\n"
    "    daddu   $11, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _rix_001\n"
);

/* EE MMI assembly. Store vertical half-pel chroma prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _ri0_001\n"
    ".ent _ri0_001\n"
    "_ri0_001:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $12, o_sadd($4)\n"
    "    addiu   $11, $0, 1\n"
    "    sll     $24, $12, 1\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    ".L_ri0_001_plane:\n"
    "    lw      $7, o_cu($4)\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    qfsrv   $8, $8, $8\n"
    "    ori     $11, $11, 0x8000\n"
    "    beqz    $7, .L_ri0_001_next\n"
    "    pextlb  $15, $0, $8\n"
    ".L_ri0_001_row:\n"
    "    addu    $5, $5, $12\n"
    "    addu    $6, $6, $12\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $10, $0, $8\n"
    "    addi    $7, $7, -1\n"
    "    paddh   $9, $10, $15\n"
    "    por     $15, $10, $0\n"
    "    paddh   $10, $9, $25\n"
    "    psrlh   $10, $10, 1\n"
    "    sq      $10, 0($14)\n"
    "    bgtz    $7, .L_ri0_001_row\n"
    "    addu    $14, $14, $24\n"
    ".L_ri0_001_next:\n"
    "    psrah   $10, $11, 15   # test the second-block flag\n"
    "    addiu   $5, $5, 0x140\n"
    "    lw      $7, o_cd($4)\n"
    "    addiu   $6, $6, 0x140\n"
    "    and     $10, $10, $7\n"
    "    bnez    $10, .L_ri0_001_row\n"
    "    andi    $11, $11, 0x7fff\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    addiu   $5, $5, 0x40\n"
    "    addiu   $6, $6, 0x40\n"
    "    addiu   $14, $14, 0x80\n"
    "    andi    $10, $11, 1\n"
    "    bnez    $10, .L_ri0_001_plane\n"
    "    andi    $11, $11, 0xfffe\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _ri0_001\n"
);

/* EE MMI assembly. Store horizontal half-pel luma prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _rix_010\n"
    ".ent _rix_010\n"
    "_rix_010:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $7, o_cu($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    addiu   $24, $0, 1\n"
    "    lw      $9, o_sadd($4)\n"
    "    sll     $8, $9, 1\n"
    "    addiu   $11, $0, -1\n"
    ".L_rix_010_row:\n"
    "    lq      $10, 0($5)\n"
    "    lq      $15, 0($6)\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $2, $15, $10\n"
    "    qfsrv   $3, $10, $15\n"
    "    pextlb  $10, $0, $2\n"
    "    addi    $7, $7, -1\n"
    "    pextub  $15, $0, $2\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $3, $3, $2\n"
    "    pextlb  $2, $0, $3\n"
    "    pextub  $3, $0, $3\n"
    "    paddh   $10, $10, $2\n"
    "    paddh   $15, $15, $3\n"
    "    paddh   $2, $10, $25\n"
    "    paddh   $3, $15, $25\n"
    "    psrlh   $2, $2, 1\n"
    "    psrlh   $3, $3, 1\n"
    "    sq      $2, 0($14)\n"
    "    sq      $3, 16($14)\n"
    "    addu    $5, $5, $9\n"
    "    addu    $6, $6, $9\n"
    "    bgtz    $7, .L_rix_010_row\n"
    "    addu    $14, $14, $8\n"
    "    addiu   $5, $5, 0x80\n"
    "    addiu   $6, $6, 0x80\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $12, $11, $7\n"
    "    bnez    $12, .L_rix_010_row\n"
    "    daddu   $11, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _rix_010\n"
);

/* EE MMI assembly. Store horizontal half-pel chroma prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _ri0_010\n"
    ".ent _ri0_010\n"
    "_ri0_010:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    addiu   $24, $0, 1\n"
    "    addiu   $12, $0, -1\n"
    "    lw      $3, o_sadd($4)\n"
    "    sll     $2, $3, 1\n"
    ".L_ri0_010_plane:\n"
    "    lw      $7, o_cu($4)\n"
    "    addiu   $11, $0, -1\n"
    ".L_ri0_010_row:\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $9, $0, $8\n"
    "    addi    $7, $7, -1\n"
    "    addu    $5, $5, $3\n"
    "    addu    $6, $6, $3\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $10, $0, $8\n"
    "    pextlb  $8, $0, $10\n"
    "    paddh   $10, $9, $8\n"
    "    paddh   $10, $10, $25\n"
    "    psrlh   $10, $10, 1\n"
    "    sq      $10, 0($14)\n"
    "    bgtz    $7, .L_ri0_010_row\n"
    "    addu    $14, $14, $2\n"
    "    addiu   $5, $5, 0x140\n"
    "    addiu   $6, $6, 0x140\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $11, $7\n"
    "    bnez    $10, .L_ri0_010_row\n"
    "    daddu   $11, $0, $0\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    addiu   $5, $5, 0x40\n"
    "    addiu   $6, $6, 0x40\n"
    "    addiu   $14, $14, 0x80\n"
    "    bnez    $12, .L_ri0_010_plane\n"
    "    daddu   $12, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _ri0_010\n"
);

/* EE MMI assembly. Store bilinear half-pel luma prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _rix_011\n"
    ".ent _rix_011\n"
    "_rix_011:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    psllh   $25, $25, 1\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $7, o_cu($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $12, o_sadd($4)\n"
    "    addiu   $24, $0, 1\n"
    "    lq      $8, 0($5)\n"
    "    lq      $9, 0($6)\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $10, $9, $8\n"
    "    qfsrv   $15, $8, $9\n"
    "    pextlb  $8, $0, $10\n"
    "    pextub  $9, $0, $10\n"
    "    addiu   $11, $0, -1\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $15, $15, $10\n"
    "    pextlb  $10, $0, $15\n"
    "    pextub  $15, $0, $15\n"
    "    paddh   $8, $8, $10\n"
    "    beqz    $7, .L_rix_011_next\n"
    "    paddh   $9, $9, $15\n"
    ".L_rix_011_row:\n"
    "    addu    $5, $5, $12\n"
    "    addu    $6, $6, $12\n"
    "    lq      $10, 0($5)\n"
    "    lq      $15, 0($6)\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $2, $15, $10\n"
    "    qfsrv   $3, $10, $15\n"
    "    pextlb  $10, $0, $2\n"
    "    addi    $7, $7, -1\n"
    "    pextub  $15, $0, $2\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $3, $3, $2\n"
    "    pextlb  $2, $0, $3\n"
    "    pextub  $3, $0, $3\n"
    "    paddh   $10, $10, $2\n"
    "    paddh   $15, $15, $3\n"
    "    paddh   $2, $8, $10\n"
    "    paddh   $3, $9, $15\n"
    "    por     $8, $10, $0\n"
    "    por     $9, $15, $0\n"
    "    paddh   $2, $2, $25\n"
    "    paddh   $3, $3, $25\n"
    "    psrlh   $2, $2, 2\n"
    "    psrlh   $3, $3, 2\n"
    "    sq      $2, 0($14)\n"
    "    sll     $10, $12, 1\n"
    "    sq      $3, 16($14)\n"
    "    bgtz    $7, .L_rix_011_row\n"
    "    addu    $14, $14, $10\n"
    ".L_rix_011_next:\n"
    "    addiu   $5, $5, 0x80\n"
    "    addiu   $6, $6, 0x80\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $11, $7\n"
    "    bnez    $10, .L_rix_011_row\n"
    "    daddu   $11, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _rix_011\n"
);

/* EE MMI assembly. Store bilinear half-pel chroma prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _ri0_011\n"
    ".ent _ri0_011\n"
    "_ri0_011:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    psllh   $25, $25, 1\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $12, o_sadd($4)\n"
    "    addiu   $24, $0, 1\n"
    "    addiu   $11, $0, 1\n"
    ".L_ri0_011_plane:\n"
    "    lw      $7, o_cu($4)\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $9, $0, $8\n"
    "    addu    $5, $5, $12\n"
    "    ori     $11, $11, 0x8000\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $10, $0, $8\n"
    "    pextlb  $8, $0, $10\n"
    "    beqz    $7, .L_ri0_011_next\n"
    "    paddh   $15, $9, $8\n"
    ".L_ri0_011_row:\n"
    "    addu    $6, $6, $12\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $9, $0, $8\n"
    "    addi    $7, $7, -1\n"
    "    addu    $5, $5, $12\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $10, $0, $8\n"
    "    pextlb  $8, $0, $10\n"
    "    paddh   $10, $9, $8\n"
    "    paddh   $9, $10, $15\n"
    "    por     $15, $10, $0\n"
    "    paddh   $10, $9, $25\n"
    "    sll     $8, $12, 1\n"
    "    psrlh   $10, $10, 2\n"
    "    sq      $10, 0($14)\n"
    "    bgtz    $7, .L_ri0_011_row\n"
    "    addu    $14, $14, $8\n"
    ".L_ri0_011_next:\n"
    "    psrah   $10, $11, 15   # test the second-block flag\n"
    "    addiu   $5, $5, 0x140\n"
    "    lw      $7, o_cd($4)\n"
    "    addiu   $6, $6, 0x140\n"
    "    and     $10, $10, $7\n"
    "    bnez    $10, .L_ri0_011_row\n"
    "    andi    $11, $11, 0x7fff\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    addiu   $5, $5, 0x40\n"
    "    addiu   $6, $6, 0x40\n"
    "    addiu   $14, $14, 0x80\n"
    "    andi    $10, $11, 1\n"
    "    bnez    $10, .L_ri0_011_plane\n"
    "    andi    $11, $11, 0xfffe\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _ri0_011\n"
);

/* EE MMI assembly. Average integer luma prediction with the previous prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _rix_100\n"
    ".ent _rix_100\n"
    "_rix_100:\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $7, o_cu($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $9, o_sadd($4)\n"
    "    sll     $8, $9, 1\n"
    "    addiu   $11, $0, -1\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    ".L_rix_100_row:\n"
    "    lq      $10, 0($5)\n"
    "    lq      $15, 0($6)\n"
    "    qfsrv   $2, $15, $10\n"
    "    pextlb  $10, $0, $2\n"
    "    pextub  $15, $0, $2\n"
    "    lq      $2, 0($14)\n"
    "    lq      $3, 16($14)\n"
    "    paddh   $2, $2, $10\n"
    "    paddh   $3, $3, $15\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    paddh   $10, $2, $25\n"
    "    psrlh   $2, $10, 1\n"
    "    paddh   $10, $3, $25\n"
    "    psrlh   $3, $10, 1\n"
    "    sq      $2, 0($14)\n"
    "    sq      $3, 16($14)\n"
    "    addi    $7, $7, -1\n"
    "    addu    $5, $5, $9\n"
    "    addu    $14, $14, $8\n"
    "    bgtz    $7, .L_rix_100_row\n"
    "    addu    $6, $6, $9\n"
    "    addiu   $5, $5, 0x80\n"
    "    addiu   $6, $6, 0x80\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $12, $11, $7\n"
    "    bnez    $12, .L_rix_100_row\n"
    "    daddu   $11, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _rix_100\n"
);

/* EE MMI assembly. Average integer chroma prediction with the previous prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _ri0_100\n"
    ".ent _ri0_100\n"
    "_ri0_100:\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    addiu   $12, $0, -1\n"
    "    lw      $3, o_sadd($4)\n"
    "    sll     $2, $3, 1\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    ".L_ri0_100_plane:\n"
    "    lw      $7, o_cu($4)\n"
    "    addiu   $11, $0, -1\n"
    ".L_ri0_100_row:\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $9, $0, $8\n"
    "    addi    $7, $7, -1\n"
    "    addu    $5, $5, $3\n"
    "    addu    $6, $6, $3\n"
    "    lq      $8, 0($14)\n"
    "    paddh   $10, $9, $8\n"
    "    pcgth   $9, $10, $0   # round positive sums up\n"
    "    psrlh   $9, $9, 15\n"
    "    paddh   $10, $10, $9\n"
    "    psrlh   $10, $10, 1\n"
    "    sq      $10, 0($14)\n"
    "    bgtz    $7, .L_ri0_100_row\n"
    "    addu    $14, $14, $2\n"
    "    addiu   $5, $5, 0x140\n"
    "    addiu   $6, $6, 0x140\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $11, $7\n"
    "    bnez    $10, .L_ri0_100_row\n"
    "    daddu   $11, $0, $0\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    addiu   $5, $5, 0x40\n"
    "    addiu   $6, $6, 0x40\n"
    "    addiu   $14, $14, 0x80\n"
    "    bnez    $12, .L_ri0_100_plane\n"
    "    daddu   $12, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _ri0_100\n"
);

/* EE MMI assembly. Average vertical half-pel luma prediction with the previous prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _rix_101\n"
    ".ent _rix_101\n"
    "_rix_101:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $7, o_cu($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $12, o_sadd($4)\n"
    "    lq      $8, 0($5)\n"
    "    lq      $9, 0($6)\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $10, $9, $8\n"
    "    sll     $24, $12, 1\n"
    "    pextlb  $8, $0, $10\n"
    "    addiu   $11, $0, -1\n"
    "    beqz    $7, .L_rix_101_next\n"
    "    pextub  $9, $0, $10\n"
    ".L_rix_101_row:\n"
    "    addu    $5, $5, $12\n"
    "    addu    $6, $6, $12\n"
    "    lq      $10, 0($5)\n"
    "    lq      $15, 0($6)\n"
    "    qfsrv   $2, $15, $10\n"
    "    pextlb  $10, $0, $2\n"
    "    addi    $7, $7, -1\n"
    "    pextub  $15, $0, $2\n"
    "    paddh   $2, $8, $10\n"
    "    paddh   $3, $9, $15\n"
    "    por     $8, $10, $0\n"
    "    por     $9, $15, $0\n"
    "    paddh   $2, $2, $25\n"
    "    paddh   $3, $3, $25\n"
    "    psrlh   $2, $2, 1\n"
    "    psrlh   $3, $3, 1\n"
    "    lq      $10, 0($14)\n"
    "    lq      $15, 16($14)\n"
    "    paddh   $2, $2, $10\n"
    "    paddh   $3, $3, $15\n"
    "    paddh   $10, $2, $25\n"
    "    psrlh   $2, $10, 1\n"
    "    pcgth   $10, $3, $0   # round positive sums up\n"
    "    psrlh   $10, $10, 15\n"
    "    paddh   $10, $3, $10\n"
    "    psrlh   $3, $10, 1\n"
    "    sq      $2, 0($14)\n"
    "    sq      $3, 16($14)\n"
    "    bgtz    $7, .L_rix_101_row\n"
    "    addu    $14, $14, $24\n"
    ".L_rix_101_next:\n"
    "    addiu   $5, $5, 0x80\n"
    "    addiu   $6, $6, 0x80\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $11, $7\n"
    "    bnez    $10, .L_rix_101_row\n"
    "    daddu   $11, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _rix_101\n"
);

/* EE MMI assembly. Average vertical half-pel chroma prediction with the previous prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _ri0_101\n"
    ".ent _ri0_101\n"
    "_ri0_101:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $12, o_sadd($4)\n"
    "    addiu   $11, $0, 1\n"
    "    sll     $24, $12, 1\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    ".L_ri0_101_plane:\n"
    "    lw      $7, o_cu($4)\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    qfsrv   $8, $8, $8\n"
    "    ori     $11, $11, 0x8000\n"
    "    beqz    $7, .L_ri0_101_next\n"
    "    pextlb  $15, $0, $8\n"
    ".L_ri0_101_row:\n"
    "    addu    $5, $5, $12\n"
    "    addu    $6, $6, $12\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $10, $0, $8\n"
    "    addi    $7, $7, -1\n"
    "    paddh   $9, $10, $15\n"
    "    por     $15, $10, $0\n"
    "    paddh   $10, $9, $25\n"
    "    psrlh   $10, $10, 1\n"
    "    lq      $8, 0($14)\n"
    "    paddh   $10, $10, $8\n"
    "    pcgth   $9, $10, $0   # round positive sums up\n"
    "    psrlh   $9, $9, 15\n"
    "    paddh   $10, $10, $9\n"
    "    psrlh   $10, $10, 1\n"
    "    sq      $10, 0($14)\n"
    "    bgtz    $7, .L_ri0_101_row\n"
    "    addu    $14, $14, $24\n"
    ".L_ri0_101_next:\n"
    "    psrah   $10, $11, 15   # test the second-block flag\n"
    "    addiu   $5, $5, 0x140\n"
    "    lw      $7, o_cd($4)\n"
    "    addiu   $6, $6, 0x140\n"
    "    and     $10, $10, $7\n"
    "    bnez    $10, .L_ri0_101_row\n"
    "    andi    $11, $11, 0x7fff\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    addiu   $5, $5, 0x40\n"
    "    addiu   $6, $6, 0x40\n"
    "    addiu   $14, $14, 0x80\n"
    "    andi    $10, $11, 1\n"
    "    bnez    $10, .L_ri0_101_plane\n"
    "    andi    $11, $11, 0xfffe\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _ri0_101\n"
);

/* EE MMI assembly. Average horizontal half-pel luma prediction with the previous prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _rix_110\n"
    ".ent _rix_110\n"
    "_rix_110:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $7, o_cu($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    addiu   $24, $0, 1\n"
    "    lw      $9, o_sadd($4)\n"
    "    sll     $8, $9, 1\n"
    "    addiu   $11, $0, -1\n"
    ".L_rix_110_row:\n"
    "    lq      $10, 0($5)\n"
    "    lq      $15, 0($6)\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $2, $15, $10\n"
    "    qfsrv   $3, $10, $15\n"
    "    pextlb  $10, $0, $2\n"
    "    addi    $7, $7, -1\n"
    "    pextub  $15, $0, $2\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $3, $3, $2\n"
    "    pextlb  $2, $0, $3\n"
    "    pextub  $3, $0, $3\n"
    "    paddh   $10, $10, $2\n"
    "    paddh   $15, $15, $3\n"
    "    paddh   $2, $10, $25\n"
    "    paddh   $3, $15, $25\n"
    "    psrlh   $2, $2, 1\n"
    "    psrlh   $3, $3, 1\n"
    "    lq      $10, 0($14)\n"
    "    lq      $15, 16($14)\n"
    "    paddh   $2, $2, $10\n"
    "    paddh   $3, $3, $15\n"
    "    paddh   $10, $2, $25\n"
    "    psrlh   $2, $10, 1\n"
    "    pcgth   $10, $3, $0   # round positive sums up\n"
    "    psrlh   $10, $10, 15\n"
    "    paddh   $10, $3, $10\n"
    "    psrlh   $3, $10, 1\n"
    "    sq      $2, 0($14)\n"
    "    sq      $3, 16($14)\n"
    "    addu    $5, $5, $9\n"
    "    addu    $6, $6, $9\n"
    "    bgtz    $7, .L_rix_110_row\n"
    "    addu    $14, $14, $8\n"
    "    addiu   $5, $5, 0x80\n"
    "    addiu   $6, $6, 0x80\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $12, $11, $7\n"
    "    bnez    $12, .L_rix_110_row\n"
    "    daddu   $11, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _rix_110\n"
);

/* EE MMI assembly. Average horizontal half-pel chroma prediction with the previous prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _ri0_110\n"
    ".ent _ri0_110\n"
    "_ri0_110:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    addiu   $24, $0, 1\n"
    "    addiu   $12, $0, -1\n"
    "    lw      $3, o_sadd($4)\n"
    "    sll     $2, $3, 1\n"
    ".L_ri0_110_plane:\n"
    "    lw      $7, o_cu($4)\n"
    "    addiu   $11, $0, -1\n"
    ".L_ri0_110_row:\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $9, $0, $8\n"
    "    addi    $7, $7, -1\n"
    "    addu    $5, $5, $3\n"
    "    addu    $6, $6, $3\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $10, $0, $8\n"
    "    pextlb  $8, $0, $10\n"
    "    paddh   $10, $9, $8\n"
    "    paddh   $10, $10, $25\n"
    "    psrlh   $10, $10, 1\n"
    "    lq      $8, 0($14)\n"
    "    paddh   $10, $10, $8\n"
    "    pcgth   $9, $10, $0   # round positive sums up\n"
    "    psrlh   $9, $9, 15\n"
    "    paddh   $10, $10, $9\n"
    "    psrlh   $10, $10, 1\n"
    "    sq      $10, 0($14)\n"
    "    bgtz    $7, .L_ri0_110_row\n"
    "    addu    $14, $14, $2\n"
    "    addiu   $5, $5, 0x140\n"
    "    addiu   $6, $6, 0x140\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $11, $7\n"
    "    bnez    $10, .L_ri0_110_row\n"
    "    daddu   $11, $0, $0\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    addiu   $5, $5, 0x40\n"
    "    addiu   $6, $6, 0x40\n"
    "    addiu   $14, $14, 0x80\n"
    "    bnez    $12, .L_ri0_110_plane\n"
    "    daddu   $12, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _ri0_110\n"
);

/* EE MMI assembly. Average bilinear half-pel luma prediction with the previous prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _rix_111\n"
    ".ent _rix_111\n"
    "_rix_111:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    psllh   $25, $25, 1\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $7, o_cu($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $24, o_sadd($4)\n"
    "    addiu   $12, $0, 1\n"
    "    lq      $8, 0($5)\n"
    "    lq      $9, 0($6)\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $10, $9, $8\n"
    "    qfsrv   $15, $8, $9\n"
    "    pextlb  $8, $0, $10\n"
    "    pextub  $9, $0, $10\n"
    "    addiu   $11, $0, -1\n"
    "    mtsab   $12, 0   # set byte alignment\n"
    "    qfsrv   $15, $15, $10\n"
    "    pextlb  $10, $0, $15\n"
    "    pextub  $15, $0, $15\n"
    "    paddh   $8, $8, $10\n"
    "    beqz    $7, .L_rix_111_next\n"
    "    paddh   $9, $9, $15\n"
    ".L_rix_111_row:\n"
    "    addu    $5, $5, $24\n"
    "    addu    $6, $6, $24\n"
    "    lq      $10, 0($5)\n"
    "    lq      $15, 0($6)\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $2, $15, $10\n"
    "    qfsrv   $3, $10, $15\n"
    "    pextlb  $10, $0, $2\n"
    "    addi    $7, $7, -1\n"
    "    pextub  $15, $0, $2\n"
    "    mtsab   $12, 0   # set byte alignment\n"
    "    qfsrv   $3, $3, $2\n"
    "    pextlb  $2, $0, $3\n"
    "    pextub  $3, $0, $3\n"
    "    paddh   $10, $10, $2\n"
    "    paddh   $15, $15, $3\n"
    "    paddh   $2, $8, $10\n"
    "    paddh   $3, $9, $15\n"
    "    por     $8, $10, $0\n"
    "    por     $9, $15, $0\n"
    "    paddh   $2, $2, $25\n"
    "    paddh   $3, $3, $25\n"
    "    psrlh   $2, $2, 2\n"
    "    psrlh   $3, $3, 2\n"
    "    lq      $10, 0($14)\n"
    "    lq      $15, 16($14)\n"
    "    paddh   $2, $2, $10\n"
    "    paddh   $3, $3, $15\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    paddh   $10, $2, $25\n"
    "    psrlh   $2, $10, 1\n"
    "    paddh   $10, $3, $25\n"
    "    psrlh   $3, $10, 1\n"
    "    sq      $2, 0($14)\n"
    "    sll     $10, $24, 1\n"
    "    sq      $3, 16($14)\n"
    "    bgtz    $7, .L_rix_111_row\n"
    "    addu    $14, $14, $10\n"
    ".L_rix_111_next:\n"
    "    addiu   $5, $5, 0x80\n"
    "    addiu   $6, $6, 0x80\n"
    "    lw      $7, o_cd($4)\n"
    "    and     $10, $11, $7\n"
    "    bnez    $10, .L_rix_111_row\n"
    "    daddu   $11, $0, $0\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _rix_111\n"
);

/* EE MMI assembly. Average bilinear half-pel chroma prediction with the previous prediction. */
__asm__(
    ".p2align 3\n"
    ".globl _ri0_111\n"
    ".ent _ri0_111\n"
    "_ri0_111:\n"
    "    pnor    $25, $0, $0   # make a vector of ones by shifting -1\n"
    "    psrlh   $25, $25, 15\n"
    "    psllh   $25, $25, 1\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    lw      $13, o_fx_int($4)\n"
    "    lw      $12, o_sadd($4)\n"
    "    addiu   $24, $0, 1\n"
    "    addiu   $11, $0, 1\n"
    ".L_ri0_111_plane:\n"
    "    lw      $7, o_cu($4)\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $9, $0, $8\n"
    "    addu    $5, $5, $12\n"
    "    ori     $11, $11, 0x8000\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $10, $0, $8\n"
    "    pextlb  $8, $0, $10\n"
    "    beqz    $7, .L_ri0_111_next\n"
    "    paddh   $15, $9, $8\n"
    ".L_ri0_111_row:\n"
    "    addu    $6, $6, $12\n"
    "    ld      $8, ($5)\n"
    "    ld      $9, ($6)\n"
    "    pcpyld  $8, $9, $8   # join the two chroma rows\n"
    "    mtsab   $13, 0   # set byte alignment\n"
    "    qfsrv   $8, $8, $8\n"
    "    pextlb  $9, $0, $8\n"
    "    addi    $7, $7, -1\n"
    "    addu    $5, $5, $12\n"
    "    mtsab   $24, 0   # set byte alignment\n"
    "    qfsrv   $10, $0, $8\n"
    "    pextlb  $8, $0, $10\n"
    "    paddh   $10, $9, $8\n"
    "    paddh   $9, $10, $15\n"
    "    por     $15, $10, $0\n"
    "    paddh   $10, $9, $25\n"
    "    psrlh   $10, $10, 2\n"
    "    lq      $8, 0($14)\n"
    "    paddh   $10, $10, $8\n"
    "    pcgth   $9, $10, $0   # round positive sums up\n"
    "    psrlh   $9, $9, 15\n"
    "    paddh   $10, $10, $9\n"
    "    sll     $8, $12, 1\n"
    "    psrlh   $10, $10, 1\n"
    "    sq      $10, 0($14)\n"
    "    bgtz    $7, .L_ri0_111_row\n"
    "    addu    $14, $14, $8\n"
    ".L_ri0_111_next:\n"
    "    psrah   $10, $11, 15   # test the second-block flag\n"
    "    addiu   $5, $5, 0x140\n"
    "    lw      $7, o_cd($4)\n"
    "    addiu   $6, $6, 0x140\n"
    "    and     $10, $10, $7\n"
    "    bnez    $10, .L_ri0_111_row\n"
    "    andi    $11, $11, 0x7fff\n"
    "    lw      $5, o_left($4)\n"
    "    lw      $6, o_right($4)\n"
    "    lw      $14, o_c($4)\n"
    "    addiu   $5, $5, 0x40\n"
    "    addiu   $6, $6, 0x40\n"
    "    addiu   $14, $14, 0x80\n"
    "    andi    $10, $11, 1\n"
    "    bnez    $10, .L_ri0_111_plane\n"
    "    andi    $11, $11, 0xfffe\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _ri0_111\n"
);

/* EE MMI assembly. Add prediction and residual, clamp to [0,255] and pack a 384-byte macroblock. */
__asm__(
    ".p2align 3\n"
    ".globl _copyAddRefImage\n"
    ".ent _copyAddRefImage\n"
    "_copyAddRefImage:\n"
    "    addiu   $12, $0, 0x18\n"
    "    lui     $10, %hi(_maxval)\n"
    "    addiu   $10, $10, %lo(_maxval)\n"
    "    lq      $11, 0($10)\n"
    ".L_copyAddRefImage_row:\n"
    "    lq      $8, 0($5)\n"
    "    addi    $12, $12, -1\n"
    "    lq      $13, 0($6)\n"
    "    addiu   $4, $4, 0x10\n"
    "    lq      $9, 16($5)\n"
    "    paddh   $8, $8, $13\n"
    "    lq      $2, 16($6)\n"
    "    pminh   $8, $8, $11\n"
    "    paddh   $9, $9, $2\n"
    "    pmaxh   $8, $8, $0\n"
    "    pminh   $9, $9, $11\n"
    "    addiu   $5, $5, 0x20\n"
    "    pmaxh   $9, $9, $0\n"
    "    addiu   $6, $6, 0x20\n"
    "    ppacb   $10, $9, $8   # pack 16 bytes\n"
    "    bnez    $12, .L_copyAddRefImage_row\n"
    "    sq      $10, -16($4)\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _copyAddRefImage\n"
);

/* EE MMI assembly. Clamp signed samples to [0,255] and pack a 384-byte macroblock. */
__asm__(
    ".p2align 3\n"
    ".globl _copyRefImage\n"
    ".ent _copyRefImage\n"
    "_copyRefImage:\n"
    "    addiu   $12, $0, 0x18\n"
    "    lui     $10, %hi(_maxval)\n"
    "    addiu   $10, $10, %lo(_maxval)\n"
    "    lq      $11, 0($10)\n"
    ".L_copyRefImage_row:\n"
    "    lq      $8, 0($5)\n"
    "    addi    $12, $12, -1\n"
    "    pminh   $8, $8, $11\n"
    "    lq      $9, 16($5)\n"
    "    pmaxh   $8, $8, $0\n"
    "    pminh   $9, $9, $11\n"
    "    addiu   $5, $5, 0x20\n"
    "    pmaxh   $9, $9, $0\n"
    "    addiu   $4, $4, 0x10\n"
    "    ppacb   $10, $9, $8   # pack 16 bytes\n"
    "    bnez    $12, .L_copyRefImage_row\n"
    "    sq      $10, -16($4)\n"
    /* The original keeps the quadword clamp table before the return. */
    "    .p2align 4\n"
    "_maxval:\n"
    "    .half 255,255,255,255,255,255,255,255\n"
    "    jr      $31\n"
    "    nop\n"
    ".end _copyRefImage\n"
);
__asm__(".set macro\n.set reorder\n");

/* Set the MPEG-1 compatibility bit without changing the other fields. */
void _ipuSetMPEG1(int enabled)
{
    IPU_CONFIG = (IPU_CONFIG & ~(1 << IPU_MPEG1)) | (enabled << IPU_MPEG1);
}

/* Wait for residual data, refresh lookahead and recover from a BDEC error. */
int _waitBdecOut(MpegDecoder *dec)
{
    int ok = 1;
    long top;
    u_int bp;
    sceMpegCbData input;
    _waitIpuIdle(dec);
    while (FROM_IPU_QWC && !(IPU_CTRL & IPU_ECD)) {
        if (!TO_IPU_QWC && !(TO_IPU_CHCR & DMA_START)) {
            input.type = sceMpegCbNodata;
            _dispatchMpegCallback(dec->mpeg, &input);
        }
        if (dec->stop) {
            stopIpu();
            return 0;
        }
    }
    bp = IPU_BP;
    top = IPU_TOP;
    dec->bits = top;
    if (top < 0) {
        u_int bit = bp & 31;
        dec->validBits = bit ? 32 - bit : 0;
    } else {
        dec->validBits = 32;
    }
    if (IPU_CTRL & IPU_ECD) {
        sceMpegCbData cb;
        int intr;
        _Error(dec, "Error code detected(BDEC)");
        cb.type = sceMpegCbStopDMA;
        _dispatchMpegCallback(dec->mpeg, &cb);
        IPU_CTRL = IPU_RESET;
        cb.type = sceMpegCbRestartDMA;
        _dispatchMpegCallback(dec->mpeg, &cb);
        intr = DIntr();
        D_ENABLEW = D_ENABLER | D_SUSPEND;
        FROM_IPU_CHCR = 0;
        D_ENABLEW = D_ENABLER & ~D_SUSPEND;
        if (intr) EIntr();
        FROM_IPU_QWC = 0;
        ok = 0;
    }
    return ok;
}

/* Read one signed dual-prime differential from the IPU. */
int _dmVector(MpegDecoder *dec)
{
    return _ipuVdec(dec, VDEC_DMV);
}

#define HALF(v) ((v) > 0 ? ((v) + 1) >> 1 : (v) >> 1)
#define THREE_HALVES(v) ((3 * (v) + ((v) > 0 ? 1 : 0)) >> 1)

/* Derive opposite-field vectors, correcting for the one-line field offset. */
void _dualPrimeVector(MpegDecoder *dec, int derived[2][2], int *dmv, int x, int y)
{
    if (dec->pictureStructure == FRAME_PICTURE) {
        if (dec->topFieldFirst) {
            derived[0][0] = HALF(x) + dmv[0];
            derived[0][1] = HALF(y) + dmv[1] - 1;
            derived[1][0] = THREE_HALVES(x) + dmv[0];
            derived[1][1] = THREE_HALVES(y) + dmv[1] + 1;
        } else {
            derived[0][0] = THREE_HALVES(x) + dmv[0];
            derived[0][1] = THREE_HALVES(y) + dmv[1] - 1;
            derived[1][0] = HALF(x) + dmv[0];
            derived[1][1] = HALF(y) + dmv[1] + 1;
        }
    } else {
        derived[0][0] = HALF(x) + dmv[0];
        derived[0][1] = HALF(y) + dmv[1];
        if (dec->pictureStructure == TOP_FIELD) {
            --derived[0][1];
        } else {
            ++derived[0][1];
        }
    }
}

/* Accumulate escape increments and discard stuffing before the final code. */
int _mbAddressIncrement(MpegDecoder *dec)
{
    int increment = 0, again;
    do {
        u_int code = _ipuVdec(dec, VDEC_MBAI);
        switch (code) {
        case MBA_ESCAPE:
            again = 1;
            increment += MBA_ESCAPE_STEP;
            break;
        case 0: {
            u_int next = _peepBit(dec, MBA_STUFFING_BITS);
            if (dec->mpeg2 && next == MBA_STUFFING_CODE) {
                _flushBuf(dec, MBA_STUFFING_BITS);
                again = 1;
                break;
            }
            _Error1(dec, "Invalid macroblock_address_increment code(0x%08x)", code);
            dec->error = 1;
            return 1;
        }
        case MBA_STUFFING:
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

static int _slice0(MpegDecoder *, int);
static int _skipMB0(MpegDecoder *, MotionVectors, int *, FieldSelect, int *);
static int _decMB0(MpegDecoder *, int *, int *, int *, MotionVectors, FieldSelect, int *);

/* Decode all slices in a frame or field, then finish the delayed block. */
int _pictureData0(MpegDecoder *dec)
{
    int result, total;
    dec->current = 0;
    dec->reserved82c = 0;
    total = dec->mbWidth * dec->mbHeight;
    if (dec->pictureStructure != FRAME_PICTURE) total >>= 1;
    do {
        result = _slice0(dec, total);
    } while (result == SLICE_ERROR || result == NEXT_SLICE);
    _waitIpuIdle(dec);
    if (!_waitBdecOut(dec)) {
        if (dec->stop) return MPEG_STOP;
        result = PICTURE_ERROR;
    }
    while ((TO_SPR_CHCR >> 8) & 1) {
    }
    if (result == PIC_DONE) {
        _doMC(dec, !dec->current);
    }
    if (result == SLICE_ERROR || result == PICTURE_ERROR) {
        _Error(dec, "= Skip to the next picture =");
    }
    return result == PIC_DONE;
}

/* Locate the first macroblock of the slice and clear its predictors. */
static int _sliceA0(MpegDecoder *dec, int total, int *address, int *increment, MotionVectors pmv)
{
    u_int code;
    int extension;
    dec->error = 0;
    _nextStartCode(dec);
    code = _peepBit(dec, 32);
    if (code < SLICE_FIRST || code > SLICE_LAST) {
        _Error1(dec, "slice_start_code(0x%08x) out of range", code);
        return PICTURE_ERROR;
    }
    _flushBuf(dec, 32);
    extension = _sliceB(dec);
    *increment = _mbAddressIncrement(dec);
    if (dec->error) {
        _Error(dec, "_sliceA0(): error happens");
        return SLICE_ERROR;
    }
    *address = (((extension << 7) + (code & 255) - 1) * dec->mbWidth) + *increment - 1;
    *increment = 1;
    dec->resetDC = 1;
    pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
    pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    return PIC_DONE;
}

/* Pipeline the reference fetch for this block with reconstruction of the last. */
static int _slice0(MpegDecoder *dec, int total)
{
    MotionVectors pmv;
    FieldSelect select;
    int dmv[2];
    int address = 0, increment = 0;
    int type, motion, dct;
    int result = _sliceA0(dec, total, &address, &increment, pmv);
    if (result) return result;
    dec->error = 0;
    for (;;) {
        if (address >= total) return PIC_DONE;
        dec->block[dec->current].skip = 0;
        if (!_waitBdecOut(dec)) {
            if (dec->stop) return MPEG_STOP;
            return PICTURE_ERROR;
        }
        if (increment == 0) {
            if (!_peepBit(dec, 23) || dec->error) {
                dec->error = 0;
                return NEXT_SLICE;
            }
            increment = _mbAddressIncrement(dec);
            if (dec->error) {
                dec->error = 0;
                return SLICE_ERROR;
            }
        }
        if (address >= total) {
            _Error(dec, "Too many macroblocks in picture");
            return PICTURE_ERROR;
        }
        if (increment == 1) {
            if (!_decMB0(dec, &type, &motion, &dct, pmv, select, dmv)) {
                dec->error = 0;
                return SLICE_ERROR;
            }
        } else if (!_skipMB0(dec, pmv, &motion, select, &type)) {
            dec->error = 0;
            return PICTURE_ERROR;
        }
        if (!_motionComp0(dec, address, increment, type, motion, pmv, select, dmv)) {
            dec->error = 0;
            return PICTURE_ERROR;
        }
        if (address) _doMC(dec, dec->current ^ 1);
        dec->current ^= 1;
        ++address;
        --increment;
    }
}

/* Apply the implicit prediction rules for a skipped macroblock. */
static int _skipMB0(MpegDecoder *dec, MotionVectors pmv, int *motion,
                    FieldSelect select, int *type)
{
    int ok = 1;
    dec->block[dec->current].skip = 1;
    dec->resetDC = 1;
    if (dec->pictureType == P_TYPE) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
    }
    if (dec->pictureStructure == FRAME_PICTURE) {
        *motion = MC_FRAME;
    } else {
        *motion = MC_FIELD;
        select[0][0] = select[0][1] = dec->pictureStructure == BOTTOM_FIELD;
    }
    if (dec->pictureType == I_TYPE) {
        _Error(dec, "skiped macroblock in I picure is not allowed");
        ok = 0;
    }
    *type &= ~MB_INTRA;
    return ok;
}

/* Parse macroblock modes and vectors and start the IPU block decoder. */
static int _decMB0(MpegDecoder *dec, int *type, int *motion, int *dct,
                   MotionVectors pmv, FieldSelect select, int *dmv)
{
    int count, format, dual, scale;
    IPU_CONFIG = (IPU_CONFIG & ~(7 << IPU_PCT)) | (dec->pictureType << IPU_PCT);
    *type = _ipuVdec(dec, VDEC_MBTYPE);
    if (!*type) {
        _Error(dec, "Invalid macroblock_type code: 0");
        dec->error = 1;
        return 0;
    }
    if (*type & (MB_FORWARD | MB_BACKWARD)) {
        if (dec->pictureStructure == FRAME_PICTURE && dec->framePredFrameDct) {
            *motion = MC_FRAME;
        } else {
            *motion = _nextBit(dec, 2);
        }
    } else if ((*type & MB_INTRA) && dec->concealment) {
        *motion = dec->pictureStructure == FRAME_PICTURE ? MC_FRAME : MC_FIELD;
    }
    if (dec->pictureStructure == FRAME_PICTURE) {
        count = *motion == MC_FIELD ? 2 : 1;
        format = *motion == MC_FRAME ? MV_FRAME : MV_FIELD;
    } else {
        count = *motion == MC_16X8 ? 2 : 1;
        format = MV_FIELD;
    }
    dual = *motion == MC_DMV;
    scale = format == MV_FIELD && dec->pictureStructure == FRAME_PICTURE;
    *dct = dec->pictureStructure == FRAME_PICTURE && !dec->framePredFrameDct &&
           (*type & (MB_INTRA | MB_PATTERN)) ? _nextBit(dec, 1) : 0;
    if (*type & MB_QUANT) dec->quantScale = _nextBit(dec, 5);

    if ((*type & MB_FORWARD) || ((*type & MB_INTRA) && dec->concealment)) {
        if (dec->mpeg2) {
            _motionVectors(dec, pmv, dmv, select, 0, count, format,
                           dec->fCode[0][0] - 1, dec->fCode[0][1] - 1, dual, scale);
        } else {
            _motionVector(dec, pmv[0][0], dmv, dec->forwardCode - 1,
                          dec->forwardCode - 1, 0, 0, dec->fullPelForward);
        }
    }
    if (dec->error) return 0;
    if (*type & MB_BACKWARD) {
        if (dec->mpeg2) {
            _motionVectors(dec, pmv, dmv, select, 1, count, format,
                           dec->fCode[1][0] - 1, dec->fCode[1][1] - 1, 0, scale);
        } else {
            _motionVector(dec, pmv[0][1], dmv, dec->backwardCode - 1,
                          dec->backwardCode - 1, 0, 0, dec->fullPelBackward);
        }
    }
    if (dec->error) return 0;
    if ((*type & MB_INTRA) && dec->concealment) _flushBuf(dec, 1);
    if (*type & (MB_INTRA | MB_PATTERN)) {
        receiveDataFromIPU(dec->block[dec->current].residual, MB_SIZE * sizeof(short));
        _waitIpuIdle(dec);
        _sendIpuCommand(dec, IPU_BDEC | ((*type & MB_INTRA) << 27) |
                        (dec->resetDC << 26) | (*dct << 25) | (dec->quantScale << 16));
    } else {
        dec->block[dec->current].skip = 1;
    }
    dec->resetDC = 0;
    if (dec->error) return 0;
    if (!(*type & MB_INTRA)) dec->resetDC = 1;
    if ((*type & MB_INTRA) && !dec->concealment) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        pmv[0][1][0] = pmv[0][1][1] = pmv[1][1][0] = pmv[1][1][1] = 0;
    }
    if (dec->pictureType == P_TYPE && !(*type & (MB_INTRA | MB_FORWARD))) {
        pmv[0][0][0] = pmv[0][0][1] = pmv[1][0][0] = pmv[1][0][1] = 0;
        if (dec->pictureStructure == FRAME_PICTURE) {
            *motion = MC_FRAME;
        } else {
            *motion = MC_FIELD;
            select[0][0] = dec->pictureStructure == BOTTOM_FIELD;
        }
    }
    return 1;
}

/* Add a coded displacement to the predictor, wrapping at the f-code limit. */
static void _decode_motion_vector(int *pred, int rSize, int code, int residual, int fullPel)
{
    int limit = 16 << rSize;
    int vector = fullPel ? *pred >> 1 : *pred;
    if (code > 0) {
        vector += ((code - 1) << rSize) + residual + 1;
        if (vector >= limit) vector -= limit << 1;
    } else if (code < 0) {
        vector -= ((-code - 1) << rSize) + residual + 1;
        if (vector < -limit) vector += limit << 1;
    }
    *pred = fullPel ? vector << 1 : vector;
}

/* Decode one shared predictor or the separate predictors for two fields. */
void _motionVectors(MpegDecoder *dec, MotionVectors pmv, int *dmv, FieldSelect select,
                    int dir, int count, int format, int hSize, int vSize,
                    int dual, int scale)
{
    if (count == 1) {
        if (format == MV_FIELD && !dual) {
            select[1][dir] = select[0][dir] = _nextBit(dec, 1);
        }
        _motionVector(dec, pmv[0][dir], dmv, hSize, vSize, dual, scale, 0);
        pmv[1][dir][0] = pmv[0][dir][0];
        pmv[1][dir][1] = pmv[0][dir][1];
    } else {
        select[0][dir] = _nextBit(dec, 1);
        _motionVector(dec, pmv[0][dir], dmv, hSize, vSize, dual, scale, 0);
        select[1][dir] = _nextBit(dec, 1);
        _motionVector(dec, pmv[1][dir], dmv, hSize, vSize, dual, scale, 0);
    }
}

/* Read horizontal and vertical residuals and any dual-prime differentials. */
void _motionVector(MpegDecoder *dec, int *pmv, int *dmv, int hSize, int vSize,
                   int dual, int scale, int fullPel)
{
    int code, residual;
    code = _ipuVdec(dec, VDEC_MOTION);
    residual = hSize && code ? _nextBit(dec, hSize) : 0;
    _decode_motion_vector(&pmv[0], hSize, code, residual, fullPel);
    if (dual) dmv[0] = _dmVector(dec);
    code = _ipuVdec(dec, VDEC_MOTION);
    residual = vSize && code ? _nextBit(dec, vSize) : 0;
    if (scale) pmv[1] >>= 1;
    _decode_motion_vector(&pmv[1], vSize, code, residual, fullPel);
    if (scale) pmv[1] <<= 1;
    if (dual) dmv[1] = _dmVector(dec);
}

int _isDirty[10] = { 1, 1, 0, 0, 0, 1, 1, 1, 1, 1 };

/* Track which IPU commands invalidate software lookahead. */
void _sendIpuCommand(MpegDecoder *dec, u_int command)
{
    IPU_CMD = command;
    dec->dirty = _isDirty[command >> IPU_CMD_ID];
}

/* Wait for the control port and periodically ask the client for input. */
void _waitIpuIdle(MpegDecoder *dec)
{
    int count = 0;
    while (IPU_RUNNING()) {
        if (dec->stop) {
            stopIpu();
            return;
        }
        if (count++ > IPU_POLL_LIMIT) {
            _dispatchMpegCbNodata(dec->mpeg);
            count = 0;
        }
    }
}

/* Wait on the command port's high busy bit and return the whole register. */
long _waitIpuIdle64(MpegDecoder *dec)
{
    int count = 0;
    long result;
    while ((result = IPU_CMD64) < 0 && !(IPU_CTRL & IPU_ECD)) {
        if (dec->stop) {
            stopIpu();
            break;
        }
        if (count++ > IPU_POLL_LIMIT) {
            _dispatchMpegCbNodata(dec->mpeg);
            count = 0;
        }
    }
    return result;
}

/* Wait before issuing a bit command, leaving cancellation to the reader. */
static inline void waitCommand(MpegDecoder *dec)
{
    int count = 0;
    while (IPU_RUNNING() && !dec->stop) {
        if (count++ > IPU_POLL_LIMIT) {
            _dispatchMpegCbNodata(dec->mpeg);
            count = 0;
        }
    }
}

/* Decode one VLC and cache the remaining bits at the current bit pointer. */
int _ipuVdec(MpegDecoder *dec, int table)
{
    int count = 0;
    int command;
    long result, top;
    u_int bp;
    waitCommand(dec);
    command = IPU_VDEC | (table << 26);
    IPU_CMD = command;
    dec->dirty = _isDirty[command >> IPU_CMD_ID];
    while ((result = IPU_CMD64) < 0) {
        if (dec->stop) {
            stopIpu();
            return 0;
        }
        if (count++ > IPU_POLL_LIMIT) {
            _dispatchMpegCbNodata(dec->mpeg);
            count = 0;
        }
    }
    bp = IPU_BP;
    top = IPU_TOP;
    dec->bits = top;
    if (top < 0) {
        bp &= 31;
        dec->validBits = (32 - bp) & 31;
    } else {
        dec->validBits = 32;
    }
    dec->error = (int)result == 0;
    return (short)result;
}

/* Fetch a fresh word, optionally discarding bits first. */
static inline void fetchBits(MpegDecoder *dec, u_int skip)
{
    u_int command = IPU_FDEC | skip;
    IPU_CMD = command;
    dec->dirty = _isDirty[command >> IPU_CMD_ID];
    dec->bits = _waitIpuIdle64(dec);
    dec->validBits = 32;
}

/* Examine the next n bits without consuming them. */
u_int _peepBit(MpegDecoder *dec, int n)
{
    if (dec->dirty || dec->validBits < n) {
        waitCommand(dec);
        fetchBits(dec, 0);
    }
    return dec->bits >> (32 - n);
}

/* Advance n bits and replace the cached lookahead. */
void _flushBuf(MpegDecoder *dec, u_int n)
{
    waitCommand(dec);
    fetchBits(dec, n);
}

/* Consume n bits, retaining the following word for the next request. */
u_int _nextBit(MpegDecoder *dec, u_int n)
{
    u_int value;
    waitCommand(dec);
    if (dec->dirty || dec->validBits < (int)n) {
        IPU_CMD = IPU_FDEC;
        dec->dirty = _isDirty[IPU_FDEC >> IPU_CMD_ID];
        dec->bits = _waitIpuIdle64(dec);
    }
    value = dec->bits >> (32 - n);
    dec->validBits = 32;
    IPU_CMD = IPU_FDEC | n;
    dec->dirty = _isDirty[(IPU_FDEC | n) >> IPU_CMD_ID];
    dec->bits = _waitIpuIdle64(dec);
    return value;
}

/* Align to a byte, then find the next 00 00 01 prefix. */
void _nextStartCode(MpegDecoder *dec)
{
    int skip;
    _waitIpuIdle(dec);
    skip = (-(IPU_BP & 7)) & 7;
    if (skip) _flushBuf(dec, skip);
    while (_peepBit(dec, 24) != START_PREFIX && !dec->stop) {
        _flushBuf(dec, 8);
    }
}

/* Read the quantizer scale and skip the optional slice information. */
int _sliceB(MpegDecoder *dec)
{
    dec->quantScale = _nextBit(dec, 5);
    if (_nextBit(dec, 1)) {
        _nextBit(dec, 1);
        _flushBuf(dec, 7);
        _extrainfo(dec);
    }
    return 0;
}

/* Consume headers up to a picture and ask the client for timestamps. */
int _nextHeader(MpegDecoder *dec)
{
    sceMpegCbData cb;
    for (;;) {
        if (dec->stop) return -1;
        _nextStartCode(dec);
        switch (_nextBit(dec, 32)) {
        case SEQUENCE_START:
            _sequenceHeader(dec);
            break;
        case GOP_START:
            _groupOfPicturesHeader(dec);
            break;
        case PICTURE_START:
            _pictureHeader(dec);
            cb.type = sceMpegCbTimeStamp;
            cb.ts.dts = cb.ts.pts = -1;
            _dispatchMpegCallback(dec->mpeg, &cb);
            dec->pts = cb.ts.pts;
            dec->dts = cb.ts.dts;
            return dec->pictureType;
        case SEQUENCE_END:
            return 0;
        }
    }
}

/* Parse the temporal reference, picture type and MPEG-1 vector ranges. */
void _pictureHeader(MpegDecoder *dec)
{
    int temporal = _nextBit(dec, 10);
    dec->pictureType = _nextBit(dec, 3);
    _nextBit(dec, 16); /* vbv_delay */
    if (dec->pictureType == P_TYPE || dec->pictureType == B_TYPE) {
        dec->fullPelForward = _nextBit(dec, 1);
        dec->forwardCode = _nextBit(dec, 3);
    }
    if (dec->pictureType == B_TYPE) {
        dec->fullPelBackward = _nextBit(dec, 1);
        dec->backwardCode = _nextBit(dec, 3);
    }
    _extrainfo(dec);
    _extensionAndUserData(dec);
    _updateTempTackData(dec, temporal);
}

/* Skip user data and dispatch each extension by its four-bit identifier. */
void _extensionAndUserData(MpegDecoder *dec)
{
    ExtensionReader reader[] = {
        _unknown_extension, _sequenceExtension, _sequenceDisplayExtension,
        _quantMatrixExtension, _copyrightExtension, _sequenceScalableExtension,
        _unknown_extension, _pictureDisplayExtension, _pictureCodingExtension,
        _pictureSpatialScalableExtension, _pictureTemporalScalableExtension
    };
    u_int start;
    u_int id;
    _nextStartCode(dec);
    while ((start = _peepBit(dec, 32)) == EXTENSION_START || start == USER_DATA_START) {
        if (start == EXTENSION_START) {
            _flushBuf(dec, 32);
            id = _nextBit(dec, 4);
            id = id < sizeof(reader) / sizeof(reader[0]) ? id : 0;
            reader[id](dec);
            _nextStartCode(dec);
        } else {
            _flushBuf(dec, 32);
            _nextStartCode(dec);
        }
    }
}

/* Read frame/field flags and update the IPU quantizer and scan controls. */
void _pictureCodingExtension(MpegDecoder *dec)
{
    u_int value;
    dec->fCode[0][0] = _nextBit(dec, 4);
    dec->fCode[0][1] = _nextBit(dec, 4);
    dec->fCode[1][0] = _nextBit(dec, 4);
    dec->fCode[1][1] = _nextBit(dec, 4);
    value = _nextBit(dec, 2);
    IPU_CTRL = (IPU_CTRL & ~(3 << IPU_IDP)) | (value << IPU_IDP);
    dec->pictureStructure = _nextBit(dec, 2);
    if (!dec->firstStructure) dec->firstStructure = dec->pictureStructure;
    dec->topFieldFirst = _nextBit(dec, 1);
    dec->framePredFrameDct = _nextBit(dec, 1);
    dec->concealment = _nextBit(dec, 1);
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
