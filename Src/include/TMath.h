// Toshi math helpers (reconstructed). Min/Max take and return const references: the binary
// compares through the ADDRESS of the operands (lea/cmp [mem]) when they are named objects.
#ifndef TMATH_H
#define TMATH_H
#include "TMemory.h"
namespace Toshi {
class TVector2;
class TMath
{
public:
    TOSHI_API static const float PI;
    TOSHI_API static const float MAXFLOAT;
    TOSHI_API static const float MINFLOAT;
    TOSHI_API static const float FLOATEPSILON;
    TOSHI_API static const float HALF_PI;
    TOSHI_API static const float TWO_PI;
#ifndef MAXINT   // the Platform SDK's basetsd.h defines MAXINT/MININT as macros; files that include it first don't use these
    TOSHI_API static const int MAXINT;
    TOSHI_API static const int MININT;
    TOSHI_API static const unsigned int MAXUINT;
#endif
    TOSHI_API static float __stdcall ACos(float);
    TOSHI_API static float __stdcall ASin(float);
    TOSHI_API static float __stdcall ATan(float);
    TOSHI_API static float __stdcall Exp(float);
    TOSHI_API static float __stdcall Log(float);
    TOSHI_API static float __stdcall LERP(float from, float to, float fraction);
    TOSHI_API static int __stdcall TruncToInt(float);
    TOSHI_API static int __stdcall CeilToInt(float);
    TOSHI_API static int __stdcall FloorToInt(float);
    TOSHI_API static int __stdcall RoundToInt(float value);
    TOSHI_API static void __stdcall Clip(float&, float, float);
    TOSHI_API static void __stdcall SinCos(float angle, float& sine, float& cosine);
    TOSHI_API static void __stdcall NormaliseAngle(float&);
    TOSHI_API static bool __stdcall LineSegmentVsLine2D(const TVector2&, const TVector2&, const TVector2&, const TVector2&, TVector2&);
    TOSHI_API static bool __stdcall LineSegmentVsLineSegment2D(const TVector2& startA, const TVector2& endA, const TVector2& startB,
                                                               const TVector2& endB, TVector2& crossing);
    TOSHI_API static const unsigned short MAXWCHAR;
    TOSHI_API static float __stdcall IncrMaxf(float value, float amount, float maximum);
    TOSHI_API static float __stdcall DecrMinf(float value, float amount, float minimum);
#ifdef TOSHI_MATH_CLIP_INT   // for the files that define or import it: elsewhere it hides the inline template (APlayerInfo::ModifyEntryFee)
    TOSHI_API static void __stdcall Clip(int& value, int minimum, int maximum);
#endif
    template <class T> static void Clip(T& value, const T& low, const T& high)
    {
        if (value < low)
            value = low;
        else if (value > high)
            value = high;
    }
    // Expanded in the callers of the other DLLs (PGUIHorizontalSplit::Pack)
    TOSHI_API static float __stdcall Floor(float value) { return (float)FloorToInt(value); }
    TOSHI_API static float __stdcall Gain(float, float);
    TOSHI_API static float __stdcall Gain075(float value);
    TOSHI_API static float __stdcall Pow(float, float);
    // The kernel exports it, but other modules have it inlined (PGUITRTextureFactory::ReadPPM).
    static int __stdcall RoundUpPow2(int value)
    {
        float f = (float)(value * 2 - 1);
        return 1 << ((*(int*)&f >> 23) - 127);
    }
    template <class T> static const T& Max(const T& a, const T& b) { return (a < b) ? b : a; }
    template <class T> static const T& Min(const T& a, const T& b) { return (b < a) ? b : a; }
};
}
#endif
