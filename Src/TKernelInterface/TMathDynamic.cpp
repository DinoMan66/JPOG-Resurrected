// Z:\Toshi\Source\TKernel\TMath.cpp - functions that call other functions of the class out of line (TU-split rule).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include <math.h>
#include "TKernelMisc.h"
#include "TVector.h"

namespace Toshi {

// Works on the bits of the float: the exponent is a logarithm to the base of two
float __stdcall TMath::ApproxPow(float base, float exponent)
{
    int bits = *reinterpret_cast<int*>(&base);
    bits = static_cast<int>(bits * exponent + (1.0f - exponent) * 1065353216.0f);
    return *reinterpret_cast<float*>(&bits);
}

// The time until two moving spheres touch: 0 when they already do, -1 when they never will
float __stdcall TMath::SphereIntersectionDynamic(const TVector3& centreA, float radiusA, const TVector3& velocityA, const TVector3& centreB, float radiusB,
                                                 const TVector3& velocityB)
{
    TVector3 velocity;
    TVector3 direction;
    TVector3 offset;
    velocity = velocityA - velocityB;
    float speed = velocity.Magnitude();
    direction = velocity / speed;
    offset = centreB - centreA;
    float distance = offset.Magnitude();
    float radius = radiusB + radiusA;
    if (distance > radius) {
        if (speed < FLOATEPSILON) {
            return -1.0f;
        }
        if (TVector3::DotProduct(offset, velocity) < 0.0f) {
            return -1.0f;
        }
        offset / speed;             // the original calls the operator and does not use the result
        float along = TVector3::DotProduct(offset, direction);
        float closestSq = distance * distance - along * along;
        float radiusSq = radius * radius;
        if (radiusSq < closestSq) {
            return -1.0f;
        }
        float remainderSq = radiusSq - closestSq;
        if (remainderSq < 0.0f) {
            return -1.0f;
        }
        return (along - sqrt(remainderSq)) / speed;
    }
    return 0.0f;
}

// Moves a point that is inside the capsule along "direction": sets the time at which it leaves. The result is 1, or 0 for a
// point that is outside.
float __stdcall TMath::PushPointOutOfCapsule2D(const TVector2& capsuleStart, const TVector2& capsuleEnd, float radius, const TVector2& normal,
                                               const TVector2& direction, TVector2& point, float& time)
{
    float hitTime = 999999.9f;
    TVector2 axis;
    axis = capsuleEnd;
    axis.Subtract(capsuleStart);
    time = 0.0f;
    float result;
    float t0;
    float t1;
    if (PointVsPlane2DF(axis, capsuleEnd, point) > 0.0f) {
        TVector2 offset;
        offset = point;
        offset.Subtract(capsuleEnd);
        if (radius * radius < offset.MagnitudeSq()) {
            return 0.0f;
        }
        if (RayVsCircle2D(point, direction, capsuleEnd, radius, t0, t1) == 0) {
            return 0.0f;
        }
        result = Max(t0, t1);
    } else if (PointVsPlane2DF(axis, capsuleStart, point) < 0.0f) {
        TVector2 offset;
        offset = point;
        offset.Subtract(capsuleStart);
        if (radius * radius < offset.MagnitudeSq()) {
            return 0.0f;
        }
        if (RayVsCircle2D(point, direction, capsuleStart, radius, t0, t1) == 0) {
            return 0.0f;
        }
        result = Max(t0, t1);
    } else {
        TVector2 side;
        side = normal;
        side.Multiply(radius);
        side.Add(capsuleStart);
        if (PointVsPlane2D(normal, side, point) == true) {
            return 0.0f;
        }
        RaySegmentVsLine2D(point, direction, side, axis, hitTime);
        if (RaySegmentVsLine2D(point, direction, capsuleStart, normal, hitTime) == true) {
            if (RayVsCircle2D(point, direction, capsuleStart, radius, t0, t1) > 0) {
                result = Max(t0, t1);
            } else {
                result = hitTime;
            }
        } else if (RaySegmentVsLine2D(point, direction, capsuleEnd, normal, hitTime) == true) {
            if (RayVsCircle2D(point, direction, capsuleEnd, radius, t0, t1) > 0) {
                result = Max(t0, t1);
            } else {
                result = hitTime;
            }
        } else {
            result = hitTime;
        }
    }
    if (result > 0.0f) {
        result += 0.01f;
    }
    time = result;
    return 1.0f;
}

// "time" is how far the ray goes, and then where it meets the capsule. Zone 0 is between the ends, 1 and 2 are the ends.
bool __stdcall TMath::RayVsCapsule2D(const TVector2& origin, const TVector2& direction, float& time, const TVector2& capsuleStart, const TVector2& capsuleEnd,
                                     float radius)
{
    TVector2 end = origin + direction * time;
    int startZone = GetCapsuleZone(origin, capsuleStart, capsuleEnd, radius);
    int endZone = GetCapsuleZone(end, capsuleStart, capsuleEnd, radius);
    bool zones[3] = { false, false, false };
    bool hit = false;
    zones[startZone] = true;
    zones[endZone] = true;
    if (zones[1] && zones[2]) {
        zones[0] = true;
    }

    if (zones[0]) {
        TVector2 axis;
        axis = capsuleEnd;
        axis.Subtract(capsuleStart);
        axis.Normalise();
        TVector2 normal;
        normal = axis;
        normal.SetPerpendicular();
        TVector2 offset;
        offset = normal;
        offset.Multiply(radius);
        TVector2 startLeft = capsuleStart + offset;
        TVector2 startRight = capsuleStart - offset;
        TVector2 endLeft = capsuleEnd + offset;
        TVector2 endRight = capsuleEnd - offset;
        bool sideHit = false;
        float nearest = 2.0f;
        float along;
        float alongSide;
        if (LineVsLine2D(origin, end, startLeft, endLeft, along, alongSide) == true) {
            if (alongSide >= 0.0f && alongSide <= 1.0f && along >= 0.0f && along < nearest) {
                sideHit = true;
                nearest = along;
            }
        }
        if (LineVsLine2D(origin, end, startRight, endRight, along, alongSide) == true) {
            if (alongSide >= 0.0f && alongSide <= 1.0f && along >= 0.0f && along < nearest) {
                sideHit = true;
                nearest = along;
            }
        }
        if (sideHit == true) {
            TVector2 path;
            path = end;
            path.Subtract(origin);
            time = path.Magnitude() * nearest;
            hit = true;
        }
    }
    float t0;
    float t1;
    if (zones[1]) {
        if (RayVsCircle2D(origin, direction, capsuleStart, radius, t0, t1) > 0 && t0 < time && t0 >= 0.0f) {
            hit = true;
            time = t0;
        }
    }
    if (zones[2]) {
        if (RayVsCircle2D(origin, direction, capsuleEnd, radius, t0, t1) > 0 && t0 < time && t0 >= 0.0f) {
            hit = true;
            time = t0;
        }
    }
    return hit;
}

} // namespace Toshi
