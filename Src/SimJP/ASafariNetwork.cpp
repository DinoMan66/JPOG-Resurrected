// ASafariNetwork: the route network of the safari rides.
#include "ASafariNetwork.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ASafariNetwork)

int ASafariNetwork::GetPathLength()
{
    return m_iPathLength;
}

int ASafariNetwork::GetIteratorIndex()
{
    return m_iIteratorIndex;
}

unsigned int ASafariNetwork::GetLastKnownDir()
{
    return m_uiLastKnownDir;
}

void ASafariNetwork::StepRecompute()
{
}

void ASafariNetwork::Draw()
{
}

void ASafariNetwork::Recompute()
{
}

int ASafariNetwork::GetWaypointCount()
{
    return m_oPoints.Count();
}

void ASafariNetwork::BuildBaseZone()
{
}

void ASafariNetwork::AddObstacle(AZone& zone)
{
}

void ASafariNetwork::AddObstacle(Toshi::TVector2* points, int count, bool closed)
{
}

void ASafariNetwork::RemoveTrees(Toshi::TVector2& from, Toshi::TVector2& to)
{
}

ASafariPoint* ASafariNetwork::GetStartPoint()
{
    m_iIteratorIndex = 0;
    m_oCurrentPoint = m_oPoints.Head();
    return m_oCurrentPoint.Get();
}

ASafariPoint* ASafariNetwork::GetSafariPoint(int index)
{
    bool found;
    return GetSafariPoint(index, found);
}

// The point is checked first, but it is added whatever the check says.
void ASafariNetwork::AddPoint(Toshi::TVector2& point)
{
    ValidatePoint(point);
    CreateRoadPoint(point, false);
}

ASafariNetwork::ASafariUndoNode* ASafariNetwork::GetFreeUndoNode()
{
    ASafariUndoNode* node;
    if (!m_oFreeUndoNodes.IsEmpty())
    {
        node = m_oFreeUndoNodes.RemoveTail();
    }
    else
    {
        node = new ASafariUndoNode;
    }
    node->m_unk10 = 0;
    node->m_iNumGates = 0;
    return node;
}
