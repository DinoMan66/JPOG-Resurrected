// Z:\Toshi\Source\TKernel\TSphere.cpp - bounding sphere stored as origin (xyz) and radius (w).
// Union is not written yet.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TVector.h"
#include <math.h>

namespace Toshi {

TPlane::PlaneComparison TSphere::ComparePlane(TPlane& plane)
{
    float distance = TVector3::DotProduct(plane.GetNormal(), GetOrigin()) - plane.GetD();

    // Signs as the binary has them: a sphere in front of the plane reports PLANE_NEGATIVE.
    return distance <= GetRadius()
        ? (distance < -GetRadius() ? TPlane::PLANE_POSITIVE : TPlane::PLANE_CROSSING)
        : TPlane::PLANE_NEGATIVE;
}

// The smallest sphere around two spheres.  One that lies inside the other changes nothing
void TSphere::Union(TSphere& a, TSphere& b)
{
    TVector3 delta;
    delta.Subtract(b.GetOrigin(), a.GetOrigin());
    float distanceSq = delta.MagnitudeSq();
    float difference = b.GetRadius() - a.GetRadius();
    if (difference > 0.0f) {
        if (difference * difference > distanceSq) {
            *this = b;
            return;
        }
    } else {
        if (difference * difference > distanceSq) {
            *this = a;
            return;
        }
    }
    float distance = (float)sqrt(distanceSq);
    float radius = (a.GetRadius() + b.GetRadius() + distance) * 0.5f;
    m_oSphere.w = radius;
    delta.Multiply((radius - a.GetRadius()) / distance);
    ((TVector3*)&m_oSphere)->Add(a.GetOrigin(), delta);
}

} // namespace Toshi
