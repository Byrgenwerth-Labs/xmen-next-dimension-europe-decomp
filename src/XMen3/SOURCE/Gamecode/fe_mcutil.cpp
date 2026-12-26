// fe_mcutil.cpp -- the memory card in the front end: loading and saving, the player's answers, and the messages

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "sixty.h"
#include "two.h"
#include "../../../Paradox/PxDebug.h"

int mc_op_f = 0;                                // 1 from the choice of "load" or "save" until its last message is confirmed
int mc_op_count = 0;                            // 1 while the card is read or written
int G_lit_help_info = 0;
int g_bNoUnlockDlg = 0;                         // our name; 1 when a game was loaded: frontend then doesn't announce what it has unlocked
// The columns of a list of the card's files: the attributes, the date and time of the creation, and those of the last change. Nothing reads it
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

/*
================
restore_params

Puts the loaded settings into the variables that the menus and the game use. cbLoad calls it when params2 has been loaded, and then opens what the
loaded game has won: so all of that is locked again here first
================
*/
void restore_params()
{
    func_001D11D8();
    func_001D1420();

    g_sAudioSettingInfo.iSoundVol[0] = params2.effect_vol;
    g_sAudioSettingInfo.iSoundVol[1] = params2.music_vol;
    g_sAudioSettingInfo.iSoundVol[2] = params2.movie_volume;
    g_sAudioSettingInfo.iSoundType = params2.audio_mode;

    g_sGameOption.iGameDifficult = params2.game_difficult;
    g_sGameOption.iRounds = params2.number_of_rounds;

    switch (params2.round_length)
    {
    case 30:
        g_sGameOption.iRoundTime = 0;
        break;
    case 60:
        g_sGameOption.iRoundTime = 1;
        break;
    case 99:
        g_sGameOption.iRoundTime = 2;
        break;
    case 120:
        g_sGameOption.iRoundTime = 3;
        break;
    }

    memcpy(custom_joypads, &params2.custom_joypads, sizeof(custom_joypads));

    for (int i = 0; i < MAX_PLAYERS; i++)
    {
        g_sCtrlConfig.iVibration[i] = params2.vibration[i];
        g_sCtrlConfig.iCurrCfgSet[i] = params2.param_player_info[i].control_conf;
        gWins[i] = params2.versus_wins[i];
    }

    memcpy(&g_StoryProgression, &params2.story_progression, sizeof(g_StoryProgression));

    g_bNoUnlockDlg = 1;
}

/*
================
cbLoad

Memcard.cpp calls this when the saved game is loaded: takes over the settings, the players' own buttons and what was won
================
*/
void cbLoad(char *pInfo, void *pPassthru)
{
    int size;
    int k;                                      // unused, but recorded

    g_sMcMsgInfo.iDrawMsg_f = false;
    g_sMcMsgInfo.iMsgType = 0;

    size = sizeof(params2);

    ASSERT_M(size <= GAME_DATA_SIZE, 166);

    memcpy(&params2, pInfo, size);
    memcpy(custom_joypads, &params2.custom_joypads, sizeof(custom_joypads));

    restore_params();
    LoadAssetsUnlockInfo();
}

/*
================
cbSave

Memcard.cpp calls this before it saves: gives it the settings, as they are now in the variables of the menus, and what was won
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
    params2.movie_volume = g_sAudioSettingInfo.iSoundVol[2];
    params2.audio_mode = g_sAudioSettingInfo.iSoundType;

    params2.vibration[0] = g_sCtrlConfig.iVibration[0];
    params2.vibration[1] = g_sCtrlConfig.iVibration[1];

    SaveAssetsUnlockInfo();

    size = sizeof(params2);

    ASSERT_M(size <= GAME_DATA_SIZE, 207);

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

    sprintf(msg, "%s", fe_text[63]);            // "Saving game data requires{140}kb, save?"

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

    if (func_00138798(pad))
    {
        ClearJoypadBuf(pad);

        PlayFrontEndSound(0, 16, 0);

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
            g_bNoSoftReset = 0;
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

            len = GetPixelLength(p);

            if (maxlen < len)
            {
                maxlen = len;
            }

            p = &p[result + 1];
        }

        len = GetPixelLength(p);

        if (maxlen < len)
        {
            maxlen = len;
        }

        strcpy(strBuf[line++], p);
    }

    for (int i = 0; i < line; i++, y += dy)
    {
        PrintStringCentered(x, y, 128, 0, strBuf[i]);
    }

    count--;
    if (count <= 0)
    {
        count = 10;
    }

    // fe_text[77] is "yes", fe_text[78] "no"
    int x1 = 300;
    int x2 = 340;

    if (confirm)
    {
        if (count < 5)
        {
            PrintStringCentered(x1, y, 128, 0, fe_text[77]);
        }
        else
        {
            PrintStringCentered(x1, y, 64, 0, fe_text[77]);
        }

        PrintStringCentered(x2, y, 64, 0, fe_text[78]);
    }
    else
    {
        PrintStringCentered(x1, y, 64, 0, fe_text[77]);

        if (count < 5)
        {
            PrintStringCentered(x2, y, 128, 0, fe_text[78]);
        }
        else
        {
            PrintStringCentered(x2, y, 64, 0, fe_text[78]);
        }
    }

    y += dy;

    // the box around the text
    x1 = -(int) maxlen / 2 - 10;
    int y1 = -5;
    x2 = (int) maxlen + x1 + 20;
    int y2 = (y - 240) / 2;

    int r = 16;
    int g = 16;
    int b = 16;
    int a = 64;

    if (G_Pal_Flag)
    {
        y1 -= 8;
        y2 -= 8;
    }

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
    }

    MC_InitiateLoad(0, cbLoad, NULL);
}

/*
================
mc_read

Goes on with the loading that MCReadInit began. Returns 2 until it is over, then 1 when a game was loaded, 3 without a card, or 0, and msg has the
text for the player
================
*/
int mc_read(int pad, char *msg)
{
    static int MCbusy;

    if (MCbusy || gMCmsg.process < MC_LOADED)
    {
        MCbusy = MC_Control();

        return 2;
    }

    switch (gMCmsg.process)
    {
    case MC_LOADED:
        G_memcard_found_f = 1;
        sprintf(msg, fe_text[65]);
        break;
    case MC_LOAD_FAILED:
    case MC_NO_GAME:
        G_memcard_found_f = 1;
        sprintf(msg, fe_text[72]);

        if (MC_CardSpaceAvailable() < reqSpace)
        {
            sprintf(msg, fe_text[82]);
        }

        break;
    case MC_UNFORMATTED:
        G_memcard_found_f = 1;
        sprintf(msg, fe_text[66]);
        break;
    case MC_NO_CARD:
        sprintf(msg, "%s\n%s", fe_text[83], fe_text[84]);
        break;
    case MC_BAD_CARD:
    case MC_CARD_CHANGED:
    case MC_CARD_REMOVED:
    case MC_FAILED:
        sprintf(msg, fe_text[74]);
        break;
    }

    if (gMCmsg.process == MC_LOADED)
    {
        return 1;
    }
    else if (gMCmsg.process == MC_NO_CARD)
    {
        return 3;
    }
    else
    {
        return 0;
    }
}

/*
================
mc_process

Goes on with the loading or saving that the player chose, one call for each frame. Before it begins, a warning not to remove the card is shown for 300
frames, or until cross is pressed. When it is over, it shows the result, or the question whether to format the card or to overwrite the saved game,
and takes the answer
================
*/
void mc_process(S_Menu *pmm, int pad)
{
    static int MCbusy = 0;
    static char msg[60];            // BUG: most texts of ProcessErrMsg are longer, up to 204 characters
    static int count = 300;

    if (mcAccessEnabled_f == 0)
    {
        MC_EnableMemoryCardAccess();
    }

    g_sMcMsgInfo.iDrawMsg_f = false;

    if (mc_op_count)
    {
        if (count)
        {
            count--;

            PrntWarningMsg(320, 240);

            if (IsButtonCrossPressed(pad))
            {
                ClearJoypadBuf(pad);
                count = 0;
            }

            return;
        }

        if (MCbusy || gMCmsg.process < MC_LOADED)
        {
            if (pmm->sel)
            {
                strcpy(msg, fe_text[513]);              // "save game ..."
                display_err(msg);
            }

            MCbusy = MC_Control();

            return;
        }

        ProcessErrMsg(pmm, msg);

        mc_op_count--;
    }

    if (mc_op_count == 0)
    {
        G_lit_help_info_f = 0;
        MCbusy = 0;
        count = 300;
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

    if (func_00138798(pad))
    {
        ClearJoypadBuf(pad);

        PlayFrontEndSound(0, 16, 0);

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
                    g_bNoSoftReset = 0;
                }
            }
        }
        else
        {
            mc_op_f = 0;
            g_bNoSoftReset = 0;
        }

        sprintf(msg, " ");
    }

    if (mc_op_count == 0 && mc_format_f == 0 && mc_overwrite_f == 0)
    {
        G_err_msg_id = 451;                     // "press the {cross} button to confirm"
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

            len = GetPixelLength(p);

            if (maxlen < len)
            {
                maxlen = len;
            }

            p = &p[result + 1];
        }

        len = GetPixelLength(p);

        if (maxlen < len)
        {
            maxlen = len;
        }

        strcpy(strBuf[line++], p);
    }

    for (int i = 0; i < line; i++, y += dy)
    {
        PrintStringCentered(x, y, 128, 0, strBuf[i]);
    }

    // fe_text[77] is "yes", fe_text[78] "no"
    int x1 = 300;
    int x2 = 340;

    if (mc_format || mc_overwrite)
    {
        if (count < 5)
        {
            PrintStringCentered(x1, y, 128, 0, fe_text[77]);
        }
        else
        {
            PrintStringCentered(x1, y, 64, 0, fe_text[77]);
        }

        PrintStringCentered(x2, y, 64, 0, fe_text[78]);
    }
    else
    {
        PrintStringCentered(x1, y, 64, 0, fe_text[77]);

        if (count < 5)
        {
            PrintStringCentered(x2, y, 128, 0, fe_text[78]);
        }
        else
        {
            PrintStringCentered(x2, y, 64, 0, fe_text[78]);
        }
    }

    y += dy;

    // the box around the text
    x1 = -(int) maxlen / 2 - 10;
    int y1 = -5;
    x2 = (int) maxlen + x1 + 20;
    int y2 = (y - 240) / 2;

    int r = 16;
    int g = 16;
    int b = 16;
    int a = 64;

    if (G_Pal_Flag)
    {
        y1 -= 8;
        y2 -= 8;
    }

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);

    G_err_msg_id = 494;                         // " {left}{right}    select {cross} accept "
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
        sprintf(msg, fe_text[60]);
        break;
    case MC_SAVED:
        sprintf(msg, fe_text[59]);
        break;
    case MC_BAD_CARD:
        sprintf(msg, fe_text[70]);

        if (pmm->sel)
        {
            if (force_format_f)
            {
                sprintf(msg, fe_text[69]);
                force_format_f = 0;
            }
        }
        break;
    case MC_NO_CARD:
        sprintf(msg, fe_text[83]);
        break;
    case MC_ASK_FORMAT:
        mc_format_f = 1;
        mc_format = 0;
        sprintf(msg, fe_text[76]);
        break;
    case MC_UNFORMATTED:
        sprintf(msg, fe_text[66]);
        break;
    case MC_NO_SPACE:
        sprintf(msg, fe_text[82]);
        break;
    case MC_CARD_CHANGED:
        sprintf(msg, fe_text[67]);

        if (pmm->sel)
        {
            if (force_format_f)
            {
                sprintf(msg, fe_text[69]);
                force_format_f = 0;
            }
        }
        break;
    case MC_LOAD_FAILED:
        sprintf(msg, fe_text[73]);
        break;
    case MC_ASK_OVERWRITE:
        mc_overwrite_f = 1;
        mc_overwrite = 0;
        sprintf(msg, fe_text[80]);
        break;
    case MC_CARD_REMOVED:
        sprintf(msg, fe_text[68]);

        if (pmm->sel)
        {
            if (force_format_f)
            {
                sprintf(msg, fe_text[69]);
                force_format_f = 0;
            }
        }
        break;
    case MC_FAILED:
        if (pmm->sel)
        {
            sprintf(msg, fe_text[75]);

            if (force_format_f)
            {
                sprintf(msg, fe_text[69]);
                force_format_f = 0;
            }
        }
        else
        {
            sprintf(msg, fe_text[73]);
        }
        break;
    case MC_NO_GAME:
        sprintf(msg, fe_text[72]);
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

            len = GetPixelLength(p);

            if (maxlen < len)
            {
                maxlen = len;
            }

            p = &p[result + 1];
        }

        len = GetPixelLength(p);

        if (maxlen < len)
        {
            maxlen = len;
        }

        strcpy(strBuf[line++], p);
    }

    for (int i = 0; i < line; i++, y += dy)
    {
        PrintStringCentered(x, y, 128, 0, strBuf[i]);
    }

    int x1 = -(int) maxlen / 2 - 10;
    int y1 = -5;
    int x2 = (int) maxlen + x1 + 20;
    int y2 = (y - 240) / 2;

    int r = 16;
    int g = 16;
    int b = 16;
    int a = 64;

    if (G_Pal_Flag)
    {
        y1 -= 8;
        y2 -= 8;
    }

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

    sprintf(msg_buf, fe_text[61]);
    PrintStringCenteredScaled(320, 240, 0x808080, 0, msg_buf, 0.75f, 1.0f);
    sprintf(msg_buf, fe_text[62]);
    PrintStringCenteredScaled(320, 260, -0x808010, 0, msg_buf, 0.75f, 1.0f);

    G_err_msg_id = 495;                         // "processing..."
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
    static unsigned int iFlash = 0;             // our name
    char msg[3][256];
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

    sprintf(msg[0], fe_text[61]);
    sprintf(msg[1], fe_text[62]);
    sprintf(msg[2], fe_text[81]);               // "press the {cross} button to continue..."

    for (int i = 0; i < 2; i++)
    {
        line = 0;

        iFlash++;

        // BUG: never true, because the loop ends in front of the third text. It was meant to flash
        if (i == 2)
        {
            if (iFlash % 32 < 16)
            {
                PrintStringCentered(x, y, 128, 0, msg[i]);
            }
            else
            {
                PrintStringCentered(x, y, 64, 0, msg[i]);
            }

            y += dy;
            continue;
        }

        if (strlen(msg[i]))
        {
            p = msg[i];

            while ((pdest = strchr(p, ch)) != NULL)
            {
                result = pdest - p;

                p[result] = '\0';
                strcpy(strBuf[line++], p);

                len = GetPixelLength(p);
                if (maxlen < len)
                {
                    maxlen = len;
                }

                p = &p[result + 1];
            }

            len = GetPixelLength(p);
            if (maxlen < len)
            {
                maxlen = len;
            }

            strcpy(strBuf[line++], p);
        }

        for (int j = 0; j < line; j++)
        {
            PrintStringCentered(x, y, 128, 0, strBuf[j]);
            y += dy;
        }
    }

    int x1 = -(int) maxlen / 2 - 10;
    int y1 = (y0 - 250) / 2;
    int x2 = (int) maxlen + x1 + 20;
    int y2 = (y - 240) / 2;

    int r = 16;
    int g = 16;
    int b = 16;
    int a = 64;

    if (G_Pal_Flag)
    {
        y1 -= 8;
        y2 -= 8;
    }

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
