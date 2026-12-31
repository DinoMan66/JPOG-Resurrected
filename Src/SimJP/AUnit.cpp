// AUnit: accessors, flag tests and the empty defaults derived units override.
#include "AAccessorTable.h"
#include "AUnitManager.h"
#include "AStationarySteer.h"
#include "AUnit.h"
#include "AUnitTraits.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitSelection.h"
#include "ADefaultState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AParkManager.h"
#include "ASteer.h"
#include "AEnvironmentManager.h"
#include "ASimJPTerrain.h"

void AUnit::SetPosition(const Toshi::TVector3& position)
{
    m_pSteer->SetPosition(position);
}

void AUnit::SetFacing(const Toshi::TVector3& facing)
{
    m_pSteer->SetFacing(facing);
}

bool AUnit::SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing)
{
    return m_pSteer->Command_SetTargetPoint(point, facing);
}

void AUnit::SetAnimatableTranslateDirect(const Toshi::TVector3& translation)
{
    m_pSteer->SetPosition(translation);
}

void AUnit::RoadPointInvalidated(ARoadPoint* roadPoint)
{
    if (m_pSteer != 0)
    {
        m_pSteer->RoadPointInvalidated(roadPoint);
    }
}

void AUnit::SetUnitManagerPtr(AUnitManager* unitManager)
{
    m_pUnitManager = unitManager;
}

void AUnit::SetUID(unsigned int uid)
{
    m_uiUID = uid;
}

AAccessorTable* AUnit::GetAccessorTable()
{
    return &ms_oAccessorTable;
}

AAccessorTable* __stdcall AUnit::StaticGetAccessorTable()
{
    return &ms_oAccessorTable;
}

void AUnit::Imp_GetSteeringEffect(float, Toshi::TVector3&, Toshi::TVector3&)
{
}

void AUnit::Imp_UpdateAesthetics(float)
{
}

bool AUnit::Imp_UpdateMovement(float)
{
    return true;
}

void AUnit::Imp_UpdateControl(float)
{
}

void AUnit::OnLODChange()
{
}

void AUnit::SetUnitStuck(bool)
{
}

void AUnit::SetLureType(LureType)
{
}

bool AUnit::IsHerbivoreLure()
{
    return false;
}

bool AUnit::IsCarnivoreLure()
{
    return false;
}

void AUnit::BreakWall(const Toshi::TVector3&, const Toshi::TVector3&)
{
}

bool AUnit::UpdateSickness(float)
{
    return false;
}

bool AUnit::IsSick() const
{
    return false;
}

bool AUnit::MakeSick(unsigned int, float)
{
    return false;
}

bool AUnit::SerialiseTest()
{
    return true;
}

bool AUnit::IsSerialiseable()
{
    return false;
}

bool AUnit::HasBeenRescued()
{
    return false;
}

bool AUnit::SetRescued()
{
    return false;
}

bool AUnit::IsBeingRescued()
{
    return false;
}

bool AUnit::SetBeingRescued()
{
    return false;
}

bool AUnit::IsWaitingToBeRescued()
{
    return false;
}

void AUnit::SetUnitIsAttached(bool)
{
}

bool AUnit::IsUnitAttached() const
{
    return false;
}

void AUnit::RefreshCollisionGeom()
{
}

const AGeom* AUnit::GetCollisionGeom()
{
    return ms_pCollisionGeom;
}

float AUnit::GetTrait(unsigned int trait) const
{
    return m_pfTraits[trait];
}

void AUnit::SetTrait(unsigned int trait, float value)
{
    m_pfTraits[trait] = value;
}

int AUnit::GetNumTraits() const
{
    return 9;
}

const char* AUnit::GetVarName(unsigned int) const
{
    return 0;
}

void AUnit::SetVar(unsigned int, float)
{
}

bool AUnit::WantThreatScale() const
{
    return false;
}

bool AUnit::IsPreferredPrey(unsigned short) const
{
    return false;
}

bool AUnit::IsPlaymate(unsigned short) const
{
    return false;
}

unsigned short AUnit::GetUnitFlagID() const
{
    return m_usUnitFlagID;
}

bool AUnit::WantFlockImpulse() const
{
    return false;
}

void AUnit::SetFlock(AFlock*)
{
}

AFlock* AUnit::GetFlock() const
{
    return 0;
}

APerception* AUnit::GetPerception() const
{
    return 0;
}

bool AUnit::EatUnit(float)
{
    return false;
}

bool AUnit::FlattenAtTerrainHeight() const
{
    if (m_uiUnitFlags & UNITFLAG_FLATTENATTERRAINHEIGHT)
    {
        return true;
    }
    return false;
}

















void AUnit::SwitchToSteering(ASteer* steer)
{
    if (m_pSteer)
    {
        delete m_pSteer;
    }
    m_pSteer = steer;
}

bool AUnit::IsCurrentlySelected() const
{
    if (IsDying())
    {
        return false;
    }
    AUnit* selected = g_pUnitSelection->GetSelectedUnit();
    if (selected)
    {
        return selected->m_uiUID == m_uiUID;
    }
    return false;
}

void __stdcall AUnit::InsertOrders()
{
}

void AUnit::PostDeserialiseLinkSteeringObject()
{
    m_pSteer->PostDeserialiseLink();
}

void AUnit::SetLightingNode(Toshi::TLightingNode*)
{
}

void AUnit::OnParkClosingChange(bool)
{
}

void AUnit::OnParkEmergencyModeChange(bool)
{
}

void AUnit::HaveAssignedSteerInteraction()
{
}

bool AUnit::CanCheckForSteerInteraction()
{
    return false;
}

void AUnit::PostDeserialiseLink()
{
    if (m_pSteer)
    {
        m_pSteer->PostDeserialiseLink();
    }
}

void AUnit::StopPanic()
{
}

void AUnit::MakePanic(AUnit*)
{
}

bool AUnit::IsUnitWaitingToDie() const
{
    return false;
}

void AUnit::UndoChooseUnitToDie()
{
}

bool AUnit::ChooseUnitToDie(AUnit*)
{
    return false;
}

void AUnit::HealUnit(float, UnitHealType, AUnit*)
{
}

void AUnit::HurtUnit(float, UnitHurtType, AUnit*)
{
}

void AUnit::UnitHasEnteredBuilding(AUnit&)
{
}

bool AUnit::IsUnitDead() const
{
    return true;
}

unsigned int AUnit::GetUnitCountMaximum()
{
    return m_pTypeInfo->m_uiNumUnits;
}

unsigned int AUnit::GetUnitCountIdentifier()
{
    return 1;
}

void AUnit::SetUnitCountIdentifier(unsigned int)
{
}

bool AUnit::DoesHaveUnitCountIdentifier()
{
    return false;
}

void AUnit::SetSizeDeltaDecr(float, float)
{
}

void AUnit::SetSizeDeltaIncr(float, float)
{
}

void AUnit::SetSize(float)
{
}

const ASteerTraits* AUnit::GetUnitSteerTraits()
{
    return m_pTypeInfo->m_pSteerTraits;
}

bool AUnit::ShowDetailsIfInfoState()
{
    return false;
}

bool AUnit::GetIconType(unsigned int&, Toshi::TVector3&, int&, int&, AUnitIconNode&)
{
    return false;
}

void AUnit::GetStatsEx(Statistic*, float*, unsigned int*, int) const
{
}

void AUnit::GetStats(Statistic*, float*, unsigned int*, int) const
{
}

bool AUnit::IsOrderAllowed_Info()
{
    return true;
}

bool AUnit::IsOrderAllowed_Maintenance()
{
    return true;
}

// The named properties that the dialogs read.
void __stdcall AUnit::InitialiseStatic()
{
    ms_oAccessorTable.Initialise(0);
    ms_oAccessorTable.AddAccessor("Identifier",
        static_cast<AAccessor::GetFunction>(&AUnit::GetUnitCountIdentifierString));
}

void __stdcall AUnit::DeinitialiseStatic()
{
}

Toshi::TObject* __stdcall AUnit::CreateObjectInPlace(void*)
{
    return 0;
}

Toshi::TClass& AUnit::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AUnit::CreateObject()
{
    return 0;
}

float AUnit::GetKillExpScore() const
{
    return 0.0f;
}

float AUnit::GetMusterRange()
{
    return 100.0f;
}

float AUnit::GetVisibility() const
{
    return 1.0f;
}

const float AUnit::GetVar(unsigned int index) const
{
    return 0.0f;
}

bool AUnit::UpdateMovement(float deltaTime)
{
    return Imp_UpdateMovement(deltaTime);
}

void AUnit::GetSteeringEffect(float deltaTime, Toshi::TVector3& force, Toshi::TVector3& torque)
{
    Imp_GetSteeringEffect(deltaTime, force, torque);
}

// A unit is shown by its type's name
Toshi::TLString AUnit::Imp_GetScreenName() const
{
    Toshi::TLString screenName;
    screenName = GetTypeInfo()->m_oScreenName;
    return screenName;
}

void AUnit::UpdateControl(float deltaTime)
{
    Imp_UpdateControl(deltaTime);
}

Toshi::TClass& AUnit::GetSteerClass() const
{
    return AStationarySteer::m_sClass;
}

void AUnit::UnitHasExitedBuilding(AUnit& building, AUnit::LeaveBuildingReason reason)
{
    SwitchToDefaultSteering();
}

void AUnit::UnitExitPark()
{
    AUnitManager::GetUnitManager()->DestroyUnit(this);
}

bool AUnit::OnCreate()
{
    LoadTraits();
    LoadUnitVariables();
    return true;
}

AUnitBuilding* AUnit::GetCurrentlyInsideBuilding()
{
    return m_pSteer->GetCurrentlyInsideBuilding();
}

int AUnit::GetTraitIndex(const Toshi::TCString& name)
{
    for (int i = 0; i < 9; i++)
    {
        if (name.CompareNoCase(AUnitTraits::GetTraitStringDirect(static_cast<ETRAIT_TYPES>(0), i), -1) == 0)
        {
            return i;
        }
    }
    return -1;
}

// Selects this unit and hands control from the default state to the unit's jump-to state
bool AUnit::TransferControlJumpToUnit()
{
    if (!(GetUnitFlags() & UNITFLAG_DYING))
    {
        AUnitSelection* selection = AParkManager::GetUnitSelection();
        ARootState* defaultState = g_oApplication.GetRootTask()->GetRootStateController()->FindExistingState(ADefaultState::m_sClass);
        selection->SetSelectedUnit(this);
        defaultState->TransferControl(CreateJumpToUnitState());
        return true;
    }
    return false;
}

bool AUnit::IsLineToUnitObstructed(AUnit& unit)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TVector3 position;
    GetSteer().GetPosition(position);
    unsigned int startX = static_cast<unsigned int>(position.x);
    unsigned int startZ = static_cast<unsigned int>(position.z);
    unit.GetSteer().GetPosition(position);
    unsigned int endX = static_cast<unsigned int>(position.x);
    unsigned int endZ = static_cast<unsigned int>(position.z);
    return terrain->IsLineObstructed(startX, startZ, endX, endZ, 0, false, false);
}

// How far the line of sight to the other unit gets before something is in the way
float AUnit::GetLineToUnitVisiblityRating(AUnit& unit)
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TVector3 position;
    GetSteer().GetPosition(position);
    unsigned int startX = static_cast<unsigned int>(position.x);
    unsigned int startZ = static_cast<unsigned int>(position.z);
    unit.GetSteer().GetPosition(position);
    unsigned int endX = static_cast<unsigned int>(position.x);
    unsigned int endZ = static_cast<unsigned int>(position.z);
    float rating = 0.0f;
    terrain->IsLineObstructed(startX, startZ, endX, endZ, &rating, true, true);
    return rating;
}

void AUnit::AddToTerrainScore()
{
    float score;
    if (m_pTypeInfo->GetUnitAttribute(score, "TerScore", "UnitSpecific") == true)
    {
        unsigned int x = static_cast<unsigned int>(GetSteer().GetPosition().x);
        unsigned int z = static_cast<unsigned int>(GetSteer().GetPosition().z);
        AParkManager::GetEnvironmentManager()->RecomputeTerrainScore(x, z);
    }
}
