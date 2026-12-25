// ALiftAnimation: the animation of a lift.
#include "ALiftAnimation.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "AParkTime.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ALiftAnimation)

void ALiftAnimation::PathUserExit(AUnit& unit, int exit)
{
}

bool ALiftAnimation::IsFinishedLowering() const
{
    return !IsAnimationPlaying(m_oLowerAnimation);
}

bool ALiftAnimation::IsFinishedRaising() const
{
    return !IsAnimationPlaying(m_oRaiseAnimation);
}

bool ALiftAnimation::DoesSerialise()
{
    return true;
}

void ALiftAnimation::PathUserEnter(AUnit& unit, int path)
{
    if (path == 0)
    {
        m_uiState = 6;
        m_fArrivalLockTime = AParkManager::GetParkTime()->GetTotalParkTime();
        m_ucLockedUserCount++;
    }
    else if (path == 2)
    {
        m_uiState = 7;
        m_fArrivalLockTime = AParkManager::GetParkTime()->GetTotalParkTime();
        m_ucLockedUserCount++;
    }
    else if (path == 1)
    {
        if (m_uiState == 0 || m_uiState == 6 || m_uiState == 4)
        {
            RaiseLift();
        }
    }
    else if (path == 3)
    {
        if (m_uiState == 1 || m_uiState == 7 || m_uiState == 5)
        {
            LowerLift();
        }
    }
}
