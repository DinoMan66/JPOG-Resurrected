// ABlockPath: the open and the closed list of the search.
#include "ABlockPath.h"

void ABlockPath::InsertIntoOpenList(ABlockPathNode* node)
{
    for (Toshi::TNodeList<ABlockPathNode>::Iterator it = m_oOpenList.Begin(); it != Toshi::TNodeList<ABlockPathNode>::Iterator(m_oOpenList.End()); ++it)
    {
        if (it->m_fCost > node->m_fCost)
        {
            m_oOpenList.InsertBefore(it.Get(), node);
            return;
        }
    }
    m_oOpenList.InsertTail(node);
}

Toshi::TNodeList<ABlockPathNode>::Iterator ABlockPath::IsInOpen(const Toshi::TVector2& position)
{
    for (Toshi::TNodeList<ABlockPathNode>::Iterator it = m_oOpenList.Begin(); it != Toshi::TNodeList<ABlockPathNode>::Iterator(m_oOpenList.End()); ++it)
    {
        if (it->m_oPosition.IsEqual(position))
        {
            return it;
        }
    }
    return m_oOpenList.End();
}

Toshi::TNodeList<ABlockPathNode>::Iterator ABlockPath::IsInClosed(const Toshi::TVector2& position)
{
    for (Toshi::TNodeList<ABlockPathNode>::Iterator it = m_oClosedList.Tail(); it != Toshi::TNodeList<ABlockPathNode>::Iterator(m_oClosedList.End()); --it)
    {
        if (it->m_oPosition.IsEqual(position))
        {
            return it;
        }
    }
    return m_oClosedList.End();
}
