/* PSS bitstream and demultiplexer declarations. File and private names ours.
   Field meanings are guesses from the pack and PES readers. */
#ifndef PSS_H
#define PSS_H
#include "mpeg.h"

enum { PACK_START = 0x1ba, SYSTEM_START = 0x1bb, PROGRAM_END = 0x1b9,
       PREFIX = 1, MAP_COUNT = 10, ID_SHIFT = 32, SUB_SHIFT = 24 };
#define STREAM_ID(n) ((u_long)(n) << ID_SHIFT)
#define PRIVATE_ID(n) ((u_long)(n) << SUB_SHIFT)
#define ID_MASK STREAM_ID(0xff)
#define PRIVATE_MASK PRIVATE_ID(0xffff)
#define FULL_MASK 0xffffffffffUL
#define MAP_ID STREAM_ID(0xbc)
#define PRIVATE1 STREAM_ID(0xbd)
#define PADDING STREAM_ID(0xbe)
#define PRIVATE2 STREAM_ID(0xbf)
#define ECM STREAM_ID(0xf0)
#define EMM STREAM_ID(0xf1)
#define DSMCC STREAM_ID(0xf2)
#define H222E STREAM_ID(0xf8)
#define DIRECTORY STREAM_ID(0xff)
#define VIDEO STREAM_ID(0xe0)
#define AUDIO STREAM_ID(0xc0)
#define PRIVATE_DEFAULT PRIVATE_ID(0xbdff)

/* Extended IDs follow the order of sceMpegStrType in _strmap.
   DVD substream names are guesses from the base IDs and channel masks. */
#define PSS_IPU             0xbdffc00000UL
#define PSS_PCM             0xbdffa00000UL
#define PSS_ADPCM           0xbdffa10000UL
#define PSS_DATA            0xbdff900000UL
#define PSS_TYPE_MASK       0xffffff0000UL
#define PSS_CHANNEL_MASK    0xffff
#define DVD_SUBPICTURE_CHANNEL_MASK 31
#define DVD_AUDIO_CHANNEL_MASK       7
#define VIDEO_CHANNEL_MASK          15
#define AUDIO_CHANNEL_MASK          31
#define DVD_SUBPICTURE      PRIVATE_ID(0xbd20)
#define DVD_AC3             PRIVATE_ID(0xbd80)
#define DVD_DTS             PRIVATE_ID(0xbd88)
#define DVD_SDDS            PRIVATE_ID(0xbd90)
#define DVD_LPCM            PRIVATE_ID(0xbda0)
#define DVD_SUBPICTURE_MASK PRIVATE_ID(0xffe0)
#define DVD_AUDIO_MASK      PRIVATE_ID(0xfff8)
#define VIDEO_TYPE_MASK     STREAM_ID(0xf0)
#define AUDIO_TYPE_MASK     STREAM_ID(0xe0)

typedef struct { u_long id, mask; } StreamMap;
typedef struct {
    u_long cache;
    u_char *start, *next;
    int available;
    u_long bits;
    u_char *top, *end;
    int ringSize;
} SysBits;
typedef struct {
    u_long id;
    u_int size, scrambling;
    long pts, dts;
    int data, length, header;
} PesPacket;
typedef struct {
    u_int extension, scrLow, scrHigh;
    int system;
    u_int unknown[2];
    PesPacket pes;
} PackHeader;
extern StreamMap _strmap[MAP_COUNT];
void _sysbitInit(SysBits *, u_char *, u_char *, int);
u_int _sysbitGet(SysBits *, int);
u_int _sysbitNext(SysBits *, int);
void _sysbitMarker(SysBits *);
void _sysbitJump(SysBits *, int);
u_char *_sysbitPtr(SysBits *, int);
int _pack_header(SysBits *, PackHeader *);
int _system_header(SysBits *, PackHeader *);
int _PES_packet(MpegSys *, SysBits *, PesPacket *);
#endif
