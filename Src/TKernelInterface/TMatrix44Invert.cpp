// TMatrix44: the inverse of a full matrix. Apart from Determinant4, which it calls out of line.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include <math.h>
#include "TKernelMisc.h"
#include "TVector.h"

namespace Toshi {

// Every element is the cofactor of the transposed one, divided by the determinant
bool TMatrix44::Invert4(const TMatrix44& source)
{
    float determinant = source.Determinant4();
    if (determinant != 0.0f)
    {
        float scale = 1.0f / determinant;
        float f11 = (source.m_f22 * (source.m_f33 * source.m_f44 - source.m_f43 * source.m_f34)
                      + source.m_f32 * (source.m_f43 * source.m_f24 - source.m_f23 * source.m_f44)
                      + source.m_f42 * (source.m_f23 * source.m_f34 - source.m_f33 * source.m_f24)) * scale;
        float f12 = (source.m_f32 * (source.m_f13 * source.m_f44 - source.m_f43 * source.m_f14)
                      + source.m_f42 * (source.m_f33 * source.m_f14 - source.m_f13 * source.m_f34)
                      + source.m_f12 * (source.m_f43 * source.m_f34 - source.m_f33 * source.m_f44)) * scale;
        float f13 = (source.m_f42 * (source.m_f13 * source.m_f24 - source.m_f23 * source.m_f14)
                      + source.m_f12 * (source.m_f23 * source.m_f44 - source.m_f43 * source.m_f24)
                      + source.m_f22 * (source.m_f43 * source.m_f14 - source.m_f13 * source.m_f44)) * scale;
        float f14 = (source.m_f12 * (source.m_f33 * source.m_f24 - source.m_f23 * source.m_f34)
                      + source.m_f22 * (source.m_f13 * source.m_f34 - source.m_f33 * source.m_f14)
                      + source.m_f32 * (source.m_f23 * source.m_f14 - source.m_f13 * source.m_f24)) * scale;
        float f21 = (source.m_f23 * (source.m_f31 * source.m_f44 - source.m_f41 * source.m_f34)
                      + source.m_f33 * (source.m_f41 * source.m_f24 - source.m_f21 * source.m_f44)
                      + source.m_f43 * (source.m_f21 * source.m_f34 - source.m_f31 * source.m_f24)) * scale;
        float f22 = (source.m_f33 * (source.m_f11 * source.m_f44 - source.m_f41 * source.m_f14)
                      + source.m_f43 * (source.m_f31 * source.m_f14 - source.m_f11 * source.m_f34)
                      + source.m_f13 * (source.m_f41 * source.m_f34 - source.m_f31 * source.m_f44)) * scale;
        float f23 = (source.m_f43 * (source.m_f11 * source.m_f24 - source.m_f21 * source.m_f14)
                      + source.m_f13 * (source.m_f21 * source.m_f44 - source.m_f41 * source.m_f24)
                      + source.m_f23 * (source.m_f41 * source.m_f14 - source.m_f11 * source.m_f44)) * scale;
        float f24 = (source.m_f13 * (source.m_f31 * source.m_f24 - source.m_f21 * source.m_f34)
                      + source.m_f23 * (source.m_f11 * source.m_f34 - source.m_f31 * source.m_f14)
                      + source.m_f33 * (source.m_f21 * source.m_f14 - source.m_f11 * source.m_f24)) * scale;
        float f31 = (source.m_f24 * (source.m_f31 * source.m_f42 - source.m_f41 * source.m_f32)
                      + source.m_f34 * (source.m_f41 * source.m_f22 - source.m_f21 * source.m_f42)
                      + source.m_f44 * (source.m_f21 * source.m_f32 - source.m_f31 * source.m_f22)) * scale;
        float f32 = (source.m_f34 * (source.m_f11 * source.m_f42 - source.m_f41 * source.m_f12)
                      + source.m_f44 * (source.m_f31 * source.m_f12 - source.m_f11 * source.m_f32)
                      + source.m_f14 * (source.m_f41 * source.m_f32 - source.m_f31 * source.m_f42)) * scale;
        float f33 = (source.m_f44 * (source.m_f11 * source.m_f22 - source.m_f21 * source.m_f12)
                      + source.m_f14 * (source.m_f21 * source.m_f42 - source.m_f41 * source.m_f22)
                      + source.m_f24 * (source.m_f41 * source.m_f12 - source.m_f11 * source.m_f42)) * scale;
        float f34 = (source.m_f14 * (source.m_f31 * source.m_f22 - source.m_f21 * source.m_f32)
                      + source.m_f24 * (source.m_f11 * source.m_f32 - source.m_f31 * source.m_f12)
                      + source.m_f34 * (source.m_f21 * source.m_f12 - source.m_f11 * source.m_f22)) * scale;
        float f41 = (source.m_f21 * (source.m_f42 * source.m_f33 - source.m_f32 * source.m_f43)
                      + source.m_f31 * (source.m_f22 * source.m_f43 - source.m_f42 * source.m_f23)
                      + source.m_f41 * (source.m_f32 * source.m_f23 - source.m_f22 * source.m_f33)) * scale;
        float f42 = (source.m_f31 * (source.m_f42 * source.m_f13 - source.m_f12 * source.m_f43)
                      + source.m_f41 * (source.m_f12 * source.m_f33 - source.m_f32 * source.m_f13)
                      + source.m_f11 * (source.m_f32 * source.m_f43 - source.m_f42 * source.m_f33)) * scale;
        float f43 = (source.m_f41 * (source.m_f22 * source.m_f13 - source.m_f12 * source.m_f23)
                      + source.m_f11 * (source.m_f42 * source.m_f23 - source.m_f22 * source.m_f43)
                      + source.m_f21 * (source.m_f12 * source.m_f43 - source.m_f42 * source.m_f13)) * scale;
        float f44 = (source.m_f11 * (source.m_f22 * source.m_f33 - source.m_f32 * source.m_f23)
                      + source.m_f21 * (source.m_f32 * source.m_f13 - source.m_f12 * source.m_f33)
                      + source.m_f31 * (source.m_f12 * source.m_f23 - source.m_f22 * source.m_f13)) * scale;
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
        return true;
    }
    return false;
}

// The same inverse from the determinants of the 2x2 blocks of two rows, in the two left (leftNM) and the two right columns (rightNM)
bool TMatrix44::InvertArbitrary(const TMatrix44& source)
{
    double left12 = source.m_f22 * source.m_f11 - source.m_f12 * source.m_f21;
    double left13 = source.m_f32 * source.m_f11 - source.m_f12 * source.m_f31;
    double left14 = source.m_f42 * source.m_f11 - source.m_f12 * source.m_f41;
    double left23 = source.m_f32 * source.m_f21 - source.m_f22 * source.m_f31;
    double left24 = source.m_f42 * source.m_f21 - source.m_f22 * source.m_f41;
    double left34 = source.m_f31 * source.m_f42 - source.m_f41 * source.m_f32;
    double right12 = source.m_f24 * source.m_f13 - source.m_f14 * source.m_f23;
    double right13 = source.m_f34 * source.m_f13 - source.m_f14 * source.m_f33;
    double right14 = source.m_f13 * source.m_f44 - source.m_f14 * source.m_f43;
    double right23 = source.m_f34 * source.m_f23 - source.m_f24 * source.m_f33;
    double right24 = source.m_f23 * source.m_f44 - source.m_f24 * source.m_f43;
    double right34 = source.m_f44 * source.m_f33 - source.m_f43 * source.m_f34;
    double f11 = source.m_f42 * right23 - source.m_f32 * right24 + source.m_f22 * right34;
    double f12 = right14 * source.m_f32 - right13 * source.m_f42 - source.m_f12 * right34;
    double f13 = right12 * source.m_f42 - right14 * source.m_f22 + right24 * source.m_f12;
    double f14 = right13 * source.m_f22 - right12 * source.m_f32 - right23 * source.m_f12;
    double determinant = f11 * source.m_f11 + f12 * source.m_f21 + f13 * source.m_f31 + f14 * source.m_f41;
    if (determinant != 0.0)
    {
        double scale = 1.0 / determinant;
        double f21 = source.m_f31 * right24 - right23 * source.m_f41 - source.m_f21 * right34;
        double f22 = right13 * source.m_f41 - right14 * source.m_f31 + source.m_f11 * right34;
        double f23 = right14 * source.m_f21 - right12 * source.m_f41 - right24 * source.m_f11;
        double f24 = right12 * source.m_f31 - right13 * source.m_f21 + right23 * source.m_f11;
        double f31 = left23 * source.m_f44 - left24 * source.m_f34 + left34 * source.m_f24;
        double f32 = left14 * source.m_f34 - left13 * source.m_f44 - left34 * source.m_f14;
        double f33 = left24 * source.m_f14 + (left12 * source.m_f44 - left14 * source.m_f24);
        double f34 = left13 * source.m_f24 - left12 * source.m_f34 - left23 * source.m_f14;
        double f41 = left24 * source.m_f33 - source.m_f23 * left34 - left23 * source.m_f43;
        double f42 = left13 * source.m_f43 + (left34 * source.m_f13 - left14 * source.m_f33);
        double f43 = left14 * source.m_f23 - left24 * source.m_f13 - left12 * source.m_f43;
        double f44 = left23 * source.m_f13 - left13 * source.m_f23 + left12 * source.m_f33;
        m_f11 = f11 * scale;
        m_f21 = f21 * scale;
        m_f12 = f12 * scale;
        m_f31 = f31 * scale;
        m_f13 = f13 * scale;
        m_f41 = f41 * scale;
        m_f14 = f14 * scale;
        m_f22 = f22 * scale;
        m_f32 = f32 * scale;
        m_f23 = f23 * scale;
        m_f42 = f42 * scale;
        m_f24 = f24 * scale;
        m_f33 = f33 * scale;
        m_f43 = f43 * scale;
        m_f34 = f34 * scale;
        m_f44 = f44 * scale;
        return true;
    }
    return false;
}

} // namespace Toshi
