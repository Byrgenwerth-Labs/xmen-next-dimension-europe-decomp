// ps2math.h -- inline versions of the vector functions of ps2math.cpp, calculated by vector unit 0
#ifndef PS2MATH_H
#define PS2MATH_H

/*
================
pxMath_InlineNormalize    // our name

v0 = v1 with the length 1 in x, y and z; w is copied
================
*/
inline void pxMath_InlineNormalize(float *v0, float *v1)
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
pxMath_InlineAddVector    // our name

v0 = v1 + v2
================
*/
inline void pxMath_InlineAddVector(float *v0, float *v1, float *v2)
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
pxMath_InlineSubVector    // our name

v0 = v1 - v2
================
*/
inline void pxMath_InlineSubVector(float *v0, float *v1, float *v2)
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
pxMath_InlineScaleVector    // our name

v0 = v1 * t
================
*/
inline void pxMath_InlineScaleVector(float *v0, float *v1, float t)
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
pxMath_InlineScaleVectorXYZ    // our name

v0 = v1 * t in x, y and z; w becomes 1
================
*/
inline void pxMath_InlineScaleVectorXYZ(float *v0, float *v1, float t)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "mfc1         $8, %2\n"
        "qmtc2        $8, vf5\n"
        "vmul.w       vf6, vf0, vf0\n"
        "vmulx.xyz    vf6, vf4, vf5x\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "f"(t) : "$8");
}

/*
================
pxMath_InlineCopyVector    // our name

v0 = v1
================
*/
inline void pxMath_InlineCopyVector(float *v0, float *v1)
{
    __asm__ __volatile__(
        "lq           $6, 0x0(%1)\n"
        "sq           $6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1) : "$6");
}

/*
================
pxMath_InlineAddVectorXYZ    // our name

v0 = v1 + v2 in x, y and z
================
*/
inline void pxMath_InlineAddVectorXYZ(float *v0, float *v1, float *v2)
{
    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x0(%2)\n"
        "vadd.xyz     vf6, vf4, vf5\n"
        "sqc2         vf6, 0x0(%0)\n"
        : : "r"(v0), "r"(v1), "r"(v2));
}

#endif
