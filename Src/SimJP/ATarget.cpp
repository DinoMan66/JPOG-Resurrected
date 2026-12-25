// ATarget: something a unit or the player can aim at.
#include "ATarget.h"
#include "ATargetController.h"
#include "TNewDelete.h"
#include "ASteer.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ATarget)

int ATarget::GetTargetType()
{
    return m_iTargetType;
}

void ATarget::ClearTargetController()
{
    m_pTargetController = 0;
}

void ATarget::SetTargetController(const ATargetController& controller)
{
    m_pTargetController = &controller;
}

Toshi::TVector2 ATarget::GetTargettedTerrain2D()
{
    const Toshi::TVector3& position = GetTargettedTerrain();
    return Toshi::TVector2(position.x, position.z);
}

AUnit* ATarget::GetTargettedUnitPrecise(AUnit* ignore, const AGeom** geom, Toshi::TVector3* position)
{
    return GetTargettedUnit(ignore, geom, position);
}

bool ATarget::OnUpdate(float deltaTime)
{
    if (m_pTargetController)
        m_pTargetController->RequestTargetPosition(*this);
    return TTask::OnUpdate(deltaTime);
}

AUnit* ATarget::GetTargettedUnit(AUnit* ignore, const AGeom** geom, Toshi::TVector3* position)
{
    if (m_iTargetType == 0)
        return GetUnitForPosition(ignore);
    if (m_iTargetType == 1)
        return GetUnitForRayIntersection(ignore, geom, position);
    return 0;
}

void ATarget::SetTargetRay(const Toshi::TVector3& origin, const Toshi::TVector3& direction)
{
    m_iTargetType = 1;
    m_oPosition = origin;
    m_oDirection = direction;
    m_bTargetIsUnit = false;
}

bool ATarget::OnCreate()
{
    return TTask::OnCreate();
}

void ATarget::SetTargetUnit(AUnit* unit)
{
    m_iTargetType = 0;
    Toshi::TVector3 position = unit->GetSteerPointer()->GetPosition();
    m_oPosition = position;
    m_oUnk3C = position;
    m_bTargetIsUnit = true;
}
