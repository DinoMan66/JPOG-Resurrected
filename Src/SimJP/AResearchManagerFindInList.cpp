// AResearchManager: looking an item up by name in one list.
#include "AResearchManager.h"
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
