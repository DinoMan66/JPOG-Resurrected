// ADinoInfo: the description of one dinosaur species.
#include "ADinoInfo.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinoInfo)

bool ADinoInfo::BeenInPark() const
{
    return m_bBeenInPark;
}

void ADinoInfo::SetExposed()
{
    m_uiExposed = 1;
}

bool ADinoInfo::IsExposed() const
{
    return m_uiExposed != 0;
}

bool ADinoInfo::IsSelectedSet() const
{
    return m_uiSelectedSet != 0;
}

int ADinoInfo::GetCreationVO() const
{
    return m_iCreationVO;
}

void ADinoInfo::SetCreationVO(int creationVO)
{
    m_iCreationVO = creationVO;
}

int ADinoInfo::GetBatchPopulation() const
{
    return m_cBatchPopulation;
}

ADinoConstants::DinoClass ADinoInfo::GetDinoClass() const
{
    return static_cast<ADinoConstants::DinoClass>(m_uiDinoClass);
}

int ADinoInfo::GetPopulation() const
{
    return m_ucPopulation;
}

const AGeneticMod& ADinoInfo::GetDefaultDNAMod() const
{
    return m_oDefaultDNAMod;
}

AGeneticMod& ADinoInfo::GetDefaultDNAMod()
{
    return m_oDefaultDNAMod;
}

const AGeneticMod& ADinoInfo::GetDNAMod() const
{
    return m_oDNAMod;
}

AGeneticMod& ADinoInfo::GetDNAMod()
{
    return m_oDNAMod;
}

signed char ADinoInfo::GetDNALevel() const
{
    return m_cAmountDNA;
}

int ADinoInfo::GetCRP() const
{
    return m_iCRP;
}

int ADinoInfo::GetAmountDNA() const
{
    return m_cAmountDNA;
}

bool ADinoInfo::IsRequired() const
{
    return m_uiRequired != 0;
}

ADinoConstants::Rarity ADinoInfo::GetRarity() const
{
    return static_cast<ADinoConstants::Rarity>(m_uiRarity);
}

ADinoConstants::Period ADinoInfo::GetPeriod() const
{
    return static_cast<ADinoConstants::Period>(m_uiPeriod);
}

ADinoConstants::DinoWorth ADinoInfo::GetWorth() const
{
    return static_cast<ADinoConstants::DinoWorth>(m_uiRating);
}

const AUnitFactoryUnitType* ADinoInfo::GetUnitTypeInfo() const
{
    return m_pUnitTypeInfo;
}

void ADinoInfo::SetIndex(int index)
{
    m_cIndex = index;
}

void ADinoInfo::IncreasePopulation(int count)
{
    if (!m_bBeenInPark)
    {
        m_bBeenInPark = true;
    }
    m_ucPopulation += count;
}

void ADinoInfo::DecreasePopulation(int count)
{
    m_ucPopulation -= count;
}

float ADinoInfo::GetLifeSpan() const
{
    return GetLifeSpan(m_cAmountDNA);
}

ADinoConstants::DinoClassEatGroup ADinoInfo::GetFoodGroup() const
{
    if (m_uiDinoClass == 3 || m_uiDinoClass == 2)
    {
        return static_cast<ADinoConstants::DinoClassEatGroup>(1);
    }
    return static_cast<ADinoConstants::DinoClassEatGroup>(0);
}

ADinoConstants::DinoClassSizeGroup ADinoInfo::GetSizeGroup() const
{
    if (m_uiDinoClass == 3 || m_uiDinoClass == 1)
    {
        return static_cast<ADinoConstants::DinoClassSizeGroup>(1);
    }
    return static_cast<ADinoConstants::DinoClassSizeGroup>(0);
}

const Toshi::TPCString& ADinoInfo::GetTypeName() const
{
    return m_oTypeName;
}

ADinoConstants& ADinoConstants::operator=(ADinoConstants const&)
{
    return *this;
}

void ADinoInfo::RemoveFromSelectedSet()
{
    if (m_uiSelectedSet == 1)
    {
        m_uiSelectedSet = 0;
        m_uiExposed = 0;
        SetCRP(0);
    }
}

const Toshi::TLString& ADinoInfo::GetScreenName() const
{
    return m_pUnitTypeInfo->m_oScreenName;
}

float ADinoInfo::GetCommonRatingFromWorth() const
{
    float rating = (GetWorth() - 1) / 4.0f;
    return -rating + 1.0f;
}

bool ADinoInfo::CanCreateDino() const
{
    if (m_uiSpecial)
        return false;
    if (m_cAmountDNA < 50)
        return false;
    return true;
}
