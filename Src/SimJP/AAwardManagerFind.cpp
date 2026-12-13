// AAwardManager: looking an award up in the open and the completed list.
#include "AAwardItem.h"

AAwardItem* AAwardManager::FindItemByName(const Toshi::TPCString& name) const
{
    AAwardItem* item = FindItemByName(name, m_oAvailableItems);
    if (item)
        return item;
    item = FindItemByName(name, m_oCompletedItems);
    if (item)
        return item;
    return 0;
}

AAwardItem* AAwardManager::FindItemByUID(int uid) const
{
    AAwardItem* item = FindItemByUID(uid, m_oAvailableItems);
    if (item)
        return item;
    item = FindItemByUID(uid, m_oCompletedItems);
    if (item)
        return item;
    return 0;
}
