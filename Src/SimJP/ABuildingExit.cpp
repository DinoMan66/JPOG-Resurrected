// ABuildingExit: a doorway of a building and its road connection.
#include "ABuildingExit.h"
#include "ARoadPoint.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ABuildingExit)

void ABuildingExit::GetRoadPosition(Toshi::TVector2& position)
{
    position.x = static_cast<float>(m_iRoadX);
    position.y = static_cast<float>(m_iRoadY);
}

void ABuildingExit::SetFlags(int flags)
{
    m_iFlags = flags;
}

const bool ABuildingExit::IsFlagSafariEnd() const
{
    return (m_iFlags & 0x10) != 0;
}

const bool ABuildingExit::IsFlagSafariStart() const
{
    return (m_iFlags & 8) != 0;
}

const bool ABuildingExit::IsFlagMarker() const
{
    return (m_iFlags & 4) != 0;
}

const bool ABuildingExit::IsFlagSnapToStart() const
{
    return (m_iFlags & 2) != 0;
}

const bool ABuildingExit::IsFlagInteriorOnly() const
{
    return (m_iFlags & 1) != 0;
}

const int ABuildingExit::GetFlags() const
{
    return m_iFlags;
}

const Toshi::TVector3& ABuildingExit::GetDirection() const
{
    return m_oDirection;
}

const Toshi::TVector3& ABuildingExit::GetPosition() const
{
    return m_oPosition;
}

void ABuildingExit::SetSafariPoint(AUnitBuilding* building, ASafariPoint* point)
{
    m_pSafariPoint = point;
}

void ABuildingExit::SetRoadPoint(AUnitBuilding* building, ARoadPoint* roadPoint, bool flag)
{
    if (m_pRoadPoint != 0)
    {
        m_pRoadPoint->RemoveBuilding(*building);
    }
    m_pRoadPoint = roadPoint;
    if (roadPoint != 0)
    {
        roadPoint->AddBuilding(building, flag);
    }
}

const bool ABuildingExit::IsSafariRoadPoint() const
{
    return (m_iFlags & 8) != 0 ? true : (m_iFlags & 0x10) != 0 ? true : false;
}

const bool ABuildingExit::IsNormalRoadPoint() const
{
    return !IsFlagInteriorOnly() && !IsFlagMarker() && (m_iFlags & 8) == 0 && (m_iFlags & 0x10) == 0;
}

void ABuildingExit::SetPosition(const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    m_oPosition = position;
    m_oDirection = direction;
}

void __stdcall ABuildingExit::AddOptionalFlags(Toshi::TPCString& name, int& flags)
{
    if (!name.IsEmpty() && name->CompareNoCase("Blocking", -1) == 0)
    {
        flags |= 0x400;
    }
}
