/* Program stream mapping, callback delivery and packet parsing. Original pack.c. */
#include "pss.h"

StreamMap _strmap[MAP_COUNT] = {
    { VIDEO, ID_MASK },
    { PSS_IPU, FULL_MASK },
    { PSS_PCM, FULL_MASK },
    { PSS_ADPCM, FULL_MASK },
    { PSS_DATA, FULL_MASK },
    { AUDIO, ID_MASK },
    { DVD_AC3, PRIVATE_MASK },
    { DVD_LPCM, PRIVATE_MASK },
    { DVD_DTS, PRIVATE_MASK },
    { DVD_SDDS, PRIVATE_MASK }
};

/* Place the channel in the portion of the ID selected by the stream mask. */
u_long _type2id(sceMpegStrType type, int channel)
{
    u_long id = 0;
    int shift = 0;
    if ((u_int)type < MAP_COUNT) {
        switch (_strmap[type].mask) {
        case FULL_MASK: shift = 0; break;
        case PRIVATE_MASK: shift = SUB_SHIFT; break;
        case ID_MASK: shift = ID_SHIFT; break;
        }
        id = _strmap[type].id | ((u_long)channel << shift);
    }
    return id;
}

/* Split an extended stream ID into a type and channel using the same map. */
int _id2type(sceMpegStrType *type, int *channel, u_long id)
{
    int found = 0;
    u_int i;
    u_long base;
    u_long channels;
    StreamMap *map = _strmap;
    for (i = 0; i < MAP_COUNT && !found; ++i, ++map) {
        switch (map->mask) {
        case FULL_MASK:
            base = id & PSS_TYPE_MASK;
            if (base == map->id) {
                *type = i;
                *channel = id & PSS_CHANNEL_MASK;
                found = 1;
            }
            break;
        case PRIVATE_MASK:
            switch (map->id) {
            case DVD_SUBPICTURE:
                base = id & DVD_SUBPICTURE_MASK;
                channels = DVD_SUBPICTURE_CHANNEL_MASK;
                break;
            case DVD_AC3:
            case DVD_DTS:
            case DVD_SDDS:
            case DVD_LPCM:
                base = id & DVD_AUDIO_MASK;
                channels = DVD_AUDIO_CHANNEL_MASK;
                break;
            default:
                base = id & PRIVATE_MASK;
                channels = 0;
            }
            if (base == map->id) {
                *type = i;
                *channel = (id >> SUB_SHIFT) & channels;
                found = 1;
            }
            break;
        case ID_MASK:
            if (map->id == VIDEO) {
                base = id & VIDEO_TYPE_MASK;
                channels = VIDEO_CHANNEL_MASK;
            } else if (map->id == AUDIO) {
                base = id & AUDIO_TYPE_MASK;
                channels = AUDIO_CHANNEL_MASK;
            } else {
                base = id & ID_MASK;
                channels = 0;
            }
            if (base == map->id) {
                *type = i;
                *channel = (id >> ID_SHIFT) & channels;
                found = 1;
            }
            break;
        }
    }
    return found;
}

/* Restore the EE global pointer expected by the selected stream callback. */
#define DISPATCH(callback, param, context) { \
    void *targetGP; \
    data.type = sceMpegCbStr; \
    data.header = _sysbitPtr(bits, pack->pes.header); \
    data.data = _sysbitPtr(bits, pack->pes.data); \
    data.len = pack->pes.length; \
    data.pts = pack->pes.pts; \
    data.dts = pack->pes.dts; \
    targetGP = (context); \
    __asm__("move %0,$gp" : "=r"(saved) : : "memory"); \
    __asm__("move $gp,%0" : : "r"(targetGP) : "memory"); \
    accepted = (callback)(mp, &data, param); \
    __asm__("move $gp,%0" : : "r"(saved) : "memory"); \
}

/* Walk packs in the ring, switching gp for handlers. Count bytes through the last accepted packet. */
int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *top, int ringSize)
{
    SysBits input, *bits;
    PackHeader header, *pack = &header;
    sceMpegCbDataStr data;
    MpegSys *sys = mp->sys;
    sceMpegCallback fallback = 0;
    void *param = 0;
    MpegStream *streams = sys->streams;
    int accepted = 1, consumed = 0, i;
    /* fallbackGP is captured with fallback and used only when fallback is non-null. */
    void *fallbackGP, *saved;
    _sysbitInit(&input, pss, top, ringSize);
    bits = &input;
    for (i = 0; !fallback && i < sys->nstreams; i++) {
        if (streams[i].id == PRIVATE_DEFAULT) {
            fallback = streams[i].hook.func;
            param = streams[i].hook.data;
            fallbackGP = streams[i].hook.gp;
        }
    }
    for (;;) {
        if (_sysbitNext(bits, 32) == PACK_START)
            _pack_header(bits, pack);
        while (_sysbitNext(bits, 24) == PREFIX &&
               _sysbitNext(bits, 32) != PACK_START &&
               _sysbitNext(bits, 32) != PROGRAM_END &&
               bits->bits < size * 8 && accepted) {
            _PES_packet(sys, bits, &pack->pes);
            if (bits->bits <= size * 8) {
                for (i = 0; i < sys->nstreams; i++) {
                    if (streams[i].id == (pack->pes.id & streams[i].mask)) {
                        DISPATCH(streams[i].hook.func, streams[i].hook.data, streams[i].hook.gp);
                        break;
                    }
                }
                if (i == sys->nstreams && fallback)
                    DISPATCH(fallback, param, fallbackGP);
                if (accepted)
                    consumed = bits->bits >> 3;
            }
        }
        if (bits->bits > size * 8 || _sysbitNext(bits, 32) != PACK_START)
            break;
    }
    return consumed;
}

/* Use the ring demultiplexer on a linear stream. */
int sceMpegDemuxPss(sceMpeg *mp, u_char *pss, int size)
{
    return sceMpegDemuxPssRing(mp, pss, size, 0, -1);
}

/* Replace or append a stream handler, saving the caller's gp register. */
sceMpegCallback sceMpegAddStrCallback(sceMpeg *mp, sceMpegStrType type, int channel,
                                      sceMpegCallback callback, void *data)
{
    MpegSys *sys = mp->sys;
    MpegStream *streams = sys->streams;
    sceMpegCallback old = 0;
    u_long id = _type2id(type, channel);
    int i;
    void *gp;
    for (i = 0; i < sys->nstreams; ++i) {
        if (id == streams[i].id) {
            old = streams[i].hook.func;
            break;
        }
    }
    if (i < STREAM_COUNT) {
        streams[i].id = id;
        streams[i].mask = _strmap[type].mask;
        streams[i].hook.func = callback;
        streams[i].hook.data = data;
        __asm__("move %0,$gp" : "=r"(gp) : : "memory");
        streams[i].hook.gp = gp;
        sys->nstreams++;
    }
    return old;
}

/* Decode the system clock reference, skip stuffing and check for a system header. */
int _pack_header(SysBits *bits, PackHeader *pack)
{
    u_int high, mid, low, stuffing, i;
    _sysbitGet(bits, 34);
    high = _sysbitGet(bits, 3);
    _sysbitMarker(bits);
    mid = _sysbitGet(bits, 15);
    _sysbitMarker(bits);
    low = _sysbitGet(bits, 15);
    _sysbitMarker(bits);
    pack->extension = _sysbitGet(bits, 9);
    _sysbitGet(bits, 30);
    stuffing = _sysbitGet(bits, 3);
    pack->scrLow = (high << 30) | (mid << 15) | low;
    pack->scrHigh = (high >> 2) & 1;
    for (i = 0; i < stuffing; ++i)
        _sysbitGet(bits, 8);
    if (_sysbitNext(bits, 32) == SYSTEM_START) {
        pack->system = 1;
        _system_header(bits, pack);
    } else {
        pack->system = 0;
    }
    return 1;
}

/* Consume the fixed system header and all stream-bound entries. */
int _system_header(SysBits *bits, PackHeader *pack)
{
    _sysbitGet(bits, 56);
    _sysbitGet(bits, 40);
    while (_sysbitNext(bits, 1) == 1)
        _sysbitGet(bits, 24);
    return 1;
}

/* Read a 33-bit timestamp separated by three MPEG marker bits. */
static __inline__ long timestamp(SysBits *bits)
{
    u_int high, mid, low;
    _sysbitGet(bits, 4);
    high = _sysbitGet(bits, 3);
    _sysbitMarker(bits);
    mid = _sysbitGet(bits, 15);
    _sysbitMarker(bits);
    low = _sysbitGet(bits, 15);
    _sysbitMarker(bits);
    return ((u_long)((high >> 2) & 1) << 32) | ((high << 30) | (mid << 15) | low);
}

/* Decode a PES header and advance to the next packet, retaining payload offsets. */
int _PES_packet(MpegSys *sys, SysBits *bits, PesPacket *pes)
{
    u_char optional[16] = { 0,16,8,24,8,24,16,32,24,40,32,48,32,48,40,56 };
    int left;
    pes->header = bits->bits;
    _sysbitGet(bits, 24);
    pes->id = STREAM_ID(_sysbitGet(bits, 8));
    pes->size = _sysbitGet(bits, 16);
    pes->pts = pes->dts = NO_PTS;
    if (pes->id != MAP_ID && pes->id != PADDING && pes->id != PRIVATE2 &&
        pes->id != ECM && pes->id != EMM && pes->id != DIRECTORY &&
        pes->id != DSMCC && pes->id != H222E) {
        u_int flags, escr, extra, extended, headerSize;
        int start, stuffing, payload;
        _sysbitGet(bits, 2);
        pes->scrambling = _sysbitGet(bits, 2);
        _sysbitGet(bits, 4);
        flags = _sysbitGet(bits, 2);
        escr = _sysbitGet(bits, 1);
        extra = _sysbitGet(bits, 4);
        extended = _sysbitGet(bits, 1);
        headerSize = _sysbitGet(bits, 8);
        start = bits->bits;
        if (flags & 2)
            pes->pts = timestamp(bits);
        if (flags == 3)
            pes->dts = timestamp(bits);
        if (escr == 1)
            _sysbitGet(bits, 48);
        if (extra)
            _sysbitGet(bits, optional[extra]);
        if (extended == 1) {
            u_int priv, pack, sequence, buffer, ext2, len, i;
            priv = _sysbitGet(bits, 1);
            pack = _sysbitGet(bits, 1);
            sequence = _sysbitGet(bits, 1);
            buffer = _sysbitGet(bits, 1);
            _sysbitGet(bits, 3);
            ext2 = _sysbitGet(bits, 1);
            if (priv == 1) {
                _sysbitGet(bits, 48);
                _sysbitGet(bits, 48);
                _sysbitGet(bits, 32);
            }
            if (pack == 1) {
                _Error(sys, "pack_header_field_flag needs to be '0' in PS\n");
                return 0;
            }
            if (sequence == 1)
                _sysbitGet(bits, 16);
            if (buffer == 1)
                _sysbitGet(bits, 16);
            if (ext2 == 1) {
                _sysbitMarker(bits);
                len = _sysbitGet(bits, 7);
                for (i = 0; i < len; ++i)
                    _sysbitGet(bits, 8);
            }
        }
        stuffing = headerSize - ((bits->bits - start) >> 3);
        if (stuffing)
            _sysbitJump(bits, stuffing);
        payload = pes->size - headerSize - 3;
        pes->length = payload;
        pes->data = bits->bits;
        if (pes->id == PRIVATE1) {
            pes->id |= _sysbitGet(bits, 32);
            payload -= 4;
        }
        if (payload)
            _sysbitJump(bits, payload);
    } else if (pes->id == MAP_ID || pes->id == PRIVATE2 || pes->id == ECM ||
               pes->id == EMM || pes->id == DIRECTORY || pes->id == DSMCC || pes->id == H222E) {
        left = pes->size;
        if (pes->id == PRIVATE2) {
            pes->id |= _sysbitGet(bits, 32);
            left -= 4;
        }
        if (left)
            _sysbitJump(bits, left);
    } else if (pes->id == PADDING && pes->size) {
        _sysbitJump(bits, pes->size);
    }
    return 1;
}
