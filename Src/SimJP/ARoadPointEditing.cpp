// ARoadPoint: adding and removing segments and buildings.
#include "ARoadPoint.h"
#include "ADebugProfile.h"
#include "ARoadSegment.h"
#include "AUnitBuilding.h"
#include "TNewDelete.h"

bool ARoadPoint::RemoveSegments()
{
    if (m_pIntersection == 0 || m_pIntersection->GetNumBuildings() == 0)
    {
        m_ucFlags |= 2;
    }
    DeleteAllSegments();
    bool removed = RemoveEmptySelf();
    if (!removed)
    {
        BuildDecals();
        UpdateAddonPosition();
        return false;
    }
    return removed;
}

bool ARoadPoint::AddSegment(ARoadSegment* segment, bool update)
{
    unsigned char dir = GetSegmentDir(segment);
    if (!(dir & m_ucConnections))
    {
        m_oSegments.InsertTail(new ARoadSegmentRefNode(segment));
        AddIntersectionIfNeeded(false);
        m_ucConnections |= dir;
        BuildDecals();
        SafeDirtyTemptation();
        if (update)
        {
            UpdateAddonPosition();
        }
        return true;
    }
    return false;
}

void ARoadPoint::RemoveSegment(ARoadSegment* segment, bool update)
{
    for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
    {
        if (segment == it->m_pSegment)
        {
            CheckRemoveCausesEmpty();
            m_ucConnections &= ~GetSegmentDir(segment);
            delete m_oSegments.Remove(it.Get());
            RemoveIntersectionIfNotNeeded();
            if (!RemoveEmptySelf())
            {
                BuildDecals();
                if (update)
                {
                    UpdateAddonPosition();
                }
            }
            return;
        }
    }
}

void ARoadPoint::AddBuilding(AUnitBuilding* building, bool update)
{
    if (!IsLinkedToBuilding(building->GetUID()))
    {
        AddIntersectionIfNeeded(true);
        m_pIntersection->AddBuilding(building);
        m_ucConnections |= GetBuildingDir(building);
        SafeDirtyTemptation();
        if (update)
        {
            UpdateAddonPosition();
        }
    }
}

void ARoadPoint::RemoveBuilding(AUnitBuilding& building)
{
    if (m_pIntersection && m_pIntersection->RemoveBuilding(&building))
    {
        RemoveIntersectionIfNotNeeded();
        m_ucConnections &= ~GetBuildingDir(&building);
        BuildDecals();
        UpdateAddonPosition();
    }
    RemoveEmptySelf();
}

void ARoadPoint::GetHighestTemptations(AVisitorTemptation& temptation)
{
    static ADebugProfile s_oProfile;
    GetHighestBuildingTemptations(temptation);
    GetHighestRoadTemptations(temptation);
}
