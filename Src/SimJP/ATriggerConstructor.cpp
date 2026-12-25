// ATrigger: construction.
#include "ATrigger.h"

ATrigger::ATrigger()
    : m_iTriggerID(-1), m_ucFlags(0), m_fResetDelay(5.0f), m_fTimeUntilReset(0.0f), m_bTriggered(false), m_bNeverReset(true), m_oEventEmitter(this),
      m_sTriggerName("")
{
}

ATrigger::ATrigger(const Toshi::TCString& name)
    : m_iTriggerID(-1), m_ucFlags(0), m_fResetDelay(5.0f), m_fTimeUntilReset(0.0f), m_bTriggered(false), m_bNeverReset(true), m_oEventEmitter(this),
      m_sTriggerName(name)
{
}
