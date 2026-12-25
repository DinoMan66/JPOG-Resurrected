// AUnitVaccinationOrderPopup: the diseases and their vaccines.
#include "AUnitVaccinationOrderPopup.h"
#include "ADiseaseManager.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "AUnitManager.h"
#include "AVaccinateServiceTarget.h"
#include "AUnit.h"
#include "AUnitDinosaur.h"
#include "PGUIDialog.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"

extern int g_8c56f4;    // the priority of the vaccination of one dinosaur
extern int g_8c56f8;    // the priority of the vaccination of a species
bool AUnitVaccinationOrderPopup::OnUpdate(float deltaTime)
{
    AUnitDialog::OnUpdate(deltaTime);
    if (AGUISystem::GetGUISystem()->GetScreen()->GetFocusedWindow() == static_cast<Toshi::TGUIWindow*>(m_pDialog))
    {
        UpdateAvailableVaccines();
        UpdateContextButtons();
    }
    return true;
}

void AUnitVaccinationOrderPopup::RemoveDisease(DISEASE_TYPES disease)
{
    int index = GetArrayPosOf(disease);
    if (index == -1)
    {
        return;
    }
    m_iNumVaccines--;
    for (int i = index; i < m_iNumVaccines; i++)
    {
        m_aVaccineInfos[i] = m_aVaccineInfos[i + 1];
    }
    m_aVaccineInfos[m_iNumVaccines] = scoDefaultVaccineInfo;
}

void AUnitVaccinationOrderPopup::DisableRow(int row)
{
    SetVaccineButtonName(row, static_cast<DISEASE_TYPES>(0), false);
    SetHasDisease(row, false, false);
    SetVaccineRemainingLabel(row, -1.0f, false);
    SetVaccineCost(row, -1.0f, false);
}

void AUnitVaccinationOrderPopup::AddVaccinateTarget(AUnit* unit, bool species)
{
    AVaccinateServiceTarget* target = new AVaccinateServiceTarget(unit);
    if (species)
    {
        target->SetBasePriority(g_8c56f8);
    }
    else
    {
        target->SetBasePriority(g_8c56f4);
    }
    target->AddVaccine(m_eSelectedDisease);
    AParkManager::GetParkManager()->GetRangerControllerList()->AddServiceTarget(target);
}

void AUnitVaccinationOrderPopup::AddDisease(DISEASE_TYPES disease)
{
    if (GetArrayPosOf(disease) != -1)
    {
        return;
    }
    m_aVaccineInfos[m_iNumVaccines].m_eDisease = disease;
    m_iNumVaccines++;
}
