// fe_menu.cpp -- how the menus move from entry to entry
// Example for tools/rules.c: tests with nothing under them, in an unoptimised file, where the original's code shows them

#include "types.h"
#include "functions.h"
#include "globals.h"

/*
================
navi_character_list

Turns the page of the characters, or moves within it. The function matches, so its four tests are the original's, and accepted.csv has all four; one
lacks the comment here
================
*/
void navi_character_list(S_Menu *pmm, int pad)
{
    int j;
    int k;
    int count;
    int sel;
    int old_sel;

    j = pad;
    count = pmm->char_count;
    sel = pmm->char_sel[j];
    k = sel > count / 2 - 1;

    old_sel = sel;

    if (IsButtonLeftPressed(j)) {
        ClearJoypadBuf(j);

        if (count >= 2) {
            PlayFrontEndSound(2, 16, 0);

            sel -= count / 2 * k;

            sel = (sel == 0 ? count / 2 : sel) - 1;

            sel += count / 2 * k;

            pmm->char_sel[j] = sel;

            MoveCharSelectFrame(pmm, j);

            if (feIsCharLocked(pmm->psCharInfo, sel)) {
                // nothing under this test in the release
            }

            MoveCharSelectFrame(pmm, j);
        }

        SetCharInfo(pmm, j);
    }

    if (IsButtonRightPressed(j)) {
        ClearJoypadBuf(j);

        if (count >= 2) {
            PlayFrontEndSound(2, 16, 0);

            sel -= count / 2 * k;

            sel = sel != count / 2 - 1 ? sel + 1 : 0;

            sel += count / 2 * k;

            pmm->char_sel[j] = sel;

            if (feIsCharLocked(pmm->psCharInfo, sel)) {
                // nothing under this test in the release
            }

            MoveCharSelectFrame(pmm, j);
        }

        SetCharInfo(pmm, j);
    }

    if (IsButtonUpPressed(j)) {
        ClearJoypadBuf(j);

        if (count >= 2) {
            PlayFrontEndSound(2, 16, 0);

            sel = sel >= count / 2 ? sel - count / 2 : sel + count / 2;
            pmm->char_sel[j] = sel;

            if (feIsCharLocked(pmm->psCharInfo, sel)) {
                // nothing under this test in the release
            }

            MoveCharSelectFrame(pmm, j);
        }

        SetCharInfo(pmm, j);
    }

    if (IsButtonDownPressed(j)) {
        ClearJoypadBuf(j);

        if (count >= 2) {
            PlayFrontEndSound(2, 16, 0);
            sel = (count / 2 + sel) % count;
            pmm->char_sel[j] = sel;

            if (feIsCharLocked(pmm->psCharInfo, sel)) {    //! R17 match
            }

            MoveCharSelectFrame(pmm, j);
        }

        SetCharInfo(pmm, j);
    }
}
