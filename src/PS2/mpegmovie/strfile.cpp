// strfile.cpp -- the film's file, on the disc or on the development PC (from Sony's sample film player)

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
strFileOpen

Opens a file. Without a device in front of its name it is on the PC. A name on the disc is changed in place to capitals and backslashes.
Returns 0 if it can't be opened
================
*/
int strFileOpen(StrFile *file, char *filename)
{
    char *body;
    char fn[256];
    char devname[64];

    body = index(filename, ':');

    if (body)
    {
        int dlen;

        // the device's name stands in front of the colon
        dlen = body - filename;
        strncpy(devname, filename, dlen);
        devname[dlen] = 0;

        body += 1;

        if (strcmp(devname, "cdrom0") == 0)
        {
            int i;
            int len;
            char *tail;

            len = strlen(body);

            file->isOnCD = 1;

            for (i = 0; i < len; i++)
            {
                if (body[i] == '/')
                {
                    body[i] = '\\';
                }
                body[i] = toupper(body[i]);
            }

            tail = index(filename, ';') ? (char *) "" : (char *) ";1";
            sprintf(fn, "%s%s", body, tail);
        }
        else
        {
            file->isOnCD = 0;
            sprintf(fn, "%s:%s", devname, body);
        }
    }
    else
    {
        strcpy(devname, "host0");
        file->isOnCD = 0;
        sprintf(fn, "%s:.%s", devname, filename);
    }

    printf("file: %s\n", fn);

    if (file->isOnCD)
    {
        sceCdRMode mode;

        // the stream's buffer on the I/O processor, on an address that is a multiple of 16
        file->iopBuf = (u_char *) sceSifAllocIopHeap(80 * 2048 + 16);
        sceCdStInit(80, 5, ((u_int) file->iopBuf + 15) / 16 * 16);

        if (!sceCdSearchFile(&file->fp, fn))
        {
            printf("Cannot open '%s'(sceCdSearchFile)\n", fn);
            return 0;
        }
        file->size = file->fp.size;
        mode.trycount = 0;
        mode.spindlctrl = SCECdSpinNom;
        mode.datapattern = 0;
        sceCdStStart(file->fp.lsn, &mode);
    }
    else
    {
        file->fd = sceOpen(fn, SCE_RDONLY);
        if (file->fd < 0)
        {
            printf("Cannot open '%s'(sceOpen)\n", fn);
            return 0;
        }
        file->size = sceLseek(file->fd, 0, SCE_SEEK_END);
        if (file->size < 0)
        {
            printf("sceLseek() fails (%s): %d\n", fn, file->size);
            sceClose(file->fd);
            return 0;
        }
        if (sceLseek(file->fd, 0, SCE_SEEK_SET) < 0)
        {
            printf("sceLseek() fails (%s)\n", fn);
            sceClose(file->fd);
            return 0;
        }
    }

    return 1;
}

/*
================
strFileClose

Closes it
================
*/
int strFileClose(StrFile *file)
{
    if (file->isOnCD)
    {
        sceCdStStop();
        sceSifFreeIopHeap(file->iopBuf);
    }
    else
    {
        sceClose(file->fd);
    }

    return 1;
}

/*
================
strFileRead

Reads the next bytes of it, and returns how many came. From the disc come whole sectors only
================
*/
int strFileRead(StrFile *file, void *buff, int size)
{
    int count;

    if (file->isOnCD)
    {
        u_int err;

        count = sceCdStRead(size >> 11, (u_int *) buff, STMBLK, &err);
        count <<= 11;
    }
    else
    {
        count = sceRead(file->fd, buff, size);
    }

    return count;
}
