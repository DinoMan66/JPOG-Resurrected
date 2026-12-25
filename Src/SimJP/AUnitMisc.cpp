// AUnit: placing a new unit.
#include "AUnit.h"

void AUnit::InitialiseUnit(const Toshi::TVector3& position, const Toshi::TVector3& facing)
{
    SetPosition(position);
    SetFacing(facing);
}
