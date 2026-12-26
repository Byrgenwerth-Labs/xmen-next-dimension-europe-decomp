// Edge.h -- an edge of a model: two vertices, and the faces that meet there. Thirteen files of the game have the texts of these functions among
// their constants, but nothing calls them. The file's name, Set, m_neighbors and the two conditions are the texts'; the rest is a guess
#ifndef EDGE_H
#define EDGE_H

#define USHRT_MAX 0xFFFF

class Edge {
public:
    unsigned short m_a;                 // our name; the numbers of the two vertices
    unsigned short m_b;                 // our name
    unsigned short m_neighbors[3];      // the faces; USHRT_MAX: none

    void Set(unsigned short a, unsigned short b);
    void Print();                       // our name
    void AddNeighbor(int face);         // our name
};

inline void Edge::Set(unsigned short a, unsigned short b)
{
    ASSERT_M(a != b, 0);

    m_a = a;
    m_b = b;
}

inline void Edge::Print()
{
    printf("(%i %i)\t", m_a, m_b);
}

inline void Edge::AddNeighbor(int face)
{
    if (m_neighbors[0] == face)
    {
        printf("***WARNING! : face # %i is being added twice as a neighbor\n", face);
    }

    ASSERT(m_neighbors[2] != USHRT_MAX, 0);
}

#endif
