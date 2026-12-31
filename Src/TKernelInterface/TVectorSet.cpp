// The exported Set(x, y[, z[, w]]) of TVector2, TVector3 and TVector4. They have their own file, because the component
// constructors in TVectorConstructors.cpp call them. Every other file keeps them inline (TVector.h).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#define TVECTOR_CTORS_OUT_OF_LINE
#include "TVector.h"

namespace Toshi {

void TVector2::Set(float _x, float _y)
{
    x = _x;
    y = _y;
}

void TVector3::Set(float _x, float _y, float _z)
{
    x = _x;
    y = _y;
    z = _z;
}

void TVector4::Set(float _x, float _y, float _z, float _w)
{
    x = _x;
    y = _y;
    z = _z;
    w = _w;
}

} // namespace Toshi
