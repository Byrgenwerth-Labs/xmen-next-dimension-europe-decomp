// stopwatch.h -- the time in milliseconds, from timer 0 of the machine, which counts lines of the screen. tgtInitTimer lets it run.
// The name is ours. That it is a header shows in the program: ps2Timer.cpp and unnamed_0018D268.cpp each have a copy of func_0018D318, which stands last in both of them,
// and both call the first copy, as with an inline function that isn't expanded where it is used
#ifndef STOPWATCH_H
#define STOPWATCH_H

#include "types.h"
#include "library.h"

extern int stopwatch_runs_f;            // our name: tgtInitTimer sets it
extern float stopwatch_lines;           // our name: the lines that have been counted so far
extern float stopwatch_last_count;      // our name: what the timer stood at when they were counted

inline void func_0018D318();

/*
================
stopwatch_reset

our name
================
*/
inline void stopwatch_reset()
{
    stopwatch_lines = stopwatch_last_count = 0.0f;
}

/*
================
stopwatch_milliseconds

our name

A line takes 1 / 15.734 milliseconds on an American television. guess: the 15.625 of a European one was forgotten
================
*/
inline float stopwatch_milliseconds()
{
    func_0018D318();

    return stopwatch_lines / 15.734f;
}

/*
================
func_0018D318

Adds the lines since the last call. It has to be called before the timer, which has 16 bits, has gone round once
================
*/
inline void func_0018D318()
{
    if (stopwatch_runs_f)
    {
        int count = *T0_COUNT;                              // our name
        float lines = count - stopwatch_last_count;         // our name

        // BUG: the timer goes round after 0x10000 lines, so one is lost each time
        if (lines < 0.0f)
        {
            lines = count + 0xFFFF - stopwatch_last_count;
        }

        stopwatch_last_count = *T0_COUNT;
        stopwatch_lines += lines;
    }
}

#endif
