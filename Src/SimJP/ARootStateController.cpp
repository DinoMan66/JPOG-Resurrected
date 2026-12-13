// ARootStateController: the owner of the application and game states.
#include "ARootState.h"
#include "ARootStateController.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARootStateController)

ARootStateController* ARootStateController::GetRootStateController()
{
    return ms_pRootStateController;
}

AToolbarHudElement* ARootStateController::GetToolbarHudElement()
{
    return m_pToolbarHudElement;
}

ARootState* ARootStateController::GetBaseAppState()
{
    return m_pBaseAppState;
}

ARootState& ARootStateController::GetCurrentGameState()
{
    return m_pBaseAppState->GetCurrent();
}

ARootStateController* ARootStateController::ms_pRootStateController;

void ARootStateController::PlayTransitionSound(int sound)
{
    if (m_iTransitionSound == -1)
    {
        m_iTransitionSound = sound;
    }
}

AGUIGameHUD& ARootStateController::GetCurrentHUDState()
{
    return m_pBaseAppState->GetCurrent().m_oHUDState;
}
