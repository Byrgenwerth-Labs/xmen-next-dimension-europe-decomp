// Panel.cpp -- the panel of a match: energy, super bars, timer, names, combos and what flashes there

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"

// The texts that slide in at both sides of the screen (func_00164A98), and their colours
int callout_green[4] = { 0, 128, 0, 0 };        // our name
int callout_white[4] = { 255, 255, 255, 0 };    // our name
int callout_blue[4] = { 51, 51, 204, 0 };       // our name
int callout_pink[4] = { 255, 51, 255, 0 };      // our name
CALLOUT callouts[2] = {                         // our name
    { -200, 175, 30, 35, 90 },
    { 840, 175, 613, -35, 90 }
};
PANEL_POSITIONS g_Panel_Pos = {
    { 320, 0 }, { 0 }, { 5 }, { 8, -10 },
    {
        {
            { -297, -29 }, { 12, 12 }, { 12, 12 }, { 5, -12 }, { 50, 46 }, { 11 }, { 192, -20 }, { 27, 4 },
            { 20, -4 }, { 75, 34 }, { 148 }, { 213 }, { 53, 37 }, { 121, 37 }, { 205, 37 }, { 46, 37 }, { 70, 40 },
            { 170, 40 }, { 200, 40 }, { 170, 40 }, { 20, 46 }, 35
        },
        {
            { 41, -29 }, { 18, 12 }, { 18, 12 }, { 250, -12 }, { 189, 46 }, { -11 }, { 45, -20 }, { -19, 4 },
            { -3, -4 }, { 170, 34 }, { 100 }, { 34 }, { 140, 37 }, { 67, 37 }, { 2, 37 }, { 4, 37 }, { 180, 40 },
            { 120, 40 }, { 50, 40 }, { 120, 40 }, { 237, 46 }, 225
        }
    }
};
PANEL_SLIDE g_Panel_Slide = { 0, 3, { 0, -100 } };
volatile int GameTimer_Pause_f = 0;             // volatile: a store into it is never moved into the call that follows
int g_PN_Sprite_Lookup[10] = { 61, 62, 63, 64, 65, 66, 67, 68, 69, 70 };
PANELTEXTUREINFO panel_texture_list[2] = {
    { FILE_PANEL_PANEL03_P2N, P2N_FILE, 0 },
    { FILE_PANEL_PANEL04_P2N, P2N_FILE, 0 }
};
// Both energy bars, the red and the green one; the first three super bars at the start, then each of them until it is full, and the fourth
_PM_RGB PM_Rgb[7] = {
    { { 255, 38, 1 } },
    { { 50, 197 } },
    { { 85, 85, 0 } },
    { { 85, 85, 0 } },
    { { 127, 127, 0 } },
    { { 255, 255, 0 } },
    { { 0, 95, 215 } }
};
// Where the parts of the panel are in their texture (AssignPanelSprite)
UV_INFO panel_sprites[81] = {
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 1, 1 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { 254, 250, 255, 250 },
    { 254, 254, 255, 255 },     // 41, white
    { 0, 0, 255, 59 },          // 42, the background of a player's side
    { 0, 64, 225, 73 },         // 43, the red energy bar
    { 0, 80, 225, 89 },         // 44, the green one
    { 0, 96, 65, 102 },         // 45, the three super bars
    { 70, 96, 138, 102 },
    { 143, 96, 193, 112 },
    { 0, 120, 207, 136 },       // 48, the frame around them
    { 0, 144, 81, 203 },        // 49, the background of the timer
    { 88, 144, 98, 153 },
    { 104, 144, 115, 153 },
    { 120, 144, 140, 153 },
    { 232, 80, 247, 88 },       // 53, a round
    { 232, 96, 247, 104 },      // 54, a round that was won
    { 240, 112, 253, 123 },
    { 232, 128, 254, 139 },
    { 232, 144, 254, 155 },
    { 88, 160, 110, 182 },
    { 116, 160, 138, 182 },
    { 173, 159, 207, 193 },     // 60, no super move possible
    { 0, 216, 20, 252 },        // 61, the numbers 0 to 9
    { 26, 216, 35, 252 },
    { 41, 216, 57, 252 },
    { 63, 216, 83, 252 },
    { 89, 216, 111, 252 },
    { 117, 216, 138, 252 },
    { 144, 216, 164, 252 },
    { 171, 216, 191, 252 },
    { 197, 216, 217, 252 },
    { 223, 216, 244, 252 },
    { 0, 0, 66, 64 },           // 71, 0 to 9 for the seconds of the continue menu, in the second texture
    { 64, 0, 128, 64 },
    { 128, 0, 192, 64 },
    { 192, 0, 255, 64 },
    { 0, 64, 64, 128 },
    { 64, 64, 128, 128 },
    { 128, 64, 192, 128 },
    { 192, 64, 255, 128 },
    { 0, 128, 64, 192 },
    { 64, 128, 128, 192 }
};
COMBO_DISPLAY_VALUES g_CD_Values = { 90, 120, 30, 535, 90, -21, 118, 2, -400, 1040, 30, 605, 148 };
_BISHOP_CHARGE_DISPLAY g_Bishop_Display[2] = {
    { 100, -200, 72, 20, 60, 134, 120, 0.8f, { 0, 128, 128 }, { 128, 128 }, { 128 }, 0, 0, 0, 0 },
    { 100, 840, 426, -20, 60, 134, 120, 0.8f, { 0, 128, 128 }, { 128, 128 }, { 128 }, 0, 0, 0, 0 }
};
PANEL_INFO gPanel;
tagXMETER_ANIM gXMeter[2];
tagSUPER_BAR_ANIM gSuperBar[2][3];
char super_4_active[2];
int panel_base_y;                              // our name; the panel's height on the screen once it has slid in
int g_Sprite_Flash_Loop;
tagCOMBO_COUNTER gComboCounter[2];
tagENERGY_METER_ANIM gEnergyMeter[2];
_SPRITE_FLASH g_Sprite_Flash[8];
_PANEL_NUMBERS g_Panel_Numbers[3];
_SUPER_NUMER g_Sup_Num[8];
_SL_SPRITE g_SL_Sprite[2];

/*
================
AssignPanelSprite

Makes the object a sprite that shows a part of a panel texture. texture is an index into panel_texture_list, sub_texture one into panel_sprites, and
sprite the model that the sprite is kept as; it gets the size of the part
================
*/
void AssignPanelSprite(GS_Object_Type *sobject_p, int texture, int sub_texture, MASTER_ENUM sprite)
{
    float u;
    float v;
    float w;
    float h;
    spriteinfo_t spriteInfo;
    spriteinfo_t *pInstance;

    memset(&spriteInfo, 0, sizeof(spriteInfo));
    spriteInfo.type = 0;
    tgtLoadModel(&spriteInfo, sprite, NULL);

    sobject_p->nTex = panel_texture_list[texture].texnum;
    tgtAssociateObjectModel((tgt_Object_Type *) sobject_p, sobject_p->object_number, sprite);
    pInstance = (spriteinfo_t *) tgtGetAssociation(sprite, 0);

    u = panel_sprites[sub_texture].u0;
    v = panel_sprites[sub_texture].v0;
    w = panel_sprites[sub_texture].u1 - panel_sprites[sub_texture].u0 + 1;
    h = panel_sprites[sub_texture].v1 - panel_sprites[sub_texture].v0 + 1;

    pInstance->pfSTs[0][0] = u / 256.0f;
    pInstance->pfSTs[0][1] = v / 256.0f;
    pInstance->pfSTs[1][0] = u / 256.0f;
    pInstance->pfSTs[1][1] = (v + h) / 256.0f;
    pInstance->pfSTs[2][0] = (u + w) / 256.0f;
    pInstance->pfSTs[2][1] = v / 256.0f;
    pInstance->pfSTs[3][0] = (u + w) / 256.0f;
    pInstance->pfSTs[3][1] = (v + h) / 256.0f;

    pInstance->flags = 1;
    pInstance->width = (short) w;
    pInstance->height = (short) h;

    sobject_p->width = (short) w;
    sobject_p->height = (short) h;
    sobject_p->spr_info = pInstance;
    sobject_p->flags |= 0x400;
}

/*
================
DeletePanelSprite

Hides the object and gives it and its sprite back
================
*/
void DeletePanelSprite(GS_Object_Type *sobject_p)
{
    sobject_p->hidden_f = 1;
    sobject_p->header.free = 1;
    tgtRemove_Sprite(sobject_p->spr_info);
}

/*
================
ReAssignPanelSprite

Lets the object's sprite show another part of its texture. Its size stays as it is
================
*/
void ReAssignPanelSprite(GS_Object_Type *sobject_p, int sub_texture)
{
    spriteinfo_t *spriteinfo_p;
    float w;
    float h;
    float u0;
    float u1;
    float v0;
    float v1;
    float s0;
    float s1;
    float t0;
    float t1;

    PX_ASSERT(sobject_p != NULL, 570);
    spriteinfo_p = sobject_p->spr_info;
    PX_ASSERT(spriteinfo_p != NULL, 572);

    w = panel_sprites[sub_texture].u1 - panel_sprites[sub_texture].u0;
    h = panel_sprites[sub_texture].v1 - panel_sprites[sub_texture].v0;

    u0 = panel_sprites[sub_texture].u0;
    u1 = u0 + w;
    v0 = panel_sprites[sub_texture].v0;
    v1 = v0 + h;

    s0 = u0 / 256.0f;
    s1 = u1 / 256.0f;
    t0 = v0 / 256.0f;
    t1 = v1 / 256.0f;

    spriteinfo_p->pfSTs[0][0] = s0;
    spriteinfo_p->pfSTs[0][1] = t0;

    spriteinfo_p->pfSTs[1][0] = s0;
    spriteinfo_p->pfSTs[1][1] = t1;

    spriteinfo_p->pfSTs[2][0] = s1;
    spriteinfo_p->pfSTs[2][1] = t0;

    spriteinfo_p->pfSTs[3][0] = s1;
    spriteinfo_p->pfSTs[3][1] = t1;
}

/*
================
DefaultPanelCallback

Hides the sprite while the panel is switched off, and shows it otherwise
================
*/
void DefaultPanelCallback(GS_Object_Type *sobject_p)
{
    if (!G_Flags2.panel)
    {
        sobject_p->hidden_f = 1;
    }
    else
    {
        sobject_p->hidden_f = 0;
    }
}

/*
================
UpdateTimerPanel

Takes a second off the timer once per second of the match. Not while it is hidden or stopped, not during a fade, widescreen bars, a transition or a
fighter animation that pauses it; a timer of 100 or more stands for a match without a limit
================
*/
void UpdateTimerPanel(GS_Object_Type *sobject_p)
{
    if (sobject_p->hidden_f)
    {
        return;
    }

    if (params2.game_mode != GAME_MODE_ACADEMY && gTimer >= 0 && !fade_active_f && !widescreen_f && !G_Transition_f
            && !anim_p_info[G_Objects[1].animation_info.current_animation]->pad
            && !anim_p_info[G_Objects[2].animation_info.current_animation]->pad)
    {
        if (gTimer < 100)
        {
            if ((loop % GAME_FPS) == 0 && !GameTimer_Pause_f)
            {
                if (gTimer > 0)
                {
                    gTimer--;
                }
            }
        }
    }
}

/*
================
UpdateEnergyBar

An energy bar's routine for each frame. The upper byte of the identifier is the player; 1 in the lower one marks the red bar behind the green one,
which shows how much of the energy can come back. The bar's width follows the energy, and the bar of the first player shrinks towards the middle of
the screen. In practice the dummy has none unless a second pad moves it
================
*/
void UpdateEnergyBar(GS_Object_Type *sobject_p)
{
    int player;
    int health;
    int w;
    spriteinfo_t *ptr;
    static int temp = 10;

    DefaultPanelCallback(sobject_p);
    sobject_p->flags |= 0x400;
    player = (sobject_p->identifier >> 8) & 0xFF;

    if (params2.game_mode == GAME_MODE_PRACTICE && player == dummy_player - 1 && !g_Con.Practice.iDummy_On_Controller_f)
    {
        sobject_p->hidden_f = 1;
        return;
    }
    else if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        sobject_p->hidden_f = 0;
        if (!G_Flags2.panel)
        {
            sobject_p->hidden_f = 1;
            return;
        }
    }

    if (sobject_p->hidden_f)
    {
        return;
    }

    if ((sobject_p->identifier & 1) == 0)
    {
        health = G_Objects[player + 1].energy_meter;
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[player].pBorder[0] + g_Panel_Pos.pBorder[player].pGreen_Health[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[player].pBorder[1] + g_Panel_Pos.pBorder[player].pGreen_Health[1];
    }
    else
    {
        health = G_Objects[player + 1].recoverable_meter;
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[player].pBorder[0] + g_Panel_Pos.pBorder[player].pRed_Health[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[player].pBorder[1] + g_Panel_Pos.pBorder[player].pRed_Health[1];
    }

    PX_ASSERT(health <= MAX_ENERGY, 770);

    ptr = sobject_p->spr_info;
    w = gEnergyMeter[player].barWidth * health / MAX_ENERGY;
    gEnergyMeter[player].baseX = (short) sobject_p->x_scn;
    w += w & 1;

    // temp counts down over and over. Nothing reads it
    temp--;
    if (temp < 0)
    {
        temp = gEnergyMeter[player].barWidth;
    }
    if (temp > gEnergyMeter[player].barWidth)
    {
        temp = gEnergyMeter[player].barWidth;
    }

    if (w == 0)
    {
        sobject_p->hidden_f = 1;
    }
    else
    {
        ptr->width = w;
        sobject_p->hidden_f = 0;
    }

    if (player == 0)
    {
        sobject_p->x_scn = gEnergyMeter[player].baseX + (float) (gEnergyMeter[player].barWidth - w);
    }
}

/*
================
UpdateSuperBar

The routine for each frame of the first three super bars. The upper byte of the identifier is the player, the lower one the bar. The bars hold 20,
30 and 40 units, and have their own colour until they are full; the width follows what is in them, and the bars of the second player shrink towards
the edge of the screen. In practice the dummy has none unless a second pad moves it
================
*/
void UpdateSuperBar(GS_Object_Type *sobject_p)
{
    int wPos;
    int player;
    int index;
    int amount;
    int divAmount;
    int width;                  // our name
    spriteinfo_t *ptr;

    DefaultPanelCallback(sobject_p);

    if (sobject_p->hidden_f)
    {
        return;
    }

    player = sobject_p->identifier >> 8;
    index = sobject_p->identifier & 0xFF;

    if (params2.game_mode == GAME_MODE_PRACTICE && player == dummy_player - 1 && !g_Con.Practice.iDummy_On_Controller_f)
    {
        sobject_p->hidden_f = 1;
        return;
    }

    sobject_p->hidden_f = 0;

    switch (index)
    {
    case 0:
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[player].pBorder[0] + g_Panel_Pos.pBorder[player].pSup_Bar1[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[player].pBorder[1] + g_Panel_Pos.pBorder[player].pSup_Bar1[1];
        amount = G_Objects[player + 1].super1;
        divAmount = 20;
        if (amount < 20 * 256)
        {
            Set_Sprite_RGB_Object(sobject_p, PM_Rgb[3].iRGB[0], PM_Rgb[3].iRGB[1], PM_Rgb[3].iRGB[2]);
        }
        break;

    case 1:
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[player].pBorder[0] + g_Panel_Pos.pBorder[player].pSup_Bar2[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[player].pBorder[1] + g_Panel_Pos.pBorder[player].pSup_Bar2[1];
        amount = G_Objects[player + 1].super2;
        divAmount = 30;
        if (amount < 30 * 256)
        {
            Set_Sprite_RGB_Object(sobject_p, PM_Rgb[4].iRGB[0], PM_Rgb[4].iRGB[1], PM_Rgb[4].iRGB[2]);
        }
        break;

    case 2:
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[player].pBorder[0] + g_Panel_Pos.pBorder[player].pSup_Bar3[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[player].pBorder[1] + g_Panel_Pos.pBorder[player].pSup_Bar3[1];
        amount = G_Objects[player + 1].super3;
        divAmount = 40;
        if (amount < 40 * 256)
        {
            Set_Sprite_RGB_Object(sobject_p, PM_Rgb[5].iRGB[0], PM_Rgb[5].iRGB[1], PM_Rgb[5].iRGB[2]);
        }
        break;
    }

    gSuperBar[player][index].baseX = (short) sobject_p->x_scn;
    amount = amount >> 8;
    amount = amount * SUPER_BAR_MAX / divAmount;

    PX_ASSERT(amount <= SUPER_BAR_MAX, 922);

    width = gSuperBar[player][index].barWidth * amount / SUPER_BAR_MAX;
    wPos = width + (width & 1);
    ptr = sobject_p->spr_info;

    if (wPos == 0)
    {
        sobject_p->hidden_f = 1;
    }
    else
    {
        ptr->width = wPos;
        sobject_p->hidden_f = 0;
    }

    if (player == 1)
    {
        sobject_p->x_scn = gSuperBar[player][index].baseX + (float) (gSuperBar[player][index].barWidth - wPos);
    }
}

/*
================
UpdateSuperBar4

The routine for each frame of the frame around all super bars, which is there once the other three are full. A sprite with something in the lower
byte of its identifier would flash; none has it, and the two parts 37 and 38 of the texture are empty
================
*/
void UpdateSuperBar4(GS_Object_Type *sobject_p)
{
    int hide_f;
    int player;
    int bar;
    int iAmount;
    int iMaxAmount;

    if (!G_Flags2.panel)
    {
        hide_f = 1;
    }
    else
    {
        hide_f = 0;
    }

    if (!hide_f)
    {
        player = sobject_p->identifier >> 8;
        bar = sobject_p->identifier & 0xFF;

        if (params2.game_mode == GAME_MODE_PRACTICE && player == dummy_player - 1 && !g_Con.Practice.iDummy_On_Controller_f)
        {
            sobject_p->hidden_f = 1;
            return;
        }

        sobject_p->hidden_f = 0;

        iAmount = G_Objects[player + 1].super1 >> 8;
        iAmount += G_Objects[player + 1].super2 >> 8;
        iAmount += G_Objects[player + 1].super3 >> 8;
        iMaxAmount = 90;

        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[player].pBorder[0] + g_Panel_Pos.pBorder[player].pSup_Bar4[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[player].pBorder[1] + g_Panel_Pos.pBorder[player].pSup_Bar4[1];

        if (iAmount == iMaxAmount)
        {
            super_4_active[player] = 3;
        }
        else
        {
            super_4_active[player] = 0;
        }

        if (super_4_active[player] == 3)
        {
            hide_f = 0;
            if (bar)
            {
                if (g_game_frame_count & 0x10)
                {
                    ReAssignPanelSprite(sobject_p, 38);
                }
                else
                {
                    ReAssignPanelSprite(sobject_p, 37);
                }
            }
        }
        else
        {
            hide_f = 1;
        }
    }

    sobject_p->hidden_f = hide_f;
}

/*
================
UpdateRoundWins

The routine for each frame of a sign for a won round. The upper byte of the identifier is the player, the lower one the round; the sign is lit once
the player has won that many
================
*/
void UpdateRoundWins(GS_Object_Type *sobject_p)
{
    int player;
    int round;

    DefaultPanelCallback(sobject_p);

    if (sobject_p->hidden_f)
    {
        return;
    }

    player = sobject_p->identifier >> 8;
    round = sobject_p->identifier & 0xFF;

    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[player].pBorder[0]
            + g_Panel_Pos.pBorder[player].pRounds[0] + g_Panel_Pos.pBorder[player].pRound_Offset[0] * round;
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[player].pBorder[1]
            + g_Panel_Pos.pBorder[player].pRounds[1] + g_Panel_Pos.pBorder[player].pRound_Offset[1];

    if (round < G_Objects[player + 1].wins)
    {
        ReAssignPanelSprite(sobject_p, 54);
    }
    else
    {
        ReAssignPanelSprite(sobject_p, 53);
    }
}

/*
================
InitTimerPanel

Works out where the timer stands and makes its background. In practice there is none
================
*/
void InitTimerPanel()
{
    GS_Object_Type *sobject_p;

    if (params2.game_mode == GAME_MODE_ACADEMY)
    {
        gPanel.panelPos.timerX = 480;
        gPanel.panelPos.timerY = 76;
    }
    else
    {
        gPanel.panelPos.timerX = g_Panel_Pos.pBase[0];
        gPanel.panelPos.timerY = g_Panel_Pos.pBase[1];
    }

    if (params2.game_mode != GAME_MODE_PRACTICE)
    {
        sobject_p = GetAvailableObject();
        AssignPanelSprite(sobject_p, 0, 49, TIMER_BACKGROUND_SPRITE);
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pTime_Border[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pTime_Border[1];
        sobject_p->flags = 0x430;
        sobject_p->sort_adjust = 0;
        sobject_p->alpha = 48;
        sobject_p->UpdateRoutine = Update_Timer_Graphic;
    }
}

/*
================
Update_Timer_Graphic

The routine for each frame of the timer's background: puts it where the panel is
================
*/
void Update_Timer_Graphic(GS_Object_Type *sobject_p)
{
    DefaultPanelCallback(sobject_p);

    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pTime_Border[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pTime_Border[1];
}

/*
================
InitPlayer1EnergyBar

Makes the first player's energy bar from two sprites: a red one behind, which shows how much of the energy can come back, and the green one. They
are skewed like the panel's frame
================
*/
void InitPlayer1EnergyBar()
{
    GS_Object_Type *sobject_p;

    gPanel.panelPos.playerPanelPos[0].picX = 60;
    gPanel.panelPos.playerPanelPos[0].picY = 154;
    gPanel.panelPos.playerPanelPos[0].energyMeterX = 112;
    gPanel.panelPos.playerPanelPos[0].energyMeterY = 155;

    sobject_p = GetAvailableObject();
    AssignPanelSprite(sobject_p, 0, 43, REPLENISH_BAR_SPRITE);
    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0] + g_Panel_Pos.pBorder[0].pRed_Health[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1] + g_Panel_Pos.pBorder[0].pRed_Health[1];
    sobject_p->identifier = 1;
    sobject_p->sort_adjust = 1;
    sobject_p->spr_info->sSkew_Corner[0] += 148;
    sobject_p->spr_info->sSkew_Corner[2] += 148;
    Set_Sprite_RGB_Object(sobject_p, PM_Rgb[0].iRGB[0], PM_Rgb[0].iRGB[1], PM_Rgb[0].iRGB[2]);
    sobject_p->UpdateRoutine = UpdateEnergyBar;
    gEnergyMeter[0].barWidth = sobject_p->spr_info->width;
    gEnergyMeter[0].baseX = (short) sobject_p->x_scn;

    sobject_p = GetAvailableObject();
    AssignPanelSprite(sobject_p, 0, 44, ENERGY_BAR_SPRITE);
    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0] + g_Panel_Pos.pBorder[0].pGreen_Health[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1] + g_Panel_Pos.pBorder[0].pGreen_Health[1];
    sobject_p->spr_info->sSkew_Corner[0] += 148;
    sobject_p->spr_info->sSkew_Corner[2] += 148;
    Set_Sprite_RGB_Object(sobject_p, PM_Rgb[1].iRGB[0], PM_Rgb[1].iRGB[1], PM_Rgb[1].iRGB[2]);
    sobject_p->identifier = 0;
    sobject_p->sort_adjust = 2;
    sobject_p->UpdateRoutine = UpdateEnergyBar;
}

/*
================
InitPlayer1Character

Makes the first player's signs for won rounds, as many as it takes to win the match
================
*/
void InitPlayer1Character()
{
    int i;
    int numRounds;
    GS_Object_Type *sobject_p;

    numRounds = (gNumOfRounds >> 1) + 1;
    for (i = 0; i < numRounds; i++)
    {
        sobject_p = GetAvailableObject();
        AssignPanelSprite(sobject_p, 0, 53, ROUND_SPRITE);
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0]
                + g_Panel_Pos.pBorder[0].pRounds[0] + g_Panel_Pos.pBorder[0].pRound_Offset[0] * i;
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1]
                + g_Panel_Pos.pBorder[0].pRounds[1] + g_Panel_Pos.pBorder[0].pRound_Offset[1];
        sobject_p->sort_adjust = 6;
        sobject_p->identifier = i;
        sobject_p->UpdateRoutine = UpdateRoundWins;
    }
}

/*
================
InitPlayer1SuperBars

Makes the first player's three super bars, and the frame around them that is shown while all three are full
================
*/
void InitPlayer1SuperBars()
{
    int i;
    GS_Object_Type *sobject_p;

    i = 0;
    while (i < 3)
    {
        sobject_p = GetAvailableObject();
        g_SL_Sprite[0].pGSObject[i] = sobject_p;
        g_Sup_Num[i].pMeter_Sprite = sobject_p;
        AssignPanelSprite(sobject_p, 0, 45 + i, (MASTER_ENUM) (SUPER_1_OFF_SPRITE + i));
        sobject_p->sort_adjust = 3;
        sobject_p->identifier = i;
        sobject_p->UpdateRoutine = UpdateSuperBar;
        Set_Sprite_RGB_Object(sobject_p, PM_Rgb[2].iRGB[0], PM_Rgb[2].iRGB[1], PM_Rgb[2].iRGB[2]);

        switch (45 + i)
        {
        case 45:
            sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0] + g_Panel_Pos.pBorder[0].pSup_Bar1[0];
            sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1] + g_Panel_Pos.pBorder[0].pSup_Bar1[1];
            sobject_p->spr_info->sSkew_Corner[0] -= 120;
            sobject_p->spr_info->sSkew_Corner[2] -= 120;
            break;
        case 46:
            sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0] + g_Panel_Pos.pBorder[0].pSup_Bar2[0];
            sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1] + g_Panel_Pos.pBorder[0].pSup_Bar2[1];
            sobject_p->spr_info->sSkew_Corner[0] -= 120;
            sobject_p->spr_info->sSkew_Corner[2] -= 120;
            break;
        case 47:
            sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0] + g_Panel_Pos.pBorder[0].pSup_Bar3[0];
            sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1] + g_Panel_Pos.pBorder[0].pSup_Bar3[1];
            sobject_p->spr_info->sSkew_Corner[0] -= 275;
            sobject_p->spr_info->sSkew_Corner[2] -= 275;
            break;
        }

        gSuperBar[0][i].barWidth = sobject_p->spr_info->width;
        gSuperBar[0][i].baseX = (short) sobject_p->x_scn;
        i++;
    }

    sobject_p = GetAvailableObject();
    g_SL_Sprite[0].pGSObject[3] = sobject_p;
    g_Sup_Num[3].pMeter_Sprite = sobject_p;
    AssignPanelSprite(sobject_p, 0, 48, SUPER_4_SPRITE);
    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0] + g_Panel_Pos.pBorder[0].pSup_Bar4[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1] + g_Panel_Pos.pBorder[0].pSup_Bar4[1];
    Set_Sprite_RGB_Object(sobject_p, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
    sobject_p->identifier = 0;
    sobject_p->sort_adjust = 4;
    sobject_p->UpdateRoutine = UpdateSuperBar4;
    sobject_p->hidden_f = 1;
    super_4_active[0] = 0;
}

/*
================
InitPlayer2EnergyBar

Makes the second player's energy bar, the mirror image of the first player's
================
*/
void InitPlayer2EnergyBar()
{
    int characterType;
    GS_Object_Type *sobject_p;

    characterType = 1;
    gPanel.panelPos.playerPanelPos[characterType].picX = 520;
    gPanel.panelPos.playerPanelPos[characterType].picY = 154;

    sobject_p = GetAvailableObject();
    AssignPanelSprite(sobject_p, 0, 43, REPLENISH_BAR_SPRITE);
    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0] + g_Panel_Pos.pBorder[1].pRed_Health[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1] + g_Panel_Pos.pBorder[1].pRed_Health[1];
    sobject_p->identifier = 0x101;
    sobject_p->flipped_f = 1;
    sobject_p->sort_adjust = 1;
    sobject_p->spr_info->sSkew_Corner[0] -= 148;
    sobject_p->spr_info->sSkew_Corner[2] -= 148;
    Set_Sprite_RGB_Object(sobject_p, PM_Rgb[0].iRGB[0], PM_Rgb[0].iRGB[1], PM_Rgb[0].iRGB[2]);
    sobject_p->UpdateRoutine = UpdateEnergyBar;
    gEnergyMeter[1].barWidth = sobject_p->spr_info->width;
    gEnergyMeter[1].baseX = (short) sobject_p->x_scn;

    sobject_p = GetAvailableObject();
    AssignPanelSprite(sobject_p, 0, 44, ENERGY_BAR_SPRITE);
    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0] + g_Panel_Pos.pBorder[1].pGreen_Health[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1] + g_Panel_Pos.pBorder[1].pGreen_Health[1];
    sobject_p->spr_info->sSkew_Corner[0] -= 148;
    sobject_p->spr_info->sSkew_Corner[2] -= 148;
    Set_Sprite_RGB_Object(sobject_p, PM_Rgb[1].iRGB[0], PM_Rgb[1].iRGB[1], PM_Rgb[1].iRGB[2]);
    sobject_p->identifier = 0x100;
    sobject_p->flipped_f = 1;
    sobject_p->sort_adjust = 2;
    sobject_p->UpdateRoutine = UpdateEnergyBar;
}

/*
================
InitPlayer2Character

Makes the second player's signs for won rounds, as many as it takes to win the match
================
*/
void InitPlayer2Character()
{
    int i;
    int numRounds;
    GS_Object_Type *sobject_p;

    numRounds = (gNumOfRounds >> 1) + 1;
    for (i = 0; i < numRounds; i++)
    {
        sobject_p = GetAvailableObject();
        AssignPanelSprite(sobject_p, 0, 53, ROUND_SPRITE);
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0]
                + g_Panel_Pos.pBorder[1].pRounds[0] + g_Panel_Pos.pBorder[1].pRound_Offset[0] * i;
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1]
                + g_Panel_Pos.pBorder[1].pRounds[1] + g_Panel_Pos.pBorder[1].pRound_Offset[1];
        sobject_p->sort_adjust = 6;
        sobject_p->flipped_f = 1;
        sobject_p->identifier = i | 0x100;
        sobject_p->UpdateRoutine = UpdateRoundWins;
    }
}

/*
================
InitPlayer2SuperBars

Makes the second player's three super bars, and the frame around them that is shown while all three are full
================
*/
void InitPlayer2SuperBars()
{
    int i;
    GS_Object_Type *sobject_p;

    i = 0;
    while (i < 3)
    {
        sobject_p = GetAvailableObject();
        g_SL_Sprite[1].pGSObject[i] = sobject_p;
        g_Sup_Num[i + 4].pMeter_Sprite = sobject_p;
        AssignPanelSprite(sobject_p, 0, 45 + i, (MASTER_ENUM) (SUPER_1_OFF_SPRITE + i));
        sobject_p->sort_adjust = 3;
        sobject_p->identifier = i | 0x100;
        sobject_p->UpdateRoutine = UpdateSuperBar;
        Set_Sprite_RGB_Object(sobject_p, PM_Rgb[2].iRGB[0], PM_Rgb[2].iRGB[1], PM_Rgb[2].iRGB[2]);

        switch (45 + i)
        {
        case 45:
            sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0] + g_Panel_Pos.pBorder[1].pSup_Bar1[0];
            sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1] + g_Panel_Pos.pBorder[1].pSup_Bar1[1];
            sobject_p->spr_info->sSkew_Corner[0] += 120;
            sobject_p->spr_info->sSkew_Corner[2] += 120;
            break;
        case 46:
            sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0] + g_Panel_Pos.pBorder[1].pSup_Bar2[0];
            sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1] + g_Panel_Pos.pBorder[1].pSup_Bar2[1];
            sobject_p->spr_info->sSkew_Corner[0] += 120;
            sobject_p->spr_info->sSkew_Corner[2] += 120;
            break;
        case 47:
            sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0] + g_Panel_Pos.pBorder[1].pSup_Bar3[0];
            sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1] + g_Panel_Pos.pBorder[1].pSup_Bar3[1];
            sobject_p->spr_info->sSkew_Corner[0] += 275;
            sobject_p->spr_info->sSkew_Corner[2] += 275;
            break;
        }

        gSuperBar[1][i].barWidth = sobject_p->spr_info->width;
        gSuperBar[1][i].baseX = (short) sobject_p->x_scn;
        i++;
    }

    sobject_p = GetAvailableObject();
    g_SL_Sprite[1].pGSObject[3] = sobject_p;
    g_Sup_Num[7].pMeter_Sprite = sobject_p;
    AssignPanelSprite(sobject_p, 0, 48, SUPER_4_SPRITE);
    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0] + g_Panel_Pos.pBorder[1].pSup_Bar4[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1] + g_Panel_Pos.pBorder[1].pSup_Bar4[1];
    Set_Sprite_RGB_Object(sobject_p, PM_Rgb[2].iRGB[0], PM_Rgb[2].iRGB[1], PM_Rgb[2].iRGB[2]);
    sobject_p->identifier = 0x100;
    sobject_p->sort_adjust = 4;
    sobject_p->flipped_f = 1;
    sobject_p->hidden_f = 1;
    super_4_active[1] = 0;
    sobject_p->UpdateRoutine = UpdateSuperBar4;
}

/*
================
InitPanel

Makes all sprites of the panel, and sets the height at which it comes to rest. In practice there are no won rounds
================
*/
void InitPanel()
{
    int ii;

    if (params2.game_mode != GAME_MODE_PRACTICE)
    {
        InitTimerPanel();

        InitPlayer1EnergyBar();
        InitPlayer1Character();
        InitPlayer1SuperBars();
        Init_Player1_Background();

        InitPlayer2EnergyBar();
        InitPlayer2Character();
        InitPlayer2SuperBars();
        Init_Player2_Background();
    }
    else
    {
        InitTimerPanel();

        InitPlayer1EnergyBar();
        InitPlayer2EnergyBar();
        InitPlayer1SuperBars();
        Init_Player1_Background();
        InitPlayer2SuperBars();
        Init_Player2_Background();
    }

    Init_Screen_Flash();
    Init_No_Super();
    Init_Story_Continue();
    Init_Panel_Numbers();
    Init_Transition_Icons();
    Init_Super_Numbers();

    for (ii = 0; ii < MAX_PLAYERS; ii++)
    {
        Init_Character_Names(ii);
        Init_Flying_Meter(ii);
    }

    if (G_Pal_Flag)
    {
        panel_base_y = 43;
    }
    else
    {
        panel_base_y = 67;
    }
}

/*
================
UpdateSuperBarFullState

Empty in the release
================
*/
void UpdateSuperBarFullState(int player, int bar)
{
}

/*
================
UpdateSuperBarStates

Goes over the three super bars of a player and does nothing with them; what stood here isn't in the release any more
================
*/
void UpdateSuperBarStates(int i)
{
    int j;

    for (j = 0; j < 3; j++)
    {
    }
}

/*
================
UpdateComboMeterHits

Shows a combo of this many hits from now on, for iCount frames
================
*/
void UpdateComboMeterHits(int player, int numHits)
{
    gComboCounter[player].display_f = 1;
    gComboCounter[player].numHits = numHits;
    gComboCounter[player].counter = g_CD_Values.iCount;
}

/*
================
UpdateComboMeter

Counts the hits of a combo and writes "HITS" under the number, for a while after the last one. The remark about the combo starts after iStart_Rate
frames
================
*/
void UpdateComboMeter(int player)
{
    char tempString[255];
    int x;
    int y;

    if (!G_Flags2.panel || !widescreen_list[0].sobject_p->hidden_f || g_Con.iState)
    {
        ResetComboCounter();
        return;
    }

    if (G_Objects[player + 1].combo_hits + G_Objects[player + 1].multi_hits >= 2)
    {
        UpdateComboMeterHits(player, G_Objects[player + 1].combo_hits + G_Objects[player + 1].multi_hits);
    }

    if (!gComboCounter[player].display_f)
    {
        return;
    }

    switch (player)
    {
    case 0:
        x = g_CD_Values.iHits_x1;
        y = g_CD_Values.iHits_y;
        break;
    case 1:
        x = g_CD_Values.iHits_x2;
        y = g_CD_Values.iHits_y;
        break;
    }

    sprintf(tempString, "%d", gComboCounter[player].numHits);
    PrintString(x, y, 0xFF7F7F80, 1, "HITS");

    if (gComboCounter[player].counter == g_CD_Values.iStart_Rate)
    {
        StartComboRating(player, gComboCounter[player].numHits);
    }

    gComboCounter[player].counter--;

    if (gComboCounter[player].counter < 0)
    {
        gComboCounter[player].display_f = 0;
    }
}

/*
================
ResetComboCounter

Takes the counted combos of both players away
================
*/
void ResetComboCounter()
{
    gComboCounter[0].counter = 0;
    gComboCounter[0].display_f = 0;
    gComboCounter[0].numHits = 0;

    gComboCounter[1].counter = 0;
    gComboCounter[1].display_f = 0;
    gComboCounter[1].numHits = 0;
}

/*
================
Drain_Super_For_Flying

Empty: flying doesn't cost anything
================
*/
void Drain_Super_For_Flying(G_Object_Type *pObject, int iDrain)
{
}

/*
================
UpdatePanel

The panel's work for one frame: its place on the screen, what the kind of match shows of it, and all of its parts that have no routine of their own
================
*/
void UpdatePanel()
{
    int ii;

    G_Text_Sort_Adjust = 2000;
    Update_Screen_Flash();

    if (widescreen_list[0].sobject_p->hidden_f == 1)
    {
        g_Panel_Pos.pBase[0] = 320;
        g_Panel_Pos.pBase[1] = panel_base_y;
        g_Panel_Slide.bActive = false;
    }
    else
    {
        Panel_Intro_Slide();
    }

    if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        if (gPracticeInfo.display == 1 || gPracticeInfo.display == 3)
        {
            G_Flags2.panel = 0;
        }
        else
        {
            G_Flags2.panel = 1;
        }
    }

    if (params2.game_mode == GAME_MODE_STORY)
    {
        Story_Survival_Timer();
    }

    Update_Bishop_Charge_Display();
    Super_Lock();
    Update_Panel_Numbers();
    UpdateComboMeter(0);
    UpdateComboRating(0);
    Do_Consecutive_Wins();
    Update_Sprite_Flash();

    if (params2.game_mode != GAME_MODE_ACADEMY)
    {
        UpdateComboMeter(1);
        UpdateComboRating(1);
    }

    if (!Exit_Set)
    {
        for (ii = 0; ii < MAX_PLAYERS; ii++)
        {
            Update_Character_Names(ii);
        }
    }
}

/*
================
Init_Character_Names

Works out where the name of the player's character stands. The name of the second player ends at its place instead of beginning there
================
*/
void Init_Character_Names(int iPlayer)
{
    G_Object_Type *pObject;
    int length;                 // our name

    pObject = &G_Objects[iPlayer + 1];

    if (iPlayer == 0)
    {
        gPanel.panelPos.playerPanelPos[iPlayer].nameX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                + g_Panel_Pos.pBorder[iPlayer].pName[0];
        gPanel.panelPos.playerPanelPos[iPlayer].nameY = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[iPlayer].pBorder[1]
                + g_Panel_Pos.pBorder[iPlayer].pName[1];
    }
    else
    {
        length = GetPixelLengthLarge(cpPanel_Char_Names[pObject->character_type]);
        gPanel.panelPos.playerPanelPos[iPlayer].nameX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                + g_Panel_Pos.pBorder[iPlayer].pName[0] - length;
        gPanel.panelPos.playerPanelPos[iPlayer].nameY = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[iPlayer].pBorder[1]
                + g_Panel_Pos.pBorder[iPlayer].pName[1];
    }
}

/*
================
Update_Character_Names

Writes the name of the player's character. Not during a fade, and not for the computer's fighter while a taunt of the arcade mode is on the screen.
The names of Lady Deathstrike and Nightcrawler are narrower than the others, and stand further to the right on the second player's side
================
*/
void Update_Character_Names(int iPlayer)
{
    G_Object_Type *pObject;
    int iOffset;                                // our name
    static float fName_Scale = 0.7f;            // our name
    static int iOffset_Ladydeath = 81;          // our name
    static int iOffset_Nightcrawler = 63;       // our name

    pObject = &G_Objects[iPlayer + 1];

    if (!G_Flags2.panel)
    {
        return;
    }

    if (fade_active_f == 1)
    {
        return;
    }

    if (g_Start_Taunt.iText_Active_f && iPlayer == 2 - human_player)
    {
        return;
    }

    Init_Character_Names(iPlayer);

    if (params2.game_mode != GAME_MODE_PRACTICE || iPlayer + 1 == human_player || g_Con.Practice.iDummy_On_Controller_f)
    {
        if (pObject->character_type == 16 || pObject->character_type == 10)     // lady deathstrike, nightcrawler
        {
            iOffset = 0;
            if (iPlayer != 0)
            {
                if (pObject->character_type == 16)
                {
                    iOffset = iOffset_Ladydeath;
                }
                else if (pObject->character_type == 10)
                {
                    iOffset = iOffset_Nightcrawler;
                }
            }

            PrintStringScaled(gPanel.panelPos.playerPanelPos[iPlayer].nameX + iOffset, gPanel.panelPos.playerPanelPos[iPlayer].nameY, 0xFF000001, 1,
                    cpPanel_Char_Names[pObject->character_type], fName_Scale, 1.0f);
        }
        else
        {
            PrintString(gPanel.panelPos.playerPanelPos[iPlayer].nameX, gPanel.panelPos.playerPanelPos[iPlayer].nameY, 0xFF000001, 1,
                    cpPanel_Char_Names[pObject->character_type]);
        }
    }
}

/*
================
Init_Flying_Meter

Works out where the word "flying" and the time that is left stand for this player
================
*/
void Init_Flying_Meter(int iPlayer)
{
    if (iPlayer == 0)
    {
        gPanel.panelPos.playerPanelPos[iPlayer].sFlyX = 30;
        gPanel.panelPos.playerPanelPos[iPlayer].sFly_CountX = 100;
    }
    else
    {
        gPanel.panelPos.playerPanelPos[iPlayer].sFlyX = 520;
        gPanel.panelPos.playerPanelPos[iPlayer].sFly_CountX = 45;
    }

    gPanel.panelPos.playerPanelPos[iPlayer].sFlyY = 95;
    gPanel.panelPos.playerPanelPos[iPlayer].sFly_CountY = 95;
}

/*
================
Update_Flying_Meter

Writes "flying" and how much of it is left to the player's character, 100 at the start
================
*/
void Update_Flying_Meter(int iPlayer)
{
    char pcTime[4];
    int iTimeX;
    int iTimeY;                 // our name
    int iTime;                  // our name
    G_Object_Type *pObject;

    pObject = &G_Objects[iPlayer + 1];

    if (!G_Flags2.panel)
    {
        return;
    }

    PrintString(gPanel.panelPos.playerPanelPos[iPlayer].sFlyX, gPanel.panelPos.playerPanelPos[iPlayer].sFlyY, 255, 1, "flying");

    iTime = pObject->flying_count / 6;
    sprintf(pcTime, "%d", iTime);

    if (iPlayer == 0)
    {
        iTimeX = gPanel.panelPos.playerPanelPos[0].sFlyX + gPanel.panelPos.playerPanelPos[0].sFly_CountX;
    }
    else
    {
        iTimeX = gPanel.panelPos.playerPanelPos[iPlayer].sFlyX - gPanel.panelPos.playerPanelPos[iPlayer].sFly_CountX;
    }

    iTimeY = gPanel.panelPos.playerPanelPos[iPlayer].sFly_CountY;
    PrintStringScaled(iTimeX, iTimeY, 255, 1, pcTime, 0.8f, 0.8f);
}

/*
================
DefaultPanelNumberCallback

Hides the sprite while the panel is switched off
================
*/
void DefaultPanelNumberCallback(GS_Object_Type *sobject_p)
{
    if (!G_Flags2.panel)
    {
        sobject_p->hidden_f = 1;
    }
}

/*
================
Init_Panel_Numbers

Makes the sprites of the numbers, three for each: the timer and the hits of both players' combos
================
*/
void Init_Panel_Numbers()
{
    int ii;
    int jj;
    GS_Object_Type *sobject_p;  // our name

    for (ii = 0; ii < 3; ii++)
    {
        for (jj = 0; jj < 3; jj++)
        {
            g_Panel_Numbers[ii].pPanel_Number_Sprite[jj] = GetAvailableObject();
            sobject_p = g_Panel_Numbers[ii].pPanel_Number_Sprite[jj];
            sobject_p->ys = 1.5f;
            AssignPanelSprite(sobject_p, 0, 61, TIMER_BACKGROUND_SPRITE);
            sobject_p->x_scn = gPanel.panelPos.timerX;
            sobject_p->y_scn = gPanel.panelPos.timerY;
            if (ii == 0)
            {
                sobject_p->flags = 0x430;
            }
            else
            {
                sobject_p->flags = 0x830;
            }
            sobject_p->sort_adjust = 6;
            sobject_p->UpdateRoutine = DefaultPanelNumberCallback;
            g_Panel_Numbers[ii].iID = ii;
        }
    }
}

/*
================
Update_Panel_Numbers

Shows the timer and the hits of the combos, or hides their sprites. In practice and in the story's matches against the clock there is no timer
================
*/
void Update_Panel_Numbers()
{
    int ii;
    int jj;

    if (!G_Flags2.panel)
    {
        return;
    }

    if (params2.game_mode != GAME_MODE_PRACTICE && !isStory_Timed_Survival(G_Match_Number))
    {
        UpdateTimerPanel(g_Panel_Numbers[0].pPanel_Number_Sprite[0]);
        Set_Panel_Number_Positions(gTimer, 0);
    }
    else
    {
        for (ii = 0; ii < 3; ii++)
        {
            g_Panel_Numbers[0].pPanel_Number_Sprite[ii]->hidden_f = 1;
        }
    }

    for (ii = 1; ii < 3; ii++)
    {
        jj = ii - 1;
        if (gComboCounter[jj].display_f == 1)
        {
            Set_Panel_Number_Positions(gComboCounter[jj].numHits, ii);
        }
        else
        {
            for (jj = 0; jj < 3; jj++)
            {
                g_Panel_Numbers[ii].pPanel_Number_Sprite[jj]->hidden_f = 1;
            }
        }
    }
}

/*
================
Set_Panel_Number_Positions

Shows iNumber with one to three sprites of a number, digit by digit. iID says which number it is: 0 the timer, which turns red towards its end and
stops at 99, 1 and 2 the hits of a combo of the first and the second player, which turn red the more there are. Above 999 it shows 0
================
*/
void Set_Panel_Number_Positions(int iNumber, int iID)
{
    int ii;
    int iTemp_Num;
    int iTemp_Num2;             // our name
    int iColor_Temp;
    int iPosition_f;
    GS_Object_Type *sobject_p;

    iPosition_f = 0;

    if (iNumber < 0 || iNumber > 999)
    {
        iNumber = 0;
    }

    for (ii = 0; ii < 3; ii++)
    {
        sobject_p = g_Panel_Numbers[iID].pPanel_Number_Sprite[ii];

        switch (iID)
        {
        case 0:
            sobject_p->x_scn = g_Panel_Pos.pBase[0];
            sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pTime_Num[1];
            iPosition_f = 0;

            if (iNumber >= 0 && iNumber <= 10)
            {
                iColor_Temp = iNumber * 255 / 10;
                if (iColor_Temp < 0 || iColor_Temp > 255)
                {
                    iColor_Temp = 0;
                }
                Set_Sprite_RGB_Object(sobject_p, 255, iColor_Temp, 0);
            }
            else
            {
                Set_Sprite_RGB_Object(sobject_p, 128, 128, 128);
            }

            if (iNumber < 0 || iNumber > 99)
            {
                iNumber = 99;
            }
            break;

        case 1:
            sobject_p->x_scn = g_CD_Values.iHits_x1 + g_CD_Values.iHits_Offset1;
            sobject_p->y_scn = g_CD_Values.iHits_y + g_CD_Values.iHits_Offest_y;
            iPosition_f = 1;

            iColor_Temp = 255 - gComboCounter[0].numHits * 16;
            if (iColor_Temp < 0)
            {
                iColor_Temp = 0;
            }
            Set_Sprite_RGB_Object(sobject_p, 255, iColor_Temp, 0);
            break;

        case 2:
            sobject_p->x_scn = g_CD_Values.iHits_x2 + g_CD_Values.iHits_Offset2;
            sobject_p->y_scn = g_CD_Values.iHits_y + g_CD_Values.iHits_Offest_y;
            iPosition_f = 2;

            iColor_Temp = 255 - gComboCounter[1].numHits * 16;
            if (iColor_Temp < 0)
            {
                iColor_Temp = 0;
            }
            Set_Sprite_RGB_Object(sobject_p, 255, iColor_Temp, 0);
            break;
        }
    }

    if (iNumber >= 0 && iNumber <= 9)
    {
        ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[0], g_PN_Sprite_Lookup[iNumber]);

        g_Panel_Numbers[iID].pPanel_Number_Sprite[0]->hidden_f = 0;
        g_Panel_Numbers[iID].pPanel_Number_Sprite[1]->hidden_f = 1;
        g_Panel_Numbers[iID].pPanel_Number_Sprite[2]->hidden_f = 1;
    }
    else if (iNumber >= 10 && iNumber <= 99)
    {
        switch (iPosition_f)
        {
        case 0:
            iTemp_Num = iNumber % 10;
            g_Panel_Numbers[iID].pPanel_Number_Sprite[0]->x_scn += g_Panel_Pos.pTime_Num[0] + g_Panel_Pos.pTime_Base[0];
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[0], g_PN_Sprite_Lookup[iTemp_Num]);

            iTemp_Num = iNumber - iTemp_Num;
            iTemp_Num = iTemp_Num / 10;
            g_Panel_Numbers[iID].pPanel_Number_Sprite[1]->x_scn -= g_Panel_Pos.pTime_Num[0] * 2 - g_Panel_Pos.pTime_Base[0];
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[1], g_PN_Sprite_Lookup[iTemp_Num]);
            break;

        case 1:
            iTemp_Num = iNumber % 10;
            g_Panel_Numbers[iID].pPanel_Number_Sprite[0]->x_scn += g_Panel_Pos.pTime_Num[0] * 3 + g_Panel_Pos.pTime_Base[0];
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[0], g_PN_Sprite_Lookup[iTemp_Num]);

            iTemp_Num = iNumber - iTemp_Num;
            iTemp_Num = iTemp_Num / 10;
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[1], g_PN_Sprite_Lookup[iTemp_Num]);
            break;

        case 2:
            iTemp_Num = iNumber % 10;
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[0], g_PN_Sprite_Lookup[iTemp_Num]);

            iTemp_Num = iNumber - iTemp_Num;
            iTemp_Num = iTemp_Num / 10;
            g_Panel_Numbers[iID].pPanel_Number_Sprite[1]->x_scn -= g_Panel_Pos.pTime_Num[0] * 3 - g_Panel_Pos.pTime_Base[0] + 12;
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[1], g_PN_Sprite_Lookup[iTemp_Num]);
            break;
        }

        g_Panel_Numbers[iID].pPanel_Number_Sprite[0]->hidden_f = 0;
        g_Panel_Numbers[iID].pPanel_Number_Sprite[1]->hidden_f = 0;
        g_Panel_Numbers[iID].pPanel_Number_Sprite[2]->hidden_f = 1;
    }
    else if (iNumber >= 100 && iNumber <= 999)
    {
        switch (iPosition_f)
        {
        case 1:
            iTemp_Num = iNumber % 10;
            g_Panel_Numbers[iID].pPanel_Number_Sprite[0]->x_scn += g_Panel_Pos.pTime_Num[0] * 6 + g_Panel_Pos.pTime_Base[0];
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[0], g_PN_Sprite_Lookup[iTemp_Num]);

            iTemp_Num2 = iNumber % 100 - iTemp_Num;
            iTemp_Num2 = iTemp_Num2 / 10;
            g_Panel_Numbers[iID].pPanel_Number_Sprite[1]->x_scn += g_Panel_Pos.pTime_Num[0] * 3 + g_Panel_Pos.pTime_Base[0] - 2;
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[1], g_PN_Sprite_Lookup[iTemp_Num2]);

            iTemp_Num = iNumber - iTemp_Num - iTemp_Num2 * 10;
            iTemp_Num = iTemp_Num / 100;
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[2], g_PN_Sprite_Lookup[iTemp_Num]);
            break;

        case 2:
            iTemp_Num = iNumber % 10;
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[0], g_PN_Sprite_Lookup[iTemp_Num]);

            iTemp_Num2 = iNumber % 100 - iTemp_Num;
            iTemp_Num2 = iTemp_Num2 / 10;
            g_Panel_Numbers[iID].pPanel_Number_Sprite[1]->x_scn -= g_Panel_Pos.pTime_Num[0] * 3 - g_Panel_Pos.pTime_Base[0] + 10;
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[1], g_PN_Sprite_Lookup[iTemp_Num2]);

            iTemp_Num = iNumber - iTemp_Num - iTemp_Num2 * 10;
            iTemp_Num = iTemp_Num / 100;
            g_Panel_Numbers[iID].pPanel_Number_Sprite[2]->x_scn -= g_Panel_Pos.pTime_Num[0] * 6 - g_Panel_Pos.pTime_Base[0] + 14;
            ReAssignPanelSprite(g_Panel_Numbers[iID].pPanel_Number_Sprite[2], g_PN_Sprite_Lookup[iTemp_Num]);
            break;
        }

        g_Panel_Numbers[iID].pPanel_Number_Sprite[0]->hidden_f = 0;
        g_Panel_Numbers[iID].pPanel_Number_Sprite[1]->hidden_f = 0;
        g_Panel_Numbers[iID].pPanel_Number_Sprite[2]->hidden_f = 0;
    }
}

/*
================
Do_Consecutive_Wins

Writes "W x" and the number of matches that a player has won in a row beside the energy bar, in the survival mode the number of the match
================
*/
void Do_Consecutive_Wins()
{
    int ii;
    char pcWins[4];
    int iWin_Pos[2];
    static int iOffset = 0;             // our name
    static int iOffset_Player2 = 132;   // our name: from the first player's side to the second's

    if (params2.game_mode != GAME_MODE_VERSUS && params2.game_mode != GAME_MODE_SURVIVAL)
    {
        return;
    }

    if (!G_Flags2.panel)
    {
        return;
    }

    for (ii = 0; ii < MAX_PLAYERS; ii++)
    {
        if (params2.param_player_info[ii].versus_consecutive_wins
                || (params2.game_mode == GAME_MODE_SURVIVAL && !params2.param_player_info[ii].computer_f))
        {
            if (ii == 0)
            {
                iOffset = 0;
            }
            else
            {
                iOffset = iOffset_Player2;
            }

            iWin_Pos[0] = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0] + g_Panel_Pos.pBorder[0].pWins[0] + iOffset;
            iWin_Pos[1] = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1] + g_Panel_Pos.pBorder[0].pWins[1];
            PrintString(iWin_Pos[0], iWin_Pos[1], 255, 1, "W");

            iWin_Pos[0] += g_Panel_Pos.pBorder[0].pWins_Times[0];
            iWin_Pos[1] += g_Panel_Pos.pBorder[0].pWins_Times[1];
            PrintString(iWin_Pos[0], iWin_Pos[1], 255, 1, "x");

            if (params2.game_mode == GAME_MODE_SURVIVAL)
            {
                sprintf(pcWins, "%d", G_Match_Number);
            }
            else
            {
                sprintf(pcWins, "%d", params2.param_player_info[ii].versus_consecutive_wins);
            }

            iWin_Pos[0] += g_Panel_Pos.pBorder[0].pWins_Num[0];
            iWin_Pos[1] += g_Panel_Pos.pBorder[0].pWins_Num[1];
            PrintString(iWin_Pos[0], iWin_Pos[1], 255, 1, pcWins);
        }
    }
}

/*
================
Init_Transition_Icons

Empty in the release
================
*/
void Init_Transition_Icons()
{
}

/*
================
Update_Transition_Icons

Puts an icon to the left or right of the timer. The upper byte of the identifier is the player, the lower one the part of panel_sprites
================
*/
void Update_Transition_Icons(GS_Object_Type *sobject_p)
{
    int iPlayer;
    int iIndex;

    iPlayer = (sobject_p->identifier >> 8) & 0xFF;
    iIndex = sobject_p->identifier & 0xFF;

    if (iPlayer == 0)
    {
        if (iIndex == 58)
        {
            sobject_p->x_scn = gPanel.panelPos.timerX - 75;
        }
        else
        {
            sobject_p->x_scn = gPanel.panelPos.timerX - 40;
        }
    }
    else
    {
        if (iIndex == 58)
        {
            sobject_p->x_scn = gPanel.panelPos.timerX + 75;
        }
        else
        {
            sobject_p->x_scn = gPanel.panelPos.timerX + 40;
        }
    }
    sobject_p->y_scn = gPanel.panelPos.timerY + 44;
}

/*
================
Init_Super_Numbers

Makes the numbers 1 to 4 that slide out of the full super bars, for each player
================
*/
void Init_Super_Numbers()
{
    int ii;
    int jj;
    int kk;
    GS_Object_Type *sobject_p;

    kk = 0;

    for (ii = 0; ii < MAX_PLAYERS; ii++)
    {
        for (jj = 0; jj < 4; jj++)
        {
            sobject_p = GetAvailableObject();
            AssignPanelSprite(sobject_p, 0, g_PN_Sprite_Lookup[jj + 1], TIMER_BACKGROUND_SPRITE);
            sobject_p->x_scn = g_Panel_Pos.pBase[0];
            sobject_p->y_scn = g_Panel_Pos.pBase[1];
            sobject_p->flags = 0x430;
            sobject_p->sort_adjust = 6;
            sobject_p->UpdateRoutine = Update_Super_Numbers;
            sobject_p->identifier = kk++ | (ii << 8);
        }
    }
}

// How the sound of a full super bar gets deeper and louder from the first bar to all three (Update_Super_Numbers)
int super_full_pitch[4] = { 75, 70, 65, 60 };           // our name
int super_full_volume[4] = { 30, 40, 50, 60 };          // our name

/*
================
Update_Super_Numbers

The routine for each frame of the numbers that slide out of a super bar once it is full. The upper byte of the identifier is the player, the lower
one the number: 0 to 3 are the first player's bars and all three together, 4 to 7 the second player's. The number for all three takes the place of
the single ones. A full bar gets its own colour, flashes and makes a sound, which is deeper and louder the fuller the bars are
================
*/
void Update_Super_Numbers(GS_Object_Type *sobject_p)
{
    int iPlayer;
    int iIndex;
    int ii;                     // our name

    DefaultPanelCallback(sobject_p);

    if (!G_Flags2.panel)
    {
        return;
    }

    iPlayer = sobject_p->identifier >> 8;
    iIndex = sobject_p->identifier & 0xFF;

    if (params2.game_mode == GAME_MODE_PRACTICE && iPlayer == dummy_player - 1 && !g_Con.Practice.iDummy_On_Controller_f)
    {
        sobject_p->hidden_f = 1;
        return;
    }

    sobject_p->hidden_f = 0;

    switch (iIndex)
    {
    case 0:
        if (G_Objects[iPlayer + 1].super1 >> 8 >= 20)
        {
            if (!g_Sup_Num[iIndex].iAlready_Full_f)
            {
                sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pSup_Num1[0];
                g_Sup_Num[iIndex].iState = 1;
                g_Sup_Num[iIndex].iSlide = -10;
                g_Sup_Num[iIndex].iAlready_Full_f = 1;
                g_Sup_Num[iIndex].iEndX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                        + g_Panel_Pos.pBorder[iPlayer].iEnd_Sup_Num_x;
                Set_Sprite_RGB_Object(g_Sup_Num[iIndex].pMeter_Sprite, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
                Start_Sprite_Flash(g_Sup_Num[iIndex].pMeter_Sprite, FL_255);
                PlayStandardSound(GENERAL_GEN_SPM1_SOUND, super_full_pitch[0], super_full_volume[0]);
            }
        }
        else
        {
            g_Sup_Num[iIndex].iAlready_Full_f = 0;
        }
        break;

    case 1:
        if (G_Objects[iPlayer + 1].super2 >> 8 >= 30)
        {
            if (!g_Sup_Num[iIndex].iAlready_Full_f)
            {
                sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pSup_Num2[0];
                g_Sup_Num[iIndex].iState = 1;
                g_Sup_Num[iIndex].iSlide = -15;
                g_Sup_Num[iIndex].iAlready_Full_f = 1;
                g_Sup_Num[iIndex].iEndX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                        + g_Panel_Pos.pBorder[iPlayer].iEnd_Sup_Num_x;
                Set_Sprite_RGB_Object(g_Sup_Num[iIndex].pMeter_Sprite, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
                Start_Sprite_Flash(g_Sup_Num[iIndex].pMeter_Sprite, FL_255);
                PlayStandardSound(GENERAL_GEN_SPM1_SOUND, super_full_pitch[1], super_full_volume[1]);
            }
        }
        else
        {
            g_Sup_Num[iIndex].iAlready_Full_f = 0;
        }
        break;

    case 2:
        if (G_Objects[iPlayer + 1].super3 >> 8 >= 40)
        {
            if (!g_Sup_Num[iIndex].iAlready_Full_f)
            {
                sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pSup_Num3[0];
                g_Sup_Num[iIndex].iState = 1;
                g_Sup_Num[iIndex].iSlide = -20;
                g_Sup_Num[iIndex].iAlready_Full_f = 1;
                g_Sup_Num[iIndex].iEndX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                        + g_Panel_Pos.pBorder[iPlayer].iEnd_Sup_Num_x;
                Set_Sprite_RGB_Object(g_Sup_Num[iIndex].pMeter_Sprite, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
                Start_Sprite_Flash(g_Sup_Num[iIndex].pMeter_Sprite, FL_255);
                PlayStandardSound(GENERAL_GEN_SPM1_SOUND, super_full_pitch[2], super_full_volume[2]);
            }
        }
        else
        {
            g_Sup_Num[iIndex].iAlready_Full_f = 0;
        }
        break;

    case 3:
        if (G_Objects[iPlayer + 1].super1 >> 8 >= 20 && G_Objects[iPlayer + 1].super2 >> 8 >= 30 && G_Objects[iPlayer + 1].super3 >> 8 >= 40)
        {
            if (!g_Sup_Num[iIndex].iAlready_Full_f)
            {
                sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pSup_Num4[0];
                g_Sup_Num[iIndex].iState = 1;
                g_Sup_Num[iIndex].iSlide = -15;
                g_Sup_Num[iIndex].iAlready_Full_f = 1;
                g_Sup_Num[iIndex].iEndX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                        + g_Panel_Pos.pBorder[iPlayer].iEnd_Sup_Num_x;

                g_Sup_Num[0].iState = 0;
                g_Sup_Num[1].iState = 0;
                g_Sup_Num[2].iState = 0;

                g_Sup_Num[0].iAlready_Full_f = 1;
                g_Sup_Num[1].iAlready_Full_f = 1;
                g_Sup_Num[2].iAlready_Full_f = 1;

                for (ii = 0; ii < 4; ii++)
                {
                    Set_Sprite_RGB_Object(g_Sup_Num[ii].pMeter_Sprite, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
                }

                Start_Sprite_Flash(g_Sup_Num[iIndex].pMeter_Sprite, FL_255);
                PlayStandardSound(GENERAL_GEN_SPM1_SOUND, super_full_pitch[3], super_full_volume[3]);
            }
        }
        else
        {
            g_Sup_Num[iIndex].iAlready_Full_f = 0;
        }
        break;

    case 4:
        if (G_Objects[iPlayer + 1].super1 >> 8 >= 20)
        {
            if (!g_Sup_Num[iIndex].iAlready_Full_f)
            {
                sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pSup_Num1[0];
                g_Sup_Num[iIndex].iState = 1;
                g_Sup_Num[iIndex].iSlide = 10;
                g_Sup_Num[iIndex].iAlready_Full_f = 1;
                g_Sup_Num[iIndex].iEndX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                        + g_Panel_Pos.pBorder[iPlayer].iEnd_Sup_Num_x;
                Set_Sprite_RGB_Object(g_Sup_Num[iIndex].pMeter_Sprite, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
                Start_Sprite_Flash(g_Sup_Num[iIndex].pMeter_Sprite, FL_255);
                PlayStandardSound(GENERAL_GEN_SPM1_SOUND, super_full_pitch[0], super_full_volume[0]);
            }
        }
        else
        {
            g_Sup_Num[iIndex].iAlready_Full_f = 0;
        }
        break;

    case 5:
        if (G_Objects[iPlayer + 1].super2 >> 8 >= 30)
        {
            if (!g_Sup_Num[iIndex].iAlready_Full_f)
            {
                sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pSup_Num2[0];
                g_Sup_Num[iIndex].iState = 1;
                g_Sup_Num[iIndex].iSlide = 15;
                g_Sup_Num[iIndex].iAlready_Full_f = 1;
                g_Sup_Num[iIndex].iEndX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                        + g_Panel_Pos.pBorder[iPlayer].iEnd_Sup_Num_x;
                Set_Sprite_RGB_Object(g_Sup_Num[iIndex].pMeter_Sprite, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
                Start_Sprite_Flash(g_Sup_Num[iIndex].pMeter_Sprite, FL_255);
                PlayStandardSound(GENERAL_GEN_SPM1_SOUND, super_full_pitch[1], super_full_volume[1]);
            }
        }
        else
        {
            g_Sup_Num[iIndex].iAlready_Full_f = 0;
        }
        break;

    case 6:
        if (G_Objects[iPlayer + 1].super3 >> 8 >= 40)
        {
            if (!g_Sup_Num[iIndex].iAlready_Full_f)
            {
                sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pSup_Num3[0];
                g_Sup_Num[iIndex].iState = 1;
                g_Sup_Num[iIndex].iSlide = 20;
                g_Sup_Num[iIndex].iAlready_Full_f = 1;
                g_Sup_Num[iIndex].iEndX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                        + g_Panel_Pos.pBorder[iPlayer].iEnd_Sup_Num_x;
                Set_Sprite_RGB_Object(g_Sup_Num[iIndex].pMeter_Sprite, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
                Start_Sprite_Flash(g_Sup_Num[iIndex].pMeter_Sprite, FL_255);
                PlayStandardSound(GENERAL_GEN_SPM1_SOUND, super_full_pitch[2], super_full_volume[2]);
            }
        }
        else
        {
            g_Sup_Num[iIndex].iAlready_Full_f = 0;
        }
        break;

    case 7:
        if (G_Objects[iPlayer + 1].super1 >> 8 >= 20 && G_Objects[iPlayer + 1].super2 >> 8 >= 30 && G_Objects[iPlayer + 1].super3 >> 8 >= 40)
        {
            if (!g_Sup_Num[iIndex].iAlready_Full_f)
            {
                sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pSup_Num4[0];
                g_Sup_Num[iIndex].iState = 1;
                g_Sup_Num[iIndex].iSlide = 15;
                g_Sup_Num[iIndex].iAlready_Full_f = 1;
                g_Sup_Num[iIndex].iEndX = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0]
                        + g_Panel_Pos.pBorder[iPlayer].iEnd_Sup_Num_x;

                g_Sup_Num[4].iState = 0;
                g_Sup_Num[5].iState = 0;
                g_Sup_Num[6].iState = 0;

                g_Sup_Num[4].iAlready_Full_f = 1;
                g_Sup_Num[5].iAlready_Full_f = 1;
                g_Sup_Num[6].iAlready_Full_f = 1;

                for (ii = 4; ii < 8; ii++)
                {
                    Set_Sprite_RGB_Object(g_Sup_Num[ii].pMeter_Sprite, PM_Rgb[6].iRGB[0], PM_Rgb[6].iRGB[1], PM_Rgb[6].iRGB[2]);
                }

                Start_Sprite_Flash(g_Sup_Num[iIndex].pMeter_Sprite, FL_255);
                PlayStandardSound(GENERAL_GEN_SPM1_SOUND, super_full_pitch[3], super_full_volume[3]);
            }
        }
        else
        {
            g_Sup_Num[iIndex].iAlready_Full_f = 0;
        }
        break;
    }

    Update_Super_Number_State(sobject_p, iIndex, iPlayer);
}

/*
================
Update_Super_Number_State

Moves the number of a full super bar on: hidden (0), set up flat and wide (1), sliding to its place (2), growing to its real shape (3), fading away
(4)
================
*/
void Update_Super_Number_State(GS_Object_Type *sobject_p, int iIndex, int iPlayer)
{
    switch (g_Sup_Num[iIndex].iState)
    {
    case 0:
        sobject_p->hidden_f = 1;
        break;

    case 1:
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[iPlayer].pBorder[1] + g_Panel_Pos.pBorder[iPlayer].pSup_Num1[1];

        g_Sup_Num[iIndex].fAdj_y = 0.0f;
        sobject_p->xs = 4.0f;
        sobject_p->ys = 0.08f;
        g_Sup_Num[iIndex].iAlpha_Adj = 2;
        g_Sup_Num[iIndex].iScale_Adj_x = -0.5f;
        g_Sup_Num[iIndex].iScale_Adj_y = 0.15333334f;
        sobject_p->hidden_f = 0;
        sobject_p->alpha = 127;
        g_Sup_Num[iIndex].iState = 2;

        if (iPlayer == 0)
        {
            g_Sup_Num[iIndex].iSkew = -66;
        }
        else
        {
            g_Sup_Num[iIndex].iSkew = 66;
        }

        sobject_p->spr_info->sSkew_Corner[0] = 0;
        sobject_p->spr_info->sSkew_Corner[2] = 0;
        break;

    case 2:
        if (sobject_p->x_scn <= g_Sup_Num[iIndex].iEndX && iPlayer == 0)
        {
            sobject_p->x_scn = g_Sup_Num[iIndex].iEndX;
            g_Sup_Num[iIndex].iState = 3;
        }
        else
        {
            if (sobject_p->x_scn >= g_Sup_Num[iIndex].iEndX && iPlayer == 1)
            {
                sobject_p->x_scn = g_Sup_Num[iIndex].iEndX;
                g_Sup_Num[iIndex].iState = 3;
            }
            else
            {
                sobject_p->x_scn += g_Sup_Num[iIndex].iSlide;
            }
        }
        break;

    case 3:
        sobject_p->spr_info->sSkew_Corner[0] += g_Sup_Num[iIndex].iSkew;
        sobject_p->spr_info->sSkew_Corner[2] += g_Sup_Num[iIndex].iSkew;

        g_Sup_Num[iIndex].fAdj_y += -0.1f;
        sobject_p->y_scn += (int) g_Sup_Num[iIndex].fAdj_y;

        sobject_p->ys += g_Sup_Num[iIndex].iScale_Adj_y;
        sobject_p->xs += g_Sup_Num[iIndex].iScale_Adj_x;

        if (sobject_p->ys >= 1.0f)
        {
            sobject_p->ys = 1.0f;
        }
        if (sobject_p->xs <= 1.0f)
        {
            sobject_p->xs = 1.0f;
        }

        if (sobject_p->ys == 1.0f && sobject_p->xs == 1.0f)
        {
            g_Sup_Num[iIndex].iState = 4;
        }
        break;

    case 4:
        sobject_p->alpha -= g_Sup_Num[iIndex].iAlpha_Adj;
        if (sobject_p->alpha <= 0)
        {
            sobject_p->alpha = 1;
            sobject_p->hidden_f = 1;
            g_Sup_Num[iIndex].iState = 0;
        }
        break;
    }
}

/*
================
func_00163898

Forgets all sprites that flash
================
*/
void func_00163898()
{
    int ii;

    for (ii = 0; ii < 8; ii++)
    {
        g_Sprite_Flash[ii].sobject_p = NULL;
    }
}

/*
================
Start_Sprite_Flash

Makes a sprite as bright as iBrightness says; within 20 frames it gets back to its color. Eight sprites can flash at a time, a ninth ends the oldest
one's flash
================
*/
void Start_Sprite_Flash(GS_Object_Type *sobject_p, enFLASH_TYPE iBrightness)
{
    int ii;

    g_Sprite_Flash_Loop++;
    if (g_Sprite_Flash_Loop >= 8)
    {
        g_Sprite_Flash_Loop = 0;
    }

    if (sobject_p->sFlash_Active_f)
    {
        return;
    }

    if (g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p != NULL)
    {
        g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p->sFlash_Active_f = 0;
        g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p->red = g_Sprite_Flash[g_Sprite_Flash_Loop].iOriginal_Color[0];
        g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p->green = g_Sprite_Flash[g_Sprite_Flash_Loop].iOriginal_Color[1];
        g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p->blue = g_Sprite_Flash[g_Sprite_Flash_Loop].iOriginal_Color[2];
    }

    for (ii = 0; ii < 8; ii++)
    {
        if (g_Sprite_Flash[ii].sobject_p == sobject_p)
        {
            g_Sprite_Flash[ii].sobject_p = NULL;
        }
    }

    g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p = sobject_p;

    g_Sprite_Flash[g_Sprite_Flash_Loop].iOriginal_Color[0] = sobject_p->red;
    g_Sprite_Flash[g_Sprite_Flash_Loop].iOriginal_Color[1] = sobject_p->green;
    g_Sprite_Flash[g_Sprite_Flash_Loop].iOriginal_Color[2] = sobject_p->blue;

    g_Sprite_Flash[g_Sprite_Flash_Loop].iFade_Amount[0] = (iBrightness - sobject_p->red) / 20;
    g_Sprite_Flash[g_Sprite_Flash_Loop].iFade_Amount[1] = (iBrightness - sobject_p->green) / 20;
    g_Sprite_Flash[g_Sprite_Flash_Loop].iFade_Amount[2] = (iBrightness - sobject_p->blue) / 20;
    g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p->sFlash_Active_f = 1;

    g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p->red = iBrightness;
    g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p->green = iBrightness;
    g_Sprite_Flash[g_Sprite_Flash_Loop].sobject_p->blue = iBrightness;
}

/*
================
Update_Sprite_Flash

Brings all flashing sprites a step closer to their colors. Once one is there it has its color again
================
*/
void Update_Sprite_Flash()
{
    int ii;  // our name

    for (ii = 0; ii < 8; ii++)
    {
        if (g_Sprite_Flash[ii].sobject_p == NULL)
        {
            continue;
        }

        if (g_Sprite_Flash[ii].sobject_p->sFlash_Active_f == 1)
        {
            g_Sprite_Flash[ii].sobject_p->red -= g_Sprite_Flash[ii].iFade_Amount[0];
            g_Sprite_Flash[ii].sobject_p->green -= g_Sprite_Flash[ii].iFade_Amount[1];
            g_Sprite_Flash[ii].sobject_p->blue -= g_Sprite_Flash[ii].iFade_Amount[2];

            if (g_Sprite_Flash[ii].sobject_p->red <= g_Sprite_Flash[ii].iOriginal_Color[0]
                    && g_Sprite_Flash[ii].sobject_p->green <= g_Sprite_Flash[ii].iOriginal_Color[1]
                    && g_Sprite_Flash[ii].sobject_p->blue <= g_Sprite_Flash[ii].iOriginal_Color[2])
            {
                g_Sprite_Flash[ii].sobject_p->sFlash_Active_f = 0;
                g_Sprite_Flash[ii].sobject_p->red = g_Sprite_Flash[ii].iOriginal_Color[0];
                g_Sprite_Flash[ii].sobject_p->green = g_Sprite_Flash[ii].iOriginal_Color[1];
                g_Sprite_Flash[ii].sobject_p->blue = g_Sprite_Flash[ii].iOriginal_Color[2];
            }
        }
    }
}

/*
================
func_00163B38

Ends the flashing of a sprite. Its colour stays as it is; Set_Sprite_RGB_Object is about to set it
================
*/
void func_00163B38(GS_Object_Type *sobject_p)
{
    int ii;

    for (ii = 0; ii < 8; ii++)
    {
        if (g_Sprite_Flash[ii].sobject_p == NULL)
        {
            continue;
        }

        if (g_Sprite_Flash[ii].sobject_p == sobject_p)
        {
            if (sobject_p->sFlash_Active_f)
            {
                sobject_p->sFlash_Active_f = 0;
            }
        }
    }
}

/*
================
Do_Transfer_Icons

Writes the buttons that move a super bar's content to the next one between the bars of this player: those that the player has chosen for the first two
punches and the second kick
================
*/
void Do_Transfer_Icons(int iPlayer)
{
    int ii;                                                                 // our name
    int iButton;                                                            // our name
    int iTemp_y;
    int iTemp_x;                                                            // our name
    char cIcon[3][10];                                                      // our name
    int iDefault_Buttons[3] = { SCE_PADRleft, SCE_PADRup, SCE_PADRright };  // our name; never read

    iTemp_y = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[iPlayer].pBorder[1] + g_Panel_Pos.pBorder[iPlayer].pTransfer1[1];

    if (!G_Flags2.panel)
    {
        return;
    }

    if (iPlayer >= MAX_PLAYERS)
    {
        return;
    }

    for (ii = 0; ii < 3; ii++)
    {
        iButton = 0;

        // 4 is the player's own choice
        if (params2.param_player_info[iPlayer].control_conf == 4)
        {
            if (ii == 0)
            {
                iButton = params2.custom_joypads[iPlayer].punch1;
            }
            if (ii == 1)
            {
                iButton = params2.custom_joypads[iPlayer].punch2;
            }
            if (ii == 2)
            {
                iButton = params2.custom_joypads[iPlayer].kick2;
            }
        }
        else
        {
            if (ii == 0)
            {
                iButton = preset_joypads[params2.param_player_info[iPlayer].control_conf].punch1;
            }
            if (ii == 1)
            {
                iButton = preset_joypads[params2.param_player_info[iPlayer].control_conf].punch2;
            }
            if (ii == 2)
            {
                iButton = preset_joypads[params2.param_player_info[iPlayer].control_conf].kick2;
            }
        }

        switch (iButton)
        {
        case SCE_PADRleft:
            strcpy(cIcon[ii], InGame_Text[54]);
            break;

        case SCE_PADRup:
            strcpy(cIcon[ii], InGame_Text[43]);
            break;

        case SCE_PADRdown:
            strcpy(cIcon[ii], InGame_Text[44]);
            break;

        case SCE_PADRright:
            strcpy(cIcon[ii], InGame_Text[53]);
            break;

        case SCE_PADL1:
            strcpy(cIcon[ii], InGame_Text[59]);
            break;

        case SCE_PADL2:
            strcpy(cIcon[ii], InGame_Text[60]);
            break;

        case SCE_PADR1:
            strcpy(cIcon[ii], InGame_Text[61]);
            break;

        case SCE_PADR2:
            strcpy(cIcon[ii], InGame_Text[62]);
            break;
        }
    }

    if (iPlayer == 0)
    {
        iTemp_x = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pTransfer1[0];
        PrintStringScaled(iTemp_x, iTemp_y, 255, 1, cIcon[0], 0.75f, 0.75f);

        iTemp_x = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pTransfer2[0];
        PrintStringScaled(iTemp_x, iTemp_y, 255, 1, cIcon[1], 0.75f, 0.75f);

        iTemp_x = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pTransfer3[0];
        PrintStringScaled(iTemp_x, iTemp_y, 255, 1, cIcon[2], 0.75f, 0.75f);
    }
    else
    {
        iTemp_x = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pTransfer1[0];
        PrintStringScaled(iTemp_x, iTemp_y, 255, 1, cIcon[2], 0.75f, 0.75f);

        iTemp_x = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pTransfer2[0];
        PrintStringScaled(iTemp_x, iTemp_y, 255, 1, cIcon[1], 0.75f, 0.75f);

        iTemp_x = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pTransfer3[0];
        PrintStringScaled(iTemp_x, iTemp_y, 255, 1, cIcon[0], 0.75f, 0.75f);
    }
}

/*
================
Init_Player1_Background

Makes the background of the first player's side
================
*/
void Init_Player1_Background()
{
    GS_Object_Type *sobject_p;

    sobject_p = GetAvailableObject();

    AssignPanelSprite(sobject_p, 0, 42, PANEL_BACKGROUND_SPRITE);

    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1];

    sobject_p->identifier = 1;
    sobject_p->alpha = 48;
    sobject_p->sort_adjust = 0;
    sobject_p->UpdateRoutine = Update_Player_Panel_Background;
}

/*
================
Init_Player2_Background

Makes the background of the second player's side, the mirror image of the first player's
================
*/
void Init_Player2_Background()
{
    GS_Object_Type *sobject_p;

    sobject_p = GetAvailableObject();

    AssignPanelSprite(sobject_p, 0, 42, PANEL_BACKGROUND_SPRITE);

    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1];
    sobject_p->flipped_f = 1;

    sobject_p->identifier = (1 << 8) | 1;
    sobject_p->sort_adjust = 0;
    sobject_p->alpha = 48;
    sobject_p->UpdateRoutine = Update_Player_Panel_Background;
}

/*
================
Update_Player_Panel_Background

The routine for each frame of the background of a player's side. In practice the dummy has none unless a second pad moves it
================
*/
void Update_Player_Panel_Background(GS_Object_Type *sobject_p)
{
    int iPlayer;

    DefaultPanelCallback(sobject_p);
    iPlayer = (sobject_p->identifier >> 8) & 0xFF;

    if (params2.game_mode == GAME_MODE_PRACTICE && iPlayer == dummy_player - 1 && !g_Con.Practice.iDummy_On_Controller_f)
    {
        sobject_p->hidden_f = 1;
        return;
    }
    else if (params2.game_mode == GAME_MODE_PRACTICE)
    {
        sobject_p->hidden_f = 0;
    }

    if (!G_Flags2.panel)
    {
        sobject_p->hidden_f = 1;
        return;
    }

    switch (iPlayer)
    {
    case 0:
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[0].pBorder[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[0].pBorder[1];
        break;
    case 1:
        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[1].pBorder[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[1].pBorder[1];
        break;
    }
}

/*
================
Panel_Intro_Slide

Lets the panel slide in from above at the start of a round, down to panel_base_y
================
*/
void Panel_Intro_Slide()
{
    if (!g_Panel_Slide.bActive)
    {
        g_Panel_Pos.pBase[0] = g_Panel_Slide.iBase_Pos[0] + 320;
        g_Panel_Pos.pBase[1] = panel_base_y + g_Panel_Slide.iBase_Pos[1];
    }
    else
    {
        g_Panel_Pos.pBase[1] += g_Panel_Slide.iSlide;

        if (g_Panel_Pos.pBase[1] >= panel_base_y)
        {
            g_Panel_Pos.pBase[1] = panel_base_y;
        }
    }
}

/*
================
Init_No_Super

Makes the sign for each player that no super move is possible
================
*/
void Init_No_Super()
{
    int ii;
    GS_Object_Type *sobject_p;

    for (ii = 0; ii < MAX_PLAYERS; ii++)
    {
        sobject_p = GetAvailableObject();

        g_SL_Sprite[ii].pGSNo_Super = sobject_p;

        AssignPanelSprite(sobject_p, 0, 60, TIMER_BACKGROUND_SPRITE);

        sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[ii].pBorder[0] + g_Panel_Pos.pBorder[ii].pNo_Sup[0];
        sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[ii].pBorder[1] + g_Panel_Pos.pBorder[ii].pNo_Sup[1];

        sobject_p->flags = 0x430;
        sobject_p->hidden_f = 1;
        sobject_p->identifier = (ii << 8) | 1;
        sobject_p->sort_adjust = 0;
        sobject_p->UpdateRoutine = Update_No_Super;
    }
}

/*
================
Update_No_Super

The routine for each frame of that sign: puts it where the panel is. The upper byte of the identifier is the player
================
*/
void Update_No_Super(GS_Object_Type *sobject_p)
{
    int iPlayer;

    iPlayer = (sobject_p->identifier >> 8) & 0xFF;

    sobject_p->x_scn = g_Panel_Pos.pBase[0] + g_Panel_Pos.pBorder[iPlayer].pBorder[0] + g_Panel_Pos.pBorder[iPlayer].pNo_Sup[0];
    sobject_p->y_scn = g_Panel_Pos.pBase[1] + g_Panel_Pos.pBorder[iPlayer].pBorder[1] + g_Panel_Pos.pBorder[iPlayer].pNo_Sup[1];
}

/*
================
Super_Lock

Counts down the time in which a fighter can't do super moves. Until it is over the super bars are dimmed and the sign is shown
================
*/
void Super_Lock()
{
    int ii;
    int jj;
    G_Object_Type *pObject;

    if (!G_Flags2.panel)
    {
        g_SL_Sprite[0].pGSNo_Super->hidden_f = 1;
        g_SL_Sprite[1].pGSNo_Super->hidden_f = 1;
        return;
    }

    for (ii = 0; ii < MAX_PLAYERS; ii++)
    {
        pObject = &G_Objects[ii + 1];

        if (pObject->sSuper_Lock_Timer > 0)
        {
            pObject->sSuper_Lock_Timer--;
        }

        for (jj = 0; jj < 4; jj++)
        {
            if (g_SL_Sprite[ii].pGSObject[jj] == NULL)
            {
                continue;
            }

            if (pObject->sSuper_Lock_Timer != 0)
            {
                g_SL_Sprite[ii].pGSObject[jj]->alpha = 32;
                g_SL_Sprite[ii].pGSNo_Super->hidden_f = 0;
            }
            else
            {
                g_SL_Sprite[ii].pGSObject[jj]->alpha = 0;
                g_SL_Sprite[ii].pGSNo_Super->hidden_f = 1;
            }
        }
    }
}

/*
================
Start_Bishop_Charge_Display

Shows this level of Bishop's charge from now on
================
*/
void Start_Bishop_Charge_Display(int iPlayer, int iLevel)
{
    g_Bishop_Display[iPlayer].bActive = true;
    g_Bishop_Display[iPlayer].iXCurrent = g_Bishop_Display[iPlayer].iStart;
    g_Bishop_Display[iPlayer].iLevel = iLevel;
    g_Bishop_Display[iPlayer].iCount = g_Bishop_Display[iPlayer].iStart_Count;
}

/*
================
Update_Bishop_Charge_Display

Slides the level of Bishop's charge into the screen, holds it there for a while and takes it away again. Its color follows the level
================
*/
void Update_Bishop_Charge_Display()
{
    int ii;
    int iColor;
    char pcLevel[4];

    if (!G_Flags2.panel || !widescreen_list[0].sobject_p->hidden_f)
    {
        g_Bishop_Display[0].bActive = false;
        g_Bishop_Display[1].bActive = false;
    }

    for (ii = 0; ii < MAX_PLAYERS; ii++)
    {
        if (!g_Bishop_Display[ii].bActive || G_Objects[ii + 1].character_type != 18)    // Bishop
        {
            continue;
        }

        g_Bishop_Display[ii].iXCurrent += g_Bishop_Display[ii].iXVel;

        if ((g_Bishop_Display[ii].iXCurrent >= g_Bishop_Display[ii].iEnd && ii == 0)
                || (g_Bishop_Display[ii].iXCurrent <= g_Bishop_Display[ii].iEnd && ii == 1))
        {
            g_Bishop_Display[ii].iXCurrent = g_Bishop_Display[ii].iEnd;

            g_Bishop_Display[ii].iCount--;
            if (g_Bishop_Display[ii].iCount <= 0)
            {
                g_Bishop_Display[ii].bActive = false;
            }
        }

        switch (g_Bishop_Display[ii].iLevel)
        {
        case 1:
            iColor = -((g_Bishop_Display[ii].iRgb1[0] << 16) + (g_Bishop_Display[ii].iRgb1[1] << 8) + g_Bishop_Display[ii].iRgb1[2]);
            break;

        case 2:
            iColor = -((g_Bishop_Display[ii].iRgb2[0] << 16) + (g_Bishop_Display[ii].iRgb2[1] << 8) + g_Bishop_Display[ii].iRgb2[2]);
            break;

        case 3:
            iColor = -((g_Bishop_Display[ii].iRgb3[0] << 16) + (g_Bishop_Display[ii].iRgb3[1] << 8) + g_Bishop_Display[ii].iRgb3[2]);
            break;

        default:
            iColor = 255;
            break;
        }

        PrintStringCenteredScaled(g_Bishop_Display[ii].iXCurrent, g_Bishop_Display[ii].iHeight, iColor, 1, "LEVEL", g_Bishop_Display[ii].fScale,
                g_Bishop_Display[ii].fScale);

        sprintf(pcLevel, "%d", g_Bishop_Display[ii].iLevel);
        PrintStringCenteredScaled(g_Bishop_Display[ii].iXCurrent + g_Bishop_Display[ii].iXOff1, g_Bishop_Display[ii].iHeight, iColor, 1, pcLevel,
                g_Bishop_Display[ii].fScale, g_Bishop_Display[ii].fScale);

        PrintStringCenteredScaled(g_Bishop_Display[ii].iXCurrent + g_Bishop_Display[ii].iXOff2, g_Bishop_Display[ii].iHeight, iColor, 1, "CHARGE",
                g_Bishop_Display[ii].fScale, g_Bishop_Display[ii].fScale);
    }
}

SCREEN_FLASH g_Flash = { 128, 0, 0, 0, 0.0f, 0.0f, NULL };

/*
================
Init_Screen_Flash

Makes the white sprite that covers the whole screen when it flashes
================
*/
void Init_Screen_Flash()
{
    spriteinfo_t *ptr;

    g_Flash.pGSObject = GetAvailableObject();

    AssignPanelSprite(g_Flash.pGSObject, 0, 41, WHITE_SPRITE);

    ptr = g_Flash.pGSObject->spr_info;
    ptr->width = 1024;
    ptr->height = 1024;

    g_Flash.pGSObject->x_scn = 320.0f;
    g_Flash.pGSObject->y_scn = 256.0f;
    g_Flash.pGSObject->flags = 0x830;
    g_Flash.pGSObject->alpha_type = 0;
    g_Flash.pGSObject->sort_adjust = 7;
    g_Flash.pGSObject->hidden_f = 1;
}

/*
================
Start_Screen_Flash

Lets the whole screen flash in this color for iLength frames. With iFlag it doesn't fade meanwhile
================
*/
void Start_Screen_Flash(int iLength, int iFlag, int iRed, int iGreen, int iBlue)
{
    g_Flash.pGSObject->alpha = g_Flash.iBase_Alpha;
    g_Flash.fAlpha = g_Flash.iBase_Alpha;

    g_Flash.pGSObject->red = iRed;
    g_Flash.pGSObject->green = iGreen;
    g_Flash.pGSObject->blue = iBlue;

    g_Flash.fAlpha_Amount = g_Flash.iBase_Alpha / iLength;

    g_Flash.iActive = 1;
    g_Flash.iFlag = iFlag;
}

/*
================
Update_Screen_Flash

Fades the flash a step further, or hides its sprite when it is over
================
*/
void Update_Screen_Flash()
{
    if (!g_Flash.iActive)
    {
        g_Flash.pGSObject->hidden_f = 1;
        return;
    }

    g_Flash.fAlpha -= g_Flash.fAlpha_Amount;
    if (g_Flash.fAlpha < 1.0f)
    {
        g_Flash.fAlpha = 1.0f;
        g_Flash.iActive = 0;
        g_Flash.pGSObject->hidden_f = 1;
        return;
    }

    g_Flash.pGSObject->hidden_f = 0;

    if (!g_Flash.iFlag)
    {
        g_Flash.pGSObject->alpha = (short) g_Flash.fAlpha;
    }
}

/*
================
func_00164A98

Lets a short text such as "throw break" slide in at the side of the screen where the player's fighter stands. Nothing happens while another text is on
that side, or once the round is over. colour has red, green and blue
================
*/
void func_00164A98(char *text, int *colour, int player)
{
    if (gRoundEnd.step)
    {
        return;
    }

    // From here on the side: 0 is the left one
    if (G_Objects[player + 1].move_direction & 2)
    {
        player = 0;
    }
    else
    {
        player = 1;
    }

    if (callouts[player].iState == 0)
    {
        char side = player;     // our name. guess: that it is a char; the code only shows that it isn't an int

        callouts[side].pos[0] = callouts[side].iStart_x;
        callouts[side].pos[1] = callouts[side].iStart_y;
        strcpy(callouts[side].text, text);
        pxMath_CopyVector((float *) callouts[side].colour, (float *) colour);
        callouts[side].iState = 1;
        callouts[side].iCount = callouts[side].iTime;
    }
}

/*
================
func_00164B68

Takes the texts of func_00164A98 off the screen
================
*/
void func_00164B68()
{
    int ii;

    for (ii = 0; ii < 2; ii++)
    {
        callouts[ii].iState = 0;
    }
}

/*
================
func_00164BA0

Moves and draws the texts of func_00164A98 for one frame. They slide in, stay for a time, and go. The one on the right ends at its place instead of
beginning there
================
*/
void func_00164BA0()
{
    int ii;
    int iOffset;                // our name
    int iColor;                 // our name

    if (!G_Flags2.panel || gRoundEnd.step)
    {
        for (ii = 0; ii < 2; ii++)
        {
            callouts[ii].iState = 0;
        }
        return;
    }

    for (ii = 0; ii < 2; ii++)
    {
        if (callouts[ii].iState == 0)
        {
            continue;
        }

        switch (callouts[ii].iState)
        {
        case 1:                 // slides in
            callouts[ii].pos[0] += callouts[ii].iSpeed;
            if (ii == 0)
            {
                if (callouts[ii].pos[0] >= callouts[ii].iEnd_x)
                {
                    callouts[ii].pos[0] = callouts[ii].iEnd_x;
                    callouts[ii].iState = 2;
                }
            }
            else
            {
                if (callouts[ii].pos[0] <= callouts[ii].iEnd_x)
                {
                    callouts[ii].pos[0] = callouts[ii].iEnd_x;
                    callouts[ii].iState = 2;
                }
            }
            break;

        case 2:                 // stays
            callouts[ii].iCount--;
            if (callouts[ii].iCount <= 0)
            {
                callouts[ii].iCount = 0;
                callouts[ii].iState = 3;
            }
            break;

        case 3:                 // the last frame
            callouts[ii].iState = 0;
            break;
        }

        iColor = -((callouts[ii].colour[0] << 16) + (callouts[ii].colour[1] << 8) + callouts[ii].colour[2]);

        iOffset = 0;
        if (ii != 0)
        {
            iOffset = GetPixelLengthLarge(callouts[ii].text);
        }

        PrintString(callouts[ii].pos[0] - iOffset, callouts[ii].pos[1], iColor, 1, callouts[ii].text);
    }
}
