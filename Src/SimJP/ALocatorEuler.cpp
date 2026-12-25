// ALocator: euler angles and release.
#include "ALocator.h"
#include "ALocatorSet.h"

void ALocator::GetEuler(Toshi::TVector3& angles)
{
    Toshi::TQuaternion facing;
    GetQuaternion(facing);
    float euler[3];
    facing.GetEulerXYZ(euler);
    angles.Set(euler);
}
