// AVisData (SimJP.exe): the figures of one visitor attraction.
#ifndef AVISDATA_H
#define AVISDATA_H
#include "TObject.h"
#include "TLString.h"

using Toshi::TClass;
using Toshi::TObject;

class AVisData : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AVisData)

public:
    float GetRangeDuration() const;
    float GetBaseDuration() const;
    float GetRangeQuality() const;
    __declspec(dllexport) float GetBaseQuality() const
    {
        return m_fBaseQuality;
    }
    __declspec(dllexport) int GetExpectedVisitorFee() const
    {
        return m_iExpectedVisitorFee;
    }
    __declspec(dllexport) int GetVisitorFeeStep() const
    {
        return m_iVisitorFeeStep;
    }
    int GetInitialVisitorFee() const;
    __declspec(dllexport) int GetMaxVisitorFee() const
    {
        return m_iMaxVisitorFee;
    }
    __declspec(dllexport) int GetMinVisitorFee() const
    {
        return m_iMinVisitorFee;
    }
    int GetVisitorCapacityStep() const;
    int GetInitialVisitorCapacity() const;
    int GetMaxVisitorCapacity() const;
    int GetMinVisitorCapacity() const;
    float GetDegVisitorRate() const;
    float GetDegTimeRate() const;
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
    /* 0x40 */ Toshi::TLString m_aAttractionNames[1];
};

#endif
