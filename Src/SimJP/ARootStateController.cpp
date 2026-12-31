// ARootStateController: the owner of the application and game states.
#include "ARootState.h"
#include "ARootStateController.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ARootStateController)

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

void ARootStateController::ReturnToState(const Toshi::TClass& stateClass)
{
    m_pBaseAppState->GetCurrent().ReturnToState(stateClass);
}

void ARootStateController::TransferControl(ARootState* state)
{
    m_pBaseAppState->GetCurrent().TransferControl(state);
}

void ARootStateController::Render()
{
    m_pBaseAppState->GetCurrent().Render();
}

void ARootStateController::FlushUnitProxies()
{
    for (ARootState* state = &m_pBaseAppState->GetCurrent(); state != 0; state = state->m_pParent)
    {
        state->FlushUnitProxy();
    }
}

ARootState* ARootStateController::FindExistingState(const Toshi::TClass& type)
{
    // walk up from the current state
    ARootState* state;
    for (state = &m_pBaseAppState->GetCurrent(); state != 0; state = state->m_pParent)
    {
        if (state->IsExactly(type))
        {
            break;
        }
    }
    return state;
}

bool ARootStateController::OnCreate()
{
    m_pBaseAppState = new ARootState;
    m_pBaseAppState->OnInsertion();
    m_pBaseAppState->OnActivate();
    SetupToolBarHUD();
    return true;
}

ARootState* ARootStateController::GetState(const Toshi::TClass& stateClass)
{
    ARootState* state;
    for (state = &m_pBaseAppState->GetCurrent(); state != 0; state = state->GetParent())
    {
        if (state->IsA(stateClass))
        {
            break;
        }
    }
    return state;
}
