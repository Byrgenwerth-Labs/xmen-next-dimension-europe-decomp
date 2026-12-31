/* init.c - MPEG sequence parsing and quantisation matrices. */
#include "libmpeg.h"
#include "kernel.h"

enum { CHROMA_420 = 1, MAIN_MAIN = 0x48, SIMPLE_MAIN = 0x58, MAIN_HIGH = 0x44 };

enum { QM_QWC = 4 };

/* Load the 64-byte default matrix via the EE IPU and DMA register helpers. */
static void _setDefaultQM(MpegDecoder *dec, unsigned int command, const unsigned char *matrix)
{
    int intr;
    sceMpegCbData cb;

    cb.type = sceMpegCbStopDMA;
    _dispatchMpegCallback(dec->mp, &cb);
    _waitIpuIdle(dec);
    WRITE_EE_REG(IPU_CMD, IPU_BCLR);
    _waitIpuIdle(dec);
    intr = DIntr();
    WRITE_EE_REG(D4_MADR, DMA_ADDR(matrix));
    WRITE_EE_REG(D4_QWC, QM_QWC);
    WRITE_EE_REG(D4_CHCR, DMA_TO_IPU);
    if (intr)
        EIntr();
    _sendIpuCommand(dec, command);
    _waitIpuIdle(dec);
    cb.type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(dec->mp, &cb);
}

/* Validate the MPEG-2 sequence and extend the base header fields. */
void _sequenceExtension(MpegDecoder *dec)
{
    unsigned int bits, profile_level, horizontal, vertical, rate, vbv;

    dec->mpeg2 = 1;
    _ipuSetMPEG1(0);
    bits = _nextBit(dec, 28);
    rate = (bits >> 1) & 0xfff;
    vertical = (bits >> 13) & 3;
    horizontal = (bits >> 15) & 3;
    dec->chroma_format = (bits >> 17) & 3;
    if (dec->chroma_format != CHROMA_420)
        _Error(dec, "_chroma_format needs to be 1: 420");
    dec->progressive_sequence = (bits >> 19) & 1;
    profile_level = bits >> 20;
    vbv = _nextBit(dec, 16) >> 8;
    if (profile_level != MAIN_MAIN && profile_level != SIMPLE_MAIN && profile_level != MAIN_HIGH)
        _Error(dec, "Unsupported profile/level");

    dec->horizontal_size = (horizontal << 12) | (dec->horizontal_size & 0xfff);
    dec->vertical_size = (vertical << 12) | (dec->vertical_size & 0xfff);
    dec->bit_rate += rate << 18;
    dec->vbv_buffer_size += vbv << 10;
}

/* Read optional colour information and the display dimensions. */
void _sequenceDisplayExtension(MpegDecoder *dec)
{
    _nextBit(dec, 3);           /* video_format */
    if (_nextBit(dec, 1)) {
        _nextBit(dec, 8);       /* colour_primaries */
        _nextBit(dec, 8);       /* transfer_characteristics */
        dec->matrix_coefficients = _nextBit(dec, 8);
    }
    dec->display_horizontal_size = _nextBit(dec, 14);
    _nextBit(dec, 1);           /* marker bit */
    dec->display_vertical_size = _nextBit(dec, 14);
}

/* Report an unsupported scalable sequence. */
void _sequenceScalableExtension(MpegDecoder *dec)
{
    _Error(dec, "_sequenceScalableExtension() is not implemented");
}

/* Report an unsupported unknown extension. */
void _unknown_extension(MpegDecoder *dec)
{
    _Error(dec, "Unknown Extension");
}

/* Report an unsupported spatially scalable picture. */
void _pictureSpatialScalableExtension(MpegDecoder *dec)
{
    _Error(dec, "_pictureSpatialScalableExtension is not supported");
}

/* Report an unsupported temporally scalable picture. */
void _pictureTemporalScalableExtension(MpegDecoder *dec)
{
    _Error(dec, "_pictureTemporalScalableExtension is not supported");
}
