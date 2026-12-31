// The exported component and copy constructors of TVector2, TVector3 and TVector4. The kernel
// defines them out of line, so its component constructors call Set (0x8bb0, 0x8db0, 0xeb50), which is in TVectorSet.cpp. Every other file keeps
// them inline (TVector.h).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TVECTOR_CTORS_OUT_OF_LINE
#include "TVector.h"

namespace Toshi {

TVector2::TVector2(float _x, float _y)
{
    Set(_x, _y);
}

TVector2::TVector2(const TVector2& o)
{
    x = o.x;
    y = o.y;
}

TVector3::TVector3(float _x, float _y, float _z)
{
    Set(_x, _y, _z);
}

TVector3::TVector3(const TVector3& o)
{
    x = o.x;
    y = o.y;
    z = o.z;
}

TVector4::TVector4(float _x, float _y, float _z, float _w)
{
    Set(_x, _y, _z, _w);
}

TVector4::TVector4(const TVector4& o)
{
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
}

} // namespace Toshi
