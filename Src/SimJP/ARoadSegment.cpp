// ARoadSegment: a stretch of road between two road points.
#include "ARoadSegment.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadSegment)

int ARoadSegment::GetUserCount() const
{
    return m_ucUserCount;
}

bool ARoadSegment::IsEmpty() const
{
    return m_ucUserCount == 0;
}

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
    if (roadPoint != m_apEnds[0])
    {
        return m_apEnds[0];
    }
    return m_apEnds[1];
}

float ARoadSegment::GetUserRatio() const
{
    return (float)m_ucUserCount / (float)ms_ucMaxUsers;
}

bool ARoadSegment::IsFull() const
{
    return ms_ucMaxUsers == m_ucUserCount;
}

ARoadPoint* ARoadSegment::GetOtherIntersection(const ARoadPoint& roadPoint) const
{
    int end;
    return GetOtherIntersection(roadPoint, end);
}
