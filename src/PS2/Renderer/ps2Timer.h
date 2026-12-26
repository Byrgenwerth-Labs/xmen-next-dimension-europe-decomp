// ps2Timer.h -- the processor's performance counter 0, which ps2Setup.cpp, ps2render.cpp and particlesystem.cpp measure times with

#ifndef PS2TIMER_H
#define PS2TIMER_H

/*
================
ReadPC0
================
*/
inline int ReadPC0()
{
    register int ctr0;

    __asm__ __volatile__("mfpc %0, 0" : "=r" (ctr0));

    return ctr0;
}

#endif
