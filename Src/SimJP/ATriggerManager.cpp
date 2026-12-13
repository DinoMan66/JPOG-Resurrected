// ATriggerManager: the manager of the triggers.
#include "ATriggerManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ATriggerManager)

int ATriggerManager::GetTriggerCount()
{
    return m_iTriggerCount;
}
