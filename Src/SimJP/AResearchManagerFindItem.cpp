// AResearchManager: looking a research item up by name in all three lists.
#include "AResearchManager.h"

AResearchItem* AResearchManager::FindItemByName(const Toshi::TPCString& name) const
{
    AResearchItem* item = FindItemByName(name, m_oNotAvailableItems);
    if (item)
        return item;
    item = FindItemByName(name, m_oAvailableItems);
    if (item)
        return item;
    item = FindItemByName(name, m_oCompletedItems);
    if (item)
        return item;
    return 0;
}
