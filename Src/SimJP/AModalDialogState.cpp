// AModalDialogState: the state shown while a modal dialog is open.
#include "AModalDialogState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AModalDialogState)

bool AModalDialogState::ParentAllowed(ARootState& parent)
{
    return true;
}

bool AModalDialogState::OnUpdate(float deltaTime)
{
    return true;
}
