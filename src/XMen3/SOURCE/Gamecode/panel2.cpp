// panel2.cpp -- hides the panel and shows its super bars again

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

short gHideAcademyTimer;
int Hide_Super_Bars_f;
int *g_pCurrentObject;
int gSuperBarArrowYPos;
int gStartPanelObjects;
int gEndPanelObjects;
int gStartSuperPanelObjects;
int gEndSuperPanelObjects;

/*
================
Hide_Panel

Hides all objects of the panel, which stand one behind the other in GS_Objects
================
*/
void Hide_Panel()
{
    int i;

    Hide_Panel_f = 1;
    for (i = gStartPanelObjects; i < gEndPanelObjects; i++)
    {
        GS_Objects[i].hidden_f = 1;
    }
}

/*
================
UnHideSuperBarPlayer

Shows the three super bars of this player, each with its frame, outline and symbol
================
*/
void UnHideSuperBarPlayer(int player)
{
    GS_Objects[gPanel.playerPanel[player].superMeter.frame[0]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.bar[0]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.outline[0]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.symbol[0]].hidden_f = 0;

    GS_Objects[gPanel.playerPanel[player].superMeter.frame[1]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.bar[1]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.outline[1]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.symbol[1]].hidden_f = 0;

    GS_Objects[gPanel.playerPanel[player].superMeter.frame[2]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.bar[2]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.outline[2]].hidden_f = 0;
    GS_Objects[gPanel.playerPanel[player].superMeter.symbol[2]].hidden_f = 0;

    UpdateSuperBarStates(player);
}

/*
================
UpdateXMeterNormal

Empty in the release
================
*/
void UpdateXMeterNormal(int player)
{
}
