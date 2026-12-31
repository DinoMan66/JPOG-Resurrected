// ADiseaseManager: the diseases known to the park and their vaccines.
#include "ADiseaseManager.h"
#include "AResearchManager.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "AParkTime.h"


TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADiseaseManager)

bool ADiseaseManager::IsVaccineFound(DISEASE_TYPES type) const
{
    return m_abVaccineFound[type];
}

bool ADiseaseManager::IsDiseaseFound(DISEASE_TYPES type) const
{
    return m_abDiseaseFound[type];
}

Toshi::TGUITextureSection* ADiseaseManager::GetDiseaseIconTexture(DISEASE_TYPES type)
{
    return m_apIconTextures[type];
}

int ADiseaseManager::NumVaccinesFound() const
{
    return m_iNumVaccinesFound;
}

int ADiseaseManager::NumDiseasesFound() const
{
    return m_iNumDiseasesFound;
}

float ADiseaseManager::GetVaccineCost(DISEASE_TYPES type) const
{
    return g_d0e3d4[type].m_fCost;
}

void ADiseaseManager::FoundDisease(DISEASE_TYPES type)
{
    if (!m_abDiseaseFound[type])
    {
        m_abDiseaseFound[type] = true;
        m_iNumDiseasesFound++;
        g_850080->UpdateItems();
    }
}

void ADiseaseManager::FoundVaccine(DISEASE_TYPES type)
{
    if (!m_abVaccineFound[type])
    {
        m_abVaccineFound[type] = true;
        m_iNumVaccinesFound++;
        g_850080->UpdateItems();
    }
}

bool ADiseaseManager::AddDiseasedUnit(unsigned int unitId)
{
    m_oDiseasedUnits.InsertTail(new DiseasedUnit(unitId));
    return true;
}

bool ADiseaseManager::InArray(const int* array, int count, int value)
{
    for (int i = 0; i < count; i++)
    {
        if (value == array[i])
        {
            return true;
        }
    }
    return false;
}

ADiseaseManager::ADiseaseManager()
{
    m_iNumDiseasesFound = 0;
    m_iNumVaccinesFound = 0;
    m_fLastCheck = AParkManager::GetParkTime()->GetTotalGameMonths();
    for (int i = 0; i < 7; i++)
    {
        m_abDiseaseFound[i] = false;
        m_abVaccineFound[i] = false;
    }
}
