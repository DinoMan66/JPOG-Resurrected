// AInteriorAnimatingPath: an interior path that plays an animation.
#include "AInteriorAnimatingPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AInteriorAnimatingPath)

void AInteriorAnimatingPath::UnitDequeue(AUnit& unit, AInteriorPath::AUserData& data)
{
}

void AInteriorAnimatingPath::UnitEnqueue(AUnit& unit, AInteriorPath::AUserData& data)
{
}

AInteriorAnimatingPath::UserState AInteriorAnimatingPath::GetUserState(AInteriorPath::AUserData& data)
{
    return (UserState)data.m_cSpecialState;
}
