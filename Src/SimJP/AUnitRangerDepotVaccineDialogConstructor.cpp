// AUnitRangerDepotVaccineDialog: construction. In a file of its own: the original calls the base constructor out of line.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ADiseaseManager.h"
#include "AGUISystem.h"
#include "AUnitManager.h"
#include "PGUIDialog.h"
#include "PPropertyValue.h"
#include "TGUITextureSection.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern const int g_d0e564[7];       // the texts of the disease names

// An icon and a name for every disease; UpdateFields enables those that there is a vaccine for
AUnitRangerDepotVaccineDialog::AUnitRangerDepotVaccineDialog()
    : AUnitDialog("AUnitRangerDepotVaccinePopup", static_cast<AGUISystem::DialogLocation>(2))
{
    for (int i = 0; i < 6; i++)
    {
        m_apVaccineButtons[i] = 0;
        m_apVaccineLabels[i] = 0;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUISystem::GetGUISystem()->GetGUIInterface();
    ADiseaseManager* diseases = AUnitManager::GetUnitManager()->GetDiseaseManager();
    Toshi::TCString name;
    for (int row = 0; row < 6; row++)
    {
        int disease = row + 1;
        name.Format("VaccineIcon%d", disease);
        m_apVaccineButtons[row] = m_pDialog->FindNamedChild(pool->Get(name));
        m_apVaccineButtons[row]->SetParameter(0, diseases->GetDiseaseIconTexture(static_cast<DISEASE_TYPES>(disease)));
        m_apVaccineButtons[row]->SetEnabled(false);
        name.Format("VaccineName%d", disease);
        m_apVaccineLabels[row] = m_pDialog->FindNamedChild(pool->Get(name));
        m_apVaccineLabels[row]->SetParameter(0, Toshi::TSystem::GetLocale()->Get(g_d0e564[disease]));
        m_apVaccineLabels[row]->SetEnabled(false);
    }
}
