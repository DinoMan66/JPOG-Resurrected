// Z:\Toshi\Source\TKernel\TQuaternion.cpp - the rotation between two directions and the one of three angles.
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include <math.h>
#include "TKernelMisc.h"
#include "TVector.h"

namespace Toshi {

// Turns "from" to "to". Opposite directions have no axis of their own: any one at a right angle does.
void TQuaternion::SetVectorDirection(const TVector3& to, const TVector3& from)
{
    TVector3 axis;
    axis.CrossProduct(from, to);
    float length = axis.Magnitude();
    if (length > TMath::FLOATEPSILON) {
        axis.Divide(length);
        float cosine = TVector3::DotProduct(from, to);
        float angle;
        if (cosine > 1.0f - TMath::FLOATEPSILON) {
            angle = 0.0f;
        } else if (cosine < -1.0f + TMath::FLOATEPSILON) {
            angle = TMath::PI;
        } else {
            angle = TMath::ACos(cosine);
        }
        SetRotation(axis, angle);
    } else if (TVector3::DotProduct(from, to) >= 0.0f) {
        Set(0.0f, 0.0f, 0.0f, 1.0f);
    } else {
        TVector3 perpendicular;
        perpendicular = from;
        if (fabs(from.y) >= 0.95f) {
            perpendicular.RotateX(TMath::PI * (1.0f / 180.0f) * 90.0f);
        } else {
            perpendicular.RotateY(TMath::PI * (1.0f / 180.0f) * 90.0f);
        }
        *this = IDENTITY;
        RotateAroundAxis(perpendicular, TMath::PI * (1.0f / 180.0f) * 180.0f);
    }
}

void TQuaternion::SetFromEulerRollPitchYaw(float roll, float pitch, float yaw)
{
    float sinRoll;
    float cosRoll;
    float sinPitch;
    float cosPitch;
    float sinYaw;
    float cosYaw;
    TMath::SinCos(roll * 0.5f, sinRoll, cosRoll);
    TMath::SinCos(pitch * 0.5f, sinPitch, cosPitch);
    TMath::SinCos(yaw * 0.5f, sinYaw, cosYaw);
    float cosPitchCosYaw = cosPitch * cosYaw;
    float sinPitchSinYaw = sinPitch * sinYaw;
    w = cosRoll * cosPitchCosYaw + sinRoll * sinPitchSinYaw;
    x = sinRoll * cosPitchCosYaw - cosRoll * sinPitchSinYaw;
    y = cosRoll * sinPitch * cosYaw + sinRoll * cosPitch * sinYaw;
    z = cosRoll * cosPitch * sinYaw - sinRoll * sinPitch * cosYaw;
}

} // namespace Toshi
