// ASafariNetwork: the route network of the safari rides.
#include "ASafariNetwork.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASafariNetwork)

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
    return m_iWaypointCount;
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
    m_pCurrentPoint = m_pStartPoint;
    return m_pCurrentPoint;
}

ASafariPoint* ASafariNetwork::GetSafariPoint(int index)
{
    bool found;
    return GetSafariPoint(index, found);
}
