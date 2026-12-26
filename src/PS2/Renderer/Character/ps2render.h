// ps2render.h -- the programs of the vector units, and what moves data from memory into the scratchpad

#ifndef PS2RENDER_H
#define PS2RENDER_H

// The program for vector unit 0, which its assembler made. It begins with the tag of a DMA packet
extern "C" char vu0_micro[];
extern "C" char vu1_micro[];

// Places in the program of vector unit 1 where it starts, one for each way of drawing. Not memory: their addresses are the numbers that the unit gets
extern "C" unsigned int Vu1LightVolumeStage1_Begin[];
extern "C" unsigned int Vu1LightVolumeStage2_Begin[];
extern "C" unsigned int vu1_fast_dynamic_begin[];
extern "C" unsigned int vu1_skin2_begin[];
extern "C" unsigned int vu1_skin3_begin[];
extern "C" unsigned int vu1_skin4_begin[];
extern "C" unsigned int vu1_skin1shad_begin[];
extern "C" unsigned int vu1_skin1shadclip_begin[];
extern "C" unsigned int vu1_skin2shad_begin[];
extern "C" unsigned int vu1_prelit_begin[];
extern "C" unsigned int vu1_prelitclip_begin[];
extern "C" unsigned int vu1_prelitfog_begin[];
extern "C" unsigned int vu1_prelitclipfog_begin[];

/*
================
dma_to_spr

Starts to copy size bytes into the scratchpad and doesn't wait. Two places take turns: returns the one that the copy before went to, whose data is
ready
================
*/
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

#endif
