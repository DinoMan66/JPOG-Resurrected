// AUnitRangerDepotVaccineDialog: small functions.
#include "ADialogClasses.h"
#include "AUnitManager.h"
#include "ADiseaseManager.h"

void AUnitRangerDepotVaccineDialog::UpdateFields()
{
    AUnitDialog::UpdateFields();
    ADiseaseManager* diseaseManager = AUnitManager::GetUnitManager()->GetDiseaseManager();
    for (int i = 0; i < 6; i++)
    {
        bool found = diseaseManager->IsVaccineFound(static_cast<DISEASE_TYPES>(i + 1));
        m_apVaccineButtons[i]->SetState(1u, found);
        m_apVaccineLabels[i]->SetState(1u, found);
    }
}
