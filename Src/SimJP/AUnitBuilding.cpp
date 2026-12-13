// AUnitBuilding: a building placed in the park.
#include "AUnitBuilding.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitBuilding)

void AUnitBuilding::DenitialiseUnitSpecific()
{
}

void AUnitBuilding::InitialiseUnitSpecific()
{
}

bool AUnitBuilding::IsBuildingOnFence()
{
    return m_bOnFence;
}

AAccessorTable* __stdcall AUnitBuilding::StaticGetAccessorTable()
{
    return &ms_oAccessorTable;
}

AAccessorTable* AUnitBuilding::GetAccessorTable()
{
    return &ms_oAccessorTable;
}

Toshi::TNodeList<ABuildingParticlesNode>& AUnitBuilding::GetBuildingParticles()
{
    return m_oBuildingParticles;
}

Toshi::TVector2 AUnitBuilding::GetRestPoint()
{
    return m_oRestPoint;
}

AUnitBuilding::BuildingType AUnitBuilding::GetBuildingType()
{
    return m_eBuildingType;
}

int AUnitBuilding::GetUIFootPrintY()
{
    return m_iUIFootPrintY;
}

int AUnitBuilding::GetUIFootPrintX()
{
    return m_iUIFootPrintX;
}

const Toshi::TVector2& AUnitBuilding::GetHalfFootPrint()
{
    return m_oHalfFootPrint;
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

int AUnitBuilding::GetMaxBuildings()
{
    return m_iMaxBuildings;
}

const AVisitorTemptation& AUnitBuilding::GetTemptation() const
{
    return m_oTemptation;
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
    if (m_oLinkedBuilding.Get() == 0)
    {
        return 0;
    }
    return static_cast<AUnitBuilding*>(m_oLinkedBuilding.Get()->m_pUnit);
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
    return !MatchIsBuilding(unit);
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
    return (status & m_ucOverrideFlags) != 0;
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
    visitor.f685d10(component);
}

AInteriorNetwork& AUnitBuilding::GetInteriorNetworkForIndex(int index)
{
    return m_pInteriorNetworks[index];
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

void AUnitBuilding::SetOverrideFlag(OverrideStatus status)
{
    m_ucOverrideFlags |= status;
    if (m_ucOverrideFlags & 7)
        SetBuildingClosed(true);
}

AUnitBuilding* AUnitBuilding::GetMasterBuilding()
{
    if (m_eBuildingType != 1)
        return this;
    AUnitBuilding* linked = GetLinkedBuilding();
    return linked ? linked : this;
}

ACommonBuildingComponent* AUnitBuilding::GetCommonBuildingComponent()
{
    return const_cast<ACommonBuildingComponent*>(static_cast<const AUnitBuilding*>(this)->GetCommonBuildingComponent());
}

const ACommonBuildingComponent* AUnitBuilding::GetCommonBuildingComponent() const
{
    return (const ACommonBuildingComponent*)GetComponent(0);
}
