// helpers.h -- examples for tools/rules.c: a header under src/ with inline functions. Each marked line must be reported, and nothing else

#ifndef HELPERS_H
#define HELPERS_H

struct GROUP_PAIR {    //! R1 match
    PHYSIC_GROUP_NODE *pFirst;
    PHYSIC_GROUP_NODE *pSecond;
};

/*
================
GroupNumber
================
*/
inline int GroupNumber(PHYSIC_GROUP_NODE *pGroup)    //! R7
{
    return pGroup->groupID;
}

/*
================
GroupType

our name
================
*/
inline PHYSIC_GROUP_TYPE GroupType(PHYSIC_GROUP_NODE *pGroup)    //! R7
{
    return pGroup->eType;
}

/*
================
GroupAsInfo
================
*/
inline PHYSIC_INFO *GroupAsInfo(PHYSIC_GROUP_NODE *pGroup)    //! R7
{
    return (PHYSIC_INFO *) pGroup;    //! R17 match
}

#if 0    //! R37
inline void Parked()
{
}
#endif

#endif
