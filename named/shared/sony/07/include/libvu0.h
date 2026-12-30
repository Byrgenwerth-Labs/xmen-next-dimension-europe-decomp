#ifndef LIBVU0_H
#define LIBVU0_H
#include "ee.h"

/* EE macro mode. Matrix columns and vectors are 16-byte aligned.
   Signatures absent from the game headers are inferred from register use. */
void sceVu0ApplyMatrix(sceVu0FVECTOR dst, sceVu0FMATRIX m, sceVu0FVECTOR src);
void sceVu0MulMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX left, sceVu0FMATRIX right);
void sceVu0OuterProduct(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b);
float sceVu0InnerProduct(sceVu0FVECTOR a, sceVu0FVECTOR b);
void sceVu0Normalize(sceVu0FVECTOR dst, sceVu0FVECTOR src);
void sceVu0TransposeMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src);
void sceVu0InversMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src);
void sceVu0DivVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float divisor);
void sceVu0DivVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src, float divisor);
void sceVu0InterVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b, float t);
void sceVu0AddVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b);
void sceVu0SubVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b);
void sceVu0MulVector(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b);
void sceVu0ScaleVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float scale);
void sceVu0TransMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src, sceVu0FVECTOR offset);
void sceVu0CopyVector(sceVu0FVECTOR dst, sceVu0FVECTOR src);
void sceVu0CopyMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX src);
void sceVu0FTOI4Vector(sceVu0IVECTOR dst, sceVu0FVECTOR src);
void sceVu0FTOI0Vector(sceVu0IVECTOR dst, sceVu0FVECTOR src);
void sceVu0ITOF4Vector(sceVu0FVECTOR dst, sceVu0IVECTOR src);
void sceVu0ITOF0Vector(sceVu0FVECTOR dst, sceVu0IVECTOR src);
void sceVu0UnitMatrix(sceVu0FMATRIX dst);
void sceVu0RotMatrixZ(sceVu0FMATRIX dst, sceVu0FMATRIX src, float angle);
void sceVu0RotMatrixX(sceVu0FMATRIX dst, sceVu0FMATRIX src, float angle);
void sceVu0RotMatrixY(sceVu0FMATRIX dst, sceVu0FMATRIX src, float angle);
void sceVu0ClampVector(sceVu0FVECTOR dst, sceVu0FVECTOR src, float min, float max);
void sceVu0RotTransPersN(sceVu0IVECTOR *dst, sceVu0FMATRIX m,
                        sceVu0FVECTOR *src, int count, int mode);
void sceVu0RotTransPers(sceVu0IVECTOR dst, sceVu0FMATRIX m, sceVu0FVECTOR src, int mode);
void sceVu0InterVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR a, sceVu0FVECTOR b, float t);
void sceVu0ScaleVectorXYZ(sceVu0FVECTOR dst, sceVu0FVECTOR src, float scale);
int sceVu0ClipScreen(sceVu0FVECTOR vertex);
int sceVu0ClipScreen3(sceVu0FVECTOR a, sceVu0FVECTOR b, sceVu0FVECTOR c);
int sceVu0ClipAll(sceVu0FVECTOR min, sceVu0FVECTOR max, sceVu0FMATRIX m,
                  sceVu0FVECTOR *vertices, int count);
void sceVpu0Reset(void);

#endif
