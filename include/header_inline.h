// Stands for a header of the original with an inline function that returns a value. If nobody calls such a function, one trace of it is left: without
// optimisation the compiler leaves out the two jumps in front of the epilogue of what follows, up to the next switch or label (NOTES.md, "More about `-O0`").
// The function isn't recorded, so its name and that of this file are ours. The header was Sony's libvu0.h or one that comes with it: all 20 files that
// need it know the types of libvu0.h (qword, sceVu0FVECTOR), and none of the 25 files that would differ with it does.
#ifndef HEADER_INLINE_H
#define HEADER_INLINE_H

inline int header_inline(int value)
{
    return value;
}

#endif
