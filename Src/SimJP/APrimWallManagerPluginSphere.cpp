// APrimWallManagerPlugin (SimJP.exe): it has no size of its own.
#include "TVector.h"
#include "ARegisteredClasses.h"

void APrimWallManagerPlugin::GetBoundingSphere(Toshi::TSphere& sphere) const
{
    sphere.Set(Toshi::TVector3::VEC_ZERO, 0.0f);
}
