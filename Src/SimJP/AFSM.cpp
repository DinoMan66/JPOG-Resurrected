// The behaviour state machines of the units.
#include "AFSM.h"
#include "AUnitBehaviour.h"
#include "TNewDelete.h"

AFSMState* AFSMState::Update(AActiveUnit* unit, AUnitBehaviour* behaviour)
{
    for (Toshi::TNodeList<AFSMAction>::Iterator it = m_oActions.Begin(); it != m_oActions.End(); ++it)
    {
        AFSMState* state = it->ExecuteAction(unit);
        if (state)
        {
            // Only a transition gives back a state
            AFSMTransition* transition = static_cast<AFSMTransition*>(it.Get());
            transition->ExecuteActionList(unit);
            if (transition->m_uiFlags & AFSMTransition::FLAG_CALL)
            {
                behaviour->PushCall(transition->m_pCallFSM, state);
                if (transition->m_uiFlags & AFSMTransition::FLAG_DIRECT)
                {
                    return transition->m_pCallFSM->m_oStates.Begin()->Update(unit, behaviour);
                }
                return transition->m_pCallFSM->m_oStates.Begin();
            }
            if (transition->m_uiFlags & AFSMTransition::FLAG_RETURN)
            {
                return behaviour->PopCall();
            }
            if (transition->m_uiFlags & AFSMTransition::FLAG_DIRECT)
            {
                return state->Update(unit, behaviour);
            }
            return state;
        }
    }
    return this;
}

AFSM::AFSM()
    : m_pExitStart(0), m_pExitEnd(0)
{
}

AUnitFSM::AUnitFSM()
{
    for (int i = 0; i < NUM_BEHAVIOURS; i++)
    {
        m_apFSMs[i] = 0;
    }
}

