// AUnitBehaviour: running and changing the behaviour, apart from the small functions these call.
#include "AUnitBehaviour.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AUnitBehaviourMgr.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

void AUnitBehaviour::Create(AActiveUnit* unit)
{
    m_pUnit = unit;
    m_pState = 0;
    AUnitBehaviourMgr* manager = unit->GetUnitManager()->GetBehaviourManager();
    m_pUnitFSM = manager->GetUnitFSM(unit->GetTypeInfo()->GetTypeName().GetCString().GetString(0));
}

void AUnitBehaviour::ResetBehaviours()
{
    m_uiBehaviour = 0;
    m_uiPrevBehaviour = 0;
    m_pFSM = 0;
    m_usFlags = 0;
    m_oFreeCalls.Append(m_oCallStack);
    m_pState = 0;
    ClearLookFSM();
}

void AUnitBehaviour::Update()
{
    if (m_pState)
    {
        m_pState = m_pState->Update(m_pUnit, this);
        if (m_pLookState && m_pUnit->GetAnimatableObject()->IsRender())
        {
            m_pLookState = m_pLookState->Update(m_pUnit, this);
        }
    }
}

bool AUnitBehaviour::SetBehaviour(unsigned int behaviour)
{
    if (IsCallStackEmpty())
    {
        if (SetBehaviourInternal(m_pUnitFSM->m_apFSMs[m_uiBehaviour]))
        {
            if (IsCallStackEmpty())
            {
                AFSM* fsm = m_pUnitFSM->m_apFSMs[behaviour];
                if (fsm)
                {
                    SetCurrentState(fsm->m_oStates.Begin(), behaviour);
                }
                else
                {
                    SetCurrentState(0, behaviour);
                }
                return true;
            }
            m_usFlags &= ~FLAG_EXITING;
        }
    }
    else if (SetBehaviourInternal(m_oCallStack.Tail()->m_pFSM))
    {
        m_usFlags &= ~FLAG_EXITING;
    }
    return false;
}

void AUnitBehaviour::ForceBehaviour(unsigned int behaviour)
{
    if (IsCallStackEmpty())
    {
        if (m_pFSM)
        {
            m_pState = m_pFSM->m_pExitEnd;
        }
        else
        {
            m_pState = 0;
        }
    }
    else
    {
        m_pState = m_oCallStack.Tail()->m_pFSM->m_pExitEnd;
    }
    if (m_pState)
    {
        m_pState = m_pState->Update(m_pUnit, this);
    }
    AFSM* fsm = m_pUnitFSM->m_apFSMs[behaviour];
    if (fsm)
    {
        SetCurrentState(fsm->m_oStates.Begin(), behaviour);
    }
    else
    {
        SetCurrentState(0, behaviour);
    }
    m_oFreeCalls.Append(m_oCallStack);
}

void AUnitBehaviour::RunMachine(const AFSM* fsm)
{
    SetCurrentState(fsm->m_oStates.Begin(), m_uiBehaviour);
    m_pFSM = fsm;
    m_oFreeCalls.Append(m_oCallStack);
}

void AUnitBehaviour::PushCall(AFSM* fsm, AFSMState* returnState)
{
    Call* call = m_oFreeCalls.RemoveTail();
    m_oCallStack.InsertTail(call);
    call->m_pFSM = fsm;
    call->m_pReturnState = returnState;
    m_usFlags &= ~FLAG_EXITING;
}

AFSMState* AUnitBehaviour::PopCall()
{
    AFSMState* state = 0;
    if (m_oCallStack.Count() > 0)
    {
        Call* call = m_oCallStack.Tail();
        state = call->m_pReturnState;
        m_oCallStack.Remove(call);
        m_oFreeCalls.InsertTail(call);
    }
    m_usFlags &= ~FLAG_EXITING;
    return state;
}

bool AUnitBehaviour::SetBehaviourInternal(AFSM* fsm)
{
    if (fsm && fsm->m_pExitEnd)
    {
        if (m_pState != fsm->m_pExitEnd)
        {
            if (!(m_usFlags & FLAG_EXITING))
            {
                m_pState = fsm->m_pExitStart;
                m_usFlags |= FLAG_EXITING;
            }
            Update();
            return false;
        }
        Update();
    }
    return true;
}

const AFSM* AUnitBehaviour::GetRunningMachine()
{
    if (IsCallStackEmpty())
    {
        return m_pFSM;
    }
    return m_oCallStack.Tail()->m_pFSM;
}
