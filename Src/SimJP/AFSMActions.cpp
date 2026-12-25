// The actions of the behaviour state machines.
#include "AFSM.h"
#include "AFunctionMap.h"
#include "TNewDelete.h"

void AFSMTransition::ExecuteActionList(AActiveUnit* unit)
{
    for (Toshi::TNodeList<AFSMAction>::Iterator it = m_oActions.Begin(); it != m_oActions.End(); ++it)
    {
        it->ExecuteAction(unit);
    }
}

AFSMState* AFSMTransition::ExecuteAction(AActiveUnit* unit)
{
    if (m_pFunction)
    {
        AParam value = (unit->*m_pFunction->m_oFunction.m_pFunction)(m_oParams);
        AFSMState* state;
        if ((value.*m_pCompare)(m_oValue))
        {
            state = m_pTarget;
        }
        else
        {
            state = 0;
        }
        return state;
    }
    return m_pTarget;       // a transition without a condition
}

AFSMState* AFSMAction::ExecuteAction(AActiveUnit* unit)
{
    (unit->*m_pFunction->m_oFunction.m_pFunction)(m_oParams);
    return 0;
}
