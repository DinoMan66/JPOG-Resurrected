// Toshi::TQuaternion: the product of two rotations (this one, then other).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TKernelMisc.h"
#include "TVector.h"

namespace Toshi {

TQuaternion& TQuaternion::operator*=(const TQuaternion& other)
{
    float x1 = x;
    float x2 = other.x;
    float y2 = other.y;
    float z2 = other.z;
    float w2 = other.w;
    float y1 = y;
    float z1 = z;
    float w1 = w;
    x = ((x1 * w2 + z2 * y1) - y2 * z1) + x2 * w1;
    y = x2 * z1 + (y1 * w2 - z2 * x1) + y2 * w1;
    z = w1 * z2 + (y2 * x1 - x2 * y1) + z1 * w2;
    w = (-(y2 * y1 + x2 * x1) - z2 * z1) + w2 * w1;
    return *this;
}

} // namespace Toshi
