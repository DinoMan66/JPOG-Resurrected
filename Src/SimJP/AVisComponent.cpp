// AVisComponent: an attraction that visitors use and pay for.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AVisComponent.h"
#include "AVisData.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "AEnclosureAnalyser.h"
#include "ASoundManager.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "ADefaultState.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FACTORY(AVisComponent)

AAccessorTable* AVisComponent::StaticGetAccessorTable()
{
    return &g_8b6f10;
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

AAccessorTable* AVisComponent::GetAccessorTable()
{
    return &g_8b6f10;
}

void AVisComponent::CanModifyAttractionName(bool& canIncrease, bool& canDecrease)
{
    canIncrease = m_iAttractionName != 3;
    canDecrease = m_iAttractionName != 2;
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
    return static_cast<AVisitorInterface::VisitorAttractionTypes>(GetPrimaryVisitorDrive());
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
        int maxFee = GetVisData()->GetMaxVisitorFee();
        if (maxFee < m_iVisitorFee)
        {
            m_iVisitorFee = maxFee;
        }
    }
    else
    {
        m_iVisitorFee -= GetVisData()->GetVisitorFeeStep();
        int minFee = GetVisData()->GetMinVisitorFee();
        if (minFee > m_iVisitorFee)
        {
            m_iVisitorFee = minFee;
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

// The named properties that the dialogs read and change.
void __stdcall AVisComponent::InitialiseStatic()
{
    g_8b6f10.Initialise(0);
    g_8b6f10.AddAccessor("PerUseCost",
        static_cast<AAccessor::GetFunction>(&AVisComponent::GetPerUseCost));
    g_8b6f10.AddAccessor("PerUseFee",
        static_cast<AAccessor::GetFunction>(&AVisComponent::GetPerUseFee),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisComponent::CanModifyPerUseFee),
        static_cast<AAccessor::SetFunction>(&AVisComponent::ModifyPerUseFee));
    g_8b6f10.AddAccessor("VisCapacity",
        static_cast<AAccessor::GetFunction>(&AVisComponent::GetVisitorCapacity));
    g_8b6f10.AddAccessor("VisPopulation",
        static_cast<AAccessor::GetFunction>(&AVisComponent::GetVisitorPopulation));
    g_8b6f10.AddAccessor("AttractionName",
        static_cast<AAccessor::GetFunction>(&AVisComponent::GetAttractionName),
        0,
        static_cast<AAccessor::CanModifyFunction>(&AVisComponent::CanModifyAttractionName),
        static_cast<AAccessor::SetFunction>(&AVisComponent::ModifyAttractionName));
    g_8b6f10.AddAccessor("View",
        0,
        0,
        0,
        static_cast<AAccessor::SetFunction>(&AVisComponent::EnterCamera));
}

void AVisComponent::CanModifyPerUseFee(bool& canDecrease, bool& canIncrease)
{
    canDecrease = m_iVisitorFee > GetVisData()->GetMinVisitorFee();
    canIncrease = m_iVisitorFee < GetVisData()->GetMaxVisitorFee();
}

void AVisComponent::ModifyAttractionName(const PPropertyValue& value)
{
    if (value.GetInteger() >= 0)
    {
        if (m_iAttractionName == 3)
        {
            m_iAttractionName = 0;
        }
        else
        {
            m_iAttractionName++;
        }
    }
    else
    {
        if (m_iAttractionName == 0)
        {
            m_iAttractionName = 3;
        }
        else
        {
            m_iAttractionName--;
        }
    }
    AHQualities* qualities = const_cast<AHQualities*>(GetDinoHabitatQualities());
    if (qualities)
    {
        qualities->SetSpecialisedQuality(m_iAttractionName);
    }
}

void AVisComponent::EnterCamera(const PPropertyValue& value)
{
    ASoundManager::GetInstance()->PlayVoice(static_cast<ASoundManager::VOICE>(7), static_cast<ASoundManager::VOICETYPE>(6));
    ARootStateController* controller = g_oTheApp.GetRootTask()->GetRootStateController();
    ABuildingCamState* state = new ABuildingCamState(m_pOwner->GetUnit());
    controller->ReturnToState(ADefaultState::m_sClass);
    controller->GetCurrentGameState().TransferControl(state);
}
