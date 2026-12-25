// AUnitTimer: a timer that runs for part of the life of a unit.
// the original's factory functions call the constructor out of line
#define AUNITTIMER_CONSTRUCTOR_NOT_INLINED
#include "AUnitTimer.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitTimer)

float AUnitTimer::GetTimerLife()
{
    return m_fTimerLife;
}

float AUnitTimer::GetTimerStart()
{
    return m_fTimerStart;
}
