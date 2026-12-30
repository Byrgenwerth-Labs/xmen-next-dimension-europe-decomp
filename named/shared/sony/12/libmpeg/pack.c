/* MPEG-2 program stream (PSS) ring-buffer demultiplexer. */
#include "libmpeg.h"

/* Demultiplexes PSS packs/PES packets from a ring buffer and dispatches stream callbacks; returns bytes consumed. */
int sceMpegDemuxPssRing(sceMpeg *mp, u_char *pss, int size, u_char *base, int bsize)
{
    MpegSysBit bitData;
    MpegSysBit *sb;
    MpegPack packData;
    MpegPack *pack = &packData;
    sceMpegCbDataStr cbData;
    MpegSys *sys = mp->sys;
    sceMpegCallback defaultCb = NULL;
    void *defaultArg = NULL;
    MpegStream *streams = sys->streams;
    int proceed = 0;
    int ret = 1;
    int i;

    _sysbitInit(&bitData, pss, base, bsize);
    sb = &bitData;

    for (i = 0; defaultCb == NULL && i < sys->nstreams; i++) {
        if (streams[i].id == PSS_DEFAULT_STREAM_ID) {
            defaultCb = streams[i].func;
            defaultArg = streams[i].arg;
        }
    }

    for (;;) {
        if (_sysbitNext(sb, 32) == PSS_PACK_CODE) {
            _pack_header(sb, pack);
        }
        while (_sysbitNext(sb, 24) == PSS_START_PREFIX
               && _sysbitNext(sb, 32) != PSS_PACK_CODE
               && _sysbitNext(sb, 32) != PSS_END_CODE
               && sb->bits < size * 8
               && ret) {
            _PES_packet(sys, sb, &pack->pes);
            if (sb->bits <= size * 8) {
                for (i = 0; i < sys->nstreams; i++) {
                    if (streams[i].id == (pack->pes.id & streams[i].mask)) {
                        cbData.type = sceMpegCbStr;
                        cbData.header = _sysbitPtr(sb, pack->pes.headerOff);
                        cbData.data = _sysbitPtr(sb, pack->pes.dataOff);
                        cbData.len = pack->pes.len;
                        cbData.pts = pack->pes.pts;
                        cbData.dts = pack->pes.dts;
                        ret = streams[i].func(mp, (sceMpegCbData *)&cbData, streams[i].arg);
                        break;
                    }
                }
                if (i == sys->nstreams && defaultCb != NULL) {
                    cbData.type = sceMpegCbStr;
                    cbData.header = _sysbitPtr(sb, pack->pes.headerOff);
                    cbData.data = _sysbitPtr(sb, pack->pes.dataOff);
                    cbData.len = pack->pes.len;
                    cbData.pts = pack->pes.pts;
                    cbData.dts = pack->pes.dts;
                    ret = defaultCb(mp, (sceMpegCbData *)&cbData, defaultArg);
                }
                if (ret) {
                    proceed = sb->bits >> 3;
                }
            }
        }
        if (sb->bits > size * 8 || _sysbitNext(sb, 32) != PSS_PACK_CODE) {
            break;
        }
    }

    return proceed;
}
