// AVisData: the figures of one visitor attraction.
#include "AVisData.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisData)

float AVisData::GetRangeDuration() const
{
    return m_fRangeDuration;
}

float AVisData::GetBaseDuration() const
{
    return m_fBaseDuration;
}

float AVisData::GetRangeQuality() const
{
    return m_fRangeQuality;
}



int AVisData::GetInitialVisitorFee() const
{
    return m_iInitialVisitorFee;
}

int AVisData::GetVisitorCapacityStep() const
{
    return m_iVisitorCapacityStep;
}

int AVisData::GetInitialVisitorCapacity() const
{
    return m_iInitialVisitorCapacity;
}

int AVisData::GetMaxVisitorCapacity() const
{
    return m_iMaxVisitorCapacity;
}

int AVisData::GetMinVisitorCapacity() const
{
    return m_iMinVisitorCapacity;
}

float AVisData::GetDegVisitorRate() const
{
    return m_fDegVisitorRate;
}

float AVisData::GetDegTimeRate() const
{
    return m_fDegTimeRate;
}

const Toshi::TLString& AVisData::GetAttractionName(int index) const
{
    return m_aAttractionNames[index];
}
