// matrixmath.cpp -- vectors and matrices in plain C++, and geometry with the functions of ps2math.cpp

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../PxDebug.h"
#include "../../PS2/Maths/ps2math.h"

/*
================
decompose_matrixZYX

The angles around x, y and z that a matrix was made of, for the order z, y, x
================
*/
void decompose_matrixZYX(float (*mat_p)[4], float *vec)
{
    vec[1] = -asinf(-mat_p[2][0]);

    cosf(vec[1]);    // the result isn't used
    if (fabsf(cosf(vec[1])) > 0.01f)
    {
        vec[0] = -atan2f(mat_p[2][1], mat_p[2][2]);
        vec[2] = -atan2f(mat_p[1][0], mat_p[0][0]);
    }
    else
    {
        // looking straight up or down: x and z turn around the same axis, so x takes all of it
        vec[0] = -atan2f(mat_p[0][1], mat_p[1][1]);
        vec[2] = 0.0f;
    }
}

/*
================
pxMath_SetFVector
================
*/
void pxMath_SetFVector(float *v0, float f1, float f2, float f3, float f4)
{
    v0[0] = f1;
    v0[1] = f2;
    v0[2] = f3;
    v0[3] = f4;
}

/*
================
pxMath_SetIVector
================
*/
void pxMath_SetIVector(int *v0, int n1, int n2, int n3, int n4)
{
    v0[0] = n1;
    v0[1] = n2;
    v0[2] = n3;
    v0[3] = n4;
}

/*
================
pxMath_InterpolateVector

The point between in1 (lerp 0) and in2 (lerp 1)
================
*/
void pxMath_InterpolateVector(float *out, float *in2, float *in1, float lerp)
{
    pxVec4f temp;

    pxMath_SubVector(temp, in2, in1);
    pxMath_ScaleVector(temp, temp, lerp);
    pxMath_AddVector(out, in1, temp);
}

/*
================
pxMath_CopyMatrix

m0 = m1
================
*/
void pxMath_CopyMatrix(float (*m0)[4], float (*m1)[4])
{
    int i;
    int j;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            m0[i][j] = m1[i][j];
        }
    }
}

/*
================
pxMath_DistanceSquared
================
*/
float pxMath_DistanceSquared(float *p1, float *p2)
{
    pxVec4f diff;

    pxMath_SubVector(diff, p1, p2);
    return pxMath_InnerProduct(diff, diff);
}

/*
================
Line_to_Line

The distance between two lines, each given by two points. uvector gets the point halfway between them where they come closest. Sets w of the four
points to 1
================
*/
float Line_to_Line(float *uvector, float *start1, float *end1, float *start2, float *end2)
{
    pxVec4f U1;
    pxVec4f U2;
    pxVec4f U3;
    pxVec4f U4;
    pxVec4f C2;
    pxVec4f D2;
    pxVec4f V;
    pxVec4f E;
    float P1;
    pxVec4f I2;
    pxVec4f tvec;
    pxVec4f T1;
    pxVec4f T2;
    pxVec4f N1;
    pxVec4f N2;
    float tf;
    float dist;

    start1[3] = 1.0f;
    end1[3] = 1.0f;
    start2[3] = 1.0f;
    end2[3] = 1.0f;

    // the directions of both lines, and U3 at right angles to them
    pxMath_SubVector(U1, end1, start1);
    pxMath_Normalize(U1, U1);

    pxMath_SubVector(U2, end2, start2);
    pxMath_Normalize(U2, U2);

    pxMath_OuterProduct(U3, U1, U2);
    pxMath_Normalize(U3, U3);

    pxMath_SubVector(tvec, start1, start2);
    dist = pxMath_InnerProduct(tvec, U3);

    // the second line, moved into one plane with the first
    pxMath_ScaleVector(E, U3, dist);

    pxMath_AddVector(C2, start2, E);
    pxMath_AddVector(D2, end2, E);

    // N1 and N2 aren't used
    pxMath_SubVector(T1, C2, start1);
    pxMath_SubVector(T2, D2, C2);
    pxMath_OuterProduct(N1, T1, T2);
    pxMath_Normalize(N1, N1);

    pxMath_SubVector(T1, D2, end1);
    pxMath_SubVector(T2, C2, D2);
    pxMath_OuterProduct(N2, T1, T2);
    pxMath_Normalize(N2, N2);

    // where the two cross: how far start1 and end1 are from the second line
    pxMath_SubVector(V, start1, C2);
    tf = pxMath_InnerProduct(V, U2);
    pxMath_ScaleVector(tvec, U2, tf);
    pxMath_SubVector(tvec, V, tvec);
    pxMath_Normalize(U4, tvec);

    pxMath_SubVector(tvec, C2, start1);
    P1 = pxMath_InnerProduct(tvec, U4);

    pxMath_SubVector(tvec, end1, C2);
    tf = pxMath_InnerProduct(tvec, U4);

    tf = P1 / (P1 + tf);
    pxMath_SubVector(tvec, end1, start1);
    pxMath_ScaleVector(tvec, tvec, tf);
    pxMath_AddVector(I2, start1, tvec);

    pxMath_ScaleVector(tvec, E, 0.5f);
    pxMath_SubVector(uvector, I2, tvec);
    uvector[3] = 1.0f;
    return fabsf(dist);
}

/*
================
pxMath_SumVector
================
*/
float pxMath_SumVector(float *v0)
{
    return v0[0] + v0[1] + v0[2] + v0[3];
}

/*
================
pxMath_LineToSphereIntersection

Where a line goes through a sphere. Returns the number of points, 0 to 2. The line has no ends: it goes on beyond line_start and line_end
================
*/
int pxMath_LineToSphereIntersection(float *line_start, float *line_end, float *sphere_pos, float radius, pxVec4f *intersect1, pxVec4f *intersect2)
{
    float a;
    float b;
    float c;
    float mu;
    float i;
    int p;
    pxVec4f temp_vec1;
    pxVec4f temp_vec2;
    pxVec4f temp_vec3;
    pxVec4f diff_vec21;
    pxVec4f diff_vec13;

    // a, b and c of the quadratic equation for the place on the line
    pxMath_SubVector(diff_vec21, line_end, line_start);
    pxMath_MulVector(temp_vec1, diff_vec21, diff_vec21);
    a = pxMath_SumVector(temp_vec1);

    pxMath_SubVector(diff_vec13, line_start, sphere_pos);
    pxMath_MulVector(temp_vec1, diff_vec21, diff_vec13);
    pxMath_ScaleVector(temp_vec1, temp_vec1, 2.0f);
    b = pxMath_SumVector(temp_vec1);

    pxMath_MulVector(temp_vec1, sphere_pos, sphere_pos);
    pxMath_MulVector(temp_vec2, line_start, line_start);
    pxMath_AddVector(temp_vec3, temp_vec1, temp_vec2);
    pxMath_MulVector(temp_vec1, sphere_pos, line_start);
    pxMath_ScaleVector(temp_vec1, temp_vec1, 2.0f);
    pxMath_SubVector(temp_vec2, temp_vec3, temp_vec1);
    c = pxMath_SumVector(temp_vec2) - radius * radius;

    i = b * b - 4.0f * a * c;

    if (i < 0.0)
    {
        p = 0;
    }
    else if (i == 0.0)
    {
        p = 1;
        mu = -b / (2.0f * a);
        pxMath_SubVector(temp_vec1, line_end, line_start);
        pxMath_ScaleVector(temp_vec1, temp_vec1, mu);
        pxMath_AddVector((float *) intersect1, temp_vec1, line_start);
    }
    else
    {
        p = 2;
        mu = (-b + sqrtf(i)) / (2.0f * a);
        pxMath_SubVector(temp_vec1, line_end, line_start);
        pxMath_ScaleVector(temp_vec1, temp_vec1, mu);
        pxMath_AddVector((float *) intersect1, temp_vec1, line_start);

        mu = (-b - sqrtf(i)) / (2.0f * a);
        pxMath_SubVector(temp_vec1, line_end, line_start);
        pxMath_ScaleVector(temp_vec1, temp_vec1, mu);
        pxMath_AddVector((float *) intersect2, temp_vec1, line_start);
    }
    return p;
}

/*
================
pxMath_LengthSquaredVector

x, y and z only
================
*/
float pxMath_LengthSquaredVector(float *vec1)
{
    pxVec4f tvec;

    pxMath_MulVector(tvec, vec1, vec1);
    return tvec[0] + tvec[1] + tvec[2];
}

/*
================
pxMath_DotProductVector

x, y and z only
================
*/
float pxMath_DotProductVector(float *vec1, float *vec2)
{
    pxVec4f tvec;

    pxMath_MulVector(tvec, vec1, vec2);
    return tvec[0] + tvec[1] + tvec[2];
}

/*
================
func_00181368

The scalar product of all four components
================
*/
float func_00181368(float *vec1, float *vec2)
{
    pxVec4f tvec;

    pxMath_MulVector(tvec, vec1, vec2);
    return tvec[0] + tvec[1] + tvec[2] + tvec[3];
}

/*
================
pxMath_Limit_Closeness_To

Moves pos away from from until the two are dist apart; farther away it stays where it is
================
*/
void pxMath_Limit_Closeness_To(float *pos, float *from, float dist)
{
    pxVec4f vec;

    if (pxMath_DistanceSquared(from, pos) < dist * dist)
    {
        pxMath_InlineSubVector(vec, pos, from);
        pxMath_InlineNormalize(vec, vec);
        pxMath_InlineScaleVector(vec, vec, dist);
        pxMath_AddVector(pos, pos, vec);
    }
}

/*
================
pxMath_Limit_Distance_From

Moves pos towards from until the two are dist apart; when it is closer it stays where it is
================
*/
void pxMath_Limit_Distance_From(float *pos, float *from, float dist)
{
    pxVec4f res;

    pxMath_InlineSubVector(res, pos, from);
    if (pxMath_LengthSquaredVector(res) > dist * dist)
    {
        pxMath_InlineNormalize(res, res);
        pxMath_InlineScaleVector(res, res, dist);
        pxMath_InlineAddVector(pos, res, from);
    }
}

/*
================
pxMath_Limit_Distance_From_Elastic

The same, but pos goes only the part lerp of the way
================
*/
void pxMath_Limit_Distance_From_Elastic(float *pos, float *from, float dist, float lerp)
{
    pxVec4f res;

    pxMath_InlineSubVector(res, pos, from);
    if (pxMath_LengthSquaredVector(res) > dist * dist)
    {
        pxMath_InlineNormalize(res, res);
        pxMath_InlineScaleVector(res, res, dist);
        pxMath_InlineAddVector(res, res, from);
        pxMath_InterpolateVector(pos, res, pos, lerp);
    }
}

/*
================
pxMath_ProjectPointOntoSegment

Returns the square of the distance from a point to a piece of a line. t: how far along the piece its nearest point lies, from 0 to 1
================
*/
float pxMath_ProjectPointOntoSegment(float *point, float *beginSegment, float *endSegment, float &t)
{
    pxVec4f diff;
    pxVec4f line;
    float lineLengthSq;

    pxMath_SubVector(line, endSegment, beginSegment);
    pxMath_SubVector(diff, point, beginSegment);

    t = pxMath_InnerProduct(line, diff);
    if (t > 0.0f)
    {
        lineLengthSq = pxMath_InnerProduct(line, line);
        if (t < lineLengthSq)
        {
            t /= lineLengthSq;
            pxMath_ScaleVector(line, line, t);
            pxMath_SubVector(diff, diff, line);
        }
        else
        {
            t = 1.0f;
            pxMath_SubVector(diff, diff, line);
        }
    }
    else
    {
        t = 0.0f;
    }
    return pxMath_InnerProduct(diff, diff);
}

/*
================
func_001816F0

v0 = v1, as pxMath_CopyVector does it with vector unit 0
================
*/
void func_001816F0(float *v0, float *v1)
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
    v0[3] = v1[3];
}

/*
================
func_00181718

Makes a vector a point: w = 1
================
*/
void func_00181718(float *v0)
{
    v0[3] = 1.0f;
}

/*
================
func_00181728

m0 = m1, turned around z, x and y by the angles in rot
================
*/
void func_00181728(float (*m0)[4], float (*m1)[4], float *rot)
{
    pxMath_RotMatrixZ(m0, m1, rot[2]);
    pxMath_RotMatrixX(m0, m0, rot[0]);
    pxMath_RotMatrixY(m0, m0, rot[1]);
}

/*
================
func_00181780

The distance of a point from a line, squared. The line goes on behind both of its ends.
tgtPoint2LineSquared does the same and gives the nearest place as well
================
*/
float func_00181780(float *point, float *line_start, float *line_end)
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
    pxMath_SubVector(tvec, diff, nearest_point_on_line);
    return pxMath_LengthSquaredVector(tvec);
}
