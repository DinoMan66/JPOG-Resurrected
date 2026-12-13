// APrimComposite (SimJP.exe): it has no size of its own.
#include "TVector.h"
#include "APrimComposite.h"

void APrimComposite::GetBoundingSphere(Toshi::TSphere& sphere) const
{
    sphere.Set(Toshi::TVector3::VEC_ZERO, 0.0f);
}
