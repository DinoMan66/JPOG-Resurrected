// The actions of the mission state machine.
#include "AMissionFSM.h"
#include "AMission.h"
#include "AMissionFnMap.h"
#include "TNewDelete.h"

AMissionFSMState* AMissionFSMAssignDirect::ExecuteAction(AMission* mission)
{
    mission->GetVars().SetParam(m_iVar, m_oValue);
    return 0;
}

AMissionFSMState* AMissionFSMAssignFromVar::ExecuteAction(AMission* mission)
{
    AParams& vars = mission->GetVars();
    vars.SetParam(m_iVar, vars.GetParam(m_iSourceVar));
    return 0;
}

AMissionFSMState* AMissionFSMAssignFromFn::ExecuteAction(AMission* mission)
{
    AParams& vars = mission->GetVars();
    AParam value = (mission->*m_pFunction->m_oFunction.m_pFunction)(m_oParams, vars);
    vars.SetParam(m_iVar, value);
    return 0;
}

void AMissionFSMTransition::ExecuteActionList(AMission* mission)
{
    for (Toshi::TNodeList<AMissionFSMAction>::Iterator it = m_oActions.Begin(); it != m_oActions.End(); ++it)
    {
        it->ExecuteAction(mission);
    }
}

AMissionFSMState* AMissionFSMTransition::ExecuteAction(AMission* mission)
{
    if (m_pFunction)
    {
        AParam left = (mission->*m_pFunction->m_oFunction.m_pFunction)(m_oParams, mission->GetVars());
        AParam right = (mission->*m_pRightFunction->m_oFunction.m_pFunction)(m_oRightParams, mission->GetVars());
        AMissionFSMState* state;
        if ((left.*m_pCompare)(right))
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

AMissionFSMState* AMissionFSMAction::ExecuteAction(AMission* mission)
{
    (mission->*m_pFunction->m_oFunction.m_pFunction)(m_oParams, mission->GetVars());
    return 0;
}
