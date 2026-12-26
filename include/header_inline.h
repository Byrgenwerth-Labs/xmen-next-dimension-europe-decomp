// Stands for a header of the original with an inline function that returns a value. If nobody calls such a function, one trace of it is left: without
// optimisation the compiler leaves out the two jumps in front of the epilogue of what follows, up to the next switch or label (NOTES.md, "More about `-O0`").
// The program doesn't tell which header it was, so its name and the function's are ours. guess: Sony's libvu0.h, or one that comes with it. A file whose first
// function has the two jumps can't have included it: Memcard.cpp, fe_menu.cpp, fe_mcutil.cpp and Frontend.cpp are such files.
#ifndef HEADER_INLINE_H
#define HEADER_INLINE_H

inline int header_inline(int value)
{
    return value;
}

#endif
