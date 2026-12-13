// ATrigger: saving and loading.
#include "ATrigger.h"
#include "ASaveData.h"

bool ATrigger::Serialise(ASaveData& data)
{
    data.PutValue("m_iTriggerID", m_iTriggerID);
    data.PutValue("m_uiFlags", m_ucFlags);
    data.PutValue("m_fResetDelay", m_fResetDelay);
    data.PutValue("m_fTimeUntilReset", m_fTimeUntilReset);
    data.PutValue("m_bHasTriggered", m_bTriggered);
    data.PutValue("m_bTriggerOnce", m_bNeverReset);
    data.PutValue("m_sTriggerName", m_sTriggerName);
    return true;
}

bool ATrigger::Deserialise(ASaveData& data)
{
    data.GetValue("m_iTriggerID", m_iTriggerID);
    data.GetValue("m_uiFlags", m_ucFlags);
    data.GetValue("m_fResetDelay", m_fResetDelay);
    data.GetValue("m_fTimeUntilReset", m_fTimeUntilReset);
    data.GetValue("m_bHasTriggered", m_bTriggered);
    data.GetValue("m_bTriggerOnce", m_bNeverReset);
    data.GetValue("m_sTriggerName", m_sTriggerName);
    return true;
}
