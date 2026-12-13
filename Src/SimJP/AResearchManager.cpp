// AResearchManager: the park's research programme.
#include "AResearchItem.h"
#include "AResearchManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AResearchManager)

Toshi::TNodeList<AResearchItem>& AResearchManager::GetCompletedItems()
{
    return m_oCompletedItems;
}

Toshi::TNodeList<AResearchItem>& AResearchManager::GetAvailableItems()
{
    return m_oAvailableItems;
}

Toshi::TNodeList<AResearchItem>& AResearchManager::GetNotAvailableItems()
{
    return m_oNotAvailableItems;
}

int AResearchManager::GetTeamSize() const
{
    return m_iTeamSize;
}

int AResearchManager::GetMaxTeamSize() const
{
    return m_iMaxTeamSize;
}

int AResearchManager::GetMinTeamSize() const
{
    return m_iMinTeamSize;
}

float AResearchManager::GetResearchRate() const
{
    return m_fResearchRate;
}

AResearchItem* AResearchManager::GetCurrentResearch()
{
    return m_pCurrentResearch;
}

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
