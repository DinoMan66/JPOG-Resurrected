// ATriggerManager: the manager of the triggers.
#include "ATriggerManager.h"
#include "TNewDelete.h"
#include "ATrigger.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ATriggerManager)

ATriggerManager::ATriggerManager()
{
    m_fUnk14 = 0.0f;
}

int ATriggerManager::GetTriggerCount()
{
    return m_oTriggers.Count();
}

ATrigger* ATriggerManager::GetTriggerFromName(const Toshi::TCString& name)
{
    for (Toshi::TNodeList<ATrigger>::Iterator it = m_oTriggers.Begin(); it != Toshi::TNodeList<ATrigger>::Iterator(m_oTriggers.End()); ++it)
    {
        if (it->m_sTriggerName.Compare(name, -1) != 0)
        {
            return it.operator->();
        }
    }
    return 0;
}

ATriggerManager::~ATriggerManager()
{
    m_oTriggers.DeleteAll();
}
