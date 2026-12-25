// AUnitTimer: starting the timer.
#include "ARegisteredClasses.h"
#include "AUnitTimer.h"
#include "TKernelInterface.h"
#include "AApplication.h"

void AUnitTimer::SetTimer(const float& life)
{
    m_fTimerLife = life;
    m_fTimerStart = g_oApplication.GetKernel()->GetSystemTimer()->GetCurrent();
}

void AUnitTimers::SetTimer(const int& index, const float& life)
{
    if (index < 10)
    {
        m_aTimers[index].SetTimer(life);
    }
}

void AUnitTimers::CreateTimer(const int& index, const float& life)
{
    if (index < 10)
    {
        m_aTimers[index].SetTimer(life);
    }
}
