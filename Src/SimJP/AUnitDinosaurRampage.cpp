// AUnitDinosaur: counting a rampage down.
#include "AUnitDinosaur.h"

bool AUnitDinosaur::DecreaseRampageTime(float time)
{
    float remaining = -time + m_fRampageTime;
    if (remaining < 0.0f)
    {
        m_fRampageTime = 0.0f;
        return false;
    }
    m_fRampageTime = remaining;
    return true;
}
