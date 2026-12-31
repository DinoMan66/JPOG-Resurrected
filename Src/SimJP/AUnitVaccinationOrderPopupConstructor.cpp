// AUnitVaccinationOrderPopup: construction. The widgets of the rows are found by their numbers.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADiseaseManager.h"
#include "AUnitVaccinationOrderPopup.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "PGUIButton.h"

AUnitVaccinationOrderPopup::AUnitVaccinationOrderPopup()
    : AUnitDialog("AUnitVaccinationOrderPopup", static_cast<AGUISystem::DialogLocation>(4)),
      m_iNumVaccines(0),
      m_iSelectedRow(-1),
      m_eSelectedDisease(static_cast<DISEASE_TYPES>(0)),
      m_fVaccineCost(0.0f),
      m_iNumUnits(0),
      m_iNumUnvaccinated(0),
      m_pUnitCostEquation(0),
      m_pUnitTotalCost(0),
      m_pSpeciesCostEquation(0),
      m_pSpeciesTotalCost(0),
      m_pVaccinateUnitButton(0),
      m_pVaccinateSpeciesButton(0),
      m_pCloseButton(0),
      m_pNoDiseaseIcon(0),
      m_pDiseaseIcon(0)
{
    Toshi::TGUIInterface* guiInterface = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TCString name;
    for (int i = 0; i < 6; i++)
    {
        name.Format("Vaccine%dButton", i + 1);
        m_apVaccineButtons[i] = m_pDialog->FindNamedChild(pool->Get(name));
        m_aButtonListeners[i].Connect(&static_cast<PGUIButton*>(m_apVaccineButtons[i])->m_oActionEmitter, this, OnVaccinateButtonEvent, 0);
        name.Format("Vaccine%dRemaining", i + 1);
        m_apRemainingLabels[i] = m_pDialog->FindNamedChild(pool->Get(name));
        name.Format("Vaccine%dCost", i + 1);
        m_apCostLabels[i] = m_pDialog->FindNamedChild(pool->Get(name));
        m_apCostLabels[i]->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    }
    m_pVaccinateUnitButton = static_cast<PGUIButton*>(m_pDialog->FindNamedChild(pool->Get("VaccinateUnit")));
    m_pVaccinateSpeciesButton = static_cast<PGUIButton*>(m_pDialog->FindNamedChild(pool->Get("VaccinateSpecies")));
    m_pCloseButton = static_cast<PGUIButton*>(m_pDialog->FindNamedChild(pool->Get("CancelButton")));
    m_oUnitListener.Connect(&m_pVaccinateUnitButton->m_oActionEmitter, this, OnActionEvent, 0);
    m_oSpeciesListener.Connect(&m_pVaccinateSpeciesButton->m_oActionEmitter, this, OnActionEvent, 0);
    m_oCloseListener.Connect(&m_pCloseButton->m_oActionEmitter, this, OnActionEvent, 0);
    m_pUnitTotalCost = m_pDialog->FindNamedChild(pool->Get("UnitTotalCost"));
    m_pUnitTotalCost->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    m_pUnitTotalCost->SetState(4u, 4u);
    m_pUnitCostEquation = m_pDialog->FindNamedChild(pool->Get("UnitCostEquation"));
    m_pUnitCostEquation->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    m_pUnitCostEquation->SetState(4u, 0u);
    m_pSpeciesTotalCost = m_pDialog->FindNamedChild(pool->Get("SpeciesTotalCost"));
    m_pSpeciesTotalCost->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    m_pSpeciesTotalCost->SetState(4u, 4u);
    m_pSpeciesCostEquation = m_pDialog->FindNamedChild(pool->Get("SpeciesCostEquation"));
    m_pSpeciesCostEquation->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    m_pSpeciesCostEquation->SetState(4u, 0u);
    m_iIconParameter = m_apVaccineButtons[0]->GetStyle()->FindParameter(pool->Get("ICON"));
    m_pNoDiseaseIcon = guiInterface->FindTextureSection(pool->Get(scoNotSickTextureName));
    m_pDiseaseIcon = guiInterface->FindTextureSection(pool->Get(scoSickTextureName));
}
