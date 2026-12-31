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

struct AVaccineData
{
    /* 0x00 */ float m_fCost;
    /* 0x04 */ float m_fDuration;         // months, negative for a lifetime; name: caller (AUnitDinosaur::Vaccinate)
    /* 0x08 */ unsigned char m_unk08[0x14];
};

// the values of each disease
extern const AVaccineData g_d0e3d4[];

class ADiseaseManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADiseaseManager)

public:
    ADiseaseManager();

public:
    bool IsVaccineFound(DISEASE_TYPES type) const;
    void FoundDisease(DISEASE_TYPES type);
    void FoundVaccine(DISEASE_TYPES type);
    bool IsDiseaseFound(DISEASE_TYPES type) const;
    Toshi::TGUITextureSection* GetDiseaseIconTexture(DISEASE_TYPES type);
    int NumVaccinesFound() const;
    int NumDiseasesFound() const;

private:
    /* 0x04 */ float m_fLastCheck;               // name: string "LastCheck"
    // The id of a unit that carries a disease. name: function AddDiseasedUnit
    struct DiseasedUnit : public Toshi::TNodeList<DiseasedUnit>::TNode
    {
        DiseasedUnit(unsigned int unitId);

        /* 0x0C */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
    };

    /* 0x08 */ Toshi::TNodeList<DiseasedUnit> m_oDiseasedUnits;
    /* 0x18 */ bool m_abDiseaseFound[7];
    /* 0x1F */ bool m_abVaccineFound[7];
    /* 0x26 */ unsigned char m_unk26[2];
    /* 0x28 */ int m_iNumDiseasesFound;
    /* 0x2C */ int m_iNumVaccinesFound;
    /* 0x30 */ Toshi::TGUITextureSection* m_apIconTextures[7];

public:
    float GetVaccineCost(DISEASE_TYPES type) const;

public:
    bool AddDiseasedUnit(unsigned int);

public:
    void Update(float deltaTime);
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData &);

public:
    bool InArray(const int* array, int count, int value);

public:
    virtual ~ADiseaseManager();
    bool Create();

private:
    static const Toshi::TCString m_aoIconName[];
};

#endif
