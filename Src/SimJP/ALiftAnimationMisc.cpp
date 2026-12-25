// ALiftAnimation: raising the lift.
#include "ALiftAnimation.h"

void ALiftAnimation::RaiseLift()
{
    m_uiState = STATE_RAISING;
    m_bAnimJustStarted = 1;
    PlayAnimation(m_oRaiseAnimation, false, true);
    m_ucLockedUserCount = 0;
}

// Exit 1 opens in the states 1, 5 and 7, exit 3 in the states 0, 4 and 6; the other exits are always open
bool ALiftAnimation::CanPathUserExit(AUnit& unit, int exit)
{
    switch (exit)
    {
    case 1:
        return m_uiState == 1 || m_uiState == 5 || m_uiState == 7;
    case 3:
        return m_uiState == 0 || m_uiState == 4 || m_uiState == 6;
    }
    return true;
}

void ALiftAnimation::LowerLift()
{
    m_uiState = STATE_LOWERING;
    m_bAnimJustStarted = 1;
    PlayAnimation(m_oLowerAnimation, false, true);
    m_ucLockedUserCount = 0;
}

int ALiftAnimation::GetPathCodeForName(Toshi::TPCString& name)
{
    if (name->CompareNoCase("AtLower", -1) == 0)
    {
        return 0;
    }
    if (name->CompareNoCase("ToUpper", -1) == 0)
    {
        return 1;
    }
    if (name->CompareNoCase("AtUpper", -1) == 0)
    {
        return 2;
    }
    if (name->CompareNoCase("ToLower", -1) == 0)
    {
        return 3;
    }
    return -1;
}
