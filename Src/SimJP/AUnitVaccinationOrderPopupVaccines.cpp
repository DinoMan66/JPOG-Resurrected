// AUnitVaccinationOrderPopup: the vaccines that are known.
#include "AUnitVaccinationOrderPopup.h"
#include "AUnitManager.h"
#include "ADiseaseManager.h"
#include "PGUIToggleButton.h"

int AUnitVaccinationOrderPopup::GetArrayPosOf(DISEASE_TYPES disease) const
{
    for (int i = 0; i < m_iNumVaccines; i++)
    {
        if (disease == m_aVaccineInfos[i].m_eDisease)
        {
            return i;
        }
    }
    return -1;
}

void AUnitVaccinationOrderPopup::SetVaccineAvailable(DISEASE_TYPES disease, bool available)
{
    if (GetArrayPosOf(disease) != -1)
    {
        if (!available)
        {
            RemoveDisease(disease);
        }
    }
    else if (available)
    {
        AddDisease(disease);
    }
}

bool AUnitVaccinationOrderPopup::IsVaccineSelected(int index)
{
    if (index >= 6)
    {
        return false;
    }
    return m_apVaccineButtons[index]->IsState(PGUIToggleButton::STATE_TOGGLED);
}
