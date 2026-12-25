// ARootState: one state of the game's top-level state machine.
#include "ARootStateController.h"
#include "ARootState.h"
#include "TNewDelete.h"
#include "AInputMap.h"
#include "AStateClasses.h"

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
    if (m_pChild)
        return m_pChild->GetCurrent();
    return *this;
}

void ARootState::ProcessControllerLoss(Toshi::TInputDevice* device)
{
    TransferControlTemporary(new ALostControllerState());
}

void ARootState::TransferControlTemporary(ARootState* state)
{
    m_pChild = state;
    state->m_bTemporary = true;
    m_pChild->m_pParent = this;
    m_pChild->OnInsertion();
    m_pChild->OnActivate();
}

void ARootState::TransferControl(ARootState* state)
{
    if (state->ParentAllowed(*this))
    {
        if (m_pChild == 0)
        {
            OnDeactivate();
        }
        else
        {
            m_pChild->ExplicitDelete();
        }
        m_pChild = state;
        state->m_pParent = this;
        m_pChild->OnInsertion();
        m_pChild->OnActivate();
        return;
    }
    m_pParent->TransferControl(state);
}

void ARootState::RemoveSelf()
{
    ARootState* parent = m_pParent;
    bool temporary = m_bTemporary;
    ExplicitDelete();
    if (parent != 0)
    {
        parent->m_pChild = 0;
        if (!temporary)
        {
            parent->OnActivate();
            return;
        }
        parent->m_oHUDState.OnActivate();
    }
}

ARootState* ARootState::ReturnToState(const Toshi::TClass& stateClass)
{
    ARootState* state = this;
    while (!state->IsA(stateClass))
    {
        state = state->m_pParent;
    }
    state->RemoveChild();
    return state;
}

bool ARootState::IsInput(int doodad, AGUICommands::eSimJPCommandEnum command)
{
    if (AInputMap::GetInputMap()->IsInput(doodad, command))
    {
        return true;
    }
    return InputToCommand(doodad) == command;
}

bool ARootState::AddChild(ARootState& child)
{
    // only one child state at a time
    if (m_pChild)
    {
        return false;
    }
    OnDeactivate();
    m_pChild = &child;
    child.m_pParent = this;
    m_pChild->OnInsertion();
    m_pChild->OnActivate();
    return true;
}

ARootState* ARootState::ReturnToExactState(const Toshi::TClass& stateClass)
{
    ARootState* state = m_pParent;
    while (!state->IsExactly(stateClass))
    {
        state = state->m_pParent;
    }
    state->RemoveChild();
    return state;
}
