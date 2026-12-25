// AUnitBehaviour: changing the current state.
#include "AUnitBehaviour.h"

void AUnitBehaviour::SetCurrentState(AFSMState* state, unsigned int behaviour)
{
    m_uiPrevBehaviour = m_uiBehaviour;
    m_pState = state;
    m_uiBehaviour = behaviour;
    m_pFSM = m_pUnitFSM->m_apFSMs[m_uiBehaviour];
    m_usFlags &= ~FLAG_EXITING;
}
