// ABlockPath: a path laid out on the block grid.
#include "ABlockPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ABlockPath)

float ABlockPath::SteepnessMultiplier()
{
    return 20.0f;
}

unsigned int ABlockPath::BlockSize()
{
    return g_8b1528;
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
    if (m_pCurrent->m_pNext)
        return m_pCurrent->m_pNext->m_oPosition;
    return m_pCurrent->m_oPosition;
}

bool ABlockPath::IsLast() const
{
    if (m_pCurrent->m_pNext)
        return false;
    return true;
}

bool ABlockPath::Pop()
{
    if (m_pCurrent->m_pNext)
    {
        m_pCurrent = m_pCurrent->m_pNext;
        return false;
    }
    return true;
}

Toshi::TVector3 ABlockPath::GetCurrent(const Toshi::TVector3& offset)
{
    return Toshi::TVector3(m_pCurrent->m_oPosition.x, 0.0f, m_pCurrent->m_oPosition.y);
}
