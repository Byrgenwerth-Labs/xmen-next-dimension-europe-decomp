// ps2Timer.cpp -- timers 0 and 1 of the machine, which count lines of the television picture

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"    // guess: two of General.cpp, ps2Timer.cpp and StateMngr.cpp include it, and nothing shows which
#include "stopwatch.h"

/*
================
tgtInitTimer

Lets the timers run. Both count the lines of the television picture: timer 0 for the stopwatch, and timer 1, which begins again at 0 with each picture
================
*/
void tgtInitTimer()
{
    *T0_MODE = 0x83;                            // bits 0 and 1: horizontal blanks, bit 7: go
    *T1_MODE = 0x9F;                            // the same, and bits 2 to 4: back to 0 when the vertical blank begins
    stopwatch_reset();
    stopwatch_runs_f = 1;
}

/*
================
tgtStartTimer

Sets timer 0 back to 0. What it has counted since the last call goes to the stopwatch first, so its time isn't lost
================
*/
void tgtStartTimer()
{
    func_0018D318();
    stopwatch_last_count = 0.0f;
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

/*
================
func_001B3E68

The line of the picture, counted from the beginning of the vertical blank
================
*/
int func_001B3E68()
{
    return *T1_COUNT;
}

/*
================
func_001B3E80

The milliseconds since tgtInitTimer
================
*/
float func_001B3E80()
{
    return stopwatch_milliseconds();
}
