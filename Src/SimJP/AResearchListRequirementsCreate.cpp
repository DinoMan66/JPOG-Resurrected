// The research requirements that hold a list: creation from the research file. The value is one name or an array of names.
#include "AResearchListRequirements.h"
#include "AResearchItem.h"
#include "AResearchManager.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

AResearchRequirement* AResearchItemRequirement::Create(const PPropertyValue* values, AResearchItem* item, AResearchManager* manager)
{
    AResearchItemRequirement* requirement = new AResearchItemRequirement;
    if (values->GetType() == PPropertyValue::TYPE_TPCSTRING)
    {
        requirement->m_aItems.SetCount(1);
        AResearchItem* found = manager->FindItemByName(values->GetTPCString());
        if (!found)
        {
            return 0;
        }
        requirement->m_aItems[0] = found;
    }
    else if (values->GetType() == PPropertyValue::TYPE_ARRAY)
    {
        PPropertyValueArray* names = values->GetArray();
        requirement->m_aItems.SetCount(names->Count());
        for (int i = 0; i < names->Count(); i++)
        {
            PPropertyValue& name = (*names)[i];
            if (name.GetType() != PPropertyValue::TYPE_TPCSTRING)
            {
                return 0;
            }
            AResearchItem* found = manager->FindItemByName(name.GetTPCString());
            if (!found)
            {
                return 0;
            }
            requirement->m_aItems[i] = found;
        }
    }
    else
    {
        return 0;
    }
    return requirement;
}

AResearchRequirement* AResearchUnitInParkRequirement::Create(const PPropertyValue* values, AResearchItem* item, AResearchManager* manager)
{
    AResearchUnitInParkRequirement* requirement = new AResearchUnitInParkRequirement;
    AUnitFactory* unitFactory = AUnitManager::GetUnitManager()->GetUnitFactory();
    if (values->GetType() == PPropertyValue::TYPE_TPCSTRING)
    {
        requirement->m_aUnitTypes.SetCount(1);
        AUnitFactoryUnitType* found = unitFactory->GetUnitType(values->GetTPCString());
        if (!found)
        {
            return 0;
        }
        requirement->m_aUnitTypes[0] = found;
    }
    else if (values->GetType() == PPropertyValue::TYPE_ARRAY)
    {
        PPropertyValueArray* names = values->GetArray();
        requirement->m_aUnitTypes.SetCount(names->Count());
        for (int i = 0; i < names->Count(); i++)
        {
            PPropertyValue& name = (*names)[i];
            if (name.GetType() != PPropertyValue::TYPE_TPCSTRING)
            {
                return 0;
            }
            AUnitFactoryUnitType* found = unitFactory->GetUnitType(name.GetTPCString());
            if (!found)
            {
                return 0;
            }
            requirement->m_aUnitTypes[i] = found;
        }
    }
    else
    {
        return 0;
    }
    return requirement;
}
