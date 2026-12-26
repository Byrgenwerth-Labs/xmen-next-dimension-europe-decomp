// ps2Timer.cpp -- a stopwatch: timer 0 of the machine, which counts lines of the screen

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "header_inline.h"

/*
================
tgtInitTimer

Lets the timer run. It counts the horizontal blanks of the television picture
================
*/
void tgtInitTimer()
{
    *T0_MODE = 0x83;                            // bits 0 and 1: horizontal blanks, bit 7: go
}

/*
================
tgtStartTimer

Begins again at 0
================
*/
void tgtStartTimer()
{
    *T0_COUNT = 0;
}

/*
================
tgtReadTimer

The lines since tgtStartTimer
================
*/
int tgtReadTimer()
{
    return *T0_COUNT;
}
