// ADoorAnimation: saving and loading.
#include "ADoorAnimation.h"
#include "ASaveData.h"

bool ADoorAnimation::Serialise(ASaveData& data)
{
    int state = m_uiState;
    data.PutValue("State", state);
    int requests = m_ucRequests;
    data.PutValue("Requests", requests);
    return true;
}

bool ADoorAnimation::Deserialise(ASaveData& data)
{
    int value = 0;
    data.GetValue("State", value);
    m_uiState = value;
    data.GetValue("Requests", value);
    m_ucRequests = value;
    if (m_ucRequests > 0)
        PlayAnimationInstant(m_oRaiseAnimation);
    else
        PlayAnimationInstant(m_oLowerAnimation);
    return true;
}
