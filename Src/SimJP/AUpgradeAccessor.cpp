// AUpgradeAccessor (SimJP.exe): a property that reads true once its research upgrade is complete.
#include "ABaseAccessor.h"
#include "AParkManager.h"
#include "AResearchItem.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

AUpgradeAccessor::AUpgradeAccessor(const char* name, SetFunction set) : AAccessor(name, 0, set, 0, 0)
{
}

// The value is whether the research item named like this accessor has been completed
bool AUpgradeAccessor::CallAccessGet(Toshi::TObject* object, PPropertyValue& value)
{
    AResearchItem* item = AParkManager::GetResearchManager()->FindItemByName(m_oName);
    if (item != 0)
    {
        value.SetBoolean(item->GetStatus() == AResearchManager::RESEARCH_COMPLETED);
        return true;
    }
    return false;
}

ABaseAccessor* AUpgradeAccessor::Clone()
{
    return new AUpgradeAccessor(m_oName->GetString(0), m_pfnSet);
}

AUpgradeAccessor::~AUpgradeAccessor()
{
}
