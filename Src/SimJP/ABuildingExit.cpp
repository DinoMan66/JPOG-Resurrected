// ABuildingExit: a doorway of a building and its road connection.
#include "ABuildingExit.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ABuildingExit)

void ABuildingExit::GetRoadPosition(Toshi::TVector2& position)
{
    position.x = static_cast<float>(m_iRoadX);
    position.y = static_cast<float>(m_iRoadY);
}

void ABuildingExit::SetFlags(int flags)
{
    m_iFlags = flags;
}

bool ABuildingExit::DoesHaveAnyInteriorLinks() const
{
    return m_iNumInteriorLinks > 0;
}

const bool ABuildingExit::IsFlagSafariRest() const
{
    return (m_iFlags & 0x20) != 0;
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

ASafariPoint* ABuildingExit::GetSafariPoint() const
{
    return m_pSafariPoint;
}

ARoadPoint* ABuildingExit::GetRoadPoint() const
{
    return m_pRoadPoint;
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

const bool ABuildingExit::IsNormalRoadPoint() const
{
    if ((m_iFlags & 1) != 0 || (m_iFlags & 4) != 0 || (m_iFlags & 8) != 0 || (m_iFlags & 0x10) != 0)
    {
        return false;
    }
    return true;
}

const bool ABuildingExit::IsSafariRoadPoint() const
{
    if ((m_iFlags & 8) != 0 || (m_iFlags & 0x10) != 0 || (m_iFlags & 0x20) != 0)
    {
        return true;
    }
    return false;
}

void ABuildingExit::SetPosition(const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    m_oPosition = position;
    m_oDirection = direction;
}
