// AAvoidBeaconComponent: loading.
#include "AAvoidBeaconComponent.h"
#include "ASaveData.h"

bool AAvoidBeaconComponent::Deserialise(ASaveData& data)
{
    int state;
    data.GetValue("m_eBeaconState", state);
    m_iState = state;
    data.GetValue("m_eEmitState", state);
    m_iEmitState = state;
    data.GetValue("m_bInstRecharge", m_bInstantRecharge, m_bInstantRecharge);
    data.GetValue("m_fAvoidCheckTime", m_fAvoidCheckTime);
    data.GetValue("m_fTimer", m_fTimer);
    data.GetValue("m_bAnimationPlaying", m_bAnimationPlaying);
    return true;
}
