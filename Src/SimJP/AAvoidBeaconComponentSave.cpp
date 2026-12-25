// AAvoidBeaconComponent: saving.
#include "AAvoidBeaconComponent.h"
#include "AUnitManager.h"
#include "ASaveData.h"

bool AAvoidBeaconComponent::Serialise(ASaveData& data)
{
    int beaconState = m_iState;
    data.PutValue("m_eBeaconState", beaconState);
    int emitState = m_iEmitState;
    data.PutValue("m_eEmitState", emitState);
    data.PutValue("m_bInstRecharge", m_bInstantRecharge);
    data.PutValue("m_fAvoidCheckTime", m_fAvoidCheckTime);
    data.PutValue("m_fTimer", m_fTimer);
    data.PutValue("m_bAnimationPlaying", m_bAnimationPlaying);
    return true;
}
