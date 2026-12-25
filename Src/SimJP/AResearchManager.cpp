// AResearchManager: the park's research programme.
#include "AResearchItem.h"
#include "AResearchManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AResearchManager)









const Toshi::TLString& AResearchManager::GetCategoryHelp(Category category) const
{
    return m_aCategoryHelp[category];
}

const Toshi::TPCString& AResearchManager::GetCategoryName(Category category) const
{
    return m_aCategoryNames[category];
}

AResearchManager::ResearchStatus AResearchManager::GetItemStatus(const AResearchItem* item) const
{
    if (item->GetList() == &m_oNotAvailableItems)
        return static_cast<ResearchStatus>(0);
    if (item->GetList() == &m_oAvailableItems)
        return static_cast<ResearchStatus>(1);
    return static_cast<ResearchStatus>(2);
}
