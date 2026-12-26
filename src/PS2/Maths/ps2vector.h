// ps2vector.h -- vectors that the compiler keeps in the registers of vector unit 0, and inline functions for them. VU_VECTOR is in types.h
#ifndef PS2VECTOR_H
#define PS2VECTOR_H

// In these functions the constraint "j" asks the compiler for one of the 32 registers of the unit

/*
================
VU_SetVector    // our name

Makes a vector of four numbers
================
*/
inline VU_VECTOR VU_SetVector(float x, float y, float z, float w)
{
    VU_VECTOR v;

    __asm__(
        "pextlw       $8, %2, %1\n"
        "pextlw       $9, %4, %3\n"
        "pcpyld       $8, $9, $8\n"
        "qmtc2        $8, %0\n"
        : "=j"(v) : "r"(x), "r"(y), "r"(z), "r"(w) : "$8", "$9");
    return v;
}

/*
================
VU_LoadVector    // our name

Reads a vector
================
*/
inline VU_VECTOR VU_LoadVector(float *v0)
{
    VU_VECTOR v;

    __asm__ __volatile__(
        "lqc2         %0, 0x0(%1)\n"
        : "=j"(v) : "r"(v0));
    return v;
}

/*
================
VU_AddVector    // our name

v1 + v2
================
*/
inline VU_VECTOR VU_AddVector(VU_VECTOR v1, VU_VECTOR v2)
{
    VU_VECTOR v;

    __asm__(
        "vadd.xyzw    %0, %1, %2\n"
        : "=j"(v) : "j"(v1), "j"(v2));
    return v;
}

/*
================
VU_AddVectorW1    // our name

v1 + v2, with the number 1 in w. guess: that this is one function; its instructions are certain
================
*/
inline VU_VECTOR VU_AddVectorW1(VU_VECTOR v1, VU_VECTOR v2)
{
    VU_VECTOR v;

    __asm__(
        "vadd.xyzw    %0, %1, %2\n"
        "vmulw.w      %0, vf0, vf0w\n"
        : "=j"(v) : "j"(v1), "j"(v2));
    return v;
}

/*
================
VU_SubVector    // our name

v1 - v2
================
*/
inline VU_VECTOR VU_SubVector(VU_VECTOR v1, VU_VECTOR v2)
{
    VU_VECTOR v;

    __asm__(
        "vsub.xyzw    %0, %1, %2\n"
        : "=j"(v) : "j"(v1), "j"(v2));
    return v;
}

/*
================
VU_ScaleVector    // our name

v1 * t
================
*/
inline VU_VECTOR VU_ScaleVector(VU_VECTOR v1, float t)
{
    VU_VECTOR v;

    __asm__(
        "mfc1         $8, %2\n"
        "qmtc2        $8, vf5\n"
        "vmulx.xyzw   %0, %1, vf5x\n"
        : "=j"(v) : "j"(v1), "f"(t) : "$8", "vf5");
    return v;
}

/*
================
VU_DotProductVector    // our name

The scalar product of x, y and z
================
*/
inline float VU_DotProductVector(VU_VECTOR v1, VU_VECTOR v2)
{
    float t;

    __asm__ __volatile__(
        "vmul.xyz     vf5, %1, %2\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "qmfc2        $8, vf5\n"
        "mtc1         $8, %0\n"
        : "=f"(t) : "j"(v1), "j"(v2) : "$8", "vf5");
    return t;
}

/*
================
VU_LengthSquaredVector    // our name

The length in x, y and z, squared
================
*/
inline float VU_LengthSquaredVector(VU_VECTOR v)
{
    float t;

    __asm__ __volatile__(
        "vmul.xyz     vf5, %1, %1\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "qmfc2        $8, vf5\n"
        "mtc1         $8, %0\n"
        : "=f"(t) : "j"(v) : "$8", "vf5");
    return t;
}

/*
================
VU_Normalize    // our name

v1 with the length 1 in x, y and z; w is copied
================
*/
inline VU_VECTOR VU_Normalize(VU_VECTOR v1)
{
    VU_VECTOR v;

    __asm__ __volatile__(
        "vmul.xyz     vf5, %1, %1\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "vrsqrt       Q, vf0w, vf5x\n"
        "vmulw.w      %0, vf0, %1w\n"
        "vwaitq\n"
        "vmulq.xyz    %0, %1, Q\n"
        : "=j"(v) : "j"(v1) : "vf5");
    return v;
}

/*
================
VU_SetW1    // our name

v1 with the number 1 in w
================
*/
inline VU_VECTOR VU_SetW1(VU_VECTOR v1)
{
    __asm__(
        "vmulw.w      %0, vf0, vf0w\n"
        : "=j"(v1) : "0"(v1));
    return v1;
}

/*
================
VU_GetTranslation    // our name

How far a matrix moves
================
*/
inline VU_VECTOR VU_GetTranslation(float (*m0)[4])
{
    return VU_SetVector(m0[3][0], m0[3][1], m0[3][2], 1.0f);
}

/*
================
VU_ApplyMatrix    // our name

m0 * v1
================
*/
inline VU_VECTOR VU_ApplyMatrix(float (*m0)[4], VU_VECTOR v1)
{
    VU_VECTOR v;

    __asm__ __volatile__(
        "lqc2         vf4, 0x0(%1)\n"
        "lqc2         vf5, 0x10(%1)\n"
        "lqc2         vf6, 0x20(%1)\n"
        "lqc2         vf7, 0x30(%1)\n"
        "vmulax.xyzw  ACC, vf4, %2x\n"
        "vmadday.xyzw ACC, vf5, %2y\n"
        "vmaddaz.xyzw ACC, vf6, %2z\n"
        "vmaddw.xyzw  %0, vf7, %2w\n"
        : "=j"(v) : "r"(m0), "j"(v1) : "vf4", "vf5", "vf6", "vf7");
    return v;
}

/*
================
VU_TransMatrixW    // our name

m0 = m1 moved by tv; w is added as well. The same as tgtTransMatrixW
================
*/
inline void VU_TransMatrixW(float (*m0)[4], float (*m1)[4], VU_VECTOR tv)
{
    __asm__ __volatile__(
        "lqc2         vf5, 0x30(%1)\n"
        "lq           $7, 0x0(%1)\n"
        "lq           $8, 0x10(%1)\n"
        "lq           $9, 0x20(%1)\n"
        "vadd.xyzw    vf5, vf5, %2\n"
        "sq           $7, 0x0(%0)\n"
        "sq           $8, 0x10(%0)\n"
        "sq           $9, 0x20(%0)\n"
        "sqc2         vf5, 0x30(%0)\n"
        : : "r"(m0), "r"(m1), "j"(tv) : "$7", "$8", "$9", "vf5");
}

/*
================
VU_CrossProductVector    // our name

The vector product of x, y and z; w is 0
================
*/
inline VU_VECTOR VU_CrossProductVector(VU_VECTOR v1, VU_VECTOR v2)
{
    VU_VECTOR v;

    __asm__ __volatile__(
        "vopmula.xyz  ACC, %1, %2\n"
        "vopmsub.xyz  %0, %2, %1\n"
        "vsub.w       %0, %0, %0\n"
        : "=j"(v) : "j"(v1), "j"(v2));
    return v;
}

/*
================
VU_VectorLength    // our name

The length in x, y and z
================
*/
inline float VU_VectorLength(VU_VECTOR v)
{
    float t;

    __asm__ __volatile__(
        "vmul.xyz     vf5, %1, %1\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "vsqrt        Q, vf5x\n"
        "vwaitq\n"
        "vaddq.xyz    vf5, vf0, Q\n"
        "qmfc2        $8, vf5\n"
        "mtc1         $8, %0\n"
        : "=f"(t) : "j"(v) : "$8", "vf5");
    return t;
}

/*
================
VU_ClipSpherePlane    // our name

Tells on which side of a plane a ball is: 1 inside, 2 outside, 0 on both sides
================
*/
inline int VU_ClipSpherePlane(VU_VECTOR center, VU_VECTOR plane, float radius)
{
    int side;

    __asm__ __volatile__(
        "mfc1         $8, %3\n"
        "qmtc2        $8, vf6\n"
        "vmulx.w      vf6, vf0, vf6x\n"
        "vmul.xyz     vf5, %1, %2\n"
        "vaddy.x      vf5, vf5, vf5y\n"
        "vaddz.x      vf5, vf5, vf5z\n"
        "vaddw.x      vf5, vf5, %2w\n"
        "vclipw.xyz   vf5, vf6w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2         $3, vi18\n"
        "andi         %0, $3, 0x3\n"
        : "=r"(side) : "j"(center), "j"(plane), "f"(radius) : "$3", "$8", "vf5", "vf6");
    return side;
}

/*
================
VU_DistanceSquared    // our name

The distance of two points, squared
================
*/
inline float VU_DistanceSquared(VU_VECTOR v1, VU_VECTOR v2)
{
    VU_VECTOR v = VU_SubVector(v1, v2);

    return VU_DotProductVector(v, v);
}

/*
================
VU_Limit_Distance_From    // our name

Takes a point that is farther than max_dist from another one back to that distance, as pxMath_Limit_Distance_From
================
*/
inline VU_VECTOR VU_Limit_Distance_From(VU_VECTOR point, VU_VECTOR from, float max_dist)
{
    VU_VECTOR v = VU_SubVector(point, from);

    if (VU_LengthSquaredVector(v) > max_dist * max_dist)
    {
        v = VU_ScaleVector(VU_Normalize(v), max_dist);
        point = VU_AddVector(v, from);
    }
    return point;
}

/*
================
VU_Limit_Closeness_To    // our name

Takes a point that is nearer than min_dist to another one away to that distance, as pxMath_Limit_Closeness_To
================
*/
inline VU_VECTOR VU_Limit_Closeness_To(VU_VECTOR point, VU_VECTOR from, float min_dist)
{
    VU_VECTOR v = VU_SubVector(point, from);

    if (VU_LengthSquaredVector(v) < min_dist * min_dist)
    {
        point = VU_AddVector(point, VU_ScaleVector(VU_Normalize(v), min_dist));
    }
    return point;
}

/*
================
VU_InterpolateVector    // our name

Goes from v1 to v2: v1 for a t of 0, v2 for 1
================
*/
inline VU_VECTOR VU_InterpolateVector(VU_VECTOR v1, VU_VECTOR v2, float t)
{
    VU_VECTOR v = VU_SubVector(v2, v1);

    v = VU_ScaleVector(v, t);
    return VU_AddVector(v1, v);
}

/*
================
VU_Point2LineSquared    // our name

The distance of a point from a line, squared, as tgtPoint2LineSquared. The line goes on behind both of its ends
================
*/
inline float VU_Point2LineSquared(VU_VECTOR point, VU_VECTOR line_start, VU_VECTOR line_end)
{
    VU_VECTOR line_vec = VU_SubVector(line_end, line_start);
    VU_VECTOR diff = VU_SubVector(point, line_start);
    VU_VECTOR tvec;
    float line_length_squared = VU_DotProductVector(line_vec, line_vec);

    if (line_length_squared < 1.0f)
    {
        return VU_DotProductVector(diff, diff);
    }

    tvec = VU_ScaleVector(line_vec, VU_DotProductVector(line_vec, diff) / line_length_squared);
    tvec = VU_SubVector(diff, tvec);
    return VU_DotProductVector(tvec, tvec);
}

/*
================
VU_SideOfLine2D    // our name

On which side of a line a point lies, seen from above, as tgtSideOfLine2D: 1 or -1
================
*/
inline int VU_SideOfLine2D(VU_VECTOR point, VU_VECTOR line_start, VU_VECTOR line_end)
{
    VU_VECTOR line_vec = VU_SubVector(line_end, line_start);
    VU_VECTOR diff = VU_SubVector(point, line_start);
    pxVec4f line;
    float temp;

    *(VU_VECTOR *) line = line_vec;
    temp = line[0];
    line[0] = line[2];
    line[2] = -temp;
    line_vec = VU_SetVector(line[0], line[1], line[2], line[3]);

    if (VU_DotProductVector(line_vec, diff) < 0.0f)
    {
        return -1;
    }
    return 1;
}

/*
================
VU_IntersectLineLineXZ    // our name

Tells whether two lines cross, seen from above, as tgtIntersectLineLineXZ
================
*/
inline int VU_IntersectLineLineXZ(VU_VECTOR start1, VU_VECTOR end1, VU_VECTOR start2, VU_VECTOR end2)
{
    if (VU_SideOfLine2D(start1, start2, end2) == VU_SideOfLine2D(end1, start2, end2)
            || VU_SideOfLine2D(start2, start1, end1) == VU_SideOfLine2D(end2, start1, end1))
    {
        return 0;
    }
    return 1;
}

#endif
