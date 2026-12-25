// ASteerKinematicsBuilding: the steering kinematics of something in a building.
#include "ASteerKinematicsBuilding.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASteerKinematicsBuilding)

void ASteerKinematicsBuilding::Imp_SetLockToGround(bool lock)
{
    m_bLockToGround = lock;
}

float ASteerKinematicsBuilding::Imp_GetAngularVelocity() const
{
    return 0.0f;
}

ASteerFacing* ASteerKinematicsBuilding::Imp_GetFacing()
{
    return 0;
}

const Toshi::TVector3& ASteerKinematicsBuilding::Imp_GetPosition() const
{
    return m_oPosition;
}

float ASteerKinematicsBuilding::Imp_GetSpeed() const
{
    return m_fSpeed;
}
