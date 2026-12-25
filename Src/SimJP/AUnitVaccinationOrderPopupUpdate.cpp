// AUnitVaccinationOrderPopup: only the vaccines that were found can be chosen.
#include "AUnitVaccinationOrderPopup.h"
#include "AUnitManager.h"
#include "ADiseaseManager.h"

void AUnitVaccinationOrderPopup::UpdateAvailableVaccines()
{
    ADiseaseManager* diseases = AUnitManager::GetUnitManager()->GetDiseaseManager();
    for (int i = 0; i < 7; i++)
    {
        SetVaccineAvailable(static_cast<DISEASE_TYPES>(i), diseases->IsVaccineFound(static_cast<DISEASE_TYPES>(i)));
    }
    UpdateVaccineList();
}
