// AUnitDinosaurDialog: construction (the fields of the page, the vaccination row and the cause-of-death icons).
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ADiseaseManager.h"
#include "AGUISystem.h"
#include "AUnitManager.h"
#include "PGUIDialog.h"
#include "TCString.h"
#include "TGUIInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern const unsigned int g_d0e564[];       // the text IDs of the diseases

AUnitDinosaurDialog::AUnitDinosaurDialog()
    : AUnitDialog("AUnitDinosaurDialog", static_cast<AGUISystem::DialogLocation>(3)),
      m_pDiseaseIcon(0),
      m_pDiseaseName(0)
{
    for (int i = 0; i < 6; i++)
    {
        m_apVaccinated[i] = 0;
        m_apVaccinatedTexts[i] = 0;
    }
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TLString s_sTimeFormat = Toshi::TSystem::GetLocale()->Get("FieldFormat_Time");
    static Toshi::TLString s_sNumberFormat = Toshi::TSystem::GetLocale()->Get("FieldFormat_Number");
    static Toshi::TLString s_sPercentFormat = Toshi::TSystem::GetLocale()->Get("FieldFormat_NumberPercent");

    m_oFields.InsertTail(new ADialogLabelField("SpeciesName"));
    m_oFields.InsertTail(new ADialogSliderField("SpeciesRating", -5.0f, 0.0f, 1.0f, ADialogFieldManager::TranslateNegate));
    m_oFields.InsertTail(new ADialogLabelField("SpeciesEra"));
    m_oFields.InsertTail(new ADialogLabelField("Age", s_sTimeFormat));
    m_oFields.InsertTail(new ADialogLabelField("Lifespan", s_sTimeFormat));
    m_oFields.InsertTail(new ADialogLabelField("Health"));
    m_oFields.InsertTail(new ADialogLabelField("DNA", s_sPercentFormat));
    m_oFields.InsertTail(new ADialogLabelField("Experience", s_sNumberFormat));
    m_oFields.InsertTail(new ADialogLabelField("Activity"));
    m_oFields.InsertTail(new ADialogLabelField("CurrDiseaseName"));

    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    ADiseaseManager* diseases = AUnitManager::GetUnitManager()->GetDiseaseManager();

    // One icon and one name for every disease, greyed out until UpdateFields finds the dinosaur vaccinated.
    Toshi::TCString name;
    for (int disease = 0; disease < 6; disease++)
    {
        int type = disease + 1;
        name.Format("VaccineIcon%d", type);
        m_apVaccinated[disease] = m_pDialog->FindNamedChild(pool->Get(name));
        m_apVaccinated[disease]->SetParameter(0, diseases->GetDiseaseIconTexture(static_cast<DISEASE_TYPES>(type)));
        m_apVaccinated[disease]->SetEnabled(false);
        name.Format("VaccineName%d", type);
        m_apVaccinatedTexts[disease] = m_pDialog->FindNamedChild(pool->Get(name));
        m_apVaccinatedTexts[disease]->SetParameter(0, Toshi::TSystem::GetLocale()->Get(g_d0e564[type]));
        m_apVaccinatedTexts[disease]->SetEnabled(false);
    }

    m_pDiseaseIcon = m_pDialog->FindNamedChild(pool->Get("CurrDiseaseIcon"));
    m_pDiseaseName = m_pDialog->FindNamedChild(pool->Get("CurrDiseaseName"));
    m_pAlive = m_pDialog->FindNamedChild(pool->Get("LivePanel"));
    m_pDead = m_pDialog->FindNamedChild(pool->Get("DeadPanel"));
    m_pSpeciesPanel = m_pDialog->FindNamedChild(pool->Get("SpeciesPanel"));

    // The icon for each cause of death; causes 0 and 4 have none.
    m_apKillCauseIcons[0] = 0;
    m_apKillCauseIcons[1] = gui->FindTextureSection(pool->Get("CauseOfDeath_NaturalCauses"));
    m_apKillCauseIcons[2] = gui->FindTextureSection(pool->Get("CauseOfDeath_Retired"));
    m_apKillCauseIcons[3] = gui->FindTextureSection(pool->Get("CauseOfDeath_DinoConflict"));
    m_apKillCauseIcons[4] = 0;
    m_apKillCauseIcons[5] = gui->FindTextureSection(pool->Get("CauseOfDeath_Electro"));
    m_apKillCauseIcons[6] = gui->FindTextureSection(pool->Get("CauseOfDeath_Malnutrition"));
    m_apKillCauseIcons[7] = gui->FindTextureSection(pool->Get("CauseOfDeath_Disaster"));
    m_apKillCauseIcons[8] = gui->FindTextureSection(pool->Get("CauseOfDeath_NaturalCauses"));
    m_pDiseaseIcon->SetVisible(false);
}
