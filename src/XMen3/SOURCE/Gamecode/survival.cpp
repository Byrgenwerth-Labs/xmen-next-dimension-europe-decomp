// survival.cpp -- the order of the opponents and arenas in survival mode, and the screen at its end

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"

SV_GAME_OVER SV_Game_Over = {
    { 320, 150 },       // pGame_Over_Pos
    { 296, 400 },       // pWins_Pos
    { 140, 0 },         // pWin_Num_Pos_Off
    { 1.5f, 3.0f },     // pfGame_Over_Scale
    { 1.0f, 1.5f },     // pfWins_Scale
};
SURVIVAL_RANDOM_OPP SV_Opp_List;
SURVIVAL_RANDOM_ARENA SV_Arena_List;

/*
================
Init_Survival_Progression

Before the first fight: full energy for the player, and a first opponent and arena by chance
================
*/
void Init_Survival_Progression()
{
    if (G_Match_Number == 0)
    {
        static unsigned char Enable_Arena[8] = { 4, 5, 6, 7, 8, 9, 10, 11 };
        int iArena;    // our name

        G_Objects[human_player].energy_meter = MAX_ENERGY;

        Reset_Random_Opponent_Order();
        params2.param_player_info[dummy_player - 1].character_type = SV_Opp_List.iChosen_Opps[SV_Opp_List.iIndex];

        // the citadel, 10, only when it's unlocked. The bar, 12, isn't in the list
        while (1)
        {
            iArena = Enable_Arena[rand_pete() & 7];

            if (iArena != 10 || (params2.unlockedMap & 1))
            {
                params2.arena_type = iArena;
                break;
            }
        }

        Reset_Random_Sub_Arena_Order();
        params2.arena_sub_type = SV_Arena_List.iChosen_Arenas[SV_Arena_List.iIndex];
        Background_Sub_Number = SV_Arena_List.iChosen_Arenas[SV_Arena_List.iIndex];
        Visibility_Sub_Number = SV_Arena_List.iChosen_Arenas[SV_Arena_List.iIndex];
    }
}

/*
================
Update_Survival_Progression

Sets up the next fight against the next opponent of the list, in the next part of the same arena. A list that is used up is mixed anew. Only the
opponent's energy is filled up again
================
*/
void Update_Survival_Progression()
{
    param_player_info_tag *pOpp_Param = &params2.param_player_info[dummy_player - 1];

    G_Objects[dummy_player].energy_meter = MAX_ENERGY;

    SV_Opp_List.iIndex++;

    if (SV_Opp_List.iIndex == SV_Opp_List.iNumber_Of_Opps)
    {
        Reset_Random_Opponent_Order();
    }

    pOpp_Param->character_type = SV_Opp_List.iChosen_Opps[SV_Opp_List.iIndex];
    pOpp_Param->subtype = 0;

    SV_Arena_List.iIndex++;

    if (SV_Arena_List.iIndex == SV_Arena_List.iNumber_Of_Arenas)
    {
        Reset_Random_Sub_Arena_Order();
    }

    params2.arena_sub_type = SV_Arena_List.iChosen_Arenas[SV_Arena_List.iIndex];
    Background_Sub_Number = SV_Arena_List.iChosen_Arenas[SV_Arena_List.iIndex];
    Visibility_Sub_Number = Background_Sub_Number;

    iNo_Map_Camera_Intro_f = 1;
}

/*
================
Reset_Random_Opponent_Order

Makes the list of all characters that are unlocked, without Pyro and the player's own, and mixes it: 300 times one of them changes places with the next
one, the last with the first
================
*/
void Reset_Random_Opponent_Order()
{
    int ii;
    int iRand;
    int iTemp1;
    int iTemp2;

    SV_Opp_List.iIndex = 0;
    SV_Opp_List.iNumber_Of_Opps = 0;

    for (ii = 0; ii < NUM_CHARACTERS; ii++)
    {
        // 24 is Pyro
        if (isCharEnable(ii) && ii != 24 && ii != params2.param_player_info[(dummy_player ^ 3) - 1].character_type)
        {
            SV_Opp_List.iChosen_Opps[SV_Opp_List.iNumber_Of_Opps] = ii;
            SV_Opp_List.iNumber_Of_Opps++;
        }
    }

    for (ii = 0; ii < 300; ii++)
    {
        if (SV_Opp_List.iNumber_Of_Opps == 0)
        {
            return;
        }

        iRand = rand_pete() % SV_Opp_List.iNumber_Of_Opps;

        if (iRand + 1 != SV_Opp_List.iNumber_Of_Opps)
        {
            iTemp1 = SV_Opp_List.iChosen_Opps[iRand];
            iTemp2 = SV_Opp_List.iChosen_Opps[iRand + 1];

            SV_Opp_List.iChosen_Opps[iRand] = iTemp2;
            SV_Opp_List.iChosen_Opps[iRand + 1] = iTemp1;
        }
        else
        {
            iTemp1 = SV_Opp_List.iChosen_Opps[iRand];
            iTemp2 = SV_Opp_List.iChosen_Opps[0];

            SV_Opp_List.iChosen_Opps[iRand] = iTemp2;
            SV_Opp_List.iChosen_Opps[0] = iTemp1;
        }
    }
}

/*
================
Reset_Random_Sub_Arena_Order

Does the same with the parts of the current arena
================
*/
void Reset_Random_Sub_Arena_Order()
{
    int ii;
    int iRand;
    int iTemp1;
    int iTemp2;
    SubArenaInfo *pSub_Arenas;

    SV_Arena_List.iIndex = 0;
    SV_Arena_List.iNumber_Of_Arenas = 0;

    pSub_Arenas = g_eSubArenaInfoTbl[params2.arena_type - FIRST_ARENA];

    for (ii = 0; ii < 6; ii++)
    {
        if (pSub_Arenas[ii].iSubArenaName)
        {
            SV_Arena_List.iNumber_Of_Arenas++;
        }
    }

    for (ii = 0; ii < SV_Arena_List.iNumber_Of_Arenas; ii++)
    {
        SV_Arena_List.iChosen_Arenas[ii] = pSub_Arenas[ii].iSubArenaId;
    }

    for (ii = 0; ii < 300; ii++)
    {
        if (SV_Arena_List.iNumber_Of_Arenas == 0)
        {
            return;
        }

        iRand = rand_pete() % SV_Arena_List.iNumber_Of_Arenas;

        if (iRand + 1 != SV_Arena_List.iNumber_Of_Arenas)
        {
            iTemp1 = SV_Arena_List.iChosen_Arenas[iRand];
            iTemp2 = SV_Arena_List.iChosen_Arenas[iRand + 1];

            SV_Arena_List.iChosen_Arenas[iRand] = iTemp2;
            SV_Arena_List.iChosen_Arenas[iRand + 1] = iTemp1;
        }
        else
        {
            iTemp1 = SV_Arena_List.iChosen_Arenas[iRand];
            iTemp2 = SV_Arena_List.iChosen_Arenas[0];

            SV_Arena_List.iChosen_Arenas[iRand] = iTemp2;
            SV_Arena_List.iChosen_Arenas[0] = iTemp1;
        }
    }
}

/*
================
Do_Survival_Game_Over_Screen

Shows "GAME OVER" and the number of fights won, and returns after 180 frames. Nothing else goes on meanwhile
================
*/
void Do_Survival_Game_Over_Screen()
{
    char pcWins[4];
    WS_START_DEF Val;
    int iCount = 0;
    int iGame_Over_Complete = 0;

    Clear_Word_Slides();

    Val = g_WS_Move.WS_Gen[14];

    Start_Word_Slide(GAMEOV01_PRES_MESH, Val.iDir, Val.fHeight, Val.fScale, Val.iFade_Delay, Val.iStart_Delay);

    while (iGame_Over_Complete == 0)
    {
        Draw_All_No_Updates();

        Update_Word_Slide();
        Update_Screen_Flash();
        Update_Sprite_Flash();

        PrintStringCenteredScaled(SV_Game_Over.pWins_Pos[0], SV_Game_Over.pWins_Pos[1], 255, 1, "TOTAL WINS",
                SV_Game_Over.pfWins_Scale[0], SV_Game_Over.pfWins_Scale[1]);

        sprintf(pcWins, "%d", G_Match_Number);

        PrintStringCenteredScaled(SV_Game_Over.pWins_Pos[0] + SV_Game_Over.pWin_Num_Pos_Off[0],
                SV_Game_Over.pWins_Pos[1] + SV_Game_Over.pWin_Num_Pos_Off[1], 255, 1, pcWins,
                SV_Game_Over.pfWins_Scale[0], SV_Game_Over.pfWins_Scale[1]);

        iCount++;

        if (iCount >= 180)
        {
            iGame_Over_Complete = 1;
        }
    }
}
