// AUnitBehaviour: the behaviour a unit is running.
#include "AUnitBehaviour.h"
#include "AUnitBehaviourMgr.h"
#include "AUnitManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitBehaviour)

bool AUnitBehaviour::IsCallStackEmpty()
{
    return m_oCallStack.Count() == 0;
}

void AUnitBehaviour::ClearLookFSM()
{
    m_pLookState = 0;
}

bool AUnitBehaviour::SetLookFSM(const Toshi::TCString& name)
{
    AFSM* fsm = AUnitManager::GetUnitManager()->GetBehaviourManager()->GetFSM(name.GetString(0));
    if (fsm)
    {
        m_pLookState = fsm->m_oStates.Begin();
        return true;
    }
    return false;
}

// The calls are part of the object: they leave the lists before those delete what they still hold
AUnitBehaviour::~AUnitBehaviour()
{
    while (!m_oFreeCalls.IsEmpty())
    {
        m_oFreeCalls.RemoveHead();
    }
    while (!m_oCallStack.IsEmpty())
    {
        m_oCallStack.RemoveHead();
    }
}
