// AUnitDinosaurDialog: the diseases and the vaccinations of the dinosaur.
#include "ADialogClasses.h"
#include "ADiseaseManager.h"
#include "AUnitDinosaur.h"
#include "AUnitManager.h"
#include "TGUIWidget.h"

void AUnitDinosaurDialog::UpdateFields()
{
    AUnitDialog::UpdateFields();
    AUnitDinosaur* dinosaur = static_cast<AUnitDinosaur*>(m_pAttachedUnit.Get() == 0 ? 0 : m_pAttachedUnit->m_pUnit);
    if (!dinosaur || !dinosaur->IsDinosaur())
    {
        return;
    }
    for (int i = 0; i < 6; i++)
    {
        bool vaccinated = dinosaur->IsVaccinated(static_cast<DISEASE_TYPES>(i + 1));
        m_apVaccinated[i]->SetState(1u, vaccinated == true ? 1u : 0u);
        m_apVaccinatedTexts[i]->SetState(1u, vaccinated == true ? 1u : 0u);
    }
    if (dinosaur->IsSick())
    {
        m_pDiseaseIcon->SetParameter(0, AUnitManager::GetUnitManager()->GetDiseaseManager()->GetDiseaseIconTexture(
                                            static_cast<DISEASE_TYPES>(dinosaur->GetDisease())));
        m_pDiseaseIcon->SetState(4u, 4u);
    }
    else if (dinosaur->IsUnitDead())
    {
        m_pDiseaseIcon->SetParameter(0, m_apKillCauseIcons[dinosaur->GetKillCause()]);
        m_pDiseaseIcon->SetState(4u, 4u);
    }
    else
    {
        m_pDiseaseIcon->SetState(4u, 0u);
    }
    if (dinosaur->IsUnitDead())
    {
        m_pAlive->SetState(4u, 0u);
        m_pDead->SetState(4u, 4u);
    }
    else
    {
        m_pAlive->SetState(4u, 4u);
        m_pDead->SetState(4u, 0u);
    }
}
