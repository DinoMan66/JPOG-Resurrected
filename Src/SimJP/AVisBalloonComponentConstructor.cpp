// AVisBalloonComponent: the constructor.
#include "AVisBalloonComponent.h"

AVisBalloonComponent::AVisBalloonComponent()
    : m_bPathComplete(false)
    , m_bRideDoorsOpen(false)
    , m_iRideDoorAnimation(-1)
    , m_bBalloonDoorOpen(false)
    , m_iBalloonState(1)
    , m_pCurrentWaypoint(0)
    , m_unkC0(false)
    , m_fTimeUntilCrash(0.0f)
    , m_unk158(0)
{
    m_fCommenceRideWait = 2.0f;
    CalcNextCrashTime();
}
