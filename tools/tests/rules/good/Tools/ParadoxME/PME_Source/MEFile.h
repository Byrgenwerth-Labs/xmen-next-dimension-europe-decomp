// MEFile.h -- the inline functions of MEFile
// Example for tools/rules.c: the class itself stands in types.h, where tools/extract.py writes it

#ifndef MEFILE_INLINES_H
#define MEFILE_INLINES_H

/*
================
MEFile::GetChunkTypeCount
================
*/
inline int MEFile::GetChunkTypeCount(ME_CHUNK_TYPE eChunkType)
{
    return m_iChunkTypeCount[eChunkType];
}

/*
================
MEFile::ReleaseFile

The object as a cookie for a callback, and as its own base class, is no cast that hides anything.
================
*/
inline void MEFile::ReleaseFile()
{
    int m_iChunkCount = this->m_iChunkCount;    // our name

    memset((void *) this, 0, m_iChunkCount);
    ((FeCamFile *) this)->m_pBase = NULL;
}

#endif
