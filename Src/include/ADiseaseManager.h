// ADiseaseManager (SimJP.exe): the diseases known to the park and their vaccines.
#ifndef ADISEASEMANAGER_H
#define ADISEASEMANAGER_H
#include "AUnitDinosaur.h"

namespace Toshi
{
class TGUITextureSection;
}

using Toshi::TClass;
using Toshi::TObject;

class ADiseaseManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADiseaseManager)

public:
    bool IsVaccineFound(DISEASE_TYPES type) const;
    void FoundDisease(DISEASE_TYPES type);
    void FoundVaccine(DISEASE_TYPES type);
    bool IsDiseaseFound(DISEASE_TYPES type) const;
    Toshi::TGUITextureSection* GetDiseaseIconTexture(DISEASE_TYPES type);
    int NumVaccinesFound() const;
    int NumDiseasesFound() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x14];
    /* 0x18 */ bool m_abDiseaseFound[7];
    /* 0x1F */ bool m_abVaccineFound[7];
    /* 0x26 */ unsigned char m_unk26[2];
    /* 0x28 */ int m_iNumDiseasesFound;
    /* 0x2C */ int m_iNumVaccinesFound;
    /* 0x30 */ Toshi::TGUITextureSection* m_apIconTextures[7];

public:
    float GetVaccineCost(DISEASE_TYPES type) const;
};

#endif
