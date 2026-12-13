// ARoadPoint: a point of the road network.
#include "ARoadPoint.h"
#include "TNewDelete.h"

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

int ARoadPoint::GetAddonIndex() const
{
    if (m_pAddon != 0)
    {
        return m_pAddon->m_cType;
    }
    return -1;
}

ARoadIntersection* ARoadPoint::GetRoadIntersection() const
{
    return m_pIntersection;
}

bool ARoadPoint::IsValid() const
{
    return (m_ucFlags & 2) == 0;
}

const AVisitorTemptation* ARoadPoint::GetTemptation() const
{
    if (m_pIntersection != 0)
    {
        return m_pIntersection;
    }
    return 0;
}

bool ARoadPoint::IsIntersection() const
{
    return m_pIntersection != 0;
}

const ARoadPoint::RoadPosition& ARoadPoint::GetPosition() const
{
    return m_oPosition;
}

bool ARoadPoint::DoesConnectionExist(CONNECTION_FLAGS flags)
{
    return (m_ucConnections & flags) != 0;
}

Toshi::TNodeList<ARoadSegmentRefNode>& ARoadPoint::GetRoadSegmentList()
{
    return m_oSegments;
}

int ARoadPoint::GetNumSegments() const
{
    return m_oSegments.Count();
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
        m_pIntersection->f6157e0();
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
    if (m_pIntersection == 0)
    {
        return false;
    }
    return true;
}

void ARoadPoint::RemoveAllBuildings()
{
    if (m_pIntersection != 0)
    {
        m_pIntersection->f6157e0();
    }
}

void __stdcall ARoadPoint::StartUpdateRenderPoints()
{
    ms_iUpdateRenderPoints = !ms_iUpdateRenderPoints;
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
