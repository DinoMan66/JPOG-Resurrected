// AInteriorPath: where a unit is.
#include "AInteriorPath.h"
#include "AUnitBuilding.h"

void AInteriorPath::GetUserPosition(AUnitBuilding& building, AUnit& unit, AInteriorPath::AUserData& user, Toshi::TVector3& position, Toshi::TVector3& facing)
{
    GetPathPosition(building, user.GetTime(), position, facing, &unit, &user);
}
