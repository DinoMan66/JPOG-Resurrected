// ADoorAnimation: the animation of a door on a path.
#include "ADoorAnimation.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADoorAnimation)

bool ADoorAnimation::CanPathUserExit(AUnit& unit, int exit)
{
    return true;
}

void ADoorAnimation::RequestDoorOpen()
{
    if (++m_ucRequests == 1 && m_uiState == 0)
        RaiseDoor();
}

void ADoorAnimation::StopRequestingDoorOpen()
{
    if (--m_ucRequests == 0 && m_uiState == 1)
        LowerDoor();
}

bool ADoorAnimation::IsFinishedRaising() const
{
    return !IsAnimationPlaying(m_oRaiseAnimation);
}

bool ADoorAnimation::IsFinishedLowering() const
{
    return !IsAnimationPlaying(m_oLowerAnimation);
}

void ADoorAnimation::ForceDoorClosedRepeat()
{
    m_ucRequests = 1;
    m_uiState = 1;
    StopRequestingDoorOpen();
}

void ADoorAnimation::ForceDoorOpenRepeat()
{
    m_ucRequests = 0;
    m_uiState = 0;
    RequestDoorOpen();
}

void ADoorAnimation::ForceDoorClosed()
{
    if (m_ucRequests)
    {
        m_ucRequests = 1;
        StopRequestingDoorOpen();
    }
}

void ADoorAnimation::ForceDoorOpen()
{
    if (!m_ucRequests)
        RequestDoorOpen();
}

void ADoorAnimation::PathUserExit(AUnit& unit, int exit)
{
    StopRequestingDoorOpen();
}

void ADoorAnimation::PathUserEnter(AUnit& unit, int entrance)
{
    RequestDoorOpen();
}

bool ADoorAnimation::DoesSerialise()
{
    return true;
}

bool ADoorAnimation::CanPathUserEnter(AUnit& unit, int path)
{
    if (m_bBlocksUsers)
    {
        if (m_uiState == 0)
        {
            m_bHoldOpen = true;
            RaiseDoor();
        }
        return m_uiState == 1;
    }
    return true;
}
