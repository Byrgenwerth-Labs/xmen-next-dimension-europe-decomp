// ps2math.cpp -- vectors and matrices with vector unit 0, after Sony's libvu0

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../Paradox/PxDebug.h"

/*
================
RalphVu0RotTransPersNClipCol

Turns n points by m0, projects them and writes three vectors for each to v0: the texture coordinates st divided by w, the colour c as numbers, and the
place on the screen with 4 bits behind the point
================
*/
void RalphVu0RotTransPersNClipCol(u_long128 *v0, float (*m0)[4], pxVec4f *v1, pxVec4f *st, pxVec4f *c, int n)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
    "_ralphrotTPNCC_loop:\n"
        "lqc2         vf8, 0x0(%2)\n"
        "lqc2         vf27, 0x0(%3)\n"
        "lqc2         vf26, 0x0(%4)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf12, vf7, vf8w\n"
        "vdiv         Q, vf0w, vf12w\n"
        "vwaitq\n"
        "vmulq.xyzw   vf12, vf12, Q\n"
        "vftoi4.xyzw  vf13, vf12\n"
        "vmulq.xyz    vf28, vf27, Q\n"
        "vftoi0.xyzw  vf26, vf26\n"
        "sqc2         vf28, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf26, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf13, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "addi         %5, %5, -1\n"
        "addi         %2, %2, 0x10\n"
        "addi         %3, %3, 0x10\n"
        "addi         %4, %4, 0x10\n"
        "bne          $0, %5, _ralphrotTPNCC_loop\n"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(st), "r"(c), "r"(n) : "$2", "$3", "$9");
}

/*
================
Vu0RotTransPersNWarp

Like RalphVu0RotTransPersNClipCol, but the texture coordinates come from the place on the screen, which warp_info moves and scales: what lies behind
shows through, bent
================
*/
void Vu0RotTransPersNWarp(u_long128 *v0, float (*m0)[4], pxVec4f *v1, pxVec4f *st, pxVec4f *c, int n, void *warp_info)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "lqc2         vf9, 0x0(%6)\n"
        "lqc2         vf10, 0x10(%6)\n"
        "lqc2         vf11, 0x20(%6)\n"
    "_mirror_loop:\n"
        "lqc2         vf8, 0x0(%2)\n"
        "lqc2         vf27, 0x0(%3)\n"
        "lqc2         vf26, 0x0(%4)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf12, vf7, vf8w\n"
        "vdiv         Q, vf0w, vf12w\n"
        "vwaitq\n"
        "vmulq.xyzw   vf12, vf12, Q\n"
        "vftoi4.xyzw  vf13, vf12\n"
        "vsub.xy      vf28, vf12, vf9\n"
        "vmul.xy      vf28, vf28, vf11\n"
        "vadd.xy      vf28, vf28, vf10\n"
        "vftoi4.xyzw  vf28, vf28\n"
        "sqc2         vf28, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf26, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf13, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "addi         %5, %5, -1\n"
        "addi         %2, %2, 0x10\n"
        "addi         %3, %3, 0x10\n"
        "addi         %4, %4, 0x10\n"
        "bne          $0, %5, _mirror_loop\n"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(st), "r"(c), "r"(n), "r"(warp_info) : "$2", "$3", "$9");
}

/*
================
Vu0RotTransPersNWarpST

Like RalphVu0RotTransPersNClipCol, but the colour is copied as it is
================
*/
void Vu0RotTransPersNWarpST(u_long128 *v0, float (*m0)[4], pxVec4f *v1, pxVec4f *st, pxVec4f *c, int n)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
    "_STmirror_loop:\n"
        "lqc2         vf8, 0x0(%2)\n"
        "lqc2         vf27, 0x0(%3)\n"
        "lqc2         vf26, 0x0(%4)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf12, vf7, vf8w\n"
        "vdiv         Q, vf0w, vf12w\n"
        "vwaitq\n"
        "vmulq.xyzw   vf12, vf12, Q\n"
        "vftoi4.xyzw  vf13, vf12\n"
        "vmulq.xyzw   vf28, vf27, Q\n"
        "sqc2         vf28, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf26, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "sqc2         vf13, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "addi         %5, %5, -1\n"
        "addi         %2, %2, 0x10\n"
        "addi         %3, %3, 0x10\n"
        "addi         %4, %4, 0x10\n"
        "bne          $0, %5, _STmirror_loop\n"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(st), "r"(c), "r"(n) : "$2", "$3", "$9");
}

/*
================
Vu0RotTransPersNf

Turns num points by m0 and projects them; the results stay floats
================
*/
void Vu0RotTransPersNf(float *v0, float (*m0)[4], float *v1, int num)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
    "_Vu0RotTransPersNf_loop:\n"
        "lqc2         vf8, 0x0(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "vdiv         Q, vf0w, vf9w\n"
        "vwaitq\n"
        "vmulq.xyz    vf9, vf9, Q\n"
        "sqc2         vf9, 0x0(%0)\n"
        "addi         %0, %0, 0x10\n"
        "addi         %2, %2, 0x10\n"
        "addi         %3, %3, -1\n"
        "bne          $0, %3, _Vu0RotTransPersNf_loop\n"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(num));
}

/*
================
RalphVu0RotTransPers

Turns v1 by m0 and projects it, as whole numbers with 4 bits behind the point; mode: whether z and w have none. Returns 1 / w
================
*/
float RalphVu0RotTransPers(int *v0, float (*m0)[4], float *v1, int mode)
{
    float ret;    // a result of the assembly, which never sets it
    float retarray[4];

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%2)\n"
        "lqc2         vf5, 0x10(%2)\n"
        "lqc2         vf6, 0x20(%2)\n"
        "lqc2         vf7, 0x30(%2)\n"
        "lqc2         vf8, 0x0(%3)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "vdiv         Q, vf0w, vf9w\n"
        "vwaitq\n"
        "vmulq.xyz    vf9, vf9, Q\n"
        "vftoi4.xyzw  vf10, vf9\n"
        "vmulq.w      vf11, vf0, Q\n"
        "sqc2         vf11, 0x0(%5)\n"
        "beqz         %4, _rotTP\n"
        "vftoi0.zw    vf10, vf9\n"
    "_rotTP:\n"
        "sqc2         vf10, 0x0(%1)\n"
        : "=r"(ret) : "r"(v0), "r"(m0), "r"(v1), "r"(mode), "r"(retarray));

    return retarray[3];
}

/*
================
RalphVu0RotTransPersFloat

Turns v1 by m0 and projects it. Returns 1 / w
================
*/
float RalphVu0RotTransPersFloat(float *v0, float (*m0)[4], float *v1)
{
    float ret;    // a result of the assembly, which never sets it
    float retarray[4];

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%2)\n"
        "lqc2         vf5, 0x10(%2)\n"
        "lqc2         vf6, 0x20(%2)\n"
        "lqc2         vf7, 0x30(%2)\n"
        "lqc2         vf8, 0x0(%3)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf0w\n"
        "vdiv         Q, vf0w, vf9w\n"
        "vwaitq\n"
        "vmulq.xyz    vf9, vf9, Q\n"
        "vmulq.w      vf11, vf0, Q\n"
        "sqc2         vf11, 0x0(%4)\n"
        "sqc2         vf9, 0x0(%1)\n"
        : "=r"(ret) : "r"(v0), "r"(m0), "r"(v1), "r"(retarray));

    return retarray[3];
}

/*
================
pxMath_NormalizeLength

v0 = v1 with the length 1 in x, y and z; w is copied. Returns the length of v1
================
*/
float pxMath_NormalizeLength(float *v0, float *v1)
{
    float fLen[4];

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "vmul.xyz     vf5, vf4, vf4\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "vsqrt        Q, vf5x\n"
        "vwaitq\n"
        "vaddq.x      vf7, vf0, Q\n"
        "vaddq.x      vf5, vf0, Q\n"
        "vdiv         Q, vf0w, vf5x\n"
        "vsub.xyzw    vf6, vf0, vf0\n"
        "vmove.w      vf6, vf4\n"
        "vwaitq\n"
        "vmulq.xyz    vf6, vf4, Q\n"
        "sqc2         vf6, 0x0(%0)\n"
        "sqc2         vf7, 0x0(%2)\n"
        : : "r"(v0), "r"(v1), "r"(fLen));

    return fLen[0];
}

/*
================
RalphVu0DecomposeMatrix

Angles from three elements of a matrix. guess: right only when at most one of the angles isn't 0
================
*/
void RalphVu0DecomposeMatrix(float (*m0)[4], float *vec)
{
    vec[0] = asinf(-m0[1][2]);
    vec[1] = asinf(m0[0][2]);
    vec[2] = acosf(m0[0][0]);
}

/*
================
pxMath_SetTranslation
================
*/
void pxMath_SetTranslation(float (*matrix)[4], float *trans)
{
    matrix[3][0] = trans[0];
    matrix[3][1] = trans[1];
    matrix[3][2] = trans[2];
}

/*
================
pxMath_GetTranslation
================
*/
void pxMath_GetTranslation(float *trans, float (*matrix)[4])
{
    trans[0] = matrix[3][0];
    trans[1] = matrix[3][1];
    trans[2] = matrix[3][2];
}

/*
================
pxMath_ApplyMatrix

v0 = m0 * v1
================
*/
void pxMath_ApplyMatrix(float *v0, float (*m0)[4], float *v1)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "lqc2         vf8, 0x0(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "sqc2         vf9, 0x0(%0)\n"
        : : "r"(v0), "r"(m0), "r"(v1));
}

/*
================
pxMath_MulMatrix

m0 = m1 * m2
================
*/
void pxMath_MulMatrix(float (*m0)[4], float (*m1)[4], float (*m2)[4])
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "li           $7, 4\n"
    "_loopMulMatrix:\n"
        "lqc2         vf8, 0x0(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "sqc2         vf9, 0x0(%0)\n"
        "addi         $7, $7, -1\n"
        "addi         %2, %2, 0x10\n"
        "addi         %0, %0, 0x10\n"
        "bne          $0, $7, _loopMulMatrix\n"
        : : "r"(m0), "r"(m1), "r"(m2) : "$7");
}

/*
================
pxMath_OuterProduct

v0 = v1 x v2; w becomes 0
================
*/
void pxMath_OuterProduct(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vopmula.xyz  ACC, vf4, vf5\n"
        "vopmsub.xyz  vf6, vf5, vf4\n"
        "vsub.w       vf6, vf6, vf6\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
pxMath_InnerProduct

The dot product of v0 and v1, without w
================
*/
float pxMath_InnerProduct(float *v0, float *v1)
{
    float ret;    // our name

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vmul.xyz     vf5, vf4, vf5\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "qmfc2        $2, vf5\n"
        "mtc1         $2, %0\n"
        : "=f"(ret) : "r"(v0), "r"(v1) : "$2");

    return ret;
}

/*
================
pxMath_Normalize

v0 = v1 with the length 1 in x, y and z; w is copied
================
*/
void pxMath_Normalize(float *v0, float *v1)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "vmul.xyz     vf5, vf4, vf4\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "vrsqrt       Q, vf0w, vf5x\n"
        "vsub.xyzw    vf6, vf0, vf0\n"
        "vaddw.xyzw   vf6, vf6, vf4w\n"
        "vwaitq\n"
        "vmulq.xyz    vf6, vf4, Q\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

/*
================
func_001B44D8

v0 = v1 with the length 1 in x, y and z; w is divided by the length, too
================
*/
void func_001B44D8(float *v0, float *v1)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "vmul.xyz     vf5, vf4, vf4\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "vrsqrt       Q, vf0w, vf5x\n"
        "vwaitq\n"
        "vmulq.xyzw   vf6, vf4, Q\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

/*
================
pxMath_TransposeMatrix

m0 = m1 with rows and columns exchanged
================
*/
void pxMath_TransposeMatrix(float (*m0)[4], float (*m1)[4])
{
    __asm__ __volatile__(
        "lq           $8, 0x0(%1)\n"
        "lq           $9, 0x10(%1)\n"
        "lq           $10, 0x20(%1)\n"
        "lq           $11, 0x30(%1)\n"
        "pextlw       $12, $9, $8\n"
        "pextuw       $13, $9, $8\n"
        "pextlw       $14, $11, $10\n"
        "pextuw       $15, $11, $10\n"
        "pcpyld       $8, $14, $12\n"
        "pcpyud       $9, $12, $14\n"
        "pcpyld       $10, $15, $13\n"
        "pcpyud       $11, $13, $15\n"
        "sq           $8, 0x0(%0)\n"
        "sq           $9, 0x10(%0)\n"
        "sq           $10, 0x20(%0)\n"
        "sq           $11, 0x30(%0)\n"
        : : "r"(m0), "r"(m1) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

/*
================
pxMath_InverseMatrix

m0 = the inverse of m1, for a matrix that only turns and moves
================
*/
void pxMath_InverseMatrix(float (*m0)[4], float (*m1)[4])
{
    __asm__ __volatile__(
        "lq           $8, 0x0(%1)\n"
        "lq           $9, 0x10(%1)\n"
        "lq           $10, 0x20(%1)\n"
        "lqc2         vf4, 0x30(%1)\n"
        "vmove.xyzw   vf5, vf4\n"
        "vsub.xyz     vf4, vf4, vf4\n"
        "vmove.xyzw   vf9, vf4\n"
        "qmfc2        $11, vf4\n"
        "pextlw       $12, $9, $8\n"
        "pextuw       $13, $9, $8\n"
        "pextlw       $14, $11, $10\n"
        "pextuw       $15, $11, $10\n"
        "pcpyld       $8, $14, $12\n"
        "pcpyud       $9, $12, $14\n"
        "pcpyld       $10, $15, $13\n"
        "qmtc2        $8, vf6\n"
        "qmtc2        $9, vf7\n"
        "qmtc2        $10, vf8\n"
        "vmulax.xyz   ACC, vf6, vf5x\n"
        "vmadday.xyz  ACC, vf7, vf5y\n"
        "vmaddz.xyz   vf4, vf8, vf5z\n"
        "vsub.xyz     vf4, vf9, vf4\n"
        "sq           $8, 0x0(%0)\n"
        "sq           $9, 0x10(%0)\n"
        "sq           $10, 0x20(%0)\n"
        "sqc2         vf4, 0x30(%0)\n"
        : : "r"(m0), "r"(m1) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

/*
================
pxMath_AddVector

v0 = v1 + v2
================
*/
void pxMath_AddVector(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vadd.xyzw    vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
func_001B45D0

v0 = v1 + v2 in x, y and z. BUG: w becomes what the register vf6 still had from the function before
================
*/
void func_001B45D0(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vadd.xyz     vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
pxMath_SubVector

v0 = v1 - v2
================
*/
void pxMath_SubVector(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vsub.xyzw    vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
func_001B4600

v0 = v1 - v2 in x, y and z. BUG: w becomes what the register vf6 still had from the function before
================
*/
void func_001B4600(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vsub.xyz     vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
pxMath_MulVector

v0 = v1 * v2, each element by itself
================
*/
void pxMath_MulVector(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vmul.xyzw    vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
func_001B4630

v0 = v1 * v2 in x, y and z. BUG: w becomes what the register vf6 still had from the function before
================
*/
void func_001B4630(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vmul.xyz     vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
pxMath_MulVector

v0 = v0 * v1, each element by itself
================
*/
void pxMath_MulVector(float *v0, float *v1)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%0)\n"
        "lqc2         vf5, 0x0(%1)\n"
        "vmul.xyzw    vf4, vf4, vf5\n"
        "sqc2         vf4, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

/*
================
pxMath_ScaleVector

v0 = v0 * t
================
*/
void pxMath_ScaleVector(float *v0, float t)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%0)\n"
        "mfc1         $8, %1\n"
        "qmtc2        $8, vf5\n"
        "vmulx.xyzw   vf6, vf4, vf5x\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "f"(t) : "$8");
}

/*
================
func_001B4680

v0 = the smaller one of v1 and v2 in each component
================
*/
void func_001B4680(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vmini.xyzw   vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
func_001B4698

v0 = the larger one of v1 and v2 in each component
================
*/
void func_001B4698(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vmax.xyzw    vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

/*
================
pxMath_MulMatrix

m0 = m1 * m0
================
*/
void pxMath_MulMatrix(float (*m0)[4], float (*m1)[4])
{
    PX_ASSERT(m0 == m1, 774);    // BUG: it should be !=: the assembly works with two matrices, and with the same one twice the result is wrong

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "li           $7, 4\n"
    "FOR_EACH_ROW_IN_MO:\n"
        "lqc2         vf8, 0x0(%0)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "sqc2         vf9, 0x0(%0)\n"
        "addi         $7, $7, -1\n"
        "addi         %0, %0, 0x10\n"
        "bne          $0, $7, FOR_EACH_ROW_IN_MO\n"
        : : "r"(m0), "r"(m1) : "$7");
}

/*
================
func_001B4750

v0 = v0 - v1
================
*/
void func_001B4750(float *v0, float *v1)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%0)\n"
        "lqc2         vf5, 0x0(%1)\n"
        "vsub.xyzw    vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

/*
================
func_001B4768

v0 = v0 + v1
================
*/
void func_001B4768(float *v0, float *v1)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%0)\n"
        "lqc2         vf5, 0x0(%1)\n"
        "vadd.xyzw    vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

/*
================
pxMath_Normalize

Gives v0 the length 1 in x, y and z
================
*/
void pxMath_Normalize(float *v0)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%0)\n"
        "vmul.xyz     vf5, vf4, vf4\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "vrsqrt       Q, vf0w, vf5x\n"
        "vmove.w      vf6, vf4\n"
        "vwaitq\n"
        "vmulq.xyz    vf6, vf4, Q\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0));
}

/*
================
pxMath_TransMatrix

Moves m0 by tv
================
*/
void pxMath_TransMatrix(float (*m0)[4], float *tv)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x30(%0)\n"
        "vadd.xyz     vf5, vf5, vf4\n"
        "sqc2         vf5, 0x30(%0)\n"
        : : "r"(m0), "r"(tv));
}

/*
================
pxMath_RotMatrixX

Turns m0 by rx around the x axis
================
*/
void pxMath_RotMatrixX(float (*m0)[4], float rx)
{
    __asm__ __volatile__(
        "mtc1         $0, $f0\n"
        "c.lt.s       %1, $f0\n"
        "li.s         $f0, 1.57079637050628662109375\n"
        "bc1f         MB_ROTMATRIX_X_01\n"
        "add.s        %1, $f0, %1\n"
        "li           $7, 1\n"
        "j            MB_ROTMATRIX_X_02\n"
    "MB_ROTMATRIX_X_01:\n"
        "sub.s        %1, $f0, %1\n"
        "move         $7, $0\n"
    "MB_ROTMATRIX_X_02:\n"
        "mfc1         $8, %1\n"
        "qmtc2        $8, vf6\n"
        "move         $6, $31\n"
        "jal          _sceVu0ecossin\n"
        "move         $31, $6\n"
        "vmove.xyzw   vf6, vf5\n"
        "vmove.xyzw   vf7, vf5\n"
        "vmove.xyzw   vf8, vf5\n"
        "vmove.xyzw   vf9, vf5\n"
        "vaddw.x      vf6, vf5, vf0w\n"
        "vaddw.w      vf9, vf5, vf0w\n"
        "vsub.zw      vf4, vf4, vf4\n"
        "vaddx.z      vf7, vf5, vf4x\n"
        "vaddy.y      vf7, vf5, vf4y\n"
        "vsubx.y      vf8, vf5, vf4x\n"
        "vaddy.z      vf8, vf5, vf4y\n"
        "li           $7, 4\n"
    "MB_LOOPROTMATRIX_X:\n"
        "lqc2         vf4, 0x0(%0)\n"
        "vmulax.xyzw  ACC, vf6, vf4x\n"
        "vmadday.xyzw ACC, vf7, vf4y\n"
        "vmaddaz.xyzw ACC, vf8, vf4z\n"
        "vmaddw.xyzw  vf5, vf9, vf4w\n"
        "sqc2         vf5, 0x0(%0)\n"
        "addi         $7, $7, -1\n"
        "addi         %0, %0, 0x10\n"
        "bne          $0, $7, MB_LOOPROTMATRIX_X\n"
        : : "r"(m0), "f"(rx) : "$6", "$7", "$8", "$f0");
}

/*
================
pxMath_RotMatrixY

Turns m0 by ry around the y axis
================
*/
void pxMath_RotMatrixY(float (*m0)[4], float ry)
{
    __asm__ __volatile__(
        "mtc1         $0, $f0\n"
        "c.lt.s       %1, $f0\n"
        "li.s         $f0, 1.57079637050628662109375\n"
        "bc1f         MB_ROTMATRIX_Y_01\n"
        "add.s        %1, $f0, %1\n"
        "li           $7, 1\n"
        "j            MB_ROTMATRIX_Y_02\n"
    "MB_ROTMATRIX_Y_01:\n"
        "sub.s        %1, $f0, %1\n"
        "move         $7, $0\n"
    "MB_ROTMATRIX_Y_02:\n"
        "mfc1         $8, %1\n"
        "qmtc2        $8, vf6\n"
        "move         $6, $31\n"
        "jal          _sceVu0ecossin\n"
        "move         $31, $6\n"
        "vmove.xyzw   vf6, vf5\n"
        "vmove.xyzw   vf7, vf5\n"
        "vmove.xyzw   vf8, vf5\n"
        "vmove.xyzw   vf9, vf5\n"
        "vaddw.y      vf7, vf5, vf0w\n"
        "vaddw.w      vf9, vf5, vf0w\n"
        "vsub.zw      vf4, vf4, vf4\n"
        "vsubx.z      vf6, vf5, vf4x\n"
        "vaddy.x      vf6, vf5, vf4y\n"
        "vaddx.x      vf8, vf5, vf4x\n"
        "vaddy.z      vf8, vf5, vf4y\n"
        "li           $7, 4\n"
    "MB_LOOPROTMATRIX_Y:\n"
        "lqc2         vf4, 0x0(%0)\n"
        "vmulax.xyzw  ACC, vf6, vf4x\n"
        "vmadday.xyzw ACC, vf7, vf4y\n"
        "vmaddaz.xyzw ACC, vf8, vf4z\n"
        "vmaddw.xyzw  vf5, vf9, vf4w\n"
        "sqc2         vf5, 0x0(%0)\n"
        "addi         $7, $7, -1\n"
        "addi         %0, %0, 0x10\n"
        "bne          $0, $7, MB_LOOPROTMATRIX_Y\n"
        : : "r"(m0), "f"(ry) : "$6", "$7", "$8", "$f0");
}

/*
================
pxMath_RotMatrixZ

Turns m0 by rz around the z axis
================
*/
void pxMath_RotMatrixZ(float (*m0)[4], float rz)
{
    __asm__ __volatile__(
        "mtc1         $0, $f0\n"
        "c.lt.s       %1, $f0\n"
        "li.s         $f0, 1.57079637050628662109375\n"
        "bc1f         MB_ROTMATRIX_Z_01\n"
        "add.s        %1, $f0, %1\n"
        "li           $7, 1\n"
        "j            MB_ROTMATRIX_Z_02\n"
    "MB_ROTMATRIX_Z_01:\n"
        "sub.s        %1, $f0, %1\n"
        "move         $7, $0\n"
    "MB_ROTMATRIX_Z_02:\n"
        "mfc1         $8, %1\n"
        "qmtc2        $8, vf6\n"
        "move         $6, $31\n"
        "jal          _sceVu0ecossin\n"
        "move         $31, $6\n"
        "vmove.xyzw   vf6, vf5\n"
        "vmove.xyzw   vf7, vf5\n"
        "vmove.xyzw   vf9, vf0\n"
        "vsub.xyz     vf9, vf9, vf9\n"
        "vmr32.xyzw   vf8, vf9\n"
        "vsub.zw      vf4, vf4, vf4\n"
        "vaddx.y      vf6, vf5, vf4x\n"
        "vaddy.x      vf6, vf5, vf4y\n"
        "vsubx.x      vf7, vf5, vf4x\n"
        "vaddy.y      vf7, vf5, vf4y\n"
        "li           $7, 4\n"
    "MB_LOOPROTMATRIX_Z:\n"
        "lqc2         vf4, 0x0(%0)\n"
        "vmulax.xyzw  ACC, vf6, vf4x\n"
        "vmadday.xyzw ACC, vf7, vf4y\n"
        "vmaddaz.xyzw ACC, vf8, vf4z\n"
        "vmaddw.xyzw  vf5, vf9, vf4w\n"
        "sqc2         vf5, 0x0(%0)\n"
        "addi         $7, $7, -1\n"
        "addi         %0, %0, 0x10\n"
        "bne          $0, $7, MB_LOOPROTMATRIX_Z\n"
        : : "r"(m0), "f"(rz) : "$6", "$7", "$8", "$f0");
}

/*
================
pxMath_RotMatrix

Turns m0 around z, then y, then x
================
*/
void pxMath_RotMatrix(float (*m0)[4], float *rot)
{
    pxMath_RotMatrixZ(m0, rot[2]);
    pxMath_RotMatrixY(m0, rot[1]);
    pxMath_RotMatrixX(m0, rot[0]);
}

/*
================
func_001B4A28

m0 = m1, row by row
================
*/
void func_001B4A28(float (*m0)[4], float (*m1)[4])
{
    int i;

    for (i = 0; i < 4; i++)
    {
        pxMath_CopyVector(m0[i], m1[i]);
    }
}

/*
================
pxMath_ScaleVector

v0 = v1 * t
================
*/
void pxMath_ScaleVector(float *v0, float *v1, float t)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "mfc1         $8, %2\n"
        "qmtc2        $8, vf5\n"
        "vmulx.xyzw   vf6, vf4, vf5x\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "f"(t) : "$8");
}

/*
================
pxMath_TransMatrix

m0 = m1 moved by tv
================
*/
void pxMath_TransMatrix(float (*m0)[4], float (*m1)[4], float *tv)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%2)\n"
        "lqc2         vf5, 0x30(%1)\n"
        "lq           $7, 0x0(%1)\n"
        "lq           $8, 0x10(%1)\n"
        "lq           $9, 0x20(%1)\n"
        "vadd.xyz     vf5, vf5, vf4\n"
        "sq           $7, 0x0(%0)\n"
        "sq           $8, 0x10(%0)\n"
        "sq           $9, 0x20(%0)\n"
        "sqc2         vf5, 0x30(%0)\n"
        : : "r"(m0), "r"(m1), "r"(tv) : "$7", "$8", "$9");
}

/*
================
pxMath_CopyVector

v0 = v1
================
*/
void pxMath_CopyVector(float *v0, float *v1)
{
    __asm__ __volatile__(
        "lq           $6, 0x0(%1)\n"
        "sq           $6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1) : "$6");
}

/*
================
pxMath_FTOI0Vector

v0 = v1 as whole numbers
================
*/
void pxMath_FTOI0Vector(int *v0, float *v1)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "vftoi0.xyzw  vf5, vf4\n"
        "sqc2         vf5, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

/*
================
pxMath_ITOF0Vector

v0 = v1 as floats
================
*/
void pxMath_ITOF0Vector(float *v0, int *v1)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "vitof0.xyzw  vf5, vf4\n"
        "sqc2         vf5, 0x0(%0)\n"
        : : "r"(v0), "r"(v1));
}

/*
================
pxMath_UnitMatrix

m0 = the matrix that changes nothing
================
*/
void pxMath_UnitMatrix(float (*m0)[4])
{
    __asm__ __volatile__(
        "vsub.xyzw    vf4, vf0, vf0\n"
        "vadd.w       vf4, vf4, vf0\n"
        "vmr32.xyzw   vf5, vf4\n"
        "vmr32.xyzw   vf6, vf5\n"
        "vmr32.xyzw   vf7, vf6\n"
        "sqc2         vf4, 0x30(%0)\n"
        "sqc2         vf5, 0x20(%0)\n"
        "sqc2         vf6, 0x10(%0)\n"
        "sqc2         vf7, 0x0(%0)\n"
        : : "r"(m0));
}

/*
================
_sceVu0ecossin

Sine and cosine for the pxMath_RotMatrix functions, after Sony's. It takes the angle from vf6, not from t, and the sign of the cosine from $7, and
leaves the two in vf4
================
*/
void _sceVu0ecossin(float t)
{
    __asm__ __volatile__(
        ".data\n"
        ".align 4\n"
        // near 1/9!, -1/7!, 1/5! and -1/3!: the factors of the series
    "S5432: .word 0x362E9C14, 0xB94FB21F, 0x3C08873E, 0xBE2AAAA4\n"
        ".text\n"
        "la           $8, S5432\n"
        "lqc2         vf5, 0x0($8)\n"
        "vmr32.w      vf6, vf6\n"
        "vaddx.x      vf4, vf0, vf6x\n"
        "vmul.x       vf6, vf6, vf6\n"
        "vmulx.yzw    vf4, vf4, vf0x\n"
        "vmulw.xyzw   vf8, vf5, vf6w\n"
        "vsub.xyzw    vf5, vf0, vf0\n"
        "vmulx.xyzw   vf8, vf8, vf6x\n"
        "vmulx.xyz    vf8, vf8, vf6x\n"
        "vaddw.x      vf4, vf4, vf8w\n"
        "vmulx.xy     vf8, vf8, vf6x\n"
        "vaddz.x      vf4, vf4, vf8z\n"
        "vmulx.x      vf8, vf8, vf6x\n"
        "vaddy.x      vf4, vf4, vf8y\n"
        "vaddx.x      vf4, vf4, vf8x\n"
        "vaddx.xy     vf4, vf5, vf4x\n"
        "vmul.x       vf7, vf4, vf4\n"
        "vsubx.w      vf7, vf0, vf7x\n"
        "vsqrt        Q, vf7w\n"
        "vwaitq\n"
        "vaddq.x      vf7, vf0, Q\n"
        "bnez         $7, _ecossin_01\n"
        "vaddx.x      vf4, vf5, vf7x\n"
        "b            _ecossin_02\n"
    "_ecossin_01:\n"
        "vsubx.x      vf4, vf5, vf7x\n"
    "_ecossin_02:\n"
        : : : "$8");
}

/*
================
pxMath_RotMatrixZ

m0 = m1 turned by rz around the z axis
================
*/
void pxMath_RotMatrixZ(float (*m0)[4], float (*m1)[4], float rz)
{
    __asm__ __volatile__(
        "mtc1         $0, $f0\n"
        "c.lt.s       %2, $f0\n"
        "li.s         $f0, 1.57079637050628662109375\n"
        "bc1f         _RotMatrixZ_01\n"
        "add.s        %2, $f0, %2\n"
        "li           $7, 1\n"
        "j            _RotMatrixZ_02\n"
    "_RotMatrixZ_01:\n"
        "sub.s        %2, $f0, %2\n"
        "move         $7, $0\n"
    "_RotMatrixZ_02:\n"
        "mfc1         $8, %2\n"
        "qmtc2        $8, vf6\n"
        "move         $6, $31\n"
        "jal          _sceVu0ecossin\n"
        "move         $31, $6\n"
        "vmove.xyzw   vf6, vf5\n"
        "vmove.xyzw   vf7, vf5\n"
        "vmove.xyzw   vf9, vf0\n"
        "vsub.xyz     vf9, vf9, vf9\n"
        "vmr32.xyzw   vf8, vf9\n"
        "vsub.zw      vf4, vf4, vf4\n"
        "vaddx.y      vf6, vf5, vf4x\n"
        "vaddy.x      vf6, vf5, vf4y\n"
        "vsubx.x      vf7, vf5, vf4x\n"
        "vaddy.y      vf7, vf5, vf4y\n"
        "li           $7, 4\n"
    "_loopRotMatrixZ:\n"
        "lqc2         vf4, 0x0(%1)\n"
        "vmulax.xyzw  ACC, vf6, vf4x\n"
        "vmadday.xyzw ACC, vf7, vf4y\n"
        "vmaddaz.xyzw ACC, vf8, vf4z\n"
        "vmaddw.xyzw  vf5, vf9, vf4w\n"
        "sqc2         vf5, 0x0(%0)\n"
        "addi         $7, $7, -1\n"
        "addi         %1, %1, 0x10\n"
        "addi         %0, %0, 0x10\n"
        "bne          $0, $7, _loopRotMatrixZ\n"
        : : "r"(m0), "r"(m1), "f"(rz) : "$6", "$7", "$8", "$f0");
}

/*
================
pxMath_RotMatrixX

m0 = m1 turned by rx around the x axis
================
*/
void pxMath_RotMatrixX(float (*m0)[4], float (*m1)[4], float rx)
{
    __asm__ __volatile__(
        "mtc1         $0, $f0\n"
        "c.lt.s       %2, $f0\n"
        "li.s         $f0, 1.57079637050628662109375\n"
        "bc1f         _RotMatrixX_01\n"
        "add.s        %2, $f0, %2\n"
        "li           $7, 1\n"
        "j            _RotMatrixX_02\n"
    "_RotMatrixX_01:\n"
        "sub.s        %2, $f0, %2\n"
        "move         $7, $0\n"
    "_RotMatrixX_02:\n"
        "mfc1         $8, %2\n"
        "qmtc2        $8, vf6\n"
        "move         $6, $31\n"
        "jal          _sceVu0ecossin\n"
        "move         $31, $6\n"
        "vmove.xyzw   vf6, vf5\n"
        "vmove.xyzw   vf7, vf5\n"
        "vmove.xyzw   vf8, vf5\n"
        "vmove.xyzw   vf9, vf5\n"
        "vaddw.x      vf6, vf5, vf0w\n"
        "vaddw.w      vf9, vf5, vf0w\n"
        "vsub.zw      vf4, vf4, vf4\n"
        "vaddx.z      vf7, vf5, vf4x\n"
        "vaddy.y      vf7, vf5, vf4y\n"
        "vsubx.y      vf8, vf5, vf4x\n"
        "vaddy.z      vf8, vf5, vf4y\n"
        "li           $7, 4\n"
    "_loopRotMatrixX:\n"
        "lqc2         vf4, 0x0(%1)\n"
        "vmulax.xyzw  ACC, vf6, vf4x\n"
        "vmadday.xyzw ACC, vf7, vf4y\n"
        "vmaddaz.xyzw ACC, vf8, vf4z\n"
        "vmaddw.xyzw  vf5, vf9, vf4w\n"
        "sqc2         vf5, 0x0(%0)\n"
        "addi         $7, $7, -1\n"
        "addi         %1, %1, 0x10\n"
        "addi         %0, %0, 0x10\n"
        "bne          $0, $7, _loopRotMatrixX\n"
        : : "r"(m0), "r"(m1), "f"(rx) : "$6", "$7", "$8", "$f0");
}

/*
================
func_001B4D28

The length of v0 in x, y and z, as pxMath_VectorLength
================
*/
float func_001B4D28(float *v0)
{
    float ret;

    __asm__ __volatile__(
        "lqc2         vf5, 0x0(%1)\n"
        "vmul.xyz     vf5, vf5, vf5\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "vsqrt        Q, vf5x\n"
        "vwaitq\n"
        "vaddq.xyz    vf5, vf0, Q\n"
        "qmfc2        $8, vf5\n"
        "mtc1         $8, %0\n"
        : "=f"(ret) : "r"(v0) : "$8");

    return ret;
}

/*
================
pxMath_RotMatrixY

m0 = m1 turned by ry around the y axis
================
*/
void pxMath_RotMatrixY(float (*m0)[4], float (*m1)[4], float ry)
{
    __asm__ __volatile__(
        "mtc1         $0, $f0\n"
        "c.lt.s       %2, $f0\n"
        "li.s         $f0, 1.57079637050628662109375\n"
        "bc1f         _RotMatrixY_01\n"
        "add.s        %2, $f0, %2\n"
        "li           $7, 1\n"
        "j            _RotMatrixY_02\n"
    "_RotMatrixY_01:\n"
        "sub.s        %2, $f0, %2\n"
        "move         $7, $0\n"
    "_RotMatrixY_02:\n"
        "mfc1         $8, %2\n"
        "qmtc2        $8, vf6\n"
        "move         $6, $31\n"
        "jal          _sceVu0ecossin\n"
        "move         $31, $6\n"
        "vmove.xyzw   vf6, vf5\n"
        "vmove.xyzw   vf7, vf5\n"
        "vmove.xyzw   vf8, vf5\n"
        "vmove.xyzw   vf9, vf5\n"
        "vaddw.y      vf7, vf5, vf0w\n"
        "vaddw.w      vf9, vf5, vf0w\n"
        "vsub.zw      vf4, vf4, vf4\n"
        "vsubx.z      vf6, vf5, vf4x\n"
        "vaddy.x      vf6, vf5, vf4y\n"
        "vaddx.x      vf8, vf5, vf4x\n"
        "vaddy.z      vf8, vf5, vf4y\n"
        "li           $7, 4\n"
    "_loopRotMatrixY:\n"
        "lqc2         vf4, 0x0(%1)\n"
        "vmulax.xyzw  ACC, vf6, vf4x\n"
        "vmadday.xyzw ACC, vf7, vf4y\n"
        "vmaddaz.xyzw ACC, vf8, vf4z\n"
        "vmaddw.xyzw  vf5, vf9, vf4w\n"
        "sqc2         vf5, 0x0(%0)\n"
        "addi         $7, $7, -1\n"
        "addi         %1, %1, 0x10\n"
        "addi         %0, %0, 0x10\n"
        "bne          $0, $7, _loopRotMatrixY\n"
        : : "r"(m0), "r"(m1), "f"(ry) : "$6", "$7", "$8", "$f0");
}

/*
================
pxMath_RotMatrix

m0 = m1, turned around z, then y, then x
================
*/
void pxMath_RotMatrix(float (*m0)[4], float (*m1)[4], float *rot)
{
    pxMath_RotMatrixZ(m0, m1, rot[2]);
    pxMath_RotMatrixY(m0, m0, rot[1]);
    pxMath_RotMatrixX(m0, m0, rot[0]);
}

/*
================
pxMath_LightColorMatrix

The matrix that turns the brightness of three lights into a colour: c0 to c2 are the colours of the lights, a that of the surroundings
================
*/
void pxMath_LightColorMatrix(float (*m)[4], float *c0, float *c1, float *c2, float *a)
{
    *(FVECTOR *) m[0] = *(FVECTOR *) c0;
    *(FVECTOR *) m[1] = *(FVECTOR *) c1;
    *(FVECTOR *) m[2] = *(FVECTOR *) c2;
    *(FVECTOR *) m[3] = *(FVECTOR *) a;
    pxMath_TransposeMatrix(m, m);
}

/*
================
pxMath_RotTransPers

Turns v1 by m0 and projects it, as whole numbers with 4 bits behind the point; mode: whether z and w have none
================
*/
void pxMath_RotTransPers(int *v0, float (*m0)[4], float *v1, int mode)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "lqc2         vf8, 0x0(%2)\n"
        "vmulax.xyzw  ACC, vf4, vf8x\n"
        "vmadday.xyzw ACC, vf5, vf8y\n"
        "vmaddaz.xyzw ACC, vf6, vf8z\n"
        "vmaddw.xyzw  vf9, vf7, vf8w\n"
        "vdiv         Q, vf0w, vf9w\n"
        "vwaitq\n"
        "vmulq.xyz    vf9, vf9, Q\n"
        "vftoi4.xyzw  vf10, vf9\n"
        "beqz         %3, _rotTP2\n"
        "vftoi0.zw    vf10, vf9\n"
    "_rotTP2:\n"
        "sqc2         vf10, 0x0(%0)\n"
        : : "r"(v0), "r"(m0), "r"(v1), "r"(mode));
}

/*
================
pxMath_RotateVector

v0 = v1, turned by the angles vAng
================
*/
void pxMath_RotateVector(float *v0, float *v1, float *vAng)
{
    float rotmat[4][4];
    float matunit[4][4];

    pxMath_UnitMatrix(matunit);
    pxMath_RotMatrix(rotmat, matunit, vAng);
    pxMath_ApplyMatrix(v0, rotmat, v1);
}

/*
================
pxMath_ScaleMatrix

Makes m0 a matrix that scales by v0
================
*/
void pxMath_ScaleMatrix(float (*m0)[4], float *v0)
{
    memset(m0, 0, sizeof(float[4][4]));

    m0[0][0] = v0[0];
    m0[1][1] = v0[1];
    m0[2][2] = v0[2];
    m0[3][3] = v0[3];
}

/*
================
pxMath_VectorLength
================
*/
float pxMath_VectorLength(float *v0)
{
    return sqrtf(v0[0] * v0[0] + v0[1] * v0[1] + v0[2] * v0[2]);
}

/*
================
PS2Math_RotateUV

Turns a place in a texture around the texture's middle, which is at 0.5, 0.5. fAngle: in degrees
================
*/
void PS2Math_RotateUV(float fAngle, float *t0, float *d0)
{
    float temp[2];
    float fSin;
    float fCos;

    temp[0] = d0[0] = t0[0] - 0.5f;
    temp[1] = d0[1] = t0[1] - 0.5f;

    fSin = sinf(fAngle * 0.0174532924f);
    fCos = cosf(fAngle * 0.0174532924f);

    d0[0] = temp[0] * fCos - temp[1] * fSin;
    d0[1] = temp[0] * fSin + temp[1] * fCos;

    d0[0] += 0.5f;
    d0[1] += 0.5f;
}

/*
================
tgtSideOfLine2D

On which side of a line a point lies, seen from above: 1 or -1
================
*/
int tgtSideOfLine2D(float *point, float *line_start, float *line_end)
{
    pxVec4f diff;
    pxVec4f line_vec;
    pxVec4f side_vec;    // our name
    float temp;

    pxMath_SubVector(line_vec, line_end, line_start);
    pxMath_SubVector(diff, point, line_start);

    // a vector that stands across the line
    func_001816F0(side_vec, line_vec);
    temp = side_vec[0];
    side_vec[0] = side_vec[2];
    side_vec[2] = -temp;
    pxMath_SetFVector(line_vec, side_vec[0], side_vec[1], side_vec[2], side_vec[3]);

    if (pxMath_DotProductVector(line_vec, diff) < 0.0f)
    {
        return -1;
    }
    return 1;
}

/*
================
tgtPoint2LineSquared

The distance of a point from a line, squared. The line goes on behind both of its ends
intersection: gets the place on the line that is nearest
================
*/
float tgtPoint2LineSquared(float *point, float *line_start, float *line_end, float *intersection)
{
    pxVec4f diff;
    pxVec4f tvec;
    pxVec4f line_vec;
    float line_length_squared;
    float offset;
    pxVec4f nearest_point_on_line;

    pxMath_SubVector(line_vec, line_end, line_start);
    pxMath_SubVector(diff, point, line_start);

    line_length_squared = pxMath_LengthSquaredVector(line_vec);
    if (line_length_squared < 1.0f)
    {
        return pxMath_LengthSquaredVector(diff);
    }

    offset = pxMath_DotProductVector(line_vec, diff) / line_length_squared;
    pxMath_ScaleVector(nearest_point_on_line, line_vec, offset);
    pxMath_AddVector(intersection, line_start, nearest_point_on_line);
    func_00181718(intersection);

    pxMath_SubVector(tvec, diff, nearest_point_on_line);
    return pxMath_LengthSquaredVector(tvec);
}

/*
================
tgtPoint2LineLimitedSquared

Like tgtPoint2LineSquared, for a line that can end
flags: 1: the line doesn't go on in front of its start, 2: nor behind its end
outside_f: gets -1 when the nearest place would lie in front of the start, 1 when it would lie behind the end, else 0
================
*/
float tgtPoint2LineLimitedSquared(float *point, float *line_start, float *line_end, float *intersection, int flags, int *outside_f)
{
    pxVec4f diff;
    pxVec4f tvec;
    pxVec4f line_vec;
    float line_length_squared;
    float offset;
    pxVec4f nearest_point_on_line;

    *outside_f = 0;

    pxMath_SubVector(line_vec, line_end, line_start);
    pxMath_SubVector(diff, point, line_start);

    line_length_squared = pxMath_LengthSquaredVector(line_vec);
    if (line_length_squared < 1.0f)
    {
        return pxMath_LengthSquaredVector(diff);
    }

    offset = pxMath_DotProductVector(line_vec, diff) / line_length_squared;

    if (offset < 0.0f)
    {
        if (flags & 1)
        {
            offset = 0.0f;
        }
        *outside_f = -1;
    }
    if (offset > 1.0f)
    {
        if (flags & 2)
        {
            offset = 1.0f;
        }
        *outside_f = 1;
    }

    pxMath_ScaleVector(nearest_point_on_line, line_vec, offset);
    pxMath_AddVector(intersection, line_start, nearest_point_on_line);
    func_00181718(intersection);

    pxMath_SubVector(tvec, point, intersection);
    return pxMath_LengthSquaredVector(tvec);
}

/*
================
tgtIntersectLineLineXZ

Tells whether two lines cross, seen from above
================
*/
int tgtIntersectLineLineXZ(float *start1, float *end1, float *start2, float *end2)
{
    if (tgtSideOfLine2D(start1, start2, end2) == tgtSideOfLine2D(end1, start2, end2)
            || tgtSideOfLine2D(start2, start1, end1) == tgtSideOfLine2D(end2, start1, end1))
    {
        return 0;
    }
    return 1;
}

/*
================
tgtGet_Camera_VectorFwd

BUG: doesn't give grCamera.vfwd but a row of the matrix in front of it. The three functions of this kind are all wrong by the size of a matrix. guess: when this file
was compiled, the structure had one matrix less
================
*/
void tgtGet_Camera_VectorFwd(float *fwdVec)
{
    pxMath_CopyVector(fwdVec, grCamera.World2TotalClip2[1]);
}

/*
================
tgtGet_Camera_VectorRight

BUG: gives a row of a matrix, not grCamera.vright: see tgtGet_Camera_VectorFwd
================
*/
void tgtGet_Camera_VectorRight(float *rightVec)
{
    pxMath_CopyVector(rightVec, grCamera.World2TotalClip2[2]);
}

/*
================
tgtGet_Camera_VectorUp

BUG: gives a row of a matrix, not grCamera.vup: see tgtGet_Camera_VectorFwd
================
*/
void tgtGet_Camera_VectorUp(float *upVec)
{
    pxMath_CopyVector(upVec, grCamera.World2TotalClip2[0]);
}

/*
================
tgtMake_Vector_Relative_Camera

Turns a place seen from the camera into a place in the world
================
*/
void tgtMake_Vector_Relative_Camera(float *output, float *input)
{
    float inv_matrix[4][4];

    ps2Init_Camera();
    pxMath_InverseMatrix(inv_matrix, grCamera.World2CameraView);
    pxMath_ApplyMatrix(output, inv_matrix, input);
}

/*
================
Get_Sub_Object_AnglesR

The rotation of a part of a model as three angles
================
*/
void Get_Sub_Object_AnglesR(tgt_Object_Type *object_p, int sub_num, float *vector)
{
    float matrix[4][4];

    Get_Sub_Object_MatrixNative(object_p, &matrix, sub_num, false, false);
    decompose_matrixZYX(matrix, vector);
}

/*
================
tgtTransMatrixW

m0 = m1 moved by tv; w is added as well
================
*/
void tgtTransMatrixW(float (*m0)[4], float (*m1)[4], float *tv)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%2)\n"
        "lqc2         vf5, 0x30(%1)\n"
        "lq           $7, 0x0(%1)\n"
        "lq           $8, 0x10(%1)\n"
        "lq           $9, 0x20(%1)\n"
        "vadd.xyzw    vf5, vf5, vf4\n"
        "sq           $7, 0x0(%0)\n"
        "sq           $8, 0x10(%0)\n"
        "sq           $9, 0x20(%0)\n"
        "sqc2         vf5, 0x30(%0)\n"
        : : "r"(m0), "r"(m1), "r"(tv) : "$7", "$8", "$9");
}
