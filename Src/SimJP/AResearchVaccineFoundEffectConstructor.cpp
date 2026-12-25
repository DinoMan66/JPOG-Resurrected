// AResearchVaccineFoundEffect: creation.
#include "AResearchVaccineFoundEffect.h"
#include "ADiseaseNames.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

AResearchEffect* __stdcall AResearchVaccineFoundEffect::Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager)
{
    int vaccine = 0;
    if (value->GetType() == PPropertyValue::TYPE_TPCSTRING)
    {
        for (int i = 0; i < 7; i++)
        {
            if (value->GetTPCString()->CompareNoCase(g_83efa0[i], -1) == 0)
            {
                vaccine = i;
                break;
            }
        }
    }
    return new AResearchVaccineFoundEffect(vaccine);
}
