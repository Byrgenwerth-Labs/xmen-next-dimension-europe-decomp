// VariableLink.h -- the parts of VariableLink that a game replaces
#ifndef VARIABLELINK_H
#define VARIABLELINK_H

#include "types.h"

/*
================
VariableLink::DistributeVarLists

Does nothing: VarLink, the game's class, hands the variables to those who use them
================
*/
inline void VariableLink::DistributeVarLists(int object_number)
{
}

/*
================
VariableLink::PreCreateDistributeVarLists

Does nothing, as above. VarLink's is for the variables that are needed before the arena's objects are made
================
*/
inline void VariableLink::PreCreateDistributeVarLists(int object_number)
{
}

#endif
