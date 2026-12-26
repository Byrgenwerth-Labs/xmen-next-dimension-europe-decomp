// FileIODrv.cpp -- loads files from the disc or from the development system's hard disc; most of them lie in one archive, GAMEDATA.WAD

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "wad.h"

int Use_CD_f = 0;
int Use_HD_f = 0;
int wadding_f = 0;
CD_LOAD_DEF cd_load_info = { 0 };
int gFileSize;
WAD_DEF *wad_file_ptr;
WAD_HDR *wad_hdr_ptr;
FILEDETAILS wad_file_info;
sceCdRMode CDmode;
int HD_file_id;
int HD_file_length;
int gNumFilesAllocated;
char *gFileBases[MAX_FILES_LOADED_HIGH];

/*
================
CD_Initialise

Starts the disc drive; from now on files come from the disc. With flag the file system of the second processor is reset, too
================
*/
void CD_Initialise(int flag)
{
    int result = 0;     // never read

    CDmode.trycount = 20;
    CDmode.spindlctrl = SCECdSpinStm;
    CDmode.datapattern = SCECdSecS2048;

    sceCdInit(SCECdINIT);

    // guess: a DVD would need another value here
    sceCdMmode(SCECdCD);

    if (flag)
    {
        sceFsReset();
    }

    Use_CD_f = 1;
}

/*
================
CreateFileName

Writes the name of a file for sceOpen or sceCdSearchFile. On the disc FILE_HEADER puts "cdrom0:" in front and FILE_TAIL the version ";1" behind.
On the development system it is always "host0:." and the name
================
*/
void CreateFileName(char *buffer, int id, int flag)
{
    if (Use_CD_f && Use_HD_f == 0)
    {
        if (flag & FILE_HEADER)
        {
            strcpy(buffer, "cdrom0:");
            strcat(buffer, hd_file_names[id]);
        }
        else
        {
            strcpy(buffer, hd_file_names[id]);
        }

        if (flag & FILE_TAIL)
        {
            strcat(buffer, ";1");
        }
    }
    else
    {
        strcpy(buffer, "host0:");
        strcat(buffer, ".");
        strcat(buffer, hd_file_names[id]);
    }
}

/*
================
Init_WAD_Table

Loads the directory of the archive GAMEDATA.WAD into memory that is never freed. From now on every file with a higher number than the archive
comes from it
================
*/
void Init_WAD_Table()
{
    int size;

    wadding_f = 1;
    wad_hdr_ptr = (WAD_HDR *) Memory_CurrentBlock(PROTECTED_LOW_MEM);
    BlockedLoadFile(FILE_GAMEDATA_WAD, (char *) wad_hdr_ptr);

    if (strncmp(wad_hdr_ptr->id, "PWF ", 4))
    {
        if (G_Message_Level > 0)
        {
            printf("Incorrect ID found in WAD file !!!\n");
        }
    }
    else
    {
        if (wad_hdr_ptr->version != 1)
        {
            if (G_Message_Level > 0)
            {
                printf("Unsupported WAD version !!!\n");
            }
        }
    }

    wad_file_ptr = &wad_hdr_ptr->data;
    size = wad_hdr_ptr->count * sizeof(WAD_DEF) + WAD_HEADER_SIZE;
    wad_hdr_ptr = (WAD_HDR *) MEMORY_ALLOC(PROTECTED_LOW_MEM, size, 337);

    if (size > WAD_DIR_SIZE)
    {
        printf("WAD directory buffer needs to be larger than %d bytes!!\n", size);
        ASSERT_M(1==0, 346);
    }
}

/*
================
GetCDFileSize

Finds a file on the disc, in the archive when it has one of its numbers, and notes its place for StartAsyncCDLoad. Returns its size in bytes; for
the archive itself that of its directory
================
*/
int GetCDFileSize(int index)
{
    char name_buff[128];
    char pbuff[256];
    FILEDETAILS fp;
    sceCdlFILE old_fp;
    sceCdlLOCCD pos;        // never used

    if (wadding_f && index > FILE_GAMEDATA_WAD)
    {
        sprintf(pbuff, "File %d, %s\n", index, hd_file_names[index]);
        if (G_Message_Level >= 3)
        {
            printf(pbuff);
        }

        fp = wad_file_info;
    }
    else
    {
        CreateFileName(name_buff, FILE_GAMEDATA_WAD, FILE_TAIL);
        if (G_Message_Level >= 3)
        {
            printf("Loading %s\n", name_buff);
        }

        if (!sceCdSearchFile(&old_fp, name_buff))
        {
            printf("Error finding %s\n", name_buff);
            ASSERT_M(1 == 0, 697);
        }

        fp.pos = old_fp.lsn;
        fp.size = old_fp.size;
    }

    printf("found - ");

    if (wadding_f && index > FILE_GAMEDATA_WAD)
    {
        index -= FILE_GAMEDATA_WAD + 1;

        fp.size = wad_file_ptr[index].length;
        fp.pos += wad_file_ptr[index].offset >> 11;
    }
    else
    {
        if (index == FILE_GAMEDATA_WAD)
        {
            // Remember where the archive lies, and load only its directory
            wad_file_info = fp;

            fp.size = WAD_DIR_SIZE;
        }
    }

    cd_load_info.sector = fp.pos;
    cd_load_info.length = (fp.size + 2047) >> 11;

    return fp.size;
}

/*
================
StartAsyncCDLoad

Starts to load the file that GetCDFileSize has found. AsyncProcessLoad does the work
================
*/
void StartAsyncCDLoad(char *buff)
{
    if ((int) buff & 0x3F)
    {
        if (G_Message_Level > 0)
        {
            printf("Load buffer must be 64 byte aligned !!!!!\n");
        }
    }

    cd_load_info.buffer = buff;
    cd_load_info.state = CD_SEEK_STATE;
}

/*
================
AsyncProcessLoad

Does the next step of loading from the disc: seek, wait, read, wait. After an error it begins again. Returns 1 as long as the file isn't there,
then 0
================
*/
int AsyncProcessLoad()
{
    int val;
    int flag = 1;

    switch (cd_load_info.state)
    {
    case CD_NULL_STATE:
        flag = 0;
        break;
    case CD_SEEK_STATE:
        val = sceCdSeek(cd_load_info.sector);
        if (val > 0)
        {
            cd_load_info.state = CD_WAIT_1_STATE;
        }
        break;
    case CD_WAIT_1_STATE:
        val = sceCdSync(1);
        if (val == 0)
        {
            val = sceCdGetError();
            if (val == 0)
            {
                cd_load_info.state = CD_READ_STATE;
            }
            else
            {
                cd_load_info.state = CD_SEEK_STATE;
            }
        }
        break;
    case CD_READ_STATE:
        val = sceCdRead(cd_load_info.sector, cd_load_info.length, cd_load_info.buffer, &CDmode);
        if (val > 0)
        {
            cd_load_info.state = CD_WAIT_2_STATE;
        }
        break;
    case CD_WAIT_2_STATE:
        val = sceCdSync(1);
        if (val == 0)
        {
            val = sceCdGetError();
            if (val == 0)
            {
                cd_load_info.state = CD_NULL_STATE;
            }
            else
            {
                cd_load_info.state = CD_SEEK_STATE;
            }
        }
        break;
    }

    return flag;
}

/*
================
GetHDFileSize

Opens a file of the development system, and in the archive goes to its place, for StartAsyncHDLoad. Returns its size in bytes, as GetCDFileSize
================
*/
int GetHDFileSize(int index)
{
    char name_buff[128];
    char pbuff[256];

    if (wadding_f && index > FILE_GAMEDATA_WAD)
    {
        CreateFileName(name_buff, FILE_GAMEDATA_WAD, FILE_HEADER | FILE_TAIL);
        sprintf(pbuff, "File %d, %s\n", index, name_buff);
        if (G_Message_Level >= 3)
        {
            printf(pbuff);
        }
    }
    else
    {
        CreateFileName(name_buff, index, FILE_HEADER | FILE_TAIL);
        if (G_Message_Level >= 3)
        {
            printf("Loading %s\n", name_buff);
        }
    }

    HD_file_id = sceOpen(name_buff, SCE_RDONLY);

    if (HD_file_id < 0)
    {
        if (wadding_f && index > FILE_GAMEDATA_WAD)
        {
            if (G_Message_Level > 0)
            {
                // BUG: the d of %d is missing, so the number isn't printed
                printf("Err: Can't find WAD file %\n", index);
            }
        }
        else
        {
            if (G_Message_Level > 0)
            {
                printf("Err: Can't find %s\n", name_buff);
            }
        }

        ASSERT_M(1 == 0, 1039);
    }

    if (wadding_f && index > FILE_GAMEDATA_WAD)
    {
        index -= FILE_GAMEDATA_WAD + 1;

        HD_file_length = wad_file_ptr[index].length;

        sceLseek(HD_file_id, wad_file_ptr[index].offset, SCE_SEEK_SET);
    }
    else
    {
        if (index == FILE_GAMEDATA_WAD)
        {
            HD_file_length = WAD_DIR_SIZE;
        }
        else
        {
            HD_file_length = sceLseek(HD_file_id, 0, SCE_SEEK_END);
        }

        sceLseek(HD_file_id, 0, SCE_SEEK_SET);
    }

    return HD_file_length;
}

/*
================
StartAsyncHDLoad

Reads the file that GetHDFileSize has opened, closes it and fills the last sector with 0xFF. It is loaded on return. Has no return value, though the
type says int
================
*/
int StartAsyncHDLoad(char *buff)
{
    int load_len;
    int true_len;

    if ((int) buff & 0x3F)
    {
        if (G_Message_Level > 0)
        {
            printf("Load buffer must be 64 byte aligned !!!!!\n");
        }
    }

    // The length in whole sectors of a disc
    true_len = (HD_file_length + 2047) / 2048;
    true_len *= 2048;

    load_len = sceRead(HD_file_id, buff, HD_file_length);
    if (load_len != HD_file_length)
    {
        if (G_Message_Level > 0)
        {
            printf("Error loading file data\n");
        }
    }

    sceClose(HD_file_id);

    memset(buff + HD_file_length, 0xFF, true_len - HD_file_length);
}

/*
================
GetAsyncFileSize

Finds a file and prepares it for StartAsyncLoadFile. Returns its size in bytes
================
*/
int GetAsyncFileSize(int index)
{
    int ret;

    if (Use_CD_f && Use_HD_f == 0)
    {
        ret = GetCDFileSize(index);
    }
    else
    {
        ret = GetHDFileSize(index);
    }

    return ret;
}

/*
================
StartAsyncLoadFile

Starts to load the file that GetAsyncFileSize has found. buff needs room for whole sectors of 2048 bytes
================
*/
void StartAsyncLoadFile(char *buff)
{
    if (Use_CD_f && Use_HD_f == 0)
    {
        StartAsyncCDLoad(buff);
    }
    else
    {
        StartAsyncHDLoad(buff);
    }
}

/*
================
AsyncLoadStatus

Has to be called again and again while a file loads. Returns 1 as long as it isn't through, then 0
================
*/
int AsyncLoadStatus()
{
    int flag;

    if (Use_CD_f && Use_HD_f == 0)
    {
        flag = AsyncProcessLoad();
    }
    else
    {
        flag = 0;
    }

    return flag;
}

/*
================
BlockedLoadFile

Loads a file and waits until it is there. Returns its size in bytes
================
*/
int BlockedLoadFile(int index, char *buff)
{
    int ret;
    int err;

    do
    {
        ret = GetAsyncFileSize(index);
        StartAsyncLoadFile(buff);

        while ((err = AsyncLoadStatus()) > 0)
        {
        }
    }
    while (err == -1);

    return ret;
}

/*
================
LoadSubWadFile

Loads a file and waits until it is there. Returns its size in bytes
================
*/
int LoadSubWadFile(int index, char *buff)
{
    int ret = BlockedLoadFile(index, buff);

    return ret;
}

/*
================
LoadSubWadFileHIGH

Loads a file into high memory and writes its place to *ptr. Returns its size in bytes. FreeFile gives the memory back
================
*/
int LoadSubWadFileHIGH(int index, char **ptr)
{
    int ret;        // never used

    *ptr = (char *) AllocateFile(index);

    return gFileSize;
}

/*
================
GetWadFileCount

Returns the number of files in a loaded archive
================
*/
int GetWadFileCount(char *ptr)
{
    WAD_HDR *wad_ptr = (WAD_HDR *) ptr;

    if (strncmp(wad_ptr->id, "PWF ", 4))
    {
        if (G_Message_Level > 0)
        {
            printf("Incorrect ID found in WAD file !!!\n");
        }

        ASSERT_M(1 == 0, 1361);
    }
    else
    {
        if (wad_ptr->version != 1)
        {
            if (G_Message_Level > 0)
            {
                printf("Unsupported WAD version !!!\n");
            }
        }
    }

    return wad_ptr->count;
}

/*
================
GetWadFileInformation

Writes the place and the length of a file in a loaded archive to *file_ptr and *file_length
================
*/
void GetWadFileInformation(char *ptr, int file, char **file_ptr, int *file_length)
{
    WAD_HDR *wad_ptr = (WAD_HDR *) ptr;
    WAD_DEF *wad_def;

    wad_def = &wad_ptr->data;
    *file_ptr = (char *) (wad_def[file].offset + (int) ptr);
    *file_length = wad_def[file].length;
}

/*
================
AllocateFile

Loads a file into the free part of low memory and copies it to high memory. Returns the copy; its size is in gFileSize. FreeFile gives back the last
one
================
*/
void *AllocateFile(int file)
{
    void *p1;
    void *p2;
    int size;

    ASSERT_M(gNumFilesAllocated<MAX_FILES_LOADED_HIGH-1, 1567);

    // Nothing is reserved for the first copy: it only has to stay until the second is made
    p1 = Memory_CurrentBlock(LOW_MEM);
    size = BlockedLoadFile(file, (char *) p1);
    gFileSize = size;

    gFileBases[gNumFilesAllocated] = Memory_CurrentBlock(HIGH_MEM);

    // 0x20 makes it a temporary block
    p2 = MEMORY_ALLOC(HIGH_MEM | 0x20, size, 1572);

    // Copied from the end, so that the two may overlap
    {
        int i;
        char *chp1;
        char *chp2;

        chp1 = (char *) p1;
        chp2 = (char *) p2;
        chp1 += size;
        chp2 += size;

        for (i = 0; i < size; i++)
        {
            *--chp2 = *--chp1;
        }
    }

    gNumFilesAllocated++;

    return p2;
}

/*
================
FreeFile

Gives back the memory of the last file that AllocateFile loaded
================
*/
void FreeFile()
{
    int len;

    gNumFilesAllocated--;

    len = gFileBases[gNumFilesAllocated] - Memory_CurrentBlock(HIGH_MEM);
    MEMORY_FREE(HIGH_MEM | 0x20, len, 1604);
}
