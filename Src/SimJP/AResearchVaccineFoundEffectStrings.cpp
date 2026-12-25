// AResearchVaccineFoundEffect: the news that a vaccine has been found.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AResearchVaccineFoundEffect.h"
#include "AParkManager.h"
#include "AParkEventSystem.h"
#include "PPropertyValue.h"
#include "TSystem.h"
#include "AUnitManager.h"
#include "ADiseaseManager.h"

extern const unsigned int g_d0e564[];       // the text IDs of the diseases

void AResearchVaccineFoundEffect::OnReceive(AResearchItem* item, bool immediate)
{
    if (immediate)
    {
        AParkManager::GetParkEventSystem()->AddEvent(0x74, PPropertyValue(Toshi::TSystem::GetLocale()->Get(g_d0e564[m_uiVaccine])), false, 0, 0.0f);
    }
    AUnitManager::GetUnitManager()->GetDiseaseManager()->FoundVaccine(static_cast<DISEASE_TYPES>(m_uiVaccine));
}
