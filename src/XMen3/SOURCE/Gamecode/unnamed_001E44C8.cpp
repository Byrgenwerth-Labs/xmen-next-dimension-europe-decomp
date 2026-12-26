// unnamed_001E44C8.cpp -- the message about a controller that is missing in a menu, and the random choice of a fighter or an arena.
// The original's file name isn't known

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"

// What m_state of a RandomSelect says
#define RANDOM_OFF 0                                // our name
#define RANDOM_RUNNING 1                            // our name; the choice jumps from one to the next, slower and slower
#define RANDOM_STOPPED 2                            // our name; it has come to a stop, and is shown for a moment
#define RANDOM_DONE 3                               // our name; it is valid now. In the next frame it is off

/*
================
RandomSelect::RandomSelect
================
*/
inline RandomSelect::RandomSelect()
{
    m_state = RANDOM_OFF;
    m_value = 0;
    m_count = 0;
    m_delay = 0;
    m_time = 0;
    m_pfnIsLocked = NULL;
}

/*
================
RandomSelect::func_001E50A0

Begins a random choice among the numbers below count, without those that pfnIsLocked says yes to. delay: the frames until the first change
================
*/
inline void RandomSelect::func_001E50A0(int count, int delay, int (*pfnIsLocked)(int), int state)
{
    m_state = state;
    m_count = count;
    m_delay = delay;
    m_timer = 0;
    m_time = 0;
    m_value = 0;
    m_pfnIsLocked = pfnIsLocked;
}

/*
================
RandomSelect::func_001E50F0

One frame of the random choice: another number after every m_delay frames, which are 5 more each time. After 100 frames it stops, and 20 later it is
done
================
*/
inline void RandomSelect::func_001E50F0()
{
    switch (m_state)
    {
    case RANDOM_OFF:
        break;
    case RANDOM_RUNNING:
        m_timer++;
        m_time++;

        if (m_timer > m_delay)
        {
            m_timer = 0;
            m_delay += 5;

            if (m_pfnIsLocked)
            {
                do
                {
                    m_value = rand_pete() % m_count;
                }
                while (m_pfnIsLocked(m_value));
            }
        }

        if (m_time > 100)
        {
            m_state = RANDOM_STOPPED;
            m_time = 0;
        }
        break;
    case RANDOM_STOPPED:
        m_time++;

        if (m_time > 20)
        {
            m_time = 0;
            m_state = RANDOM_DONE;
        }
        break;
    case RANDOM_DONE:
        m_state = RANDOM_OFF;
        break;
    }
}

/*
================
RandomSelect::func_001E5280

Is no random choice going on?
================
*/
inline bool RandomSelect::func_001E5280()
{
    return m_state == RANDOM_OFF;
}

/*
================
RandomSelect::func_001E52D0

Has the random choice come to its end in this frame?
================
*/
inline bool RandomSelect::func_001E52D0()
{
    return m_state == RANDOM_DONE;
}

/*
================
RandomSelect::func_001E5320

The number that is chosen at the moment
================
*/
inline int RandomSelect::func_001E5320()
{
    return m_value;
}

// The messages of func_001E44C8, two lines each, as numbers of fe_text. Our names
int paused_text[2] = { 511, 512 };                  // "paused"
int no_pads_text[2] = { 507, 510 };                 // "Please reinsert the controller to continue."
int no_pad1_text[2] = { 508, 510 };                 // "The controller in controller port 1 has been removed."
int no_pad2_text[2] = { 509, 510 };                 // "The controller in controller port 2 has been removed."

int old_char_sel[2] = { 0 };                        // our name; the choice of each player in the frame before
int old_arena_sel[2] = { 0 };                       // our name

RandomSelect g_RandomChar[2];                       // our name; one for each player
RandomSelect g_RandomArena;                         // our name

/*
================
func_001E44C8

Stops the menus with a message until a controller is there again: the one of the first player (1) or the second (2), or any (3). With 4 the message is
"paused", and the cross or start button ends it. In the versus menu the triangle button ends it, too, and g_bNoPadMsgBack says that it did
================
*/
void func_001E44C8(int which)
{
    int wait_f = 1;             // our name
    int pads = 0;               // our name
    char *str_p;                // our name
    int i;                      // our name
    int x;                      // our name
    int y;                      // our name
    int x1;                     // our name; the box behind the message
    int y1;                     // our name
    int x2;                     // our name
    int y2;                     // our name
    int r;                      // our name
    int g;                      // our name
    int b;                      // our name
    int a;                      // our name
    int maxlen;                 // our name
    int len;                    // our name

    G_Flags.anti_alias = 0;

    func_001E9278();

    g_bDimMenu = 1;
    g_bNoPadMsgBack = 0;

    while (wait_f)
    {
        pads = 0;

        ProcessJoypad();
        pxSoundUpdateSystem();

        for (i = 0; i < 2; i++)
        {
            switch (which)
            {
            case 4:
                if (IsButtonCrossPressed(i) || IsButtonStartPressed(i))
                {
                    ClearAllJoypadBuf();
                    wait_f = 0;
                }
                break;
            case 3:
                if (!IsJoypadDisconnected(i))
                {
                    pads++;
                }

                if (pads > 0)
                {
                    wait_f = 0;
                }
                break;
            case 1:
                if (!IsJoypadDisconnected(0))
                {
                    wait_f = 0;
                }
                break;
            case 2:
                if (!IsJoypadDisconnected(1))
                {
                    wait_f = 0;
                }
                break;
            }

            if (curr_menu == &vers_menu && func_001387E8(i))
            {
                ClearJoypadBuf(i);
                PlayFrontEndSound(1, 16, 0);

                g_bNoPadMsgBack = 1;
                wait_f = 0;
            }
        }

        x = 320;
        y = 140;
        maxlen = 0;

        for (int line = 0; line < 2; line++)    // our name
        {
            switch (which)
            {
            case 4:
                str_p = fe_text[paused_text[line]];
                break;
            case 3:
                str_p = fe_text[no_pads_text[line]];
                break;
            case 1:
                str_p = fe_text[no_pad1_text[line]];
                break;
            case 2:
                str_p = fe_text[no_pad2_text[line]];
                break;
            }

            len = GetPixelLength(str_p);

            if (maxlen < len)
            {
                maxlen = len;
            }

            PrintStringCentered(x, y, 128, 0, str_p);

            y += 20;
        }

        maxlen += 20;

        x1 = -maxlen / 2;
        y1 = -55;
        x2 = x1 + maxlen;
        y2 = -30;

        if (G_Pal_Flag)
        {
            y1 -= 8;
            y2 -= 8;
        }

        r = 16;
        g = 16;
        b = 16;
        a = 96;

        func_001D28E0(curr_menu);

        Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
    }

    g_bDimMenu = 0;

    func_001144D8();
    func_001E92C0();
}

/*
================
func_001E49D0

Is a random choice of the player's fighter going on?
================
*/
bool func_001E49D0(int pad)
{
    return !g_RandomChar[pad].func_001E5280();
}

/*
================
func_001E4A48

Has it come to its end in this frame?
================
*/
bool func_001E4A48(int pad)
{
    return g_RandomChar[pad].func_001E52D0();
}

/*
================
func_001E4AB8

Is a random choice of the arena going on? There is one for both players
================
*/
bool func_001E4AB8(int pad)
{
    return !g_RandomArena.func_001E5280();
}

/*
================
func_001E4B18

Has it come to its end in this frame?
================
*/
bool func_001E4B18(int pad)
{
    return g_RandomArena.func_001E52D0();
}

/*
================
func_001E4B78

Begins the random choice of the player's fighter
================
*/
void func_001E4B78(int pad)
{
    g_RandomChar[pad].func_001E50A0(24, 10, feIsCharLocked, RANDOM_RUNNING);
}

/*
================
func_001E4BF0

One frame of it. Returns the place of the fighter in versusCharLst
================
*/
int func_001E4BF0(int pad)
{
    g_RandomChar[pad].func_001E50F0();

    return g_RandomChar[pad].func_001E5320();
}

/*
================
func_001E4C88

Begins the random choice of the arena
================
*/
void func_001E4C88(int pad)
{
    g_RandomArena.func_001E50A0(20, 10, IsArenaLocked, RANDOM_RUNNING);
}

/*
================
func_001E4CE8

One frame of it. Returns the line of arena_menu
================
*/
int func_001E4CE8(int pad)
{
    g_RandomArena.func_001E50F0();

    return g_RandomArena.func_001E5320();
}

/*
================
func_001E4D58

Goes on with the random choice of the player's fighter, and moves the player's frame and the large picture with it
================
*/
void func_001E4D58(S_Menu *pmm, int pad)
{
    old_char_sel[pad] = pmm->char_sel[pad];

    pmm->char_sel[pad] = func_001E4BF0(pad);

    if (old_char_sel[pad] != pmm->char_sel[pad])
    {
        MoveCharSelectFrame(pmm, pad);
        PlayFrontEndSound(2, 16, 0);
        SetCharInfo(pmm, pad);
    }
}

/*
================
func_001E4E58

The same with the arena
================
*/
void func_001E4E58(S_Menu *pmm, int pad)
{
    old_arena_sel[pad] = pmm->sel;

    pmm->sel = func_001E4CE8(pad);

    if (old_arena_sel[pad] != pmm->sel)
    {
        MoveArenaSelectFrame(pmm, 0);
        PlayFrontEndSound(2, 16, 0);
        setBigArenaTex(pmm);
    }
}
