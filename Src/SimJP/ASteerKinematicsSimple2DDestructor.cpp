// ASteerKinematicsSimple2D: destruction.
#include "ASteerKinematicsSimple2D.h"

ASteerKinematicsSimple2D::~ASteerKinematicsSimple2D()
{
}

void ASteerKinematicsSimple2D::ReconstructExactFacing(Toshi::TVector3& facing)
{
    facing = m_oSeekTarget - m_oPosition;
    facing.Normalise();
}
