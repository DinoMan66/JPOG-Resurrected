// ATrigger: a trigger that resets after a delay.
#include "ATrigger.h"

void ATrigger::ResetTrigger()
{
    m_bTriggered = false;
}

void ATrigger::SetNeverReset(bool neverReset)
{
    m_bNeverReset = neverReset;
}

void ATrigger::SetResetDelay(const float& delay)
{
    m_fResetDelay = delay;
}
