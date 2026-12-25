// ARoadPoint: a point of the road network.
#include "ARoadPoint.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "AParkInfo.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadPoint)

void ARoadPoint::ClearTemptationChanged()
{
    m_ucFlags &= ~1;
}

bool ARoadPoint::GetFlag(unsigned char flag)
{
    return (m_ucFlags & flag) != 0;
}

void ARoadPoint::SetFlag(unsigned char flag, bool set)
{
    if (set)
    {
        m_ucFlags |= flag;
    }
    else
    {
        m_ucFlags &= ~flag;
    }
}

void ARoadPoint::ClearFlag(unsigned char flag)
{
    m_ucFlags &= ~flag;
}

void ARoadPoint::SetFlag(unsigned char flag)
{
    m_ucFlags |= flag;
}

ARoadIntersection* ARoadPoint::GetRoadIntersection() const
{
    return m_pIntersection;
}

bool ARoadPoint::IsValid() const
{
    return (m_ucFlags & 2) == 0;
}

bool ARoadPoint::IsIntersection() const
{
    return m_pIntersection != 0;
}

bool ARoadPoint::DoesConnectionExist(CONNECTION_FLAGS flags)
{
    return (m_ucConnections & flags) != 0;
}

Toshi::TNodeList<ARoadSegmentRefNode>& ARoadPoint::GetRoadSegmentList()
{
    return m_oSegments;
}

const Toshi::TNodeList<ARoadSegmentRefNode>& ARoadPoint::GetSegments() const
{
    return m_oSegments;
}

void ARoadPoint::Destroy()
{
    m_ucFlags |= 2;
    if (m_pIntersection != 0)
    {
        m_pIntersection->RemoveAllBuildings();
    }
    DeleteAllSegments();
    delete this;
}

bool ARoadPoint::IsTemptatationChanged()
{
    if ((m_ucFlags & 1) == 0)
    {
        return false;
    }
    return m_pIntersection ? true : false;
}

void ARoadPoint::RemoveAllBuildings()
{
    if (m_pIntersection != 0)
    {
        m_pIntersection->RemoveAllBuildings();
    }
}

void __stdcall ARoadPoint::StartUpdateRenderPoints()
{
    m_iActiveVisibleList = !m_iActiveVisibleList;
}

void ARoadPoint::SafeDirtyTemptation()
{
    if (m_pIntersection != 0)
    {
        m_ucFlags |= 1;
    }
}

void ARoadPoint::SetTemptationChanged()
{
    m_ucFlags |= 1;
}

bool ARoadPoint::DoesSatisfyDrive(unsigned char drive) const
{
    return false;
}

void ARoadPoint::Draw()
{
}

void ARoadPoint::StopJustBeingCleaned()
{
    m_ucFlags &= ~0x10;
}

void ARoadPoint::MakeClean()
{
    m_ucFlags |= 0x10;
    m_ucFlags &= ~8;
    BuildDecals();
}

void ARoadPoint::MakeDirty()
{
    m_ucFlags &= ~0x10;
    m_ucFlags |= 8;
    BuildDecals();
}

bool ARoadPoint::HasJustBeenCleaned() const
{
    return (m_ucFlags & 0x10) != 0;
}

bool ARoadPoint::IsClean() const
{
    return (m_ucFlags & 8) == 0;
}

bool ARoadPoint::IsDirty() const
{
    return (m_ucFlags & 8) != 0;
}

void ARoadPoint::SetAttachmentBuilding(bool attachment)
{
    if (attachment)
    {
        m_ucFlags |= 0x20;
    }
    else
    {
        m_ucFlags &= ~0x20;
    }
}

bool ARoadPoint::IsAttachmentBuilding() const
{
    return (m_ucFlags & 0x20) != 0;
}

AVisitorTemptation& ARoadIntersection::GetTemptation()
{
    return *this;
}

void ARoadPoint::GetSegmentNormal(signed char segment, Toshi::TVector2& direction)
{
    GetSegmentDirection((segment + 2) & 7, direction);
}

Toshi::TVector2 ARoadPoint::GetPosition2D() const
{
    return Toshi::TVector2(m_oPosition.m_sX, m_oPosition.m_sY);
}

void ARoadPoint::CheckRemoveCausesEmpty()
{
    int links = m_oSegments.m_iCount;
    links += GetNumBuildings();
    if (links <= 1)
    {
        m_ucFlags |= 2;
    }
}

// Paths only get dirty when the park's visitors are messy enough to need cleaners.
bool __stdcall ARoadPoint::ShouldAnyRoadPointsBeDirty()
{
    return AParkManager::GetParkInfo()->GetCleanerVisitorLevel() >= 1;
}

bool ARoadPoint::IsLinkedToBuilding(unsigned int uid) const
{
    if (m_pIntersection)
    {
        int count = m_pIntersection->GetNumBuildings();
        for (int i = 0; i < count; i++)
        {
            if (m_pIntersection->GetBuilding(i)->GetUID() == uid)
            {
                return true;
            }
        }
    }
    return false;
}

// A point where more than two road segments meet gets an intersection (flag bit 0)
void ARoadPoint::AddIntersectionIfNeeded(bool force)
{
    if (m_pIntersection == 0 && (m_oSegments.Count() > 2 || force))
    {
        m_pIntersection = new ARoadIntersection();
        m_ucFlags |= 1;
    }
}
