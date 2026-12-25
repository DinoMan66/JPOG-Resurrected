// ARoadPath: finds the shortest path along the road segments (a breadth-first search with an open and a closed list).
#include "ARoadPath.h"
#include "ARoadPoint.h"
#include "ARoadSegment.h"
#include "TNewDelete.h"

// The path to the nearest road point that satisfies a drive.
bool ARoadPath::Initialise(const ARoadPoint& start, unsigned char drive)
{
    Toshi::TNodeList<ARoadPathNode> open;
    Toshi::TNodeList<ARoadPathNode> closed;
    ARoadPathNode* nextNode = 0;
    ARoadPathNode* closedNode = 0;

    ARoadPathNode* startNode = new ARoadPathNode;
    startNode->m_pRoadPoint = &start;
    startNode->m_fCost = 0.0f;
    startNode->m_unk28 = true;
    startNode->m_pParent = 0;
    startNode->m_pSegment = 0;
    open.InsertTail(startNode);

    ARoadPathNode* node = open.RemoveHead();
    while (node != 0)
    {
        if (node->m_pRoadPoint->DoesSatisfyDrive(drive) == true)
        {
            closed.InsertTail(node);
            CreatePath(*node);
            return true;
        }
        for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = node->m_pRoadPoint->m_oSegments.Begin();
             it != node->m_pRoadPoint->m_oSegments.End(); ++it)
        {
            ARoadSegment* segment = it->m_pSegment;
            const ARoadPoint* roadPoint = segment->GetOtherEnd(node->m_pRoadPoint);
            float cost = node->m_fCost + 1.0f;

            bool isInOpen = true;
            bool isInClosed = false;
            ARoadPathNode* openNode = IsInOpen(roadPoint, open).Get();
            if (openNode == open.End())
            {
                isInOpen = false;
                closedNode = IsInClosed(roadPoint, closed).Get();
                if (closedNode != closed.End())
                {
                    isInClosed = true;
                }
            }
            // already reached at the same cost or less
            if (isInOpen && cost >= openNode->m_fCost)
            {
                continue;
            }
            if (isInClosed && cost >= closedNode->m_fCost)
            {
                continue;
            }

            if (isInClosed == true)
            {
                nextNode = closed.Remove(closedNode);
            }
            if (!isInOpen)
            {
                if (!isInClosed)
                {
                    nextNode = new ARoadPathNode;
                    nextNode->m_fCost = cost;
                    nextNode->m_pRoadPoint = roadPoint;
                }
                nextNode->m_pParent = node;
                nextNode->m_pSegment = segment;
                InsertIntoOpenList(nextNode, open);
            }
        }
        closed.InsertTail(node);
        node = open.RemoveHead();
    }
    return false;
}

// The path to a given road point.
bool ARoadPath::Initialise(const ARoadPoint& start, const ARoadPoint& end)
{
    Toshi::TNodeList<ARoadPathNode> open;
    Toshi::TNodeList<ARoadPathNode> closed;
    ARoadPathNode* nextNode = 0;
    ARoadPathNode* closedNode = 0;

    ARoadPathNode* startNode = new ARoadPathNode;
    startNode->m_pRoadPoint = &start;
    startNode->m_fCost = 0.0f;
    startNode->m_unk28 = true;
    startNode->m_pParent = 0;
    startNode->m_pSegment = 0;
    open.InsertTail(startNode);

    ARoadPathNode* node = open.RemoveHead();
    while (node != 0)
    {
        if (node->m_pRoadPoint == &end)
        {
            closed.InsertTail(node);
            CreatePath(*node);
            return true;
        }
        for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = node->m_pRoadPoint->m_oSegments.Begin();
             it != node->m_pRoadPoint->m_oSegments.End(); ++it)
        {
            ARoadSegment* segment = it->m_pSegment;
            const ARoadPoint* roadPoint = segment->GetOtherEnd(node->m_pRoadPoint);
            float cost = node->m_fCost + 1.0f;

            bool isInOpen = true;
            bool isInClosed = false;
            ARoadPathNode* openNode = IsInOpen(roadPoint, open).Get();
            if (openNode == open.End())
            {
                isInOpen = false;
                closedNode = IsInClosed(roadPoint, closed).Get();
                if (closedNode != closed.End())
                {
                    isInClosed = true;
                }
            }
            // already reached at the same cost or less
            if (isInOpen && cost >= openNode->m_fCost)
            {
                continue;
            }
            if (isInClosed && cost >= closedNode->m_fCost)
            {
                continue;
            }

            if (isInClosed == true)
            {
                nextNode = closed.Remove(closedNode);
            }
            if (!isInOpen)
            {
                if (!isInClosed)
                {
                    nextNode = new ARoadPathNode;
                    nextNode->m_fCost = cost;
                    nextNode->m_pRoadPoint = roadPoint;
                }
                nextNode->m_pParent = node;
                nextNode->m_pSegment = segment;
                InsertIntoOpenList(nextNode, open);
            }
        }
        closed.InsertTail(node);
        node = open.RemoveHead();
    }
    return false;
}
