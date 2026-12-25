// AAuxAestheticComponent: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AComponentClasses.h"
#include "AParkManager.h"
#include "AUnitFactoryUnitType.h"

void AAuxAestheticComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AUnitComponent::Initialise(unit, properties);
    int numItems = 0;
    AUnitFactoryUnitType::GetUnitAttribute(numItems, "NumPlayItems", properties);
    if (numItems > 0)
    {
        m_aItems.SetCount(numItems);
        for (int i = 0; i < numItems; i++)
        {
            const PProperties* item = AUnitFactoryUnitType::GetSubSection("PlayItem", i, properties);
            if (item)
            {
                AUnitFactoryUnitType::GetUnitAttribute(m_aItems[i].m_oUnitType, "UnitType", item);
                AUnitFactoryUnitType::GetUnitAttribute(m_aItems[i].m_iPathNum, "PathNum", item);
            }
        }
    }
    AUnitFactoryUnitType::GetUnitAttribute(m_fPlayCheckPeriod, "PlayCheckPeriod", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fPlayCheckChance, "PlayCheckChance", properties);
    m_fLastPlayCheck = AParkManager::GetParkTime()->GetTotalParkTime();
}
