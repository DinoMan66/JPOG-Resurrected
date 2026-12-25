// AVisFoodData (SimJP.exe): the release settings of a food for visitors.
#ifndef AVISFOODDATA_H
#define AVISFOODDATA_H
#include "TPString.h"
#include "TLString.h"
#include "TObject.h"
#include "AVisData.h"

using Toshi::TClass;
using Toshi::TObject;

class PProperties;

class AVisFoodData : public AVisData
{
    TOSHI_DECLARE_CLASS(AVisFoodData)

public:
    virtual ~AVisFoodData();

public:
    AVisFoodData();

public:
    int GetMaxReleasedHardLimit();
    int GetMaxReleasedForTrigger();
    int GetNumReleased();
    float GetMaxActualFrequency();
    float GetMinActualFrequency();

    friend class AFoodDispComp;
    friend class AVisFoodComponent;

private:
    /* 0x5C */ int m_iNumTypes;
    /* 0x60 */ int m_iNumReleased;
    /* 0x64 */ int m_iMaxReleasedForTrigger;
    /* 0x68 */ int m_iMaxReleasedHardLimit;
    /* 0x6C */ float m_fMinActualFrequency;
    /* 0x70 */ float m_fMaxActualFrequency;

public:
    bool IsIndexValid(int index) const;

private:
    struct FoodType
    {
        /* 0x00 */ Toshi::TLString m_oScreenName;
        /* 0x04 */ Toshi::TPCString m_oCodeName;
        /* 0x08 */ float m_fDelay;
        /* 0x0C */ int m_iCost;
        /* 0x10 */ float m_fQuality;
    };

    /* 0x74 */ unsigned char m_unk74[4];
    /* 0x78 */ FoodType m_aoFoodTypes[5];
public:
    float GetFoodTypeQuality(int type) const;
    int GetFoodTypeCost(int type) const;
    float GetFoodTypeDelay(int type) const;
    const Toshi::TPCString& GetFoodTypeCodeName(int type) const;
    const Toshi::TLString& GetFoodTypeScreenName(int type) const;

public:
    int GetNumFoodTypes() const;

private:
public:
    virtual void Initialise(PProperties const *);
};

#endif
