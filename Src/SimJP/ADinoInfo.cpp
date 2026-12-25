// ADinoInfo: the description of one dinosaur species.
#include "ADinoInfo.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AAnimationSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinoInfo)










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

ADinoConstants::DinoClassSizeGroup ADinoInfo::GetSizeGroup() const
{
    if (m_uiDinoClass == 3 || m_uiDinoClass == 1)
    {
        return static_cast<ADinoConstants::DinoClassSizeGroup>(1);
    }
    return static_cast<ADinoConstants::DinoClassSizeGroup>(0);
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
    }
    m_uiExposed = 0;
    SetCRP(0);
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
    return m_uiSpecial ? false : m_cAmountDNA >= 50 ? true : false;
}

void ADinoInfo::UnloadModel()
{
    if (m_unk3C != 0)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->UnloadModel(m_unk3C);
        m_unk3C = 0;
    }
}
