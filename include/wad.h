// The layout of a .wad file on the disc. Fourteen files of the game have these four constants; the name of the original's header isn't recorded
#ifndef WAD_H
#define WAD_H

const int WAD_DIR_SIZE = 7 * 2048;
const int WAD_HEADER_SIZE = 2048;
const int FILE_HEADER = 1;
const int FILE_TAIL = 2;

#endif
