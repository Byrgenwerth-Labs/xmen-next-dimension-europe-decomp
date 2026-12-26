// MEFile.h -- the small functions of a model file
#ifndef MEFILE_H
#define MEFILE_H

#include "types.h"

/*
================
MEFile::GetChunkTypeCount

How many chunks of this type the file has
================
*/
inline int MEFile::GetChunkTypeCount(ME_CHUNK_TYPE eChunkType)
{
    return m_iChunkTypeCount[eChunkType];
}

/*
================
MEFile::LoadFile

Loads nothing. A class for a certain kind of file has its own
================
*/
inline bool MEFile::LoadFile(char *pFilename)
{
    return false;
}

/*
================
MEFile::ReleaseFile
================
*/
inline void MEFile::ReleaseFile()
{
}

#endif
