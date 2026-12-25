// TVector3: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TOSHI_KERNEL_BUILD
#define TOSHI_API __declspec(dllexport)
#include <math.h>
#include "TKernelMisc.h"
#include "TVector.h"

namespace Toshi {

void TVector3::SetVectorProjection(TVector3& onto)
{
    float scalar = GetScalarProjection(onto);
    TVector3 projection(onto.x * scalar, onto.y * scalar, scalar * onto.z);
    *this = projection;
}

} // namespace Toshi
