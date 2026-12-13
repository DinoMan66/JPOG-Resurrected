// ADiseaseManager: the diseases known to the park and their vaccines.
#include "ADiseaseManager.h"
#include "AResearchManager.h"
#include "TNewDelete.h"

struct AVaccineData
{
    /* 0x00 */ float m_fCost;
    /* 0x04 */ unsigned char m_unk04[0x18];
};

extern const AVaccineData g_d0e3d4[];

TOSHI_DEFINE_CLASS_FUNCTIONS(ADiseaseManager)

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
