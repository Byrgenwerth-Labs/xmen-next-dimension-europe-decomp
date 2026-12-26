// fe_spr_lst.cpp -- the tables of the sprites that each menu of the front end shows

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

// The frame around the chosen head or arena: the place of the first one, and the way to the next one
int g_SelectFrame_x = 68;
int g_SelectFrame_y = 64;
int g_SelectFrame_dx = 42;
int g_SelectFrame_dy = 45;
int g_ArenaSelFrame_x = 106;
int g_ArenaSelFrame_y = 64;
int g_ArenaSelFrame_dx = 42;
int g_ArenaSelFrame_dy = 45;

// SetupGS_Objects makes the sprites of a table (spritesUtil.cpp). An entry has
//     tex_id, sub_tex_id, sprite_id, x, y, xs, ys, r, g, b, trans, rotz, sort_z, flag, flipped_f, hidden_f, move_info_id, gs_object_id,
//     str_id, texchannel
// and an entry with sprite_id -1 is the end. The comments on the right name the texture, tex_id. xs and ys 0 mean the texture's own size.
// flag: 1, 2, 4 and 8 show the 8, 14, 27 or 7 textures of a file one after the other, 0x10 and 0x20 put the middle of the sprite at x and y,
// 0x100 is a texture that is streamed from the disc, 0x200 lies behind everything

// The loading screen: one picture in four parts
SPRITE_INFO loading_spr_lst[5] = {
    { 4, -1, LOADING_SPRITE, 0.0f, 16.0f, 1.25f, 0.875f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },           // LOADINGA
    { 5, -1, LOADING_SPRITE, 320.0f, 16.0f, 1.25f, 0.875f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },         // LOADINGB
    { 6, -1, LOADING_SPRITE, 0.0f, 240.0f, 1.25f, 0.875f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },          // LOADINGC
    { 7, -1, LOADING_SPRITE, 320.0f, 240.0f, 1.25f, 0.875f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },        // LOADINGD
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The loading screen for PAL
SPRITE_INFO pal_loading_spr_lst[5] = {
    { 4, -1, LOADING_SPRITE, 0.0f, 0.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },              // LOADINGA
    { 5, -1, LOADING_SPRITE, 320.0f, 0.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },            // LOADINGB
    { 6, -1, LOADING_SPRITE, 0.0f, 255.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },            // LOADINGC
    { 7, -1, LOADING_SPRITE, 320.0f, 255.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },          // LOADINGD
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The choice of one character: the frame, the heads and the character's picture. Nothing uses this table
SPRITE_INFO char_spr_lst[41] = {
    { 58, -1, LOADING_SPRITE, g_SelectFrame_x, g_SelectFrame_y, 1.2f, 1.2f, 50, 128, 50, 0, 0.0f, 50.0f, 0, 0, 0, -1, -1, -1, -1 },// SELECTOR1
    { 60, -1, LOADING_SPRITE, 90.0f, 397.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },            // P1
    { 21, -1, LOADING_SPRITE, 320.0f, 23.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // MAINC1
    { 199, -1, LOADING_SPRITE, 320.0f, 30.0f, 0.0f, 0.8f, 128, 128, 128, 0, 0.0f, 70.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // XMEN2
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { 19, -1, LOADING_SPRITE, 0.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 8, -1, -1, -1 },            // MAINB1
    { 20, -1, LOADING_SPRITE, 256.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 8, -1, -1, -1 },          // MAINB2
    { 22, -1, LOADING_SPRITE, 384.0f, 352.0f, 0.0f, 0.0f, 128, 80, 80, 60, 0.0f, 0.0f, 0, 0, 0, 3, -1, -1, -1 },             // SECONDA1
    { 23, -1, LOADING_SPRITE, 128.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 30.0f, 0, 0, 0, 7, -1, -1, -1 },          // SECONDB1
    { 23, -1, LOADING_SPRITE, 640.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 30.0f, 0, 2, 0, 5, -1, -1, -1 },          // SECONDB1
    { 24, -1, LOADING_SPRITE, 128.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 7, -1, -1, -1 },           // SECONDB2
    { 24, -1, LOADING_SPRITE, 256.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 1, 0, 5, -1, -1, -1 },           // SECONDB2
    { 196, -1, LOADING_SPRITE, 64.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },          // HEADSBOX
    { 26, -1, LOADING_SPRITE, 384.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0, 0, 0, 6, -1, -1, -1 },          // SECONDD1
    { 37, -1, LOADING_SPRITE, 72.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },            // CHARHEADS 4
    { 57, -1, LOADING_SPRITE, 114.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 24
    { 40, -1, LOADING_SPRITE, 156.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 7
    { 55, -1, LOADING_SPRITE, 198.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 22
    { 34, -1, LOADING_SPRITE, 240.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 1
    { 48, -1, LOADING_SPRITE, 282.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 15
    { 56, -1, LOADING_SPRITE, 324.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 23
    { 46, -1, LOADING_SPRITE, 366.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 13
    { 52, -1, LOADING_SPRITE, 408.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 19
    { 45, -1, LOADING_SPRITE, 450.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 12
    { 47, -1, LOADING_SPRITE, 492.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 14
    { 51, -1, LOADING_SPRITE, 534.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 18
    { 39, -1, LOADING_SPRITE, 72.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },           // CHARHEADS 6
    { 42, -1, LOADING_SPRITE, 114.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 9
    { 49, -1, LOADING_SPRITE, 156.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 16
    { 41, -1, LOADING_SPRITE, 198.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 8
    { 43, -1, LOADING_SPRITE, 240.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 10
    { 50, -1, LOADING_SPRITE, 282.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 17
    { 35, -1, LOADING_SPRITE, 324.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 2
    { 38, -1, LOADING_SPRITE, 366.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 5
    { 53, -1, LOADING_SPRITE, 408.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 20
    { 44, -1, LOADING_SPRITE, 450.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 11
    { 44, -1, LOADING_SPRITE, 492.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 11
    { 36, -1, LOADING_SPRITE, 534.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 0, -1, -1, -1, -1 },          // CHARHEADS 3
    { 127, -1, LOADING_SPRITE, 77.0f, 154.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 1, 0, 0, 2, -1, -1, -1 },           // SIDEONE 0
    { 127, -1, LOADING_SPRITE, 437.0f, 154.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 1, 1, 0, 1, -1, -1, -1 },          // SIDEONE 0
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The main menu, and the menus without a table of their own
SPRITE_INFO main_spr_lst[24] = {
    { 32, -1, LOADING_SPRITE, 212.0f, 100.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 144.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 188.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 232.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 276.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 364.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 137, -1, LOADING_SPRITE, 214.0f, 27.0f, 0.0f, 0.0f, 128, 128, 128, 70, 0.0f, 60.0f, 0, 0, 0, -1, -1, -1, -1 },         // XLOGO
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { 14, -1, LOADING_SPRITE, 0.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 5, -1, -1, -1 },             // MAINA1
    { 15, -1, LOADING_SPRITE, 256.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 5, -1, -1, -1 },           // MAINA2
    { 16, -1, LOADING_SPRITE, 640.0f, 0.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 30.0f, 0, 0, 0, 5, -1, -1, -1 },           // MAINA3
    { 17, -1, LOADING_SPRITE, 384.0f, 256.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 5, -1, -1, -1 },          // MAINA4
    { 18, -1, LOADING_SPRITE, 384.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 5, -1, -1, -1 },          // MAINA5
    { 19, -1, LOADING_SPRITE, 0.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 8, -1, -1, -1 },            // MAINB1
    { 20, -1, LOADING_SPRITE, 256.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 8, -1, -1, -1 },          // MAINB2
    { 70, -1, LOADING_SPRITE, 474.0f, 382.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 8, 0, 0, 1, -1, -1, -1 },          // COMPUTER 0
    { 62, -1, LOADING_SPRITE, 512.0f, 352.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 1, 0, 0, 1, -1, -1, -1 },          // NUMERIC 0
    { 78, -1, LOADING_SPRITE, 485.0f, 94.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 30.0f, 2, 0, 0, 14, -1, -1, -1 },           // PROGRAM 0
    { 92, -1, LOADING_SPRITE, 424.0f, 54.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 30.0f, 1, 0, 0, 1, -1, -1, -1 },            // GRAPH 0
    { 136, -1, LOADING_SPRITE, 560.0f, 98.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 30.0f, 0, 0, 0, 1, -1, -1, -1 },           // OVERLAY14
    { 135, -1, LOADING_SPRITE, 449.0f, 386.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 30.0f, 0x30, 0, 0, 13, -1, -1, -1 },      // XLOGOA1
    { 143, -1, LOADING_SPRITE, 474.0f, 195.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 1, 0, 0, 1, -1, -1, -1 },         // CERE 0
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The choice of two characters: a frame for each player, their pictures and the heads
SPRITE_INFO vers_spr_lst[46] = {
    { 58, -1, LOADING_SPRITE, g_SelectFrame_x, g_SelectFrame_y, 0.0f, 0.0f, 50, 128, 50, 0, 0.0f, 50.0f, 0, 0, 1, 12, -1, -1, -1 },// SELECTOR1
    { 59, -1, LOADING_SPRITE, g_SelectFrame_x + 42, g_SelectFrame_y, 0.0f, 0.0f, 128, 50, 50, 0, 0.0f, 50.0f, 0, 0, 1, 12, -1, -1, -1 },// SELECTOR2
    { 60, -1, LOADING_SPRITE, 90.0f, 397.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },            // P1
    { 61, -1, LOADING_SPRITE, 509.0f, 396.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },           // P2
    { 202, -1, LOADING_SPRITE, 20.0f, 170.0f, 0.875f, 0.875f, 128, 128, 128, 0, 0.0f, 60.0f, 0, 0, 1, 12, -1, -1, -1 },      // WOLVERINE
    { 205, -1, LOADING_SPRITE, 395.0f, 170.0f, 0.875f, 0.875f, 128, 128, 128, 0, 0.0f, 60.0f, 0, 0, 1, 12, -1, -1, -1 },     // BEAST
    { 21, -1, LOADING_SPRITE, 320.0f, 23.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // MAINC1
    { 199, -1, LOADING_SPRITE, 320.0f, 30.0f, 0.0f, 0.8f, 128, 128, 128, 0, 0.0f, 70.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // XMEN2
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { 19, -1, LOADING_SPRITE, 0.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 8, -1, -1, -1 },            // MAINB1
    { 20, -1, LOADING_SPRITE, 256.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 8, -1, -1, -1 },          // MAINB2
    { 23, -1, LOADING_SPRITE, 128.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 30.0f, 0, 0, 0, 7, -1, -1, -1 },          // SECONDB1
    { 23, -1, LOADING_SPRITE, 640.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 30.0f, 0, 2, 0, 5, -1, -1, -1 },          // SECONDB1
    { 24, -1, LOADING_SPRITE, 128.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 7, -1, -1, -1 },           // SECONDB2
    { 24, -1, LOADING_SPRITE, 256.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 1, 0, 5, -1, -1, -1 },           // SECONDB2
    { 196, -1, LOADING_SPRITE, 320.0f, 64.0f, 0.0f, 1.0f, 196, 196, 196, 0, 0.0f, 30.0f, 0x10, 0, 0, 10, -1, -1, -1 },       // HEADSBOX
    { 198, -1, LOADING_SPRITE, 320.0f, 64.0f, 0.0f, 1.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0x10, 0, 0, 10, -1, -1, -1 },      // BACKBOX
    { 26, -1, LOADING_SPRITE, 384.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 6, -1, -1, -1 },          // SECONDD1
    { 37, -1, LOADING_SPRITE, 72.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },            // CHARHEADS 4
    { 57, -1, LOADING_SPRITE, 114.0f, 73.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 24
    { 40, -1, LOADING_SPRITE, 156.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 7
    { 55, -1, LOADING_SPRITE, 198.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 22
    { 34, -1, LOADING_SPRITE, 240.0f, 73.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 1
    { 48, -1, LOADING_SPRITE, 282.0f, 73.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 15
    { 56, -1, LOADING_SPRITE, 324.0f, 73.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 23
    { 46, -1, LOADING_SPRITE, 366.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 13
    { 52, -1, LOADING_SPRITE, 408.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 19
    { 45, -1, LOADING_SPRITE, 450.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 12
    { 47, -1, LOADING_SPRITE, 492.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 14
    { 51, -1, LOADING_SPRITE, 534.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 18
    { 39, -1, LOADING_SPRITE, 72.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },           // CHARHEADS 6
    { 42, -1, LOADING_SPRITE, 114.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // CHARHEADS 9
    { 49, -1, LOADING_SPRITE, 156.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // CHARHEADS 16
    { 41, -1, LOADING_SPRITE, 198.0f, 118.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // CHARHEADS 8
    { 43, -1, LOADING_SPRITE, 240.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // CHARHEADS 10
    { 44, -1, LOADING_SPRITE, 282.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, 12, -1, -1, -1 },          // CHARHEADS 11
    { 44, -1, LOADING_SPRITE, 324.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, 12, -1, -1, -1 },          // CHARHEADS 11
    { 44, -1, LOADING_SPRITE, 366.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, 12, -1, -1, -1 },          // CHARHEADS 11
    { 44, -1, LOADING_SPRITE, 408.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, 12, -1, -1, -1 },          // CHARHEADS 11
    { 44, -1, LOADING_SPRITE, 450.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, 12, -1, -1, -1 },          // CHARHEADS 11
    { 44, -1, LOADING_SPRITE, 492.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, 12, -1, -1, -1 },          // CHARHEADS 11
    { 44, -1, LOADING_SPRITE, 534.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, 12, -1, -1, -1 },          // CHARHEADS 11
    { 100, -1, LOADING_SPRITE, 257.0f, 343.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 4, 0, 0, -1, -1, -1, -1 },         // SCORE 0
    { 127, -1, LOADING_SPRITE, 77.0f, 154.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 1, 0, 0, 2, -1, -1, -1 },           // SIDEONE 0
    { 127, -1, LOADING_SPRITE, 437.0f, 154.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 1, 1, 0, 1, -1, -1, -1 },          // SIDEONE 0
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// Nothing uses this table
SPRITE_INFO story_spr_lst[3] = {
    { 0, -1, CHAR1_SPRITE, 12.0f, 166.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 30.0f, 0, 0, 0, -1, -1, -1, -1 },              // LEGALA
    { 0, -1, CHAR2_SPRITE, 374.0f, 166.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 30.0f, 0, 0, 0, -1, -1, -1, -1 },             // LEGALA
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The settings of the buttons
SPRITE_INFO ccfg_spr_lst[16] = {
    { 27, -1, LOADING_SPRITE, 30.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 3, -1, -1, -1 },           // OPTIONA1
    { 27, -1, LOADING_SPRITE, 292.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 3, -1, -1, -1 },          // OPTIONA1
    { 142, -1, LOADING_SPRITE, 100.0f, 327.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },         // PAD
    { 142, -1, LOADING_SPRITE, 360.0f, 327.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },         // PAD
    { 28, -1, LOADING_SPRITE, 146.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 18.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },           // OPTIONB2
    { 28, -1, LOADING_SPRITE, 618.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 2, 0, 5, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 554.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 5, -1, -1, -1 },          // OPTIONB2
    { 30, -1, LOADING_SPRITE, 8.0f, 452.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 2, 0, 8, -1, -1, -1 },          // OPTIONC1
    { 31, -1, LOADING_SPRITE, 52.0f, 420.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 8, -1, -1, -1 },           // OPTIONC2
    { 30, -1, LOADING_SPRITE, 565.0f, 452.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 0, 0, 6, -1, -1, -1 },        // OPTIONC1
    { 31, -1, LOADING_SPRITE, 501.0f, 420.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 6, -1, -1, -1 },          // OPTIONC2
    { 21, -1, LOADING_SPRITE, 320.0f, 23.0f, 1.2f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // MAINC1
    { 199, -1, LOADING_SPRITE, 320.0f, 30.0f, 0.0f, 0.8f, 128, 128, 128, 0, 0.0f, 70.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // XMEN2
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// Nothing uses this table
SPRITE_INFO acad_spr_lst[1] = {
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The settings of the sound
SPRITE_INFO audio_spr_lst[18] = {
    { 13, 0, SOUND_BAR_SPRITE, 284.0f, 200.0f, 0.75f, 0.0f, 64, 64, 64, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },           // PANEL_PANEL01
    { 13, 0, MUSIC_BAR_SPRITE, 284.0f, 240.0f, 0.75f, 0.0f, 64, 64, 64, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },           // PANEL_PANEL01
    { 13, 1, SOUND_VOL_SPRITE, 284.0f, 202.0f, 0.75f, 0.0f, 64, 64, 64, 0, 0.0f, 20.0f, 0, 0, 0, -1, -1, -1, -1 },           // PANEL_PANEL01
    { 13, 1, MUSIC_VOL_SPRITE, 284.0f, 242.0f, 0.75f, 0.0f, 64, 64, 64, 0, 0.0f, 20.0f, 0, 0, 0, -1, -1, -1, -1 },           // PANEL_PANEL01
    { 140, -1, LOADING_SPRITE, 259.0f, 345.0f, 0.0f, 0.0f, 128, 240, 128, 60, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },         // MUSICSELECT
    { 27, -1, LOADING_SPRITE, 192.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 3, -1, -1, -1 },          // OPTIONA1
    { 28, -1, LOADING_SPRITE, 226.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 98.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },           // OPTIONB2
    { 28, -1, LOADING_SPRITE, 538.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 2, 0, 5, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 474.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 5, -1, -1, -1 },          // OPTIONB2
    { 30, -1, LOADING_SPRITE, 68.0f, 452.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 2, 0, 8, -1, -1, -1 },         // OPTIONC1
    { 31, -1, LOADING_SPRITE, 132.0f, 420.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 8, -1, -1, -1 },          // OPTIONC2
    { 30, -1, LOADING_SPRITE, 505.0f, 452.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 0, 0, 6, -1, -1, -1 },        // OPTIONC1
    { 31, -1, LOADING_SPRITE, 441.0f, 420.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 6, -1, -1, -1 },          // OPTIONC2
    { 21, -1, LOADING_SPRITE, 320.0f, 23.0f, 1.2f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // MAINC1
    { 199, -1, LOADING_SPRITE, 320.0f, 30.0f, 0.0f, 0.8f, 128, 128, 128, 0, 0.0f, 70.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // XMEN2
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The place of the picture on the screen
SPRITE_INFO scr_adj_lst[14] = {
    { 21, -1, LOADING_SPRITE, 320.0f, 23.0f, 1.2f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // MAINC1
    { 199, -1, LOADING_SPRITE, 320.0f, 30.0f, 0.0f, 0.8f, 128, 128, 128, 0, 0.0f, 70.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // XMEN2
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { 141, -1, LOADING_SPRITE, 259.0f, 313.0f, 0.0f, 0.0f, 128, 200, 128, 60, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },         // SCREENADJUSTSELECT
    { 27, -1, LOADING_SPRITE, 192.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 3, -1, -1, -1 },          // OPTIONA1
    { 28, -1, LOADING_SPRITE, 146.0f, 24.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 18.0f, 280.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },           // OPTIONB2
    { 28, -1, LOADING_SPRITE, 618.0f, 24.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 2, 0, 5, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 554.0f, 280.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 5, -1, -1, -1 },          // OPTIONB2
    { 30, -1, LOADING_SPRITE, 6.0f, 462.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 2, 0, 8, -1, -1, -1 },          // OPTIONC1
    { 31, -1, LOADING_SPRITE, 70.0f, 430.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 8, -1, -1, -1 },           // OPTIONC2
    { 30, -1, LOADING_SPRITE, 567.0f, 462.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 0, 0, 6, -1, -1, -1 },        // OPTIONC1
    { 31, -1, LOADING_SPRITE, 503.0f, 430.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 6, -1, -1, -1 },          // OPTIONC2
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The choice of the arena
SPRITE_INFO arena_spr_lst[41] = {
    { 58, -1, LOADING_SPRITE, g_ArenaSelFrame_x, g_ArenaSelFrame_y, 0.0f, 0.0f, 50, 128, 50, 0, 0.0f, 50.0f, 0, 0, 0, 12, -1, -1, -1 },// SELECTOR1
    { 186, -1, LOADING_SPRITE, 207.0f, 294.0f, 1.0f, 0.0f, 128, 128, 128, 0, 0.0f, 50.0f, 0x20, 0, 0, 11, -1, -1, -1 },      // ARENAS 13
    { 60, -1, LOADING_SPRITE, 90.0f, 397.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },            // P1
    { 61, -1, LOADING_SPRITE, 509.0f, 397.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },           // P2
    { 21, -1, LOADING_SPRITE, 320.0f, 23.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // MAINC1
    { 199, -1, LOADING_SPRITE, 320.0f, 30.0f, 0.0f, 0.8f, 128, 128, 128, 0, 0.0f, 70.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // XMEN2
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { 19, -1, LOADING_SPRITE, 0.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 8, -1, -1, -1 },            // MAINB1
    { 20, -1, LOADING_SPRITE, 256.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 8, -1, -1, -1 },          // MAINB2
    { 23, -1, LOADING_SPRITE, 128.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 30.0f, 0, 0, 0, 7, -1, -1, -1 },          // SECONDB1
    { 23, -1, LOADING_SPRITE, 640.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 30.0f, 0, 2, 0, 5, -1, -1, -1 },          // SECONDB1
    { 24, -1, LOADING_SPRITE, 128.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 7, -1, -1, -1 },           // SECONDB2
    { 24, -1, LOADING_SPRITE, 256.0f, 32.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 1, 0, 5, -1, -1, -1 },           // SECONDB2
    { 195, -1, LOADING_SPRITE, 320.0f, 64.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 30.0f, 0x10, 0, 0, 10, -1, -1, -1 },       // ARENASBOX
    { 198, -1, LOADING_SPRITE, 320.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0x10, 0, 0, 10, -1, -1, -1 },      // BACKBOX
    { 26, -1, LOADING_SPRITE, 384.0f, 384.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 6, -1, -1, -1 },          // SECONDD1
    { 164, -1, LOADING_SPRITE, 112.0f, 73.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 13
    { 165, -1, LOADING_SPRITE, 154.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 14
    { 168, -1, LOADING_SPRITE, 196.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 17
    { 169, -1, LOADING_SPRITE, 238.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 18
    { 170, -1, LOADING_SPRITE, 280.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 19
    { 171, -1, LOADING_SPRITE, 322.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 20
    { 172, -1, LOADING_SPRITE, 364.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 21
    { 158, -1, LOADING_SPRITE, 406.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 7
    { 159, -1, LOADING_SPRITE, 448.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 8
    { 160, -1, LOADING_SPRITE, 490.0f, 73.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },          // SUBARENAS 9
    { 151, -1, LOADING_SPRITE, 133.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 0
    { 152, -1, LOADING_SPRITE, 175.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 1
    { 166, -1, LOADING_SPRITE, 217.0f, 118.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 15
    { 167, -1, LOADING_SPRITE, 259.0f, 118.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 16
    { 156, -1, LOADING_SPRITE, 301.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 5
    { 157, -1, LOADING_SPRITE, 343.0f, 118.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 6
    { 161, -1, LOADING_SPRITE, 385.0f, 118.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 10
    { 162, -1, LOADING_SPRITE, 427.0f, 118.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 11
    { 163, -1, LOADING_SPRITE, 469.0f, 118.0f, 0.0f, 0.0f, 196, 196, 196, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 12
    { 153, -1, LOADING_SPRITE, 448.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 2
    { 154, -1, LOADING_SPRITE, 490.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 3
    { 155, -1, LOADING_SPRITE, 532.0f, 118.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 40.0f, 0, 0, 1, -1, -1, -1, -1 },         // SUBARENAS 4
    { 127, -1, LOADING_SPRITE, 77.0f, 154.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 1, 0, 0, 2, -1, -1, -1 },           // SIDEONE 0
    { 127, -1, LOADING_SPRITE, 437.0f, 154.0f, 0.0f, 0.0f, 128, 128, 128, 0, 0.0f, 60.0f, 1, 1, 0, 1, -1, -1, -1 },          // SIDEONE 0
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The memory card
SPRITE_INFO mem_spr_lst[16] = {
    { 32, -1, LOADING_SPRITE, 212.0f, 116.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 160.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 21, -1, LOADING_SPRITE, 320.0f, 23.0f, 1.2f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // MAINC1
    { 199, -1, LOADING_SPRITE, 320.0f, 30.0f, 0.0f, 0.8f, 128, 128, 128, 0, 0.0f, 70.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // XMEN2
    { 139, -1, LOADING_SPRITE, 289.0f, 347.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },         // MEMORY2
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { 27, -1, LOADING_SPRITE, 192.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 3, -1, -1, -1 },          // OPTIONA1
    { 28, -1, LOADING_SPRITE, 236.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 108.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },          // OPTIONB2
    { 28, -1, LOADING_SPRITE, 528.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 2, 0, 5, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 464.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 5, -1, -1, -1 },          // OPTIONB2
    { 30, -1, LOADING_SPRITE, 78.0f, 452.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 2, 0, 8, -1, -1, -1 },         // OPTIONC1
    { 31, -1, LOADING_SPRITE, 142.0f, 420.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 8, -1, -1, -1 },          // OPTIONC2
    { 30, -1, LOADING_SPRITE, 495.0f, 452.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 0, 0, 6, -1, -1, -1 },        // OPTIONC1
    { 31, -1, LOADING_SPRITE, 431.0f, 420.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 6, -1, -1, -1 },          // OPTIONC2
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The options
SPRITE_INFO option_spr_lst[21] = {
    { 32, -1, LOADING_SPRITE, 212.0f, 116.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 160.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 204.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 32, -1, LOADING_SPRITE, 212.0f, 248.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0, 0, 0, 14, -1, -1, -1 },         // MENUBOXA1
    { 139, -1, LOADING_SPRITE, 289.0f, 347.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0, 0, 1, 3, -1, -1, -1 },         // MEMORY2
    { 140, -1, LOADING_SPRITE, 259.0f, 345.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0, 0, 0, 3, -1, -1, -1 },         // MUSICSELECT
    { 141, -1, LOADING_SPRITE, 259.0f, 313.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0, 0, 1, 3, -1, -1, -1 },         // SCREENADJUSTSELECT
    { 142, -1, LOADING_SPRITE, 259.0f, 327.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 60.0f, 0, 0, 1, 3, -1, -1, -1 },         // PAD
    { 21, -1, LOADING_SPRITE, 320.0f, 23.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 30.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // MAINC1
    { 199, -1, LOADING_SPRITE, 320.0f, 30.0f, 0.0f, 0.8f, 128, 128, 128, 0, 0.0f, 70.0f, 0x10, 0, 0, -1, -1, -1, -1 },       // XMEN2
    { 197, -1, LOADING_SPRITE, 313.0f, 108.0f, 0.0f, 0.0f, 64, 64, 64, 60, 0.0f, 20.0f, 0x10, 0, 0, -1, -1, -1, -1 },        // XCIRCLE2
    { 27, -1, LOADING_SPRITE, 192.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 3, -1, -1, -1 },          // OPTIONA1
    { 28, -1, LOADING_SPRITE, 236.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 108.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 7, -1, -1, -1 },          // OPTIONB2
    { 28, -1, LOADING_SPRITE, 528.0f, 64.0f, 0.0f, 0.0f, 128, 128, 128, 60, 90.0f, 20.0f, 0, 2, 0, 5, -1, -1, -1 },          // OPTIONB1
    { 29, -1, LOADING_SPRITE, 464.0f, 320.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 5, -1, -1, -1 },          // OPTIONB2
    { 30, -1, LOADING_SPRITE, 78.0f, 452.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 2, 0, 8, -1, -1, -1 },         // OPTIONC1
    { 31, -1, LOADING_SPRITE, 142.0f, 420.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 0, 0, 8, -1, -1, -1 },          // OPTIONC2
    { 30, -1, LOADING_SPRITE, 495.0f, 452.0f, 0.0f, 0.0f, 128, 128, 128, 60, -90.0f, 20.0f, 0, 0, 0, 6, -1, -1, -1 },        // OPTIONC1
    { 31, -1, LOADING_SPRITE, 431.0f, 420.0f, 0.0f, 0.0f, 128, 128, 128, 60, 0.0f, 20.0f, 0, 1, 0, 6, -1, -1, -1 },          // OPTIONC2
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The film behind the menus, in four streamed parts
SPRITE_INFO bg_spr_lst[5] = {
    { 200, -1, LOADING_SPRITE, 0.0f, 0.0f, 1.25f, 0.9375f, 128, 128, 128, 0, 0.0f, 10.0f, 0x300, 0, 0, -1, -1, FILE_FRONT_IPU_CER_BG_A_IPU, -1 },
    { 200, -1, LOADING_SPRITE, 320.0f, 0.0f, 1.25f, 0.9375f, 128, 128, 128, 0, 0.0f, 10.0f, 0x300, 0, 0, -1, -1, FILE_FRONT_IPU_CER_BG_B_IPU, -1 },
    { 200, -1, LOADING_SPRITE, 0.0f, 240.0f, 1.25f, 0.9375f, 128, 128, 128, 0, 0.0f, 10.0f, 0x300, 0, 0, -1, -1, FILE_FRONT_IPU_CER_BG_C_IPU, -1 },
    { 200, -1, LOADING_SPRITE, 320.0f, 240.0f, 1.25f, 0.9375f, 128, 128, 128, 0, 0.0f, 10.0f, 0x300, 0, 0, -1, -1, FILE_FRONT_IPU_CER_BG_D_IPU, -1 },
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The same for PAL. Nothing uses this table
SPRITE_INFO pal_bg_spr_lst[5] = {
    { 200, -1, LOADING_SPRITE, 0.0f, 0.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0x300, 0, 0, -1, -1, FILE_FRONT_IPU_CER_BG_A_IPU, -1 },
    { 200, -1, LOADING_SPRITE, 320.0f, 0.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0x300, 0, 0, -1, -1, FILE_FRONT_IPU_CER_BG_B_IPU, -1 },
    { 200, -1, LOADING_SPRITE, 0.0f, 255.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0x300, 0, 0, -1, -1, FILE_FRONT_IPU_CER_BG_C_IPU, -1 },
    { 200, -1, LOADING_SPRITE, 320.0f, 255.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0x300, 0, 0, -1, -1, FILE_FRONT_IPU_CER_BG_D_IPU, -1 },
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The screen with the legal lines, in four parts. Nothing uses this table and the next one
SPRITE_INFO legal_spr_lst[5] = {
    { 0, -1, LOADING_SPRITE, 0.0f, 0.0f, 1.25f, 0.9375f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },           // LEGALA
    { 1, -1, LOADING_SPRITE, 320.0f, 0.0f, 1.25f, 0.9375f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },         // LEGALB
    { 2, -1, LOADING_SPRITE, 0.0f, 240.0f, 1.25f, 0.9375f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },         // LEGALC
    { 3, -1, LOADING_SPRITE, 320.0f, 240.0f, 1.25f, 0.9375f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },       // LEGALD
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};

// The same for PAL
SPRITE_INFO pal_legal_spr_lst[5] = {
    { 0, -1, LOADING_SPRITE, 0.0f, 0.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },              // LEGALA
    { 1, -1, LOADING_SPRITE, 320.0f, 0.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },            // LEGALB
    { 2, -1, LOADING_SPRITE, 0.0f, 255.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },            // LEGALC
    { 3, -1, LOADING_SPRITE, 320.0f, 255.0f, 1.25f, 1.0f, 128, 128, 128, 0, 0.0f, 10.0f, 0, 0, 0, -1, -1, -1, -1 },          // LEGALD
    { -1, -1, -1, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0, 0, -1, -1, -1, -1 },
};
