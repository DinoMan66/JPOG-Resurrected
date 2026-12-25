// AFossilHuntGroundSet: construction.
#include "AFossilHuntGroundSet.h"

AFossilHuntGroundSet::AFossilHuntGroundSet()
    : m_eStatus(static_cast<Status>(1)), m_oHuntingGrounds(0), m_iNumUnlocked(0), m_iMaxUnlocked(1)
{
    for (int i = 0; i < 10; i++)
    {
        m_aiStarRatingToUnlock[i] = 0;
    }
    m_apInitialGrounds[0] = 0;
    m_apInitialGrounds[1] = 0;
    m_apInitialGrounds[2] = 0;
}
