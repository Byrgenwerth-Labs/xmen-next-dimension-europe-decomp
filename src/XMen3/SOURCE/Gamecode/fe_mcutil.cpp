// fe_mcutil.cpp -- the memory card in the front end: loading and saving, the player's answers, and the messages; also a menu for tests

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

int mc_op_f = 0;                                // 1 from the choice of "load" or "save" until its last message is confirmed
int mc_op_count = 0;                            // 1 while the card is read or written
int G_lit_help_info = 0;
int G_block_reset_f = 0;                        // the same; nothing reads it
S_MCUtilInfo g_sMcUtilInfo = { 0 };
// The columns of dispStatus: the attributes, the date and time of the creation, and those of the last change
static StatParam g_sMcDirSetting[13] = {
    { 160, 0, 3, 16, "oooooooooooooooo" },
    { 300, 0, 1, 4, "1999" },
    { 300, 0, 1, 2, "01" },
    { 320, 0, 1, 2, "02" },
    { 340, 0, 1, 2, "03" },
    { 360, 0, 1, 2, "04" },
    { 380, 0, 1, 2, "05" },
    { 440, 0, 1, 4, "2000" },
    { 440, 0, 1, 2, "06" },
    { 460, 0, 1, 2, "07" },
    { 480, 0, 1, 2, "08" },
    { 520, 0, 1, 2, "09" },
    { 540, 0, 1, 2, "10" }
};
static int mc_overwrite_f = 0;                  // 1 while the player is asked whether to overwrite the saved game
static int mc_overwrite = 0;                    // the answer so far
static int mc_format_f = 0;                     // 1 while the player is asked whether to format the card
static int mc_format = 0;                       // the answer so far
static int force_format_f = 0;                  // 1 after a "yes" to that: an error then means that formatting failed
int G_memcard_found_f;                          // nothing reads it
// The message that mcDrawMsg shows. iMsgType: 1 "accessing memory card", which isn't drawn here, 2 the result, 3 "save?", 4 "format?" or "overwrite?"
MC_MSG_INFO g_sMcMsgInfo;
static sceMcTblGetDir g_sMcDirInfo[18];

/*
================
restore_params

Empty. cbLoad calls it when the loaded settings are in place
================
*/
void restore_params()
{
}

/*
================
cbLoad

Memcard.cpp calls this when the saved game is loaded: takes over the settings and the players' own buttons
================
*/
void cbLoad(char *pInfo, void *pPassthru)
{
    int size;
    int k;                                      // unused, but recorded

    g_sMcMsgInfo.iDrawMsg_f = false;
    g_sMcMsgInfo.iMsgType = 0;

    size = sizeof(params2);

    ASSERT_M(size <= GAME_DATA_SIZE, 127);

    memcpy(&params2, pInfo, size);
    memcpy(custom_joypads, &params2.custom_joypads, sizeof(custom_joypads));

    restore_params();
}

/*
================
cbSave

Memcard.cpp calls this before it saves: gives it the settings, with the buttons and the volumes as they are now
================
*/
void cbSave(char *pInfo, void *pPassthru)
{
    int size;

    g_sMcMsgInfo.iDrawMsg_f = false;
    g_sMcMsgInfo.iMsgType = 0;

    memcpy(&params2.custom_joypads, custom_joypads, sizeof(custom_joypads));

    params2.music_vol = g_sAudioSettingInfo.iSoundVol[1];
    params2.effect_vol = g_sAudioSettingInfo.iSoundVol[0];

    size = sizeof(params2);

    ASSERT_M(size <= GAME_DATA_SIZE, 179);

    memcpy(pInfo, &params2, size);
}

/*
================
save_confirm

Asks whether to save the game. Returns 1 when the player says yes, and the saving begins; 0 as long as there is no answer, and for a no
================
*/
int save_confirm(S_Menu *pmm, int pad)
{
    static char msg[60];
    static int confirm = 0;

    sprintf(msg, "%s", fe_text[79]);            // "Saving game data requires{132}k, save?"

    if (IsButtonLeftPressed(pad))
    {
        ClearJoypadBuf(pad);

        confirm ^= 1;

        PlayFrontEndSound(2, 16, 63);
    }

    if (IsButtonRightPressed(pad))
    {
        ClearJoypadBuf(pad);

        confirm ^= 1;

        PlayFrontEndSound(2, 16, 63);
    }

    if (IsButtonCrossPressed(pad))
    {
        ClearJoypadBuf(pad);

        if (confirm)
        {
            confirm = 0;

            MC_InitiateSave(0, MCFORCE_None, cbSave, NULL);

            return 1;
        }
        else
        {
            G_lit_help_info_f = 0;
            confirm = 0;
            mc_op_f = 0;
            return 0;
        }
    }

    g_sMcMsgInfo.iConfirm = confirm;
    g_sMcMsgInfo.iDrawMsg_f = true;
    g_sMcMsgInfo.p_strMsg = msg;
    g_sMcMsgInfo.iMsgType = 3;

    return 0;
}

/*
================
drawSaveConfirmMsg

Draws the question of save_confirm in a box, and "yes" and "no" below it. The chosen answer flashes
================
*/
void drawSaveConfirmMsg()
{
    char *msg = g_sMcMsgInfo.p_strMsg;
    int confirm = g_sMcMsgInfo.iConfirm;
    static int count = 10;
    int x;
    int y;
    int dy;
    char *pdest;
    int result;
    int ch;
    float len;
    float maxlen;
    int line;
    char strBuf[10][64];
    char *p;
    char temp[256];

    x = 320;
    y = 240;
    dy = 16;

    ch = '\n';
    maxlen = 0.0f;
    line = 0;

    if (strlen(msg))
    {
        strncpy(temp, msg, 256);

        p = temp;

        while ((pdest = strchr(p, ch)) != NULL)
        {
            result = pdest - p;

            p[result] = '\0';
            strcpy(strBuf[line++], p);

            len = GetPixelLength(p) * 0.75f;

            if (maxlen < len)
            {
                maxlen = len;
            }

            p = &p[result + 1];
        }

        len = GetPixelLength(p) * 0.75f;

        if (maxlen < len)
        {
            maxlen = len;
        }

        strcpy(strBuf[line++], p);
    }

    for (int i = 0; i < line; i++, y += dy)
    {
        PrintStringCenteredScaled(x, y, 128, 0, strBuf[i], 0.75f, 1.0f);
    }

    count--;
    if (count <= 0)
    {
        count = 10;
    }

    // fe_text[92] is "yes", fe_text[93] "no"
    if (confirm)
    {
        if (count < 5)
        {
            PrintStringCentered(300, y, 128, 0, fe_text[92]);
        }
        else
        {
            PrintStringCentered(300, y, 64, 0, fe_text[92]);
        }

        PrintStringCentered(340, y, 64, 0, fe_text[93]);
    }
    else
    {
        PrintStringCentered(300, y, 64, 0, fe_text[92]);

        if (count < 5)
        {
            PrintStringCentered(340, y, 128, 0, fe_text[93]);
        }
        else
        {
            PrintStringCentered(340, y, 64, 0, fe_text[93]);
        }
    }

    y += dy;

    int x1 = -(int) maxlen / 2 - 10;
    int y1 = -5;
    int x2 = (int) maxlen + x1 + 20;
    int y2 = (y - 240) / 2;

    int r = 16;
    int g = 16;
    int b = 128;
    int a = 64;

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
}

/*
================
MCReadInit

Begins to load the saved game. mc_read goes on with it
================
*/
void MCReadInit()
{
    if (mcAccessEnabled_f == 0)
    {
        MC_EnableMemoryCardAccess();
        printf("Enable memory card access!\n");
    }

    MC_InitiateLoad(0, cbLoad, NULL);
}

/*
================
mc_read

Goes on with the loading that MCReadInit began. Returns 2 until it is over, then 1 when a game was loaded, or 0, and msg has the text for the player
================
*/
int mc_read(int pad, char *msg)
{
    static int MCbusy;

    if (MCbusy || gMCmsg.process < MC_LOADED)
    {
        MCbusy = MC_Control();

        PrntWarningMsg(320, 140);

        return 2;
    }

    switch (gMCmsg.process)
    {
    case MC_LOADED:
        G_memcard_found_f = 1;
        sprintf(msg, fe_text[81]);
        break;
    case MC_LOAD_FAILED:
    case MC_NO_GAME:
        G_memcard_found_f = 1;
        sprintf(msg, fe_text[88]);

        if (!MC_CardSpaceAvailable())
        {
            sprintf(msg, fe_text[97]);
        }

        break;
    case MC_UNFORMATTED:
        G_memcard_found_f = 1;
        sprintf(msg, fe_text[82]);
        break;
    case MC_NO_CARD:
        sprintf(msg, fe_text[98]);
        break;
    case MC_BAD_CARD:
    case MC_CARD_CHANGED:
    case MC_CARD_REMOVED:
    case MC_FAILED:
        sprintf(msg, fe_text[89]);
        break;
    }

    if (gMCmsg.process == MC_LOADED)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/*
================
mc_process

Goes on with the loading or saving that the player chose, one call for each frame. Before it begins, a warning not to remove the card is shown for two
seconds. When it is over, it shows the result, or the question whether to format the card or to overwrite the saved game, and takes the answer
================
*/
void mc_process(S_Menu *pmm, int pad)
{
    static int MCbusy = 0;
    static char msg[60];
    static int count = 120;

    if (mcAccessEnabled_f == 0)
    {
        MC_EnableMemoryCardAccess();
        printf("Enable memory card access!\n");
    }

    g_sMcMsgInfo.iDrawMsg_f = false;

    if (mc_op_count)
    {
        if (count > 0)
        {
            PrntWarningMsg(320, 240);
            count--;
            return;
        }

        G_block_reset_f = 1;

        if (MCbusy || gMCmsg.process < MC_LOADED)
        {
            MCbusy = MC_Control();

            return;
        }

        G_block_reset_f = 0;

        ProcessErrMsg(pmm, msg);

        mc_op_count--;
    }

    if (mc_op_count == 0)
    {
        G_lit_help_info_f = 0;
        MCbusy = 0;
        count = 120;
    }

    if (IsButtonLeftPressed(pad) && (mc_format_f || mc_overwrite_f))
    {
        ClearJoypadBuf(pad);

        if (mc_format_f)
        {
            mc_format ^= 1;
        }
        if (mc_overwrite_f)
        {
            mc_overwrite ^= 1;
        }

        PlayFrontEndSound(2, 16, 63);
    }

    if (IsButtonRightPressed(pad) && (mc_format_f || mc_overwrite_f))
    {
        ClearJoypadBuf(pad);

        if (mc_format_f)
        {
            mc_format ^= 1;
        }
        if (mc_overwrite_f)
        {
            mc_overwrite ^= 1;
        }

        PlayFrontEndSound(2, 16, 63);
    }

    if (IsButtonCrossPressed(pad))
    {
        ClearJoypadBuf(pad);

        force_format_f = 0;

        if (mc_format_f || mc_overwrite_f)
        {
            if ((mc_format_f && mc_format) || (mc_overwrite_f && mc_overwrite))
            {
                setupWarningMsg("");
            }

            if (mc_format_f && mc_format)
            {
                MC_InitiateSave(0, MCFORCE_Format, cbSave, NULL);

                mc_op_count = 1;
                mc_format_f = 0;
                mc_format = 0;
                force_format_f = 1;
            }
            else
            {
                if (mc_overwrite_f && mc_overwrite)
                {
                    MC_InitiateSave(0, MCFORCE_Overwrite, cbSave, NULL);

                    mc_op_count = 1;
                    mc_overwrite_f = 0;
                    mc_overwrite = 0;
                }
                else
                {
                    G_lit_help_info_f = 0;
                    mc_format_f = 0;
                    mc_format = 0;
                    mc_overwrite_f = 0;
                    mc_overwrite = 0;
                    mc_op_f = 0;
                    force_format_f = 0;
                }
            }
        }
        else
        {
            mc_op_f = 0;
        }

        sprintf(msg, " ");
    }

    if (mc_op_count == 0 && mc_format_f == 0 && mc_overwrite_f == 0)
    {
        G_err_msg_id = 291;                     // "* - to confirm "
        G_lit_help_info_f = 1;
    }

    if (mc_op_f == 0)
    {
        if (G_lit_help_info_f)
        {
            G_lit_help_info_f = 0;
        }
    }

    setupErrMsg(msg);

    if (mc_format_f || mc_overwrite_f)
    {
        setupDialogMsg(msg);
    }
}

/*
================
MC_Util

A menu for tests: formats the card, makes it unformatted, or lists its files. Cross begins the chosen action and closes its result again, triangle
goes back
================
*/
void MC_Util(S_Menu *pmm)
{
    int i;
    int j;
    void *pAction = NULL;
    static int entries = 0;
    static int ret = 0;
    static char *err_msg = "Operation Failed! x - continue";
    static char *succ_msg = "Operation Complete! x - continue";
    int pad;

    pad = 0;

    if (mcAccessEnabled_f == 0)
    {
        MC_EnableMemoryCardAccess();
        printf("Enable memory card access!\n");
    }

    if (g_sMcUtilInfo.bMcUtilActive)
    {
        if (g_sMcUtilInfo.bMcAction)
        {
            for (j = 0; j < 4; j++)
            {
                ret = MemCardAccept(0, 0);

                if (ret == 1)
                {
                    break;
                }
            }

            if (ret == 0)
            {
                g_sMcUtilInfo.bMcAction = 0;
                entries = 0;
            }
        }

        if (g_sMcUtilInfo.bMcAction)
        {
            switch (pmm->sel)
            {
            case 0:
                ret = MemCardFormat(0, 0);
                g_sMcUtilInfo.bMcAction = 0;
                break;
            case 1:
                ret = MemCardUnformat(0, 0);
                g_sMcUtilInfo.bMcAction = 0;
                break;
            case 2:
                entries = MemCardDirInfo(g_sMcDirInfo, 18);
                g_sMcUtilInfo.bMcAction = 0;
                break;
            }
        }

        if (g_sMcUtilInfo.bMcAction == 0)
        {
            if (pmm->sel == 2 && entries)
            {
                dispStatus(g_sMcDirInfo, g_sMcDirSetting, entries);
            }
            else if (ret == 1)
            {
                PrintStringCentered(320, 210, -0x808010, 0, succ_msg);
            }
            else
            {
                PrintStringCentered(320, 210, -0x808010, 0, err_msg);
            }
        }

        for (j = 0; j < 2; j++)
        {
            if (IsButtonCrossPressed(j))
            {
                // BUG: this should be j. pad is always 0
                ClearJoypadBuf(pad);
                g_sMcUtilInfo.bMcUtilActive = 0;
            }
        }

        return;
    }

    for (j = 0; j < 2; j++)
    {
        if (IsButtonUpPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;

            i = i == 0 ? (i = pmm->count - 1) : i - 1;

            pmm->sel = i;
        }

        if (IsButtonDownPressed(j))
        {
            ClearJoypadBuf(j);

            i = pmm->sel;

            i = i == pmm->count - 1 ? (i = 0) : i + 1;

            pmm->sel = i;
        }

        if (IsButtonCrossPressed(j))
        {
            ClearJoypadBuf(j);

            g_sMcUtilInfo.bMcUtilActive = 1;
            g_sMcUtilInfo.bMcAction = 1;
        }

        if (IsButtonTrianglePressed(j))
        {
            int act;

            ClearJoypadBuf(j);

            act = pmm->back;

            pAction = FEMenu_LookupAction(act);

            if (pAction)
            {
                curr_menu = (S_Menu *) pAction;
            }
            else
            {
                return;
            }
        }
    }
}

/*
================
dispStatus

Prints a table of the files on the card. setting has the columns; its texts are filled in here
================
*/
void dispStatus(sceMcTblGetDir *info, StatParam *setting, int maxent)
{
    int i;
    int line;
    int count;
    static int height = 12;
    static char str_buf[128];
    char *dir_head = "File Name        File Size  Attribute             Create                      Modify";

    line = 0;
    PrintString(20, line + 210, -0x808010, 0, dir_head);
    line += height;

    for (i = 0; i < maxent; i++, info++)
    {
        sprintf(str_buf, "%s", &info->EntryName);
        PrintString(20, line + 210, 128, 0, str_buf);

        sprintf(str_buf, "%db", info->FileSizeByte);
        PrintString(120, line + 210, 128, 0, str_buf);

        for (count = 0; count < 16; count++)
        {
            // The attributes that are shown, as "x" or "o" from the highest bit on
            if (count == 3 || count == 4 || count == 8 || count == 10 || count >= 12)
            {
                setting->Buff[count] = info->AttrFile & (0x8000 >> count) ? 'o' : 'x';
            }
            else
            {
                setting->Buff[count] = ' ';
            }
        }

        sprintf(str_buf, "%s", setting->Buff);
        PrintString(setting->X + 20, line + 210, 128, 0, str_buf);

        sprintf(setting[1].Buff, "%4d", info->_Create.Year);
        sprintf(setting[2].Buff, "%2d", info->_Create.Month);
        sprintf(setting[3].Buff, "%2d", info->_Create.Day);
        sprintf(setting[4].Buff, "%2d", info->_Create.Hour);
        sprintf(setting[5].Buff, "%02d", info->_Create.Min);
        sprintf(setting[6].Buff, "%02d", info->_Create.Sec);

        sprintf(str_buf, "%s/%s/%s %s:%s:%s", setting[1].Buff, setting[2].Buff, setting[3].Buff, setting[4].Buff,
                setting[5].Buff, setting[6].Buff);
        PrintString(setting[1].X + 20, line + 210, 128, 0, str_buf);

        sprintf(setting[7].Buff, "%4d", info->_Modify.Year);
        sprintf(setting[8].Buff, "%2d", info->_Modify.Month);
        sprintf(setting[9].Buff, "%2d", info->_Modify.Day);
        sprintf(setting[10].Buff, "%2d", info->_Modify.Hour);
        sprintf(setting[11].Buff, "%02d", info->_Modify.Min);
        sprintf(setting[12].Buff, "%02d", info->_Modify.Sec);

        sprintf(str_buf, "%s/%s/%s  %s:%s:%s", setting[7].Buff, setting[8].Buff, setting[9].Buff, setting[10].Buff,
                setting[11].Buff, setting[12].Buff);
        PrintString(setting[7].X + 20, line + 210, 128, 0, str_buf);

        line += height;
    }
}

/*
================
DispDialog

Draws the question whether to format the card or to overwrite the saved game, in a box with "yes" and "no" below it. The chosen answer flashes
================
*/
void DispDialog(char *msg)
{
    int x = 320;
    int y = 240;
    int dy = 16;
    char *pdest;
    int result;
    int ch;
    float len;
    float maxlen;
    int line;
    char strBuf[10][64];
    char *p;
    char temp[256];
    static int count = 10;

    ch = '\n';
    maxlen = 0.0f;
    line = 0;

    count--;

    if (count < 0)
    {
        count = 10;
    }

    if (strlen(msg))
    {
        strncpy(temp, msg, 256);

        p = temp;

        while ((pdest = strchr(p, ch)) != NULL)
        {
            result = pdest - p;

            p[result] = '\0';
            strcpy(strBuf[line++], p);

            len = GetPixelLength(p) * 0.75f;

            if (maxlen < len)
            {
                maxlen = len;
            }

            p = &p[result + 1];
        }

        len = GetPixelLength(p) * 0.75f;

        if (maxlen < len)
        {
            maxlen = len;
        }

        strcpy(strBuf[line++], p);
    }

    for (int i = 0; i < line; i++, y += dy)
    {
        PrintStringCenteredScaled(x, y, 128, 0, strBuf[i], 0.75f, 1.0f);
    }

    // fe_text[92] is "yes", fe_text[93] "no"
    if (mc_format || mc_overwrite)
    {
        if (count < 5)
        {
            PrintStringCentered(300, y, 128, 0, fe_text[92]);
        }
        else
        {
            PrintStringCentered(300, y, 64, 0, fe_text[92]);
        }

        PrintStringCentered(340, y, 64, 0, fe_text[93]);
    }
    else
    {
        PrintStringCentered(300, y, 64, 0, fe_text[92]);

        if (count < 5)
        {
            PrintStringCentered(340, y, 128, 0, fe_text[93]);
        }
        else
        {
            PrintStringCentered(340, y, 64, 0, fe_text[93]);
        }
    }

    y += dy;

    int x1 = -(int) maxlen / 2 - 10;
    int y1 = -5;
    int x2 = (int) maxlen + x1 + 20;
    int y2 = (y - 240) / 2;

    int r = 16;
    int g = 16;
    int b = 128;
    int a = 64;

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);

    G_err_msg_id = 333;                         // " <>    select * accept "
    G_lit_help_info_f = 1;
}

/*
================
ProcessErrMsg

Sets msg to the text for the result of loading or saving. pmm->sel is 0 for loading. A card without a format or with a saved game leads to a question;
its answer is "no" at first
================
*/
void ProcessErrMsg(S_Menu *pmm, char *msg)
{
    switch (gMCmsg.process)
    {
    case MC_LOADED:
        sprintf(msg, fe_text[76]);
        break;
    case MC_SAVED:
        sprintf(msg, fe_text[75]);
        break;
    case MC_BAD_CARD:
        sprintf(msg, fe_text[86]);

        if (pmm->sel)
        {
            if (force_format_f)
            {
                sprintf(msg, fe_text[85]);
                force_format_f = 0;
            }
        }
        break;
    case MC_NO_CARD:
        sprintf(msg, fe_text[98]);
        break;
    case MC_ASK_FORMAT:
        mc_format_f = 1;
        mc_format = 0;
        sprintf(msg, fe_text[91]);
        break;
    case MC_UNFORMATTED:
        sprintf(msg, fe_text[82]);
        break;
    case MC_NO_SPACE:
        sprintf(msg, fe_text[97]);
        break;
    case MC_CARD_CHANGED:
        sprintf(msg, fe_text[83]);

        if (pmm->sel)
        {
            if (force_format_f)
            {
                sprintf(msg, fe_text[85]);
                force_format_f = 0;
            }
        }
        break;
    case MC_LOAD_FAILED:
        sprintf(msg, fe_text[89]);
        break;
    case MC_ASK_OVERWRITE:
        mc_overwrite_f = 1;
        mc_overwrite = 0;
        sprintf(msg, fe_text[95]);
        break;
    case MC_CARD_REMOVED:
        sprintf(msg, fe_text[84]);

        if (pmm->sel)
        {
            if (force_format_f)
            {
                sprintf(msg, fe_text[85]);
                force_format_f = 0;
            }
        }
        break;
    case MC_FAILED:
        if (pmm->sel)
        {
            sprintf(msg, fe_text[90]);

            if (force_format_f)
            {
                sprintf(msg, fe_text[85]);
                force_format_f = 0;
            }
        }
        else
        {
            sprintf(msg, fe_text[89]);
        }
        break;
    case MC_NO_GAME:
        sprintf(msg, fe_text[88]);
        break;
    default:
        sprintf(msg, " ");
        break;
    }
}

/*
================
display_err

Draws a message in a box in the middle of the screen
================
*/
void display_err(char *msg)
{
    int x = 320;
    int y = 240;
    int dy = 16;
    char *pdest;
    int result;
    int ch;
    float len;
    float maxlen;
    int line;
    char strBuf[10][64];
    char *p;
    char temp[256];

    ch = '\n';
    maxlen = 0.0f;
    line = 0;

    if (strlen(msg))
    {
        strncpy(temp, msg, 256);

        p = temp;

        while ((pdest = strchr(p, ch)) != NULL)
        {
            result = pdest - p;

            p[result] = '\0';
            strcpy(strBuf[line++], p);

            len = GetPixelLength(p) * 0.75f;

            if (maxlen < len)
            {
                maxlen = len;
            }

            p = &p[result + 1];
        }

        len = GetPixelLength(p) * 0.75f;

        if (maxlen < len)
        {
            maxlen = len;
        }

        strcpy(strBuf[line++], p);
    }

    for (int i = 0; i < line; i++, y += dy)
    {
        PrintStringCenteredScaled(x, y, 128, 0, strBuf[i], 0.75f, 1.0f);
    }

    int x1 = -(int) maxlen / 2 - 10;
    int y1 = -5;
    int x2 = (int) maxlen + x1 + 20;
    int y2 = (y - 240) / 2;

    int r = 16;
    int g = 16;
    int b = 128;
    int a = 64;

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
}

/*
================
display_warning

Draws the warning not to remove the card. msg isn't used, and nothing calls this function: PrntWarningMsg took its place
================
*/
void display_warning(char *msg)
{
    char msg_buf[100];

    sprintf(msg_buf, fe_text[77]);
    PrintStringCenteredScaled(320, 240, 0x808080, 0, msg_buf, 0.75f, 1.0f);
    sprintf(msg_buf, fe_text[78]);
    PrintStringCenteredScaled(320, 260, -0x808010, 0, msg_buf, 0.75f, 1.0f);

    G_err_msg_id = 334;                         // "processing..."
    G_lit_help_info_f = 1;
    G_lit_help_info = 1;
}

/*
================
PrntWarningMsg

Draws "accessing memory card" and the warning not to remove it, in a box with its middle at x
================
*/
void PrntWarningMsg(int x, int y)
{
    char msg[2][256];
    int dy = 16;
    int y0 = y;
    char *pdest;
    int result;
    int ch;
    float len;
    float maxlen;
    int line;
    char strBuf[10][64];
    char *p;

    ch = '\n';
    maxlen = 0.0f;
    line = 0;

    sprintf(msg[0], fe_text[77]);
    sprintf(msg[1], fe_text[78]);

    for (int i = 0; i < 2; i++)
    {
        line = 0;

        if (strlen(msg[i]))
        {
            p = msg[i];

            while ((pdest = strchr(p, ch)) != NULL)
            {
                result = pdest - p;

                p[result] = '\0';
                strcpy(strBuf[line++], p);

                len = GetPixelLength(p) * 0.75f;
                if (maxlen < len)
                {
                    maxlen = len;
                }

                p = &p[result + 1];
            }

            len = GetPixelLength(p) * 0.75f;
            if (maxlen < len)
            {
                maxlen = len;
            }

            strcpy(strBuf[line++], p);
        }

        for (int j = 0; j < line; j++)
        {
            PrintStringCenteredScaled(x, y, 128, 0, strBuf[j], 0.75f, 1.0f);
            y += dy;
        }
    }

    int x1 = -(int) maxlen / 2 - 10;
    int y1 = (y0 - 250) / 2;
    int x2 = (int) maxlen + x1 + 20;
    int y2 = (y - 240) / 2;

    int r = 16;
    int g = 16;
    int b = 128;
    int a = 64;

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
}

/*
================
mcDrawMsg

Draws the message of g_sMcMsgInfo, if there is one. Draw_Front calls this for each frame
================
*/
void mcDrawMsg()
{
    int iMsgType = g_sMcMsgInfo.iMsgType;
    char *p_str = g_sMcMsgInfo.p_strMsg;

    if (g_sMcMsgInfo.iDrawMsg_f)
    {
        switch (iMsgType)
        {
        case 0:
        case 1:
            break;
        case 4:
            DispDialog(p_str);
            break;
        case 2:
            display_err(p_str);
            break;

            break;                              // never reached: the original has the jump of a second break here
        case 3:
            drawSaveConfirmMsg();
            break;
        default:
            break;
        }
    }
}

/*
================
setupDialogMsg

Lets mcDrawMsg show a question: whether to format the card, or to overwrite the saved game
================
*/
void setupDialogMsg(char *msg)
{
    g_sMcMsgInfo.iDrawMsg_f = true;
    g_sMcMsgInfo.iMsgType = 4;
    g_sMcMsgInfo.p_strMsg = msg;
}

/*
================
setupWarningMsg

Marks that the card is in use. The text for that is drawn by PrntWarningMsg, not by mcDrawMsg
================
*/
void setupWarningMsg(char *msg)
{
    g_sMcMsgInfo.p_strMsg = msg;
    g_sMcMsgInfo.iDrawMsg_f = true;
    g_sMcMsgInfo.iMsgType = 1;
}

/*
================
setupErrMsg

Lets mcDrawMsg show the result of loading or saving
================
*/
void setupErrMsg(char *msg)
{
    g_sMcMsgInfo.p_strMsg = msg;
    g_sMcMsgInfo.iDrawMsg_f = true;
    g_sMcMsgInfo.iMsgType = 2;
}

/*
================
DisableDrawMcMsg

Takes the message away
================
*/
void DisableDrawMcMsg()
{
    g_sMcMsgInfo.iDrawMsg_f = false;
    g_sMcMsgInfo.iMsgType = 0;
}
