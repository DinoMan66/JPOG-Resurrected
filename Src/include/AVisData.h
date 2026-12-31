// AVisData (SimJP.exe): the figures of one visitor attraction.
#ifndef AVISDATA_H
#define AVISDATA_H
#include "AUnitStaticData.h"
#include "TObject.h"
#include "TLString.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnit;
class PProperties;

class __declspec(dllexport) AVisData : public AUnitStaticData
{
    TOSHI_DECLARE_CLASS(AVisData)

public:
    AVisData();

public:
    // In-class inline: the original never calls it out of line.
    float GetRangeDuration() const
    {
        return m_fRangeDuration;
    }
    // In-class inline: the original never calls it out of line.
    float GetBaseDuration() const
    {
        return m_fBaseDuration;
    }
    // In-class inline: the original never calls it out of line.
    float GetRangeQuality() const
    {
        return m_fRangeQuality;
    }
    float GetBaseQuality() const
    {
        return m_fBaseQuality;
    }
    int GetExpectedVisitorFee() const
    {
        return m_iExpectedVisitorFee;
    }
    int GetVisitorFeeStep() const
    {
        return m_iVisitorFeeStep;
    }
    // In-class inline: the original never calls it out of line.
    int GetInitialVisitorFee() const
    {
        return m_iInitialVisitorFee;
    }
    int GetMaxVisitorFee() const
    {
        return m_iMaxVisitorFee;
    }
    int GetMinVisitorFee() const
    {
        return m_iMinVisitorFee;
    }
    int GetVisitorCapacityStep() const;
    // In-class inline: the original never calls it out of line.
    int GetInitialVisitorCapacity() const
    {
        return m_iInitialVisitorCapacity;
    }
    int GetMaxVisitorCapacity() const;
    int GetMinVisitorCapacity() const;
    // In-class inline: the original never calls it out of line.
    float GetDegVisitorRate() const
    {
        return m_fDegVisitorRate;
    }
    __declspec(dllexport) float GetDegTimeRate() const { return m_fDegTimeRate; }
    const Toshi::TLString& GetAttractionName(int index) const;

private:
    /* 0x04 */ float m_fDegTimeRate;
    /* 0x08 */ float m_fDegVisitorRate;
    /* 0x0C */ int m_iMinVisitorCapacity;
    /* 0x10 */ int m_iMaxVisitorCapacity;
    /* 0x14 */ int m_iInitialVisitorCapacity;
    /* 0x18 */ int m_iVisitorCapacityStep;
    /* 0x1C */ int m_iMinVisitorFee;
    /* 0x20 */ int m_iMaxVisitorFee;
    /* 0x24 */ int m_iInitialVisitorFee;
    /* 0x28 */ int m_iVisitorFeeStep;
    /* 0x2C */ int m_iExpectedVisitorFee;
    /* 0x30 */ float m_fBaseQuality;
    /* 0x34 */ float m_fRangeQuality;
    /* 0x38 */ float m_fBaseDuration;
    /* 0x3C */ float m_fRangeDuration;
    /* 0x40 */ Toshi::TLString m_aAttractionNames[4];
    /* 0x50 */ int m_unk50[3];

public:
    virtual void Initialise(PProperties const *);

public:
    void InitialiseNames(AUnit &);
};

#endif
