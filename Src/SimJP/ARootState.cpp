// ARootState: one state of the game's top-level state machine.
#include "ARootStateController.h"
#include "ARootState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARootState)

bool ARootState::ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    return true;
}

bool ARootState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    return false;
}

bool ARootState::OnUpdate(float deltaTime)
{
    return true;
}

void ARootState::OnInsertion()
{
}

void ARootState::OnRemoval()
{
}

void ARootState::Render()
{
}

bool ARootState::ParentAllowed(ARootState& parent)
{
    return true;
}

void ARootState::FlushUnitProxy()
{
}

AGUIGameHUD& ARootState::GetHUDState()
{
    return m_oHUDState;
}

ARootState* ARootState::GetParent() const
{
    return m_pParent;
}

void ARootState::SetParent(ARootState& parent)
{
    m_pParent = &parent;
}

void ARootState::PlayTransitionSound(int sound)
{
    ARootStateController::ms_pRootStateController->PlayTransitionSound(sound);
}

ARootState& ARootState::GetCurrent()
{
    if (!m_pChild)
        return *this;
    return m_pChild->GetCurrent();
}
