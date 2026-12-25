// AHatcheryComponent: the hatchery that produces dinosaurs.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AHatcheryComponent.h"
#include "PPropertyValue.h"
#include "ADinoInfo.h"
#include "APlayerInfo.h"

extern APlayerInfo* g_85004c;
#include "TNewDelete.h"
#include "AParkManager.h"
#include "ADNAManager.h"
#include "ADinoList.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AHatcheryComponent)

int AHatcheryComponent::GetMaxDinoTypes() const
{
    return g_850064->m_iNumDinoTypes;
}

const ADinoInfo* AHatcheryComponent::GetCurrentDinoInfo() const
{
    const ADinoInfo* dinoInfo = g_850064->m_aDinoInfo;
    if (m_iCurrentDinoType == -1)
    {
        return 0;
    }
    return &dinoInfo[m_iCurrentDinoType];
}

void AHatcheryComponent::DinoCostHit()
{
}

void AHatcheryComponent::CancelDinoProductionRebate()
{
}

void AHatcheryComponent::SetPopControlledType(int type, int value)
{
    m_aiPopControlledTypes[type] = value;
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

AAccessorTable* AHatcheryComponent::GetAccessorTable()
{
    return &g_8b6b90;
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

void AHatcheryComponent::ModifyCurrentDinoClass(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0)
    {
        if (m_eCurrentDinoClass < 3)
            m_eCurrentDinoClass++;
    }
    else if (m_eCurrentDinoClass > 0)
    {
        m_eCurrentDinoClass--;
    }
    ResetDinoSettings();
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
    ResetDinoSettings();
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

// The named properties that the dialogs read and change.
void __stdcall AHatcheryComponent::InitialiseStatic()
{
    g_8b6b90.Initialise(0);
    g_8b6b90.AddAccessor("Category",
        static_cast<AAccessor::GetFunction>(&AHatcheryComponent::GetCurrentDinoClass),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AHatcheryComponent::CanModifyCurrentDinoClass),
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::ModifyCurrentDinoClass));
    g_8b6b90.AddAccessor("Species",
        static_cast<AAccessor::GetFunction>(static_cast<void (AHatcheryComponent::*)(PPropertyValue&)>(&AHatcheryComponent::GetCurrentDinoType)),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AHatcheryComponent::CanModifyCurrentDinoType),
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::ModifyCurrentDinoType));
    g_8b6b90.AddAccessor("Number",
        static_cast<AAccessor::GetFunction>(&AHatcheryComponent::GetCurrentDinoNumber),
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::SetCurrentDinoNumber),
        static_cast<AAccessor::CanModifyFunction>(&AHatcheryComponent::CanModifyCurrentDinoNumber),
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::ModifyCurrentDinoNumber));
    g_8b6b90.AddAccessor("NotifyMode",
        static_cast<AAccessor::GetFunction>(&AHatcheryComponent::GetNotifyMode),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AHatcheryComponent::CanModifyNotifyMode),
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::ModifyNotifyMode));
    g_8b6b90.AddAccessor("Progress",
        static_cast<AAccessor::GetFunction>(static_cast<void (AHatcheryComponent::*)(PPropertyValue&)>(&AHatcheryComponent::GetProgress)));
    g_8b6b90.AddAccessor("Activate",
        static_cast<AAccessor::GetFunction>(&AHatcheryComponent::GetActivateToggle),
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::SetActivateToggle),
        static_cast<AAccessor::CanModifyFunction>(&AHatcheryComponent::CanModifyActivateToggle));
    g_8b6b90.AddAccessor(new AUpgradeAccessor("JPIGrowthAccelerator",
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::SetGrowthAccelerator)));
    g_8b6b90.AddAccessor(new AUpgradeAccessor("HatcheryLethalGene",
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::SetLethalGene)));
    g_8b6b90.AddAccessor(new AUpgradeAccessor("HatcheryVaccination",
        static_cast<AAccessor::SetFunction>(&AHatcheryComponent::SetVaccinationUpgrade)));
    g_8b6b90.AddAccessor(new AUpgradeAccessor("JPISuperSequencer",
        0));
}

bool AHatcheryComponent::TimsIsValidDinoType(int type) const
{
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    int numTypes = dinoList->GetNumDinoTypes();
    if (type < 0 || type >= numTypes)
    {
        return false;
    }
    // ordinary species with at least half their DNA can be hatched
    const ADinoInfo* info = dinoList->GetDinoInfo(type);
    if (info->IsSpecial())
    {
        return false;
    }
    return info->GetDNALevel() >= 50 ? true : false;
}

// The hatchery's interior paths: "spawn" is path code 0, "auxend" is 1
int AHatcheryComponent::GetPathCodeForName(const Toshi::TPCString& name)
{
    int code = 0;
    if (name->CompareNoCase("spawn", -1) == 0)
    {
        code = 0;
    }
    else if (name->CompareNoCase("auxend", -1) == 0)
    {
        code = 1;
    }
    return code;
}
