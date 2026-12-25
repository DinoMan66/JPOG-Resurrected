// AMissionFSM and AMissionFSMState: the states of a mission.
#include "AMissionFSM.h"
#include "TNewDelete.h"

AMissionFSMState* AMissionFSMState::Update(AMission* mission)
{
    for (Toshi::TNodeList<AMissionFSMAction>::Iterator it = m_oActions.Begin(); it != m_oActions.End(); ++it)
    {
        AMissionFSMState* state = it->ExecuteAction(mission);
        if (state)
        {
            // Only a transition gives back a state
            static_cast<AMissionFSMTransition*>(it.Get())->ExecuteActionList(mission);
            if (it->m_uiFlags & AMissionFSMTransition::FLAG_DIRECT)
            {
                state = state->Update(mission);
            }
            return state;
        }
    }
    return this;
}

AMissionFSM::AMissionFSM()
    : m_pFinalState(0), m_iNumVars(0)
{
}

AMissionFSMState::AMissionFSMState()
{
    m_pSaveState = 0;
}
