// AScriptMoveState: the state that records and plays scripted camera moves. Base classes are not declared yet, so the
// leading padding also covers their members.
#include "AScriptMoveState.h"
#include "TNewDelete.h"

extern AScriptMoveManager* g_850074;

TOSHI_DEFINE_CLASS_FUNCTIONS(AScriptMoveState)

Toshi::TEmitter<AScriptMoveState, AScriptMoveState::AScriptMoveEvent>& AScriptMoveState::GetScriptMoveEventEmitter()
{
    return m_oScriptMoveEventEmitter;
}

ADissolveState* AScriptMoveState::GetNextDissolveState()
{
    return m_pNextDissolveState;
}

bool AScriptMoveState::IsPlaying() const
{
    return m_eMoveMode == 4;
}

bool AScriptMoveState::IsRecording() const
{
    return m_eMoveMode == 1;
}

bool AScriptMoveState::ParentAllowed(ARootState& parent)
{
    return true;
}

void AScriptMoveState::SaveCurrentTransition()
{
    g_850074->AddTransition(m_pCurrentTransition);
    m_pCurrentTransition = 0;
}
