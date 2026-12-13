// AAvoidBeaconComponent: loading.
#include "AAvoidBeaconComponent.h"
#include "ASaveData.h"

bool AAvoidBeaconComponent::Deserialise(ASaveData& data)
{
    int beaconState;
    data.GetValue("m_eBeaconState", beaconState);
    m_iState = beaconState;
    int emitState;
    data.GetValue("m_eEmitState", emitState);
    m_iEmitState = emitState;
    data.GetValue("m_bInstRecharge", m_bInstantRecharge, m_bInstantRecharge);
    data.GetValue("m_fAvoidCheckTime", m_fAvoidCheckTime);
    data.GetValue("m_fTimer", m_fTimer);
    data.GetValue("m_bAnimationPlaying", m_bAnimationPlaying);
    return true;
}
