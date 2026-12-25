// AVisFoodData: the release settings of a food for visitors.
#include "AVisFoodData.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AVisFoodData)

int AVisFoodData::GetMaxReleasedHardLimit()
{
    return m_iMaxReleasedHardLimit;
}

int AVisFoodData::GetMaxReleasedForTrigger()
{
    return m_iMaxReleasedForTrigger;
}

int AVisFoodData::GetNumReleased()
{
    return m_iNumReleased;
}

float AVisFoodData::GetMaxActualFrequency()
{
    return m_fMaxActualFrequency;
}

float AVisFoodData::GetMinActualFrequency()
{
    return m_fMinActualFrequency;
}

bool AVisFoodData::IsIndexValid(int index) const
{
    return index < 0 ? false : (index < m_iNumTypes ? true : false);
}

float AVisFoodData::GetFoodTypeQuality(int type) const
{
    return m_aoFoodTypes[type].m_fQuality;
}

int AVisFoodData::GetFoodTypeCost(int type) const
{
    return m_aoFoodTypes[type].m_iCost;
}

float AVisFoodData::GetFoodTypeDelay(int type) const
{
    return m_aoFoodTypes[type].m_fDelay;
}

const Toshi::TPCString& AVisFoodData::GetFoodTypeCodeName(int type) const
{
    return m_aoFoodTypes[type].m_oCodeName;
}

const Toshi::TLString& AVisFoodData::GetFoodTypeScreenName(int type) const
{
    return m_aoFoodTypes[type].m_oScreenName;
}

int AVisFoodData::GetNumFoodTypes() const
{
    return m_iNumTypes;
}
