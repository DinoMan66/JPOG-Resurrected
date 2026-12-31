// TMath: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include <math.h>
#include <stdlib.h>
#include <float.h>
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include "TVector.h"
#include "TKernelMisc.h"

namespace Toshi {

// Outward normal of a capsule (segment start-end) at a surface point: radial around the nearer end cap,
// perpendicular to the segment along its side.
void __stdcall TMath::CalculateCapsuleNormal2D(const TVector2& capsuleStart, const TVector2& capsuleEnd, const TVector2& point,
                                               TVector2& normal)
{
    float t = ClosestPointOnLine2D(capsuleStart, capsuleEnd, point);
    if (t < 0.0f) {
        normal = point;
        normal.Subtract(capsuleStart);
        normal.Normalise();
    } else if (t > 1.0f) {
        normal = point;
        normal.Subtract(capsuleEnd);
        normal.Normalise();
    } else {
        normal = capsuleEnd;
        normal.Subtract(capsuleStart);
        normal.Normalise();
        normal.SetPerpendicular();
        if (!PointVsPlane2D(normal, capsuleStart, point)) {
            normal.Negate();
        }
    }
}

bool __stdcall TMath::LineSegmentVsLineSegment2D(const TVector2& a, const TVector2& b, const TVector2& c, const TVector2& d, TVector2& hit)
{
    float s;
    float t;
    if (LineVsLine2D(a, b, c, d, s, t) == true && s >= 0.0f && t >= 0.0f && s <= 1.0f && t <= 1.0f) {
        hit = b;
        hit.Subtract(a);
        hit.Multiply(s);
        hit.Add(a);
        return true;
    }
    return false;
}

// Which part of a capsule a point lies in: 0 = start cap, 1 = middle, 2 = end cap.
int __stdcall TMath::GetCapsuleZone(const TVector2& point, const TVector2& start, const TVector2& end, float radius)
{
    TVector2 axis;
    axis = end;
    axis.Subtract(start);
    if (PointVsPlane2D(axis, end, point)) {
        return 2;
    }
    if (!PointVsPlane2D(axis, start, point)) {
        return 1;
    }
    return 0;
}

bool __stdcall TMath::PointInsideCapsule2D(const TVector2& capsuleStart, const TVector2& capsuleEnd, float radius,
                                           const TVector2& point)
{
    float t = ClosestPointOnLine2D(capsuleStart, capsuleEnd, point);
    Clip(t, 0.0f, 1.0f);
    TVector2 closest;
    closest.Lerp(capsuleStart, capsuleEnd, t);
    TVector2 delta;
    delta = closest - point;
    return delta.MagnitudeSq() <= radius * radius ? true : false;
}

} // namespace Toshi
