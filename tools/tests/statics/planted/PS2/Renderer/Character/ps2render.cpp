// ps2render.cpp -- example for compare.py and match: a static of the same name in the function behind it, where the original has none. It counts as one too many of the
// inline function, which must be reported

#include "types.h"
#include "library.h"
#include "names.h"

inline void *dma_to_spr(void *data_p, int size)
{
    static int even_odd_buffer;
    uint current = even_odd_buffer ? 0x70001F40 : 0x70000000;
    uint next = even_odd_buffer ? 0x70000000 : 0x70001F40;    // our name

    even_odd_buffer = 1 - even_odd_buffer;

    size = (size + 15) >> 4;
    *D9_QWC = size;
    *D9_SADR = next;
    *D9_MADR = (uint) data_p;

    // the bit of channel 9, first where wait_dma_to_spr looks for it, then where it is set back by writing it
    *D_PCR = 0x200;
    *D_STAT = 0x200;

    *D9_CHCR = 0x101;    // from memory, start
    SYNC();
    SYNC_P();

    return (void *) current;
}

void wait_dma_to_spr()
{
    static int even_odd_buffer;

    __asm__ __volatile__(
    "_DMACTIVEW:\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "nop\n"
        "bc0f         _DMACTIVEW\n"
        "nop\n");

    even_odd_buffer = 1;
    *D_STAT = 0x200;
}

// calls it, so that the compiler writes the inline function
void ps2DrawCharacterShadowReflections(tgt_Object_Type *object_p, MODEL_STRUCT *model_p)
{
    dma_to_spr(0, 16);
}
