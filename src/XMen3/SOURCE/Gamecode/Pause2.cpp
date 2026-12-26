// Pause2.cpp -- entries of menus that nothing reads any more: the menus of a match are in ingame_menu.cpp

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

int gMenuBoxActive_f = 0;
int continue_menu[4] = { 8, 9, 11, 7 };
int rematch_menu[4] = { 8, 10, 11, 7 };
int confirm_menu[4] = { 27, 29, 28, 6 };
int practice2_menu_supers[] = { 41, 40 };
int practice2_menu_action[3] = { 42, 43, 44 };
int practice2_menu_block[3] = { 41, 40, 45 };
int GeneralMenuSprites[4] = { 0 };
POLY_F4 text_box[2] = { { 0 } };
