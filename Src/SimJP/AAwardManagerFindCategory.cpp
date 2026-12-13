// AAwardManager: the category a name stands for.
#include "AAwardItem.h"

AAwardManager::Category AAwardManager::FindItemCategory(const Toshi::TPCString& name) const
{
    for (int i = 0; i < 4; i++)
    {
        if (name == m_aoCategoryNames[i])
            return static_cast<Category>(i);
    }
    return static_cast<Category>(0);
}
