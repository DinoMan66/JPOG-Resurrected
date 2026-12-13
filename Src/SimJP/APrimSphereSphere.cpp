// APrimSphere (SimJP.exe): its bounding sphere.
#include "TVector.h"
#include "APrimSphere.h"

void APrimSphere::GetBoundingSphere(Toshi::TSphere& sphere) const
{
    sphere.Set(Toshi::TVector3::VEC_ZERO, m_fRadius);
}
