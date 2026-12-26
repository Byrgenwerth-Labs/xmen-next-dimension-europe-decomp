// joypadShared.cpp -- the pads as the menus use them: which buttons were just pressed, whether a pad is plugged in, and entering a name

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "sixty.h"
#include "two.h"
#include "header_inline.h"

// The four settings of the buttons that the menu offers, for square, triangle, cross, circle, R1, R2, L1 and L2 in the first
JOYPADDEF preset_joypads[4] = {
    { SCE_PADRleft, SCE_PADRup, SCE_PADRdown, SCE_PADRright, SCE_PADR1, SCE_PADR2, SCE_PADL1, SCE_PADL2 },
    { SCE_PADRleft, SCE_PADRdown, SCE_PADRup, SCE_PADRright, SCE_PADL1, SCE_PADR1, SCE_PADR2, SCE_PADL2 },
    { SCE_PADRup, SCE_PADRright, SCE_PADRleft, SCE_PADRdown, SCE_PADR1, SCE_PADL1, SCE_PADR2, SCE_PADL2 },
    { SCE_PADL1, SCE_PADRleft, SCE_PADR1, SCE_PADRup, SCE_PADRdown, SCE_PADRright, SCE_PADL2, SCE_PADR2 }
};
JOYPADDEF custom_joypads[2] = {
    { SCE_PADRup, SCE_PADRleft, SCE_PADRright, SCE_PADRdown, SCE_PADL2, SCE_PADL1, SCE_PADR2, SCE_PADR1 },
    { SCE_PADRup, SCE_PADRleft, SCE_PADRright, SCE_PADRdown, SCE_PADL2, SCE_PADL1, SCE_PADR2, SCE_PADR1 }
};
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

Reads the pads for the menus, once per frame. joypad_in gets the buttons that were just pressed, and again and again those that are held
(PAD_CONTROL_DATA::repeat). A direction of the left stick is let through in one frame of eleven
================
*/
void ProcessJoypad()
{
    PAD_GENERAL_DATA *general_ptr;
    int stick_buttons;              // our name
    static int stick_delay = 0;     // our name

    stick_delay++;

    if (stick_delay > 10)
    {
        stick_delay = 0;
    }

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
        stick_buttons = 0;
        Update_Analogue_Navigation(i, &stick_buttons);

        if (joypad_data.pad[i].repeat)
        {
            g_sJoypadInfo.joypad_in[i] = joypad_data.pad[i].repeat;
        }
        else
        {
            g_sJoypadInfo.joypad_in[i] = 0;
        }

        if (stick_buttons && !stick_delay)
        {
            g_sJoypadInfo.joypad_in[i] |= stick_buttons;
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
    else
    {
        return 0;
    }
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
    else
    {
        return 0;
    }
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

Has ProcessJoypad let any button of this pad through? With -1 for padnum: of either pad
================
*/
int IsButtonPressed(int padnum)
{
    if (padnum == -1)
    {
        for (padnum = 0; padnum < 2; padnum++)
        {
            if (g_sJoypadInfo.joypad_in[padnum])
            {
                return 1;
            }
        }
    }
    else
    {
        if (g_sJoypadInfo.joypad_in[padnum])
        {
            return 1;
        }
    }

    return 0;
}

/*
================
func_001382E8

Any of the four directions. This function and the four behind it read what ProcessJoypad let through, so a button that is held counts again and
again. Those for the other buttons are true for one frame, when the button has just been pressed. All of them take -1 for both pads
================
*/
int func_001382E8(int padnum)
{
    return func_00139040(padnum, SCE_PADLleft | SCE_PADLright | SCE_PADLup | SCE_PADLdown);
}

/*
================
IsButtonLeftPressed
================
*/
int IsButtonLeftPressed(int padnum)
{
    return func_00139040(padnum, SCE_PADLleft);
}

/*
================
IsButtonRightPressed
================
*/
int IsButtonRightPressed(int padnum)
{
    return func_00139040(padnum, SCE_PADLright);
}

/*
================
IsButtonUpPressed
================
*/
int IsButtonUpPressed(int padnum)
{
    return func_00139040(padnum, SCE_PADLup);
}

/*
================
IsButtonDownPressed
================
*/
int IsButtonDownPressed(int padnum)
{
    return func_00139040(padnum, SCE_PADLdown);
}

/*
================
IsButtonCrossPressed
================
*/
int IsButtonCrossPressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADRdown);
}

/*
================
IsButtonSquarePressed
================
*/
int IsButtonSquarePressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADRleft);
}

/*
================
IsButtonCirclePressed
================
*/
int IsButtonCirclePressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADRright);
}

/*
================
IsButtonTrianglePressed
================
*/
int IsButtonTrianglePressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADRup);
}

/*
================
IsButtonStartPressed
================
*/
int IsButtonStartPressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADstart);
}

/*
================
IsButtonSelectPressed
================
*/
int IsButtonSelectPressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADselect);
}

/*
================
IsButtonL1Pressed
================
*/
int IsButtonL1Pressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADL1);
}

/*
================
IsButtonL2Pressed
================
*/
int IsButtonL2Pressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADL2);
}

/*
================
IsButtonR1Pressed
================
*/
int IsButtonR1Pressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADR1);
}

/*
================
IsButtonR2Pressed
================
*/
int IsButtonR2Pressed(int padnum)
{
    return func_001390F8(padnum, SCE_PADR2);
}

/*
================
func_00138798

Cross, as in IsButtonCrossPressed. The menus take this one for "yes"
================
*/
int func_00138798(int padnum)
{
    return func_001390F8(padnum, SCE_PADRdown);
}

/*
================
func_001387E8

Triangle, as in IsButtonTrianglePressed. The menus take this one for "back"
================
*/
int func_001387E8(int padnum)
{
    return func_001390F8(padnum, SCE_PADRup);
}

/*
================
IsUnLockButtonComboPressed

R1, R2 and cross held together, on this pad or, with -1, on one of the two
================
*/
int IsUnLockButtonComboPressed(int padnum)
{
    int buttons = SCE_PADR1 | SCE_PADR2 | SCE_PADRdown;    // our name
    int first;      // our name
    int last;       // our name

    if (padnum == -1)
    {
        first = 0;
        last = 1;
    }
    else
    {
        first = last = padnum;
    }

    for (padnum = first; padnum <= last; padnum++)
    {
        if ((joypad_data.pad[padnum].raw & buttons) == buttons)
        {
            return 1;
        }
    }

    return 0;
}

/*
================
IsButtonComboR1CrossPressed

Cross pressed while R1 is held
================
*/
int IsButtonComboR1CrossPressed(int padnum)
{
    return func_001391B8(padnum, SCE_PADR1, SCE_PADRdown);
}

/*
================
IsButtonComboR1SquarePressed
================
*/
int IsButtonComboR1SquarePressed(int padnum)
{
    return func_001391B8(padnum, SCE_PADR1, SCE_PADRleft);
}

/*
================
IsButtonComboR1CirclePressed
================
*/
int IsButtonComboR1CirclePressed(int padnum)
{
    return func_001391B8(padnum, SCE_PADR1, SCE_PADRright);
}

/*
================
ClearJoypadBuf

Forgets the buttons that this pad has just got, so that no other menu reacts to them
================
*/
void ClearJoypadBuf(int padnum)
{
    PAD_CONTROL_DATA *pad_ptr = &joypad_data.pad[padnum];

    g_sJoypadInfo.joypad_in[padnum] = 0;
    pad_ptr->debounced = 0;
}

/*
================
ClearAllJoypadBuf
================
*/
void ClearAllJoypadBuf()
{
    PAD_CONTROL_DATA *pad_ptr;

    for (int i = 0; i < 2; i++)
    {
        g_sJoypadInfo.joypad_in[i] = 0;
        pad_ptr = &joypad_data.pad[i];
        pad_ptr->debounced = 0;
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
    if (iSrc == iDest)
    {
        return;
    }

    // BUG: no number is below 0 and above 1, so these two tests never keep a wrong pad out
    if (iSrc < 0 && iSrc >= 2)
    {
        return;
    }

    if (iDest < 0 && iDest >= 2)
    {
        return;
    }

    g_sJoypadInfo.joypad_in[iDest] = g_sJoypadInfo.joypad_in[iSrc];
    joypad_data.pad[iDest].raw = joypad_data.pad[iSrc].raw;
    joypad_data.pad[iDest].debounced = joypad_data.pad[iSrc].debounced;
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
    }

    if (shock_pad & (1 << pad))
    {
        g_sCtrlConfig.bVibEnable_f[pad] = 1;
    }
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

    if ((padd & SCE_PADselect) && (padd & SCE_PADstart))
    {
        joypad_data.pad[pad].raw = 0;
        joypad_data.pad[pad].debounced = 0;
        return true;
    }

    return false;
}

/*
================
func_00138EA0

The buttons that were just pressed on this pad, or with -1 on both together
================
*/
int func_00138EA0(int padnum)
{
    if (padnum == -1)
    {
        int buttons = 0;    // our name

        for (padnum = 0; padnum < 2; padnum++)
        {
            buttons |= joypad_data.pad[padnum].debounced;
        }

        return buttons;
    }
    else
    {
        return joypad_data.pad[padnum].debounced;
    }
}

/*
================
func_00138F70

The buttons that are held on this pad, or with -1 on both together
================
*/
int func_00138F70(int padnum)
{
    if (padnum == -1)
    {
        int buttons = 0;    // our name

        for (padnum = 0; padnum < 2; padnum++)
        {
            buttons |= joypad_data.pad[padnum].raw;
        }

        return buttons;
    }
    else
    {
        return joypad_data.pad[padnum].raw;
    }
}

/*
================
func_00139040

Has ProcessJoypad let one of these buttons through, for this pad or, with -1, for one of the two?
================
*/
int func_00139040(register int padnum, register int buttons)
{
    int first;      // our name
    int last;       // our name

    if (padnum == -1)
    {
        first = 0;
        last = 1;
    }
    else
    {
        first = last = padnum;
    }

    for (padnum = first; padnum <= last; padnum++)
    {
        if (buttons & g_sJoypadInfo.joypad_in[padnum])
        {
            return 1;
        }
    }

    return 0;
}

/*
================
func_001390F8

Was one of these buttons just pressed, on this pad or, with -1, on one of the two?
================
*/
int func_001390F8(register int padnum, register int buttons)
{
    int first;      // our name
    int last;       // our name
    PAD_CONTROL_DATA *pad_ptr;

    if (padnum == -1)
    {
        first = 0;
        last = 1;
    }
    else
    {
        first = last = padnum;
    }

    for (padnum = first; padnum <= last; padnum++)
    {
        pad_ptr = &joypad_data.pad[padnum];

        if (pad_ptr->debounced & buttons)
        {
            return 1;
        }
    }

    return 0;
}

/*
================
func_001391B8

Was button just pressed while held_button was held, on this pad or, with -1, on one of the two?
================
*/
int func_001391B8(register int padnum, register int held_button, register int button)
{
    int first;      // our name
    int last;       // our name

    if (padnum == -1)
    {
        first = 0;
        last = 1;
    }
    else
    {
        first = last = padnum;
    }

    for (padnum = first; padnum <= last; padnum++)
    {
        if ((joypad_data.pad[padnum].raw & held_button) && (joypad_data.pad[padnum].debounced & button))
        {
            return 1;
        }
    }

    return 0;
}
