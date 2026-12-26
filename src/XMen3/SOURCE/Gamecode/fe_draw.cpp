// fe_draw.cpp -- the texts of the menus, and what draws each menu

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "../../../Paradox/PxDebug.h"
#include "header_inline.h"

// Every text of the menus. The menus and functions name them by their number here, so each group has the number of its first text
char *fe_text[341] = {
    // 0: titles of the menus
    "main", "story", "arcade", "versus", "survival", "tournament", "practice", "options", "memory card", "credits", "audio adjust",
    "screen adjust", "game option", "controller", "records", "section", "section map", "new tournament menu", "load tournament menu",
    "tournament records menu", "tournament name menu", "tournament setup menu", "tournament registration menu", "tournament next chart menu",
    "tournament character choice menu", "",
    // 26: the title screen, and the lines of the menus
    "press start", "story mode", "arcade mode", "versus mode", "survival mode", "practice mode", "tournamnet mode", "practice mode",
    "cerebro mode", "options", "credits", "villains mode", "x-men mode", "female mode", "male mode", "survival data", "total wins",
    "new tournament", "load tournament", "tournament record", "tournament name", "tournament setup", "player registration", "next match chart",
    "audio adjust", "screen adjust", "game option", "controller", "records", "memory card", "effect", "music", "mode", "mono", "stereo",
    "dolby prologic", "dolby digital", "page:", "difficulty", "demo play", "gameplay", "progression test", "academy training",
    "independent study", "time test", "effect", "music", "load data", "save data",
    // 75: the memory card
    "Save Successful.", "Load Successful.", "accessing memory card{8MB}{for PlayStation@2}\nin MEMORY CARD slot 1",
    "Please do not remove\n memory card{8MB}{for PlayStation@2},\n reset, or switch off console.", "Saving game data requires{132}k, save?",
    "No memory card{8MB}{for PlayStation@2}\n in MEMORY CARD slot 1.", "x-men next dimension game data retrieved.",
    "Memory card{8MB}{for PlayStation@2} \nin MEMORY CARD slot 1 is unformatted.", "MEMORY CARD changed in MEMORY CARD slot 1.",
    "MEMORY CARD is removed\n from MEMORY CARD slot 1.", "Format failed! Please check \nmemory card {8MB}{for Playstation@2} and try again.",
    "bad MEMORY CARD in MEMORY CARD slot 1.",
    "Caution! If you wish to save your game data, insert a memory\ncard{8MB}{for PlayStation@2} with at least{x}KB of free space or\n"
        "press x or start to continue without saving.",
    "No {x-men next dimension}\n save data present on \nmemory card{8MB}{for Playstation @2}\n in MEMORY CARD slot 1",
    "Load failed! Check \nmemory card{8MB}{for PlayStation@2}\nin MEMORY CARD slot 1\n and please try again.",
    "Save failed!\n Check memory card{8MB}{for PlayStation@2}\n,in MEMORY CARD slot 1\n and please try again.",
    "Memory card {8MB}{for PlayStation@2} \nin MEMORY CARD slot 1 \nis unformatted.Format \nmemory card {8MB}{for PlayStation@2} ?", "yes", "no",
    "x-men next dimension game data found.", "Overwrite game data on\nmemory card{8MB}{for PlayStation@2}\nin MEMORY CARD slot 1?",
    "*  to continue...",
    "Insufficient space on\n memory card {8MB}{for PlayStation@2}.\n Insert a memorycard{8MB}{for PlayStation@2}\n"
        " with at least {132}KB of free space, or create some\nspace using the console's internal brower.",
    "Memory card{8MB}{for PlayStation@2} \n is not inserted into\n MEMORY CARD slot 1.", "Memory Card Utility", "Format Memory Card",
    "Unformat Memory Card", "Dir Files In Memory Card",
    // 103: the controller menu
    "current set", "edit", "vibration", "exit",
    // 107: what a button can do, for key_setting_menu
    " punch1", " punch2", " punch3", "   kick1", "   kick2", "   kick3", "counter", "  throw",
    // 115
    "?", "action", "key",
    // 118: about the fighters
    "cyclops -\nstrict and\nprecise field\ncommander, he\ncan bring his\noptic blasts to\nbear with deadly\neffect.\n",
    "wolverine -\nthe most\nferocious of the\nx-men.  he is\nthe best there\nis at what he\ndoes: hurting his\nopponents.\n",
    "gambit -\nthis cajun\ncan charge and\nthrow objects.\nin a fight,\nhe holds all the\nright cards.\n",
    "storm -\nat the heart of \na raging\nmaelstrom, she\nremains calm and\nin control.\n",
    "beast -\nuses his\nape-like strength\nand agility, plus\ngenius-level\nintellect to\nconfront and\nconfound foes.\n",
    "phoenix -\none of the most\npowerful x-men.\nalong with\ntelepathy, jean\nwields the cosmic\nmight of the\nphoenix.\n",
    "toad -\nan outcast\nmisfit, he \npossesses a\nfrog-like physique\nand leg strength\nto match.\n",
    "mystique -\ndrop dead\ngorgeous, this\nevil mutant\nassassin wields\nhigh-tech\nweaponry with\ndeadly accuracy.\n",
    "sabretooth -\na psychotic\nhunter and\nfighter, he is\nthe mortal enemy\n of wolverine.\n",
    "magneto -\nleader of evil\nmutants and\nmaster of\nmagnetism.\nmutant world\n domination is\nhis goal.\n",
    // 128: the fighters, in the order of gsCharInfo
    "cyclops", "wolverine", "gambit", "storm", "beast", "phoenix", "toad", "mystique", "sabretooth", "magneto", "nightcrawler", "rogue", "forge",
    "juggernaut", "psylocke", "havok", "lady deathstrike", "psylocke b", "bishop", "dark phoenix", "sentinel a", "sentinel b", "bastion", "blob",
    "pyro",
    // 153
    "random picked", "player", "waiting for", "health", "key config", "stage", "roundtime", "rounds", "speed", "easy", "medium", "expert",
    // 165: the choices of vers_option_menu, by way of opt_disp_name
    "50 %", "75 %", "100 %", "125 %", "150 %", "preset1", "preset2", "preset3", "preset4", "custom", "Random  ", "Morlock Cavern  ",
    "Sentinel Attack  ", "Savage Land  ", "Blue Moon  ", "Sentinel Base  ", "Department H  ", "Danger Room  ", "Bayou Hideout  ", "Helicarrier  ",
    "Missile Platform  ",
    // 186
    "infinite",
    // 187: the records
    "arcade rating data", "survival data", "versus character data", "1st", "2nd", "3rd", "4th", "5th", "6th", "7th", "8th", "9th", "10th",
    "\t\t\t\t     games \t  rating", "\t\t\t   \t\t\t\t   wins ", "games \t win    lose       rating",
    // 203: films and pictures that can be won
    "Movie Trailer", "Intro FMV - Cyclops", "Intro FMV - Wolverine", "Intro FMV - Gambit", "Intro FMV - Storm", "Intro FMV - Beast",
    "Intro FMV - Phoenix", "Intro FMV - toad", "Intro FMV - mystique", "Intro FMV - sabretooth", "Intro FMV - magneto", "Intro FMV - story style",
    "historical comic pix", "behind the scenes pix", "Cyclops Comic Pix", "Wolverine Comic Pix", "Gambit  Comic Pix", "Storm Comic Pix",
    "Beast Comic Pix", "Phoenix Comic Pix", "Toad Comic Pix", "Mystique Comic Pix", "Sabretooth Comic Pix", "Magneto Comic Pix",
    "Cyclops Movie Pix", "Wolverine Movie Pix", "Movie Pix", "Storm Movie Pix", "Prof-X Movie Pix", "Phoenix Movie Pix", "Toad Movie Pix",
    "Mystique Movie Pix", "Sabretooth Movie Pix", "Magneto Movie Pix", "Outro FMV - Cyclops", "Outro FMV - Wolverine", "Outro FMV - Gambit",
    "Outro FMV - Storm", "Outro FMV - Beast", "Outro FMV - Phoenix", "Outro FMV - Toad", "Outro FMV - Mystique", "Outro FMV - Sabretooth",
    "Outro FMV - Magneto", "3rd Costume Cyclops", "3rd Costume Wolverine", "3rd Costume Gambit", "3rd Costume Storm", "3rd Costume Beast",
    "3rd Costume Phoenix", "3rd Costume Toad", "3rd Costume Mystique", "3rd Costume Sabretooth", "3rd Costume Magneto",
    // 257: the game options
    "arcade", "survival level 1", "survival level 2", "academy level 1", "academy level 2", "off", "on", "easy", "medium", "hard", "very hard",
    // 268: characters that the font shows as buttons
    "(", ")", "*", "&", "[", "\\", "]", "`",
    // 276
    "speed", "strength", "range", "healing", "<>",
    // 281: the help at the foot of the screen, S_Menu::help_info_id
    "next page ) back", "locked", "^# move * or start accept", "  <>  select * accept ) back   ", "^# select * accept ) back  ",
    "^# select <>  adjust * accept  ) back   ", "    < >  next page ) back     ", "<>  ^# move * accept ) back  ",
    "<>  ^# select * accept ) back  ", "* - continue ", "* - to confirm ", "                -  continue              ",
    "^# select * accept) back", "<> select * or start accept) back",
    // 295: the arenas
    "sentinel attack", "savage lands", "x-mansion", "danger room", "Asteroid M", "Morlock Tunnels", "Magneto's Citadel", "Tomb", "bar",
    // 304: their parts, g_SubArenaName
    "construction site", "streets", "lower roof", "cliffs", "lagoon", "Hallway Sitting Room", "garden", "hanger", "practice section", "coliseum",
    "war zone", "control room", "generator room", "generator room", "subway station", "sewers", "throne room", "lava pits", "treasure room",
    "catacombs", "crypt", "alley", "bar", "restaurant",
    // 328: other messages
    "no controllers connected", "need two controllers", "controller 1 unplugged", "controller 2 unplugged", "locked in demo",
    " <>    select * accept ", "processing...", "not available in demo",
    // 336: the dialog of g_UnLockDlg, and what it can name
    "Congratulations! You have unlocked:", "Please remember to save your game.", "Magneto's Citadel", "third tb skin", "paradox skin"
};

int G_err_msg_id = 0;               // the text that PrintErrMsg shows
int G_lit_help_info_f = 0;          // it is to be shown in place of the help. frontend clears this in every frame
bool g_bNormalAnimSprites = true;   // false while a menu goes out

// The order is that of menu_id
S_Menu *menu_addr[20] = {
    &title_menu, &main_menu, &stor_menu, &arcade_menu, &vers_menu, &surv_menu, &acad_menu, &opt_menu, &audio_menu,
    &scr_adj_menu, &ccfg_menu, &records_menu, &surv_result_menu, &mc_menu, &game_option_menu, &acad_mode_menu,
    &arena_menu, &mc_util_menu, &arcade_option_menu, &sub_arena_menu
};

// Where the options of the two players stand in the versus menu
S_Option_Menu_Pos option_menu_pos[2] = {
    { 80, 312, 100, 12, 200, 312, 100, 12 },
    { 380, 312, 100, 12, 500, 312, 100, 12 }
};
int opt_disp_name[21] = {
    165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185
};

// Nothing uses these. Some belonged to the cerebro menu, which is gone
int G_menu_top = 0;
int G_menu_center = 0;
int G_menu_bottom = 0;
int G_cerebro_menu_top = 0;
int G_cerebro_menu_center = 0;
int G_cerebro_menu_bottom = 0;
int G_scroll_up = 0;
int G_scroll_down = 0;
int G_item_move_f = 0;
structPXRect key_def_box[8] = {
    { 110, 105, 60, 16 },
    { 110, 133, 60, 16 },
    { 230, 105, 60, 16 },
    { 230, 133, 60, 16 },
    { 106, 309, 60, 16 },
    { 165, 286, 60, 16 },
    { 165, 331, 60, 16 },
    { 210, 309, 60, 16 }
};
int key_def_text[8] = { 107, 108, 109, 110, 111, 112, 113, 114 };

int flash_counter = 0;              // counts the frames
GS_Object_Type *gs_background_p;    // the front end's model, for fe_drawutil.cpp. Nothing sets it

// Nor does anything use these
Helpbar_Pos_Info helpbar_pos[21];
int item_pos[10];
int cerebro_menu_item_pos[14];
int gTest_No_Drawn;

/*
================
InitFe3DObject
================
*/
void InitFe3DObject()
{
    G_Flags.Visibility = 0;
}

/*
================
PostInitFe3DObject

Puts the camera at the origin
================
*/
void PostInitFe3DObject()
{
    G_Camera.x = 0.0f;
    G_Camera.y = 0.0f;
    G_Camera.z = 0.0f;

    G_Camera.xr = 0.0f;
    G_Camera.yr = 0.0f;
    G_Camera.zr = 0.0f;
}

/*
================
FlashColor

Returns color (0xRRGGBB) a little brighter each time and then darker again, for a text that is to pulse. inc is the size of a step. Every second call
is a step, whichever text it is for, and a pulse has 48 of them
================
*/
int FlashColor(int color, int inc)
{
    static int count = 0;
    static int loop = 0;
    static int r;
    static int g;
    static int b;
    int step;
    static int frame = 0;

    frame = 1 - frame;

    if (frame)
    {
        count++;

        if (count < 24)
        {
            loop++;
        }
        else
        {
            loop--;
        }
    }

    if (count >= 48)
    {
        count = 0;
        loop = 0;
    }

    step = inc * loop;

    r = color >> 16;
    g = color >> 8;
    b = color;
    r &= 0xFF;
    g &= 0xFF;
    b &= 0xFF;

    if (r)
    {
        r += step;
    }
    if (g)
    {
        g += step;
    }
    if (b)
    {
        b += step;
    }
    r &= 0xFF;
    g &= 0xFF;
    b &= 0xFF;

    return (r << 16) | (g << 8) | b;
}

/*
================
UpdateSpriteObjectAnimFrame

Shows the textures of an animated sprite one after the other, each for 20 frames
================
*/
void UpdateSpriteObjectAnimFrame(GS_Object_Type *object_p)
{
    object_p->nTex = object_p->animation_info.tween_from_current + object_p->animation_info.frame / 20;

    object_p->animation_info.frame++;
    if (object_p->animation_info.frame > object_p->animation_info.tween_steps_count * 20 - 1)
    {
        object_p->animation_info.frame = 0;
    }
}

/*
================
Draw_Front

Draws one frame of a menu: the sprites, the meshes, and the texts on top as soon as the meshes have come in
================
*/
void Draw_Front(S_Menu *pmm)
{
    bool bUpLoadBgTex;
    GS_Object_Type *object_p;

    flash_counter++;
    if (flash_counter < 0)
    {
        flash_counter = 0;
    }

    tgtStart_Draw();

    if (curr_menu == old_menu)
    {
        g_bNormalAnimSprites = true;
        update_NFront_sprites(pmm);
    }
    else
    {
        g_bNormalAnimSprites = false;
        update_NFront_sprites(old_menu);
    }

    tgtInitTextureLoad(VRAM7_MEM);

    bUpLoadBgTex = false;

    for (int i = 0; i < g_nTotalSprites; i++)
    {
        object_p = feSprites[i];

        if (object_p->hidden_f)
        {
            continue;
        }

        if (object_p->animation_info.tween_steps_count)
        {
            UpdateSpriteObjectAnimFrame(object_p);
        }

        // guess: the streamed textures lie together, so that binding the first one does for all
        if (object_p->flags & 0x100)
        {
            if (!bUpLoadBgTex)
            {
                g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
                g_pTextureManager->BindTexture(object_p->nTex, 0, false);

                bUpLoadBgTex = true;
            }
        }
        else
        {
            g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
            g_pTextureManager->BindTexture(object_p->nTex, 0, false);
        }

        tgtDraw_Object((tgt_Object_Type *) object_p);
    }

    DrawFeMesh(pmm->menu_id);

    if (IsFeMeshAnim(pmm->menu_id) || curr_menu != old_menu)
    {
        tgtEnd_Draw();
        return;
    }
    else
    {
        if (pmm->pfnDrawMenu)
        {
            pmm->pfnDrawMenu(pmm);
        }
        else
        {
            draw_menutext(pmm, 0, 1, 0);
        }

        PrintMenuTitle(pmm);

        if (pmm == &mc_menu)
        {
            mcDrawMsg();
        }

        if (pmm != &title_menu)
        {
            PrintHelpInfo(pmm);
        }
    }

    tgtEnd_Draw();

    return;
}

/*
================
PrintMenuTitle

Writes the title of a menu in the middle of its place, narrower when it doesn't fit
================
*/
void PrintMenuTitle(S_Menu *pmm)
{
    int sx;
    int sy;
    char *str_p;
    int len;
    float fXScale = 1.0f;

    if (pmm->caption != -1)
    {
        sx = pmm->cx;
        sy = pmm->cy + 4;
        str_p = fe_text[pmm->caption];
        len = GetPixelLengthLarge(str_p);

        if (pmm->menuRect.w < len)
        {
            fXScale = (float) pmm->menuRect.w / len;
        }

        PrintStringCenteredScaled(sx, sy, 128, 1, str_p, fXScale, 1.0f);
    }
}

/*
================
draw_menutext

Writes the lines of a menu, all of them as narrow as the longest one needs, and the chosen one in another colour and higher. While the dialog of
g_UnLockDlg is open they are dark. scroll_item and pad aren't used
================
*/
void draw_menutext(S_Menu *pmm, int scroll_item, int font_f, int pad)
{
    int j;
    int sx;
    int sy;
    int x0;
    float fXScale = 1.0f;
    float fNewXScale = 1.0f;
    short top;
    short height;
    char *str_p;

    x0 = pmm->x0 + pmm->menuRect.x;
    top = pmm->y0 + pmm->menuRect.y;
    height = pmm->dy;

    for (j = 0; pmm->stn > j; j++)
    {
        sx = pmm->static_text[j].stx + pmm->menuRect.x;
        sy = pmm->static_text[j].sty + pmm->menuRect.y;
        str_p = fe_text[pmm->static_text[j].text];

        PrintString(sx, sy, -0xF04000, 1, str_p);
    }

    for (j = 0; pmm->count > j; j++)
    {
        if (pmm->menutext[j] == -1)
        {
            continue;
        }

        str_p = fe_text[pmm->menutext[j]];

        if (pmm->menuRect.w)
        {
            fNewXScale = CalTextScaleX(str_p, 1, pmm->menuRect.w);

            if (fNewXScale < fXScale)
            {
                fXScale = fNewXScale;
            }
        }
        else
        {
            fXScale = 1.0f;
        }
    }

    for (j = 0; pmm->count > j; j++)
    {
        if (pmm->menutext[j] == -1)
        {
            continue;
        }

        str_p = fe_text[pmm->menutext[j]];

        if (g_UnLockDlg.iDrawDlg_f == 1)
        {
            PrintStringCenteredScaled(x0, top, 64, font_f, str_p, fXScale, 1.0f);
            top += height + 2;
            continue;
        }

        if (j == pmm->sel)
        {
            PrintStringCenteredScaled(x0, top, -0xFFFF30, font_f, str_p, fXScale, 1.25f);
        }
        else
        {
            PrintStringCenteredScaled(x0, top, 96, font_f, str_p, fXScale, 1.0f);
        }

        top += height + 2;
    }
}

/*
================
draw_stor_menu

Writes the names of the fighters that have been chosen. The arcade menu uses this, too
================
*/
void draw_stor_menu(S_Menu *pmm)
{
    int i;

    for (i = 0; i < 2; i++)
    {
        if (selected[i] == 2)
        {
            prnt_char_name(pmm, i);
        }
    }
}

/*
================
draw_vers_menu

Writes the score of the matches so far, and for each player the name of the fighter. A player who is ready reads that the other one is waited for
================
*/
void draw_vers_menu(S_Menu *pmm)
{
    int i;
    static int msg_pos[4] = { 120, 170, 520, 170 };
    int x;
    int y;
    char text_buf[20];
    int len;    // only set
    int flash_color;

    sprintf(text_buf, "%d : %d", gWins[0], gWins[1]);
    len = GetPixelLength(text_buf);

    PrintStringCenteredScaled(320, 350, -0x10FF10, 1, text_buf, 1.3f, 2.0f);

    flash_color = FlashColor(64, 4);

    for (i = 0; i < 2; i++)
    {
        if (G_start[i] == 1)
        {
            x = msg_pos[i * 2];
            y = msg_pos[i * 2 + 1];

            PrintStringCentered(x, y, flash_color, 0, fe_text[155]);    // "waiting for"

            y += 12;
            sprintf(text_buf, "%s %d", fe_text[154], (i + 1) % 2 + 1);  // "player"
            PrintStringCentered(x, y, flash_color, 0, text_buf);
        }
        else
        {
            prnt_char_name(pmm, i);
        }
    }
}

/*
================
draw_acad_menu

Writes the names of the fighters: the chosen ones, and both while the opponent is being chosen
================
*/
void draw_acad_menu(S_Menu *pmm)
{
    int i;

    for (i = 0; i < 2; i++)
    {
        if (selected[i] == 2 || g_bSelectOpp)
        {
            prnt_char_name(pmm, i);
        }
    }
}

/*
================
draw_surv_menu

Writes the name of the chosen fighter and the player's wins so far
================
*/
void draw_surv_menu(S_Menu *pmm)
{
    int i;
    char msg[10];

    for (i = 0; i < 2; i++)
    {
        if (selected[i] == 2)
        {
            prnt_char_name(pmm, i);

            sprintf(msg, "WINS:%d", params2.survival_wins[i]);

            PrintStringCenteredScaled(320, 358, -0x10FF10, 1, msg, 1.0f, 1.5f);
        }
    }
}

/*
================
draw_arena_menu

Writes the names of the arena and of its part, and says when it is locked
================
*/
void draw_arena_menu(S_Menu *pmm)
{
    char *pStr;
    int y = 170;
    int iSel = pmm->sel;
    int flash_color = FlashColor(64, 4);
    int text_id;

    if (!IsArenaLocked(pmm))
    {
        flash_color = 196;
    }
    else
    {
        y = 162;
    }

    text_id = pmm->menutext[g_stArenaInfo.iCurrArena - FIRST_ARENA];
    pStr = fe_text[text_id];
    PrintStringCentered(320, 400, -0x808010, 0, pStr);

    text_id = g_SubArenaName[iSel];
    pStr = fe_text[text_id];

    PrintStringCentered(320, y, flash_color, 0, pStr);

    if (IsArenaLocked(pmm))
    {
        y += 14;

        PrintStringCentered(320, y, flash_color, 0, "locked in demo");
    }
}

/*
================
draw_audio_menu

Writes the three lines of the audio menu, with arrows at the one that can be changed. UpdateVolMeter takes care of the bars
================
*/
void draw_audio_menu(S_Menu *pmm)
{
    int j;
    int x = pmm->cx;
    int y = pmm->cy;
    char *str_p;
    char *str_p1;
    int len;
    static int audio_mode_text_idx[3] = { 59, 60, 61 }; // "mono", "stereo", "dolby prologic"
    int idx;
    int x1;
    int flash_color;

    x1 = x + 30;
    idx = audio_mode_text_idx[g_sAudioSettingInfo.iSoundType];
    str_p1 = fe_text[idx];

    for (j = 0; pmm->stn > j; j++)
    {
        x = pmm->static_text[j].stx;
        y = pmm->static_text[j].sty;

        str_p = fe_text[pmm->static_text[j].text];

        if (g_sAudioSettingInfo.iCurrSetting == j)
        {
            flash_color = FlashColor(64, 4);
            PrintStringScaled(x, y, flash_color, 1, str_p, 0.75f, 1.0f);

            if (j == 2)
            {
                PrintStringCenteredScaled(x1, y, flash_color, 1, str_p1, 0.75f, 1.0f);
            }

            if (j < 2)
            {
                PrintStringScaled(x - 18, y, -0x808010, 1, "<", 0.75f, 1.0f);
                len = GetPixelLengthLarge(str_p);
                len = (int) (len * 0.75f);
                PrintStringScaled(x + len, y, -0x808010, 1, ">", 0.75f, 1.0f);
            }
            else
            {
                len = (int) (GetPixelLengthLarge(str_p1) * 0.75f);
                len /= 2;
                PrintStringCenteredScaled(x1 - len - 10, y, -0x808010, 1, "<", 0.75f, 1.0f);
                PrintStringCenteredScaled(x1 + len + 10, y, -0x808010, 1, ">", 0.75f, 1.0f);
            }
        }
        else
        {
            PrintStringScaled(x, y, 64, 1, str_p, 0.75f, 1.0f);

            if (j == 2)
            {
                PrintStringCenteredScaled(x1, y, 128, 1, str_p1, 0.75f, 1.0f);
            }
        }
    }
}

/*
================
draw_game_option_menu

Writes the four lines of the game options with their values
================
*/
void draw_game_option_menu(S_Menu *pmm)
{
    int j;
    int x0 = pmm->cx;
    int x1;
    int top = pmm->cy;
    int height;
    char *str_p0 = fe_text[pmm->caption];
    char *str_p1;
    int sel;
    int pixel_len;
    int text_color;
    int option_color;
    char str_buf[32];
    static int diff_level[3] = { 162, 163, 164 };   // "easy", "medium", "expert"
    static int on_off[2] = { 262, 263 };             // "off", "on"

    PrintStringCentered(x0, top, -0x40B840, 1, str_p0);

    x0 = pmm->x0;
    top = pmm->y0;
    height = pmm->dy;

    x1 = x0 + 150;

    for (j = 0; pmm->count > j; j++)
    {
        str_p0 = fe_text[pmm->menutext[j]];

        switch (j)
        {
        case 0:
            sel = diff_level[g_sGameOption.iGameDifficult];
            str_p1 = fe_text[sel];
            pixel_len = GetPixelLengthLarge(str_p1);
            break;
        case 1:
            sel = on_off[g_sGameOption.iPlayDemo];
            str_p1 = fe_text[sel];
            break;
        case 2:
            sprintf(str_buf, "%d", g_sGameOption.iRounds);
            str_p1 = str_buf;
            break;
        case 3:
            sprintf(str_buf, "%d", g_sGameOption.iRoundTime);
            str_p1 = str_buf;
            break;
        }

        pixel_len = GetPixelLengthLarge(str_p1);

        if (j == pmm->sel)
        {
            text_color = -0x808010;
            option_color = 128;

            PrintString(x1 - 18, top, text_color, 1, "<");
            PrintString(x1 + pixel_len, top, text_color, 1, ">");
        }
        else
        {
            text_color = 64;
            option_color = 64;
        }

        PrintString(x0, top, text_color, 1, str_p0);
        PrintString(x1, top, option_color, 1, str_p1);

        top += height + 2;
    }
}

/*
================
draw_option_menu

Writes the options of one player in the versus menu, with arrows at the chosen one. font_f isn't used
================
*/
void draw_option_menu(S_Menu *pmm, int font_f, int pad)
{
    int j;
    int x0 = option_menu_pos[pad].item_x;
    int x1;
    int x2;
    short top = (unsigned short) option_menu_pos[pad].item_y;
    short height = (unsigned short) option_menu_pos[pad].item_h;
    int idx;
    int var;
    int type;
    char *str_ptr;
    char str[40];
    int odd;
    int enable;
    char *str_p;
    int len;
    char print_buf[20];

    x1 = option_menu_pos[pad].option_x;

    for (j = 0; pmm->count > j; j++)
    {
        enable = vers_option_menu[pad][j].enable;

        if (enable == 0)
        {
            continue;
        }

        str_p = fe_text[pmm->menutext[j]];

        x2 = x1;
        if (j == 2)
        {
            x2 = x0 + 8;
        }

        if (j == g_sVersOptionInfo.iOptionMenuSel[pad])
        {
            PrintString(x0, top, -0x808010, 0, str_p);

            if (j == 2)
            {
                top += height + 2;
            }

            type = vers_option_menu[pad][j].type;

            if (type == 1)
            {
                idx = vers_option_menu[pad][j].offset + vers_option_menu[pad][j].select;

                if (j == 2)
                {
                    sprintf(str, "   %s", fe_text[opt_disp_name[idx]]);
                }
                else
                {
                    sprintf(str, "   %s ", fe_text[opt_disp_name[idx]]);
                }

                len = GetPixelLength(str);

                odd = flash_counter & 0x3F;

                if (odd && enable)
                {
                    PrintString(x2, top, -0x808010, 0, "<");
                    PrintString(x2, top, odd + 0x404040, 0, str);
                    PrintString(x2 + len - 4, top, -0x808010, 0, ">");
                }
                else
                {
                    PrintString(x2, top, 0x404040, 0, str);
                }
            }
            else if (type == 2)
            {
                var = vers_option_menu[pad][j].select;

                if (var >= 100)
                {
                    sprintf(str, fe_text[186]); // "infinite"
                }
                else
                {
                    sprintf(str, "%d", var);
                }

                // BUG: the text is in str. Nothing ever writes print_buf
                len = GetPixelLength(print_buf);

                odd = flash_counter & 0x3F;
                if (odd && enable)
                {
                    PrintString(x2, top, -0x808010, 0, "<");
                    PrintString(x2, top, odd + 0x404040, 0, print_buf);
                    PrintString(x2 + len, top, -0x808010, 0, ">");
                }
                else
                {
                    PrintString(x2, top, 0x404040, 0, print_buf);
                }
            }
        }
        else
        {
            PrintString(x0, top, -0x404010, 0, str_p);

            if (j == 2)
            {
                top += height + 2;
            }

            type = vers_option_menu[pad][j].type;

            if (type == 1)
            {
                idx = vers_option_menu[pad][j].offset + vers_option_menu[pad][j].select;
                str_ptr = fe_text[opt_disp_name[idx]];
                PrintString(x2, top, 0x404040, 0, str_ptr);
            }
            else if (type == 2)
            {
                var = vers_option_menu[pad][j].select;

                if (var >= 100)
                {
                    sprintf(str, fe_text[186]); // "infinite"
                }
                else
                {
                    sprintf(str, "%d", var);
                }

                PrintString(x2, top, 0x404040, 0, str);
            }
        }

        top += height + 2;
    }
}

/*
================
DrawLoadingScreen

Draws the sprites of the loading screen. pmm isn't used
================
*/
void DrawLoadingScreen(S_Menu *pmm)
{
    tgt_Object_Type *object_p;
    bool bUpLoadBgTex;

    tgtStart_Draw();

    bUpLoadBgTex = false;

    tgtInitTextureLoad(VRAM7_MEM);

    for (int i = 0; i < g_nTotalSprites; i++)
    {
        object_p = (tgt_Object_Type *) feSprites[i];

        if (object_p->flags & 0x100)
        {
            if (!bUpLoadBgTex)
            {
                g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
                g_pTextureManager->BindTexture(object_p->nTex, 0, false);

                bUpLoadBgTex = true;
            }
        }
        else
        {
            g_pTextureManager->EvictTextureFromVRAM(object_p->nTex);
            g_pTextureManager->BindTexture(object_p->nTex, 0, false);
        }

        tgtDraw_Object(object_p);
    }

    tgtEnd_Draw();

    return;
}

/*
================
draw_title_menu

Lets "press start" pulse, once the memory card has been looked at
================
*/
void draw_title_menu(S_Menu *pmm)
{
    char *str_p;
    int sx;
    int sy;
    int flash_color;

    if (gMC_Checked_f == 0)
    {
        return;
    }

    flash_color = FlashColor(64, 2);

    str_p = fe_text[pmm->menutext[pmm->sel]];
    sx = pmm->x0;
    sy = pmm->y0;

    PrintStringScaled(sx, sy, flash_color, 1, str_p, 1.25f, 1.25f);
}

// Nothing reads these
static short key_name[8] = { SCE_PADL2, SCE_PADL1, SCE_PADR2, SCE_PADR1, SCE_PADRleft, SCE_PADRup, SCE_PADRdown, SCE_PADRright };

/*
================
draw_ccfg_menu

Writes the controller menu of both players: the three lines, and below them what each button does. The menu of the pause uses this, too
================
*/
void draw_ccfg_menu(S_Menu *pmm)
{
    int i;
    int j;
    int x;
    int y;
    int x0;
    int x1;
    short top;
    short height;
    char *str_p;
    char *str_p0[2];
    int point[8] = { 0, 0, 100, 0, 50, 60 };    // nothing reads it
    int x_offset;
    static int arrow_tip[16] = { 80, 160, 88, 164, 208, 160, 216, 164, 172, 252, 198, 254, 196, 258, 210, 252 }; // nothing reads it
    int text_idx;                               // nothing reads it
    int len;
    float fXScale;
    char str_buf[20];
    static int cfgset_name[5] = { 170, 171, 172, 173, 174 };    // "preset1".."preset4", "custom"

    x_offset = 256;

    text_idx = 0;
    len = 0;
    fXScale = 0.8f;

    for (j = 0; pmm->stn > j; j++)
    {
        x = pmm->static_text[j].stx;
        y = pmm->static_text[j].sty;
        str_p = fe_text[pmm->static_text[j].text];
        PrintString(x, y, 64, 0, str_p);
    }

    for (j = 0; j < 2; j++)
    {
        if (g_sCtrlConfig.iVibration[j] == 1)
        {
            str_p0[j] = fe_text[263];   // "on"
        }
        else
        {
            str_p0[j] = fe_text[262];   // "off"
        }
    }

    for (i = 0; i < 2; i++)
    {
        if (g_sCtrlConfig.bCfgEnble_f[i] == 0)
        {
            continue;
        }

        x0 = pmm->x0 + i * x_offset;
        top = pmm->y0;
        height = pmm->dy;
        x1 = x0 + 105;

        for (j = 0; pmm->count > j; j++)
        {
            str_p = fe_text[pmm->menutext[j]];

            if (j == g_sCtrlConfig.iCtrlCfgSel[i])
            {
                PrintStringScaled(x0, top, -0x808010, 0, str_p, fXScale, 1.0f);

                if (j == 2)
                {
                    PrintString(x1, top, -0x808010, 0, "<");
                    sprintf(str_buf, "   %s ", str_p0[i]);
                    PrintStringScaled(x1, top, 128, 0, str_buf, fXScale, 1.0f);
                    len = GetPixelLength(str_buf);
                    len = (int) (len * fXScale);
                    PrintString(x1 + len, top, -0x808010, 0, ">");
                }
                else if (j == 0)
                {
                    PrintString(x1, top, -0x808010, 0, "<");

                    sprintf(str_buf, "   %s ", fe_text[cfgset_name[g_sCtrlConfig.iCurrCfgSet[i]]]);
                    PrintStringScaled(x1, top, 128, 0, str_buf, fXScale, 1.0f);
                    len = GetPixelLength(str_buf);
                    len = (int) (len * fXScale);
                    PrintString(x1 + len, top, -0x808010, 0, ">");
                }
                else if (j == 1)
                {
                    sprintf(str_buf, "%s", fe_text[174]);   // "custom"

                    PrintStringScaled(x1, top, 128, 0, str_buf, fXScale, 1.0f);
                }
            }
            else
            {
                PrintStringScaled(x0, top, -0x404010, 0, str_p, fXScale, 1.0f);

                if (j == 2)
                {
                    PrintStringScaled(x1, top, 64, 0, str_p0[i], fXScale, 1.0f);
                }
                else if (j == 0)
                {
                    PrintStringScaled(x1, top, 64, 0, fe_text[cfgset_name[g_sCtrlConfig.iCurrCfgSet[i]]], fXScale, 1.0f);
                }
                else if (j == 1)
                {
                    PrintStringScaled(x1, top, 64, 0, fe_text[174], fXScale, 1.0f); // "custom"
                }
            }

            top += height + 1;
        }

        if (g_sCtrlConfig.bKeySetting[i])
        {
            draw_key_setting_menu(&key_setting_menu, 0, i);
            continue;
        }
        else
        {
            draw_key_preset_menu(&key_setting_menu, 0, i);
            continue;
        }
    }
}

/*
================
draw_key_setting_menu

Writes what each button does while a player is changing it. The button of the chosen line pulses
================
*/
void draw_key_setting_menu(S_Menu *pmm, int font_f, int pad)
{
    int i;  // only set
    int j;
    int x_offset = 256;
    int x0;
    int x1;
    short top;
    short height;
    int idx[8];
    int odd;
    int color;
    char *str_ptr;
    char *str_p;
    // The characters that the font shows as square, circle, triangle, cross, L1, L2, R1 and R2
    static char *key_text[9] = { "?", "(", "&", ")", "*", "[", "\\", "]", "`" };

    for (j = 0; j < 8; j++)
    {
        idx[j] = 0;
    }

    for (j = 0; j < 8; j++)
    {
        switch (g_sCtrlConfig.iKeyDef[pad][j])
        {
        case SCE_PADRup:        // triangle
            idx[j] = 3;
            break;
        case SCE_PADRleft:      // square
            idx[j] = 1;
            break;
        case SCE_PADRright:     // circle
            idx[j] = 2;
            break;
        case SCE_PADRdown:      // cross
            idx[j] = 4;
            break;
        case SCE_PADL2:
            idx[j] = 6;
            break;
        case SCE_PADL1:
            idx[j] = 5;
            break;
        case SCE_PADR2:
            idx[j] = 8;
            break;
        case SCE_PADR1:
            idx[j] = 7;
            break;
        default:
            idx[j] = 0;
        }
    }

    x0 = pmm->x0 + pad * x_offset;
    top = pmm->y0;
    height = pmm->dy;
    x1 = x0 + 120;

    PrintString(x0, top, -0xB84040, font_f, fe_text[116]);  // "action"
    PrintString(x1, top, -0xB84040, font_f, fe_text[117]);  // "key"

    x1 += 12;
    top += height + 2;

    for (i = j = 0; j < 8; j++)
    {
        str_ptr = key_text[idx[j]];
        str_p = fe_text[pmm->menutext[j]];

        if (j == g_sCtrlConfig.iKeySettingSel[pad])
        {
            PrintString(x0, top, 128, font_f, str_p);

            odd = flash_counter % 63;
            if (odd)
            {
                color = (odd << 2) + 0x404040;
                PrintString(x1, top, color, font_f, str_ptr);
            }
            else
            {
                PrintString(x1, top, 0x404040, font_f, str_ptr);
            }
        }
        else
        {
            PrintString(x0, top, 64, font_f, str_p);
            PrintString(x1, top, 0x404040, font_f, str_ptr);
        }

        top += height + 2;
    }
}

/*
================
draw_key_preset_menu

Writes what each button does in the chosen setting, one of the four presets or the player's own
================
*/
void draw_key_preset_menu(S_Menu *pmm, int font_f, int pad)
{
    int i;  // only set
    int j;
    int x_offset = 256;
    int x0;
    int x1;
    short top;
    short height;
    int idx[8];
    char *str_ptr;
    char *str_p;
    // The characters that the font shows as square, circle, triangle, cross, L1, L2, R1 and R2
    static char *key_text[9] = { "?", "(", "&", ")", "*", "[", "\\", "]", "`" };
    JOYPADDEF *joypaddef_p;
    int temp_KeyDef[8];

    for (j = 0; j < 8; j++)
    {
        idx[j] = 0;
    }

    if (g_sCtrlConfig.iCurrCfgSet[pad] == 4)
    {
        joypaddef_p = &custom_joypads[pad];
    }
    else
    {
        joypaddef_p = &preset_joypads[g_sCtrlConfig.iCurrCfgSet[pad]];
    }

    temp_KeyDef[0] = joypaddef_p->punch1;
    temp_KeyDef[1] = joypaddef_p->punch2;
    temp_KeyDef[2] = joypaddef_p->punch3;
    temp_KeyDef[3] = joypaddef_p->kick1;
    temp_KeyDef[4] = joypaddef_p->kick2;
    temp_KeyDef[5] = joypaddef_p->kick3;
    temp_KeyDef[6] = joypaddef_p->counter;
    temp_KeyDef[7] = joypaddef_p->b_throw;

    for (j = 0; j < 8; j++)
    {
        switch (temp_KeyDef[j])
        {
        case SCE_PADRup:        // triangle
            idx[j] = 3;
            break;
        case SCE_PADRleft:      // square
            idx[j] = 1;
            break;
        case SCE_PADRright:     // circle
            idx[j] = 2;
            break;
        case SCE_PADRdown:      // cross
            idx[j] = 4;
            break;
        case SCE_PADL2:
            idx[j] = 6;
            break;
        case SCE_PADL1:
            idx[j] = 5;
            break;
        case SCE_PADR2:
            idx[j] = 8;
            break;
        case SCE_PADR1:
            idx[j] = 7;
            break;
        default:
            idx[j] = 0;
        }
    }

    x0 = pmm->x0 + pad * x_offset;
    top = pmm->y0;
    height = pmm->dy;
    x1 = x0 + 120;

    PrintString(x0, top, -0xB84040, font_f, fe_text[116]);  // "action"
    PrintString(x1, top, -0xB84040, font_f, fe_text[117]);  // "key"

    x1 += 12;
    top += height * 2 + 2;

    for (i = j = 0; j < 8; j++)
    {
        str_ptr = key_text[idx[j]];
        str_p = fe_text[pmm->menutext[j]];

        PrintString(x0, top, 64, font_f, str_p);
        PrintString(x1, top, 0x404040, font_f, str_ptr);
        top += height + 2;
    }
}

/*
================
update_NFront_sprites

Brings the sprites of a menu up to date. In the main, option and memory card menus the sprite behind the chosen line turns green, and the option menu
shows one more sprite for that line
================
*/
void update_NFront_sprites(S_Menu *pmm)
{
    GS_OBJECT_STRUCT *sobject_p;
    int ii;

    if (pmm->pMenuSprLst)
    {
        if (pmm->pMenuSprLst == main_spr_lst || pmm->pMenuSprLst == option_spr_lst || pmm->pMenuSprLst == mem_spr_lst)
        {
            for (ii = 0; pmm->count > ii; ii++)
            {
                sobject_p = feSprites[pmm->pMenuSprLst[ii].gs_object_id];
                if (ii == pmm->sel)
                {
                    sobject_p->red = 30;
                    sobject_p->green = 128;
                    sobject_p->blue = 30;
                    sobject_p->alpha = 96;
                }
                else
                {
                    sobject_p->red = 128;
                    sobject_p->green = 128;
                    sobject_p->blue += (128 - sobject_p->blue) / 4;
                    sobject_p->alpha = 40;
                }
            }

            if (pmm->pMenuSprLst == option_spr_lst)
            {
                for (ii = 4; ii < 8; ii++)
                {
                    sobject_p = feSprites[pmm->pMenuSprLst[ii].gs_object_id];
                    if (ii == pmm->sel + 4)
                    {
                        sobject_p->hidden_f = 0;
                    }
                    else
                    {
                        sobject_p->hidden_f = 1;
                    }
                }
            }
        }

        Update_GS_Objects(pmm->pMenuSprLst);
    }
}

/*
================
update_sprites

Brings the sprites of a menu and of its background up to date
================
*/
void update_sprites(S_Menu *pmm)
{
    if (pmm->pMenuSprLst)
    {
        Update_GS_Objects(pmm->pMenuSprLst);
    }

    if (pmm->pBgSprLst)
    {
        Update_GS_Objects(pmm->pBgSprLst);
    }
}

/*
================
PrintErrMsg

Writes the text G_err_msg_id where the help stands. It changes its brightness every five frames
================
*/
void PrintErrMsg(S_Menu *pmm)
{
    static int flash_count = 5;
    int y = 428;
    char *str_p;
    float fXScale;
    int TextCentered;

    // BUG: the number is used before it is tested, and the test lets 341 through, which is one too many
    str_p = fe_text[G_err_msg_id];
    fXScale = CalTextScaleX(str_p, 0, 300);

    G_Text_Transparency = 0;

    if (G_err_msg_id < 0 || G_err_msg_id > 341)
    {
        printf("error msg id ( %d ) > %d\n", G_err_msg_id, 341);
        return;
    }

    TextCentered = 0;

    if (pmm == &opt_menu || pmm == &mc_menu || pmm == &ccfg_menu || pmm == &audio_menu || pmm == &key_setting_menu
            || pmm == &scr_adj_menu)
    {
        TextCentered = 1;
    }

    if (G_lit_help_info)
    {
        if (TextCentered)
        {
            PrintStringCenteredScaled(320, y, -0x808010, 0, str_p, fXScale, 1.0f);
        }
        else
        {
            PrintStringScaled(120, y, -0x808010, 0, str_p, fXScale, 1.0f);
        }
    }
    else
    {
        if (TextCentered)
        {
            PrintStringCenteredScaled(320, y, -0x404010, 0, str_p, fXScale, 1.0f);
        }
        else
        {
            PrintStringScaled(120, y, -0x404010, 0, str_p, fXScale, 1.0f);
        }
    }

    flash_count--;
    if (flash_count <= 0)
    {
        flash_count = 5;
        G_lit_help_info ^= 1;
    }
}

/*
================
PrintHelpInfo

Writes the help of a menu at the foot of the screen, or a message in its place: that there is no controller, or the one of G_err_msg_id
================
*/
void PrintHelpInfo(S_Menu *pmm)
{
    int y = 428;
    float fXScale = 1.0f;
    char *str_p;
    int TextCentered;

    TextCentered = 0;

    if (pmm == &opt_menu || pmm == &mc_menu || pmm == &ccfg_menu || pmm == &audio_menu || pmm == &key_setting_menu
            || pmm == &scr_adj_menu)
    {
        TextCentered = 1;
    }

    if (IsNoControllers())
    {
        G_err_msg_id = 328; // "no controllers connected"
        PrintErrMsg(pmm);
        return;
    }

    if (G_lit_help_info_f)
    {
        PrintErrMsg(pmm);
    }
    else
    {
        str_p = fe_text[pmm->help_info_id];

        fXScale = CalTextScaleX(str_p, 0, 300);

        if (TextCentered)
        {
            PrintStringCenteredScaled(320, y, 128, 0, str_p, fXScale, 1.0f);
        }
        else
        {
            PrintStringScaled(120, y, 128, 0, str_p, fXScale, 1.0f);
        }
    }

    G_Text_Transparency = 0;
}

/*
================
prnt_char_name

Writes the name of the fighter that a player has chosen, on the left for the first player and on the right for the second. For a locked one it says so
================
*/
void prnt_char_name(S_Menu *pmm, int pad)
{
    static int name_pos[4] = { 60, 170, 580, 170 };
    int x;
    int y;
    int sel;    // only set
    int name_id;
    char *c_name;
    float fXScale = 1.0f;
    float fNewXScale;
    bool bFlash = false;
    int flash_color;

    if (feIsCharLocked(pmm->psCharInfo, pmm->char_sel[pad]))
    {
        bFlash = true;
        flash_color = FlashColor(64, 4);
    }
    else
    {
        flash_color = 255;
    }

    if (pmm->char_count)
    {
        sel = pmm->char_sel[pad];

        x = name_pos[pad * 2];
        y = name_pos[pad * 2 + 1];

        name_id = feGetCurrSelCharName(pad);
        c_name = fe_text[name_id];

        if (bFlash)
        {
            c_name = "character";
        }

        fNewXScale = CalTextScaleX(c_name, 1, 180);

        if (fNewXScale < fXScale)
        {
            fXScale = fNewXScale;
        }

        if (pad)
        {
            float iPixelLen;

            iPixelLen = GetPixelLengthLarge(c_name);
            iPixelLen *= fNewXScale;

            x -= (int) iPixelLen;
        }

        PrintStringScaled(x, y, flash_color, 1, c_name, fXScale, 1.0f);

        if (bFlash)
        {
            if (pad)
            {
                float iPixelLen;

                iPixelLen = GetPixelLengthLarge("locked");

                x = name_pos[pad * 2];
                x -= (int) iPixelLen;
            }

            y += 20;

            PrintString(x, y, flash_color, 1, "locked");

            if (pad)
            {
                float iPixelLen;

                iPixelLen = GetPixelLengthLarge("in demo");

                x = name_pos[pad * 2];
                x -= (int) iPixelLen;
            }

            y += 20;

            PrintString(x, y, flash_color, 1, "in demo");
        }
    }
}

/*
================
DrawUnLockDlg

Writes the dialog of g_UnLockDlg on a dark box: what has been unlocked, one name on each line, and how to go on
================
*/
void DrawUnLockDlg()
{
    int x;
    int y;
    int dy = 16;
    char *p;
    char strBuf[128];
    char *pdest;
    int result;
    int ch;
    int len;
    int maxlen;
    int maxheight;  // only set
    int x1;
    int y1;
    int x2;
    int y2;
    int r;
    int g;
    int b;
    int a;

    ch = '\n';
    maxlen = 0;
    maxheight = 0;

    x = g_UnLockDlg.iTitleX;
    y = g_UnLockDlg.iTitleY;
    p = fe_text[g_UnLockDlg.TitleId];

    len = GetPixelLength(p);
    if (maxlen < len)
    {
        maxlen = len;
    }

    PrintStringCentered(x, y, 128, 0, p);

    y += dy;

    if (strlen(g_UnLockDlg.unLockCharMsgBuf))
    {
        strcpy(strBuf, g_UnLockDlg.unLockCharMsgBuf);

        p = strBuf;

        while ((pdest = strchr(p, ch)) != NULL)
        {
            result = pdest - p;

            p[result] = '\0';
            PrintStringCentered(x, y, 128, 0, p);

            len = GetPixelLength(p);
            if (maxlen < len)
            {
                maxlen = len;
            }

            p = &p[result + 1];
            y += dy;
        }
    }

    p = g_UnLockDlg.unLockMapMsgBuf;

    len = GetPixelLength(p);

    if (maxlen < len)
    {
        maxlen = len;
    }

    if (len)
    {
        PrintStringCentered(x, y, 128, 0, p);

        y += dy;
    }

    p = fe_text[g_UnLockDlg.CmdId];

    len = GetPixelLength(p);

    if (maxlen < len)
    {
        maxlen = len;
    }

    PrintStringCentered(x, y, 128, 0, p);

    y += dy;

    sprintf(strBuf, "%s %s", "*", fe_text[96]);  // "*  to continue..."

    PrintStringCentered(x, y, 128, 0, strBuf);

    y += dy;

    x1 = -maxlen / 2 - 10;
    y1 = (g_UnLockDlg.iTitleY - 250) / 2;
    x2 = x1 + maxlen + 20;
    y2 = (y - 240) / 2;

    r = 16;
    g = 16;
    b = 16;
    a = 96;

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
}
