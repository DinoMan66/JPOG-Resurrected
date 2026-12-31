// ASafariNetwork::CreateRoad: a piece of track along the path between two places.
#define TVECTOR_IMPLICIT_COPY
#include "ASafariNetwork.h"
#include "ASafariPath.h"
#include "ASafariPoint.h"
#include "TArray.h"
#include "TNewDelete.h"

// The path is found from the start on, but the points are made from its end back to the start.
bool ASafariNetwork::CreateRoad(Toshi::TVector2& from, Toshi::TVector2& to, Toshi::TVector2& end, unsigned int direction, unsigned int flags,
                                bool allowGates)
{
    ASafariPath path;
    m_bNetworkComplete = false;
    if (!ValidatePoint(from) || !ValidatePoint(to))
    {
        return false;
    }
    if (!path.Initialise(from, to, end, 1.8f, direction, flags, allowGates))
    {
        return false;
    }
    m_iPathLength += path.GetLengthInUIBlocks();
    m_uiLastKnownDir = path.GetLastKnownDirection();
    ASafariUndoNode* undoNode = GetFreeUndoNode();
    undoNode->m_oStart = from;
    undoNode->m_uiDirection = direction;
    m_oUndoList.InsertTail(undoNode);

    path.Reset();
    Toshi::TArray<Toshi::TVector2> points(10);
    points.SetCount(path.GetLengthInUIBlocks());
    Toshi::TArray<Toshi::TVector2>::Iterator it = points.Begin();
    do
    {
        *it = path.GetCurrent();
        ++it;
    } while (!path.Pop());
    for (it = points.Tail(); it != points.Begin(); --it)
    {
        Toshi::TVector2 point = *it;
        CreateRoadPoint(point, false);
    }
    Toshi::TVector2 firstPoint = *it;
    CreateRoadPoint(firstPoint, false);
    points.Clear();
    if (allowGates == true)
    {
        m_oFreePoints.DeleteAll();
        CreateAllSegments();
    }
    return true;
}
