// ALiftAnimation: the constructor.
#include "ALiftAnimation.h"

ALiftAnimation::ALiftAnimation()
    : m_uiState(0), m_bAnimJustStarted(0), m_fArrivalLockTime(0.0f), m_ucLockedUserCount(0), m_fCloseTime(0.0f), m_fMoveTime(0.0f), m_fArrivalDelay(2.0f), m_ucMaxUsers(0xFF)
{
}
