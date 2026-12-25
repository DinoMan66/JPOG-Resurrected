// TMatrix44::Set and the functions that the original inlines it into. Set is kept out of TVector.h because the
// constructor there calls it out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_API __declspec(dllexport)
#include "TVector.h"

namespace Toshi {

inline void TMatrix44::Set(float f11, float f12, float f13, float f14, float f21, float f22, float f23, float f24,
                    float f31, float f32, float f33, float f34, float f41, float f42, float f43, float f44)
{
    m_f11 = f11;
    m_f12 = f12;
    m_f13 = f13;
    m_f14 = f14;
    m_f21 = f21;
    m_f22 = f22;
    m_f23 = f23;
    m_f24 = f24;
    m_f31 = f31;
    m_f32 = f32;
    m_f33 = f33;
    m_f34 = f34;
    m_f41 = f41;
    m_f42 = f42;
    m_f43 = f43;
    m_f44 = f44;
}

// Inverse of a rotation (+ translation) matrix: transpose the 3x3 part, negate the translation, then rotate it.
void TMatrix44::InvertOrthogonal(const TMatrix44& source)
{
    Set(source.m_f11, source.m_f21, source.m_f31, source.m_f14,
        source.m_f12, source.m_f22, source.m_f32, source.m_f24,
        source.m_f13, source.m_f23, source.m_f33, source.m_f34,
        -source.m_f41, -source.m_f42, -source.m_f43, source.m_f44);
    TVector4& translation = (TVector4&)m_f41;
    RotateVector(translation, *this, translation);
}

void TMatrix44::Transpose(const TMatrix44& source)
{
    Set(source.m_f11, source.m_f21, source.m_f31, source.m_f41,
        source.m_f12, source.m_f22, source.m_f32, source.m_f42,
        source.m_f13, source.m_f23, source.m_f33, source.m_f43,
        source.m_f14, source.m_f24, source.m_f34, source.m_f44);
}

} // namespace Toshi
