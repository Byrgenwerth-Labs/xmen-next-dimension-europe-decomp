// unnamed_0018D268.cpp -- the time in milliseconds as a whole number, for the game's own code

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../PS2/Renderer/stopwatch.h"

/*
================
func_0018D268

The milliseconds since tgtInitTimer
================
*/
unsigned int func_0018D268()
{
    return (unsigned int) stopwatch_milliseconds();
}

/*
================
func_0018D2A0

The milliseconds since start_time, which func_0018D268 has given
================
*/
unsigned int func_0018D2A0(unsigned int start_time)
{
    return (unsigned int) (stopwatch_milliseconds() - start_time);
}
