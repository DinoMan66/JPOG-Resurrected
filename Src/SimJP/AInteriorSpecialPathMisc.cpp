// AInteriorSpecialPath: small functions.
#include "AInteriorAnimatingPath.h"
#include "AInteriorAnimatingPathData.h"
#include "AUnitBuilding.h"

AUnitComponent* AInteriorSpecialPath::GetComponent()
{
    AInteriorSpecialPathData* data = static_cast<AInteriorSpecialPathData*>(m_pData);
    AUnitComponent* component = 0;
    if (data->m_iComponentIndex != -1)
    {
        component = static_cast<AUnitBuilding*>(m_oBuilding->m_pUnit)->GetMasterBuilding()->GetComponent(data->m_iComponentIndex);
    }
    return component;
}
