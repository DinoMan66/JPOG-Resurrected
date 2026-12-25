// AInteriorPath: the position in a building without an animation.
#include "AInteriorPath.h"
#include "ASteer.h"
#include "AUnitBuilding.h"

void AInteriorPath::GetFakePathPosition(AUnitBuilding& building, Toshi::TVector3& position, Toshi::TVector3& direction)
{
    position = building.GetSteer().GetPosition();
    direction = Toshi::TVector3(1.0f, 0.0f, 0.0f);
}
