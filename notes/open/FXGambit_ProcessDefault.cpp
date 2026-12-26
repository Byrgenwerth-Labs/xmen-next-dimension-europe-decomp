// FXGambit_ProcessDefault of newfx_gambit.cpp, behind FXGambit_Level4Super
//
// OPEN: matches, 0 instructions differ, but its cases are invented. The original's switch (lines 547 to 613) has a table with 75 entries for the
// animations 500 to 574, and only the last one leads somewhere, to the call. All other cases have lost their code. The compiler makes a table only
// when the range, 74, is at most 10 times the number of cases, and it counts neighbours that do the same as one. So 500 (GAMBIT_G01_A0_S_ANIM) and
// 574 (GAMBIT_M30_SUPR_ANIM) have a case, and there were at least 8 that aren't neighbours, or that had something in them. Which ones can't be seen:
// the ones below are a guess, and others give the same bytes. It stays open until a better reason for them is found.

/*
================
FXGambit_ProcessDefault

Starts what goes with the animation that Gambit plays. In the release only his fourth super move has a function, and that is empty
================
*/
void FXGambit_ProcessDefault(GS_Object_Type *pObject)
{
    if (pObject->animation_info.current_animation >= GAMBIT_ANIM_START && pObject->animation_info.current_animation <= GAMBIT_ANIM_END)
    {
        switch (pObject->animation_info.current_animation)
        {
        case GAMBIT_G01_A0_S_ANIM:
            break;

        case GAMBIT_G10_A0_S_ANIM:
            break;

        case GAMBIT_G12_A0_S_ANIM:
            break;

        case GAMBIT_G20_A0_S_ANIM:
            break;

        case GAMBIT_G30_A0_S_ANIM:
            break;

        case GAMBIT_H00_A0_C_ANIM:
            break;

        case GAMBIT_I00_A0_J_ANIM:
            break;

        case GAMBIT_L00_SPCL_ANIM:
            break;

        case GAMBIT_L40_SPCL_ANIM:
            break;

        case GAMBIT_M30_SUPR_ANIM:
            FXGambit_Level4Super((G_Object_Type *) pObject);
            break;
        }
    }
}
