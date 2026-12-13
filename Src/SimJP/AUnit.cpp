// AUnit: accessors, flag tests and the empty defaults derived units override.
#include "AUnitManager.h"
#include "AStationarySteer.h"
#include "AUnit.h"
#include "AUnitSelection.h"
#include "ASteer.h"

void AUnit::SetUnitManagerPtr(AUnitManager* unitManager)
{
    ms_pUnitManager = unitManager;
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

void AUnit::SetSelectable(bool selectable)
{
    m_bSelectable = selectable;
}

bool AUnit::IsUnitInBuilding()
{
    return GetCurrentlyInsideBuilding() != 0;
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

bool AUnit::IsSameSpecies(const AUnit& other) const
{
    return m_pTypeInfo == other.m_pTypeInfo;
}

APerception* AUnit::GetPerception() const
{
    return 0;
}

bool AUnit::EatUnit(float)
{
    return false;
}

ASteer& AUnit::GetSteer()
{
    return *m_pSteer;
}

AUnit* __stdcall AUnit::GetUnitFromProxy(const Toshi::TManagedPtr<AUnitProxy>& proxy)
{
    if (proxy.Get() != 0)
    {
        return proxy.Get()->m_pUnit;
    }
    return 0;
}

AUnitManager* AUnit::GetUnitManager() const
{
    return ms_pUnitManager;
}

bool AUnit::FlattenAtTerrainHeight() const
{
    if (m_uiUnitFlags & UNITFLAG_FLATTENATTERRAINHEIGHT)
    {
        return true;
    }
    return false;
}

bool AUnit::IsWetWeatherBiased() const
{
    if (m_uiUnitFlags & UNITFLAG_WETWEATHERBIASED)
    {
        return true;
    }
    return false;
}

bool AUnit::IsDryWeatherBiased() const
{
    if (m_uiUnitFlags & UNITFLAG_DRYWEATHERBIASED)
    {
        return true;
    }
    return false;
}

bool AUnit::IsLure() const
{
    if (m_uiUnitFlags & UNITFLAG_LURE)
    {
        return true;
    }
    return false;
}

bool AUnit::IsVisitor() const
{
    if (m_uiUnitFlags & UNITFLAG_VISITOR)
    {
        return true;
    }
    return false;
}

bool AUnit::IsStaff() const
{
    if (m_uiUnitFlags & UNITFLAG_STAFF)
    {
        return true;
    }
    return false;
}

bool AUnit::IsHuman() const
{
    if (m_uiUnitFlags & UNITFLAG_HUMAN)
    {
        return true;
    }
    return false;
}

bool AUnit::IsTree() const
{
    if (m_uiUnitFlags & UNITFLAG_TREE)
    {
        return true;
    }
    return false;
}

bool AUnit::IsDying() const
{
    if (m_uiUnitFlags & UNITFLAG_DYING)
    {
        return true;
    }
    return false;
}

bool AUnit::IsSelectable() const
{
    if ((m_uiUnitFlags & UNITFLAG_SELECTABLE) && m_bSelectable)
    {
        return true;
    }
    return false;
}

bool AUnit::IsWaste() const
{
    if (m_uiUnitFlags & UNITFLAG_WASTE)
    {
        return true;
    }
    return false;
}

bool AUnit::IsDrinkableWater() const
{
    if (m_uiUnitFlags & UNITFLAG_DRINKABLEWATER)
    {
        return true;
    }
    return false;
}

bool AUnit::IsAesthetics() const
{
    if (m_uiUnitFlags & UNITFLAG_AESTHETICS)
    {
        return true;
    }
    return false;
}

bool AUnit::IsMovement() const
{
    if (m_uiUnitFlags & UNITFLAG_MOVEMENT)
    {
        return true;
    }
    return false;
}

bool AUnit::IsControl() const
{
    if (m_uiUnitFlags & UNITFLAG_CONTROL)
    {
        return true;
    }
    return false;
}

bool AUnit::IsHashing() const
{
    if (m_uiUnitFlags & UNITFLAG_HASHING)
    {
        return true;
    }
    return false;
}

void AUnit::SetTypeInfo(AUnitFactoryUnitType* typeInfo)
{
    m_pTypeInfo = typeInfo;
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

void __stdcall AUnit::DeinitialiseStatic()
{
}

Toshi::TObject* __stdcall AUnit::CreateObjectInPlace(void*)
{
    return 0;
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

Toshi::TLString AUnit::GetScreenName() const
{
    return Imp_GetScreenName();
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
    ms_pUnitManager->DestroyUnit(this);
}
