// AScriptMoveManager: the manager of the scripted camera moves.
#include "AScriptMoveManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AScriptMoveManager)

ACameraMove::Transition* AScriptMoveManager::GetTransition(const int& index)
{
    return m_ppTransitions[index];
}

int AScriptMoveManager::GetNumTransitions() const
{
    return m_iNumTransitions;
}
