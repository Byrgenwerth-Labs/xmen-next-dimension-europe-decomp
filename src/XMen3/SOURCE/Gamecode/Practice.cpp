// Practice.cpp -- practice mode: the moves of the characters and how their buttons are drawn, the counters of hits and damage, the pressed keys, and
// hidden messages

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "wad.h"

#define NUM_KEYS 50                     // our name; the size of _KEY_DISPLAY.iKey_List
#define SHOUT_LENGTH 10                 // our name; the buttons of a hidden message

int practice_flag = 0;
int practice_info = 2;
// place, step to the next sign, how many are shown at once and for how long
_KEY_DISPLAY g_Kd[2] = {
    { { 50, 410, 0, 0 }, { 30, 0, 0, 0 }, 19, 60, 0, 0, 0, 0, { 0 } },
    { { 50, 410, 0, 0 }, { 30, 0, 0, 0 }, 19, 60, 0, 0, 0, 0, { 0 } }
};
char *practext[] = { "Crap Text" };
int fireball_forward[3] = { SCE_PADLdown, SCE_PADLdown | SCE_PADLright, SCE_PADLright };
int fireball_backward[3] = { SCE_PADLdown, SCE_PADLdown | SCE_PADLleft, SCE_PADLleft };
int halfcircle[3] = { SCE_PADLleft, SCE_PADLdown, SCE_PADLright };
int fullcircle[4] = { SCE_PADLright, SCE_PADLdown, SCE_PADLleft, SCE_PADLup };
int uppercut[3] = { SCE_PADLright, SCE_PADLdown, SCE_PADLright };
// Short texts that are kept in a number, the first character in the lowest byte, and given to PrintString by their address. The font has the buttons
// at characters like these: * cross, & circle, ( square, ) triangle
int LARGE_FONT_K1 = '*';
int LARGE_FONT_K2 = '&';
int LARGE_FONT_P1 = '(';
int LARGE_FONT_P2 = ')';
int plus_left_text = '+' | ('<' << 8);
int plus_right_text = '+' | ('>' << 8);
int plus_up_text = '+' | ('^' << 8);
int plus_down_text = '+' | ('#' << 8);
short left_text = '<';
short right_text = '>';
short up_text = '^';
short down_text = '#';
char *crouch_text = "[C]";
short block_text = '$';
short comma_text = ',';
short plus_text = '+';
short arrow_up_text = '^';
short arrow_down_text = '#';
char *complete_text = "[OK]";
short fireball_text = 1;
int uppercut_text = '>' | ('+' << 8) | (1 << 16);
short half_circle_text = 2;
short full_circle_text = 3;
short charge_underline_text = '/';
int practice_controls = 0;
int practice_active = 0;
int charge_flag = 0;
int charge_count = 0;
int playback_index = 0;
int playback_wait = 0;
int button_table[8] = { 'L', 'R', 'L', 'R', ')', '&', '*', '(' };     // for the lowest bits of the pad, SCE_PADL2 to SCE_PADRleft
PRACTEXTDEF *practice_text_data[4];
PRACBUTTDEF *practice_buttons_data[4];
int last_practice_info;
int last_practice_player;
int last_practice_opponent;
PRACHEADDEF *practice_load_addr[4];
int plus_cross_text;
int plus_square_text;
int plus_triangle_text;
int plus_circle_text;
int plus_r1_text;
int plus_r2_text;
int cross_text;
int square_text;
int triangle_text;
int circle_text;
int r1_text;
int r2_text;
int combo_buffer[16];
static int practice_hits;
static int practice_damage;
static int practice_total;
short gShoutOut_f;
short gShoutCurrButton;
unsigned long gShoutBuffer[SHOUT_LENGTH];
short gShoutSeqMatch;

/*
================
SetButtonConfig

Sets the texts for the six attack buttons, cross_text and so on, to what the human player has chosen in the controller menu. Those with plus_ have a
"+" in front
================
*/
void SetButtonConfig()
{
    int i;
    JOYPADDEF *pad;

    plus_cross_text = '+' | (LARGE_FONT_K1 << 8);
    plus_square_text = '+' | (LARGE_FONT_P1 << 8);
    plus_triangle_text = '+' | (LARGE_FONT_P2 << 8);
    plus_circle_text = '+' | (LARGE_FONT_K2 << 8);

    cross_text = LARGE_FONT_K1;
    square_text = LARGE_FONT_P1;
    triangle_text = LARGE_FONT_P2;
    circle_text = LARGE_FONT_K2;

    if (params2.param_player_info[human_player - 1].control_conf == 4)
    {
        pad = &custom_joypads[practice_player];
    }
    else
    {
        pad = &preset_joypads[params2.param_player_info[practice_player].control_conf];
    }

    for (i = 0; i < 8; i++)
    {
        if ((pad->punch1 >> i) & 1)
        {
            square_text = button_table[i];
            plus_square_text = '+' | (button_table[i] << 8);

            break;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if ((pad->punch2 >> i) & 1)
        {
            triangle_text = button_table[i];
            plus_triangle_text = '+' | (button_table[i] << 8);

            break;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if ((pad->punch3 >> i) & 1)
        {
            r1_text = button_table[i];
            plus_r1_text = '+' | (button_table[i] << 8);

            break;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if ((pad->kick1 >> i) & 1)
        {
            cross_text = button_table[i];
            plus_cross_text = '+' | (button_table[i] << 8);

            break;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if ((pad->kick2 >> i) & 1)
        {
            circle_text = button_table[i];
            plus_circle_text = '+' | (button_table[i] << 8);

            break;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if ((pad->kick3 >> i) & 1)
        {
            r2_text = button_table[i];
            plus_r2_text = '+' | (button_table[i] << 8);

            break;
        }
    }
}

/*
================
SetComboInfo

Points combo_buttons and combo_names of a player at the entry combo_index of the character's list: 10 numbers and 32 characters each
================
*/
void SetComboInfo(int player)
{
    combo_buttons[player] = &practice_buttons_data[player]->buttons[combo_index[player] * 10];
    combo_names[player] = &practice_text_data[player]->names[combo_index[player] * 32];

    printf("Set combo set: %s\n", combo_names[player]);
}

/*
================
InsertCombo

Does one step of a move for the human player: val is a button mask, or a negative number for a row of directions: -1 and -2 a quarter circle forward
or back, -3 a half and -4 a full circle, -5 an uppercut, -10 no button, -11 another frame of the animation. Returns the number of inputs
================
*/
int InsertCombo(int val)
{
    G_Object_Type *object_p;
    int c;
    int len = 0;
    int padd;

    object_p = &G_Objects[human_player];

    switch (val)
    {
    case -11:
        object_p->animation_info.frame = 20;
        break;
    case -10:
        do_combo(human_player - 1, object_p, 0);
        len++;

        break;
    case -1:
        for (c = 0; c < 3; c++)
        {
            padd = fireball_forward[c];
            do_combo(human_player - 1, object_p, padd);
            len++;
        }

        break;
    case -2:
        for (c = 0; c < 3; c++)
        {
            padd = fireball_backward[c];
            do_combo(human_player - 1, object_p, padd);
            len++;
        }

        break;
    case -5:
        for (c = 0; c < 3; c++)
        {
            padd = uppercut[c];
            if ((padd & joy_crouch) && padd > 0)
            {
                object_p->state = STATE_CROUCHING;
                set_high_low_state(object_p);
                padd &= ~joy_crouch;
            }
            do_combo(human_player - 1, object_p, padd);

            len++;
        }

        break;
    case -3:
        for (c = 0; c < 3; c++)
        {
            padd = halfcircle[c];
            if ((padd & joy_crouch) && padd > 0)
            {
                object_p->state = STATE_CROUCHING;
                set_high_low_state(object_p);
                padd &= ~joy_crouch;
            }
            do_combo(human_player - 1, object_p, padd);

            len++;
        }

        break;
    case -4:
        for (c = 0; c < 4; c++)
        {
            padd = fullcircle[c];
            if ((padd & joy_crouch) && padd > 0)
            {
                object_p->state = STATE_CROUCHING;
                set_high_low_state(object_p);
                padd &= ~joy_crouch;
            }
            do_combo(human_player - 1, object_p, padd);

            len++;
        }

        break;
    case -6:
        break;
    case -7:
        break;
    case -8:
        break;
    case -9:
        break;
    default:
        padd = val;

        if ((padd & joy_jump) && padd > 0 && object_p->current_buttons_level == 0)
        {
            object_p->state = STATE_IN_AIR;
            set_high_low_state(object_p);
            padd &= ~joy_jump;
        }

        do_combo(human_player - 1, object_p, padd);

        len++;

        break;
    }
    return len;
}

/*
================
LoadPracticeData

Loads the lists of moves of both characters behind everything else in LOW_MEM, clears the counters of both players and begins with the move
combo_index of the human player's character
================
*/
void LoadPracticeData()
{
    int i;
    int length;
    char *ptr;                          // set, but never used
    G_Object_Type *object_p;

    practice_player = human_player - 1;
    practice_opponent = dummy_player - 1;

    i = practice_player;
    object_p = &G_Objects[i + 1];

    {
        practice_load_addr[i] = (PRACHEADDEF *) Memory_CurrentBlock(LOW_MEM);

        length = BlockedLoadFile(practice_files[object_p->character_type], (char *) practice_load_addr[i]);

        practice_text_data[i] = (PRACTEXTDEF *) practice_load_addr[i]->data;
        // behind the texts: text_size doesn't count the number in front of them
        practice_buttons_data[i] = (PRACBUTTDEF *) &practice_load_addr[i]->data[practice_load_addr[i]->text_size + sizeof(int)];

        if (practice_text_data[i]->count != practice_buttons_data[i]->count)
        {
            printf("Err - Non matching practice information\n");
        }

        ptr = practice_text_data[i]->names;

        // the file is there already; this only makes the block belong to somebody
        MEMORY_ALLOC(LOW_MEM, length, 803);

        hit_power[i] = 0;
        hit_total[i] = 0;
        G_Objects[i + 1].combo_hits = 0;

        {
            int c;

            for (c = 0; c < 5; c++)
            {
                G_Objects[i + 1].class_info[c] = 0;
            }

            G_Objects[i + 1].override_max_f = 0;
        }
    }

    i = practice_opponent;
    object_p = &G_Objects[i + 1];

    {
        practice_load_addr[i] = (PRACHEADDEF *) Memory_CurrentBlock(LOW_MEM);

        length = BlockedLoadFile(practice_files[object_p->character_type], (char *) practice_load_addr[i]);

        practice_text_data[i] = (PRACTEXTDEF *) practice_load_addr[i]->data;
        practice_buttons_data[i] = (PRACBUTTDEF *) &practice_load_addr[i]->data[practice_load_addr[i]->text_size + sizeof(int)];

        if (practice_text_data[i]->count != practice_buttons_data[i]->count)
        {
            printf("Err - Non matching practice information\n");
        }

        ptr = practice_text_data[i]->names;

        MEMORY_ALLOC(LOW_MEM, length, 875);

        hit_power[i] = 0;
        hit_total[i] = 0;
        G_Objects[i + 1].combo_hits = 0;

        {
            int c;

            for (c = 0; c < 5; c++)
            {
                G_Objects[i + 1].class_info[c] = 0;
            }

            G_Objects[i + 1].override_max_f = 0;
        }
    }

    button_store_ind = 0;

    SetComboInfo(practice_player);

    start_test_practice(combo_buttons[practice_player]);

    SetComboInfo(practice_opponent);

    SetButtonConfig();

    practice_count = 10;
}

/*
================
draw_buttons

Draws the signs for a button mask one behind the other, with a "+" between them. Bit 0 means that the character crouches. Returns the x behind the
last one
================
*/
int draw_buttons(int x, int y, int bright, int size, int buttons)
{
    int pflag = 0;

    if (buttons & 1)
    {
        PrintString(x, y, bright, size, crouch_text);
        x += 15;
        pflag = 1;
    }

    if (buttons & SCE_PADLup)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_up_text);
            x += 22;
        }
        else
        {
            PrintString(x, y, bright, size, (char *) &up_text);
            x += 11;
        }
        pflag = 1;
    }

    if (buttons & SCE_PADLdown)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_down_text);
            x += 22;
        }
        else
        {
            PrintString(x, y, bright, size, (char *) &down_text);
            x += 11;
        }
        pflag = 1;
    }

    if (buttons & SCE_PADLright)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_right_text);
            x += 26;
        }
        else
        {
            PrintString(x, y, bright, size, (char *) &right_text);
            x += 15;
        }
        pflag = 1;
    }

    if (buttons & SCE_PADLleft)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_left_text);
            x += 26;
        }
        else
        {
            PrintString(x, y, bright, size, (char *) &left_text);
            x += 15;
        }
        pflag = 1;
    }

    if (buttons & SCE_PADRdown)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_text);
            x += 11;
        }

        PrintString(x, y, bright, size, (char *) &cross_text);

        if (size == 0)
        {
            x += GetPixelLength((char *) &cross_text);
        }
        else
        {
            x += GetPixelLengthLarge((char *) &cross_text);
        }
        pflag = 1;
    }

    if (buttons & SCE_PADRright)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_text);
            x += 11;
        }

        PrintString(x, y, bright, size, (char *) &circle_text);

        if (size == 0)
        {
            x += GetPixelLength((char *) &circle_text);
        }
        else
        {
            x += GetPixelLengthLarge((char *) &circle_text);
        }
        pflag = 1;
    }

    if (buttons & SCE_PADRleft)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_text);
            x += 11;
        }

        PrintString(x, y, bright, size, (char *) &square_text);

        if (size == 0)
        {
            x += GetPixelLength((char *) &square_text);
        }
        else
        {
            x += GetPixelLengthLarge((char *) &square_text);
        }
        pflag = 1;
    }

    if (buttons & SCE_PADRup)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_text);
            x += 11;
        }

        PrintString(x, y, bright, size, (char *) &triangle_text);

        if (size == 0)
        {
            x += GetPixelLength((char *) &triangle_text);
        }
        else
        {
            x += GetPixelLengthLarge((char *) &triangle_text);
        }
        pflag = 1;
    }

    if (buttons & SCE_PADR1)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_text);
            x += 11;
        }

        // BUG: r2_text for r1_text
        PrintString(x, y, bright, size, (char *) &r2_text);

        if (size == 0)
        {
            x += GetPixelLength((char *) &r1_text);
        }
        else
        {
            x += GetPixelLengthLarge((char *) &r1_text);
        }
        pflag = 1;
    }

    if (buttons & SCE_PADR2)
    {
        if (pflag)
        {
            PrintString(x, y, bright, size, (char *) &plus_text);
            x += 11;
        }

        PrintString(x, y, bright, size, (char *) &r2_text);

        if (size == 0)
        {
            x += GetPixelLength((char *) &r2_text);
        }
        else
        {
            x += GetPixelLengthLarge((char *) &r2_text);
        }
        pflag = 1;
    }

    return x;
}

int practice_y = -135;
int practice_ysize = 270;
pxRect copy_scr = { 50, 50, 100, 100 };

/*
================
start_test_practice

Enters the up to 10 steps of a move for the human player without playing it, only to learn how many inputs it has: Practice_Combo_Length. Then the
character stands, crouches or lies as before
================
*/
void start_test_practice(int *moves)
{
    int i;
    int len;
    int old_padd;
    G_Object_Type *object_p;
    int old_state;
    int padd;
    int flip;

    G_Practice_No_Play_f = 1;
    object_p = &G_Objects[human_player];
    old_padd = object_p->padd;
    old_state = object_p->state;
    Practice_Move_Num = 0;

    check_release_holdee(object_p);

    object_p->state = STATE_STANDING;
    set_high_low_state(object_p);

    clear_buffered_moves(1 << (human_player - 1));

    for (i = 0; i < 30; i++)
    {
        do_combo(human_player - 1, object_p, 0);
    }

    G_Initial_Practice_Node_p = object_p->current_button_node_p;
    len = 0;

    for (i = 0; i < 10 && moves[i]; i++)
    {
        object_p->button_match_count = 1;
        if (i > 0 && moves[i] == moves[i - 1])
        {
            len += InsertCombo(-10);
        }

        padd = moves[i];

        // a character that faces to the other side needs the quarter circle the other way round
        flip = 0;
        if (object_p->yr >= 2048.0f)
        {
            object_p->yr -= 4096.0f;
        }
        if (object_p->yr <= -2048.0f)
        {
            object_p->yr += 4096.0f;
        }
        if (object_p->yr > 0.0f)
        {
            flip = 1;
        }
        if (flip)
        {
            if (padd == -1)
            {
                padd = -2;
            }
            else if (padd == -2)
            {
                padd = -1;
            }
        }
        if (padd >= 0)
        {
            padd = add_combo_direction(object_p, padd);

            // a direction together with a button: the direction alone first
            if (moves[i] > 0 && (moves[i] & 0xF000) && (moves[i] & 0xF0))
            {
                len += InsertCombo(padd & 0xF000);
            }
        }
        len += InsertCombo(padd);
    }
    Practice_Combo_Length = Practice_Move_Num;
    clear_buffered_moves(1 << (human_player - 1));

    for (i = 0; i < 60; i++)
    {
        do_combo(human_player - 1, object_p, 0);
    }
    Practice_Move_Num = 0;
    Practice_Buttons_Down = 0;
    G_Practice_No_Play_f = 0;

    if (old_state == STATE_LYING)
    {
        object_p->state = old_state;
        set_high_low_state(object_p);
        start_move(human_player - 1, LIE_MOVE);
    }
    else if (old_padd & joy_crouch)
    {
        object_p->state = STATE_CROUCHING;
        set_high_low_state(object_p);
        start_move(human_player - 1, CROUCH_MOVE);
    }
    else
    {
        object_p->state = STATE_STANDING;
        set_high_low_state(object_p);
        start_move(human_player - 1, IDLE_MOVE);
    }
}

/*
================
check_practice

Returns G_Practice_State, which nothing else uses
================
*/
int check_practice()
{
    return G_Practice_State;
}

/*
================
test_practice

Always returns 0
================
*/
int test_practice()
{
    check_practice();
    return 0;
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
    int number;
    int hundreds;
    int tens;
    int units;
    int temp;

    if (game_paused_f)
    {
        return;
    }

    if (practice_info == 0)
    {
        return;
    }

    if (params2.game_mode == GAME_MODE_PRACTICE && g_Con.Practice.iDummy_On_Controller_f)
    {
        return;
    }

    Hide_Panel_f = 1;

    if (G_Objects[human_player].combo_hits > 0 || G_Objects[human_player].current_move == THROW_MOVE
            || (G_Objects[human_player].character_type == 3 && gStormBallHit_f))    // Storm
    {
        if (G_Objects[human_player].combo_hits > 0)
        {
            practice_hits = G_Objects[human_player].combo_hits;
            // 256 are one point; rounded
            practice_damage = ((hit_power[human_player - 1] + 128) & 0xFFFFFF00) >> 8;
            practice_total = ((hit_total[human_player - 1] + 128) & 0xFFFFFF00) >> 8;
        }
        else
        {
            practice_hits = 1;
            practice_damage = ((hit_power[human_player - 1] + 128) & 0xFFFFFF00) >> 8;

            practice_total = ((hit_total[human_player - 1] + 128) & 0xFFFFFF00) >> 8;

            gStormBallHit_f = 0;
        }
    }

    // a negative number is an RGB colour: yellow for the words, grey for the numbers
    PrintString(x, y, -0xFFFF00, 1, ingame_text[47]);        // "Hits"

    if (practice_hits > 99)
    {
        practice_hits = 99;
    }
    // the digits as a text, the first one in the lowest byte
    number = ((practice_hits % 10 + '0') << 8) + (practice_hits / 10 + '0');

    PrintString(x + 120, y, -0x808080, 1, (char *) &number);

    y += 20;

    PrintString(x, y, -0xFFFF00, 1, ingame_text[48]);        // "Damage"

    temp = practice_damage;
    hundreds = temp / 100;
    temp %= 100;
    tens = temp / 10;
    temp %= 10;
    units = temp;
    number = ((units + '0') << 16) + ((tens + '0') << 8) + (hundreds + '0');

    PrintString(x + 120, y, -0x808080, 1, (char *) &number);

    y += 20;

    PrintString(x, y, -0xFFFF00, 1, ingame_text[49]);        // "Total"

    if (practice_total > 999)
    {
        practice_total = 999;
    }
    temp = practice_total;
    hundreds = temp / 100;
    temp %= 100;
    tens = temp / 10;
    temp %= 10;
    units = temp;

    number = ((units + '0') << 16) + ((tens + '0') << 8) + (hundreds + '0');

    PrintString(x + 120, y, -0x808080, 1, (char *) &number);
}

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
            DisplayHitInfo(420, 40);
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
