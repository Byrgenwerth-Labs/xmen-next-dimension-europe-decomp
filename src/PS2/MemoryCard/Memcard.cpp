// Memcard.cpp -- the saved game on the memory card. fe_mcutil.cpp asks for a load or a save (MC_InitiateLoad, MC_InitiateSave) and calls MC_Control
// in each frame. The functions that work on the card do a small piece in each call, because Sony's library works in the background: 0 means that they
// have to be called again, 1 that all went well, and -1 that it went wrong. process_result says what the matter is

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../Paradox/PxDebug.h"
#include "sixty.h"
#include "wad.h"

// process_result, how a task has ended
#define RESULT_OK 0                     // our name
#define RESULT_NO_CARD 1                // our name
#define RESULT_ERROR 2                  // our name
#define RESULT_NEW_CARD 3               // our name; another card than before
#define RESULT_NO_FORMAT 4              // our name
#define RESULT_NO_FILE 5                // our name
#define RESULT_NO_PATH 6                // our name
#define RESULT_CARD_FULL 7              // our name
#define RESULT_NO_FOLDER 9              // our name; there is no saved game on the card

static void MC_ProcessTask();
static unsigned int CalcChecksum(void *ptr, int length);
static int ValidateGameCheckSum(MEMFILEFORMAT *pGameFile);
static void SetSJISGameName(unsigned short *sjisName, char *asciiName);

// The folder of the saved game, and the file in it, for each country. Only the second one is ever used: currCountry is 1, and nothing changes it
char *countryGameNames[5] = { "BASLUS-20279XMEN03", "BESLES-50898XMEN03", "BESLES-50900XMEN03", "BESLES-50899XMEN03", "BESLES-02866XMEN03" };
char *countryGamePaths[5] = { "/BASLUS-20279XMEN03", "/BESLES-50898XMEN03", "/BESLES-50900XMEN03", "/BESLES-50899XMEN03",
        "/BESLES-02866XMEN03" };
int unknown_0026C3DC = 1;               // our name; nobody reads it
int currCountry = 1;
MEMFILEFORMAT mcSaveFile = { { { 'P', 'X' }, "", { 0 } }, { 0, "" } };
char mcAccessEnabled_f = 0;
int reqSpace = 140;                     // in KB
static int process_task = TASK_IDLE;
static int process_command = 0;
static int process_result = RESULT_OK;
static volatile char process_busy_f = 0;               // volatile: MC_Control reads it with lbu, sll, sra, where a plain char gives lb
static int first_result = RESULT_NO_CARD;              // our name: see func_001BB058
sMCMessage gMCmsg;
MEMFILEFORMAT mcLoadFile;

/*
================
MC_Control

Goes on with what MC_InitiateLoad or MC_InitiateSave began; it is called once a frame. A step starts a task, MC_ProcessTask works at it in the next
frames and turns the number of the step to its negative, and then the result of the task decides on the next step or on the end. Returns whether a
task is under way: when it isn't and gMCmsg.process is MC_LOADED or above, everything is over.

A game that was saved is read again and compared with its checksum, up to three times
================
*/
int MC_Control()
{
    static int delayCount = 0;
    static int retryCount = 0;
    static int save_check_count = 0;
    static int fileIdx = 0;                     // unused, but the program has it
    int spaceAvail;
    int valid_f;

    if (delayCount)
    {
        delayCount--;
        return process_busy_f;
    }

    if (process_busy_f)
    {
        MC_ProcessTask();
        return process_busy_f;
    }

    if (mcAccessEnabled_f == 0)
    {
        return process_busy_f;
    }

    if (gMCmsg.process < MC_LOADED)
    {
        switch (gMCmsg.process)
        {
        case MC_STEP_ACCEPT:
            process_task = TASK_ACCEPT;
            delayCount = 0;
            process_busy_f = 1;
            retryCount = 4;

            break;
        case -MC_STEP_ACCEPT:
            if ((process_result == RESULT_ERROR || process_result == RESULT_NO_CARD) && retryCount > 0)
            {
                gMCmsg.process = MC_STEP_ACCEPT;
                process_task = TASK_ACCEPT;
                delayCount = 0;
                process_busy_f = 1;

                retryCount--;
            }
            else
            {
                if (gMCmsg.format_f)
                {
                    // The player has agreed to format the card
                    ASSERT_M(gMCmsg.opcode != MEMOP_Load, 352);

                    switch (process_result)
                    {
                    case RESULT_NO_FORMAT:
                        gMCmsg.process = MC_STEP_FORMAT;
                        break;
                    case RESULT_NO_CARD:
                        gMCmsg.process = MC_FAILED;
                        break;
                    default:
                        gMCmsg.process = MC_CARD_CHANGED;
                        break;
                    }
                }
                else
                {
                    if (gMCmsg.overwrite_f)
                    {
                        // The player has agreed to overwrite the saved game
                        ASSERT_M(gMCmsg.opcode != MEMOP_Load, 373);

                        switch (process_result)
                        {
                        case RESULT_OK:
                            gMCmsg.process = MC_STEP_SAVE;
                            save_check_count = 3;
                            break;
                        case RESULT_NO_CARD:
                            gMCmsg.process = MC_FAILED;
                            break;
                        case RESULT_NEW_CARD:
                            gMCmsg.process = MC_CARD_CHANGED;
                            break;
                        default:
                            gMCmsg.process = MC_CARD_CHANGED;
                            break;
                        }
                    }
                    else
                    {
                        switch (process_result)
                        {
                        case RESULT_OK:
                        case RESULT_NEW_CARD:
                            gMCmsg.process = MC_STEP_READ;
                            save_check_count = 0;
                            break;
                        case RESULT_ERROR:
                            gMCmsg.process = MC_BAD_CARD;
                            break;
                        case RESULT_NO_CARD:
                            gMCmsg.process = MC_NO_CARD;
                            if (func_001BB0C8())
                            {
                                gMCmsg.process = MC_FAILED;
                            }
                            break;
                        case RESULT_NO_FORMAT:
                            if (gMCmsg.opcode == MEMOP_Save)
                            {
                                gMCmsg.process = MC_ASK_FORMAT;
                            }
                            else
                            {
                                gMCmsg.process = MC_UNFORMATTED;
                            }
                            break;
                        }
                    }
                }
            }

            break;
        case MC_STEP_FORMAT:
            process_task = TASK_FORMAT;
            delayCount = 0;
            process_busy_f = 1;

            break;
        case -MC_STEP_FORMAT:
            switch (process_result)
            {
            case RESULT_OK:
                gMCmsg.process = MC_STEP_CREATE;
                break;
            case RESULT_NO_CARD:
                gMCmsg.process = MC_FAILED;
                break;
            case RESULT_ERROR:
                gMCmsg.process = MC_BAD_CARD;
                break;
            }

            break;
        case MC_STEP_CREATE:
            process_task = TASK_CREATEFILE;
            delayCount = 0;
            process_busy_f = 1;

            break;
        case -MC_STEP_CREATE:
            switch (process_result)
            {
            case RESULT_OK:
                gMCmsg.process = MC_STEP_SAVE;
                save_check_count = 3;
                break;
            case RESULT_NO_CARD:
            case RESULT_ERROR:
            case RESULT_NO_FORMAT:
            case RESULT_NO_PATH:
            case RESULT_CARD_FULL:
            default:
                gMCmsg.process = MC_FAILED;
            }

            break;
        case MC_STEP_SAVE:
            // cbSave enters what is to be saved
            if (gMCmsg.pDataRtn)
            {
                gMCmsg.pDataRtn(mcSaveFile.data.info, gMCmsg.pPassalong);
            }

            mcSaveFile.data.checksum = 0;

            mcSaveFile.data.checksum = CalcChecksum(&mcSaveFile, sizeof(mcSaveFile));

            process_task = TASK_SAVEFILE;
            delayCount = 0;
            process_busy_f = 1;

            break;
        case -MC_STEP_SAVE:
            switch (process_result)
            {
            case RESULT_OK:
                if (save_check_count == 0)
                {
                    gMCmsg.process = MC_SAVED;
                }
                else
                {
                    gMCmsg.process = MC_STEP_READ;
                }
                break;
            case RESULT_NO_CARD:
            case RESULT_ERROR:
            case RESULT_NEW_CARD:
            case RESULT_NO_FILE:
                gMCmsg.process = MC_FAILED;
                break;
            }

            break;
        case MC_STEP_READ:
            process_task = TASK_READFILE;
            delayCount = 0;
            process_busy_f = 1;
            retryCount = 3;

            break;
        case -MC_STEP_READ:
            if (process_result == RESULT_ERROR && retryCount > 0)
            {
                gMCmsg.process = MC_STEP_READ;
                process_task = TASK_READFILE;
                delayCount = 0;
                process_busy_f = 1;

                retryCount--;
            }
            else
            {
                if (process_result == RESULT_OK)
                {
                    valid_f = ValidateGameCheckSum(&mcLoadFile);

                    if (valid_f)
                    {
                        if (save_check_count > 0)
                        {
                            // The game that was just saved is right
                            gMCmsg.process = -MC_STEP_SAVE;

                            save_check_count = 0;
                        }
                        else
                        {
                            memcpy(&mcSaveFile, &mcLoadFile, sizeof(mcSaveFile));

                            if (gMCmsg.pDataRtn)
                            {
                                gMCmsg.pDataRtn(mcSaveFile.data.info, gMCmsg.pPassalong);
                            }

                            switch (gMCmsg.opcode)
                            {
                            case MEMOP_Save:
                                gMCmsg.process = MC_ASK_OVERWRITE;
                                break;
                            case MEMOP_Load:
                                gMCmsg.process = MC_LOADED;
                                break;
                            case 3:             // nothing asks for this one in the release
                                gMCmsg.process = MC_LOADED;
                                break;
                            }
                        }
                    }
                    else
                    {
                        if (save_check_count - 1 > 0)
                        {
                            save_check_count--;
                            gMCmsg.process = MC_STEP_SAVE;
                        }
                        else
                        {
                            save_check_count = 0;
                            gMCmsg.process = MC_FAILED;
                        }
                    }
                }
                else
                {
                    if (process_result == RESULT_NO_FOLDER)
                    {
                        switch (gMCmsg.opcode)
                        {
                        case MEMOP_Load:
                            gMCmsg.process = MC_NO_GAME;
                            break;
                        case MEMOP_Save:
                            // The first game on this card
                            spaceAvail = MC_CardSpaceAvailable();

                            switch (process_result)
                            {
                            case RESULT_OK:
                                if (spaceAvail < reqSpace)
                                {
                                    gMCmsg.process = MC_NO_SPACE;
                                }
                                else
                                {
                                    gMCmsg.process = MC_STEP_CREATE;
                                }
                                break;
                            case RESULT_NEW_CARD:
                            case RESULT_NO_FORMAT:
                                gMCmsg.process = MC_CARD_CHANGED;
                                break;
                            case RESULT_NO_CARD:
                                gMCmsg.process = MC_FAILED;
                                break;
                            }

                            break;
                        case 3:
                            gMCmsg.process = MC_LOAD_FAILED;
                            break;
                        }
                    }
                    else if (process_result == RESULT_NO_FILE)
                    {
                        switch (gMCmsg.opcode)
                        {
                        case MEMOP_Load:
                            gMCmsg.process = MC_LOAD_FAILED;
                            break;
                        case MEMOP_Save:
                            spaceAvail = MC_CardSpaceAvailable();

                            switch (process_result)
                            {
                            case RESULT_OK:
                                if (spaceAvail < reqSpace)
                                {
                                    gMCmsg.process = MC_NO_SPACE;
                                }
                                else
                                {
                                    gMCmsg.process = MC_STEP_CREATE;
                                }
                                break;
                            case RESULT_NEW_CARD:
                            case RESULT_NO_FORMAT:
                                gMCmsg.process = MC_CARD_CHANGED;
                                break;
                            case RESULT_NO_CARD:
                                gMCmsg.process = MC_FAILED;
                                break;
                            }

                            break;
                        case 3:
                            gMCmsg.process = MC_LOAD_FAILED;
                            break;
                        }
                    }
                    else if (process_result == RESULT_NO_CARD)
                    {
                        if (save_check_count > 0)
                        {
                            gMCmsg.process = MC_STEP_SAVE;
                        }
                        else
                        {
                            gMCmsg.process = MC_FAILED;
                        }
                    }
                    else if (process_result == RESULT_NO_FORMAT)
                    {
                        gMCmsg.process = MC_ASK_FORMAT;
                    }
                    else
                    {
                        gMCmsg.process = MC_FAILED;
                    }
                }
            }

            break;
        default:
            break;
        }
    }

    return process_busy_f;
}

/*
================
MC_ProcessTask

Works at the task that is under way. When it is done, gMCmsg.process turns to its negative, and MC_Control looks at the result
================
*/
static void MC_ProcessTask()
{
    int ret;

    if (process_task != TASK_IDLE)
    {
        switch (process_task)
        {
        case TASK_EXIST:
            ret = MemCardAccept(gMCmsg.port, gMCmsg.card);
            break;
        case TASK_ACCEPT:
            ret = MemCardAccept(gMCmsg.port, gMCmsg.card);
            break;
        case TASK_FORMAT:
            ret = MemCardFormat(gMCmsg.port, gMCmsg.card);
            break;
        case TASK_DELETE:
            process_result = RESULT_OK;
            process_task = TASK_IDLE;
            ret = 1;
            break;
        case TASK_GETHEADER:
            ret = 1;
            break;
        case TASK_CREATEFILE:
            ret = MemCardCreateGame(gMCmsg.port, gMCmsg.card);
            break;
        case TASK_SAVEFILE:
            ret = MemCardSaveGame(gMCmsg.port, gMCmsg.card);
            break;
        case TASK_READFILE:
            ret = MemCardReadGame(gMCmsg.port, gMCmsg.card);
            break;
        }
    }

    if (ret)
    {
        process_task = TASK_IDLE;

        gMCmsg.process = -gMCmsg.process;

        process_busy_f = 0;
    }
}

/*
================
func_001BB058

Looks which card there is, and keeps the result for func_001BB0C8. The menu calls it when it neither asks nor works
================
*/
void func_001BB058(int port, int slot)
{
    int ret = MemCardAccept(port, slot);

    if (ret)
    {
        first_result = process_result;
    }
}

/*
================
func_001BB0C8

Whether there was a card, formatted or not, when func_001BB058 looked last. If MC_Control finds none then, it has been removed
================
*/
int func_001BB0C8()
{
    if (first_result == RESULT_OK || first_result == RESULT_NO_FORMAT)
    {
        return 1;
    }

    return 0;
}

/*
================
MemCardAccept

Is there a card, is it one of a PlayStation 2, and is it formatted? A card that isn't formatted, or another one than before, is no error here
================
*/
int MemCardAccept(int port, int slot)
{
    static int type;
    static int free;
    static int format;
    int result;
    static bool bMcAccess = false;

    if (!bMcAccess)
    {
        sceMcGetInfo(gMCmsg.port, gMCmsg.card, &type, &free, &format);

        bMcAccess = true;
    }

    if (!sceMcSync(MCSYNC_Check, NULL, &result))
    {
        return 0;
    }

    switch (result)
    {
    case sceMcResSucceed:
        if (type == sceMcTypePS2)
        {
            if (format == 1)
            {
                process_result = RESULT_OK;
            }
            else
            {
                process_result = RESULT_NO_FORMAT;
            }
        }
        break;
    case sceMcResChangedCard:
        process_result = RESULT_NEW_CARD;
        break;
    case sceMcResNoFormat:
        process_result = RESULT_NO_FORMAT;
        break;
    default:
        // -10 and below: the card couldn't be found out
        if (result < -9)
        {
            process_result = RESULT_NO_CARD;
        }
        break;
    }

    switch (process_result)
    {
    case RESULT_OK:
    case RESULT_NEW_CARD:
    case RESULT_NO_FORMAT:
        result = 1;
        break;
    default:
        result = -1;
    }

    bMcAccess = false;

    if (type == sceMcTypePS2)
    {
        return result;
    }
    else
    {
        return -1;
    }
}

/*
================
MemCardCreateGame

Makes the folder of the saved game with its icons, and the file, which is still empty then
================
*/
int MemCardCreateGame(int port, int slot)
{
    int ret;
    int result;
    char gamename[128];
    static int fd;
    static int iMcCreateProc = McCreateNone;

    switch (iMcCreateProc)
    {
    case McCreateNone:
        strcpy(gamename, countryGameNames[currCountry]);

        sceMcMkdir(gMCmsg.port, gMCmsg.card, gamename);

        iMcCreateProc = McCreateDir;

        return 0;
    case McCreateDir:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            return 0;
        }

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResNoEntry:
                process_result = RESULT_NO_PATH;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iMcCreateProc = McCreateNone;

            return -1;
        }

        iMcCreateProc = McCreateDefault;

        return 0;
    case McCreateDefault:
        ret = McDefaultEnt();

        if (ret == 0)
        {
            return 0;
        }
        else
        {
            if (ret == -1)
            {
                iMcCreateProc = McCreateNone;

                return -1;
            }
        }

        iMcCreateProc = McCreateGame;

        return 0;
    case McCreateGame:
        strcpy(gamename, countryGamePaths[currCountry]);
        strcat(gamename, "/");
        strcat(gamename, countryGameNames[currCountry]);

        sceMcOpen(gMCmsg.port, gMCmsg.card, gamename, SCE_RDWR | SCE_CREAT);

        iMcCreateProc = McCreateWait;

        return 0;
    case McCreateWait:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            return 0;
        }

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResUpLimitHandle:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iMcCreateProc = McCreateNone;

            return -1;
        }

        iMcCreateProc = McCreateDone;

        fd = result;

        sceMcClose(fd);

        return 0;
    case McCreateDone:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            return 0;
        }

        iMcCreateProc = McCreateNone;

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }
            return -1;
        }

        process_result = RESULT_OK;

        return 1;
    }
}

/*
================
MemCardReadGame

Reads the saved game into mcLoadFile
================
*/
int MemCardReadGame(int port, int slot)
{
    static int fd;
    static int iMcReadStatus = McReadNone;
    char gamename[128];
    int result;
    int ret;    // never read

    switch (iMcReadStatus)
    {
    case McReadNone:
        strcpy(gamename, countryGamePaths[currCountry]);

        ret = sceMcChdir(gMCmsg.port, gMCmsg.card, gamename, NULL);

        iMcReadStatus = McReadChDir;

        break;
    case McReadChDir:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            break;
        }

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResNoEntry:
                process_result = RESULT_NO_FOLDER;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iMcReadStatus = McReadNone;
            return -1;
        }

        strcpy(gamename, countryGamePaths[currCountry]);
        strcat(gamename, "/");
        strcat(gamename, countryGameNames[currCountry]);

        sceMcOpen(gMCmsg.port, gMCmsg.card, gamename, SCE_RDONLY);

        iMcReadStatus = McReadOpen;

        break;
    case McReadOpen:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            break;
        }

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResNoEntry:
                process_result = RESULT_NO_FILE;
                break;
            case sceMcResUpLimitHandle:
            case sceMcResDeniedPermit:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iMcReadStatus = McReadNone;

            return -1;
        }

        fd = result;

        sceMcRead(fd, &mcLoadFile, sizeof(mcLoadFile));

        iMcReadStatus = McReadData;

        break;
    case McReadData:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            break;
        }

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResFailReplace:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }
        }

        sceMcClose(fd);

        iMcReadStatus = McReadDone;

        break;
    case McReadDone:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            break;
        }

        iMcReadStatus = McReadNone;

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
            }
            return -1;
        }

        process_result = RESULT_OK;

        return 1;
    }

    return 0;
}

/*
================
MemCardSaveGame

Writes mcSaveFile into the file, which has to be there already
================
*/
int MemCardSaveGame(int port, int slot)
{
    static int fd;
    static int iMcSaveStatus = McSaveNone;
    char gamename[128];
    int result;

    switch (iMcSaveStatus)
    {
    case McSaveNone:
        strcpy(gamename, countryGamePaths[currCountry]);
        strcat(gamename, "/");
        strcat(gamename, countryGameNames[currCountry]);

        sceMcOpen(gMCmsg.port, gMCmsg.card, gamename, SCE_RDWR);

        iMcSaveStatus = McSaveOpen;

        break;
    case McSaveOpen:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            return 0;
        }

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResUpLimitHandle:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iMcSaveStatus = McSaveNone;

            return -1;
        }

        fd = result;

        sceMcWrite(fd, &mcSaveFile, sizeof(mcSaveFile));
        printf("save game size = %d\n", sizeof(mcSaveFile));

        iMcSaveStatus = McSaveData;

        break;
    case McSaveData:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            return 0;
        }

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResFailReplace:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }
        }

        sceMcClose(fd);

        iMcSaveStatus = McSaveDone;

        break;
    case McSaveDone:
        if (!sceMcSync(MCSYNC_Check, NULL, &result))
        {
            return 0;
        }

        iMcSaveStatus = McSaveNone;

        if (result < 0)
        {
            switch (result)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
            }
            return -1;
        }

        process_result = RESULT_OK;

        return 1;
    }

    return 0;
}

/*
================
MemCardFormat

Formats the card
================
*/
int MemCardFormat(int port, int slot)
{
    int ret;
    static bool bMcAccess = false;

    if (!bMcAccess)
    {
        sceMcFormat(gMCmsg.port, gMCmsg.card);
        bMcAccess = true;
    }

    if (!sceMcSync(MCSYNC_Check, NULL, &ret))
    {
        return 0;
    }

    bMcAccess = false;

    if (ret < 0)
    {
        process_result = RESULT_ERROR;

        return -1;
    }

    process_result = RESULT_OK;

    return 1;
}

/*
================
MemCardUnformat

Takes the format away again. Nothing asks for it in the release except a command of MC_Util
================
*/
int MemCardUnformat(int port, int slot)
{
    int ret;
    static bool bMcAccess = false;

    if (!bMcAccess)
    {
        sceMcUnformat(gMCmsg.port, gMCmsg.card);
        bMcAccess = true;
    }

    if (!sceMcSync(MCSYNC_Check, NULL, &ret))
    {
        return 0;
    }

    bMcAccess = false;

    if (ret < 0)
    {
        return -1;
    }

    return 1;
}

/*
================
MemCardDirInfo

Reads what is in the folder of the saved game into info, maxent entries at most
================
*/
int MemCardDirInfo(sceMcTblGetDir *info, int maxent)
{
    int ret;
    char gamename[128];
    int type;                                   // unused, but recorded
    int free;                                   // unused, but recorded
    int format;                                 // unused, but recorded
    int result;                                 // unused, but recorded
    static bool bMcAccess = false;

    if (!bMcAccess)
    {
        strcpy(gamename, countryGamePaths[currCountry]);
        strcat(gamename, "/*");

        ret = sceMcGetDir(gMCmsg.port, gMCmsg.card, gamename, 0, maxent, info);

        bMcAccess = true;
    }

    if (!sceMcSync(MCSYNC_Check, NULL, &ret))
    {
        return 0;
    }

    bMcAccess = false;

    if (ret < 0)
    {
        return -1;
    }

    return 1;
}

/*
================
McDefaultEnt

Writes the icon of the saved game into its folder: icon.sys, with the title and the light that the console's browser shows it in, and the 3D model
three times, for the saved game as it stands, while it is copied and while it is deleted
================
*/
int McDefaultEnt()
{
    static sceMcIconSys icon;
    static pxVec4i bgcolor[4] = {
        { 0 },
        { 102, 102, 102 },
        { 102, 102, 102 },
        { 0 }
    };
    static pxVec4f lightdir[3] = {
        { 0.0f, 0.0f, -2.0f },
        { -2.0f },
        { 2.0f }
    };
    static pxVec4f lightcol[3] = {
        { 0.7f, 0.7f, 0.7f },
        { 0.0f },
        { 0.3f, 0.3f, 0.3f }
    };
    static pxVec4f ambient = { 0.4f, 0.4f, 0.4f };
    static char *iconName[3] = { "xmenicon.ico", "xmenicon.ico", "xmenicon.ico" };
    static int srcIconName[3] = {
        FILE_FRONT_ICON_XMENICON_ICO,
        FILE_FRONT_ICON_XMENICON_ICO,
        FILE_FRONT_ICON_XMENICON_ICO
    };
    static int fd;
    static int src;                             // unused, but recorded
    static int count;
    static unsigned char fname[64];             // the folder, and behind it the file that is being written
    static int ret;
    static int len;                             // of the folder in fname
    static int size;                            // unused, but recorded
    static char *file_buffer;
    static int buff_size;
    static int iSaveDefStatus = McSaveDefNone;

    switch (iSaveDefStatus)
    {
    case McSaveDefNone:
        strcpy((char *) fname, countryGamePaths[currCountry]);

        ret = 0;
        len = strlen((const char *) fname);

        strcpy((char *) &fname[len], "/icon.sys");

        sceMcOpen(gMCmsg.port, gMCmsg.card, (const char *) fname, SCE_RDWR | SCE_CREAT);

        iSaveDefStatus = McOpenIconSys;

        break;
    case McOpenIconSys:
        if (!sceMcSync(MCSYNC_Check, NULL, &ret))
        {
            return 0;
        }

        if (ret < 0)
        {
            switch (ret)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResUpLimitHandle:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iSaveDefStatus = McSaveDefNone;

            return -1;
        }

        fd = ret;

        memset(&icon, 0, sizeof(icon));
        strcpy((char *) icon.Head, "PS2D");

        SetSJISGameName((unsigned short *) icon.TitleName, "X-Men :Next Dimension");

        icon.OffsLF = 14;
        icon.TransRate = 96;
        memcpy(icon.BgColor, bgcolor, sizeof(icon.BgColor));
        memcpy(icon.LightDir, lightdir, sizeof(icon.LightDir));
        memcpy(icon.LightColor, lightcol, sizeof(icon.LightColor));
        memcpy(icon.Ambient, ambient, sizeof(icon.Ambient));

        strcpy((char *) icon.FnameView, iconName[0]);
        strcpy((char *) icon.FnameCopy, iconName[1]);
        strcpy((char *) icon.FnameDel, iconName[2]);

        ret = sceMcWrite(fd, &icon, sizeof(icon));

        iSaveDefStatus = McWriteIconSys;

        break;
    case McWriteIconSys:
        if (!sceMcSync(MCSYNC_Check, NULL, &ret))
        {
            return 0;
        }

        if (ret < 0)
        {
            switch (ret)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResFailReplace:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iSaveDefStatus = McSaveDefNone;

            return -1;
        }

        sceMcClose(fd);
        iSaveDefStatus = McCloseIconSys;

        break;
    case McCloseIconSys:
        if (!sceMcSync(MCSYNC_Check, NULL, &ret))
        {
            return 0;
        }

        if (ret < 0)
        {
            switch (ret)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iSaveDefStatus = McSaveDefNone;

            return -1;
        }

        iSaveDefStatus = McOpenIcon;

        count = 0;

        break;
    case McOpenIcon:
        // The file is read into free memory that nobody takes
        file_buffer = Memory_CurrentBlock(LOW_MEM);
        buff_size = BlockedLoadFile(srcIconName[count], file_buffer);

        if (buff_size < 0)
        {
            process_result = RESULT_ERROR;
            iSaveDefStatus = McSaveDefNone;

            return -1;
        }

        fname[len] = '/';
        strcpy((char *) (fname + len + 1), iconName[count]);

        sceMcOpen(gMCmsg.port, gMCmsg.card, (const char *) fname, SCE_RDWR | SCE_CREAT);

        iSaveDefStatus = McOpenIconSync;

        break;
    case McOpenIconSync:
        if (!sceMcSync(MCSYNC_Check, NULL, &ret))
        {
            return 0;
        }

        if (ret < 0)
        {
            switch (ret)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResUpLimitHandle:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iSaveDefStatus = McSaveDefNone;

            return -1;
        }

        fd = ret;

        sceMcWrite(fd, file_buffer, buff_size);

        iSaveDefStatus = McWriteIcon;

        break;
    case McWriteIcon:
        if (!sceMcSync(MCSYNC_Check, NULL, &ret))
        {
            return 0;
        }

        if (ret < 0)
        {
            switch (ret)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResFailReplace:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }
        }

        sceMcClose(fd);

        iSaveDefStatus = McCloseIcon;

        break;
    case McCloseIcon:
        if (!sceMcSync(MCSYNC_Check, NULL, &ret))
        {
            return 0;
        }

        if (ret < 0)
        {
            switch (ret)
            {
            case sceMcResNoFormat:
                process_result = RESULT_NO_FORMAT;
                break;
            case sceMcResFullDevice:
                process_result = RESULT_CARD_FULL;
                break;
            case sceMcResFailReplace:
            case sceMcResDeniedPermit:
            case sceMcResNoEntry:
                process_result = RESULT_ERROR;
                break;
            default:
                process_result = RESULT_NO_CARD;
                break;
            }

            iSaveDefStatus = McSaveDefNone;

            return -1;
        }

        if (count < 2)
        {
            count++;
            iSaveDefStatus = McOpenIcon;

            break;
        }

        // BUG: iSaveDefStatus stays at McCloseIcon. For the next folder that is made before the game is started again this comes here at once, and
        // that folder gets no icon
        process_result = RESULT_OK;
        fname[len] = '\0';

        return 1;
    default:
        iSaveDefStatus = McSaveDefNone;
        break;
    }

    return 0;
}

/*
================
LoadIop4Mc

Nothing calls it. MC_InitFE starts Sony's library
================
*/
void LoadIop4Mc()
{
    sceMcInit();
}

/*
================
MC_InitFE

Starts the memory card's library and gets the header of the saved game ready. The front end calls it
================
*/
void MC_InitFE()
{
    int ret;                                    // never read

    process_task = TASK_IDLE;
    process_command = 0;
    process_result = RESULT_OK;

    memset(&gMCmsg, 0, sizeof(gMCmsg));

    ret = sceMcInit();

    SetSJISGameName(mcSaveFile.header.sjisName, "X-Men :Next Dimension");

    return;
}

/*
================
MC_UnInit

Empty. Nothing calls it
================
*/
void MC_UnInit()
{
    return;
}

/*
================
MC_InitiateLoad

Begins to load the saved game from a card, -1 for the one that was used before. When it is there, pDataRtn gets its data and pPassalong
================
*/
void MC_InitiateLoad(int card, funcDataRoutine *pDataRtn, void *pPassalong)
{
    gMCmsg.process = MC_STEP_ACCEPT;
    gMCmsg.opcode = MEMOP_Load;

    if (card != -1)
    {
        gMCmsg.card = card;
    }

    gMCmsg.format_f = 0;
    gMCmsg.overwrite_f = 0;

    gMCmsg.pDataRtn = pDataRtn;
    gMCmsg.pPassalong = pPassalong;

    return;
}

/*
================
MC_InitiateSave

Begins to save. pDataRtn enters the data before they are written. forceFlag says what the player has agreed to: to format the card, or to overwrite
the saved game
================
*/
void MC_InitiateSave(int card, eMCForce forceFlag, funcDataRoutine *pDataRtn, void *pPassalong)
{
    gMCmsg.process = MC_STEP_ACCEPT;
    gMCmsg.opcode = MEMOP_Save;

    if (card != -1)
    {
        gMCmsg.card = card;
    }

    gMCmsg.format_f = forceFlag == MCFORCE_Format;
    gMCmsg.overwrite_f = forceFlag == MCFORCE_Overwrite;

    gMCmsg.pDataRtn = pDataRtn;
    gMCmsg.pPassalong = pPassalong;

    return;
}

/*
================
MC_EnableMemoryCardAccess

From now on MC_Control does something
================
*/
void MC_EnableMemoryCardAccess()
{
    mcAccessEnabled_f = 1;
}

/*
================
CalcChecksum

Works out a checksum over length bytes of ptr, four bytes at a time, by XORing and adding each word
================
*/
static unsigned int CalcChecksum(void *ptr, int length)
{
    int i;
    int len;
    unsigned int *mem;
    unsigned int temp = 0;

    mem = (unsigned int *) ptr;

    len = length >> 2;

    for (i = 0; i < len; i++)
    {
        temp ^= *mem;
        temp += *mem++;
    }

    return temp;
}

/*
================
ValidateGameCheckSum

Is the checksum in the file the right one? It is worked out with 0 in its own place
================
*/
static int ValidateGameCheckSum(MEMFILEFORMAT *pGameFile)
{
    unsigned int saveChecksum = pGameFile->data.checksum;

    pGameFile->data.checksum = 0;

    pGameFile->data.checksum = CalcChecksum(pGameFile, sizeof(MEMFILEFORMAT));

    return saveChecksum == pGameFile->data.checksum;
}

/*
================
MC_CardSpaceAvailable

How much is free on the card, in KB, or -1 if that can't be told. Waits for the answer
================
*/
int MC_CardSpaceAvailable()
{
    int type;
    int free;
    int format;
    int result;

    sceMcGetInfo(gMCmsg.port, gMCmsg.card, &type, &free, &format);

    sceMcSync(MCSYNC_Wait, NULL, &result);

    switch (result)
    {
    case sceMcResSucceed:
        if (type == sceMcTypePS2)
        {
            if (format == 1)
            {
                process_result = RESULT_OK;
                return free;
            }
            else
            {
                process_result = RESULT_NO_FORMAT;
            }
        }
        break;
    case sceMcResNoFormat:
    case sceMcResChangedCard:
        process_result = RESULT_NEW_CARD;
        break;
    default:
        process_result = RESULT_NO_CARD;
        break;
    }

    return -1;
}

// The first Japanese character of the digits, the capitals and the small letters, and the ASCII one that it stands for
static unsigned short ascii_table[3][2] = {
    { 0x824F, '0' },
    { 0x8260, 'A' },
    { 0x8281, 'a' }
};

// The signs, in the order of ASCII without digits and letters
static unsigned short ascii_k_table[33] = {
    0x8140, 0x8149, 0x8168, 0x8194, 0x8190, 0x8193, 0x8195, 0x8166,     // space ! " # $ % & '
    0x8169, 0x816A, 0x8196, 0x817B, 0x8143, 0x817C, 0x8144, 0x815E,     // ( ) * + , - . /
    0x8146, 0x8147, 0x8171, 0x8181, 0x8172, 0x8148, 0x8197,             // : ; < = > ? @
    0x816D, 0x818F, 0x816E, 0x814F, 0x8151, 0x8165,                     // [ yen ] ^ _ `
    0x816F, 0x8162, 0x8170, 0x8150                                      // { | } and an overline
};

/*
================
ascii2sjis

The Japanese character, twice as wide, for an ASCII one, with its two bytes exchanged as the console's browser wants them. 0 for anything but letters,
digits, signs and the space
================
*/
static unsigned short ascii2sjis(unsigned char ascii_code)
{
    unsigned short sjis_code = 0;
    unsigned char stmp = 0;                     // the line of ascii_table
    unsigned char stmp2 = 0;                    // how much is missing in ascii_k_table in front of the sign, and one more

    if (ascii_code >= 0x20U && ascii_code < 0x30U)
    {
        stmp2 = 1;                              // the space to /
    }
    else if (ascii_code >= 0x30U && ascii_code < 0x3AU)
    {
        stmp = 0;                               // digits
    }
    else if (ascii_code >= 0x3AU && ascii_code < 0x41U)
    {
        stmp2 = 11;                             // : to @
    }
    else if (ascii_code >= 0x41U && ascii_code < 0x5BU)
    {
        stmp = 1;                               // capitals
    }
    else if (ascii_code >= 0x5BU && ascii_code < 0x61U)
    {
        stmp2 = 37;                             // [ to `
    }
    else if (ascii_code >= 0x61U && ascii_code < 0x7BU)
    {
        stmp = 2;                               // small letters
    }
    else if (ascii_code >= 0x7BU && ascii_code < 0x7FU)
    {
        stmp2 = 63;                             // { to ~
    }
    else
    {
        return 0;
    }

    if (stmp2)
    {
        sjis_code = ascii_k_table[ascii_code - 31 - stmp2];
    }
    else
    {
        sjis_code = ascii_table[stmp][0] + ascii_code - ascii_table[stmp][1];
    }

    sjis_code = ((sjis_code >> 8) & 0xFF) | (sjis_code << 8);

    return sjis_code;
}

/*
================
SetSJISGameName

Writes a title as Japanese characters. Behind it has to be 0 already
================
*/
static void SetSJISGameName(unsigned short *sjisName, char *asciiName)
{
    int i;
    int len = strlen(asciiName);

    for (i = 0; i < len; i++)
    {
        sjisName[i] = ascii2sjis((unsigned char) asciiName[i]);
    }
}
