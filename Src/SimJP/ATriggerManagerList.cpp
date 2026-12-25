// ATriggerManager: the list of triggers.
#include "ATriggerManager.h"
#include "ASaveData.h"
#include "TNewDelete.h"

ATrigger* ATriggerManager::GetTriggerFromIndex(const int& index)
{
    return GetTriggerNodeFromIndex(index);
}

int ATriggerManager::AddTrigger(ATrigger* trigger)
{
    trigger->m_iTriggerID = m_oTriggers.Count();
    m_oTriggers.InsertTail(trigger);
    return trigger->m_iTriggerID;
}

void ATriggerManager::DeleteTrigger(const int& index)
{
    ATrigger* trigger = m_oTriggers.Remove(GetTriggerNodeFromIndex(index));
    delete trigger;
}

void ATriggerManager::DeleteTrigger(const Toshi::TCString& name)
{
    ATrigger* trigger = 0;
    for (Toshi::TNodeList<ATrigger>::Iterator it = m_oTriggers.Begin(); it != Toshi::TNodeList<ATrigger>::Iterator(m_oTriggers.End()); ++it)
    {
        // The original stops at the first name that differs.
        if (it->m_sTriggerName.CompareNoCase(name, -1))
        {
            trigger = it.Get();
            break;
        }
    }
    if (trigger)
    {
        m_oTriggers.Remove(trigger);
        delete trigger;
    }
}

Toshi::TEmitter<ATrigger, ATriggerEvent>& ATriggerManager::GetTriggerEventEmitter(const Toshi::TCString& name)
{
    return GetTriggerFromName(name)->m_oEventEmitter;
}

Toshi::TEmitter<ATrigger, ATriggerEvent>& ATriggerManager::GetTriggerEventEmitter(const int& index)
{
    return GetTriggerNodeFromIndex(index)->m_oEventEmitter;
}

bool ATriggerManager::Deserialise(ASaveData& data)
{
    m_oTriggers.DeleteAll();
    data.f6ad1f0(m_oTriggers);
    return true;
}

bool ATriggerManager::Serialise(ASaveData& data)
{
    data.f6ad4e0(m_oTriggers);
    return true;
}
