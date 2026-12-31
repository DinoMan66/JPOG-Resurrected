// ARoadSegment: a stretch of road between two road points.
#include "ARoadSegment.h"
#include "TNewDelete.h"
#include "AUnit.h"
#include "TNodeWrapper.h"
#include "ARoadPoint.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ARoadSegment)

void ARoadSegment::DecrementUserCount()
{
    m_ucUserCount--;
}

void ARoadSegment::IncrementUserCount()
{
    m_ucUserCount++;
}

ARoadPoint* ARoadSegment::GetEnd(int index)
{
    return m_apEnds[index];
}

bool ARoadSegment::GetFlag(FLAGS flag) const
{
    return false;
}

void ARoadSegment::Draw(ARoadPoint* from)
{
}

void ARoadSegment::SetFlag(FLAGS flag, bool enable)
{
}

bool ARoadSegment::IsOneEnded()
{
    if (m_apEnds[0] && m_apEnds[1])
    {
        return false;
    }
    return true;
}

ARoadPoint* ARoadSegment::GetOtherEnd(const ARoadPoint* roadPoint) const
{
    return roadPoint == m_apEnds[0] ? m_apEnds[1] : m_apEnds[0];
}

float ARoadSegment::GetUserRatio() const
{
    return (float)m_ucUserCount / (float)MAX_USERS;
}

ARoadPoint* ARoadSegment::GetOtherIntersection(const ARoadPoint& roadPoint) const
{
    int end;
    return GetOtherIntersection(roadPoint, end);
}

void ARoadSegment::CullNonVisitorsFromList(Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >& units) const
{
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = units.Begin();
    while (it != units.End())
    {
        Toshi::TNodeWrapper<AUnit>* node = it.operator->();
        ++it;
        if (!node->GetObject()->IsVisitor())
        {
            units.Remove(node);
        }
    }
}

// Follows the road from the given point to the next intersection or dead end and counts the segments on the way
ARoadPoint* ARoadSegment::GetOtherIntersection(const ARoadPoint& roadPoint, int& count) const
{
    const ARoadSegment* segment = this;
    ARoadPoint* point = const_cast<ARoadPoint*>(&roadPoint);
    count = 0;
    while (true)
    {
        point = segment->GetOtherEnd(point);
        count++;
        if (!point || point->IsIntersection() == true)
        {
            return point;
        }
        segment = point->GetOtherSegment(*segment);
        if (!segment)
        {
            return 0;
        }
    }
}
