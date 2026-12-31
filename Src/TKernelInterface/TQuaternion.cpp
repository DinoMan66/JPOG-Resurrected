// Z:\Toshi\Source\TKernel\TQuaternion.cpp - quaternion (x, y, z, w).
// Only the simple members are written. Skipped: anything using SinCos, IDENTITY/VEC3_ZERO_ROTATION or float
// globals (Normalise, Lerp, RotateVector, the Euler conversions other than GetEulerXYZ, operator/(float), operator*(quaternion)).
// The (x, y, z, w) constructor and Set(x, y, z, w) are inline in TVector.h.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include <math.h>
#include "TKernelMisc.h"
#include "TVector.h"

namespace Toshi {

const TVector4& TQuaternion::AsVector4() const
{
    return *(const TVector4*)this;
}

TVector4& TQuaternion::AsVector4()
{
    return *(TVector4*)this;
}

void TQuaternion::Slerp(const TQuaternion& target, float t)
{
    Slerp(*this, target, t);
}

void TQuaternion::GetVectorDirection(TVector3& direction) const
{
    RotateVector(direction, *this, VEC3_ZERO_ROTATION);
}

// Rotates v by q: q * v * inverse(q), with v treated as a pure quaternion (w = 0).
void __stdcall TQuaternion::RotateVector(TVector3& result, const TQuaternion& rotation, const TVector3& vector)
{
    TQuaternion inverse(rotation);
    inverse.SetInverse();
    TQuaternion pure(vector.x, vector.y, vector.z, 0.0f);
    TQuaternion rotated(rotation);
    rotated *= pure;
    TQuaternion product(rotated);
    product *= inverse;
    result = TVector3(product.x, product.y, product.z);
}

// The same rotation for a TVector4; the result's w is 1.
void __stdcall TQuaternion::RotateVector(TVector4& result, const TQuaternion& rotation, const TVector4& vector)
{
    TQuaternion inverse(rotation);
    inverse.SetInverse();
    TQuaternion pure(vector.x, vector.y, vector.z, 0.0f);
    TQuaternion rotated(rotation);
    rotated *= pure;
    TQuaternion product(rotated);
    product *= inverse;
    result = TVector4(product.x, product.y, product.z, 1.0f);
}

float TQuaternion::Magnitude() const
{
    return (float)sqrt(x * x + y * y + z * z + w * w);
}

float TQuaternion::MagnitudeSq() const
{
    return x * x + y * y + z * z + w * w;
}

void TQuaternion::SetIdentity()
{
    *this = IDENTITY;
}

TQuaternion& TQuaternion::operator*=(float s)
{
    x *= s;
    y *= s;
    z *= s;
    w *= s;
    return *this;
}

// The binary divides z by other.y: an original bug, kept as is.
TQuaternion& TQuaternion::operator/=(const TQuaternion& other)
{
    x /= other.x;
    y /= other.y;
    z /= other.y;
    w /= other.w;
    return *this;
}

TQuaternion& TQuaternion::operator+=(const TQuaternion& other)
{
    x += other.x;
    y += other.y;
    z += other.z;
    w += other.w;
    return *this;
}

TQuaternion& TQuaternion::operator-=(const TQuaternion& other)
{
    x -= other.x;
    y -= other.y;
    z -= other.z;
    w -= other.w;
    return *this;
}

bool TQuaternion::operator==(const TQuaternion& other) const
{
    if (x != other.x || y != other.y || z != other.z || w != other.w) {
        return false;
    }
    return true;
}

bool TQuaternion::operator!=(const TQuaternion& other) const
{
    if (x != other.x || y != other.y || z != other.z || w != other.w) {
        return true;
    }
    return false;
}

void TQuaternion::Negate()
{
    x = -x;
    y = -y;
    z = -z;
    w = -w;
}

void TQuaternion::Divide(TQuaternion& result, const TQuaternion& a, const TQuaternion& b)
{
    result = a;
    result /= b;
}

void TQuaternion::Multiply(TQuaternion& result, const TQuaternion& a, const TQuaternion& b)
{
    result = a;
    result *= b;
}

void TQuaternion::Subtract(TQuaternion& result, const TQuaternion& a, const TQuaternion& b)
{
    result = a;
    result -= b;
}

void TQuaternion::Add(TQuaternion& result, const TQuaternion& a, const TQuaternion& b)
{
    result = a;
    result += b;
}

TQuaternion TQuaternion::operator*(float s) const
{
    TQuaternion result = *this;
    result *= s;
    return result;
}

TQuaternion TQuaternion::operator*(const TQuaternion& other) const
{
    TQuaternion result = *this;
    result *= other;
    return result;
}

TQuaternion TQuaternion::operator-(const TQuaternion& other) const
{
    TQuaternion result = *this;
    result -= other;
    return result;
}

TQuaternion TQuaternion::operator+(const TQuaternion& other) const
{
    TQuaternion result = *this;
    result += other;
    return result;
}


void TQuaternion::DebugPrint(const char* label) const
{
}

void TQuaternion::Normalise()
{
    *this /= (float)sqrt(x * x + y * y + z * z + w * w);
}

void TQuaternion::RotateAroundAxis(const TVector3& axis, float angle)
{
    float sine;
    float cosine;
    float halfAngle = angle * 0.5f;
    TMath::SinCos(halfAngle, sine, cosine);
    TQuaternion rotation(axis.x * sine, axis.y * sine, axis.z * sine, cosine);
    *this *= rotation;
}

void TQuaternion::SetRotation(const TVector3& axis, float angle)
{
    float sine;
    float cosine;
    float halfAngle = angle * 0.5f;
    TMath::SinCos(halfAngle, sine, cosine);
    x = axis.x * sine;
    y = axis.y * sine;
    z = axis.z * sine;
    w = cosine;
}

// Flips the quaternion so that its last non-zero component (w first) is positive.
void TQuaternion::MakePrincple()
{
    for (int i = 3; i >= 0; i--)
    {
        float component = (&x)[i];
        if (component != 0.0f)
        {
            if (component < 0.0f)
            {
                Negate();
            }
            return;
        }
    }
}

// Normalised-free linear blend towards the nearer of 'to' and -'to'.
void TQuaternion::Lerp(const TQuaternion& from, const TQuaternion& to, float t)
{
    TQuaternion target;
    if (TVector4::DotProduct4(from.AsVector4(), to.AsVector4()) >= 0.0f)
    {
        target = to;
    }
    else
    {
        target.AsVector4().Negate4(to.AsVector4());
    }
    float inverse = 1.0f - t;
    x = target.x * t + from.x * inverse;
    y = target.y * t + from.y * inverse;
    z = target.z * t + from.z * inverse;
    w = target.w * t + from.w * inverse;
}

TQuaternion TQuaternion::operator/(float scale) const
{
    TQuaternion result = *this;
    if (scale != 0.0f)
    {
        float inverse = 1.0f / scale;
        result *= inverse;
    }
    return result;
}

TQuaternion TQuaternion::operator/(const TQuaternion& other) const
{
    TQuaternion result = *this;
    result /= other;
    return result;
}

TQuaternion& TQuaternion::operator/=(float scale)
{
    if (scale != 0.0f)
    {
        float inverse = 1.0f / scale;
        *this *= inverse;
    }
    return *this;
}

TQuaternion::TQuaternion(const TVector3& axis, float angle)
{
    SetRotation(axis, angle);
}

// The turn around y by the second angle after the turn around x by the first one
void TQuaternion::SetFromEulerYX(const float* angles)
{
    float cosine;
    float sine;
    TMath::SinCos(angles[0] * 0.5f, sine, cosine);
    TQuaternion turnX(sine, 0.0f, 0.0f, cosine);
    TMath::SinCos(angles[1] * 0.5f, sine, cosine);
    TQuaternion turnY(0.0f, sine, 0.0f, cosine);
    *this = turnY;
    *this *= turnX;
}

// Spherical interpolation from "from" to "to" by t; the shorter way round, and a plain blend when the two are
// almost the same (sin(omega) would be close to zero there)
void TQuaternion::Slerp(const TQuaternion& from, const TQuaternion& to, float t)
{
    float cosom = TVector4::DotProduct4(from.AsVector4(), to.AsVector4());
    TVector4 target;
    if (cosom < 0.0f)
    {
        cosom = -cosom;
        target.Negate4(to.AsVector4());
    }
    else
    {
        target = to.AsVector4();
    }
    float scale0;
    float scale1;
    if (1.0f - cosom > DELTA)
    {
        float omega = TMath::ACos(cosom);
        float sinom = sin(omega);
        scale0 = sin((1.0f - t) * omega) / sinom;
        scale1 = sin(t * omega) / sinom;
    }
    else
    {
        scale0 = 1.0f - t;
        scale1 = t;
    }
    x = from.x * scale0 + target.x * scale1;
    y = from.y * scale0 + target.y * scale1;
    z = from.z * scale0 + target.z * scale1;
    w = from.w * scale0 + target.w * scale1;
}


// The rotation as X, Y and Z angles, read from the rotation matrix. Near a quarter turn about Y (cos Y within
// 0.001 of zero) X and Z are not separable, so Z is 0 and X takes the whole of the remaining rotation.
void TQuaternion::GetEulerXYZ(float* euler) const
{
    TMatrix44 matrix;
    matrix.SetFromQuaternion(*this);
    float sinY = matrix.m_f31;
    if (sinY < -1.0f)
    {
        sinY = -1.0f;
    }
    else if (sinY > 1.0f)
    {
        sinY = 1.0f;
    }
    float cosY = sqrt(1.0f - sinY * sinY);
    if (matrix.m_f11 < 0.0f && matrix.m_f33 < 0.0f)
    {
        cosY = -cosY;
    }
    if (cosY > 0.001f || cosY < -0.001f)
    {
        float invCosY = 1.0f / cosY;
        euler[0] = (float)atan2(matrix.m_f32 * invCosY, matrix.m_f33 * invCosY);
        euler[1] = (float)atan2(sinY, cosY);
        euler[2] = (float)atan2(matrix.m_f21 * invCosY, matrix.m_f11 * invCosY);
    }
    else
    {
        euler[0] = (float)atan2(-matrix.m_f32, matrix.m_f22);
        euler[1] = -TMath::ASin(sinY);
        euler[2] = 0.0f;
    }
}

} // namespace Toshi
