// ALiftAnimation: saving and loading.
#include "ALiftAnimation.h"
#include "ASaveData.h"

bool ALiftAnimation::Serialise(ASaveData& data)
{
    int state = m_uiState;
    data.PutValue("State", state);
    int animJustStarted = m_bAnimJustStarted;
    data.PutValue("AnimJustStarted", animJustStarted);
    data.PutValue("ArrivalLockTime", m_fArrivalLockTime);
    data.PutValue("LockedUserCount", m_ucLockedUserCount);
    return true;
}

bool ALiftAnimation::Deserialise(ASaveData& data)
{
    int value = 0;
    data.GetValue("State", value);
    m_uiState = value;
    data.GetValue("AnimJustStarted", value);
    m_bAnimJustStarted = value;
    data.GetValue("ArrivalLockTime", m_fArrivalLockTime);
    data.GetValue("LockedUserCount", m_ucLockedUserCount);
    return true;
}
