// ATreeDistribution: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "ATreeDistribution.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ATreeDistribution)

ATreeDistribution::ATreeDistribution()
{
    m_pType1Squares = 0;
    m_pType2Squares = 0;
    m_usNumType1Points = 0;
    m_usNumType2Points = 0;
    m_pfUnk10 = 0;
    m_pType1Points = 0;
    m_pType2Points = 0;
    m_bUnk1C = false;
    m_unk20 = -1;
    m_fUnk28 = 0.0f;
    m_fUnk2C = 0.0f;
    m_fUnk30 = 1.0f;
    m_fUnk34 = 1.0f;
}
