// AResearchManager: looking an item up by name or by UID in one list.
#include "AResearchManager.h"
#include "AResearchItem.h"

AResearchItem* AResearchManager::FindItemByName(const Toshi::TPCString& name, const Toshi::TNodeList<AResearchItem>& list) const
{
    for (Toshi::TNodeList<AResearchItem>::Iterator it = list.Begin(); it != list.End();)
    {
        AResearchItem* item = it.Get();
        ++it;
        if (item->GetName() == name)
            return item;
    }
    return 0;
}

AResearchItem* AResearchManager::FindItemByUID(int uid, const Toshi::TNodeList<AResearchItem>& list) const
{
    for (Toshi::TNodeList<AResearchItem>::Iterator it = list.Begin(); it != list.End();)
    {
        AResearchItem* item = it.Get();
        ++it;
        if (item->GetUID() == uid)
            return item;
    }
    return 0;
}
