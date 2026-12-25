// ARoadSegment (SimJP.exe): the constructor.
#include "ARoadSegment.h"

ARoadSegment::ARoadSegment()
    : m_ucUserCount(0)
{
    m_apEnds[0] = 0;
    m_apEnds[1] = 0;
}

ARoadSegment::ARoadSegment(ARoadPoint* start, ARoadPoint* end)
    : m_ucUserCount(0), m_pDecal(0)
{
    SetSegment(start, end);
}
