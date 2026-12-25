// ACameraMove::HermiteTransition: the interpolation of the facing.
#include "ACameraMove.h"

namespace ACameraMove
{

Toshi::TQuaternion HermiteTransition::QuatSquad(const Toshi::TQuaternion& from, const Toshi::TQuaternion& fromInner, const Toshi::TQuaternion& toInner, const Toshi::TQuaternion& to, float fraction)
{
    Toshi::TQuaternion outer(QuatSlerpNoInvert(from, to, fraction));
    Toshi::TQuaternion inner(QuatSlerpNoInvert(fromInner, toInner, fraction));
    return QuatSlerpNoInvert(outer, inner, 2.0f * fraction * (1.0f - fraction));
}

Toshi::TQuaternion HermiteTransition::QuatCalcInnerQuadPoint(const Toshi::TQuaternion& previous, const Toshi::TQuaternion& current, const Toshi::TQuaternion& next)
{
    Toshi::TQuaternion inverse = current;
    inverse.SetInverse();
    return current * QuatExp((QuatLog(inverse * previous) + QuatLog(inverse * next)) / -4.0f);
}

} // namespace ACameraMove
