// ASafariPath: walking along the path.
#include "ASafariPath.h"
#include "TNewDelete.h"

ASafariPath::ASafariPath()
    : m_iLengthInUIBlocks(0), m_oCurrent(0), m_pCurrentGate(0)
{
    for (int i = 0; i < 15; i++)
    {
        m_oFreeNodes.InsertTail(new ASafariPathNode);
    }
}

bool ASafariPath::Initialise(const Toshi::TVector2& from, const Toshi::TVector2& to, Toshi::TVector2& end, float width, unsigned int direction,
                             unsigned int flags, bool allowGates)
{
    return FindPath(from, to, end, width, direction, flags, allowGates);
}

// The nodes are kept from the end of the path to its start.
void ASafariPath::Reset()
{
    m_oCurrent = m_oPath.End();
    --m_oCurrent;
}

bool ASafariPath::Pop()
{
    bool last = m_oCurrent == m_oPath.Head();
    if (!last)
    {
        --m_oCurrent;
    }
    return last;
}

Toshi::TVector2& ASafariPath::GetNext()
{
    ASafariPathNode* node = m_oCurrent.Get();
    if (node)
    {
        node = node->Prev();
    }
    m_oNextPosition = node->m_oPosition;
    return m_oNextPosition;
}

Toshi::TVector2& ASafariPath::GetCurrent()
{
    m_oCurrentPosition = m_oCurrent->m_oPosition;
    return m_oCurrentPosition;
}

Toshi::TVector3 ASafariPath::GetCurrent(const Toshi::TVector3& offset)
{
    return m_oCurrent->m_oPosition.GetVector3XZ();
}

Toshi::TVector2 __stdcall ASafariPath::HeadingFromDirection(const int& direction)
{
    return ABlockPath::m_avDir[direction];
}
