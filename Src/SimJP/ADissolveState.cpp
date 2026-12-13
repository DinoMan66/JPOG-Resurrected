// ADissolveState: the state that fades the screen between two others.
#include "ADissolveState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADissolveState)

bool ADissolveState::ParentAllowed(ARootState& parent)
{
    return true;
}

Toshi::TEmitter<ADissolveState, ADissolveState::ADissolveEvent>& ADissolveState::GetDissolveEventEmitter()
{
    return m_oDissolveEventEmitter;
}

void ADissolveState::ProcessControllerLoss(Toshi::TInputDevice* device)
{
    m_bControllerLost = true;
}

bool ADissolveState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    return true;
}
