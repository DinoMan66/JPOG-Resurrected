// AUnitHelicopter: a new helicopter starts at its flying height.
#define TVECTOR_IMPLICIT_COPY
#include "AUnitHelicopter.h"
#include "AHelicopterSteer.h"

void AUnitHelicopter::InitialiseUnit(const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    Toshi::TVector3 start;
    start = position;
    start.y = -static_cast<AHelicopterSteer*>(m_pSteer)->GetFlyingHeight(start);
    AUnit::InitialiseUnit(start, direction);
}
