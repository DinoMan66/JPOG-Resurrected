// ASteerKinematicsSimple2D: the constructor.
#define TVECTOR_IMPLICIT_COPY
#include "ASteerKinematicsSimple2D.h"

ASteerKinematicsSimple2D::ASteerKinematicsSimple2D()
    : m_fSeekConstant(0.0f), m_fSpeed(0.0f), m_oPosition(Toshi::TVector3::VEC_ZERO), m_oSeekTarget(Toshi::TVector3::VEC_ZERO)
{
}
