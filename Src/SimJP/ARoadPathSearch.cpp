// ARoadPath: the lists of the path search. Apart from ARoadPathInitialise.cpp, which calls these functions out of line.
#include "ARoadPath.h"
#include "TNewDelete.h"

Toshi::TNodeList<ARoadPathNode>::Iterator ARoadPath::IsInOpen(const ARoadPoint* point, Toshi::TNodeList<ARoadPathNode>& nodes)
{
    for (Toshi::TNodeList<ARoadPathNode>::Iterator it = nodes.Begin(); it != nodes.End(); ++it)
    {
        if (it->m_pRoadPoint == point)
        {
            return it;
        }
    }
    return nodes.End();
}

Toshi::TNodeList<ARoadPathNode>::Iterator ARoadPath::IsInClosed(const ARoadPoint* point, Toshi::TNodeList<ARoadPathNode>& nodes)
{
    for (Toshi::TNodeList<ARoadPathNode>::Iterator it = nodes.Tail(); it != nodes.End(); --it)
    {
        if (it->m_pRoadPoint == point)
        {
            return it;
        }
    }
    return nodes.End();
}

// Keeps the open list sorted by cost, the cheapest node first.
void ARoadPath::InsertIntoOpenList(ARoadPathNode* node, Toshi::TNodeList<ARoadPathNode>& nodes)
{
    for (Toshi::TNodeList<ARoadPathNode>::Iterator it = nodes.Begin(); it != nodes.End(); ++it)
    {
        if (it->m_fCost > node->m_fCost)
        {
            nodes.InsertBefore(it.Get(), node);
            return;
        }
    }
    nodes.InsertTail(node);
}

bool ARoadPath::DoesContainRoadPoint(const ARoadPoint* roadPoint) const
{
    for (Toshi::TNodeList<ARoadPathStep>::Iterator it = m_oPath.Begin(); it != m_oPath.End(); ++it)
    {
        if (it->m_pRoadPoint == roadPoint)
        {
            return true;
        }
    }
    return false;
}

void ARoadPath::Push(const ARoadPoint& roadPoint)
{
    m_oPath.InsertHead(new ARoadPathStep(&roadPoint));
}
