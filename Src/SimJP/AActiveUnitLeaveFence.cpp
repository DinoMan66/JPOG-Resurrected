// AActiveUnit: gives a unit a place to walk to, away from the fence in front of it.
#include "AActiveUnit.h"
#include "ACreatureSteer.h"
#include "AParams.h"
#include "ASteerManager.h"

// Tries a point 18 units ahead, then points to the right and to the left of it
AParam AActiveUnit::LeaveFence(const AParams& params)
{
    if (!(m_uiUnitFlags & 0x800))
    {
        return AParam(false);
    }
    ACreatureSteer& steer = static_cast<ACreatureSteer&>(GetSteer());
    Toshi::TVector3 position;
    Toshi::TVector3 direction;
    Toshi::TVector3 right;
    position = steer.GetPosition();
    direction = steer.GetFacingDir();
    right.CrossProduct(direction, Toshi::TVector3::VEC_NEGY);
    position.Add(direction * 8.0f);
    position.Add(direction * 10.0f);
    Toshi::TVector2 point;
    point.x = position.x;
    point.y = position.z;
    if (ASteerManager::GetSteerManager()->IsPassable(point, steer.GetLevel()))
    {
        m_oTargetPosition = steer.GetPosition();
        m_oTargetPosition.Add(direction * 3.0f);
        return AParam(true);
    }
    position.Add(right * 6.0f);
    point.x = position.x;
    point.y = position.z;
    if (ASteerManager::GetSteerManager()->IsPassable(point, steer.GetLevel()))
    {
        m_oTargetPosition = steer.GetPosition();
        m_oTargetPosition.Add(direction * 3.0f);
        m_oTargetPosition.Add(right * 4.0f);
        return AParam(true);
    }
    position.Subtract(right * 12.0f);
    point.x = position.x;
    point.y = position.z;
    if (ASteerManager::GetSteerManager()->IsPassable(point, steer.GetLevel()))
    {
        m_oTargetPosition = steer.GetPosition();
        m_oTargetPosition.Add(direction * 3.0f);
        m_oTargetPosition.Subtract(right * 4.0f);
        return AParam(true);
    }
    return AParam(false);
}
