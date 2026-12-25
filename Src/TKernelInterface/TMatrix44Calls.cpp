// TMatrix44: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include <math.h>
#include "TKernelMisc.h"
#include "TVector.h"

namespace Toshi {

// Transforms a plane (normal + distance) by building two tangent directions on the plane, transforming them and
// the plane's point, and rebuilding the normal from the transformed tangents.
void __stdcall TMatrix44::TransformPlane(TPlane& result, const TMatrix44& m, const TPlane& plane)
{
    const TVector4& normal = plane.AsVector4();
    TVector4 tangent;
    if (fabsf(normal.x) >= fabsf(normal.y)) {
        tangent.Set(-normal.z, 0.0f, normal.x, 1.0f);
    } else {
        tangent.Set(0.0f, normal.z, -normal.y, 1.0f);
    }
    TVector4 bitangent;
    bitangent.CrossProduct(normal, tangent);
    bitangent.w = 1.0f;
    TVector4 point;
    point.Multiply(normal, plane.m_oPlane.w);
    point.w = 1.0f;
    RotateVector(tangent, m, tangent);
    RotateVector(bitangent, m, bitangent);
    result.AsVector4().CrossProduct(tangent, bitangent);
    result.AsVector4().Normalise();
    TransformVector(point, m, point);
    result.m_oPlane.w = TVector4::DotProduct3(result.AsVector4(), point);
    if (m.IsReflected()) {
        result.AsVector4().Negate4();
    }
}

// General inverse for matrices whose last column is (0, 0, 0, 1): invert the 3x3 part through its cofactors,
// then rotate the negated translation. Fails when the 3x3 determinant is zero.
bool TMatrix44::Invert(const TMatrix44& source)
{
    float cofactor11 = source.m_f22 * source.m_f33 - source.m_f23 * source.m_f32;
    float cofactor12 = -(source.m_f12 * source.m_f33 - source.m_f13 * source.m_f32);
    float cofactor13 = source.m_f12 * source.m_f23 - source.m_f13 * source.m_f22;
    float determinant = cofactor12 * source.m_f21 + cofactor11 * source.m_f11 + cofactor13 * source.m_f31;
    if (determinant != 0.0f) {
        float inverse = 1.0f / determinant;
        m_f11 = cofactor11 * inverse;
        m_f12 = cofactor12 * inverse;
        m_f13 = cofactor13 * inverse;
        m_f14 = source.m_f14;
        m_f21 = -(source.m_f33 * source.m_f21 - source.m_f31 * source.m_f23) * inverse;
        m_f22 = (source.m_f33 * source.m_f11 - source.m_f31 * source.m_f13) * inverse;
        m_f23 = -(source.m_f23 * source.m_f11 - source.m_f13 * source.m_f21) * inverse;
        m_f24 = source.m_f24;
        m_f31 = (source.m_f32 * source.m_f21 - source.m_f31 * source.m_f22) * inverse;
        m_f32 = -(source.m_f32 * source.m_f11 - source.m_f31 * source.m_f12) * inverse;
        m_f33 = (source.m_f11 * source.m_f22 - source.m_f12 * source.m_f21) * inverse;
        m_f34 = source.m_f34;
        m_f41 = -source.m_f41;
        m_f42 = -source.m_f42;
        m_f43 = -source.m_f43;
        m_f44 = source.m_f44;
        TVector4& translation = (TVector4&)m_f41;
        RotateVector(translation, *this, translation);
        return true;
    }
    return false;
}

} // namespace Toshi
