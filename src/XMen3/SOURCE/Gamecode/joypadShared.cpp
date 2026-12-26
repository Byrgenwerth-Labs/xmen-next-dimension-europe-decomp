// joypadShared.cpp -- the pads as the menus use them: which buttons were just pressed, whether a pad is plugged in, and entering a name

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

JOYPADDEF preset_joypads[2] = {
    { SCE_PADRleft, SCE_PADRup, SCE_PADR1, SCE_PADRdown, SCE_PADRright, SCE_PADR2, SCE_PADL1, SCE_PADL2 },
    { SCE_PADRleft, SCE_PADRdown, SCE_PADL1, SCE_PADRup, SCE_PADRright, SCE_PADR1, SCE_PADR2, SCE_PADL2 }
};
JOYPADDEF custom_joypads[2] = {
    { SCE_PADRup, SCE_PADRleft, SCE_PADRright, SCE_PADRdown, SCE_PADL2, SCE_PADL1, SCE_PADR2, SCE_PADR1 },
    { SCE_PADRup, SCE_PADRleft, SCE_PADRright, SCE_PADRdown, SCE_PADL2, SCE_PADL1, SCE_PADR2, SCE_PADR1 }
};
int gButton_Through_Delay = 0;
static char gCharTable[63] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I',
    'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R',
    'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a',
    'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j',
    'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's',
    't', 'u', 'v', 'w', 'x', 'y', 'z', '0', '1',
    '2', '3', '4', '5', '6', '7', '8', '9', '-'
};
sPadInputDlg gPadInputDialog = { 0, 0, 0, 0, 0, 7, 9, 0, 0, NULL, gCharTable, 16, 0, "" };
FE_JOYPADINFO g_sJoypadInfo;

/*
================
InitJoypad

Finds out which pads are plugged in: pad_port is 1 for those, -1 for the others, and padnum how many there are
================
*/
void InitJoypad()
{
    PAD_GENERAL_DATA *general_ptr;

    g_sJoypadInfo.disable_f = 0;
    g_sJoypadInfo.no_controller_f = 0;

    UpdatePadInfo();

    general_ptr = &joypad_data.general;

    g_sJoypadInfo.padnum = 0;
    g_sJoypadInfo.no_controller_f = 0;

    for (int i = 0; i < 2; i++)
    {
        g_sJoypadInfo.pad_port[i] = -1;

        if (general_ptr->connected & (1 << i))
        {
            g_sJoypadInfo.pad_port[i] = 1;
            g_sJoypadInfo.padnum++;
        }
    }

    if (!g_sJoypadInfo.padnum)
    {
        g_sJoypadInfo.no_controller_f = 1;
    }
}

/*
================
ProcessJoypad

Reads the pads for the menus, once per frame. joypad_in gets the buttons that are held. Once it has got one, both pads get nothing until
gButton_Through_Delay has run out: 15 frames, because each of the two pads counts it down
================
*/
void ProcessJoypad()
{
    PAD_GENERAL_DATA *general_ptr;

    UpdatePadInfo();

    g_sJoypadInfo.padnum = 0;
    g_sJoypadInfo.no_controller_f = 0;
    general_ptr = &joypad_data.general;

    for (int i = 0; i < 2; i++)
    {
        g_sJoypadInfo.pad_port[i] = -1;

        if (general_ptr->connected & (1 << i))
        {
            g_sJoypadInfo.pad_port[i] = 1;
            g_sJoypadInfo.padnum++;
        }
    }

    if (!g_sJoypadInfo.padnum)
    {
        g_sJoypadInfo.no_controller_f = 1;
    }

    if (IsNoControllers())
    {
        return;
    }

    if (IsJoypadDisabled())
    {
        return;
    }

    for (int i = 0; i < 2; i++)
    {
        if (g_sJoypadInfo.pad_port[i] != -1 && !gButton_Through_Delay)
        {
            g_sJoypadInfo.joypad_in[i] = Read_Joystick(i, 9);
        }
        else
        {
            g_sJoypadInfo.joypad_in[i] = 0;
        }

        if (g_sJoypadInfo.joypad_in[i] && !gButton_Through_Delay)
        {
            gButton_Through_Delay = 30;
        }
        else if (gButton_Through_Delay)
        {
            gButton_Through_Delay--;
        }
    }
}

/*
================
IsJoypadDisabled
================
*/
int IsJoypadDisabled()
{
    if (g_sJoypadInfo.disable_f == 1)
    {
        return 1;
    }

    return 0;
}

/*
================
DisableJoypad

The menus get no more buttons until EnableJoypad is called
================
*/
void DisableJoypad()
{
    g_sJoypadInfo.disable_f = 1;
}

/*
================
EnableJoypad
================
*/
void EnableJoypad()
{
    g_sJoypadInfo.disable_f = 0;
}

/*
================
JoypadInput

Entering a name with a pad: the arrows move over the table of letters, cross takes a letter and square deletes the last one. The text is
gPadInputDialog.strPadInput; p isn't used. Always returns 0
================
*/
int JoypadInput(char *p, int PadNum)
{
    int maxCharRow;
    int maxCharCol;
    int i;
    int j;

    maxCharRow = gPadInputDialog.iMaxCharRow;
    maxCharCol = gPadInputDialog.iMaxCharCol;
    i = gPadInputDialog.iCurrCol;
    j = gPadInputDialog.iCurrRow;

    if (g_sJoypadInfo.joypad_in[PadNum] & SCE_PADLup)
    {
        g_sJoypadInfo.joypad_in[PadNum] = 0;
        j = j == 0 ? maxCharRow - 1 : j - 1;
        gPadInputDialog.iCurrRow = j;
    }

    if (g_sJoypadInfo.joypad_in[PadNum] & SCE_PADLdown)
    {
        g_sJoypadInfo.joypad_in[PadNum] = 0;
        j = j == maxCharRow - 1 ? 0 : j + 1;
        gPadInputDialog.iCurrRow = j;
    }

    if (g_sJoypadInfo.joypad_in[PadNum] & SCE_PADLleft)
    {
        g_sJoypadInfo.joypad_in[PadNum] = 0;
        i = i == 0 ? maxCharCol - 1 : i - 1;
        gPadInputDialog.iCurrCol = i;
    }

    if (g_sJoypadInfo.joypad_in[PadNum] & SCE_PADLright)
    {
        g_sJoypadInfo.joypad_in[PadNum] = 0;
        i = i == maxCharCol - 1 ? 0 : i + 1;
        gPadInputDialog.iCurrCol = i;
    }

    if (g_sJoypadInfo.joypad_in[PadNum] & SCE_PADRdown)
    {
        int curr_row = gPadInputDialog.iCurrRow;
        int curr_col = gPadInputDialog.iCurrCol;
        int max_col = gPadInputDialog.iMaxCharCol;
        int curr_pos = gPadInputDialog.iCurrInputPos;
        int max_char = gPadInputDialog.iMaxPadInput;
        char *p_str = gPadInputDialog.strPadInput;
        char *p_tab = gPadInputDialog.pCharTable;

        g_sJoypadInfo.joypad_in[PadNum] = 0;

        // The last place stays free for the end of the text
        if (curr_pos < max_char - 1)
        {
            p_str[curr_pos++] = p_tab[max_col * curr_row + curr_col];
            gPadInputDialog.iCurrInputPos = curr_pos;
        }
    }

    if (g_sJoypadInfo.joypad_in[PadNum] & SCE_PADRleft)
    {
        int curr_pos = gPadInputDialog.iCurrInputPos;
        char *p_str = gPadInputDialog.strPadInput;

        g_sJoypadInfo.joypad_in[PadNum] = 0;

        if (curr_pos > 0)
        {
            p_str[--curr_pos] = 0;
            gPadInputDialog.iCurrInputPos = curr_pos;
        }
    }

    return 0;
}

/*
================
IsNoControllers
================
*/
int IsNoControllers()
{
    if (g_sJoypadInfo.no_controller_f == 1)
    {
        return 1;
    }

    return 0;
}

/*
================
IsRowButtonPressed

Is any button of this pad held down? guess: "row" is "raw", the member that it reads
================
*/
int IsRowButtonPressed(int padnum)
{
    if (joypad_data.pad[padnum].raw)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonPressed

Has ProcessJoypad let any button of this pad through? The four functions for the arrows below read the same buttons, with that delay. Those for
the other buttons are true for one frame, when the button has just been pressed
================
*/
int IsButtonPressed(int padnum)
{
    if (g_sJoypadInfo.joypad_in[padnum])
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonLeftPressed
================
*/
int IsButtonLeftPressed(int padnum)
{
    if (g_sJoypadInfo.joypad_in[padnum] & SCE_PADLleft)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonRightPressed
================
*/
int IsButtonRightPressed(int padnum)
{
    if (g_sJoypadInfo.joypad_in[padnum] & SCE_PADLright)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonUpPressed
================
*/
int IsButtonUpPressed(int padnum)
{
    if (g_sJoypadInfo.joypad_in[padnum] & SCE_PADLup)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonDownPressed
================
*/
int IsButtonDownPressed(int padnum)
{
    if (g_sJoypadInfo.joypad_in[padnum] & SCE_PADLdown)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonCrossPressed
================
*/
int IsButtonCrossPressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADRdown)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonSquarePressed
================
*/
int IsButtonSquarePressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADRleft)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonCirclePressed
================
*/
int IsButtonCirclePressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADRright)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonTrianglePressed
================
*/
int IsButtonTrianglePressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADRup)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonStartPressed
================
*/
int IsButtonStartPressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADstart)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonSelectPressed
================
*/
int IsButtonSelectPressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADselect)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonL1Pressed
================
*/
int IsButtonL1Pressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADL1)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonL2Pressed
================
*/
int IsButtonL2Pressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADL2)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonR1Pressed
================
*/
int IsButtonR1Pressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADR1)
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonR2Pressed
================
*/
int IsButtonR2Pressed(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr;

    pad_ptr = &joypad_data.pad[padnum];

    if (pad_ptr->debounced & SCE_PADR2)
    {
        return 1;
    }

    return 0;
}

/*
================
IsUnLockButtonComboPressed

R1, R2 and cross held together
================
*/
int IsUnLockButtonComboPressed(int padnum)
{
    if ((joypad_data.pad[padnum].raw & SCE_PADR1) && (joypad_data.pad[padnum].raw & SCE_PADR2) && (joypad_data.pad[padnum].raw & SCE_PADRdown))
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonComboR1CrossPressed
================
*/
int IsButtonComboR1CrossPressed(int padnum)
{
    if ((joypad_data.pad[padnum].raw & SCE_PADR1) && (joypad_data.pad[padnum].raw & SCE_PADRdown))
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonComboR1SquarePressed
================
*/
int IsButtonComboR1SquarePressed(int padnum)
{
    if ((joypad_data.pad[padnum].raw & SCE_PADR1) && (joypad_data.pad[padnum].raw & SCE_PADRleft))
    {
        return 1;
    }

    return 0;
}

/*
================
IsButtonComboR1CirclePressed
================
*/
int IsButtonComboR1CirclePressed(int padnum)
{
    if ((joypad_data.pad[padnum].raw & SCE_PADR1) && (joypad_data.pad[padnum].raw & SCE_PADRright))
    {
        return 1;
    }

    return 0;
}

/*
================
ClearJoypadBuf

Forgets the buttons that ProcessJoypad let through for this pad, so that no other menu reacts to them
================
*/
void ClearJoypadBuf(int padnum)
{
    g_sJoypadInfo.joypad_in[padnum] = 0;
}

/*
================
ClearAllJoypadBuf
================
*/
void ClearAllJoypadBuf()
{
    for (int i = 0; i < 2; i++)
    {
        g_sJoypadInfo.joypad_in[i] = 0;
    }
}

/*
================
CopyJoypadBuf

Gives a pad the buttons of another one
================
*/
void CopyJoypadBuf(int iSrc, int iDest)
{
    if (iSrc != iDest)
    {
        g_sJoypadInfo.joypad_in[iDest] = g_sJoypadInfo.joypad_in[iSrc];
        joypad_data.pad[iDest].raw = joypad_data.pad[iSrc].raw;
        joypad_data.pad[iDest].debounced = joypad_data.pad[iSrc].debounced;
    }
}

/*
================
GetJoypadNum

How many pads are plugged in
================
*/
int GetJoypadNum()
{
    return g_sJoypadInfo.padnum;
}

/*
================
IsJoypadDisconnected
================
*/
int IsJoypadDisconnected(int PadNum)
{
    if (g_sJoypadInfo.pad_port[PadNum] == -1)
    {
        return 1;
    }

    return 0;
}

/*
================
IsJoypadBufEmpty
================
*/
int IsJoypadBufEmpty(int PadNum)
{
    if (!g_sJoypadInfo.joypad_in[PadNum])
    {
        return 1;
    }

    return 0;
}

/*
================
vibration_check

Turns the menu entry for this pad's vibration on or off, as its bit in shock_pad says
================
*/
void vibration_check(int pad)
{
    if ((shock_pad & (1 << pad)) == 0)
    {
        g_sCtrlConfig.iVibration[pad] = 0;
        g_sCtrlConfig.bVibEnable_f[pad] = 0;
        return;
    }

    g_sCtrlConfig.bVibEnable_f[pad] = 1;
}

/*
================
IsSoftReset

Are start and select held together? If so, the pad's buttons are cleared
================
*/
bool IsSoftReset(int pad)
{
    int padd;

    padd = joypad_data.pad[pad].raw;

    if ((padd & (SCE_PADstart | SCE_PADselect)) == (SCE_PADstart | SCE_PADselect))
    {
        joypad_data.pad[pad].raw = 0;
        joypad_data.pad[pad].debounced = 0;
        return true;
    }

    return false;
}
