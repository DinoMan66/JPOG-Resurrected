// AHatcheryComponent: the hatchery that produces dinosaurs.
#include "AHatcheryComponent.h"
#include "PPropertyValue.h"
#include "ADinoInfo.h"
#include "APlayerInfo.h"

extern APlayerInfo* g_85004c;
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AHatcheryComponent)

int AHatcheryComponent::GetMaxDinoTypes() const
{
    return g_850064->m_iNumDinoTypes;
}

const ADinoInfo* AHatcheryComponent::GetCurrentDinoInfo() const
{
    if (m_iCurrentDinoType == -1)
    {
        return 0;
    }
    return &g_850064->m_aDinoInfo[m_iCurrentDinoType];
}

void AHatcheryComponent::DinoCostHit()
{
}

void AHatcheryComponent::CancelDinoProductionRebate()
{
}

void AHatcheryComponent::SetPopControlledType(int type, int value)
{
    m_piPopControlledTypes[type] = value;
}

void AHatcheryComponent::SetIncubationMult(float mult)
{
    m_fIncubationMult = mult;
}

void AHatcheryComponent::SetLethalGene(const PPropertyValue& value)
{
}

void AHatcheryComponent::CanModifyActivateToggle(bool& visible, bool& enabled)
{
    visible = enabled = m_bProductionEnabled;
}

bool AHatcheryComponent::IsPathExitUnlocked(const AUnit& unit, int path)
{
    return true;
}

bool AHatcheryComponent::IsDinoProductionEnabled() const
{
    return m_bProductionEnabled;
}

AAccessorTable* AHatcheryComponent::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b6b90);
}

bool AHatcheryComponent::GetGrowthAcceleratorActive()
{
    return m_bGrowthAccelerator;
}

int AHatcheryComponent::GetNumberDemanded() const
{
    return m_iNumberDemanded;
}

int AHatcheryComponent::GetCurrentDinoType() const
{
    return m_iCurrentDinoType;
}

void AHatcheryComponent::GetNotifyMode(PPropertyValue& value)
{
    value = m_eNotifyMode;
}

void AHatcheryComponent::GetCurrentDinoNumber(PPropertyValue& value)
{
    value = m_iNumberDemanded;
}

void AHatcheryComponent::GetCurrentDinoClass(PPropertyValue& value)
{
    value = m_eCurrentDinoClass;
}

void AHatcheryComponent::GetCurrentDinoType(PPropertyValue& value)
{
    const ADinoInfo* info = GetCurrentDinoInfo();
    if (info != 0)
    {
        value = info->GetScreenName();
    }
    else
    {
        value = Toshi::TLString();
    }
}

void AHatcheryComponent::ModifyCurrentDinoClass(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0)
    {
        if (m_eCurrentDinoClass < 3)
        {
            m_eCurrentDinoClass++;
            ResetDinoSettings();
        }
    }
    else if (m_eCurrentDinoClass > 0)
    {
        m_eCurrentDinoClass--;
        ResetDinoSettings();
    }
}

void AHatcheryComponent::GetActivateToggle(PPropertyValue& value)
{
    bool active;
    if (m_bDinoPopControlEnabled)
    {
        active = true;
    }
    else if (!m_bProductionEnabled)
    {
        active = false;
    }
    else
    {
        active = m_iNumberDemanded > 0;
    }
    value.SetBoolean(active);
}

void AHatcheryComponent::SetActivateToggle(const PPropertyValue& value)
{
    if (m_bProductionEnabled && !m_bDinoPopControlEnabled)
    {
        if (value.GetBoolean())
        {
            ChangeNumberDemanded(1, true, true);
        }
        else
        {
            ChangeNumberDemanded(0, true, true);
        }
        ResetDinoTime(true);
    }
}

void AHatcheryComponent::SetVaccinationUpgrade(const PPropertyValue& value)
{
    m_bVaccinationUpgrade = value.GetBoolean();
}

void AHatcheryComponent::GetProgress(PPropertyValue& value)
{
    value = GetProgress();
}

void AHatcheryComponent::ModifyNotifyMode(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0)
    {
        m_eNotifyMode = 1;
    }
    else
    {
        m_eNotifyMode = 0;
    }
}

void AHatcheryComponent::SetDinoPopControlEnabled(bool enabled)
{
    m_bDinoPopControlEnabled = enabled;
    if (enabled)
        m_eNotifyMode = 0;
    else
        ResetDinoPopLists();
}

void AHatcheryComponent::SetDinoProductionEnabled(bool enabled)
{
    m_bProductionEnabled = enabled;
    if (!enabled)
        ResetDinoSettings();
}

void AHatcheryComponent::RefundDinoCost(int cost)
{
    g_85004c->HaveCost(-cost, static_cast<APlayerInfo::MoneyType>(6));
}
