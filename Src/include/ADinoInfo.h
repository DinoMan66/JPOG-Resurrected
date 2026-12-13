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

struct ADinoConstants
{
    enum DinoClass { };
    enum DinoClassEatGroup { };
    enum DinoClassSizeGroup { };
    enum DinoWorth { };
    enum ItemType { };
    enum Location { };
    enum Period { };
    enum Rarity { };

    static Toshi::TLString __stdcall GetLocationName(Location location);

public:
    ADinoConstants& operator=(ADinoConstants const&);
};

class AGeneticMod
{
public:
    /* 0x00 */ unsigned char m_unk00[5];
    /* 0x05 */ signed char m_cLethalGene;
    /* 0x06 */ unsigned char m_unk06[2];
};

class ADinoInfo : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADinoInfo)

public:
    bool CanCreateDino() const;
    ADinoInfo();
    const Toshi::TLString& GetScreenName() const;
    float GetLifeSpan(signed char dna) const;
public:
    bool BeenInPark() const;
    void SetExposed();
    bool IsExposed() const;
    bool IsSelectedSet() const;
    int GetCreationVO() const;
    void SetCreationVO(int creationVO);
    int GetBatchPopulation() const;
    __declspec(dllexport) bool IsSpecial() const
    {
        return m_uiSpecial != 0;
    }
    ADinoConstants::DinoClass GetDinoClass() const;
    int GetPopulation() const;
    const AGeneticMod& GetDefaultDNAMod() const;
    AGeneticMod& GetDefaultDNAMod();
    const AGeneticMod& GetDNAMod() const;
    AGeneticMod& GetDNAMod();
    signed char GetDNALevel() const;
    int GetCRP() const;
    void AddCRP(int crp);
    int GetAmountDNA() const;
    bool IsRequired() const;
    ADinoConstants::Rarity GetRarity() const;
    ADinoConstants::Period GetPeriod() const;
    ADinoConstants::DinoWorth GetWorth() const;
    float GetCommonRatingFromWorth() const;
    void SetDNA(int dna);
    const AUnitFactoryUnitType* GetUnitTypeInfo() const;
    void SetIndex(int index);
    void IncreasePopulation(int count);
    void DecreasePopulation(int count);
    float GetLifeSpan() const;
    ADinoConstants::DinoClassEatGroup GetFoodGroup() const;
    ADinoConstants::DinoClassSizeGroup GetSizeGroup() const;

    /* 0x04 */ Toshi::TPCString m_oTypeName;
    /* 0x08 */ AUnitFactoryUnitType* m_pUnitTypeInfo;
    /* 0x0C */ unsigned char m_uiRarity : 2;
    unsigned char m_uiPeriod : 1;
    unsigned char m_uiRating : 3;
    unsigned char m_uiRequired : 1;
    unsigned char m_uiUnk0C : 1;
    /* 0x0D */ unsigned char m_unk0D[2];
    /* 0x0F */ unsigned char m_uiUnk0F : 4;
    unsigned char m_uiDinoClass : 2;
    unsigned char m_uiSpecial : 1;
    unsigned char m_uiSelectedSet : 1;
    /* 0x10 */ unsigned char m_uiExposed : 1;
    unsigned char m_uiUnk10 : 7;
    /* 0x11 */ unsigned char m_unk11[3];
    /* 0x14 */ int m_iCRP;
    /* 0x18 */ signed char m_cAmountDNA;
    /* 0x19 */ unsigned char m_unk19[8];
    /* 0x21 */ char m_cIndex;
    /* 0x22 */ unsigned char m_unk22;
    /* 0x23 */ unsigned char m_ucPopulation;
    /* 0x24 */ signed char m_cBatchPopulation;
    /* 0x25 */ bool m_bBeenInPark;
    /* 0x26 */ AGeneticMod m_oDNAMod;
    /* 0x2E */ AGeneticMod m_oDefaultDNAMod;
    /* 0x36 */ unsigned char m_unk36[2];
    /* 0x38 */ int m_iCreationVO;
    /* 0x3C */ unsigned char m_unk3C[4];

public:
    const Toshi::TPCString& GetTypeName() const;

public:
    void RemoveFromSelectedSet();

public:
    void SetCRP(int);
};

#endif
