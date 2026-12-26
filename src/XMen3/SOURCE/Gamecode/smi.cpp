// smi.cpp -- a super move that the player strengthens by entering a row of five directions while it hits. Turned off in the release

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

// Each has an entry for player 1 and one for player 2
int gSMIEngage[2] = { -1, -1 };                 // the player's own number while the super runs, otherwise -1
int gSMIStage[2] = { 0, 0 };                    // how many of the directions were right
int gSMIType[2] = { -1, -1 };                   // the character: the row of gSMICommands
int gSMICounter[2] = { 0, 0 };                  // frames since the start; when it is complete, frames until the arrows go
int gSMIComplete[2] = { 0, 0 };                 // 0: runs; 2: over, the extra damage isn't given yet; 1: over
int gSMIStarted[2] = { 0, 0 };                  // 1 when the directions held from the move itself are let go, or 7 frames have passed
GS_Object_Type *gSMISpriteList[2][5] = { { NULL } };
int gSMIYPos = 366;
int gSMIXPos1 = 120;
int gSMIXPos2 = 395;
int gSMIRotList[4] = { 2048, 0, 2048, 0 };      // the rotation of the arrow for each direction

/*
================
ResetSMI

Takes a player's arrows off the screen and starts anew
================
*/
void ResetSMI(int player)
{
    int i;

    gSMIEngage[player] = -1;
    gSMIType[player] = -1;
    gSMICounter[player] = 0;
    gSMIComplete[player] = 0;
    gSMIStarted[player] = 0;

    for (i = 0; i <= gSMIStage[player]; i++)
    {
        DeletePanelSprite(gSMISpriteList[player][i]);
    }

    for (i = 0; i < 5; i++)
    {
        gSMISpriteList[player][i] = NULL;
    }

    gSMIStage[player] = 0;
}

/*
================
CheckForSMISuper

Meant to start the row of directions for a player whose character begins its SMI_MOVE. The release returns at once, so gSMIEngage stays -1 and nothing
of this file ever runs
================
*/
void CheckForSMISuper()
{
    int i;
    G_Object_Type *object_p;

    return;                                     // the rest is never reached: the original has a lone jump to the end here

    object_p = &G_Objects[1];

    for (i = 0; i < 2; i++)
    {
        if (object_p->animation_info.current_animation == moves_to_anims[object_p->character_type][SMI_MOVE])
        {
            if (gSMIEngage[i] == -1)
            {
                gSMIEngage[i] = i;
                gSMIType[i] = object_p->character_type;
                gSMIStarted[i] = 0;
            }
        }

        object_p++;
    }
}

/*
================
TranslateControl

Returns the direction that the player holds as gSMICommands counts them: 0 right, 1 left, 2 up, 3 down. -1 when there is none, or when the player
still holds the one that started the move
================
*/
int TranslateControl(int player, int command)
{
    G_Object_Type *object_p = &G_Objects[player + 1];

    command &= SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft;

    if (object_p->animation_info.frame >= 7 || command == 0)
    {
        gSMIStarted[player] = 1;
    }

    if (gSMIStarted[player] == 0)
    {
        return -1;
    }

    if (command & SCE_PADLup)
    {
        return 2;
    }
    if (command & SCE_PADLdown)
    {
        return 3;
    }
    if (command & SCE_PADLright)
    {
        return 0;
    }
    if (command & SCE_PADLleft)
    {
        return 1;
    }
    if (command == 0)
    {
        return -1;
    }
    return -2;
}

/*
================
UpdateSMISequence

Compares the direction that a player holds with the next one of the row. The fifth right one, a wrong one or 70 frames end the row; smi_level then has
the stage that was reached. The arrows stay for a while, and then everything is reset
================
*/
void UpdateSMISequence(int keyDirection, int player)
{
    G_Object_Type *object_p = &G_Objects[player + 1];

    if (gSMIComplete[player] == 0)
    {
        if (gSMICounter[player]++ >= 70)
        {
            DeletePanelSprite(gSMISpriteList[player][gSMIStage[player]]);
            gSMISpriteList[player][gSMIStage[player]] = NULL;
            gSMIStage[player]--;
            gSMIComplete[player] = 2;
            gSMICounter[player] = 60;

            object_p->smi_level = gSMIStage[player];

            return;
        }
    }
    else
    {
        if (gSMIComplete[player])
        {
            if (gSMICounter[player]-- <= 0)
            {
                ResetSMI(player);
            }

            return;
        }
    }

    if (keyDirection == -1)
    {
        return;
    }

    if (keyDirection == gSMICommands[gSMIType[player]][gSMIStage[player]] && gSMIStage[player] < 5 && gSMIComplete[player] == 0)
    {
        if (gSMIStage[player] == 4)
        {
            gSMIComplete[player] = 2;
            gSMICounter[player] = 60;

            object_p->smi_level = gSMIStage[player];
        }
        else
        {
            gSMIStage[player]++;
        }
    }
    else
    {
        // Still holding the direction before isn't a mistake
        if (gSMIStage[player] > 0 && keyDirection != gSMICommands[gSMIType[player]][gSMIStage[player] - 1])
        {
            DeletePanelSprite(gSMISpriteList[player][gSMIStage[player]]);
            gSMISpriteList[player][gSMIStage[player]] = NULL;
            gSMIStage[player]--;
            gSMIComplete[player] = 2;

            object_p->smi_level = gSMIStage[player];
        }
    }
}

/*
================
UpdateSMIArrowSprite

The update routine of an arrow. The one to press next is larger, higher and flashes; when the row is over, all of them flash and fade out.
The sprite's vx is the player, its identifier the arrow's place in the row
================
*/
void UpdateSMIArrowSprite(GS_Object_Type *pObj)
{
    int r;
    int g;
    int b;
    int color;
    int player = (int) pObj->vx;

    if (pObj->identifier == gSMIStage[player] && gSMIComplete[player] == 0)
    {
        pObj->xs = 1.46f;
        pObj->ys = 1.46f;

        pObj->y_scn = gSMIYPos - 20;
    }
    else
    {
        if (gSMIComplete[player] == 0)
        {
            pObj->xs = 0.86f;
            pObj->ys = 0.86f;

            pObj->y_scn = gSMIYPos;
        }
        else
        {
            pObj->xs = 0.96f;
            pObj->ys = 0.96f;

            pObj->y_scn = gSMIYPos;
        }
    }

    if (gSMIComplete[player] == 0)
    {
        r = 255;
        g = 255 / (pObj->identifier + 1);
        b = 0;

        if (pObj->identifier == gSMIStage[player] && (loop & 1))
        {
            r = 255;
            g = 255;
            b = 255;
        }
    }
    else
    {
        if (gSMICounter[player] > 70)
        {
            if (loop & 1)
            {
                color = 255;
                r = color;
                g = color;
                b = color;
            }
            else
            {
                r = 255;
                g = 0;
                b = 0;
            }
        }
        else
        {
            color = gSMICounter[player] * 8;
            r = color;
            g = color;
            b = color;
        }
    }

    pObj->red = r;
    pObj->green = g;
    pObj->blue = b;
}

/*
================
StartSMIArrowSprite

Makes the arrow for the direction that a player has to press next, and returns its object
================
*/
GS_Object_Type *StartSMIArrowSprite(int player, int x, int y, int rot)
{
    GS_Object_Type *sobject_p = GetAvailableObject();

    sobject_p->UpdateRoutine = UpdateSMIArrowSprite;

    if (gSMICommands[gSMIType[player]][gSMIStage[player]] == 0 || gSMICommands[gSMIType[player]][gSMIStage[player]] == 1)
    {
        AssignPanelSprite(sobject_p, 0, 19, SMI_LR_ARROW_SPRITE);
    }
    else
    {
        if (gSMICommands[gSMIType[player]][gSMIStage[player]] == 2 || gSMICommands[gSMIType[player]][gSMIStage[player]] == 3)
        {
            AssignPanelSprite(sobject_p, 0, 20, SMI_UD_ARROW_SPRITE);
        }
    }

    switch (gSMICommands[gSMIType[player]][gSMIStage[player]])
    {
    case 0:
        sobject_p->flipped_f = 0;
        break;
    case 1:
        sobject_p->flipped_f = 1;
        break;
    case 2:
        sobject_p->flipped_f = 2;
        break;
    case 3:
        sobject_p->flipped_f = 0;
        break;
    }

    sobject_p->red = 255;
    sobject_p->green = 255;
    sobject_p->blue = 255;

    sobject_p->x = x;
    sobject_p->y = y;
    sobject_p->z = 0.0f;

    sobject_p->x_scn = x;
    sobject_p->y_scn = y;

    sobject_p->xs = 0.86f;
    sobject_p->ys = 0.86f;
    sobject_p->zs = 0.0f;

    sobject_p->hidden_f = 0;
    sobject_p->xr = 0.0f;
    sobject_p->yr = 0.0f;
    sobject_p->zr = rot;

    sobject_p->identifier = gSMIStage[player];

    sobject_p->vx = player;

    return sobject_p;
}

/*
================
DisplaySMIArrows

Makes the arrow of the stage that a player has reached when it isn't there yet. From the first right direction on it prints "Damage" below the
arrows and its factor, "X2" to "X5", in a colour that goes from yellow to red
================
*/
void DisplaySMIArrows(int player)
{
    int xPos;
    int xPos2;
    int red;
    int gb;
    char tempString[64];

    if (gSMIEngage[player] == 0)
    {
        xPos = gSMIXPos1;
        xPos2 = gSMIXPos1;
    }
    else
    {
        xPos = gSMIXPos2;
        xPos2 = gSMIXPos2;
    }

    if (!gSMISpriteList[player][gSMIStage[player]] && gSMIComplete[player] == 0)
    {
        gSMISpriteList[player][gSMIStage[player]] = StartSMIArrowSprite(player, gSMIStage[player] * 30 + xPos, gSMIYPos,
                gSMIRotList[gSMICommands[gSMIType[player]][gSMIStage[player]]]);
    }

    if (gSMIStage[player] > 0)
    {
        switch (gSMIStage[player])
        {
        case 1:
            strcpy(tempString, "X2");
            break;
        case 2:
            strcpy(tempString, "X3");
            break;
        case 3:
            strcpy(tempString, "X4");
            break;
        case 4:
        default:
            strcpy(tempString, "X5");
            break;
        }

        gb = 255 - gSMIStage[player] * 63;
        red = 255;

        if (gb < 0)
        {
            gb = 0;
        }
        // PrintString takes an RGB colour with its sign changed
        PrintString(xPos2, gSMIYPos + 30, -0x808080, 1, ingame_text[48]);
        PrintString(xPos2 + 100, gSMIYPos + 30, -((red << 16) + (gb << 8)), 1, tempString);
    }
}

/*
================
UpdateSMISuper

Runs once a frame, for each player whose super of this kind is under way
================
*/
void UpdateSMISuper()
{
    int i;

    for (i = 0; i < 2; i++)
    {
        if (gSMIEngage[i] != -1)
        {
            DisplaySMIArrows(i);
            UpdateSMISequence(TranslateControl(gSMIEngage[i], G_Objects[gSMIEngage[i] + 1].padd), i);
        }
    }
}
