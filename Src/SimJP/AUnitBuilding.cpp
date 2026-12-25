// AUnitBuilding: a building placed in the park.
#include "AAccessorTable.h"
#include "ADebugProfile.h"
#include "AParkEntranceComponent.h"
#include "AUnitComponent.h"
#include "AUnitFactoryUnitType.h"
#include "ABuildingExit.h"
#include "ARandVector.h"
#include "ABaseAccessor.h"
#include "AUnitBuilding.h"
#include "ABuildingAnimation.h"
#include "AUnitManager.h"
#include "AStructureSummaryDialog.h"
#include "AGUISystem.h"
#include "AModalDialogState.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "TNewDelete.h"
#include "AVisComponent.h"
#include "ACommonBuildingComponent.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AUnitBuilding)

void AUnitBuilding::DenitialiseUnitSpecific()
{
}

void AUnitBuilding::InitialiseUnitSpecific()
{
}



AAccessorTable* AUnitBuilding::GetAccessorTable()
{
    return &ms_oAccessorTable;
}







void AUnitBuilding::UnAssignStaff(AUnitStaff* staff)
{
}

void AUnitBuilding::AssignStaff(AUnitStaff* staff)
{
}

void AUnitBuilding::SatisfiedDrive(unsigned char& drive)
{
}

float AUnitBuilding::RespondToDrive(AUnit& unit, unsigned char& drive)
{
    return 0.0f;
}



bool AUnitBuilding::IsSerialiseable()
{
    return true;
}

void AUnitBuilding::DeserialiseSteeringObject(ASaveData& saveData)
{
}

void AUnitBuilding::SerialiseSteeringObject(ASaveData& saveData)
{
}

AUnitBuilding* AUnitBuilding::GetLinkedBuilding()
{
    return static_cast<AUnitBuilding*>(m_oLinkedBuilding.Get() == 0 ? 0 : m_oLinkedBuilding.Get()->GetUnit());
}

void AUnitBuilding::SetLightingNode(Toshi::TLightingNode* node)
{
    SetLightingNodeAux(node);
    AUnitBuilding* linked = GetLinkedBuilding();
    if (linked != 0)
    {
        linked->SetLightingNodeAux(node);
    }
}

AKinematicsObstructionArray* AUnitBuilding::GetKinematicsObstructionArray()
{
    return 0;
}

unsigned int AUnitBuilding::GetUnitCountIdentifier()
{
    return m_uiUnitCountIdentifier;
}

void AUnitBuilding::SetUnitCountIdentifier(unsigned int identifier)
{
    m_uiUnitCountIdentifier = identifier;
}

bool AUnitBuilding::DoesHaveUnitCountIdentifier()
{
    return true;
}

void AUnitBuilding::GetSceneGraphType(bool& isAnimated, int& type)
{
    isAnimated = false;
    type = 0;
}

void AUnitBuilding::OnDamagedStopWorkingStateChanged(bool damaged)
{
}

void AUnitBuilding::PostBuildingClearRegion(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2)
{
}

bool __stdcall AUnitBuilding::MatchIsNotBuilding(AUnit* unit)
{
    return !unit->IsBuilding();
}

bool __stdcall AUnitBuilding::MatchIsBuilding(AUnit* unit)
{
    if ((unit->GetUnitFlags() & AUnit::UNITFLAG_BUILDING) != 0)
    {
        return true;
    }
    return false;
}

ABuildingAnimation& AUnitBuilding::GetBuildingAnimation(int index)
{
    return *m_ppBuildingAnimations[index];
}

bool AUnitBuilding::IsUnitDead() const
{
    return false;
}

bool AUnitBuilding::AreVisitorsAllowed()
{
    return m_bVisitorsAllowed;
}

bool AUnitBuilding::IsForcedClosed()
{
    return (m_ucOverrideFlags & 0x7) != 0;
}

bool AUnitBuilding::IsOverrideFlagSet(OverrideStatus status)
{
    return (m_ucOverrideFlags & status) != 0;
}

unsigned char AUnitBuilding::GetOverrideFlags()
{
    return m_ucOverrideFlags;
}

bool AUnitBuilding::IsBuildingClosed()
{
    return m_bClosed;
}

void AUnitBuilding::VisitorRejectsBuilding(AVisitorInterface& visitor, AVisComponent* component)
{
    visitor.VisitorRejectsBuildingAttraction(*component);
}

AInteriorNetwork& AUnitBuilding::GetInteriorNetworkForIndex(int index)
{
    return m_pInteriorNetworks[index];
}

ARoadPoint* AUnitBuilding::GetFirstRoadPoint() const
{
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        if (m_pBuildingExits[i].GetRoadPoint())
        {
            return m_pBuildingExits[i].GetRoadPoint();
        }
    }
    return 0;
}

bool AUnitBuilding::IsConnectedToRoad() const
{
    return GetFirstRoadPoint() != 0;
}

ABuildingExit* AUnitBuilding::GetBuildingExitForIndex(int index)
{
    return &m_pBuildingExits[index];
}

bool AUnitBuilding::IsOrderAllowed_StructureSummary()
{
    return true;
}

void AUnitBuilding::SetFacing(const Toshi::TVector3& facing)
{
}

void AUnitBuilding::SetPosition(const Toshi::TVector3& position)
{
}

bool AUnitBuilding::SetBuildingClosed(bool closed)
{
    bool result = true;
    if (!closed && (m_ucOverrideFlags & 7))
    {
        m_bClosed = true;
        result = false;
    }
    else
    {
        m_bClosed = closed;
    }
    return result;
}

void AUnitBuilding::ClearOverrideFlag(OverrideStatus status)
{
    unsigned char wasClosed = m_ucOverrideFlags & 7;
    m_ucOverrideFlags &= ~status;
    if (wasClosed && !(m_ucOverrideFlags & 7))
        SetBuildingClosed(false);
}

void AUnitBuilding::SetOverrideFlag(OverrideStatus status)
{
    m_ucOverrideFlags |= status;
    if (m_ucOverrideFlags & 7)
        SetBuildingClosed(true);
}

const ACommonBuildingComponent* AUnitBuilding::GetCommonBuildingComponent() const
{
    return (const ACommonBuildingComponent*)GetComponent(0);
}

bool AUnitBuilding::IsPerfectHealth()
{
    ACommonBuildingComponent* component = (ACommonBuildingComponent*)static_cast<const AUnitBuilding*>(this)->GetComponent(0);
    return component->GetHealth() >= component->GetMaxHealth();
}

float AUnitBuilding::GetHealthRatio()
{
    ACommonBuildingComponent* component = (ACommonBuildingComponent*)static_cast<const AUnitBuilding*>(this)->GetComponent(0);
    int health = component->GetHealth();
    float ratio = static_cast<float>(health) / static_cast<float>(component->GetMaxHealth());
    return ratio;
}

// The named properties that the dialogs read and change.
void __stdcall AUnitBuilding::InitialiseStatic()
{
    ms_oAccessorTable.Initialise(&AUnit::ms_oAccessorTable);
    ms_oAccessorTable.AddAccessor("AestheticActive",
        static_cast<AAccessor::GetFunction>(&AUnitBuilding::GetAestheticEffectActive),
        static_cast<AAccessor::SetFunction>(&AUnitBuilding::SetAestheticEffectActive));
    ms_oAccessorTable.AddAccessor("AestheticMonthlyCost",
        static_cast<AAccessor::GetFunction>(&AUnitBuilding::GetAestheticEffectMonthlyCost));
    ms_oAccessorTable.AddAccessor("JumpToLinkedBuilding",
        0,
        0,
        0,
        static_cast<AAccessor::SetFunction>(&AUnitBuilding::JumpToLinkedBuilding));
    ms_oAccessorTable.AddAccessor("Heading",
        static_cast<AAccessor::GetFunction>(&AUnitBuilding::GetBuildingHeading));
    StaticGetOrders();
    f4e3530();
}

bool AUnitBuilding::OnCreate()
{
    bool result = AVisibleUnit::OnCreate();
    m_pAnimatableObject->SetAutoMovementBlending(false);
    return result;
}

bool AUnitBuilding::LoadUnitVariables()
{
    return AUnit::LoadUnitVariables();
}

ABuildingExit* AUnitBuilding::GetBuildingExitForRoad(const ARoadPoint& road)
{
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        if (&road == m_pBuildingExits[i].GetRoadPoint())
        {
            return &m_pBuildingExits[i];
        }
    }
    return 0;
}

void __stdcall AUnitBuilding::LinkBuildings(AUnitBuilding& a, AUnitBuilding& b)
{
    a.LinkBuilding(b);
    b.LinkBuilding(a);
}

bool AUnitBuilding::HasPostCreatedGameState()
{
    AUnitComponent* component = GetComponent(AVisComponent::m_sClass);
    if (component != 0)
    {
        return component->HasPostCreatedGameState();
    }
    return false;
}

void AUnitBuilding::SwitchToPostCreatedGameState()
{
    GetComponent(AVisComponent::m_sClass)->RunPostCreatedGameState();
}

void AUnitBuilding::InitialiseUnit(const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    InitialiseBuilding(position, ConvertVectorToFacing(direction));
    AUnitManager::GetUnitManager()->m_oUnitHash.UnitHash(*this, IsHashException());
}

// The eight facings: the four axes, then the four diagonals
const Toshi::TVector3& AUnitBuilding::ConvertFacingToVector(FacingDirection facing)
{
    switch (facing)
    {
    case 0:
        return Toshi::TVector3::VEC_NEGZ;
    case 1:
        return Toshi::TVector3::VEC_POSX;
    case 2:
        return Toshi::TVector3::VEC_POSZ;
    case 3:
        return Toshi::TVector3::VEC_NEGX;
    case 4:
        return Toshi::TVector3::VEC_POSXPOSZ;
    case 5:
        return Toshi::TVector3::VEC_POSXNEGZ;
    case 6:
        return Toshi::TVector3::VEC_NEGXPOSZ;
    case 7:
        return Toshi::TVector3::VEC_NEGXNEGZ;
    }
    return Toshi::TVector3::VEC_ZERO;
}

int AUnitBuilding::GetBuildingAnimIndexForAnimName(const Toshi::TCString& name)
{
    for (int i = 0; i < m_iNumBuildingAnimations; i++)
    {
        ABuildingAnimation* animation = m_ppBuildingAnimations[i];
        if (animation && animation->DoesMatchAnimationName(name))
        {
            return i;
        }
    }
    return -1;
}

// Opens the structure summary with this building selected
bool AUnitBuilding::ExecuteOrder_StructureSummary()
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new AModalDialogState(&AStructureSummaryDialog::m_sClass));
    static_cast<AStructureSummaryDialog*>(AGUISystem::GetGUISystem()->GetCachedGameDialog(&AStructureSummaryDialog::m_sClass))->SelectStructure(this);
    return true;
}

ARoadPoint* AUnitBuilding::GetRandomRoadPoint() const
{
    ARandVector<int> choice(m_iNumBuildingExits);
    for (int i = 0; i < m_iNumBuildingExits; i++)
    {
        choice.Add(m_pBuildingExits[i].m_pRoadPoint ? 1 : 0);
    }
    if (choice.GetTotal() == 0)
    {
        return 0;
    }
    return m_pBuildingExits[choice.f4c93f0()].m_pRoadPoint;
}

void AUnitBuilding::CreateBuildingExits(const PProperties* properties)
{
    m_iNumBuildingExits = 0;
    AUnitFactoryUnitType::GetUnitAttribute(m_iNumBuildingExits, "NumExits", properties);
    if (m_iNumBuildingExits > 0)
    {
        m_pBuildingExits = new ABuildingExit[m_iNumBuildingExits];
        for (int i = 0; i < m_iNumBuildingExits; i++)
        {
            m_pBuildingExits[i].Create(*this, i, AUnitFactoryUnitType::GetSubSection("Exit", i, properties));
        }
    }
}

void AUnitBuilding::CreateComponents(const PProperties* properties)
{
    Toshi::TPCString type;
    int numComponents = 0;
    AUnitFactoryUnitType::GetUnitAttribute(numComponents, "NumComponents", properties);
    for (int i = 0; i < numComponents; i++)
    {
        const PProperties* section = AUnitFactoryUnitType::GetSubSection("Component", i, properties);
        if (section && AUnitFactoryUnitType::GetUnitAttribute(type, "Type", section))
        {
            const Toshi::TClass* componentClass = Toshi::TClass::Find(type->GetString(0), &AUnitComponent::m_sClass);
            if (componentClass)
            {
                AUnitComponent* component = static_cast<AUnitComponent*>(componentClass->CreateObject());
                component->Initialise(*this, section);
                if (component->IsA(AVisComponent::m_sClass) || component->IsA(AParkEntranceComponent::m_sClass))
                {
                    m_bVisitorsAllowed = true;
                }
                AddComponent(*component);
            }
        }
    }
}

void AUnitBuilding::CreateInteriorNetworks(const PProperties* properties)
{
    static ADebugProfile s_oProfile;
    AUnitFactoryUnitType::GetUnitAttribute(m_iNumInteriorNetworks, "NumInteriorNetworks", properties);
    if (m_iNumInteriorNetworks >= 0)
    {
        if (m_iNumInteriorNetworks > 0)
        {
            m_pInteriorNetworks = new AInteriorNetwork[m_iNumInteriorNetworks];
            for (int i = 0; i < m_iNumInteriorNetworks; i++)
            {
                m_pInteriorNetworks[i].Create(*this, i, AUnitFactoryUnitType::GetSubSection("Network", i, properties));
            }
        }
    }
}
