// AVisComponent: an attraction that visitors use and pay for.
#include "AVisComponent.h"
#include "AVisData.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AVisComponent)

AAccessorTable* AVisComponent::StaticGetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b6f10);
}

AUnitBuilding* AVisComponent::GetOwnerBuilding() const
{
    return static_cast<AUnitBuilding*>(m_pOwner->m_pUnit);
}

const Toshi::TClass* AVisComponent::GetStaticDataClass()
{
    return reinterpret_cast<const Toshi::TClass*>(g_8b6ea0);
}

int AVisComponent::GetAttractionNameIndex()
{
    return m_iAttractionName;
}

AEnclosureAnalyser* AVisComponent::GetEnclosureAnalyser()
{
    return 0;
}

const AVisData* AVisComponent::GetVisData() const
{
    return reinterpret_cast<const AVisData*>(GetUnitStaticData());
}

AVisData* AVisComponent::GetVisData()
{
    return reinterpret_cast<AVisData*>(GetUnitStaticData());
}

int AVisComponent::GetVisitorFee() const
{
    return m_iVisitorFee;
}

AAccessorTable* AVisComponent::GetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b6f10);
}

void AVisComponent::CanModifyAttractionName(bool& canIncrease, bool& canDecrease)
{
    canIncrease = m_iAttractionName != 3;
    canDecrease = m_iAttractionName != 2;
}

ACommonBuildingComponent* AVisComponent::GetCommonBuildingComponent()
{
    return const_cast<ACommonBuildingComponent*>(GetOwnerBuilding()->GetCommonBuildingComponent());
}

int AVisComponent::GetCapacity() const
{
    return m_iCapacity;
}

int AVisComponent::GetPopulation() const
{
    return m_iPopulation;
}

AVisitorInterface::VisitorAttractionTypes AVisComponent::GetVisitorAttractionType(int index)
{
    return vf34();
}

int AVisComponent::GetNumAttractionTypes() const
{
    return 1;
}

bool AVisComponent::DoAcceptVisitor(AVisitorInterface& visitor)
{
    return true;
}

const AHQualities* AVisComponent::GetDinoHabitatQualities() const
{
    return 0;
}

float AVisComponent::GetServiceQuality() const
{
    return GetVisData()->GetBaseQuality();
}

int AVisComponent::GetBaseExpectedFee() const
{
    return GetVisData()->GetExpectedVisitorFee();
}

bool AVisComponent::DoesSatisfyPrimaryDrive() const
{
    return true;
}

void AVisComponent::GetAttractionName(PPropertyValue& value)
{
    value = GetVisData()->GetAttractionName(m_iAttractionName);
}

void AVisComponent::GetVisitorPopulation(PPropertyValue& value)
{
    value = m_iPopulation;
}

void AVisComponent::GetVisitorCapacity(PPropertyValue& value)
{
    value = m_iCapacity;
}

void AVisComponent::GetPerUseFee(PPropertyValue& value)
{
    value = m_iVisitorFee;
}

void AVisComponent::GetPerUseCost(PPropertyValue& value)
{
    value = m_iVisitorCost;
}

void AVisComponent::ModifyPerUseFee(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0)
    {
        m_iVisitorFee += GetVisData()->GetVisitorFeeStep();
        if (GetVisData()->GetMaxVisitorFee() < m_iVisitorFee)
        {
            m_iVisitorFee = GetVisData()->GetMaxVisitorFee();
        }
    }
    else
    {
        m_iVisitorFee -= GetVisData()->GetVisitorFeeStep();
        if (GetVisData()->GetMinVisitorFee() > m_iVisitorFee)
        {
            m_iVisitorFee = GetVisData()->GetMinVisitorFee();
        }
    }
}

float AVisComponent::GetVisitorNeedManual() const
{
    return 0.0f;
}

AVisComponent::~AVisComponent()
{
}
