#ifndef LIBVU0_H
#define LIBVU0_H

/* Public VU0 vector and matrix types from the game's types.h. */
typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

void sceVu0Normalize(sceVu0FVECTOR out, sceVu0FVECTOR in);

#endif
