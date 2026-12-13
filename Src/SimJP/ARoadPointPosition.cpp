// ARoadPoint: its position in the world.
#include "ARoadPoint.h"

Toshi::TVector3 ARoadPoint::GetPosition3D() const
{
    return Toshi::TVector3(m_oPosition.m_sX, 0.0f, m_oPosition.m_sY);
}
