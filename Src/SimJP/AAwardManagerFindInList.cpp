// AAwardManager: looking an item up by name in one list.
#include "AAwardItem.h"

AAwardItem* AAwardManager::FindItemByName(const Toshi::TPCString& name, const Toshi::TNodeList<AAwardItem>& list) const
{
    for (Toshi::TNodeList<AAwardItem>::Iterator it = list.Begin(); it != list.End();)
    {
        AAwardItem* item = it.Get();
        ++it;
        if (item->GetName() == name)
            return item;
    }
    return 0;
}
