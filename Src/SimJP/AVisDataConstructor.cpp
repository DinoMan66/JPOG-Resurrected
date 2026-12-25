// AVisData: the starting values.
#include "AVisData.h"
#include "TNewDelete.h"

AVisData::AVisData()
    : m_fDegTimeRate(0.0f), m_fDegVisitorRate(0.0f), m_iMinVisitorCapacity(0), m_iMaxVisitorCapacity(0), m_iInitialVisitorCapacity(0),
      m_iVisitorCapacityStep(1), m_iMinVisitorFee(0), m_iMaxVisitorFee(0), m_iInitialVisitorFee(0), m_iVisitorFeeStep(1), m_iExpectedVisitorFee(0),
      m_fBaseQuality(1.0f), m_fRangeQuality(0.0f), m_fBaseDuration(0.0f), m_fRangeDuration(0.0f)
{
    m_unk50[0] = -1;
    m_unk50[1] = -1;
    m_unk50[2] = -1;
}
