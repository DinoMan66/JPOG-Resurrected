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

bool AUnitDinosaur::IsComatose() const
{
    if (m_uiActiveFlags & 0x20)
    {
        if (m_fRampageTime > 0.0f)
        {
            return false;
        }
        if (!(m_uiActiveFlags & 0x1000000))
        {
            return true;
        }
    }
    else if (m_uiActiveFlags & 0x1000000)
    {
        return true;
    }
    return false;
}
