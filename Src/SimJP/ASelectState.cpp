// ASelectState: the state in which the player selects units.
#include "ASelectState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASelectState)

void ASelectState::ClearContextButtonOrder(AGUIGameHUD::ContextButton button)
{
    m_apContextButtonOrders[button] = 0;
}

void ASelectState::TargetNextNearestUnit()
{
}

const AUnitOrder* ASelectState::GetContextButtonOrder(AGUIGameHUD::ContextButton button) const
{
    return m_apContextButtonOrders[button];
}

void ASelectState::OnRemoval()
{
    AFollowState::OnRemoval();
}

ASelectState::~ASelectState()
{
}

void ASelectState::ClearContextButtonOrders()
{
    for (int i = 0; i < 4; i++)
    {
        m_apContextButtonOrders[i] = 0;
    }
}
