// AAwardRequirement: the unit types that an award needs. The value is one name or an array of names.
#include "AAwardRequirement.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

bool AAwardRequirement::GetUnitList(const PPropertyValue* value, Toshi::TArray<AUnitFactoryUnitType*>& unitTypes)
{
    AUnitFactory* unitFactory = AUnitManager::GetUnitManager()->GetUnitFactory();
    if (value->GetType() == PPropertyValue::TYPE_TPCSTRING)
    {
        unitTypes.SetCount(1);
        AUnitFactoryUnitType* found = unitFactory->GetUnitType(value->GetTPCString());
        if (!found)
        {
            return false;
        }
        unitTypes[0] = found;
    }
    else if (value->GetType() == PPropertyValue::TYPE_ARRAY)
    {
        PPropertyValueArray* names = value->GetArray();
        unitTypes.SetCount(names->Count());
        for (int i = 0; i < names->Count(); i++)
        {
            PPropertyValue& name = (*names)[i];
            if (name.GetType() != PPropertyValue::TYPE_TPCSTRING)
            {
                return false;
            }
            AUnitFactoryUnitType* found = unitFactory->GetUnitType(name.GetTPCString());
            if (!found)
            {
                return false;
            }
            unitTypes[i] = found;
        }
    }
    else
    {
        return false;
    }
    return true;
}
