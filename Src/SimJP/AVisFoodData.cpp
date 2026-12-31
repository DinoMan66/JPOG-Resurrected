// AVisFoodData: the release settings of a food for visitors.
#include "AVisFoodData.h"
#include "AUnitFactoryUnitType.h"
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

// The limits of the dispenser and its kinds of food
void AVisFoodData::Initialise(const PProperties* properties)
{
    m_iNumTypes = 0;
    m_iNumReleased = 1;
    m_iMaxReleasedForTrigger = 0;
    m_iMaxReleasedHardLimit = 0xFF;
    m_fMinActualFrequency = 1.0f;
    m_fMaxActualFrequency = 2.0f;
    m_unk74 = 1.0f;
    for (int i = 0; i < 5; i++)
    {
        m_aoFoodTypes[i].m_fDelay = 1.0f;
        m_aoFoodTypes[i].m_iCost = 0;
        m_aoFoodTypes[i].m_fQuality = 1.0f;
    }
    AVisData::Initialise(properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iNumTypes, "NumFoodTypes", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iNumReleased, "NumReleased", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMaxReleasedForTrigger, "MaxReleasedForTrigger", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMaxReleasedHardLimit, "MaxReleasedHardLimit", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fMinActualFrequency, "MinActualFrequency", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fMaxActualFrequency, "MaxActualFrequency", properties);
    for (int index = 0; index < m_iNumTypes; index++)
    {
        const PProperties* section = AUnitFactoryUnitType::GetSubSection("Food", index, properties);
        if (section)
        {
            AUnitFactoryUnitType::GetUnitAttribute(m_aoFoodTypes[index].m_oScreenName, "ScreenName", section);
            AUnitFactoryUnitType::GetUnitAttribute(m_aoFoodTypes[index].m_oCodeName, "CodeName", section);
            AUnitFactoryUnitType::GetUnitAttribute(m_aoFoodTypes[index].m_fDelay, "Delay", section);
            AUnitFactoryUnitType::GetUnitAttribute(m_aoFoodTypes[index].m_iCost, "Cost", section);
            AUnitFactoryUnitType::GetUnitAttribute(m_aoFoodTypes[index].m_fQuality, "Quality", section);
        }
    }
}
