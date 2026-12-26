// PhysicsGroup.h -- the groups of arena objects that break or stop a fighter together: what of the class is inline
#ifndef PHYSICSGROUP_H
#define PHYSICSGROUP_H

#include "types.h"

/*
================
PhysicsGroupArray::PhysicsGroupArray

Does nothing: InitializeSystem empties the list
================
*/
inline PhysicsGroupArray::PhysicsGroupArray()
{
}

/*
================
PhysicsGroupArray::~PhysicsGroupArray

Does nothing: the groups lie in the arena's memory, which is given back as a whole
================
*/
inline PhysicsGroupArray::~PhysicsGroupArray()
{
}

#endif
