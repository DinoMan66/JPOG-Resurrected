// AScriptMoveState: the state that records and plays scripted camera moves. Base classes are not declared yet, so the
// leading padding also covers their members.
#include "AScriptMoveState.h"
#include "TNewDelete.h"
#include "AStateClasses.h"

extern AScriptMoveManager* g_850074;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AScriptMoveState)





bool AScriptMoveState::ParentAllowed(ARootState& parent)
{
    return true;
}

void AScriptMoveState::SaveCurrentTransition()
{
    g_850074->AddTransition(m_pCurrentTransition);
    m_pCurrentTransition = 0;
}

void AScriptMoveState::ProcessControllerLoss(Toshi::TInputDevice* device)
{
    TransferControl(new ALostControllerState());
}
