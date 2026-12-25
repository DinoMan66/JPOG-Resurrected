// AAwardDinoInParkRequirement: is one of the dinosaurs in the park.
#include "AAwardDinoInParkRequirement.h"
#include "AUnitFactoryUnitType.h"

bool AAwardDinoInParkRequirement::IsSatisfied()
{
    for (int i = 0; i < m_aUnitTypes.Count(); i++)
    {
        if (m_aUnitTypes[i]->GetNumUnits() > 0)
        {
            return true;
        }
    }
    return false;
}
