// pxcomp.cpp -- packing and unpacking of files with minilzo

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

static int wrkmem[16384];

/*
================
PXCLibInit

Prepares minilzo, whose lzo_init() compares its version and the sizes of the types. Returns -1 if they are wrong
================
*/
int PXCLibInit()
{
    int result;    // our name

    result = __lzo_init2(0x1040, sizeof(short), sizeof(int), sizeof(long), sizeof(lzo_uint32), sizeof(lzo_uint), sizeof(unsigned char *),
            sizeof(char *), sizeof(void *), sizeof(lzo_compress_t));

    if (result != 0)
    {
        return -1;
    }
    return 0;
}

/*
================
PXCLibCompress

Packs in_size bytes. Returns 0, or -1 if it went wrong
================
*/
int PXCLibCompress(uchar *in_buf, int in_size, uchar *out_buf, int *out_size)
{
    int result;    // our name

    result = lzo1x_1_compress(in_buf, in_size, out_buf, (lzo_uint *) out_size, wrkmem);

    if (result != 0)
    {
        return -1;
    }
    return 0;
}

/*
================
PXCLibDecompress

Unpacks them. The same return value
================
*/
int PXCLibDecompress(uchar *in_buf, int in_size, uchar *out_buf, int *out_size)
{
    int result;    // our name

    result = lzo1x_decompress(in_buf, in_size, out_buf, (lzo_uint *) out_size, NULL);

    if (result != 0)
    {
        return -1;
    }
    return 0;
}

/*
================
Decompress

Unpacks a whole file. It is made of pieces, each with its size after and before unpacking in front. Returns 0 if insize is negative
================
*/
int Decompress(char *in, int insize, char *out, int *outsize)
{
    int readsize;
    int decodesize;
    int newsize;
    int i;
    char temp_buf[4];

    if (insize < 0)
    {
        return 0;
    }

    *outsize = 0;

    while (insize != 0)
    {
        for (i = 0; i < 4; i++)
        {
            temp_buf[i] = *in++;
        }
        decodesize = *(int *) temp_buf;
        insize -= 4;

        for (i = 0; i < 4; i++)
        {
            temp_buf[i] = *in++;
        }
        readsize = *(int *) temp_buf;
        insize -= 4;

        insize -= readsize;
        if (insize < 0)
        {
            insize = 0;
        }

        PXCLibDecompress((uchar *) in, readsize, (uchar *) out, &newsize);

        if (newsize != decodesize)
        {
            printf("Error: %d != %d\n", decodesize, newsize);
            ASSERT(1==0, 191);
        }

        in += readsize;
        out += newsize;
        *outsize += newsize;
    }

    return 1;
}
