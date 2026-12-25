// ADoorAnimation: whether an animation name is one of the door's two.
#include "ADoorAnimation.h"
#include "TCString.h"

bool ADoorAnimation::DoesMatchAnimationName(const Toshi::TCString& name)
{
    if (name.CompareNoCase(*m_oRaiseAnimation, -1) == 0)
        return true;
    if (name.CompareNoCase(*m_oLowerAnimation, -1) == 0)
        return true;
    return false;
}

void ADoorAnimation::Update(float deltaTime)
{
    switch (m_uiState)
    {
    case 2:
        if (IsFinishedRaising())
        {
            m_uiState = 1;
            if (m_bHoldOpen)
            {
                m_bHoldOpen = false;
            }
            else if (!m_ucRequests)
            {
                LowerDoor();
            }
        }
        break;
    case 3:
        if (IsFinishedLowering())
        {
            m_uiState = 0;
            if (m_ucRequests > 0)
            {
                RaiseDoor();
            }
        }
        break;
    }
}
