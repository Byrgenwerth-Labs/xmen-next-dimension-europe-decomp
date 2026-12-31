/* MPEG callbacks and sceMpeg follow the game's include/types.h. */
#ifndef MPEG_H
#define MPEG_H
#include "ee_types.h"
#include "libdma.h"
typedef enum {
    sceMpegCbError, sceMpegCbNodata, sceMpegCbStopDMA, sceMpegCbRestartDMA,
    sceMpegCbBackground, sceMpegCbTimeStamp, sceMpegCbStr
} sceMpegCbType;
typedef struct {
    sceMpegCbType type;
    char *errMessage;
} sceMpegCbDataError;
typedef struct {
    sceMpegCbType type;
    long pts, dts;
} sceMpegCbDataTimeStamp;
typedef struct {
    sceMpegCbType type;
    u_char *header, *data;
    u_int len;
    long pts, dts;
} sceMpegCbDataStr;
typedef union {
    sceMpegCbType type;
    sceMpegCbDataError error;
    sceMpegCbDataTimeStamp ts;
    sceMpegCbDataStr str;
} sceMpegCbData;
typedef struct {
    int width, height, frameCount;
    long pts, dts;
    u_long flags;
    long pts2nd, dts2nd;
    u_long flags2nd;
    void *sys;
} sceMpeg;

/* Internal type and field names are ours. The private layout is a guess
 * from the offsets and strides in mpc.c. Unknown regions are opaque. */
enum { I_TYPE = 1, P_TYPE, B_TYPE };
enum { TOP_FIELD = 1, BOTTOM_FIELD, FRAME_PICTURE };
enum { MC_FIELD = 1, MC_FRAME, MC_DMV };
#define MC_16X8 2
enum { MB_INTRA = 1, MB_PATTERN = 2, MB_BACKWARD = 4, MB_FORWARD = 8, MB_QUANT = 16 };
enum { MV_FIELD, MV_FRAME };
enum { VDEC_MBAI, VDEC_MBTYPE, VDEC_MOTION, VDEC_DMV };
enum { PIC_DONE, SLICE_ERROR, PICTURE_ERROR, NEXT_SLICE, MPEG_STOP };
#define MB_SIZE 384
#define Y_SIZE 256
#define MB_WIDTH 16
#define MB_HEIGHT 16
#define FIELD_ROWS (MB_HEIGHT / 2)
#define C_WIDTH 8
#define MBA_STUFFING 34
#define MBA_ESCAPE 35
#define MBA_ESCAPE_STEP 33
#define MBA_STUFFING_CODE 15
#define MBA_STUFFING_BITS 11
#define PICTURE_START 0x100
#define SLICE_FIRST 0x101
#define SLICE_LAST 0x1af
#define USER_DATA_START 0x1b2
#define SEQUENCE_START 0x1b3
#define EXTENSION_START 0x1b5
#define SEQUENCE_END 0x1b7
#define GOP_START 0x1b8
#define START_PREFIX 1

typedef struct {
    u_char *pixels;
    int reserved[3];
    int mbHeight;
} RefFrame;

typedef struct {
    short *prediction;
    int x, rows, moreRows, stride;
    u_char *left, *right;
} RefRegion;
typedef void (*RefFilter)(RefRegion *);
extern int _isDirty[10];

typedef struct {
    u_char *tiles;
    short *residual;
    u_char *left[4], *right[4];
    RefFilter luma[4], chroma[4];
    RefRegion y[4], c[4];
    u_char *output;
    int count, intra, pattern, predict, skip;
} MotionBlock;                         /* 0x140 */

typedef struct {
    u_char reserved0[0xec];
    int firstStructure;
    u_char reservedF0[0x134 - 0xf0];
    int error, secondField;
    u_char reserved13c[8];
    int mbWidth, mbHeight;
    u_char reserved14c[0x168 - 0x14c];
    int pictureType;
    int fullPelForward, forwardCode, fullPelBackward, backwardCode;
    int fCode[2][2];
    int pictureStructure, topFieldFirst, framePredFrameDct, concealment;
    int repeatFirstField, progressiveFrame;
    u_char reserved1a4[0x1c8 - 0x1a4];
    int resetDC, quantScale;
    RefFrame *frame[4], *top[4], *bottom[4]; /* forward, backward, output */
    u_char reserved200[0x5a8 - 0x200];
    MotionBlock block[2];
    int current, reserved82c;
    int dirty;
    short *prediction;
    u_char reserved838[8];
    long pts, dts;
    u_int bits;
    int validBits;
    u_char reserved858[8];
    int mpeg2;
    u_char reserved864[12];
    sceMpeg *mpeg;
    u_char reserved874[0x10a0 - 0x874];
    int stop;
} MpegDecoder;

typedef int MotionVectors[2][2][2];
typedef int FieldSelect[2][2];
typedef void (*ExtensionReader)(MpegDecoder *);
void _Error(MpegDecoder *, const char *);
void _Error1(MpegDecoder *, const char *, int);
/* The callback wrapper returns 1 at 0x20c6f4. */
int _dispatchMpegCbNodata(sceMpeg *);
int _dispatchMpegCallback(sceMpeg *, sceMpegCbData *);
void receiveDataFromIPU(void *, int);
void dmaRefImage(MpegDecoder *);
void _copyRefImage(u_char *, short *);
void _copyAddRefImage(u_char *, short *, short *);
void _rix_000(RefRegion *);
void _rix_001(RefRegion *);
void _rix_010(RefRegion *);
void _rix_011(RefRegion *);
void _rix_100(RefRegion *);
void _rix_101(RefRegion *);
void _rix_110(RefRegion *);
void _rix_111(RefRegion *);
void _ri0_000(RefRegion *);
void _ri0_001(RefRegion *);
void _ri0_010(RefRegion *);
void _ri0_011(RefRegion *);
void _ri0_100(RefRegion *);
void _ri0_101(RefRegion *);
void _ri0_110(RefRegion *);
void _ri0_111(RefRegion *);
void _getAllRefs(MpegDecoder *, int, int, int, int, MotionVectors, FieldSelect, int *);
void _getRef0(MpegDecoder *, RefFrame *, int, int, int, int, int, int, int, int, int, int);
int _dmVector(MpegDecoder *);
int _mbAddressIncrement(MpegDecoder *);
void _dualPrimeVector(MpegDecoder *, int [2][2], int *, int, int);
void _motionVector(MpegDecoder *, int *, int *, int, int, int, int, int);
void _motionVectors(MpegDecoder *, MotionVectors, int *, FieldSelect, int, int,
                    int, int, int, int, int);
int _waitBdecOut(MpegDecoder *);
void _sendIpuCommand(MpegDecoder *, u_int);
void _waitIpuIdle(MpegDecoder *);
long _waitIpuIdle64(MpegDecoder *);
int _ipuVdec(MpegDecoder *, int);
u_int _peepBit(MpegDecoder *, int);
void _flushBuf(MpegDecoder *, u_int);
u_int _nextBit(MpegDecoder *, u_int);
void _nextStartCode(MpegDecoder *);
int _sliceB(MpegDecoder *);
void _pictureHeader(MpegDecoder *);
void _extensionAndUserData(MpegDecoder *);
void _extrainfo(MpegDecoder *);
void _updateTempTackData(MpegDecoder *, int);
void _sequenceHeader(MpegDecoder *);
void _groupOfPicturesHeader(MpegDecoder *);
void _unknown_extension(MpegDecoder *);
void _sequenceExtension(MpegDecoder *);
void _sequenceDisplayExtension(MpegDecoder *);
void _quantMatrixExtension(MpegDecoder *);
void _copyrightExtension(MpegDecoder *);
void _sequenceScalableExtension(MpegDecoder *);
void _pictureDisplayExtension(MpegDecoder *);
void _pictureCodingExtension(MpegDecoder *);
void _pictureSpatialScalableExtension(MpegDecoder *);
void _pictureTemporalScalableExtension(MpegDecoder *);
#endif
