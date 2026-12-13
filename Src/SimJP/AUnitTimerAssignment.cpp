// AUnitTimer (SimJP.exe): assignment.
#include "AUnitTimer.h"

AUnitTimer& AUnitTimer::operator=(const AUnitTimer& other)
{
    m_fTimerLife = other.m_fTimerLife;
    m_fTimerStart = other.m_fTimerStart;
    return *this;
}
