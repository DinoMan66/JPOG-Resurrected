// AResearchDiseaseFoundRequirement: the disease has to be known.
#include "AResearchDiseaseFoundRequirement.h"
#include "ADiseaseManager.h"
#include "ADiseaseNames.h"
#include "AUnitManager.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

bool AResearchDiseaseFoundRequirement::IsSatisfied()
{
    return AUnitManager::GetUnitManager()->m_pDiseaseManager->IsDiseaseFound(m_eDisease);
}

AResearchRequirement* __stdcall AResearchDiseaseFoundRequirement::Create(const PPropertyValue* value, AResearchItem* item, AResearchManager* manager)
{
    int disease = 0;
    if (value->GetType() == PPropertyValue::TYPE_TPCSTRING)
    {
        for (int i = 0; i < 7; i++)
        {
            if (value->GetTPCString()->CompareNoCase(g_83efa0[i], -1) == 0)
            {
                disease = i;
                break;
            }
        }
    }
    return new AResearchDiseaseFoundRequirement(static_cast<DISEASE_TYPES>(disease));
}
