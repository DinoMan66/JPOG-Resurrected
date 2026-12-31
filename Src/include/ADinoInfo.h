// ADinoInfo (SimJP.exe): the description of one dinosaur species.
#ifndef ADINOINFO_H
#define ADINOINFO_H
#include "TObject.h"
#include "TPString.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitFactoryUnitType;

namespace Toshi
{
class TLString;
class TPCString;
}

#include "ADinoConstants.h"

class ASaveData;

extern int g_8c552c; // the research points of a complete set of DNA

class AGeneticMod
{
public:
    AGeneticMod();
    ~AGeneticMod();
    AGeneticMod& operator=(const AGeneticMod& other);     // leaves m_unk06 as it is
    /* 0x00 */ signed char m_acUnk00[5];
    /* 0x05 */ signed char m_cLethalGene;
    /* 0x06 */ unsigned short m_unk06;               // starts at 1

    void Serialise(ASaveData& save);          // name: caller (ADinoInfo::Serialise)
    void Deserialise(ASaveData& save);        // name: caller (ADinoInfo::Deserialise)
};

struct AModel;

class __declspec(dllexport) ADinoInfo : public Toshi::TObject
{
public:
    void UnloadModel();
private:
    TOSHI_DECLARE_CLASS(ADinoInfo)

public:
    bool CanCreateDino() const;
    ADinoInfo();
    const Toshi::TLString& GetScreenName() const;
    float GetLifeSpan(signed char dna) const;
public:
    bool BeenInPark() const
    {
        return m_bBeenInPark;
    }
    void SetExposed()
    {
        m_uiExposed = 1;
    }
    bool IsExposed() const
    {
        return m_uiExposed != 0;
    }
    bool IsSelectedSet() const
    {
        return m_uiSelectedSet != 0;
    }
    int GetCreationVO() const
    {
        return m_iCreationVO;
    }
    void SetCreationVO(int creationVO)
    {
        m_iCreationVO = creationVO;
    }
    int GetBatchPopulation() const
    {
        return m_cBatchPopulation;
    }
    bool IsSpecial() const
    {
        return m_uiSpecial != 0;
    }
    ADinoConstants::DinoClass GetDinoClass() const
    {
        return static_cast<ADinoConstants::DinoClass>(m_uiDinoClass);
    }
    int GetPopulation() const
    {
        return m_ucPopulation;
    }
    const AGeneticMod& GetDefaultDNAMod() const;
    AGeneticMod& GetDefaultDNAMod();
    const AGeneticMod& GetDNAMod() const;
    AGeneticMod& GetDNAMod();
    signed char GetDNALevel() const
    {
        return m_cAmountDNA;
    }
    int GetCRP() const
    {
        return m_iCRP;
    }
    void AddCRP(int crp);
    int GetAmountDNA() const
    {
        return m_cAmountDNA;
    }
    bool IsRequired() const
    {
        return m_uiRequired != 0;
    }
    ADinoConstants::Rarity GetRarity() const
    {
        return static_cast<ADinoConstants::Rarity>(m_uiRarity);
    }
    ADinoConstants::Period GetPeriod() const
    {
        return static_cast<ADinoConstants::Period>(m_uiPeriod);
    }
    ADinoConstants::DinoWorth GetWorth() const
    {
        return static_cast<ADinoConstants::DinoWorth>(m_uiRating);
    }
    float GetCommonRatingFromWorth() const;
    void SetDNA(int dna);
    const AUnitFactoryUnitType* GetUnitTypeInfo() const
    {
        return m_pUnitTypeInfo;
    }
    void SetIndex(int index)
    {
        m_cIndex = index;
    }
    void IncreasePopulation(int count);
    void DecreasePopulation(int count);
    float GetLifeSpan() const;
    // In-class inline: the original never calls it out of line.
    ADinoConstants::DinoClassEatGroup GetFoodGroup() const
    {
        if (m_uiDinoClass == 3 || m_uiDinoClass == 2)
        {
            return static_cast<ADinoConstants::DinoClassEatGroup>(1);
        }
        return static_cast<ADinoConstants::DinoClassEatGroup>(0);
    }
    ADinoConstants::DinoClassSizeGroup GetSizeGroup() const;

    /* 0x04 */ Toshi::TPCString m_oTypeName;
    /* 0x08 */ AUnitFactoryUnitType* m_pUnitTypeInfo;
    /* 0x0C */ unsigned int m_uiRarity : 2;
    unsigned int m_uiPeriod : 1;
    unsigned int m_uiRating : 3;
    unsigned int m_uiRequired : 1;
    unsigned int m_uiChanceLocation0 : 7;            // percent; the fourth location gets the rest. names: caller (GetRandAcqLocation)
    unsigned int m_uiChanceLocation1 : 7;
    unsigned int m_uiChanceLocation2 : 7;
    unsigned int m_uiDinoClass : 2;
    unsigned int m_uiSpecial : 1;
    unsigned int m_uiSelectedSet : 1;
    /* 0x10 */ unsigned char m_uiExposed : 1;
    unsigned char m_uiUnk10 : 7;
    /* 0x11 */ unsigned char m_unk11[3];
    /* 0x14 */ int m_iCRP;
    /* 0x18 */ signed char m_cAmountDNA;
    /* 0x19 */ unsigned char m_unk19[3];
    /* 0x1C */ float m_unk1C;
    /* 0x20 */ bool m_unk20;
    /* 0x21 */ char m_cIndex;
    /* 0x22 */ unsigned char m_unk22;
    /* 0x23 */ unsigned char m_ucPopulation;
    /* 0x24 */ signed char m_cBatchPopulation;
    /* 0x25 */ bool m_bBeenInPark;
    /* 0x26 */ AGeneticMod m_oDNAMod;
    /* 0x2E */ AGeneticMod m_oDefaultDNAMod;
    /* 0x36 */ unsigned char m_unk36[2];
    /* 0x38 */ int m_iCreationVO;
    /* 0x3C */ AModel* m_unk3C;

public:
    const Toshi::TPCString& GetTypeName() const
    {
        return m_oTypeName;
    }

public:
    void RemoveFromSelectedSet();

public:
    void SetCRP(int);

    // The research points of a complete set of DNA; name: guess
    static int GetMaxCRP()
    {
        return g_8c552c;
    }

public:
    float GetIncubationPeriod(bool) const;
    int GetProductionCost(bool) const;

public:
    Toshi::TLString GetPeriodName() const;

public:
    void PutInSelectedSet();
    void PreCacheModel();
    bool Serialise(ASaveData& save);
    bool Deserialise(ASaveData& save);
    bool LoadData(const Toshi::TPCString& name);

private:
    void UpdateDNAPercent();

public:
    ADinoConstants::Location GetRandAcqLocation() const;

public:
    Toshi::TLString GetDietName() const;

private:
    ADinoInfo(const ADinoInfo& other);
    ADinoInfo& operator=(const ADinoInfo& other);
};

#endif
