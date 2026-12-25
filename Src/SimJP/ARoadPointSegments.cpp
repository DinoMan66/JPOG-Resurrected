// ARoadPoint: finding its segments and neighbours.
#include "ARoadPoint.h"
#include "ARoadSegment.h"
#include "ARoadNetwork.h"
#include "ARoadAddonType.h"
#include "AInstanceNode.h"
#include "AUnitBuilding.h"
#include "AParkManager.h"
#include "AParkInfo.h"
#include "ASimJPTerrain.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AGameController.h"
#include "TMath.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool ARoadPoint::IsConnected(ARoadPoint* roadPoint) const
{
    for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
    {
        if (roadPoint == it->m_pSegment->GetOtherEnd(this))
        {
            return true;
        }
    }
    return false;
}

ARoadSegment* ARoadPoint::GetRandomSegment(const ARoadPoint* from) const
{
    if (m_oSegments.IsEmpty())
    {
        return 0;
    }
    int count = m_oSegments.Count();
    if (count == 1)
    {
        return m_oSegments.Begin()->m_pSegment;
    }
    if (from)
    {
        count--;
    }
    int wanted = g_oTheApp.GetRootTask()->GetRandom().GetInt(count);
    int index = 0;
    Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin();
    for (; it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
    {
        if (it->m_pSegment->GetOtherEnd(this) != from)
        {
            if (index == wanted)
            {
                break;
            }
            index++;
        }
    }
    if (it != m_oSegments.End())
    {
        return it->m_pSegment;
    }
    return m_oSegments.Begin()->m_pSegment;
}

ARoadSegment* ARoadPoint::GetRandomNonFullSegment(const ARoadSegment* from, bool clean) const
{
    if (m_oSegments.Count() == 1)
    {
        ARoadSegment* segment = m_oSegments.Begin()->m_pSegment;
        if (clean)
        {
            ARoadPoint* other = segment->GetOtherEnd(this);
            if (segment->IsFull() || other->IsDirty())
            {
                segment = 0;
            }
            return segment;
        }
        if (segment->IsFull())
        {
            segment = 0;
        }
        return segment;
    }
    if (m_oSegments.Count() == 0)
    {
        return 0;
    }
    ARoadSegment* segments[16];
    bool found = false;
    int count = 0;
    for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
    {
        ARoadSegment* segment = it->m_pSegment;
        bool skip = false;
        if (clean)
        {
            skip = segment->GetOtherEnd(this)->IsClean();
        }
        if (!segment->IsFull() && !skip)
        {
            if (segment == from)
            {
                found = true;
            }
            else
            {
                segments[count++] = segment;
            }
        }
    }
    if (count > 0)
    {
        return segments[g_oTheApp.GetRootTask()->GetRandom().GetInt(count)];
    }
    if (found)
    {
        return const_cast<ARoadSegment*>(from);
    }
    return 0;
}

ARoadSegment* ARoadPoint::GetOtherSegment(const ARoadSegment& segment) const
{
    if (m_oSegments.Count() != 2)
    {
        return 0;
    }
    for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
    {
        if (it->m_pSegment != &segment)
        {
            return it->m_pSegment;
        }
    }
    return 0;
}

ARoadSegment* ARoadPoint::GetSegmentForRoadPoint(const ARoadPoint* roadPoint) const
{
    for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
    {
        ARoadSegment* segment = it->m_pSegment;
        if (roadPoint == segment->GetOtherEnd(this))
        {
            return segment;
        }
    }
    return 0;
}

void ARoadPoint::SetToSafariPoint()
{
    m_ucFlags |= 4;
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    int x = m_oPosition.m_sX;
    int z = m_oPosition.m_sY;
    terrain->SetUIFlags(x, z, 0);
    terrain->SetUIFlags(x, z, ASimJPTerrain::s_uiSafariPoint);
}

bool __stdcall ARoadPoint::ShouldAllExistingRoadPointsBeDirty()
{
    int cleaners = AParkManager::GetParkManager()->GetCleanerControllerList()->m_iTotalNumStaff;
    int level = AParkManager::GetParkInfo()->GetCleanerVisitorLevel();
    return cleaners == 0 || level > 2;
}

void ARoadPoint::ConvertOffsetToPosition(const int* const offset, Toshi::TVector3& position)
{
    position.x = m_oPosition.m_sX + offset[0];
    position.z = m_oPosition.m_sY + offset[1];
    AParkManager::GetTerrain()->SafeGetHeightPositionSet(position);
}

void ARoadPoint::SetSelectionNone()
{
    SetLights(g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(0), g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(9));
    AParkManager::GetTerrain()->DestroyDecal(m_pSelectionDecal);
    m_pSelectionDecal = 0;
}

void ARoadPoint::GetHighestRoadTemptations(AVisitorTemptation& temptation)
{
    for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
    {
        int distance;
        ARoadPoint* other = it->m_pSegment->GetOtherIntersection(*this, distance);
        if (other && other != this && !(other->m_ucFlags & 0x80))
        {
            temptation.AddEffect(*other->GetTemptation(), distance, false);
        }
    }
}

void ARoadPoint::GetHighestBuildingTemptations(AVisitorTemptation& temptation)
{
    if (!m_pIntersection)
    {
        return;
    }
    m_pIntersection->CheckForDestroyedBuildings();
    int count = m_pIntersection->GetNumBuildings();
    for (int i = 0; i < count; i++)
    {
        AUnitBuilding* building = m_pIntersection->GetBuilding(i);
        if (building->ShouldAddTemptationForRoadPoint(this))
        {
            temptation.AddEffect(building->GetTemptation(), 1, false);
        }
    }
}

void ARoadPoint::MarkNeighboursAsChanged()
{
    for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
    {
        int distance;
        ARoadPoint* other = it->m_pSegment->GetOtherIntersection(*this, distance);
        if (other && other != this)
        {
            other->m_ucFlags |= 1;
        }
    }
}

// The bit of m_ucConnections for the direction the segment leaves the point in.
unsigned char ARoadPoint::GetSegmentDir(ARoadSegment* segment)
{
    ARoadPoint* other = segment->GetOtherEnd(this);
    int x = other->GetPosition().m_sX - GetPosition().m_sX;
    int z = other->GetPosition().m_sY - GetPosition().m_sY;
    if (x > 0)
    {
        if (z > 0)
        {
            return 2;
        }
        if (z < 0)
        {
            return 0x80;
        }
        return 1;
    }
    if (x < 0)
    {
        if (z > 0)
        {
            return 8;
        }
        if (z < 0)
        {
            return 0x20;
        }
        return 0x10;
    }
    if (z > 0)
    {
        return 4;
    }
    return 0x40;
}

void ARoadPoint::GetSegmentDirection(signed char segment, Toshi::TVector2& direction)
{
    switch (segment)
    {
    case 0:
        direction.x = 1.0f;
        direction.y = 0.0f;
        break;
    case 1:
        direction.x = 0.707107f;
        direction.y = 0.707107f;
        break;
    case 2:
        direction.x = 0.0f;
        direction.y = 1.0f;
        break;
    case 3:
        direction.x = -0.707107f;
        direction.y = 0.707107f;
        break;
    case 4:
        direction.x = -1.0f;
        direction.y = 0.0f;
        break;
    case 5:
        direction.x = -0.707107f;
        direction.y = -0.707107f;
        break;
    case 6:
        direction.x = 0.0f;
        direction.y = -1.0f;
        break;
    case 7:
        direction.x = 0.707107f;
        direction.y = -0.707107f;
        break;
    }
}

bool ARoadPoint::RemoveEmptySelf()
{
    if (m_oSegments.Count() == 0 && (m_pIntersection == 0 || m_pIntersection->GetNumBuildings() == 0))
    {
        delete this;
        return true;
    }
    if (m_pIntersection)
    {
        m_ucFlags |= 1;
    }
    return false;
}

int ARoadPoint::GetDistToBin(int depth, const ARoadPoint* from) const
{
    if (IsBinOnRoadPoint())
    {
        return 0;
    }
    int nearest = Toshi::TMath::MAXINT;
    if (depth > 0)
    {
        depth--;
        for (Toshi::TNodeList<ARoadSegmentRefNode>::Iterator it = m_oSegments.Begin(); it != Toshi::TNodeList<ARoadSegmentRefNode>::Iterator(m_oSegments.End()); ++it)
        {
            ARoadPoint* other = it->m_pSegment->GetOtherEnd(this);
            if (from != other)
            {
                int distance = other->GetDistToBin(depth, this);
                if (distance < nearest - 1)
                {
                    nearest = distance + 1;
                    if (nearest == 1)
                    {
                        return nearest;
                    }
                    depth = distance;
                }
            }
        }
    }
    return nearest;
}
