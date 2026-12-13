// AResearchManager: the category a name stands for.
#include "AResearchManager.h"

AResearchManager::Category AResearchManager::FindItemCategory(const Toshi::TPCString& name) const
{
    for (int i = 0; i < 7; i++)
    {
        if (name == m_aCategoryNames[i])
            return static_cast<Category>(i);
    }
    return static_cast<Category>(0);
}
