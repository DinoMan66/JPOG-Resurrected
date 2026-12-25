// Staff units (rangers, waypoints, balloon).
#include "UnitsClasses.h"

AUnitRanger::AUnitRanger()
{
}

AUnitRanger::~AUnitRanger()
{
}

AUnitWaypoint::AUnitWaypoint()
{
}

AUnitWaypoint::~AUnitWaypoint()
{
}

void AUnitWaypoint::Imp_UpdateControl(float deltaTime)
{
    AVisibleUnit::Imp_UpdateControl(deltaTime);
}

bool AUnitWaypoint::IsSerialiseable()
{
    return false;
}

void AUnitBalloon::HurtUnit(float, AUnit::UnitHurtType, AUnit*)
{
    // a balloon cannot be hurt
}

void AUnitBalloon::PostDeserialiseLink()
{
    m_unk174 = 0;
}

bool AUnitBalloon::IsSerialiseable()
{
    return true;
}

bool AUnitBalloon::ExecuteOrder_JumpToBalloonRideDepot()
{
    JumpToDepot();
    return true;
}

bool AUnitBalloon::IsOrderAllowed_TakePhotos()
{
    return GetBalloonSteer().m_unk268 == 9;
}

Toshi::TClass& AUnitBalloon::GetSteerClass() const
{
    return ABalloonSteer::m_sClass;
}

AUnitBalloonRide::AUnitBalloonRide()
{
}

AUnitBalloonRide::~AUnitBalloonRide()
{
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitRanger)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitWaypoint)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitBalloonRide)

AUnitOrders* AUnitBalloon::ms_poUnitOrders;

AUnitOrders* __stdcall AUnitBalloon::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        const AUnitOrders* unitOrders = AUnit::StaticGetOrders();
        ms_poUnitOrders = new AUnitOrders(*unitOrders);
        InsertOrders();
    }
    return ms_poUnitOrders;
}

void __stdcall AUnitBalloon::DeinitialiseStatic()
{
}

void __stdcall AUnitBalloon::InitialiseStatic()
{
    StaticGetOrders();
}

TObject* __stdcall AUnitBalloon::CreateObjectInPlace(void* p)
{
    return new (p) AUnitBalloon;
}

TObject* __stdcall AUnitBalloon::CreateObject()
{
    return new AUnitBalloon;
}

Toshi::TClass& AUnitBalloon::GetClass() const
{
    return m_sClass;
}
