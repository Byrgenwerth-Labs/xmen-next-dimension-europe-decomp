// readbuf.cpp -- the ring that holds what was read of the film's file (from Sony's sample film player)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
readBufCreate

Empties the ring. data_p is its memory, 320 KB
================
*/
void readBufCreate(ReadBuf *b, u_char *data_p)
{
    b->data = data_p;
    b->put = b->count = 0;
    b->size = 320 * 1024;
}

/*
================
readBufDelete

Forgets the memory, which belongs to the caller
================
*/
void readBufDelete(ReadBuf *b)
{
    b->data = NULL;
}

/*
================
readBufBeginPut

Returns how many bytes there is room for, and sets ptr to the place for them
================
*/
int readBufBeginPut(ReadBuf *b, u_char **ptr)
{
    int size = b->size - b->count;

    if (size)
    {
        *ptr = &b->data[b->put];
    }
    return size;
}

/*
================
readBufEndPut

Says how much was put there
================
*/
int readBufEndPut(ReadBuf *b, int size)
{
    int size_ok = size < b->size - b->count ? size : b->size - b->count;

    b->put = (b->put + size_ok) % b->size;
    b->count += size_ok;

    return size_ok;
}

/*
================
readBufBeginGet

Returns how many bytes there are, and sets ptr to the first of them
================
*/
int readBufBeginGet(ReadBuf *b, u_char **ptr)
{
    if (b->count)
    {
        *ptr = &b->data[(b->put - b->count + b->size) % b->size];
    }
    return b->count;
}

/*
================
readBufEndGet

Says how much of that was used
================
*/
int readBufEndGet(ReadBuf *b, int size)
{
    int size_ok = size < b->count ? size : b->count;

    b->count -= size_ok;

    return size_ok;
}
