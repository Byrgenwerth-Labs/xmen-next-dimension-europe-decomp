#include "bit.h"

#define WINDOW_BITS 64
#define BYTE_BITS 8

static void _sysbitFlush(SysBit *bs, int n);

/* Set the bounds and prime the lookahead word. */
void _sysbitInit(SysBit *bs, u_char *start, u_char *base, int size)
{
    bs->start = start;
    bs->next = start;
    bs->bits = 0;
    bs->available = 0;
    bs->position = 0;
    bs->base = base;
    bs->end = base + size;
    bs->size = size;
    _sysbitFlush(bs, 0);
}

/* Peek at the high bits without advancing. */
int _sysbitNext(SysBit *bs, int n)
{
    return bs->bits >> (WINDOW_BITS - n);
}

/* Consume bits, refilling a byte at a time across the ring boundary. */
static void _sysbitFlush(SysBit *bs, int n)
{
    bs->bits <<= n;
    bs->available -= n;
    while (bs->available <= WINDOW_BITS - BYTE_BITS) {
        bs->bits |= (u_long)*bs->next++ << (WINDOW_BITS - BYTE_BITS - bs->available);
        if (bs->next >= bs->end)
            bs->next = bs->base;
        bs->available += BYTE_BITS;
    }
    bs->position += n;
}

/* Return the requested bits and advance past them. */
int _sysbitGet(SysBit *bs, int n)
{
    int value = _sysbitNext(bs, n);
    _sysbitFlush(bs, n);
    return value;
}

/* Read the one-bit MPEG marker. */
int _sysbitMarker(SysBit *bs)
{
    int marker = _sysbitNext(bs, 1);
    _sysbitFlush(bs, 1);
    return marker;
}

/* Skip whole bytes and reload the lookahead word. */
void _sysbitJump(SysBit *bs, int bytes)
{
    bs->bits = 0;
    bs->available = 0;
    bs->position += bytes << 3;
    bs->next = bs->start + (bs->position >> 3);
    if (bs->next >= bs->end)
        bs->next -= bs->size;
    _sysbitFlush(bs, 0);
}

/* Translate a bit offset to its containing byte in the ring. */
u_char *_sysbitPtr(SysBit *bs, int position)
{
    u_char *ptr = bs->start + (position >> 3);
    if (ptr >= bs->end)
        ptr -= bs->size;
    return ptr;
}
