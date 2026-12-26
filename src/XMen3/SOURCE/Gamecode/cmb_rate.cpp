// cmb_rate.cpp -- the word of praise that slides in for a long combo

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "sixty.h"
#include "two.h"
#include "header_inline.h"

tagCOMBO_RATING gComboRating[2];    // rating is the number of the word in ingame_text

/*
================
StartComboRating

Chooses the word for a combo of so many hits, none below 4. It begins at the player's edge of the screen and stays as long as the hit counter
================
*/
void StartComboRating(int player, int hits)
{
    if (hits >= 4)
    {
        gComboRating[player].display_f = 1;
        gComboRating[player].counter = gComboCounter[player].counter;

        if (player == 0)
        {
            gComboRating[player].x = g_CD_Values.iRate_x1;
        }
        else
        {
            gComboRating[player].x = g_CD_Values.iRate_x2;
        }
    }

    if (hits >= 99)
    {
        gComboRating[player].rating = 36;       // "Xrated!"
    }
    else if (hits >= 96)
    {
        gComboRating[player].rating = 35;       // "Xtraordinary!"
    }
    else if (hits >= 91)
    {
        gComboRating[player].rating = 34;       // "Xemplary!"
    }
    else if (hits >= 86)
    {
        gComboRating[player].rating = 33;       // "Xceptional!"
    }
    else if (hits >= 81)
    {
        gComboRating[player].rating = 32;       // "Xciting!"
    }
    else if (hits >= 76)
    {
        gComboRating[player].rating = 31;       // "Xtreme!"
    }
    else if (hits >= 71)
    {
        gComboRating[player].rating = 30;       // "Xcellent!"
    }
    else if (hits >= 66)
    {
        gComboRating[player].rating = 29;       // "remarkable!"
    }
    else if (hits >= 61)
    {
        gComboRating[player].rating = 28;       // "breathtaking!"
    }
    else if (hits >= 56)
    {
        gComboRating[player].rating = 27;       // "miraculous!"
    }
    else if (hits >= 51)
    {
        gComboRating[player].rating = 26;       // "destructive!"
    }
    else if (hits >= 46)
    {
        gComboRating[player].rating = 25;       // "magnificent!"
    }
    else if (hits >= 41)
    {
        gComboRating[player].rating = 24;       // "superb!"
    }
    else if (hits >= 34)
    {
        gComboRating[player].rating = 23;       // "marvelous!"
    }
    else if (hits >= 31)
    {
        gComboRating[player].rating = 22;       // "uncanny!"
    }
    else if (hits >= 28)
    {
        gComboRating[player].rating = 21;       // "phenomenal!"
    }
    else if (hits >= 25)
    {
        gComboRating[player].rating = 20;       // "stellar!"
    }
    else if (hits >= 22)
    {
        gComboRating[player].rating = 19;       // "wonderful!"
    }
    else if (hits >= 19)
    {
        gComboRating[player].rating = 18;       // "amazing"
    }
    else if (hits >= 16)
    {
        gComboRating[player].rating = 17;       // "spectacular"
    }
    else if (hits >= 13)
    {
        gComboRating[player].rating = 16;       // "sensational"
    }
    else if (hits >= 10)
    {
        gComboRating[player].rating = 15;       // "outstanding"
    }
    else if (hits >= 7)
    {
        gComboRating[player].rating = 14;       // "fantastic"
    }
    else if (hits >= 4)
    {
        gComboRating[player].rating = 13;       // "good"
    }
}

/*
================
UpdateComboRating

Moves the word of one player to its place and draws it, until its time is over. It vanishes at once when the panel isn't shown, while the
black bars of the wide screen are there, and on the continue screen
================
*/
void UpdateComboRating(int player)
{
    int x;
    int y;
    int blue;

    if (gComboRating[player].display_f == 0)
    {
        return;
    }

    if (G_Flags2.panel == 0 || widescreen_list[0].sobject_p->hidden_f == 0 || g_Con.iState)
    {
        gComboRating[player].counter = 0;
        gComboRating[player].display_f = 0;
        return;
    }

    y = g_CD_Values.iRate_y;

    if (player == 0)
    {
        x = g_CD_Values.iRate_Offset1;
        gComboRating[player].x += 30;
        if (gComboRating[player].x >= x)
        {
            gComboRating[player].x = x;
        }
    }
    else
    {
        x = g_CD_Values.iRate_Offset2 - GetPixelLengthLarge(ingame_text[gComboRating[player].rating]);
        gComboRating[player].x -= 30;
        if (gComboRating[player].x <= x)
        {
            gComboRating[player].x = x;
        }
    }

    // blinks: bluer in every fourth frame
    if (!(loop & 3))
    {
        blue = 128;
    }
    else
    {
        blue = 32;
    }

    PrintString(gComboRating[player].x, y, -(0x808000 + blue), 1, ingame_text[gComboRating[player].rating]);

    gComboRating[player].counter--;
    if (gComboRating[player].counter < 0)
    {
        gComboRating[player].display_f = 0;
    }
}

/*
================
ResetComboRating

Takes both words off the screen and forgets the combos of both players, also what class_info counts
================
*/
void ResetComboRating()
{
    gComboRating[0].counter = 0;
    gComboRating[0].display_f = 0;

    gComboRating[1].counter = 0;
    gComboRating[1].display_f = 0;

    G_Objects[1].combo_hits = 0;
    G_Objects[1].multi_hits = 0;
    G_Objects[1].multi_hit_anims = 0;
    G_Objects[2].combo_hits = 0;
    G_Objects[2].multi_hits = 0;
    G_Objects[2].multi_hit_anims = 0;

    {
        int c;
        int i;

        for (i = 0; i < 2; i++)
        {
            for (c = 0; c < 5; c++)
            {
                G_Objects[i + 1].class_info[c] = 0;
            }
        }

        // BUG: behind the loop, so this is G_Objects[3] and neither of the two players
        G_Objects[i + 1].override_max_f = 0;
    }
}
