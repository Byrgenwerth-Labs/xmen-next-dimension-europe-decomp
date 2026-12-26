// vobuf.cpp -- the ring of decoded pictures that wait to be shown (from Sony's sample film player)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
voBufCreate

Makes the ring. data and tag are the memory for the pictures and their packets, size is the number of pictures
================
*/
void voBufCreate(VoBuf *f, VoData *data, VoTag *tag, int size)
{
    int i;

    f->data = data;
    f->tag = tag;
    f->size = size;
    f->count = 0;
    f->write = 0;

    for (i = 0; i < size; i++)
    {
        f->tag[i].status = 0;
    }
}

/*
================
voBufDelete

Does nothing
================
*/
void voBufDelete(VoBuf *f)
{
}

/*
================
voBufReset

Empties the ring
================
*/
void voBufReset(VoBuf *f)
{
    f->count = 0;
    f->write = 0;
}

/*
================
voBufIsFull

Whether all pictures wait to be shown
================
*/
int voBufIsFull(VoBuf *f)
{
    return f->count == f->size;
}

/*
================
voBufIncCount

The next picture is decoded, and waits to be shown
================
*/
void voBufIncCount(VoBuf *f)
{
    DIntr();

    f->tag[f->write].status = 2;
    f->count++;
    f->write = (f->write + 1) % f->size;

    EIntr();
}

/*
================
voBufGetData

Where the next picture goes, or NULL if there is no room
================
*/
VoData *voBufGetData(VoBuf *f)
{
    return voBufIsFull(f) ? NULL : &f->data[f->write];
}

/*
================
voBufIsEmpty

Whether no picture waits to be shown
================
*/
int voBufIsEmpty(VoBuf *f)
{
    return f->count == 0;
}

/*
================
voBufGetTag

The packets of the picture that is to be shown next, or NULL
================
*/
VoTag *voBufGetTag(VoBuf *f)
{
    return voBufIsEmpty(f) ? NULL : &f->tag[(f->write - f->count + f->size) % f->size];
}

/*
================
voBufDecCount

That picture was shown
================
*/
void voBufDecCount(VoBuf *f)
{
    if (f->count > 0)
    {
        f->count--;
    }
}

