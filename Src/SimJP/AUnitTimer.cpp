// AUnitTimer: a timer that runs for part of the life of a unit.
#include "AUnitTimer.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitTimer)

float AUnitTimer::GetTimerLife()
{
    return m_fTimerLife;
}

float AUnitTimer::GetTimerStart()
{
    return m_fTimerStart;
}
