// drawtext.cpp -- the two fonts of the menus and the match: loading them, measuring texts and printing them

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

C3DFont *gpLargeFont = NULL;
C3DFont *gpSmallFont = NULL;
C3DFont gLargeFont;
C3DFont gSmallFont;
int G_Text_Transparency;                        // 0: opaque, 1: half, 2: a quarter
int G_Text_Sort_Adjust;
LOAD_FONT_DEF load_font_info[MAX_FONT_COUNT];   // type: 0x1000 for the large font, 0x2000 for the small one
int load_font_count;

/*
================
ProcessLoadedGameFont

The loader calls this when the bitmap of a font has arrived. Makes the font from it, in the part of the video memory that LoadGameFont was given, and
frees the file. Always returns 1
================
*/
int ProcessLoadedGameFont(ASYNC_FILE_DEF *file_info_p)
{
    LOAD_FONT_DEF *load_p = (LOAD_FONT_DEF *) file_info_p->data;

    gCurrentAllocType = LOW_MEM;

    tgtInitTextureLoad(load_p->vram);

    switch (load_p->type)
    {
    case 0x1000:
        gpLargeFont = &gLargeFont;
        gpLargeFont->Initialize(file_info_p->file, file_info_p->ptr, BMP_FILE, 24, 19, 10, 128, load_p->type);
        break;
    case 0x2000:
        gpSmallFont = &gSmallFont;
        gpSmallFont->Initialize(file_info_p->file, file_info_p->ptr, BMP_FILE, 12, 12, 21, 128, load_p->type);
        break;
    }

    MEMORY_FREE(file_info_p->mem, file_info_p->length, 201);

    return 1;
}

/*
================
LoadGameFont

Puts the bitmap of a font on the list of files to load. type: 0x1000 for the large font, 0x2000 for the small one. mem is where the file goes, vram
where the font's texture goes
================
*/
void LoadGameFont(int file, int type, int mem, int vram)
{
    PX_ASSERT(load_font_count < MAX_FONT_COUNT, 215);

    load_font_info[load_font_count].type = type;
    load_font_info[load_font_count].vram = vram;

    Async_AddToLoadList(file, NULL, mem, &load_font_info[load_font_count], ProcessLoadedGameFont, (ASYNC_FLAGS) 0);

    load_font_count++;
}

/*
================
InstallFont

Loads both fonts and waits until they are there
================
*/
void InstallFont()
{
    Async_InitList();
    InitFileInfoCounters();

    LoadGameFont(FILE_FRONT_SPRITES_MAINFONT_BMP, 0x1000, HIGH_MEM, VRAM1_MEM);
    LoadGameFont(FILE_FRONT_SPRITES_HELPFONT_BMP, 0x2000, HIGH_MEM, VRAM1_MEM);

    Async_InitLoad();
    Async_BlockDataLoad();
}

/*
================
PrintString

Prints a text in the large font (size_flag 1) or the small one (0). brightness is a grey of 0 to 255, or an RGB colour with its sign changed; with 0
nothing can be seen. Underscores become spaces, in the caller's text, too
================
*/
void PrintString(int x, int y, int brightness, int size_flag, char *string_ptr)
{
    int r;
    int g;
    int b;
    int alpha;
    int color;

    if (brightness >= 0)
    {
        r = g = b = brightness;
    }
    else
    {
        brightness = -brightness;
        r = brightness >> 16;
        g = brightness >> 8;
        b = brightness;
        r &= 0xFF;
        g &= 0xFF;
        b &= 0xFF;
    }

    switch (G_Text_Transparency)
    {
    case 0:
        alpha = 255;
        break;
    case 1:
        alpha = 128;
        break;
    case 2:
        alpha = 64;
        break;
    default:
        alpha = 255;
        break;
    }

    if (brightness == 0)
    {
        alpha = 0;
    }

    color = (g << 8) | r | (b << 16) | (alpha << 24);

    {
        int i;
        int length;

        length = strlen(string_ptr);

        for (i = 0; i < length; i++)
        {
            if (string_ptr[i] == '_')
            {
                string_ptr[i] = ' ';
            }
        }
    }

    if (size_flag == 1)
    {
        gpLargeFont->Draw2DText(x, y, color, string_ptr, 1.0f, 1.0f, 0);
    }

    if (size_flag == 0)
    {
        ASSERT_M(gpSmallFont, 367);
        gpSmallFont->Draw2DText(x, y, color, string_ptr, 1.0f, 1.0f, 0);
    }
}

/*
================
PrintStringCentered

Prints a text of one or more lines, each with its middle at x. The text must be writable: the end of a line becomes a 0 while the line is printed
================
*/
void PrintStringCentered(int x, int y, int brightness, int size_flag, char *string_ptr)
{
    int pix_len;
    int x2;
    int flag;
    char *p;

    do
    {
        flag = 0;
        p = string_ptr;

        // BUG: p is dereferenced before it is tested for NULL
        if (*p == '\0' || !p)
        {
            return;
        }

        while (*p && *p != '\n')
        {
            p++;
        }
        if (*p == '\n')
        {
            flag = 1;
            *p = '\0';
        }

        if (size_flag & 1)
        {
            pix_len = GetPixelLengthLarge(string_ptr);
        }
        else
        {
            pix_len = GetPixelLength(string_ptr);
        }

        x2 = x - pix_len / 2;
        PrintString(x2, y, brightness, size_flag, string_ptr);

        if (size_flag & 1)
        {
            y += 19;
        }
        else
        {
            y += 12;
        }
        if (flag)
        {
            *p = '\n';
        }
        string_ptr = p + 1;
    }
    while (flag);
}

/*
================
PrintStringScaled

PrintString for a text that is drawn larger or smaller
================
*/
void PrintStringScaled(int x, int y, int brightness, int size_flag, char *string_ptr, float xscale, float yscale)
{
    int r;
    int g;
    int b;
    int alpha;
    int color;

    if (brightness >= 0)
    {
        r = g = b = brightness;
    }
    else
    {
        brightness = -brightness;
        r = brightness >> 16;
        g = brightness >> 8;
        b = brightness;
        r &= 0xFF;
        g &= 0xFF;
        b &= 0xFF;
    }

    switch (G_Text_Transparency)
    {
    case 0:
        alpha = 255;
        break;
    case 1:
        alpha = 128;
        break;
    case 2:
        alpha = 64;
        break;
    default:
        alpha = 255;
        break;
    }

    if (brightness == 0)
    {
        alpha = 0;
    }

    color = (g << 8) | r | (b << 16) | (alpha << 24);

    {
        int i;
        int length;

        length = strlen(string_ptr);

        for (i = 0; i < length; i++)
        {
            if (string_ptr[i] == '_')
            {
                string_ptr[i] = ' ';
            }
        }
    }

    if (size_flag == 1)
    {
        gpLargeFont->Draw2DText(x, y, color, string_ptr, xscale, yscale, 0);
    }

    if (size_flag == 0)
    {
        gpSmallFont->Draw2DText(x, y, color, string_ptr, xscale, yscale, 0);
    }
}

/*
================
PrintStringCenteredScaled

PrintStringCentered for a text that is drawn larger or smaller
================
*/
void PrintStringCenteredScaled(int x, int y, int brightness, int size_flag, char *string_ptr, float xscale, float yscale)
{
    int pix_len;
    int x2;
    int flag;
    char *p;

    do
    {
        flag = 0;
        p = string_ptr;

        // BUG: p is dereferenced before it is tested for NULL
        if (*p == '\0' || !p)
        {
            return;
        }

        while (*p && *p != '\n')
        {
            p++;
        }
        if (*p == '\n')
        {
            flag = 1;
            *p = '\0';
        }

        if (size_flag & 1)
        {
            pix_len = GetPixelLengthLarge(string_ptr);
        }
        else
        {
            pix_len = GetPixelLength(string_ptr);
        }

        pix_len = (int) (pix_len * xscale);
        x2 = x - pix_len / 2;

        PrintStringScaled(x2, y, brightness, size_flag, string_ptr, xscale, yscale);

        if (size_flag & 1)
        {
            y += 19;
        }
        else
        {
            y += 12;
        }
        // BUG: this scales the place of the line on the screen, not only the step to the next one
        y = (int) (y * yscale);

        if (flag)
        {
            *p = '\n';
        }
        string_ptr = p + 1;
    }
    while (flag);
}

/*
================
GetPixelLengthLarge

Returns the width of a text in the large font. 0 without a text, or before the font is loaded
================
*/
int GetPixelLengthLarge(char *str_p)
{
    int len;
    int nc;

    if (!gpLargeFont)
    {
        return 0;
    }
    if (!str_p)
    {
        return 0;
    }

    len = 0;
    while (*str_p)
    {
        nc = TransLargeInc((unsigned char **) &str_p);

        // font_large has 127 for a space
        if (nc == 127)
        {
            len += 12;
        }
        else
        {
            if (gpLargeFont)
            {
                len += gpLargeFont->GetFontWidth((char) nc);
                len += 2;
            }
        }
    }

    return (int) (len * gpLargeFont->GetFontScaleX());
}

/*
================
GetPixelLength

Returns the width of a text in the small font. 0 without a text, or before the font is loaded
================
*/
int GetPixelLength(char *str_p)
{
    int len;
    int nc;
    int c;

    if (!gpSmallFont)
    {
        return 0;
    }
    if (!str_p)
    {
        return 0;
    }

    len = 0;
    while (*str_p)
    {
        c = *str_p;
        nc = TransSmall(c);

        // font_small has 127 for a space
        if (nc == 127)
        {
            len += 4;
        }
        else
        {
            len += gpSmallFont->GetFontWidth((char) nc);
            len += 2;
        }

        str_p++;
    }
    return (int) (len * gpSmallFont->GetFontScaleX());
}

/*
================
CalTextScaleX

Returns the scale that makes a text fit into iMaxWidth, for the xscale of PrintStringScaled. 1.0 when it fits already. iFontType: 1 for the large font
================
*/
float CalTextScaleX(char *pStr, int iFontType, int iMaxWidth)
{
    int iPixelLen;
    float fXScale = 1.0f;

    if (iFontType == 1)
    {
        iPixelLen = GetPixelLengthLarge(pStr);
    }
    else
    {
        iPixelLen = GetPixelLength(pStr);
    }

    if (iPixelLen == 0)
    {
        return fXScale;
    }

    if (iPixelLen < iMaxWidth)
    {
        return fXScale;
    }
    else
    {
        fXScale = (float) iMaxWidth / iPixelLen;
        return fXScale;
    }
}

/*
================
tgtRenderText

Draws the texts that were printed in this frame. PrintString only collects them
================
*/
void tgtRenderText()
{
    int str_num = gpLargeFont->GetStrNum();

    if (str_num > 0)
    {
        gpLargeFont->RenderTextInBuf();
    }

    str_num = gpSmallFont->GetStrNum();

    if (str_num > 0)
    {
        gpSmallFont->RenderTextInBuf();
    }
}

/*
================
tgtResetText

Forgets the texts that were printed so far
================
*/
void tgtResetText()
{
    gpLargeFont->ResetTextBuf();
    gpSmallFont->ResetTextBuf();
}
