// feAnimInit.cpp -- how the objects of the menus come in and go out
// The objects are parts of the front end's model, and are named by their number in it. Nothing plays these animations any more: SetupMenuAnim and
// UpdateFeSubObj (fe_drawutil.cpp) have no caller, and what is seen of the menus are sprites. What the single objects showed is a guess from their order
// and from the frames in which they move

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "names.h"

// The three objects of each arena, in the order of g_eArenaType. guess: the third is the frame or the name of the chosen one
int g_ArenaObjIds[22] = {
    102, 104, 110, 112, 114, 116, 118, 90, 92, 94, 24, 78, 106, 108, 86, 88, 96, 98, 100, 80, 0, 84
};
int g_ArenaObjBIds[22] = {
    103, 105, 111, 113, 115, 117, 119, 91, 93, 95, 77, 79, 107, 109, 87, 89, 97, 99, 101, 81, 83, 85
};
int g_ArenaObjDIds[22] = {
    157, 158, 161, 162, 163, 164, 165, 151, 152, 153, 144, 145, 159, 160, 149, 150, 154, 155, 156, 146, 147, 148
};
// For each fighter: the object of the large head that shows the choice, and that of the small head to choose from (guess)
int g_CharSelHeadObjIds[24] = {
    51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74
};
int g_CharheadObjIds[24] = {
    27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50
};

// The animation that each object gets next. iAnimFlags has OBJ_ANIM_ bits (names.h)
_SubObjInitInfo g_SubObjInitInfo[169];

/*
================
feMainMenuAnimInInit

Object 2 (guess: the title) grows first, then the seven lines of the main menu one after the other
================
*/
void feMainMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(2, 60);
    SetObjAnimData(2, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(4, 60);
    SetObjAnimData(4, 20, 25, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(5, 60);
    SetObjAnimData(5, 25, 30, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(6, 60);
    SetObjAnimData(6, 30, 35, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(7, 60);
    SetObjAnimData(7, 35, 40, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(8, 60);
    SetObjAnimData(8, 40, 45, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(9, 60);
    SetObjAnimData(9, 45, 50, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(10, 60);
    SetObjAnimData(10, 50, 55, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);
}

/*
================
feMainMenuAnimOutInit

The seven lines of the main menu vanish one after the other, then object 2 shrinks
================
*/
void feMainMenuAnimOutInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(2, 60);
    SetObjAnimData(2, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(4, 60);
    SetObjAnimData(4, 0, 5, 0.0f, 0.0f, OBJ_ANIM_HIDE);

    SetAnimTotalFrame(5, 60);
    SetObjAnimData(5, 5, 10, 0.0f, 0.0f, OBJ_ANIM_HIDE);

    SetAnimTotalFrame(6, 60);
    SetObjAnimData(6, 10, 15, 0.0f, 0.0f, OBJ_ANIM_HIDE);

    SetAnimTotalFrame(7, 60);
    SetObjAnimData(7, 15, 20, 0.0f, 0.0f, OBJ_ANIM_HIDE);

    SetAnimTotalFrame(8, 60);
    SetObjAnimData(8, 20, 25, 0.0f, 0.0f, OBJ_ANIM_HIDE);

    SetAnimTotalFrame(9, 60);
    SetObjAnimData(9, 25, 30, 0.0f, 0.0f, OBJ_ANIM_HIDE);

    SetAnimTotalFrame(10, 60);
    SetObjAnimData(10, 30, 35, 0.0f, 0.0f, OBJ_ANIM_HIDE);
}

/*
================
feArcadeMenuAnimInInit

The objects 1, 3 and 26 (guess: the frame of the screen) grow, 75 moves along its spline, and the heads of the fighters come after them
================
*/
void feArcadeMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(3, 60);
    SetObjAnimData(3, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(1, 60);
    SetObjAnimData(1, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(75, 60);
    SetObjAnimData(75, 0, 60, 0.0f, 0.0f, OBJ_ANIM_SPLINE);

    SetAnimTotalFrame(26, 60);
    SetObjAnimData(26, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    HeadShotsInAnimInit();
}

/*
================
feArcadeMenuAnimOutInit
================
*/
void feArcadeMenuAnimOutInit()
{
    SetAnimTotalFrame(3, 60);
    SetObjAnimData(3, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(1, 60);
    SetObjAnimData(1, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(75, 60);
    SetObjAnimData(75, 40, 60, 0.0f, 0.0f, OBJ_ANIM_SPLINE);

    SetAnimTotalFrame(26, 60);
    SetObjAnimData(26, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    HeadShotsOutAnimInit();
}

/*
================
feVersusMenuAnimInInit
================
*/
void feVersusMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(166, 60);
    SetObjAnimData(166, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(75, 60);
    SetObjAnimData(75, 20, 60, 0.0f, 0.0f, OBJ_ANIM_SPLINE);

    SetAnimTotalFrame(19, 60);
    SetObjAnimData(19, 20, 60, 0.0f, 0.0f, OBJ_ANIM_SPLINE);

    SetAnimTotalFrame(26, 60);
    SetObjAnimData(26, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    HeadShotsInAnimInit();
}

/*
================
feVersusMenuAnimOutInit
================
*/
void feVersusMenuAnimOutInit()
{
    SetAnimTotalFrame(166, 60);
    SetObjAnimData(166, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(26, 60);
    SetObjAnimData(26, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    HeadShotsOutAnimInit();
}

/*
================
feSurvivalMenuAnimInInit

The same as for the arcade menu
================
*/
void feSurvivalMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(3, 60);
    SetObjAnimData(3, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(1, 60);
    SetObjAnimData(1, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(75, 60);
    SetObjAnimData(75, 0, 60, 0.0f, 0.0f, OBJ_ANIM_SPLINE);

    SetAnimTotalFrame(26, 60);
    SetObjAnimData(26, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    HeadShotsInAnimInit();
}

/*
================
feSurvivalMenuAnimOutInit

The same as for the arcade menu. g_SubObjCtrlInfo doesn't name it: the survival menu goes out like the versus menu there
================
*/
void feSurvivalMenuAnimOutInit()
{
    SetAnimTotalFrame(3, 60);
    SetObjAnimData(3, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(1, 60);
    SetObjAnimData(1, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(75, 60);
    SetObjAnimData(75, 40, 60, 0.0f, 0.0f, OBJ_ANIM_SPLINE);

    SetAnimTotalFrame(26, 60);
    SetObjAnimData(26, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    HeadShotsOutAnimInit();
}

/*
================
fePracticeMenuAnimInInit

The same as for the arcade menu
================
*/
void fePracticeMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(3, 60);
    SetObjAnimData(3, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(1, 60);
    SetObjAnimData(1, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(75, 60);
    SetObjAnimData(75, 0, 60, 0.0f, 0.0f, OBJ_ANIM_SPLINE);

    SetAnimTotalFrame(26, 60);
    SetObjAnimData(26, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    HeadShotsInAnimInit();
}

/*
================
fePracticeMenuAnimOutInit

The same as for the arcade menu
================
*/
void fePracticeMenuAnimOutInit()
{
    SetAnimTotalFrame(3, 60);
    SetObjAnimData(3, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(1, 60);
    SetObjAnimData(1, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(75, 60);
    SetObjAnimData(75, 40, 60, 0.0f, 0.0f, OBJ_ANIM_SPLINE);

    SetAnimTotalFrame(26, 60);
    SetObjAnimData(26, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    HeadShotsOutAnimInit();
}

/*
================
feArenaMenuAnimInInit

The objects 25 and 139 (guess: the frame of the screen) grow first, then the three of the first arena and 22 others, as many as there are
arenas
================
*/
void feArenaMenuAnimInInit()
{
    SetAnimTotalFrame(25, 60);
    SetObjAnimData(25, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(139, 60);
    SetObjAnimData(139, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(102, 60);
    SetObjAnimData(102, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(102, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    SetAnimTotalFrame(103, 60);
    SetObjAnimData(103, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(103, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    SetAnimTotalFrame(157, 60);
    SetObjAnimData(157, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(157, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    SetAnimTotalFrame(121, 60);
    SetObjAnimData(121, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(122, 60);
    SetObjAnimData(122, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(123, 60);
    SetObjAnimData(123, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(124, 60);
    SetObjAnimData(124, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(125, 60);
    SetObjAnimData(125, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(126, 60);
    SetObjAnimData(126, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(127, 60);
    SetObjAnimData(127, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(128, 60);
    SetObjAnimData(128, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(129, 60);
    SetObjAnimData(129, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(130, 60);
    SetObjAnimData(130, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(131, 60);
    SetObjAnimData(131, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(132, 60);
    SetObjAnimData(132, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(133, 60);
    SetObjAnimData(133, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(134, 60);
    SetObjAnimData(134, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(135, 60);
    SetObjAnimData(135, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(136, 60);
    SetObjAnimData(136, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(137, 60);
    SetObjAnimData(137, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(138, 60);
    SetObjAnimData(138, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(140, 60);
    SetObjAnimData(140, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(141, 60);
    SetObjAnimData(141, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(142, 60);
    SetObjAnimData(142, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(143, 60);
    SetObjAnimData(143, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
}

/*
================
feArenaMenuAnimOutInit
================
*/
void feArenaMenuAnimOutInit()
{
    SetAnimTotalFrame(25, 60);
    SetObjAnimData(25, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(102, 60);
    SetObjAnimData(102, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(102, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    SetAnimTotalFrame(103, 60);
    SetObjAnimData(103, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(103, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
}

/*
================
feOptionMenuAnimInInit

Object 2 (guess: the title) grows first, then the five lines of the option menu one after the other
================
*/
void feOptionMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(2, 60);
    SetObjAnimData(2, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(14, 60);
    SetObjAnimData(14, 20, 25, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(15, 60);
    SetObjAnimData(15, 25, 30, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(16, 60);
    SetObjAnimData(16, 30, 35, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(17, 60);
    SetObjAnimData(17, 35, 40, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(18, 60);
    SetObjAnimData(18, 40, 45, 0.2f, 0.0f, OBJ_ANIM_SCALE_X);
}

/*
================
feOptionMenuAnimOutInit

The five lines of the option menu shrink one after the other, then object 2
================
*/
void feOptionMenuAnimOutInit()
{
    SetAnimTotalFrame(2, 70);
    SetObjAnimData(2, 50, 70, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(14, 60);
    SetObjAnimData(14, 0, 10, 0.1f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(15, 60);
    SetObjAnimData(15, 10, 20, 0.1f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(16, 60);
    SetObjAnimData(16, 20, 30, 0.1f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(17, 60);
    SetObjAnimData(17, 30, 40, 0.1f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(18, 60);
    SetObjAnimData(18, 40, 50, 0.1f, 0.0f, OBJ_ANIM_SCALE_X);
}

/*
================
feAudioMenuAnimInInit
================
*/
void feAudioMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(2, 60);
    SetObjAnimData(2, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(20, 60);
    SetObjAnimData(20, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
}

/*
================
feAudioMenuAnimOutInit

Nothing of its own
================
*/
void feAudioMenuAnimOutInit()
{
}

/*
================
feMcMenuAnimInInit
================
*/
void feMcMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(2, 60);
    SetObjAnimData(2, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
}

/*
================
feMcMenuAnimOutInit
================
*/
void feMcMenuAnimOutInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(2, 60);
    SetObjAnimData(2, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
}

/*
================
feCtrlMenuAnimInInit
================
*/
void feCtrlMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(23, 60);
    SetObjAnimData(23, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(120, 60);
    SetObjAnimData(120, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
}

/*
================
feCtrlMenuAnimOutInit

Nothing of its own
================
*/
void feCtrlMenuAnimOutInit()
{
}

/*
================
feScrAdjMenuAnimInInit
================
*/
void feScrAdjMenuAnimInInit()
{
    ClearAllObjInitInfo();

    SetAnimTotalFrame(2, 60);
    SetObjAnimData(2, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);

    SetAnimTotalFrame(21, 60);
    SetObjAnimData(21, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
}

/*
================
feScrAdjMenuAnimOutInit

Nothing of its own
================
*/
void feScrAdjMenuAnimOutInit()
{
}

/*
================
feRecordsMenuAnimOutInit

Nothing of its own. g_SubObjCtrlInfo has it for both ways
================
*/
void feRecordsMenuAnimOutInit()
{
}

/*
================
HeadShotsInAnimInit

The small heads of the 24 fighters grow, in groups of four. guess: they stand in two rows of twelve, in the order of their numbers
================
*/
void HeadShotsInAnimInit()
{
    // The middle of the first row
    SetAnimTotalFrame(32, 60);
    SetObjAnimData(32, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(32, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(33, 60);
    SetObjAnimData(33, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(33, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(31, 60);
    SetObjAnimData(31, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(31, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(34, 60);
    SetObjAnimData(34, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(34, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The right of the first row
    SetAnimTotalFrame(36, 60);
    SetObjAnimData(36, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(36, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(37, 60);
    SetObjAnimData(37, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(37, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(35, 60);
    SetObjAnimData(35, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(35, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(38, 60);
    SetObjAnimData(38, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(38, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The left of the first row
    SetAnimTotalFrame(27, 60);
    SetObjAnimData(27, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(27, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(30, 60);
    SetObjAnimData(30, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(30, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(28, 60);
    SetObjAnimData(28, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(28, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(29, 60);
    SetObjAnimData(29, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(29, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The left of the second row
    SetAnimTotalFrame(40, 60);
    SetObjAnimData(40, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(40, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(41, 60);
    SetObjAnimData(41, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(41, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(39, 60);
    SetObjAnimData(39, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(39, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(42, 60);
    SetObjAnimData(42, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(42, 40, 60, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The middle of the second row
    SetAnimTotalFrame(45, 60);
    SetObjAnimData(45, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(45, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(44, 60);
    SetObjAnimData(44, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(44, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(46, 60);
    SetObjAnimData(46, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(46, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(43, 60);
    SetObjAnimData(43, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(43, 30, 50, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The right of the second row
    SetAnimTotalFrame(49, 60);
    SetObjAnimData(49, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(49, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(48, 60);
    SetObjAnimData(48, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(48, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(50, 60);
    SetObjAnimData(50, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(50, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(47, 60);
    SetObjAnimData(47, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(47, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
}

/*
================
HeadShotsOutAnimInit

The small heads shrink in the same order as they came
================
*/
void HeadShotsOutAnimInit()
{
    // The middle of the first row
    SetAnimTotalFrame(32, 60);
    SetObjAnimData(32, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(32, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(33, 60);
    SetObjAnimData(33, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(33, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(31, 60);
    SetObjAnimData(31, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(31, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(34, 60);
    SetObjAnimData(34, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(34, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The right of the first row
    SetAnimTotalFrame(36, 60);
    SetObjAnimData(36, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(36, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(37, 60);
    SetObjAnimData(37, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(37, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(35, 60);
    SetObjAnimData(35, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(35, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(38, 60);
    SetObjAnimData(38, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(38, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The left of the first row
    SetAnimTotalFrame(27, 60);
    SetObjAnimData(27, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(27, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(30, 60);
    SetObjAnimData(30, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(30, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(28, 60);
    SetObjAnimData(28, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(28, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(29, 60);
    SetObjAnimData(29, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(29, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The left of the second row
    SetAnimTotalFrame(40, 60);
    SetObjAnimData(40, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(40, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(41, 60);
    SetObjAnimData(41, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(41, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(39, 60);
    SetObjAnimData(39, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(39, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(42, 60);
    SetObjAnimData(42, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(42, 20, 40, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The middle of the second row
    SetAnimTotalFrame(45, 60);
    SetObjAnimData(45, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(45, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(44, 60);
    SetObjAnimData(44, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(44, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(46, 60);
    SetObjAnimData(46, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(46, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(43, 60);
    SetObjAnimData(43, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(43, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);

    // The right of the second row
    SetAnimTotalFrame(49, 60);
    SetObjAnimData(49, 10, 30, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);     // the only one whose width and height don't go together
    SetObjAnimData(49, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(48, 60);
    SetObjAnimData(48, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(48, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(50, 60);
    SetObjAnimData(50, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(50, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetAnimTotalFrame(47, 60);
    SetObjAnimData(47, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(47, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_Y);
}

/*
================
ClearAllObjInitInfo

Forgets the animations of all objects
================
*/
void ClearAllObjInitInfo()
{
    memset(g_SubObjInitInfo, 0, sizeof(g_SubObjInitInfo));
}

/*
================
ClearObjInitInfo

Forgets which animations an object has. Their frames and values stay
================
*/
void ClearObjInitInfo(int iObjId)
{
    // Only the first four bytes, iAnimFlags
    memset(&g_SubObjInitInfo[iObjId], 0, 4);
}

/*
================
SetAnimTotalFrame

Sets how many frames the whole animation of an object has
================
*/
void SetAnimTotalFrame(int iObjId, int iTotalFrame)
{
    g_SubObjInitInfo[iObjId].totalFrame = iTotalFrame;
}

/*
================
SetObjAnimData

Adds an animation to an object, from iStartFrame to iEndFrame. iAnimType has OBJ_ANIM_ bits. fParam0 is the change in each frame when the
object grows or turns, and the start when it moves; fParam1 is the end of the move. OBJ_ANIM_HIDE uses only the start frame
================
*/
void SetObjAnimData(int iObjId, int iStartFrame, int iEndFrame, float fParam0, float fParam1, int iAnimType)
{
    g_SubObjInitInfo[iObjId].iAnimFlags |= iAnimType;

    if (iAnimType & OBJ_ANIM_SCALE_X)
    {
        g_SubObjInitInfo[iObjId].xScale_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].xScale_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].xScale = fParam0;
    }

    if (iAnimType & OBJ_ANIM_SCALE_Y)
    {
        g_SubObjInitInfo[iObjId].yScale_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].yScale_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].yScale = fParam0;
    }

    if (iAnimType & OBJ_ANIM_SCALE_Z)
    {
        g_SubObjInitInfo[iObjId].zScale_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].zScale_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].zScale = fParam0;
    }

    if (iAnimType & OBJ_ANIM_TURN_X)
    {
        g_SubObjInitInfo[iObjId].xRot_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].xRot_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].xRot = fParam0;
    }

    if (iAnimType & OBJ_ANIM_TURN_Y)
    {
        g_SubObjInitInfo[iObjId].yRot_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].yRot_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].yRot = fParam0;
    }

    if (iAnimType & OBJ_ANIM_TURN_Z)
    {
        g_SubObjInitInfo[iObjId].zRot_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].zRot_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].zRot = fParam0;
    }

    if (iAnimType & OBJ_ANIM_SPIN_X)
    {
        g_SubObjInitInfo[iObjId].xRot = fParam0;
    }

    if (iAnimType & OBJ_ANIM_SPIN_Y)
    {
        g_SubObjInitInfo[iObjId].yRot = fParam0;
    }

    if (iAnimType & OBJ_ANIM_SPIN_Z)
    {
        g_SubObjInitInfo[iObjId].zRot = fParam0;
    }

    if (iAnimType & OBJ_ANIM_MOVE_X)
    {
        g_SubObjInitInfo[iObjId].xMove_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].xMove_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].xStart = fParam0;
        g_SubObjInitInfo[iObjId].xEnd = fParam1;
    }

    if (iAnimType & OBJ_ANIM_MOVE_Y)
    {
        g_SubObjInitInfo[iObjId].yMove_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].yMove_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].yStart = fParam0;
        g_SubObjInitInfo[iObjId].yEnd = fParam1;
    }

    if (iAnimType & OBJ_ANIM_MOVE_Z)
    {
        g_SubObjInitInfo[iObjId].zMove_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].zMove_EndFrame = iEndFrame;
        g_SubObjInitInfo[iObjId].zStart = fParam0;
        g_SubObjInitInfo[iObjId].zEnd = fParam1;
    }

    if (iAnimType & OBJ_ANIM_SPLINE)
    {
        g_SubObjInitInfo[iObjId].spline_StartFrame = iStartFrame;
        g_SubObjInitInfo[iObjId].spline_EndFrame = iEndFrame;
    }

    if (iAnimType & OBJ_ANIM_HIDE)
    {
        g_SubObjInitInfo[iObjId].hide_Frame = iStartFrame;
    }
}

/*
================
SwitchArena

Shows the objects of the arena iCurrSel and hides those of iOldSel, both in 20 frames
================
*/
void SwitchArena(int iCurrSel, int iOldSel)
{
    int iNewId0 = g_ArenaObjIds[iCurrSel];
    int iNewId1 = g_ArenaObjBIds[iCurrSel];
    int iOldId0 = g_ArenaObjIds[iOldSel];
    int iOldId1 = g_ArenaObjBIds[iOldSel];
    int iNewSelId = g_ArenaObjDIds[iCurrSel];
    int iOldSelId = g_ArenaObjDIds[iOldSel];

    ClearObjInitInfo(iNewId0);
    SetAnimTotalFrame(iNewId0, 20);
    SetObjAnimData(iNewId0, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetupSubObjAnim(iNewId0);

    ClearObjInitInfo(iNewId1);
    SetAnimTotalFrame(iNewId1, 20);
    SetObjAnimData(iNewId1, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetupSubObjAnim(iNewId1);

    ClearObjInitInfo(iOldId0);
    SetAnimTotalFrame(iOldId0, 20);
    SetObjAnimData(iOldId0, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y | OBJ_ANIM_BACK);
    SetupSubObjAnim(iOldId0);

    ClearObjInitInfo(iOldId1);
    SetAnimTotalFrame(iOldId1, 20);
    SetObjAnimData(iOldId1, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y | OBJ_ANIM_BACK);
    SetupSubObjAnim(iOldId1);

    ClearObjInitInfo(iNewSelId);
    SetAnimTotalFrame(iNewSelId, 20);
    SetObjAnimData(iNewSelId, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y);
    SetupSubObjAnim(iNewSelId);

    ClearObjInitInfo(iOldSelId);
    SetAnimTotalFrame(iOldSelId, 20);
    SetObjAnimData(iOldSelId, 0, 20, 0.05f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_SCALE_Y | OBJ_ANIM_BACK);
    SetupSubObjAnim(iOldSelId);
}

/*
================
InitCharSelHead

Lets the large head of the first choice grow, at the end of the 60 frames in which the menu comes in
================
*/
void InitCharSelHead(int iSel)
{
    int iNewId = g_CharSelHeadObjIds[iSel];

    ClearObjInitInfo(iNewId);
    SetAnimTotalFrame(iNewId, 60);
    SetObjAnimData(iNewId, 50, 60, 0.125f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(iNewId, 50, 60, 0.125f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetupSubObjAnim(iNewId);
}

/*
================
HideCharSelHead
================
*/
void HideCharSelHead(int iSel)
{
    int iNewId = g_CharSelHeadObjIds[iSel];

    ClearObjInitInfo(iNewId);
    SetObjAnimData(iNewId, 0, 0, 0.0f, 0.0f, OBJ_ANIM_HIDE);
    SetupSubObjAnim(iNewId);
}

/*
================
SwitchCharHead

Shows the large head of the fighter iCurrSel and hides that of iOldSel, both in 10 frames
================
*/
void SwitchCharHead(int iCurrSel, int iOldSel)
{
    int iNewId = g_CharSelHeadObjIds[iCurrSel];
    int iOldId = g_CharSelHeadObjIds[iOldSel];

    ClearObjInitInfo(iNewId);
    SetAnimTotalFrame(iNewId, 10);
    SetObjAnimData(iNewId, 0, 10, 0.125f, 0.0f, OBJ_ANIM_SCALE_X);
    SetObjAnimData(iNewId, 0, 10, 0.125f, 0.0f, OBJ_ANIM_SCALE_Y);
    SetupSubObjAnim(iNewId);

    ClearObjInitInfo(iOldId);
    SetAnimTotalFrame(iOldId, 10);
    SetObjAnimData(iOldId, 0, 10, 0.125f, 0.0f, OBJ_ANIM_SCALE_X | OBJ_ANIM_BACK);
    SetObjAnimData(iOldId, 0, 10, 0.125f, 0.0f, OBJ_ANIM_SCALE_Y | OBJ_ANIM_BACK);
    SetupSubObjAnim(iOldId);
}
