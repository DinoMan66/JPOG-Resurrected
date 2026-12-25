// ABlockPath: a path laid out on the block grid.
#include "ABlockPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ABlockPath)

float ABlockPath::SteepnessMultiplier()
{
    return 20.0f;
}

unsigned int ABlockPath::BlockSize()
{
    return sm_uiBlockSize;
}

void ABlockPath::NoIntersections(bool noIntersections)
{
    m_bNoIntersections = noIntersections;
}

void ABlockPath::Allow45DegreeTurns(bool allow)
{
    m_bAllow45DegreeTurns = allow;
}

Toshi::TVector2& ABlockPath::GetCurrent()
{
    return m_pCurrent->m_oPosition;
}

void ABlockPath::Reset()
{
    m_pCurrent = m_pStart;
}

void ABlockPath::DrawPath(const Toshi::TVector3& offset)
{
}

Toshi::TVector2& ABlockPath::GetNext()
{
    if (m_pCurrent->m_pNextOnPath)
        return m_pCurrent->m_pNextOnPath->m_oPosition;
    return m_pCurrent->m_oPosition;
}

bool ABlockPath::IsLast() const
{
    if (m_pCurrent->m_pNextOnPath)
        return false;
    return true;
}

bool ABlockPath::Pop()
{
    if (m_pCurrent->m_pNextOnPath)
    {
        m_pCurrent = m_pCurrent->m_pNextOnPath;
        return false;
    }
    return true;
}

Toshi::TVector3 ABlockPath::GetCurrent(const Toshi::TVector3& offset)
{
    return Toshi::TVector3(m_pCurrent->m_oPosition.x, 0.0f, m_pCurrent->m_oPosition.y);
}

// The distance along the two axes
float ABlockPath::StraightLineDistance(const Toshi::TVector2& start, const Toshi::TVector2& end)
{
    Toshi::TVector2 distance = m_oGoal - m_unk04;
    distance.Abs();
    return distance.x + distance.y;
}

bool ABlockPath::IsObstructed(Toshi::TVector2& position)
{
    return IsPositionObstructed(position, 8, 8, false);
}
