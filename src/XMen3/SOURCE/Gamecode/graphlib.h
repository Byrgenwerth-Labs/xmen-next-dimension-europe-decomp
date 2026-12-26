// graphlib.h -- how the game asks where a part of one of its models is, and moves it: with a check of the types in front of each call
#ifndef GRAPHLIB_H
#define GRAPHLIB_H

#include "types.h"

/*
================
test_param_is_G_Object

Does nothing. Its parameter lets the compiler refuse a pointer that isn't one to a G_Object_Type; the call stands in front of the cast that hides the
type
================
*/
inline void test_param_is_G_Object(G_Object_Type *object_p)
{
}

/*
================
test_param_is_GS_Object

The same for a GS_Object_Type
================
*/
inline void test_param_is_GS_Object(GS_Object_Type *object_p)
{
}

// The game calls these seven functions for the parts of a model only through macros of the same names, which check the types and then hide them behind the
// casts. No record has a macro, so the definitions are ours. What shows them: each of the 155 calls stands on one line of the original together with its
// checks, and in the optimised files two blocks more surround the three calls than the calls alone would leave.
#define tgtGet_Sub_Object_Position(object_p, sub_object_p, sub_num, xoffset, yoffset, zoffset) \
    { { \
        test_param_is_G_Object(object_p); \
        test_param_is_GS_Object(sub_object_p); \
        tgtGet_Sub_Object_Position((tgt_Object_Type *) (object_p), (tgt_Object_Type *) (sub_object_p), sub_num, xoffset, yoffset, zoffset); \
    } }

#define tgtSet_Sub_Object_Position(object_p, sub_object_p, sub_num) \
    { { \
        test_param_is_G_Object(object_p); \
        test_param_is_GS_Object(sub_object_p); \
        tgtSet_Sub_Object_Position((tgt_Object_Type *) (object_p), (tgt_Object_Type *) (sub_object_p), sub_num); \
    } }

#define tgtGet_Sub_Object_Rotation(object_p, sub_object_p, sub_num) \
    { { \
        test_param_is_G_Object(object_p); \
        test_param_is_GS_Object(sub_object_p); \
        tgtGet_Sub_Object_Rotation((tgt_Object_Type *) (object_p), (tgt_Object_Type *) (sub_object_p), sub_num); \
    } }

#define tgtSet_Sub_Object_Rotation(object_p, sub_object_p, sub_num) \
    { { \
        test_param_is_G_Object(object_p); \
        test_param_is_GS_Object(sub_object_p); \
        tgtSet_Sub_Object_Rotation((tgt_Object_Type *) (object_p), (tgt_Object_Type *) (sub_object_p), sub_num); \
    } }

#define tgtSet_Sub_Object_Rotation_World(object_p, sub_object_p, sub_num) \
    { { \
        test_param_is_G_Object(object_p); \
        test_param_is_GS_Object(sub_object_p); \
        tgtSet_Sub_Object_Rotation_World((tgt_Object_Type *) (object_p), (tgt_Object_Type *) (sub_object_p), sub_num); \
    } }

#define tgtGet_Sub_Object_Matrix(object_p, matrix, sub_num) \
    { { \
        test_param_is_G_Object(object_p); \
        tgtGet_Sub_Object_Matrix((tgt_Object_Type *) (object_p), matrix, sub_num); \
    } }

#define tgtSet_Sub_Object_Matrix(object_p, matrix, sub_num) \
    { { \
        test_param_is_G_Object(object_p); \
        tgtSet_Sub_Object_Matrix((tgt_Object_Type *) (object_p), matrix, sub_num); \
    } }

#endif
