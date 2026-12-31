// AHatcheryComponent: the dinosaur types and what the dialog may change.
#include "AHatcheryComponent.h"
#include "TMath.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AParkManager.h"
#include "AUnitBuilding.h"
#include "PPropertyValue.h"
#include "TMath.h"
#include "ASaveData.h"
#include "ADinoInfo.h"
#include "AUnitManager.h"

void AHatcheryComponent::RefreshDinoType()
{
    if (m_iCurrentDinoType != -1)
    {
        const ADinoInfo* dinoInfo = GetCurrentDinoInfo();
        if (dinoInfo->IsSpecial() || dinoInfo->GetDNALevel() < 50)
        {
            m_iCurrentDinoType = -1;
        }
    }
    if (m_iCurrentDinoType == -1)
    {
        m_iCurrentDinoType = GetNextDinoType(m_iCurrentDinoType);
        if (!m_bDinoTypeRefreshed && m_iCurrentDinoType == -1)
        {
            // the first time, any class that has a valid type will do
            int dinoClass = m_eCurrentDinoClass;
            for (m_eCurrentDinoClass = 0; m_eCurrentDinoClass < 4; m_eCurrentDinoClass++)
            {
                ResetDinoSettings();
                if (m_iCurrentDinoType != -1)
                {
                    return;
                }
            }
            m_eCurrentDinoClass = dinoClass;
        }
    }
    m_bDinoTypeRefreshed = true;
}

void AHatcheryComponent::CanModifyCurrentDinoClass(bool& canDecrease, bool& canIncrease)
{
    if (m_bDinoPopControlEnabled || !m_bProductionEnabled || m_iBatchLeft > 0 || m_iNumberDemanded != 0)
    {
        canDecrease = false;
        canIncrease = false;
    }
    else
    {
        canDecrease = m_eCurrentDinoClass > 0;
        canIncrease = m_eCurrentDinoClass < 3;
    }
}

void AHatcheryComponent::CanModifyCurrentDinoType(bool& canDecrease, bool& canIncrease)
{
    if (m_bDinoPopControlEnabled || !m_bProductionEnabled || m_iBatchLeft > 0 || m_iNumberDemanded != 0)
    {
        canDecrease = false;
        canIncrease = false;
    }
    else
    {
        canDecrease = GetPreviousDinoType(m_iCurrentDinoType) != m_iCurrentDinoType;
        canIncrease = GetNextDinoType(m_iCurrentDinoType) != m_iCurrentDinoType;
    }
}

void AHatcheryComponent::ModifyCurrentDinoType(const PPropertyValue& value)
{
    int type = m_iCurrentDinoType;
    if (value.GetInteger() >= 0)
    {
        m_iCurrentDinoType = GetNextDinoType(m_iCurrentDinoType);
    }
    else
    {
        m_iCurrentDinoType = GetPreviousDinoType(m_iCurrentDinoType);
    }
    if (type != m_iCurrentDinoType)
    {
        ResetDinoSettings();
    }
}

void AHatcheryComponent::CanModifyCurrentDinoNumber(bool& canDecrease, bool& canIncrease)
{
    if (m_bDinoPopControlEnabled || !m_bProductionEnabled || !IsValidDinoType(m_iCurrentDinoType))
    {
        canDecrease = false;
        canIncrease = false;
    }
    else
    {
        canDecrease = m_iNumberDemanded != 0;
        canIncrease = m_iNumberDemanded != 5;
    }
}

// -1 stands for an endless production
void AHatcheryComponent::ModifyCurrentDinoNumber(const PPropertyValue& value)
{
    if (static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->IsDamagedStopWorking())
    {
        ChangeNumberDemanded(0, true, true);
        ResetDinoSettings();
        AUnitBuilding::TriggerDamagedStopWorkingPopup();
        return;
    }
    int number = m_iNumberDemanded;
    if (value.GetInteger() >= 0)
    {
        if (m_iNumberDemanded >= 0 && m_iNumberDemanded < 5)
        {
            ChangeNumberDemanded(m_iNumberDemanded + 1, true, true);
        }
        if (number == 0)
        {
            ResetDinoTime(true);
        }
    }
    else
    {
        if (m_iNumberDemanded > 0)
        {
            ChangeNumberDemanded(m_iNumberDemanded - 1, true, true);
        }
        else if (m_iNumberDemanded == -1)
        {
            ChangeNumberDemanded(5, true, true);
        }
        if (number == 1)
        {
            ResetDinoTime(true);
        }
    }
}

int AHatcheryComponent::GetNextDinoType(int type) const
{
    int numTypes = AParkManager::GetDNAManager()->GetDinoList()->GetNumDinoTypes();
    for (int next = type + 1; next < numTypes; next++)
    {
        if (IsValidDinoType(next))
        {
            return next;
        }
    }
    return type;
}

int AHatcheryComponent::GetPreviousDinoType(int type) const
{
    for (int previous = type - 1; previous >= 0; previous--)
    {
        if (IsValidDinoType(previous))
        {
            return previous;
        }
    }
    return type;
}

// A type can be bred with half of its DNA; the population control ignores the chosen class
bool AHatcheryComponent::IsValidDinoType(int type) const
{
    const ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    int numTypes = dinoList->GetNumDinoTypes();
    if (type < 0 || type >= numTypes)
    {
        return false;
    }
    const ADinoInfo* dinoInfo = dinoList->GetDinoInfo(type);
    if (!m_bDinoPopControlEnabled && dinoInfo->GetDinoClass() != m_eCurrentDinoClass)
    {
        return false;
    }
    return !dinoInfo->IsSpecial() && dinoInfo->GetDNALevel() >= 50;
}

bool AHatcheryComponent::IsValidCurrentDinoType() const
{
    return IsValidDinoType(m_iCurrentDinoType);
}

void AHatcheryComponent::ResetDinoSettings()
{
    if (!IsValidDinoType(m_iCurrentDinoType))
    {
        m_iCurrentDinoType = GetNextDinoType(-1);
    }
    RefundDinoCost(m_iDinoCostPaid);
    m_iDinoCostPaid = 0;
    m_fNextReleaseTime = Toshi::TMath::MAXFLOAT;
    m_iNumberDemanded = 0;
    m_fCostHitTime = 0.0f;
    m_iDinoCostTotal = 0;
    m_iBatchLeft = 0;
    ResetDinoTime(false);
}

int AHatcheryComponent::NumPopControlDinosRequired(int type)
{
    int required = m_aiPopControlledTypes[type] - m_aDinoPopLists[type].Count();
    return Toshi::TMath::Max(0, required);
}

void AHatcheryComponent::SetCurrentDinoNumber(const PPropertyValue& value)
{
    if (!static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->IsDamagedStopWorking())
    {
        if (m_bDinoPopControlEnabled || !m_bProductionEnabled || !IsValidDinoType(m_iCurrentDinoType))
        {
            return;
        }
        int oldNumber = m_iNumberDemanded;
        int number;
        if (value.IsType(PPropertyValue::TYPE_FLOAT))
        {
            number = Toshi::TMath::CeilToInt(value.GetFloat());
        }
        else
        {
            number = value.GetInteger();
        }
        if (number != oldNumber && number >= 0 && number <= 5)
        {
            ChangeNumberDemanded(number, true, true);
            if (oldNumber == 0 || number == 0)
            {
                ResetDinoTime(true);
            }
        }
        return;
    }
    ChangeNumberDemanded(0, true, true);
    ResetDinoSettings();
    AUnitBuilding::TriggerDamagedStopWorkingPopup();
}

bool AHatcheryComponent::Serialise(ASaveData& data)
{
    data.PutValue("CurrentDinoClass", m_eCurrentDinoClass);
    data.PutValue("CurrentDinoType", m_iCurrentDinoType);
    data.PutValue("NumberDemanded", m_iNumberDemanded);
    data.PutValue("NotifyMode", static_cast<int>(m_eNotifyMode));
    data.PutValue("NextReleaseTime", m_fNextReleaseTime);
    data.PutValue("LastAuxPlayTime", m_fLastAuxPlayTime);
    data.PutValue("DinoCostPaid", m_iDinoCostPaid);
    data.PutValue("DinoCostTotal", m_iDinoCostTotal);
    data.PutValue("CostHitTime", m_fCostHitTime);
    data.PutValue("BatchLeft", m_iBatchLeft);
    data.PutValue("BatchTime", m_fBatchTime);
    data.PutValue("GrowTime", m_fGrowTime);
    data.PutValue("IncubationMult", m_fIncubationMult);
    data.PutValue("EnableDinoProduction", m_bProductionEnabled);
    data.PutValue("DinoPopControlEnabled", m_bDinoPopControlEnabled);
    data.PutValue("NumDinoTypes", m_iNumDinoTypes);
    ADNAManager* dnaManager = AParkManager::GetDNAManager();
    data.StartSubSection("DinoPopControl");
    for (int i = 0; i < m_iNumDinoTypes; i++)
    {
        data.PutValue("DinoName", dnaManager->GetDinoList()->GetDinoInfo(i)->GetTypeName());
        data.PutValue("Count", m_aiPopControlledTypes[i]);
    }
    data.EndSubSection("DinoPopControl");
    if (m_bDinoPopControlEnabled)
    {
        data.StartSubSection("CurrDinoPopList");
        AUnitManager* unitManager = AUnitManager::GetUnitManager();
        for (int type = 0; type < m_iNumDinoTypes; type++)
        {
            data.PutValue("DinoName", dnaManager->GetDinoList()->GetDinoInfo(type)->GetTypeName());
            data.PutValue("Count", m_aDinoPopLists[type].Count());
            for (int dino = 0; dino < m_aDinoPopLists[type].Count(); dino++)
            {
                unitManager->SerialiseUnitProxy(data, m_aDinoPopLists[type][dino]);
            }
        }
        data.EndSubSection("CurrDinoPopList");
    }
    return true;
}
