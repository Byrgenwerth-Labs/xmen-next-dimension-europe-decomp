#ifndef PACK_H
#define PACK_H
#include "mpegpriv.h"

/* Internal names are ours (guess). Offsets within the ring are measured in bits. */
typedef struct {
    u_long cache;
    u_char *start, *ptr;
    int remaining;
    u_long position;
    u_char *base, *end;
    int length;
} SysBit;

typedef struct {
    u_long id;
    u_int length, scramble;
    long pts, dts;
    int data, size, header;
} PesPacket;

typedef struct {
    u_int pack[6];
    PesPacket pes;
} MpegPack;

typedef struct { u_long id, mask; } StreamMap;
extern StreamMap _strmap[10];
u_long _type2id(sceMpegStrType, int);
void _sysbitInit(SysBit *, u_char *, u_char *, int);
u_int _sysbitNext(SysBit *, int);
u_int _sysbitGet(SysBit *, int);
void _sysbitJump(SysBit *, int);
void _sysbitMarker(SysBit *);
u_char *_sysbitPtr(SysBit *, int);
void _pack_header(SysBit *, MpegPack *);
int _PES_packet(SysBit *, PesPacket *);
#endif
