// ADinoInfo: the private copy constructor and assignment. Neither copies the unit type, the population or the creation
// voice over; the copy gets fresh DNA modifications and the assignment takes over only the current one.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADinoInfo.h"

ADinoInfo::ADinoInfo(const ADinoInfo& other)
    : Toshi::TObject(other),
      m_oTypeName(other.m_oTypeName)
{
    m_uiRarity = other.m_uiRarity;
    m_uiPeriod = other.m_uiPeriod;
    m_uiRating = other.m_uiRating;
    m_uiRequired = other.m_uiRequired;
    m_uiChanceLocation0 = other.m_uiChanceLocation0;
    m_uiChanceLocation1 = other.m_uiChanceLocation1;
    m_uiChanceLocation2 = other.m_uiChanceLocation2;
    m_uiDinoClass = other.m_uiDinoClass;
    m_uiSpecial = other.m_uiSpecial;
    m_uiSelectedSet = other.m_uiSelectedSet;
    m_uiExposed = other.m_uiExposed;
    m_iCRP = other.m_iCRP;
    m_cAmountDNA = other.m_cAmountDNA;
    m_unk1C = other.m_unk1C;
    m_cIndex = other.m_cIndex;
    m_unk22 = other.m_unk22;
    m_cBatchPopulation = other.m_cBatchPopulation;
    m_bBeenInPark = other.m_bBeenInPark;
    m_unk3C = other.m_unk3C;
}

ADinoInfo& ADinoInfo::operator=(const ADinoInfo& other)
{
    m_oTypeName = other.m_oTypeName;
    m_uiRarity = other.m_uiRarity;
    m_uiPeriod = other.m_uiPeriod;
    m_uiRating = other.m_uiRating;
    m_uiRequired = other.m_uiRequired;
    m_uiSelectedSet = other.m_uiSelectedSet;
    m_uiExposed = other.m_uiExposed;
    m_uiChanceLocation0 = other.m_uiChanceLocation0;
    m_uiChanceLocation1 = other.m_uiChanceLocation1;
    m_uiChanceLocation2 = other.m_uiChanceLocation2;
    m_uiDinoClass = other.m_uiDinoClass;
    m_uiSpecial = other.m_uiSpecial;
    m_oDNAMod = other.m_oDNAMod;
    m_iCRP = other.m_iCRP;
    m_cAmountDNA = other.m_cAmountDNA;
    m_unk1C = other.m_unk1C;
    m_cIndex = other.m_cIndex;
    m_unk22 = other.m_unk22;
    m_cBatchPopulation = other.m_cBatchPopulation;
    m_bBeenInPark = other.m_bBeenInPark;
    m_unk3C = other.m_unk3C;
    return *this;
}
