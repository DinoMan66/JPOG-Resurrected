// AScriptMoveManager: the manager of the scripted camera moves.
#include "AScriptMoveManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AScriptMoveManager)

AScriptMoveManager::AScriptMoveManager()
{
    m_oTransitions.m_count = 0;
    m_oTransitions.m_grow = 10;
    m_oTransitions.m_capacity = 0;
    m_oTransitions.m_data = 0;
}

ACameraMove::Transition* AScriptMoveManager::GetTransition(const int& index)
{
    int transition = index;
    return m_oTransitions.m_data[transition];
}

int AScriptMoveManager::GetNumTransitions() const
{
    return m_oTransitions.m_count;
}

void AScriptMoveManager::AddTransition(ACameraMove::Transition* transition)
{
    m_oTransitions.Add(transition);
}
