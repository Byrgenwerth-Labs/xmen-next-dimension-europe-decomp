// fe_Assets.cpp -- what the player can unlock and look at in assets_menu: films, fighters, arenas and costumes

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"
#include "header_inline.h"
#include "../../../Paradox/PxDebug.h"
#include "sixty.h"

// The names stand in the texts of the asserts
#define MAX_ASSETS 128
#define NUM_UNLOCKED_ASSEST_INTS 4

// Three tables with one entry for each asset, in the same order. The first two name texts of fe_text: what the asset is called,
// and what has to be done to unlock it
int g_AssetName[MAX_ASSETS] = {    // our name
    // "marvel logo", "activision logo", "paradox logo", "intro movie", "credits"
    167, 168, 169, 170, 171,
    // the films of the story
    172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183,
    184, 185, 186, 187, 188, 189,
    // the films of arcade mode, one for each fighter
    190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201,
    202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213,
    // fighters
    124, 125, 126, 130, 131, 132, 133,
    // arenas: "throne room", "lava pits"
    481, 482,
    // the second costume of each fighter
    215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226,
    227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238,
    // the third
    240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251,
    252, 253, 257, 255, 256, 254, 258, 259, 260, 261, 262, 263,
    // the fourth
    265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276,
    277, 278, 282, 280, 281, 279, 283, 284, 285, 286, 287, 288
};

int g_AssetHint[MAX_ASSETS] = {    // our name
    // "marvel logo", "activision logo", "paradox logo", "intro movie", "credits"
    0, 0, 0, 0, 0,
    // the films of the story
    291, 292, 293, 294, 295, 296, 297, 298, 299, 300, 301, 302,
    303, 304, 305, 305, 306, 307,
    // the films of arcade mode, one for each fighter
    308, 309, 310, 311, 312, 313, 314, 315, 316, 317, 318, 319,
    320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 331,
    // fighters
    408, 409, 414, 413, 412, 410, 411,
    // arenas: "throne room", "lava pits"
    416, 417,
    // the second costume of each fighter
    333, 334, 335, 336, 337, 338, 339, 340, 341, 342, 343, 344,
    345, 346, 347, 348, 349, 350, 351, 352, 353, 354, 355, 356,
    // the third
    358, 359, 360, 361, 362, 363, 364, 365, 366, 367, 368, 369,
    370, 371, 375, 373, 374, 372, 376, 377, 378, 379, 380, 381,
    // the fourth
    383, 384, 385, 386, 387, 388, 389, 390, 391, 392, 393, 394,
    395, 396, 400, 398, 399, 397, 401, 402, 403, 404, 405, 406
};

// Whether each is still locked, and what it is: 0 a film, 1 a fighter, 2 an arena, 3 a costume
S_Asset g_Assets[MAX_ASSETS] = {    // our name
    // "marvel logo", "activision logo", "paradox logo", "intro movie", "credits"
    { false, 0 }, { false, 0 }, { false, 0 }, { false, 0 }, { false, 0 },
    // the films of the story
    { false, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 },
    { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 },
    { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 },
    // the films of arcade mode, one for each fighter
    { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 },
    { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 },
    { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 },
    { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 }, { true, 0 },
    // fighters
    { true, 1 }, { true, 1 }, { true, 1 }, { true, 1 }, { true, 1 }, { true, 1 },
    { true, 1 },
    // arenas: "throne room", "lava pits"
    { true, 2 }, { true, 2 },
    // the second costume of each fighter
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    // the third
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    // the fourth
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 },
    { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }, { true, 3 }
};

/*
================
func_001CFE08

Locks an asset again
================
*/
void func_001CFE08(int asset)
{
    if (asset < MAX_ASSETS)
    {
        g_Assets[asset].bLocked = true;
    }
}

/*
================
func_001CFE60

Unlocks an asset
================
*/
void func_001CFE60(int asset)
{
    if (asset < MAX_ASSETS)
    {
        g_Assets[asset].bLocked = false;
    }
}

/*
================
func_001CFEB0

Unlocks all assets
================
*/
void func_001CFEB0()
{
    for (int i = 0; i < MAX_ASSETS; i++)
    {
        g_Assets[i].bLocked = false;
    }
}

/*
================
SaveAssetsUnlockInfo

Notes in params2, which goes to the memory card, which assets are unlocked: one bit for each. A bit that is set there is never cleared
================
*/
void SaveAssetsUnlockInfo()
{
    int i;
    int asset;
    int bit;

    px_assert(MAX_ASSETS <= (NUM_UNLOCKED_ASSEST_INTS * 32), "MAX_ASSETS <= (NUM_UNLOCKED_ASSEST_INTS * 32)", "total assets overflow",
            __FILE__, 548, __FUNCTION__);

    for (i = 0, asset = 0; i < NUM_UNLOCKED_ASSEST_INTS; i++)
    {
        for (bit = 0; bit < 32; bit++)
        {
            if (!g_Assets[asset].bLocked)
            {
                params2.unlockedAssets[i] |= 1 << bit;
            }

            asset++;

            if (asset >= MAX_ASSETS)
            {
                return;
            }
        }
    }
}

/*
================
LoadAssetsUnlockInfo

The other way round: locks and unlocks all assets as params2 says
================
*/
void LoadAssetsUnlockInfo()
{
    int i;
    int asset;
    int bit;

    printf("max assets = %d\n", MAX_ASSETS);

    px_assert(MAX_ASSETS <= (NUM_UNLOCKED_ASSEST_INTS * 32), "MAX_ASSETS <= (NUM_UNLOCKED_ASSEST_INTS * 32)", "total assets overflow",
            __FILE__, 574, __FUNCTION__);

    for (i = 0, asset = 0; i < NUM_UNLOCKED_ASSEST_INTS; i++)
    {
        for (bit = 0; bit < 32; bit++)
        {
            g_Assets[asset].bLocked = !((params2.unlockedAssets[i] >> bit) & 1);

            asset++;

            if (asset >= MAX_ASSETS)
            {
                return;
            }
        }
    }
}
