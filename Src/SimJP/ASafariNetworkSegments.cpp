// ASafariNetwork: the pieces of track between the points.
#include "ASafariNetwork.h"
#include "ASafariPoint.h"

void ASafariNetwork::RemoveAllSegments()
{
    while (!m_oSegments.IsEmpty())
    {
        ASafariSegment* segment = m_oSegments.RemoveTail();
        segment->f61e010();
        m_oFreeSegments.InsertTail(segment);
    }
}

bool ASafariNetwork::CompareAxis(ASafariPoint* first, ASafariPoint* second, bool vertical)
{
    if (vertical == true)
    {
        return first->m_oPosition.y == second->m_oPosition.y ? true : false;
    }
    return first->m_oPosition.x == second->m_oPosition.x ? true : false;
}
