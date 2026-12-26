// pxAnimate.cpp -- moves the parts of a model
// Example for tools/rules.c: nothing here breaks a rule

#include "types.h"
#include "functions.h"
#include "globals.h"

/*
================
Get_Instance_Model

C++ asks for this cast: the member is a void *
================
*/
MODEL_STRUCT *Get_Instance_Model(tgt_Object_Type *object_p)
{
    return (MODEL_STRUCT *) gRenderObjects[object_p->object_number].instance_data;
}
