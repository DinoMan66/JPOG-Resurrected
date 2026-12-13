// ATarget: something a unit or the player can aim at.
#include "ATarget.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ATarget)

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
