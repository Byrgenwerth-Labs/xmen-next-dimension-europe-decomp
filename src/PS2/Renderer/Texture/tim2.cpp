// tim2.cpp -- pictures in Sony's TIM2 format, after Sony's sample: finding the parts of a file, and sending a picture to the GS
//
// A file has a header and one or more pictures. Each picture has a header, perhaps a table of its smaller versions (mip maps) and free space for
// the user, then the texels and then the colors (CLUT). ImageType is one of the TIM2_ values. The lower 6 bits of ClutType are one, too. Its bit 6
// says that the colors are in the order that the GS wants, bit 7 that they aren't stored in blocks (CSM2)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

static void Tim2LoadTexture(int psm, u_int tbp, int tbw, int w, int h, u_long128 *pImage);
static int Tim2CalcBufWidth(int psm, int w);
static int Tim2CalcBufSize(int psm, int w, int h);

/*
================
Tim2CheckFileHeader

Returns 1 for a TIM2 file, 2 for a CLUT2 file and 0 for anything else
================
*/
int Tim2CheckFileHeader(void *pTim2)
{
    TIM2_FILEHEADER *pFileHdr = (TIM2_FILEHEADER *) pTim2;
    int i;

    // BUG: with || one right letter is enough. All four must be right
    if (pFileHdr->FileId[0] == 'T' || pFileHdr->FileId[1] == 'I' || pFileHdr->FileId[2] == 'M' || pFileHdr->FileId[3] == '2')
    {
        i = 1;
    }
    else if (pFileHdr->FileId[0] == 'C' || pFileHdr->FileId[1] == 'L' || pFileHdr->FileId[2] == 'T' || pFileHdr->FileId[3] == '2')
    {
        i = 2;
    }
    else
    {
        printf("Tim2CheckFileHeader: TIM2 is broken %02X,%02X,%02X,%02X\n", pFileHdr->FileId[0], pFileHdr->FileId[1],
                pFileHdr->FileId[2], pFileHdr->FileId[3]);
        return 0;
    }

    if (!(pFileHdr->FormatVersion == 3
                || (pFileHdr->FormatVersion == 4 && (pFileHdr->FormatId == 0 || pFileHdr->FormatId == 1))))
    {
        printf("Tim2CheckFileHeader: TIM2 is broken (2)\n");
        return 0;
    }
    return i;
}

/*
================
Tim2GetPictureHeader

Returns the header of picture imgno, or NULL when there are fewer
================
*/
TIM2_PICTUREHEADER *Tim2GetPictureHeader(void *pTim2, int imgno)
{
    TIM2_FILEHEADER *pFileHdr = (TIM2_FILEHEADER *) pTim2;    // our name
    TIM2_PICTUREHEADER *pPictHdr;
    int i;

    if (imgno >= pFileHdr->Pictures)
    {
        printf("Tim2GetPictureHeader: Illegal image no.(%d)\n", imgno);
        return NULL;
    }

    // format 0 has everything on multiples of 16 bytes, format 1 of 128
    if (pFileHdr->FormatId == 0)
    {
        pPictHdr = (TIM2_PICTUREHEADER *) ((char *) pTim2 + sizeof(TIM2_FILEHEADER));
    }
    else
    {
        pPictHdr = (TIM2_PICTUREHEADER *) ((char *) pTim2 + 128);
    }

    for (i = 0; i < imgno; i++)
    {
        pPictHdr = (TIM2_PICTUREHEADER *) ((char *) pPictHdr + pPictHdr->TotalSize);
    }
    return pPictHdr;
}

/*
================
Tim2GetMipMapPictureSize

Stores the width and height of a mip map level, where the caller wants them. Returns its size in bytes, a multiple of 16
================
*/
int Tim2GetMipMapPictureSize(TIM2_PICTUREHEADER *ph, int mipmap, int *pWidth, int *pHeight)
{
    int w;
    int h;
    int n;

    w = ph->ImageWidth >> mipmap;
    h = ph->ImageHeight >> mipmap;
    if (pWidth)
    {
        *pWidth = w;
    }
    if (pHeight)
    {
        *pHeight = h;
    }

    n = w * h;
    switch (ph->ImageType)
    {
    case TIM2_RGB16:
        n *= 2;
        break;
    case TIM2_RGB24:
        n *= 3;
        break;
    case TIM2_RGB32:
        n *= 4;
        break;
    case TIM2_IDTEX4:
        n /= 2;
        break;
    case TIM2_IDTEX8:
        break;
    }

    n = (n + 15) & ~15;
    return n;
}

/*
================
Tim2GetImage

Returns the texels of a mip map level, or NULL when it doesn't exist
================
*/
void *Tim2GetImage(TIM2_PICTUREHEADER *ph, int mipmap)
{
    void *pImage;
    TIM2_MIPMAPHEADER *pm;    // our name
    int i;

    if (mipmap >= ph->MipMapTextures)
    {
        return NULL;
    }

    pImage = (char *) ph + ph->HeaderSize;
    if (ph->MipMapTextures == 1)
    {
        return pImage;
    }

    pm = (TIM2_MIPMAPHEADER *) (ph + 1);
    for (i = 0; i < mipmap; i++)
    {
        pImage = (char *) pImage + pm->MMImageSize[i];
    }
    return pImage;
}

/*
================
Tim2GetClut

Returns the colors, or NULL when there are none
================
*/
void *Tim2GetClut(TIM2_PICTUREHEADER *ph)
{
    void *pClut;

    if (ph->ClutColors == 0)
    {
        pClut = NULL;
    }
    else
    {
        pClut = (char *) ph + ph->HeaderSize + ph->ImageSize;
    }
    return pClut;
}

/*
================
Tim2LoadPicture

Sends texels and colors to the GS: see Tim2LoadImage and Tim2LoadClut. Returns the address after the texels
================
*/
unsigned int Tim2LoadPicture(TIM2_PICTUREHEADER *ph, unsigned int tbp, unsigned int cbp)
{
    tbp = Tim2LoadImage(ph, tbp);
    Tim2LoadClut(ph, cbp);
    return tbp;
}

/*
================
Tim2LoadImage

Sends the texels of all mip map levels to address tbp of the GS's memory, in units of 256 bytes, and keeps the addresses in
the headers. When tbp is -1, it takes the addresses from there. Returns the address after the texels
================
*/
unsigned int Tim2LoadImage(TIM2_PICTUREHEADER *ph, unsigned int tbp)
{
    if (ph->MipMapTextures > 0)
    {
        static const int psmtbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };    // for ImageType - 1
        int i;
        int psm;
        u_long128 *pImage;
        int w;
        int h;
        int tbw;

        psm = psmtbl[ph->ImageType - 1];
        ((sceGsTex0 *) &ph->GsTex0)->PSM = psm;

        w = ph->ImageWidth;
        h = ph->ImageHeight;

        pImage = (u_long128 *) ((char *) ph + ph->HeaderSize);
        if (tbp == -1)
        {
            tbp = ((sceGsTex0 *) &ph->GsTex0)->TBP0;
            tbw = ((sceGsTex0 *) &ph->GsTex0)->TBW;

            Tim2LoadTexture(psm, tbp, tbw, w, h, pImage);
        }
        else
        {
            tbw = Tim2CalcBufWidth(psm, w);

            ((sceGsTex0 *) &ph->GsTex0)->TBP0 = tbp;
            ((sceGsTex0 *) &ph->GsTex0)->TBW = tbw;
            Tim2LoadTexture(psm, tbp, tbw, w, h, pImage);
            tbp += Tim2CalcBufSize(psm, w, h);
        }

        if (ph->MipMapTextures > 1)
        {
            TIM2_MIPMAPHEADER *pm;

            pm = (TIM2_MIPMAPHEADER *) (ph + 1);

            // BUG: tbp is never -1 here any more. With -1 the addresses in the table are lost, and the first mip map goes over
            // the texels sent above
            if (tbp != -1)
            {
                pm->GsMiptbp1 = 0;
                pm->GsMiptbp2 = 0;
            }

            pImage = (u_long128 *) ((char *) ph + ph->HeaderSize);

            for (i = 1; i < ph->MipMapTextures; i++)
            {
                w = w / 2;
                h = h / 2;

                pImage = (u_long128 *) ((char *) pImage + pm->MMImageSize[i - 1]);
                if (tbp == -1)
                {
                    int miptbp;

                    if (i < 4)
                    {
                        miptbp = pm->GsMiptbp1 >> ((i - 1) * 20) & 0x3FFF;
                        tbw = pm->GsMiptbp1 >> ((i - 1) * 20 + 14) & 0x3F;
                    }
                    else
                    {
                        miptbp = pm->GsMiptbp2 >> ((i - 4) * 20) & 0x3FFF;
                        tbw = pm->GsMiptbp2 >> ((i - 4) * 20 + 14) & 0x3F;
                    }
                    Tim2LoadTexture(psm, miptbp, tbw, w, h, pImage);
                }
                else
                {
                    tbw = Tim2CalcBufWidth(psm, w);
                    if (i < 4)
                    {
                        pm->GsMiptbp1 |= (TIM2_UINT64) tbp << ((i - 1) * 20);
                        pm->GsMiptbp1 |= (TIM2_UINT64) tbw << ((i - 1) * 20 + 14);
                    }
                    else
                    {
                        pm->GsMiptbp2 |= (TIM2_UINT64) tbp << ((i - 4) * 20);
                        pm->GsMiptbp2 |= (TIM2_UINT64) tbw << ((i - 4) * 20 + 14);
                    }
                    Tim2LoadTexture(psm, tbp, tbw, w, h, pImage);
                    tbp += Tim2CalcBufSize(psm, w, h);
                }
            }
        }
    }
    return tbp;
}

/*
================
Tim2LoadClut

Sends the colors to address cbp of the GS's memory and keeps the address in the header. When cbp is -1, it takes the address
from there. Returns 0 when it doesn't know the format, else 1
================
*/
unsigned int Tim2LoadClut(TIM2_PICTUREHEADER *ph, unsigned int cbp)
{
    int i;
    sceGsLoadImage li;
    u_long128 *pClut;
    int cpsm;

    if (ph->ClutType == TIM2_NONE)
    {
        return 1;
    }
    else if ((ph->ClutType & 0x3F) == TIM2_RGB16)
    {
        cpsm = SCE_GS_PSMCT16;
    }
    else if ((ph->ClutType & 0x3F) == TIM2_RGB24)
    {
        cpsm = SCE_GS_PSMCT24;
    }
    else
    {
        cpsm = SCE_GS_PSMCT32;
    }
    ((sceGsTex0 *) &ph->GsTex0)->CPSM = cpsm;
    ((sceGsTex0 *) &ph->GsTex0)->CSM = 0;
    ((sceGsTex0 *) &ph->GsTex0)->CSA = 0;
    ((sceGsTex0 *) &ph->GsTex0)->CLD = 1;

    if (cbp == -1)
    {
        cbp = ((sceGsTex0 *) &ph->GsTex0)->CBP;
    }
    else
    {
        ((sceGsTex0 *) &ph->GsTex0)->CBP = cbp;
    }

    pClut = (u_long128 *) ((char *) ph + ph->HeaderSize + ph->ImageSize);

    switch (ph->ClutType << 8 | ph->ImageType)
    {
    case TIM2_RGB16 << 8 | TIM2_IDTEX8:
    case TIM2_RGB24 << 8 | TIM2_IDTEX8:
    case TIM2_RGB32 << 8 | TIM2_IDTEX8:
    case (TIM2_RGB16 | 0x40) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB24 | 0x40) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB32 | 0x40) << 8 | TIM2_IDTEX4:
        // the colors have the GS's order already
        Tim2LoadTexture(cpsm, cbp, 1, 16, ph->ClutColors / 16, pClut);
        break;

    case TIM2_RGB16 << 8 | TIM2_IDTEX4:
    case TIM2_RGB24 << 8 | TIM2_IDTEX4:
    case TIM2_RGB32 << 8 | TIM2_IDTEX4:
    case (TIM2_RGB16 | 0x80) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB24 | 0x80) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB32 | 0x80) << 8 | TIM2_IDTEX4:
    case (TIM2_RGB16 | 0x80) << 8 | TIM2_IDTEX8:
    case (TIM2_RGB24 | 0x80) << 8 | TIM2_IDTEX8:
    case (TIM2_RGB32 | 0x80) << 8 | TIM2_IDTEX8:
        // each 16 colors go to a block of 8 x 2
        for (i = 0; i < ph->ClutColors / 16; i++)
        {
            sceGsSetDefLoadImage(&li, cbp, 1, cpsm, (i & 1) * 8, (i >> 1) * 2, 8, 2);
            FlushCache(0);
            sceGsExecLoadImage(&li, pClut);
            sceGsSyncPath(0, 0);

            if ((ph->ClutType & 0x3F) == TIM2_RGB16)
            {
                pClut += 2;
            }
            else if ((ph->ClutType & 0x3F) == TIM2_RGB24)
            {
                pClut += 3;
            }
            else
            {
                pClut += 4;
            }
        }
        break;

    default:
        printf("Illegal clut and texture combination. ($%02X,$%02X)\n", ph->ClutType, ph->ImageType);
        return 0;
    }
    return 1;
}

/*
================
Tim2LoadTexture

Sends a rectangle of w x h texels to address tbp of the GS's memory. tbw is the width of the buffer there, in units of 64
================
*/
static void Tim2LoadTexture(int psm, u_int tbp, int tbw, int w, int h, u_long128 *pImage)
{
    sceGsLoadImage li;
    int i;
    int l;    // lines in one transfer
    int n;    // bytes in one line
    u_long128 *p;

    switch (psm)
    {
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMCT32:
        n = w * 4;
        break;
    case SCE_GS_PSMZ24:
    case SCE_GS_PSMCT24:
        n = w * 3;
        break;
    case SCE_GS_PSMZ16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMCT16:
        n = w * 2;
        break;
    case SCE_GS_PSMT8H:
    case SCE_GS_PSMT8:
        n = w;
        break;
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
    case SCE_GS_PSMT4:
        n = w / 2;
        break;
    default:
        return;
    }

    // one transfer can have at most 32,764 units of 16 bytes
    l = 32764 * 16 / n;
    for (i = 0; i < h; i += l)
    {
        p = (u_long128 *) ((char *) pImage + n * i);
        if (i + l > h)
        {
            l = h - i;
        }

        sceGsSetDefLoadImage(&li, tbp, tbw, psm, 0, i, w, l);
        FlushCache(0);
        sceGsExecLoadImage(&li, p);
        sceGsSyncPath(0, 0);
    }
    return;
}

/*
================
Tim2CalcBufWidth

Returns the width of the buffer for w texels, in units of 64. Formats of 8 and 4 bits need an even number
================
*/
static int Tim2CalcBufWidth(int psm, int w)
{
    switch (psm)
    {
    case SCE_GS_PSMT8H:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        return (w + 63) / 64;

    case SCE_GS_PSMT8:
    case SCE_GS_PSMT4:
        w = (w + 63) / 64;
        if (w & 1)
        {
            w++;
        }
        return w;
    }
    return 0;
}

/*
================
Tim2CalcBufSize

Returns the size of w x h texels in units of 256 bytes. That is right for 32-bit texels; others need less
================
*/
static int Tim2CalcBufSize(int psm, int w, int h)
{
    return w * h / 64;
}
