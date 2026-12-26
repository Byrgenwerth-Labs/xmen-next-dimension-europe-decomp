// fe_draw.cpp -- the texts of the menus, and what draws each menu

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "sixty.h"
#include "two.h"
#include "../../../Paradox/PxDebug.h"
#include "../../../PS2/Renderer/path3.h"
#include "header_inline.h"

// Every text of the menus. The menus and functions name them by their number here, so each group has the number of its first text
char *fe_text[520] = {
    // 0: titles of the menus
    "main", "story", "arcade", "versus", "survival", "tournament", "practice", "options", "load and save", "credits", "audio adjust",
    "screen adjust", "game options", "controller", "records", "section", "section map", "load game", "save game", "assets", "",
    // 21: the title screen, and the lines of the menus
    "press start", "story mode", "arcade mode", "versus mode", "survival mode", "practice mode", "tournamnet mode", "practice mode",
    "cerebro mode", "options", "credits", "assets", "survival data", "total wins", "audio adjust", "screen adjust", "game options",
    "controller", "records", "load and save", "load/save", "effect", "music", "movie", "mode", "mono", "stereo", "surround", "", "page:",
    "difficulty", "demo play", "play game", "main menu", "effect", "music", "load data", "save data",
    // 59: the memory card
    "Save Successful.", "Load Successful.", "accessing memory card{8MB}{for PlayStation\007$2}\nin MEMORY CARD slot 1",
    "Please do not remove\n memory card{8MB}{for PlayStation\007$2},\n reset, or switch off console.",
    "Saving game data requires{140}kb, save?", "No memory card{8MB}{for PlayStation\007$2}\n in MEMORY CARD slot 1.",
    "x-men next dimension game data retrieved.", "Memory card{8MB}{for PlayStation\007$2} \nin MEMORY CARD slot 1 is unformatted.",
    "MEMORY CARD changed in MEMORY CARD slot 1.", "MEMORY CARD is removed\n from MEMORY CARD slot 1.",
    "Format failed. Please check \nmemory card {8MB}{for PlayStation\007$2} and try again.", "bad MEMORY CARD in MEMORY CARD slot 1.",
    "Caution. If you wish to save your game data, insert a memory\ncard{8MB}{for PlayStation\007$2} with at least{140}KB of free space or\npress x or start to continue without saving.",
    "No {x-men next dimension}\n save data present on \nmemory card{8MB}{for PlayStation\007$2}\n in MEMORY CARD slot 1",
    "Load failed.\nCheck \nmemory card{8MB}{for PlayStation\007$2}\nin MEMORY CARD slot 1\n and please try again.",
    "MEMORY CARD{8MB}{for PlayStation\007$2}\nIS NOT INSERTED INTO MEMORY CARD SLOT 1.",
    "Save failed.\n Check memory card{8MB}{for PlayStation\007$2}\nin MEMORY CARD slot 1\n and please try again.",
    "Memory card {8MB}{for PlayStation\007$2} \nin MEMORY CARD slot 1 \nis unformatted.Format \nmemory card {8MB}{for PlayStation\007$2} ?",
    "yes", "no", "x-men next dimension game data found.",
    "Overwrite game data on\nmemory card{8MB}{for PlayStation\007$2}\nin MEMORY CARD slot 1?", "press the \007\001 button  to continue...",
    "Insufficient space on\n memory card {8MB}{for PlayStation\007$2}.\n Insert a memorycard{8MB}{for PlayStation\007$2}\n with at least {140}KB of free space, or create some\nspace using the console's internal browser.",
    "Memory card{8MB}{for PlayStation\007$2} \n is not inserted into\n MEMORY CARD slot 1.",
    "At least 140KB is needed to save\nthis game data. Do you want to start?", "Memory Card Utility", "Format Memory Card",
    "Unformat Memory Card", "Dir Files In Memory Card",
    // 89: the controller menu
    "current set", "edit", "vibration", "exit",
    // 93: what a button can do, for key_setting_menu
    " punch1", " punch2", " throw", " kick1", " kick2", "counter", "meter trans", "8-way walk",
    // 101
    "?", "action", "button ",
    // 104: the fighters, in the order of gsCharInfo
    "cyclops", "wolverine", "gambit", "storm", "beast", "phoenix", "toad", "mystique", "sabretooth", "magneto", "nightcrawler", "rogue",
    "forge", "juggernaut", "psylocke", "havok", "lady deathstrike", "betsy", "bishop", "dark phoenix", "sentinel a", "sentinel b", "bastion",
    "blob", "pyro",
    // 129
    "random select", "secret character 1", "secret character 2", "secret character 3", "secret character 4", "player", "waiting for", "health",
    "key config", "stage", "roundtime", "rounds", "speed", "easy", "medium", "expert",
    // 145: choices of the versus menu
    "50 %", "75 %", "100 %", "125 %", "150 %", "default", "preset2", "preset3", "preset4", "custom", "costume 1a", "costume 2a", "costume 3a",
    "costume 4a", "costume 1b", "costume 2b", "costume 3b", "costume 4b", "Random", "single player option", "two player options",
    // 166
    "infinite",
    // 167: films and costumes that can be won
    "marvel logo", "activision logo", "paradox logo", "intro movie", "credits", "fmv - intro", "fmv - danger room training", "fmv - the siege",
    "fmv - wounded knee", "fmv - forge's abduction", "fmv - cracking an egg part1", "fmv - cracking an egg part2", "fmv - extraction",
    "fmv - ambush", "fmv - the call", "fmv - council of war", "fmv - battle at the citadel", "fmv - bastion's escape", "fmv - phoenix rising",
    "fmv - phoenix victory", "fmv - magneto victory", "fmv - fury of dark phoenix", "fmv - juggernaut found", "arcade fmv - cyclops",
    "arcade fmv - wolverine", "arcade fmv - gambit", "arcade fmv - storm", "arcade fmv - beast", "arcade fmv - phoenix", "arcade fmv - toad",
    "arcade fmv - mystique", "arcade fmv - sabretooth", "arcade fmv - magneto", "arcade fmv - nightcrawler", "arcade fmv - rogue",
    "arcade fmv - forge", "arcade fmv - juggernaut", "arcade fmv - betsy", "arcade fmv - havok", "arcade fmv - lady deathstrike",
    "arcade fmv - psylocke", "arcade fmv - bishop", "arcade fmv - dark phoenix", "arcade fmv - sentinel a", "arcade fmv - sentinel b",
    "arcade fmv - bastion", "arcade fmv - blob", "arcade fmv - pyro", "2nd costume - cyclops", "2nd costume - wolverine",
    "2nd costume - gambit", "2nd costume - storm", "2nd costume - beast", "2nd costume - phoenix", "2nd costume - toad",
    "2nd costume - mystique", "2nd costume - sabretooth", "2nd costume - magneto", "2nd costume - nightcrawler", "2nd costume - rogue",
    "2nd costume - forge", "2nd costume - juggernaut", "2nd costume - betsy", "2nd costume - havok", "2nd costume - lady deathstrike",
    "2nd costume - psylocke", "2nd costume - bishop", "2nd costume - dark phoenix", "2nd costume - sentinel a", "2nd costume - sentinel b",
    "2nd costume - bastion", "2nd costume - blob", "2nd costume - pyro", "3rd costume - cyclops", "3rd costume - wolverine",
    "3rd costume - gambit", "3rd costume - storm", "3rd costume - beast", "3rd costume - phoenix", "3rd costume - toad",
    "3rd costume - mystique", "3rd costume - sabretooth", "3rd costume - magneto", "3rd costume - nightcrawler", "3rd costume - rogue",
    "3rd costume - forge", "3rd costume - juggernaut", "3rd costume - betsy", "3rd costume - havok", "3rd costume - lady deathstrike",
    "3rd costume - psylocke", "3rd costume - bishop", "3rd costume - dark phoenix", "3rd costume - sentinel a", "3rd costume - sentinel b",
    "3rd costume - bastion", "3rd costume - blob", "3rd costume - pyro", "4th costume - cyclops", "4th costume - wolverine",
    "4th costume - gambit", "4th costume - storm", "4th costume - beast", "4th costume - phoenix", "4th costume - toad",
    "4th costume - mystique", "4th costume - sabretooth", "4th costume - magneto", "4th costume - nightcrawler", "4th costume - rogue",
    "4th costume - forge", "4th costume - juggernaut", "4th costume - betsy", "4th costume - havok", "4th costume - lady deathstrike",
    "4th costume - psylocke", "4th costume - bishop", "4th costume - dark phoenix", "4th costume - sentinel a", "4th costume - sentinel b",
    "4th costume - bastion", "4th costume - blob", "4th costume - pyro",
    // 290: how they are won
    "is locked in game.", "win 2nd match in \nstory mode to unlock.", "win 2nd match in \nstory mode to unlock.",
    "win 5th match in \nstory mode to unlock.", "win 8th match in \nstory mode to unlock.", "win 9th match in \nstory mode to unlock.",
    "win 10th match in \nstory mode to unlock.", "win 11th match in \nstory mode to unlock.", "win 12th match in \nstory mode to unlock.",
    "win 13th match in \nstory mode to unlock.", "win 14th match in \nstory mode to unlock.", "win 19th match in \nstory mode to unlock.",
    "win 22th match in \nstory mode to unlock.", "win 23th match in \nstory mode to unlock.", "win 24th match in \nstory mode to unlock.",
    "finish story mode to unlock.", "finish story mode to unlock.", "finish story mode to unlock.",
    "beat arcade mode with \ncyclops to unlock.", "beat arcade mode with \nwolverine to unlock.", "beat arcade mode with \ngambit to unlock.",
    "beat arcade mode with \nstorm to unlock.", "beat arcade mode with \nbeast to unlock.", "beat arcade mode with \nphoenix to unlock.",
    "beat arcade mode with \ntoad to unlock.", "beat arcade mode with \nmystique to unlock.", "beat arcade mode with \nsabretooth to unlock.",
    "beat arcade mode with \nmagneto to unlock.", "beat arcade mode with \nnightcrawler to unlock.", "beat arcade mode with \nrogue to unlock.",
    "beat arcade mode with \nforge to unlock.", "beat arcade mode with \njuggernaut to unlock.", "beat arcade mode with \nbetsy to unlock.",
    "beat arcade mode with \nhavok to unlock.", "beat arcade mode with \nlady deathstrike to unlock.",
    "beat arcade mode with \npsylocke to unlock.", "beat arcade mode with \nbishop to unlock.",
    "beat arcade mode with \ndark phoenix to unlock.", "beat arcade mode with \nsentinel a to unlock.",
    "beat arcade mode with \nsentinel b to unlock.", "beat arcade mode with \nbastion to unlock.", "beat arcade mode with \nblob to unlock.",
    "beat arcade mode with \npyro to unlock.", "finish story mode and win to unlock", "finish story mode and win to unlock",
    "finish story mode and win to unlock", "finish story mode and win to unlock", "finish story mode and win to unlock",
    "finish story mode and win to unlock", "finish story mode and win to unlock", "finish story mode and win to unlock",
    "finish story mode and win to unlock", "finish story mode and win to unlock", "finish story mode and win to unlock",
    "finish story mode and win to unlock", "finish story mode and win to unlock", "finish story mode and win to unlock",
    "finish story mode and win to unlock", "finish story mode and win to unlock", "finish story mode and win to unlock",
    "finish story mode and win to unlock", "finish story mode and win to unlock", "finish story mode and win to unlock",
    "finish story mode and win to unlock", "finish story mode and win to unlock", "finish story mode and win to unlock",
    "finish story mode and win to unlock", "finish story mode and win to unlock",
    "beat arcade mode on the expert level\nwith cyclops to unlock.", "beat arcade mode on the expert level\nwith wolverine to unlock.",
    "beat arcade mode on the expert level\nwith gambit to unlock.", "beat arcade mode on the expert level\nwith storm to unlock.",
    "beat arcade mode on the expert level\nwith beast to unlock.", "beat arcade mode on the expert level\nwith phoenix to unlock.",
    "beat arcade mode on the expert level\nwith toad to unlock.", "beat arcade mode on the expert level\nwith mystique to unlock.",
    "beat arcade mode on the expert level\nwith sabretooth to unlock.", "beat arcade mode on the expert level\nwith magneto to unlock.",
    "beat arcade mode on the expert level\nwith nightcrawler to unlock.", "beat arcade mode on the expert level\nwith rogue to unlock.",
    "beat arcade mode on the expert level\nwith forge to unlock.", "beat arcade mode on the expert level\nwith juggernaut to unlock.",
    "beat arcade mode on the expert level\nwith betsy to unlock.", "beat arcade mode on the expert level\nwith havok to unlock.",
    "beat arcade mode on the expert level\nwith ladydeathstrike to unlock.", "beat arcade mode on the expert level\nwith psylocke to unlock.",
    "beat arcade mode on the expert level\nwith bishop to unlock.", "beat arcade mode on the expert level\nwith dphoenix to unlock.",
    "beat arcade mode on the expert level\nwith sentina to unlock.", "beat arcade mode on the expert level\nwith sentinb to unlock.",
    "beat arcade mode on the expert level\nwith bastion to unlock.", "beat arcade mode on the expert level\nwith blob to unlock.",
    "beat arcade mode on the expert level\nwith pyro to unlock.", "30 wins in survival mode with\n cyclops to unlock.",
    "30 wins in survival mode with\n wolverine to unlock.", "30 wins in survival mode with\n gambit to unlock.",
    "30 wins in survival mode with\n storm to unlock.", "30 wins in survival mode with\n beast to unlock.",
    "30 wins in survival mode with\n phoenix to unlock.", "30 wins in survival mode with\n toad to unlock.",
    "30 wins in survival mode with\n mystique to unlock.", "30 wins in survival mode with\n sabretooth to unlock.",
    "30 wins in survival mode with\n magneto to unlock.", "30 wins in survival mode with\n nightcrawler to unlock.",
    "30 wins in survival mode with\n rogue to unlock.", "30 wins in survival mode with\n forge to unlock.",
    "30 wins in survival mode with\n juggernaut to unlock.", "30 wins in survival mode with\n betsy to unlock.",
    "30 wins in survival mode with\n havok to unlock.", "30 wins in survival mode with\n ladydeathstrike to unlock.",
    "30 wins in survival mode with\n psylocke to unlock.", "30 wins in survival mode with\n bishop to unlock.",
    "30 wins in survival mode with\n dphoenix to unlock.", "30 wins in survival mode with\n sentina to unlock.",
    "30 wins in survival mode with\n sentinb to unlock.", "30 wins in survival mode with\n bastion to unlock.",
    "30 wins in survival mode with\n blob to unlock.", "30 wins in survival mode with\n pyro to unlock.",
    "beat arcade mode with\ncyclops to unlock.", "beat match 20 in \nsurvival mode to unlock.", "beat arcade mode with\ngambit to unlock.",
    "beat arcade mode with\nsecret character 3 to unlock.", "beat arcade mode with\nbetsy to unlock.",
    "beat story mode and \nget the 2nd ending to unlock.", "beat story mode and \nget the 1st ending to unlock.",
    "beat arcade mode with\ndark phoenix at all levels to unlock.", "beat story mode with \nany ending to unlock.",
    "beat story mode with \nany ending to unlock.", "finish story mode \nand win to unlock.",
    "win 40 matches in\nsurvival mode with pyro to unlock.", "win 40 matches in\nsurvival mode with pyro to unlock.",
    "win 40 matches in\nsurvival mode with pyro to unlock.",
    // 422: the game options
    "off", "on", "easy", "medium", "hard", "very hard",
    // 428: the signs of the buttons
    "\007\003", "\007\004", "\007\001", "\007\002", "\007\005", "\007\006", "\007\007", "\007\010",
    // 436
    "speed", "strength", "range", "healing", "\007\022\007\023",
    // 441: the help at the foot of the screen, S_Menu::help_info_id
    "next page \007\004 back", "locked", "\007\020\007\021 move \007\001 accept",
    "\007\022\007\023\007\020\007\021 select \007\001 accept \007\004 back", "\007\020\007\021 select \007\001 accept \007\004 back  ",
    "\007\020\007\021 select \007\022\007\023 change \007\001 accept  \007\004 back ", "\007\022\007\023 next page \007\004 back     ",
    "\007\022\007\023\007\020\007\021 move \007\001 accept \007\004 back  ",
    "\007\022\007\023\007\020\007\021 select \007\001 accept \007\004 back  ", "press the \007\001 button to continue ",
    "press the \007\001 button to confirm ", "                -  continue              ",
    "\007\020\007\021 select \007\001 accept \007\004 back", "\007\022\007\023\007\020\007\021 select \007\001 accept \007\004 back",
    // 455: the arenas
    "sentinel\ninvasion", "savage\nlands", "x-mansion", "danger\nroom", "asteroid m", "morlock\ntunnels", "magneto's\ncitadel", "Tomb", "bar",
    // 464: their parts
    "random", "construction\nsite", "streets", "lower roof", "cliffs", "lagoon", "hallway\nsitting room", "garden", "hangar",
    "practice\nsection", "coliseum", "war zone", "control\nroom", "generator\nroom", "generator\nroom", "subway\nstation", "sewers",
    "throne room", "lava pits", "treasure\nroom", "catacombs", "crypt", "alley", "bar", "restaurant",
    // 489: other messages
    "no controllers connected", "need two controllers", "controller 1 unplugged", "controller 2 unplugged", "locked in demo",
    " \007\022\007\023    select \007\001 accept ", "processing...", "not available in demo", "locked",
    // 498: what was unlocked, and what it can name
    "Congratulations. You have unlocked:", "Please remember to save your game.", "Magneto's Citadel",
    "a second set of costumes for 24 characters", "a third set of costumes for", "a fourth set of costumes for", "character", "characters",
    "you can select it through the corresponding menu.",
    // 507: the controllers and the pause
    "no controllers have been connected to PlayStation\007$2.", "The controller in controller port 1 has been removed.",
    "The controller in controller port 2 has been removed.", "Please reinsert the controller to continue.", "paused",
    "press start or \007\001 button to_continue", "save game ...", "L1", "L2", "R1", "R2", "press start\n    to join", "exit story game?"
};

int G_err_msg_id = 0;               // the text that PrintErrMsg shows
int G_lit_help_info_f = 0;          // it is to be shown in place of the help. frontend clears this in every frame
bool g_bNormalAnimSprites = true;   // false while a menu goes out

// The order is that of menu_id
S_Menu *menu_addr[20] = {
    &title_menu, &main_menu, &stor_menu, &arcade_menu, &vers_menu, &surv_menu, &acad_menu, &opt_menu, &audio_menu,
    &scr_adj_menu, &ccfg_menu, &records_menu, &surv_result_menu, &mc_menu, &game_option_menu, &acad_mode_menu,
    &arena_menu, NULL, NULL, NULL
};


// Where the costume of each player stands. Only the place of the text is used
S_Option_Menu_Pos option_menu_pos[2] = {
    { 60, 170, 60, 12, 140, 170, 100, 12 },
    { 460, 170, 60, 12, 500, 170, 100, 12 }
};

// The costumes of draw_option_menu, by S_OutfitMenu::select: "costume 1a".."costume 4a", "costume 1b".."costume 4b", "Random"
int opt_disp_name[9] = { 155, 156, 157, 158, 159, 160, 161, 162, 163 };

// Nothing uses these two tables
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
int key_def_text[8] = { 93, 94, 95, 96, 97, 98, 99, 100 };

int flash_counter = 0;              // counts the frames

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

Draws one frame of a menu: the sprites, the meshes, and the texts on top as soon as the meshes have come in, with the costume of a player who is
choosing one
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

        for (int i = 0; i < MAX_PLAYERS; i++)
        {
            if (g_sVersOptionInfo.iActiveOptionMenu_f[i])
            {
                draw_option_menu(pmm, 0, i);
            }
        }
    }

    tgtEnd_Draw();
}

/*
================
func_001D28E0

Draws one frame of a menu like Draw_Front, but the sprites stay as they are: they aren't brought up to date, and an animated one keeps its texture.
func_001E44C8 calls it while the menu is still
================
*/
void func_001D28E0(S_Menu *pmm)
{
    bool bUpLoadBgTex;                          // our name
    GS_Object_Type *object_p;                   // our name

    flash_counter++;
    if (flash_counter < 0)
    {
        flash_counter = 0;
    }

    tgtStart_Draw();

    tgtInitTextureLoad(VRAM7_MEM);

    bUpLoadBgTex = false;

    for (int i = 0; i < g_nTotalSprites; i++)
    {
        object_p = feSprites[i];

        if (object_p->hidden_f)
        {
            continue;
        }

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

        if (pmm != &title_menu)
        {
            PrintHelpInfo(pmm);
        }

        for (int i = 0; i < MAX_PLAYERS; i++)
        {
            if (g_sVersOptionInfo.iActiveOptionMenu_f[i])
            {
                draw_option_menu(pmm, 0, i);
            }
        }
    }

    tgtEnd_Draw();
}

/*
================
PrintMenuTitle

Writes the title of a menu in the middle of its place, narrower when it doesn't fit. The story menu writes its own
================
*/
void PrintMenuTitle(S_Menu *pmm)
{
    int sx;
    int sy;
    char *str_p;
    int len;
    float fXScale = 1.0f;

    if (pmm == &stor_menu)
    {
        return;
    }

    if (pmm->caption != -1)
    {
        sx = pmm->cx;
        sy = pmm->cy + 4;
        str_p = fe_text[pmm->caption];
        len = GetPixelLengthLarge(str_p);

        if (G_Pal_Flag)
        {
            if (pmm == &vers_menu || pmm == &arcade_menu || pmm == &surv_menu || pmm == &acad_menu || pmm == &arena_menu)
            {
                sy -= 12;
            }
        }

        if (pmm->menuRect.w < len)
        {
            fXScale = (float) pmm->menuRect.w / len;
        }

        int color = 128;                        // our name

        if (g_bDimMenu)
        {
            color = 48;
        }

        PrintStringCenteredScaled(sx, sy, color, 1, str_p, fXScale, 1.0f);
    }
}

/*
================
draw_menutext

Writes the lines of a menu, each as narrow as it needs, and the chosen one in another colour and higher. While a message stands in front of the menu
they are dark. scroll_item and pad aren't used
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

        fXScale = 1.0f;

        if (pmm->menuRect.w)
        {
            fNewXScale = CalTextScaleX(str_p, 1, pmm->menuRect.w);

            if (fNewXScale < fXScale)
            {
                fXScale = fNewXScale;
            }
        }

        if (g_UnLockDlg.iDrawDlg_f == 1 || g_bDimMenu)
        {
            PrintStringCenteredScaled(x0, top, 48, font_f, str_p, fXScale, 1.0f);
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

Writes the names of the fighters that have been chosen. A player who isn't in yet, but has a controller, is asked to press start. The arcade menu
uses this, too
================
*/
void draw_stor_menu(S_Menu *pmm)
{
    int i;
    int color = 128;                            // our name
    char *pStr;                                 // our name
    static int start_pos[4] = { 60, 170, 400, 170 };    // our name
    int x;                                      // our name
    int y;                                      // our name

    if (g_bDimMenu)
    {
        color = 48;
    }

    pStr = fe_text[163];                        // "Random"
    PrintStringCentered(324, 168, color, 0, pStr);

    for (i = 0; i < 2; i++)
    {
        if (g_sVersOptionInfo.iActiveOptionMenu_f[i])
        {
            continue;
        }

        if (selected[i] == 2)
        {
            prnt_char_name(pmm, i);
        }
        else if (!IsJoypadDisconnected(i))
        {
            int r = FlashColor(64, 4);          // our name
            int g = r;                          // our name
            int b = 16;                         // our name

            r &= 0xFF;
            g &= 0xFF;
            b &= 0xFF;

            int flash_color = (r << 16) | (g << 8) | b; // our name

            if (g_bDimMenu)
            {
                flash_color = 0x404010;
            }

            x = start_pos[i * 2];
            y = start_pos[i * 2 + 1];

            char *pStartStr = fe_text[518];     // our name; "press start\n    to join"
            float fXScale = CalTextScaleX(pStartStr, 1, 360);   // our name

            PrintStringScaled(x, y, -flash_color, 1, pStartStr, fXScale, 1.0f);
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
    int color = -0x10FF10;                      // our name
    int len;                                    // only set
    char *pStr;                                 // our name
    int flash_color;

    if (g_bDimMenu)
    {
        color = -0x104010;
    }

    sprintf(text_buf, "%d : %d", gWins[0], gWins[1]);
    len = GetPixelLength(text_buf);

    if (G_Pal_Flag)
    {
        PrintStringCenteredScaled(320, 382, color, 1, text_buf, 1.3f, 2.0f);
    }
    else
    {
        PrintStringCenteredScaled(320, 350, color, 1, text_buf, 1.3f, 2.0f);
    }

    color = 128;

    if (g_bDimMenu)
    {
        color = 48;
    }

    pStr = fe_text[163];                        // "Random"
    PrintStringCentered(324, 168, color, 0, pStr);

    flash_color = FlashColor(64, 4);

    if (g_bDimMenu)
    {
        flash_color = 48;
    }

    for (i = 0; i < 2; i++)
    {
        if (G_start[i] == 1)
        {
            x = msg_pos[i * 2];
            y = msg_pos[i * 2 + 1];

            PrintStringCentered(x, y, flash_color, 0, fe_text[135]);    // "waiting for"

            y += 12;
            sprintf(text_buf, "%s %d", fe_text[134], (i + 1) % 2 + 1);  // "player"
            PrintStringCentered(x, y, flash_color, 0, text_buf);
        }
        else
        {
            if (!g_sVersOptionInfo.iActiveOptionMenu_f[i])
            {
                prnt_char_name(pmm, i);
            }
        }
    }
}

/*
================
draw_acad_menu

Writes the names of the fighters: the chosen ones, and both while the opponent is being chosen. One whose costume is being chosen has none
================
*/
void draw_acad_menu(S_Menu *pmm)
{
    int i;
    int color = 128;                            // our name

    if (g_bDimMenu)
    {
        color = 48;
    }

    char *pStr = fe_text[163];                  // our name; "Random"
    PrintStringCentered(324, 168, color, 0, pStr);

    for (i = 0; i < 2; i++)
    {
        if (g_sVersOptionInfo.iActiveOptionMenu_f[i])
        {
            continue;
        }

        if (selected[i] == 2 || g_bSelectOpp)
        {
            prnt_char_name(pmm, i);
        }
    }
}

/*
================
draw_surv_menu

Writes the name of the chosen fighter and the most wins with this one
================
*/
void draw_surv_menu(S_Menu *pmm)
{
    int i;
    char msg[10];
    int color = 128;                            // our name

    if (g_bDimMenu)
    {
        color = 48;
    }

    char *pStr = fe_text[163];                  // our name; "Random"
    PrintStringCentered(324, 168, color, 0, pStr);

    color = -0x108010;

    if (g_bDimMenu)
    {
        color = -0x104010;
    }

    for (i = 0; i < 2; i++)
    {
        if (selected[i] == 2)
        {
            int iChar = pmm->psCharInfo[pmm->char_sel[i]].char_idx; // our name

            if (iChar != -1)
            {
                int y = 358;                    // our name

                if (G_Pal_Flag)
                {
                    y += 32;
                }

                sprintf(msg, "WINS:%d", params2.survival_wins[iChar]);

                PrintStringCenteredScaled(320, y, color, 1, msg, 1.0f, 1.5f);
            }

            if (g_sVersOptionInfo.iActiveOptionMenu_f[i])
            {
                continue;
            }

            prnt_char_name(pmm, i);
        }
    }
}

/*
================
draw_arena_menu

Writes the names of the arena on the left and of its part on the right, and says when it is locked
================
*/
void draw_arena_menu(S_Menu *pmm)
{
    char *pStr;
    char strBuf[64];                            // our name
    int y = 170;
    int iSel = pmm->sel;
    int flash_color = FlashColor(64, 4);
    int color = 128;                            // our name
    int text_id;
    float fXScale;                              // our name

    if (g_bDimMenu)
    {
        color = 48;
    }

    pStr = fe_text[163];                        // "Random"
    PrintStringCentered(324, 168, color, 0, pStr);

    if (g_stArenaInfo.iCurrArena == FIRST_ARENA - 1)
    {
        return;
    }

    text_id = pmm->menutext[g_stArenaInfo.iCurrArena - FIRST_ARENA];
    pStr = fe_text[text_id];
    fXScale = CalTextScaleX(pStr, 1, 320);
    PrintStringCenteredScaled(160, y, color, 1, pStr, fXScale, 1.0f);

    if (!IsArenaLocked(pmm->sel))
    {
        flash_color = 128;
    }

    text_id = g_SubArenaName[iSel];
    strcpy(strBuf, fe_text[text_id]);
    fXScale = 1.0f;

    if (pmm->sel == 0)
    {
        fXScale = 0.85f;
    }

    if (g_bDimMenu)
    {
        flash_color = 48;
    }

    PrintStringCenteredScaled(480, y, flash_color, 1, strBuf, fXScale, 1.0f);

    if (IsArenaLocked(pmm->sel))
    {
        y += 14;

        pStr = fe_text[497];                    // "locked"
        fXScale = CalTextScaleX(pStr, 1, 160);
        PrintStringCenteredScaled(480, y, flash_color, 1, pStr, fXScale, 1.0f);
    }
}

/*
================
draw_audio_menu

Writes the lines of the audio menu and the mode behind the last one, with arrows at the one that can be changed. UpdateVolMeter takes care of the bars
================
*/
void draw_audio_menu(S_Menu *pmm)
{
    int j;
    int x;
    int y;
    char *str_p;
    char *str_p1;
    int len;
    static int audio_mode_text_idx[3] = { 46, 47, 48 }; // "mono", "stereo", "surround"
    int idx;
    int x1;
    int flash_color;
    int color = 64;                             // our name
    int arrow_color = -0x808010;                // our name

    x = pmm->cx;
    y = pmm->cy;

    x1 = x + 30;
    idx = audio_mode_text_idx[g_sAudioSettingInfo.iSoundType];
    str_p1 = fe_text[idx];

    flash_color = FlashColor(64, 4);

    if (g_bDimMenu)
    {
        flash_color = 48;
        arrow_color = -0x404010;
        color = 48;
    }

    for (j = 0; pmm->stn > j; j++)
    {
        x = pmm->static_text[j].stx;
        y = pmm->static_text[j].sty;

        str_p = fe_text[pmm->static_text[j].text];

        if (g_sAudioSettingInfo.iCurrSetting == j)
        {
            PrintString(x, y, flash_color, 1, str_p);

            if (j == pmm->stn - 1)
            {
                PrintStringCentered(x1, y, flash_color, 1, str_p1);
            }

            if (j < pmm->stn - 1)
            {
                PrintString(x - 18, y, arrow_color, 1, "\007\022");
                len = GetPixelLengthLarge(str_p);
                PrintString(x + len, y, arrow_color, 1, "\007\023");
            }
            else
            {
                len = GetPixelLengthLarge(str_p1);
                len /= 2;
                PrintStringCentered(x1 - len - 10, y, arrow_color, 1, "\007\022");
                PrintStringCentered(x1 + len + 10, y, arrow_color, 1, "\007\023");
            }
        }
        else
        {
            PrintString(x, y, color, 1, str_p);

            if (j == pmm->stn - 1)
            {
                PrintStringCentered(x1, y, color, 1, str_p1);
            }
        }
    }
}

/*
================
draw_game_option_menu

Writes the three lines of the game options with their values, and the menu's other texts
================
*/
void draw_game_option_menu(S_Menu *pmm)
{
    int j;
    int x0;
    int x1;
    int top;
    int height;
    char *str_p0;
    char *str_p1;
    int sel;
    int pixel_len;
    int text_color;
    int title_color = 128;                      // our name
    int option_color;
    char str_buf[32];
    static int diff_level[3] = { 142, 143, 144 };   // "easy", "medium", "expert"
    static int on_off[2] = { 422, 423 };        // "off", "on"; nothing reads it

    x0 = pmm->x0;
    top = pmm->y0;
    height = pmm->dy;

    x1 = x0 + 180;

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
            sprintf(str_buf, "%d", g_sGameOption.iRounds);
            str_p1 = str_buf;
            break;
        case 2:
            switch (g_sGameOption.iRoundTime)
            {
            case 0:
                sprintf(str_buf, "%d", 30);
                break;
            case 1:
                sprintf(str_buf, "%d", 60);
                break;
            case 2:
                sprintf(str_buf, "%d", 99);
                break;
            case 3:
                sprintf(str_buf, "%s", fe_text[166]);   // "infinite"
                break;
            }

            str_p1 = str_buf;
            break;
        }

        pixel_len = GetPixelLengthLarge(str_p1);

        if (g_bDimMenu)
        {
            text_color = -0x404010;
            option_color = 48;
            title_color = 48;
        }
        else if (j == pmm->sel)
        {
            text_color = -0x808010;
            option_color = 128;

            PrintString(x1 - 20, top, text_color, 1, "\007\022");
            PrintString(x1 + pixel_len, top, text_color, 1, "\007\023");
        }
        else
        {
            text_color = 64;
            option_color = 64;
        }

        PrintString(x0, top, text_color, 1, str_p0);
        PrintString(x1, top, option_color, 1, str_p1);

        // a wider gap behind the first line
        if (j == 0)
        {
            top += height + 2;
        }

        top += height + 2;
    }

    for (j = 0; pmm->stn > j; j++)
    {
        int x = pmm->static_text[j].stx;        // our name
        int y = pmm->static_text[j].sty;        // our name

        str_p0 = fe_text[pmm->static_text[j].text];
        PrintString(x, y, title_color, 1, str_p0);
    }
}

/*
================
draw_option_menu

Writes the costume that a player is choosing, between two arrows. pmm and font_f aren't used
================
*/
void draw_option_menu(S_Menu *pmm, int font_f, int pad)
{
    int x0;
    int x1;
    int y;                                      // our name
    int idx;
    char *str_ptr;
    int len;
    int odd;

    x0 = option_menu_pos[pad].item_x;
    x1 = x0 + 14;
    y = option_menu_pos[pad].item_y;
    idx = g_sOutfitMenu[pad].select;
    str_ptr = fe_text[opt_disp_name[idx]];
    len = GetPixelLength(str_ptr);
    odd = flash_counter & 0x3F;

    if (g_bDimMenu)
    {
        PrintString(x0, y, -0x404010, 0, "\007\022");
        PrintString(x1, y, 48, 0, str_ptr);
        PrintString(x1 + len + 2, y, -0x404010, 0, "\007\023");
        return;
    }

    if (odd)
    {
        PrintString(x0, y, -0x808010, 0, "\007\022");
        PrintString(x1, y, odd + 0x404040, 0, str_ptr);
        PrintString(x1 + len + 2, y, -0x808010, 0, "\007\023");
    }
    else
    {
        PrintString(x0, y, -0x808010, 0, "\007\022");
        PrintString(x1, y, 0x404040, 0, str_ptr);
        PrintString(x1 + len + 2, y, -0x808010, 0, "\007\023");
    }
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

    if (g_bDimMenu)
    {
        flash_color = 48;
    }

    if (G_Pal_Flag)
    {
        sy += 32;
    }

    PrintStringCenteredScaled(sx, sy, flash_color, 1, str_p, 1.25f, 1.25f);
}

// Nothing reads these
static short key_name[8] = { SCE_PADL2, SCE_PADL1, SCE_PADR2, SCE_PADR1, SCE_PADRleft, SCE_PADRup, SCE_PADRdown, SCE_PADRright };

/*
================
draw_ccfg_menu

Writes the controller menu of both players on a dark box: the lines, and below them what each button does. The menu of the pause uses this, too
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
    int x_offset = 256;
    int text_idx = 0;                           // nothing reads it
    int len = 0;
    static int cfgset_name[5] = { 150, 151, 152, 153, 154 };    // "default", "preset2".."preset4", "custom"
    int sel_color = -0x808010;                  // our name
    int text_color = -0x404010;                 // our name
    int color = 64;                             // our name
    int option_color = 128;                     // our name

    if (g_bDimMenu)
    {
        sel_color = -0x404010;
        text_color = -0x404010;
        color = 48;
        option_color = 48;
    }

    for (j = 0; pmm->stn > j; j++)
    {
        x = pmm->static_text[j].stx;
        y = pmm->static_text[j].sty;
        str_p = fe_text[pmm->static_text[j].text];
        PrintString(x, y, color, 0, str_p);
    }

    for (j = 0; j < 2; j++)
    {
        if (g_sCtrlConfig.iVibration[j] == 1)
        {
            str_p0[j] = fe_text[423];   // "on"
        }
        else
        {
            str_p0[j] = fe_text[422];   // "off"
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
        x1 = x0 + 130;

        for (j = 0; pmm->count > j; j++)
        {
            str_p = fe_text[pmm->menutext[j]];

            if (j == g_sCtrlConfig.iCtrlCfgSel[i])
            {
                PrintString(x0, top, sel_color, 0, str_p);

                if (j == 1)
                {
                    PrintString(x1, top, option_color, 0, fe_text[154]);    // "custom"
                }
                else
                {
                    int x2 = x1;                // our name
                    char *pStr = NULL;          // our name

                    if (j == 2)
                    {
                        pStr = str_p0[i];
                    }
                    else if (j == 0)
                    {
                        pStr = fe_text[cfgset_name[g_sCtrlConfig.iCurrCfgSet[i]]];
                    }

                    PrintString(x2, top, sel_color, 0, "\007\022");
                    len = GetPixelLength("\007\022");
                    x2 += len + 2;
                    PrintString(x2, top, option_color, 0, pStr);
                    len = GetPixelLength(pStr);
                    x2 += len + 2;
                    PrintString(x2, top, sel_color, 0, "\007\023");
                }
            }
            else
            {
                PrintString(x0, top, text_color, 0, str_p);

                if (j == 2)
                {
                    PrintString(x1, top, color, 0, str_p0[i]);
                }
                else if (j == 0)
                {
                    PrintString(x1, top, color, 0, fe_text[cfgset_name[g_sCtrlConfig.iCurrCfgSet[i]]]);
                }
                else if (j == 1)
                {
                    PrintString(x1, top, color, 0, fe_text[154]);   // "custom"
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

    // the box behind the lines
    x1 = pmm->x0 - 325;
    int x2 = -x1;                               // our name
    int y1 = (pmm->y0 - 250) / 2;               // our name
    int y2 = (top - 240) / 2;                   // our name

    int r = 16;                                 // our name
    int g = 16;                                 // our name
    int b = 16;                                 // our name
    int a = 64;                                 // our name

    if (!g_bDimMenu)
    {
        if (G_Pal_Flag)
        {
            y1 -= 8;
            y2 -= 8;
        }

        Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
    }
}

/*
================
draw_key_setting_menu

Writes what each button does on a dark box, while a player is changing it. The button of the chosen line pulses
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
    int flash_color;                            // our name
    char *str_ptr;
    char *str_p;
    // What stands for no button, square, circle, triangle, cross, L1, L2, R1 and R2
    static char *key_text[9] = {
        "?", "\007\003", "\007\002", "\007\004", "\007\001", fe_text[514], fe_text[515], fe_text[516], fe_text[517]
    };

    int title_color = -0x808010;                // our name
    int text_color = -0x404010;                 // our name; never read
    int color = 64;                             // our name
    int option_color = 128;                     // our name

    if (g_bDimMenu)
    {
        title_color = -0x404010;
        text_color = -0x404010;
        color = 48;
        option_color = 48;
    }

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

    PrintString(x0, top, title_color, font_f, fe_text[102]);  // "action"
    PrintString(x1, top, title_color, font_f, fe_text[103]);  // "button "

    x1 += 12;
    top += height * 2 + 2;

    float len;                                  // our name
    float maxlen = 0.0f;                        // our name

    for (i = j = 0; j < 8; j++)
    {
        str_ptr = key_text[idx[j]];
        str_p = fe_text[pmm->menutext[j]];

        len = GetPixelLength(str_p);

        if (maxlen < len)
        {
            maxlen = len;
        }

        if (j == g_sCtrlConfig.iKeySettingSel[pad])
        {
            PrintString(x0, top, option_color, font_f, str_p);

            odd = flash_counter % 63;

            if (g_bDimMenu)
            {
                odd = 0;
            }

            if (odd)
            {
                flash_color = color + (odd << 2);
                PrintString(x1, top, flash_color, font_f, str_ptr);
            }
            else
            {
                PrintString(x1, top, color, font_f, str_ptr);
            }
        }
        else
        {
            PrintString(x0, top, color, font_f, str_p);
            PrintString(x1, top, color, font_f, str_ptr);
        }

        top += height + 2;
    }

    maxlen += 30.0f;

    // the box behind the lines
    x1 = x0 - 325;
    int x2 = (int) maxlen + x0 - 310;           // our name
    int y1 = (pmm->y0 - 250) / 2;               // our name
    int y2 = (top - 230) / 2;                   // our name

    int r = 16;                                 // our name
    int g = 16;                                 // our name
    int b = 16;                                 // our name
    int a = 64;                                 // our name

    if (!g_bDimMenu)
    {
        if (G_Pal_Flag)
        {
            y1 -= 8;
            y2 -= 8;
        }

        Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
    }
}

/*
================
draw_key_preset_menu

Writes what each button does in the chosen setting, one of the four presets or the player's own, on a dark box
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
    // What stands for no button, square, circle, triangle, cross, L1, L2, R1 and R2
    static char *key_text[9] = {
        "?", "\007\003", "\007\002", "\007\004", "\007\001", fe_text[514], fe_text[515], fe_text[516], fe_text[517]
    };
    JOYPADDEF *joypaddef_p;
    int temp_KeyDef[8];

    int title_color = -0x808010;                // our name
    int text_color = -0x404010;                 // our name; never read
    int color = 64;                             // our name; never read
    int option_color = 128;                     // our name

    if (g_bDimMenu)
    {
        title_color = -0x404010;
        text_color = -0x404010;
        color = 48;
        option_color = 48;
    }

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
    temp_KeyDef[2] = joypaddef_p->kick1;
    temp_KeyDef[3] = joypaddef_p->kick2;
    temp_KeyDef[4] = joypaddef_p->b_throw;
    temp_KeyDef[5] = joypaddef_p->counter;
    temp_KeyDef[6] = joypaddef_p->meter_transfer;
    temp_KeyDef[7] = joypaddef_p->eight_way_walk;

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

    PrintString(x0, top, title_color, font_f, fe_text[102]);  // "action"
    PrintString(x1, top, title_color, font_f, fe_text[103]);  // "button "

    x1 += 12;
    top += height * 2 + 2;

    float len;                                  // our name
    float maxlen = 0.0f;                        // our name

    for (i = j = 0; j < 8; j++)
    {
        str_ptr = key_text[idx[j]];
        str_p = fe_text[pmm->menutext[j]];

        len = GetPixelLength(str_p);

        if (maxlen < len)
        {
            maxlen = len;
        }

        PrintString(x0, top, option_color, font_f, str_p);
        PrintString(x1, top, option_color, font_f, str_ptr);
        top += height + 2;
    }

    maxlen += 30.0f;

    // the box behind the lines
    x1 = x0 - 325;
    int x2 = (int) maxlen + x0 - 310;           // our name
    int y1 = (pmm->y0 - 250) / 2;               // our name
    int y2 = (top - 230) / 2;                   // our name

    int r = 16;                                 // our name
    int g = 16;                                 // our name
    int b = 16;                                 // our name
    int a = 64;                                 // our name

    if (!g_bDimMenu)
    {
        if (G_Pal_Flag)
        {
            y1 -= 8;
            y2 -= 8;
        }

        Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
    }
}

/*
================
func_001D5F10

Draws assets_menu: nine lines of the long list of g_Assets, the chosen one in the middle, on a dark box. While g_bAssetMsg is set, a message about the
chosen one stands in front: how it can be won, or that it is in the menus now
================
*/
void func_001D5F10(S_Menu *pmm)
{
    register const int iLines = 9;              // our name; const: the loop compares with 9 itself. register: 9 stands in one all the same
    int idx;                                    // our name
    int x;                                      // our name
    int y;                                      // our name
    int dy;                                     // our name
    char *str_p;                                // our name
    char strBuf[128];                           // our name
    float len;                                  // our name
    float maxlen = 0.0f;                        // our name
    int sel_color = -0x808010;                  // our name
    int color = 64;                             // our name

    if (g_bDimMenu || g_bAssetMsg)
    {
        sel_color = 32;
        color = 32;
    }

    x = pmm->x0 + pmm->menuRect.x;
    y = pmm->y0 + pmm->menuRect.y;
    dy = pmm->dy;

    for (int i = 0; i < iLines; i++)
    {
        idx = (pmm->sel + i + 128 - iLines / 2) % 128;
        str_p = fe_text[g_AssetName[idx]];

        len = GetPixelLength(str_p);

        if (maxlen < len)
        {
            maxlen = len;
        }

        if (idx == pmm->sel)
        {
            PrintStringCentered(x, y, sel_color, 0, str_p);
        }
        else
        {
            PrintStringCentered(x, y, color, 0, str_p);
        }

        y += dy + 2;
    }

    // the box behind the lines
    int x1 = -(int) maxlen / 2 - 5;             // our name
    int x2 = (int) maxlen + x1 + 10;            // our name
    int y1 = (pmm->y0 - 248) / 2;               // our name
    int y2 = (y - 240) / 2;                     // our name

    int r = 16;                                 // our name
    int g = 16;                                 // our name
    int b = 16;                                 // our name
    int a = 64;                                 // our name

    if (g_bAssetMsg && !g_bDimMenu)
    {
        maxlen = 0.0f;
        x = 320;
        y = 160;
        y1 = 160;

        // "Congratulations. You have unlocked:", its name, "you can select it through the corresponding menu." and
        // "press the {cross} button  to continue..."
        char *text[4] = { fe_text[498], fe_text[g_AssetName[pmm->sel]], fe_text[506], fe_text[81] };    // our name

        if (g_Assets[pmm->sel].bLocked)
        {
            text[0] = fe_text[g_AssetName[pmm->sel]];
            text[1] = fe_text[290];             // "is locked in game."
            text[2] = fe_text[g_AssetHint[pmm->sel]];
            text[3] = fe_text[81];
        }

        for (int i = 0; i < 4; i++)
        {
            strcpy(strBuf, text[i]);
            strcat(strBuf, "\n");

            char *p = strBuf;                   // our name
            char *pdest;                        // our name

            while ((pdest = strchr(p, '\n')) != NULL)
            {
                int result = pdest - p;         // our name

                p[result] = '\0';
                PrintStringCentered(320, y, 128, 0, p);

                len = GetPixelLength(p);

                if (maxlen < len)
                {
                    maxlen = len;
                }

                p = &p[result + 1];
                y += dy;
            }
        }

        // and the box behind the message
        x1 = -(int) maxlen / 2 - 5;
        x2 = (int) maxlen + x1 + 10;
        y1 = -44;
        y2 = (y - 240) / 2;
    }

    if (!g_bDimMenu || g_bAssetMsg)
    {
        if (G_Pal_Flag)
        {
            y1 -= 8;
            y2 -= 8;
        }

        Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
    }
}

/*
================
update_NFront_sprites

Brings the sprites of a menu up to date. In the main, option and memory card menus the sprite behind the chosen line turns green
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

    // BUG: the number is used before it is tested, and the test lets 520 through, which is one too many
    str_p = fe_text[G_err_msg_id];
    fXScale = CalTextScaleX(str_p, 0, 300);

    if (G_Pal_Flag)
    {
        if (pmm == &main_menu || pmm == &vers_menu || pmm == &arcade_menu || pmm == &surv_menu || pmm == &acad_menu)
        {
            y += 32;
        }
    }

    G_Text_Transparency = 0;

    if (G_err_msg_id < 0 || G_err_msg_id > 520)
    {
        printf("error msg id ( %d ) > %d\n", G_err_msg_id, 520);
        return;
    }

    TextCentered = 0;

    if (pmm == &opt_menu || pmm == &mc_menu || pmm == &ccfg_menu || pmm == &audio_menu || pmm == &key_setting_menu
            || pmm == &scr_adj_menu || pmm == &game_option_menu)
    {
        TextCentered = 1;
    }

    if (G_lit_help_info)
    {
        int color = -0x808010;                  // our name

        if (g_bDimMenu)
        {
            color = -0x404010;
        }

        if (TextCentered)
        {
            PrintStringCenteredScaled(320, y, color, 0, str_p, fXScale, 1.0f);
        }
        else
        {
            PrintStringScaled(80, y, color, 0, str_p, fXScale, 1.0f);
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
            PrintStringScaled(80, y, -0x404010, 0, str_p, fXScale, 1.0f);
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

Writes the help of a menu at the foot of the screen, or the message G_err_msg_id in its place
================
*/
void PrintHelpInfo(S_Menu *pmm)
{
    int y = 428;
    float fXScale = 1.0f;
    char *str_p;
    int TextCentered;

    TextCentered = 0;

    if (pmm->help_info_id == -1)
    {
        return;
    }

    if (G_Pal_Flag)
    {
        if (pmm == &main_menu || pmm == &arena_menu)
        {
            y += 32;
        }

        if (pmm == &vers_menu || pmm == &arcade_menu || pmm == &surv_menu || pmm == &acad_menu || pmm == &stor_menu)
        {
            y += 48;
        }
    }

    if (pmm == &opt_menu || pmm == &mc_menu || pmm == &ccfg_menu || pmm == &audio_menu || pmm == &key_setting_menu
            || pmm == &scr_adj_menu || pmm == &game_option_menu || pmm == &assets_menu || pmm == &stor_menu)
    {
        TextCentered = 1;
    }

    if (G_lit_help_info_f)
    {
        PrintErrMsg(pmm);
    }
    else
    {
        int color = 128;                        // our name

        if (g_bDimMenu)
        {
            color = 48;
        }

        str_p = fe_text[pmm->help_info_id];

        fXScale = CalTextScaleX(str_p, 0, 400);

        if (TextCentered)
        {
            if (pmm == &stor_menu)
            {
                y -= 20;
            }

            PrintStringCenteredScaled(320, y, color, 0, str_p, fXScale, 1.0f);
        }
        else
        {
            PrintStringScaled(80, y, color, 0, str_p, fXScale, 1.0f);
        }
    }

    G_Text_Transparency = 0;
}

/*
================
prnt_char_name

Writes the name of the fighter that a player has chosen, on the left for the first player and on the right for the second. The name of a locked one
pulses, or is hidden behind question marks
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
    int shadow_color = 0x101010;                // our name
    int iLocked = feIsCharLocked(pmm->char_sel[pad]);   // our name

    if (iLocked)
    {
        bFlash = true;
        flash_color = FlashColor(64, 4);
    }
    else
    {
        flash_color = 255;
    }

    if (g_bDimMenu)
    {
        flash_color = 48;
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
            if (iLocked == 2)
            {
                c_name = "???";
            }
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

        PrintStringScaled(x + 2, y + 2, -shadow_color, 1, c_name, fXScale, 1.0f);
        PrintStringScaled(x, y, flash_color, 1, c_name, fXScale, 1.0f);

        if (bFlash)
        {
            // nothing under this test in the release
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
    char strBuf[256];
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

    if (strlen(g_UnLockDlg.unLockMapMsgBuf))
    {
        strcpy(strBuf, g_UnLockDlg.unLockMapMsgBuf);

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

    if (strlen(g_UnLockDlg.unLockSkinMsgBuf))
    {
        strcpy(strBuf, g_UnLockDlg.unLockSkinMsgBuf);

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

    p = fe_text[g_UnLockDlg.CmdId];

    len = GetPixelLength(p);

    if (maxlen < len)
    {
        maxlen = len;
    }

    PrintStringCentered(x, y, 128, 0, p);

    y += dy;

    sprintf(strBuf, "%s", fe_text[81]);         // "press the {cross} button  to continue..."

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

    if (G_Pal_Flag)
    {
        y1 -= 8;
        y2 -= 8;
    }

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
}

/*
================
func_001D7628

Draws stor_menu: its title, and its lines below on a dark box, the chosen one bigger and in another colour. While a message stands in front of the
menu the lines are dark
================
*/
void func_001D7628(S_Menu *pmm)
{
    int j;                                      // our name
    int len = 0;                                // our name
    int maxlen = 0;                             // our name
    int sx = pmm->cx;                           // our name
    int sy = pmm->cy;                           // our name
    int x0;                                     // our name
    short top;                                  // our name
    short height;                               // our name
    char *str_p;                                // our name

    str_p = fe_text[pmm->caption];
    len = (int) (GetPixelLengthLarge(str_p) * 1.5f);

    if (maxlen < len)
    {
        maxlen = len;
    }

    PrintStringCenteredScaled(sx, sy, 128, 1, str_p, 1.5f, 1.5f);

    x0 = pmm->x0;
    top = pmm->y0;
    height = pmm->dy;

    for (j = 0; pmm->count > j; j++)
    {
        if (pmm->menutext[j] == -1)
        {
            continue;
        }

        str_p = fe_text[pmm->menutext[j]];
        len = (int) (GetPixelLengthLarge(str_p) * 1.5f);

        if (maxlen < len)
        {
            maxlen = len;
        }

        if (g_UnLockDlg.iDrawDlg_f == 1 || g_bDimMenu)
        {
            PrintStringCenteredScaled(x0, top, 48, 1, str_p, 1.25f, 1.25f);
            top += height + 2;
            continue;
        }

        if (j == pmm->sel)
        {
            PrintStringCenteredScaled(x0, top, -0xFFFF30, 1, str_p, 1.5f, 1.5f);
        }
        else
        {
            PrintStringCenteredScaled(x0, top, 96, 1, str_p, 1.25f, 1.25f);
        }

        top += height + 2;
    }

    int x1 = -maxlen / 2 - 10;                  // our name
    int x2 = x1 + maxlen + 20;                  // our name
    int y1 = (pmm->cy - 250) / 2;               // our name
    int y2 = (top - 236) / 2;                   // our name

    int r = 16;                                 // our name
    int g = 16;                                 // our name
    int b = 16;                                 // our name
    int a = 64;                                 // our name

    if (G_Pal_Flag)
    {
        y1 -= 8;
        y2 -= 8;
    }

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
}

/*
================
func_001D7A28

Draws the question whether to leave the story, on a dark box with "yes" and "no" below it. iYes chooses "yes"; the chosen answer flashes. Nothing
calls this function
================
*/
void func_001D7A28(int x, int y, int iYes)
{
    char *str_p = fe_text[519];                 // our name; "exit story game?"
    int dy = 30;                                // our name
    int y1 = y;                                 // our name
    int len = GetPixelLengthLarge(str_p);       // our name
    static int iFlash = 0;                      // our name

    iFlash++;

    if (iFlash >= 10)
    {
        iFlash = 0;
    }

    PrintStringCentered(x, y, 128, 1, str_p);

    y += dy;

    // fe_text[77] is "yes", fe_text[78] "no"
    if (iYes)
    {
        if (iFlash < 5)
        {
            PrintStringCentered(280, y, -0x808010, 1, fe_text[77]);
        }
        else
        {
            PrintStringCentered(280, y, -0x404010, 1, fe_text[77]);
        }

        PrintStringCentered(360, y, -0x404010, 1, fe_text[78]);
    }
    else
    {
        PrintStringCentered(280, y, -0x404010, 1, fe_text[77]);

        if (iFlash < 5)
        {
            PrintStringCentered(360, y, -0x808010, 1, fe_text[78]);
        }
        else
        {
            PrintStringCentered(360, y, -0x404010, 1, fe_text[78]);
        }
    }

    y += dy;

    int x1 = -len / 2 - 10;                     // our name
    int x2 = x1 + len + 20;                     // our name
    y1 = (y1 - 250) / 2;
    int y2 = (y - 240) / 2;                     // our name

    int r = 16;                                 // our name
    int g = 16;                                 // our name
    int b = 16;                                 // our name
    int a = 64;                                 // our name

    if (G_Pal_Flag)
    {
        y1 -= 8;
        y2 -= 8;
    }

    Draw_2D_Bar_RGBA(x1, y1, x2, y2, r, g, b, a);
}
