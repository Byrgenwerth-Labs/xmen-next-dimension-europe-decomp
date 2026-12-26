// Practice.cpp -- practice mode: the moves of the characters and how their buttons are drawn, the counters of hits and damage, the pressed keys, and
// hidden messages

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "wad.h"
#include "sixty.h"
#include "two.h"
#include "header_inline.h"

#define NUM_KEYS 50                     // our name; the size of _KEY_DISPLAY.iKey_List
#define SHOUT_LENGTH 10                 // our name; the buttons of a hidden message

// place, step to the next sign, how many are shown at once and for how long
_KEY_DISPLAY g_Kd[2] = {
    { { 50, 410, 0, 0 }, { 30, 0, 0, 0 }, 19, 60, 0, 0, 0, 0, { 0 } },
    { { 50, 410, 0, 0 }, { 30, 0, 0, 0 }, 19, 60, 0, 0, 0, 0, { 0 } }
};
static int practice_hits;
static int practice_damage;
static int practice_total;
short gShoutOut_f;
short gShoutCurrButton;
unsigned long gShoutBuffer[SHOUT_LENGTH];
short gShoutSeqMatch;


short gShoutTime = 0;

// Five rows of buttons that show a hidden message; only the last button differs
unsigned long gShoutSeq1[SHOUT_LENGTH] = {
    SCE_PADL1, SCE_PADR1, SCE_PADR2, SCE_PADLup, SCE_PADR2, SCE_PADR1, SCE_PADL1, SCE_PADLdown,
    SCE_PADselect, SCE_PADRdown
};
unsigned long gShoutSeq2[SHOUT_LENGTH] = {
    SCE_PADL1, SCE_PADR1, SCE_PADR2, SCE_PADLup, SCE_PADR2, SCE_PADR1, SCE_PADL1, SCE_PADLdown,
    SCE_PADselect, SCE_PADRup
};
unsigned long gShoutSeq3[SHOUT_LENGTH] = {
    SCE_PADL1, SCE_PADR1, SCE_PADR2, SCE_PADLup, SCE_PADR2, SCE_PADR1, SCE_PADL1, SCE_PADLdown,
    SCE_PADselect, SCE_PADRleft
};
unsigned long gShoutSeq4[SHOUT_LENGTH] = {
    SCE_PADL1, SCE_PADR1, SCE_PADR2, SCE_PADLup, SCE_PADR2, SCE_PADR1, SCE_PADL1, SCE_PADLdown,
    SCE_PADselect, SCE_PADRright
};
unsigned long gShoutSeq5[SHOUT_LENGTH] = {
    SCE_PADL1, SCE_PADR1, SCE_PADR2, SCE_PADLup, SCE_PADR2, SCE_PADR1, SCE_PADL1, SCE_PADLdown,
    SCE_PADselect, SCE_PADR1
};

// Messages of the developers to their families and friends. Every character has 5 added, so that nobody finds them in the file; HelpShout takes it
// off
char gShout1[] = "xzrrjw1";
char gShout12[47] = "%~tz%fwj%ns%r~%ymtzlmyx%fsi%ns%r~%mjfwy%fq|f~x";
char gShout13[] = "2ofrjx";
char gShout2[44] = "r~%qnkj%nx%xnruqj1%gjhfzxj%fqq%ymfy%n%sjji1";
char gShout22[52] = "nx%yt%gj%|nym%~tz%y|t1%fsi%rf~gj%tsj%if~1%~tz%ymwjj";
char gShout23[50] = "ns%ymj%|mtqj%|nij%|twqi1%n%qt{j%~tz%lz~x%xt%rzhm1";
char gShout24[31] = "ymnx%nx%yt%ojs%fsi%xyjum1%kwtr";
char gShout25[16] = "2%gjs%ymj%pzyhm";
char gShout3[46] = "yt%fqq%ymj%mtyynjx1%lnrrnj%ymj%lttinjx%2%ujyj";
char gShout4[] = "hfsi~1";
char gShout42[30] = "n%gqt|%f%pnxx%zuts%~tzw%qnux1";
char gShout43[35] = "yt%ymfsp%~tz%ktw%fqq%tk%~tzw%qt{j1";
char gShout44[42] = "ymwtzlm%fqq%ymnx%ynrj%fsi%fqq%ymjxj%if~x1";
char gShout45[32] = "n%|nqq%qt{j%~tz%st|%fsi%fq|f~x3";
char gShout46[14] = "~tzw%mzxgfsi1";
char gShout47[] = "2ufzq";
char gShout5[32] = "jwn1%pnrn%t%fnxmnyjwz%2%gfwhqf~";

/*
================
LoadPracticeData

Clears the counters of both players at the start of a practice fight. In spite of its name it loads nothing
================
*/
void LoadPracticeData()
{
    int i;
    G_Object_Type *object_p;

    practice_player = human_player - 1;
    practice_opponent = dummy_player - 1;

    i = practice_player;
    object_p = &G_Objects[i + 1];

    hit_power[i] = 0;
    hit_total[i] = 0;
    object_p->combo_hits = 0;
    object_p->multi_hits = 0;
    object_p->multi_hit_anims = 0;
    object_p->multi_hit_new_f = 0;

    {
        int c;

        for (c = 0; c < 5; c++)
        {
            object_p->class_info[c] = 0;
        }

        object_p->override_max_f = 0;
    }

    i = practice_opponent;
    object_p = &G_Objects[i + 1];

    hit_power[i] = 0;
    hit_total[i] = 0;
    object_p->combo_hits = 0;
    object_p->multi_hits = 0;
    object_p->multi_hit_anims = 0;
    object_p->multi_hit_new_f = 0;

    {
        int c;

        for (c = 0; c < 5; c++)
        {
            object_p->class_info[c] = 0;
        }

        object_p->override_max_f = 0;
    }

    button_store_ind = 0;

    practice_hits = 0;
    practice_damage = 0;
    practice_total = 0;
}

/*
================
DisplayHitInfo

Draws how many hits the human player's last combo had, the damage of its last hit and that of all of them. Not in the pause, and not when the dummy
is played with a controller
================
*/
void DisplayHitInfo(int x, int y)
{
    char number[16];         // our name
    int word_offset = 0;     // our name; both offsets stay 0
    int offset = 0;          // our name

    if (game_paused_f)
    {
        return;
    }

    if (params2.game_mode == GAME_MODE_PRACTICE && g_Con.Practice.iDummy_On_Controller_f)
    {
        return;
    }

    Hide_Panel_f = 1;

    if (G_Objects[human_player].combo_hits + G_Objects[human_player].multi_hits || G_Objects[human_player].current_move == THROW_MOVE)
    {
        if (G_Objects[human_player].combo_hits + G_Objects[human_player].multi_hits > 0)
        {
            practice_hits = G_Objects[human_player].combo_hits + G_Objects[human_player].multi_hits;
            practice_damage = hit_power[human_player - 1];
            practice_total = hit_total[human_player - 1];
        }
        else
        {
            practice_hits = 1;
            practice_damage = hit_power[human_player - 1];
            practice_total = hit_total[human_player - 1];
        }
    }

    // a negative number is an RGB colour: yellow for the words, grey for the numbers
    PrintString(x + word_offset + offset, y, -0xFFFF00, 1, ingame_text[59]);        // "Hits"

    if (practice_hits > 999)
    {
        practice_hits = 999;
    }

    temp = practice_hits;
    number[0] = temp / 100 + '0';
    temp = temp % 100;
    number[1] = temp / 10 + '0';
    temp = temp % 10;
    number[2] = temp + '0';
    number[3] = 0;

    PrintString(x + 120 + offset, y, -0x808080, 1, number);

    y += 20;

    PrintString(x + word_offset + offset, y, -0xFFFF00, 1, ingame_text[60]);        // "Damage"

    temp = practice_damage;
    number[0] = temp / 10000 + '0';
    temp = temp % 10000;
    number[1] = temp / 1000 + '0';
    temp = temp % 1000;
    number[2] = temp / 100 + '0';
    temp = temp % 100;
    number[3] = temp / 10 + '0';
    temp = temp % 10;
    number[4] = temp + '0';
    number[5] = 0;

    PrintString(x + 120 + offset, y, -0x808080, 1, number);

    y += 20;

    PrintString(x + word_offset + offset, y, -0xFFFF00, 1, ingame_text[61]);        // "Total"

    if (practice_total > 99999)
    {
        practice_total = 99999;
    }

    temp = practice_total;
    number[0] = temp / 10000 + '0';
    temp = temp % 10000;
    number[1] = temp / 1000 + '0';
    temp = temp % 1000;
    number[2] = temp / 100 + '0';
    temp = temp % 100;
    number[3] = temp / 10 + '0';
    temp = temp % 10;
    number[4] = temp + '0';
    number[5] = 0;

    PrintString(x + 120 + offset, y, -0x808080, 1, number);
}

/*
================
StoreNewShoutButton

Adds the pressed buttons to gShoutBuffer, unless they are still the same as before. From the tenth on only the last place changes
================
*/
void StoreNewShoutButton(u_long button)
{
    if (button == 0)
    {
        return;
    }
    gShoutBuffer[gShoutCurrButton] = button;

    if (gShoutCurrButton && gShoutBuffer[gShoutCurrButton] == gShoutBuffer[gShoutCurrButton - 1])
    {
        return;
    }
    gShoutCurrButton++;
    if (gShoutCurrButton >= SHOUT_LENGTH - 1)
    {
        gShoutCurrButton = SHOUT_LENGTH - 1;
    }
}

/*
================
ResetShoutBufferStore

Forgets the buttons that were stored
================
*/
void ResetShoutBufferStore()
{
    int i;

    for (i = 0; i < SHOUT_LENGTH; i++)
    {
        gShoutBuffer[i] = 0;
    }
}

/*
================
CheckShoutBufferMatch

Do the stored buttons show the hidden message seq, 0 to 4?
================
*/
int CheckShoutBufferMatch(int seq)
{
    u_long *pSeq;
    int i;

    switch (seq)
    {
    case 0:
        pSeq = gShoutSeq1;
        break;
    case 1:
        pSeq = gShoutSeq2;
        break;
    case 2:
        pSeq = gShoutSeq3;
        break;
    case 3:
        pSeq = gShoutSeq4;
        break;
    case 4:
        pSeq = gShoutSeq5;
        break;
    default:
        pSeq = gShoutSeq1;
        break;
    }

    if (gShoutCurrButton == SHOUT_LENGTH - 1)
    {
        for (i = 0; i < SHOUT_LENGTH; i++)
        {
            if (gShoutBuffer[i] != pSeq[i])
            {
                return 0;
            }
        }
        return 1;
    }

    return 0;
}

/*
================
UpdatePractice2Mode

Runs once a frame: takes over what the menu of the practice mode has set, and draws the pressed keys and the counters. When Cyclops has a combo of 40
hits against Phoenix, the five rows of buttons show a hidden message for 500 frames; for each row there are 3 seconds
================
*/
void UpdatePractice2Mode()
{
    int i;

    if (gDisplayMove == 1 && params2.game_mode == GAME_MODE_PRACTICE && g_Con.iState == IGM_STATE_CLOSED)
    {
        Do_New_Key_Press_Display(human_player - 1, g_Kd[human_player - 1].vecBase_Pos[0], g_Kd[human_player - 1].vecBase_Pos[1]);
    }

    if (gPracticeInfo.fullSupers == 1)
    {
        gInfiniteSupers_f = 1;
    }
    else
    {
        gInfiniteSupers_f = 0;
    }

    if (gPracticeInfo.action == 0)
    {
        G_Objects[dummy_player].test_state = 0;
    }
    else if (gPracticeInfo.action == 1)
    {
        G_Objects[dummy_player].test_state = 1;
    }
    else if (gPracticeInfo.action == 2)
    {
        G_Objects[dummy_player].test_state = 2;
    }

    if (gPracticeInfo.block == 0)
    {
        G_Flags2.block_type = 0;
    }
    else if (gPracticeInfo.block == 1)
    {
        G_Flags2.block_type = 1;
    }

    if (gPracticeInfo.block == 2)
    {
        G_Flags2.block_type = 2;
    }

    if (gPracticeInfo.display == 0 || gPracticeInfo.display == 1)
    {
        if (human_player == 1)
        {
            DisplayHitInfo(390, 40);
        }
        else
        {
            DisplayHitInfo(35, 40);
        }
    }

    if (G_Objects[human_player].character_type == 0 && G_Objects[dummy_player].character_type == 5 && practice_hits == 40)
    {
        if (gShoutOut_f)
        {
            ShoutOut();

            gShoutTime--;
            if (gShoutTime < 0)
            {
                gShoutOut_f = 0;
            }
        }
        else
        {
            if (gShoutCurrButton > 0)
            {
                gShoutTime--;
            }
            if (gShoutTime < 0)
            {
                gShoutTime = 180;

                ResetShoutBufferStore();

                gShoutCurrButton = 0;
            }

            StoreNewShoutButton(G_Objects[human_player].padd);
            for (i = 0; i < 5; i++)
            {
                if (CheckShoutBufferMatch(i))
                {
                    gShoutOut_f = 1;
                    gShoutTime = 500;
                    gShoutSeqMatch = i;
                }
            }
        }
    }
}

/*
================
HelpShout

Makes a hidden message readable
================
*/
void HelpShout(char *buff)
{
    while (*buff)
    {
        *buff -= 5;
        buff++;
    }
}

/*
================
ShoutOut

Draws the hidden message that was found
================
*/
void ShoutOut()
{
    char temp[255];

    strcpy(temp, gShout1);
    HelpShout(temp);

    switch (gShoutSeqMatch)
    {
    case 0:
        strcpy(temp, gShout1);
        HelpShout(temp);
        PrintStringCentered(0, -60, -0x8C6420, 0, temp);

        strcpy(temp, gShout12);
        HelpShout(temp);
        PrintStringCentered(0, -45, -0x781478, 0, temp);

        strcpy(temp, gShout13);
        HelpShout(temp);
        PrintStringCentered(0, -30, -0x141482, 0, temp);
        break;
    case 1:
        strcpy(temp, gShout2);
        HelpShout(temp);
        PrintStringCentered(0, -60, -0x781478, 0, temp);

        strcpy(temp, gShout22);
        HelpShout(temp);
        PrintStringCentered(0, -50, -0x781478, 0, temp);

        strcpy(temp, gShout23);
        HelpShout(temp);
        PrintStringCentered(0, -40, -0x781478, 0, temp);

        strcpy(temp, gShout24);
        HelpShout(temp);
        PrintStringCentered(0, -30, -0x781478, 0, temp);

        strcpy(temp, gShout25);
        HelpShout(temp);
        PrintStringCentered(0, -20, -0x781478, 0, temp);
        break;
    case 2:
        strcpy(temp, gShout3);
        HelpShout(temp);
        PrintStringCentered(0, -60, -0x781478, 0, temp);
        break;
    case 3:
        strcpy(temp, gShout4);
        HelpShout(temp);
        PrintStringCentered(0, -60, -0x781478, 0, temp);

        strcpy(temp, gShout42);
        HelpShout(temp);
        PrintStringCentered(0, -45, -0x781478, 0, temp);

        strcpy(temp, gShout43);
        HelpShout(temp);
        PrintStringCentered(0, -35, -0x781478, 0, temp);

        strcpy(temp, gShout44);
        HelpShout(temp);
        PrintStringCentered(0, -25, -0x781478, 0, temp);

        strcpy(temp, gShout45);
        HelpShout(temp);
        PrintStringCentered(0, -15, -0x781478, 0, temp);

        strcpy(temp, gShout46);
        HelpShout(temp);
        PrintStringCentered(0, 0, -0x781478, 0, temp);

        strcpy(temp, gShout47);
        HelpShout(temp);
        PrintStringCentered(0, 10, -0x781478, 0, temp);
        break;
    case 4:
        strcpy(temp, gShout5);
        HelpShout(temp);
        PrintStringCentered(0, -60, -0x781478, 0, temp);
        break;
    }
}

/*
================
Do_New_Key_Press_Display

Adds the buttons that a player has just pressed to the row of keys on the screen and draws the row. iKey_List is a ring of 50 places that holds
numbers of InGame_Text, where the signs of the buttons are. The row vanishes when nothing was pressed for iDisplayed_Time frames
================
*/
void Do_New_Key_Press_Display(int iPlayer, int iBase_x, int iBase_y)
{
    int ii;
    int iCurrent_Slot;
    int iNext_Slot;
    int iPos_x;
    int iPos_y;
    PAD_CONTROL_DATA *pGPad;
    KEY_DISPLAY *Kd = &g_Kd[iPlayer];

    if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        if (g_Con.Practice.Options_Menu.pList_Hor_Id[2].iIndex == 0)
        {
            Kd->iDisplayed_Count = 0;
            Kd->iIndex_Start = 0;
            Kd->iIndex_End = 0;
        }
    }

    pGPad = &joypad_data.pad[iPlayer];

    iPos_x = iBase_x;
    iPos_y = iBase_y;

    iNext_Slot = Kd->iIndex_End;
    iNext_Slot++;
    iNext_Slot %= NUM_KEYS;

    if (pGPad->debounced & SCE_PADL1)
    {
        Kd->iKey_List[Kd->iIndex_End] = 59;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    if (pGPad->debounced & SCE_PADL2)
    {
        Kd->iKey_List[Kd->iIndex_End] = 60;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    if (pGPad->debounced & SCE_PADR1)
    {
        Kd->iKey_List[Kd->iIndex_End] = 61;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    if (pGPad->debounced & SCE_PADR2)
    {
        Kd->iKey_List[Kd->iIndex_End] = 62;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    if (pGPad->debounced & SCE_PADRleft)
    {
        Kd->iKey_List[Kd->iIndex_End] = 54;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    if (pGPad->debounced & SCE_PADRup)
    {
        Kd->iKey_List[Kd->iIndex_End] = 43;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    if (pGPad->debounced & SCE_PADRdown)
    {
        Kd->iKey_List[Kd->iIndex_End] = 44;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    if (pGPad->debounced & SCE_PADRright)
    {
        Kd->iKey_List[Kd->iIndex_End] = 53;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    // two directions together have a sign of their own; a single one is added, too, when the other of the two is let go
    if (((pGPad->debounced & SCE_PADLleft) && (pGPad->debounced & SCE_PADLdown)) || ((pGPad->raw & SCE_PADLdown) && (pGPad->debounced & SCE_PADLleft))
            || ((pGPad->raw & SCE_PADLleft) && (pGPad->debounced & SCE_PADLdown)))
    {
        Kd->iKey_List[Kd->iIndex_End] = 63;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }
    else if (((pGPad->debounced & SCE_PADLright) && (pGPad->debounced & SCE_PADLdown))
            || ((pGPad->raw & SCE_PADLdown) && (pGPad->debounced & SCE_PADLright))
            || ((pGPad->raw & SCE_PADLright) && (pGPad->debounced & SCE_PADLdown)))
    {
        Kd->iKey_List[Kd->iIndex_End] = 64;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }
    else if ((pGPad->debounced & SCE_PADLdown)
            || ((pGPad->raw & SCE_PADLdown) && !(pGPad->raw & SCE_PADLright) && (Kd->iPrev_Pad & SCE_PADLdown) && (Kd->iPrev_Pad & SCE_PADLright))
            || ((pGPad->raw & SCE_PADLdown) && !(pGPad->raw & SCE_PADLleft) && (Kd->iPrev_Pad & SCE_PADLdown) && (Kd->iPrev_Pad & SCE_PADLleft)))
    {
        Kd->iKey_List[Kd->iIndex_End] = 56;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }
    else if ((pGPad->debounced & SCE_PADLleft)
            || ((pGPad->raw & SCE_PADLleft) && !(pGPad->raw & SCE_PADLdown) && (Kd->iPrev_Pad & SCE_PADLleft) && (Kd->iPrev_Pad & SCE_PADLdown)))
    {
        Kd->iKey_List[Kd->iIndex_End] = 57;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }
    else if ((pGPad->debounced & SCE_PADLright)
            || ((pGPad->raw & SCE_PADLright) && !(pGPad->raw & SCE_PADLdown) && (Kd->iPrev_Pad & SCE_PADLright) && (Kd->iPrev_Pad & SCE_PADLdown)))
    {
        Kd->iKey_List[Kd->iIndex_End] = 58;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    if (pGPad->debounced & SCE_PADLup)
    {
        Kd->iKey_List[Kd->iIndex_End] = 55;
        Kd->iIndex_End = iNext_Slot;
        iNext_Slot++;
        iNext_Slot %= NUM_KEYS;
    }

    for (ii = 0; ii < NUM_KEYS; ii++)
    {
        iCurrent_Slot = (Kd->iIndex_Start + ii) % NUM_KEYS;

        if (iCurrent_Slot == Kd->iIndex_End)
        {
            break;
        }

        if (ii >= Kd->iMax_Displayed)
        {
            Kd->iIndex_Start++;
            Kd->iIndex_Start %= NUM_KEYS;
            break;
        }

        PrintStringCentered(iPos_x, iPos_y, 128, 1, InGame_Text[Kd->iKey_List[iCurrent_Slot]]);

        iPos_x += Kd->vecSpace_Pos[0];
    }

    if (pGPad->debounced)
    {
        Kd->iDisplayed_Count = Kd->iDisplayed_Time;
    }
    else
    {
        Kd->iDisplayed_Count--;
        if (Kd->iDisplayed_Count < 0)
        {
            Kd->iDisplayed_Count = 0;
            Kd->iIndex_Start = 0;
            Kd->iIndex_End = 0;
        }
    }

    Kd->iPrev_Pad = pGPad->raw;
}
