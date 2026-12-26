// read.cpp -- hands the film's video and sound, as they come out of the file, to their decoders (from Sony's sample film player)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

static int copy2area(u_char *pd0, int d0, u_char *pd1, int d1, u_char *ps0, int s0, u_char *ps1, int s1);

/*
================
videoCallback

The decoder calls it with each piece of video that it finds in the file: the piece goes to the ring of compressed video. data is the ring of
what was read. Returns 0 if there was no room, and then the piece comes again
================
*/
int videoCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
    ReadBuf *rb = (ReadBuf *) data;    // our name
    u_char *ps0 = str->data;
    u_char *ps1 = rb->data;
    int s0 = rb->data + rb->size - ps0 > str->len ? str->len : rb->data + rb->size - ps0;
    int s1 = str->len - s0;
    u_char *pd0;
    u_char *pd1;
    u_char *pd0Unc;
    u_char *pd1Unc;    // our name
    int d0;
    int d1;
    int len;

    videoDecBeginPut(&videoDec, &pd0, &d0, &pd1, &d1);

    pd0Unc = (u_char *) UncAddr(pd0);
    pd1Unc = (u_char *) UncAddr(pd1);

    len = copy2area(pd0Unc, d0, pd1Unc, d1, ps0, s0, ps1, s1);

    if (len > 0)
    {
        if (!videoDecPutTs(&videoDec, str->pts, str->dts, pd0, len))
        {
            ErrMessage("pts buffer overflow\n");
        }
    }

    videoDecEndPut(&videoDec, len);

    return len > 0;
}

/*
================
pcmCallback

The same for the sound
================
*/
int pcmCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
    ReadBuf *rb = (ReadBuf *) data;    // our name
    u_char *ps0 = str->data;
    u_char *ps1 = rb->data;
    int s0;
    int s1;
    u_char *pd0;
    u_char *pd1;
    int d0;
    int d1;
    int len;
    int ret;

    // the first 4 bytes are the header of the stream
    ps0 += 4;
    if (ps0 >= rb->data + rb->size)
    {
        ps0 -= rb->size;
    }
    len = str->len - 4;

    s0 = rb->data + rb->size - ps0 > len ? len : rb->data + rb->size - ps0;
    s1 = len - s0;

    audioDecBeginPut(&audioDec, &pd0, &d0, &pd1, &d1);
    ret = copy2area(pd0, d0, pd1, d1, ps0, s0, ps1, s1);
    audioDecEndPut(&audioDec, ret);

    return ret > 0;
}

/*
================
copy2area

Copies two pieces one behind the other into a space that is in two pieces as well
================
*/
static int copy2area(u_char *pd0, int d0, u_char *pd1, int d1, u_char *ps0, int s0, u_char *ps1, int s1)
{
    if (d0 + d1 < s0 + s1)
    {
        return 0;
    }

    if (s0 >= d0)
    {
        memcpy(pd0, ps0, d0);
        memcpy(pd1, ps0 + d0, s0 - d0);
        memcpy(pd1 + s0 - d0, ps1, s1);
    }
    else
    {
        if (s1 >= d0 - s0)
        {
            memcpy(pd0, ps0, s0);
            memcpy(pd0 + s0, ps1, d0 - s0);
            memcpy(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
        }
        else
        {
            memcpy(pd0, ps0, s0);
            memcpy(pd0 + s0, ps1, s1);
        }
    }

    return s0 + s1;
}
