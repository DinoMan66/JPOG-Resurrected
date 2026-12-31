// Staff units (rangers, waypoints, balloon).
#include "UnitsClasses.h"
#include "TMath.h"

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

AUnitBalloon::AUnitBalloon()
    : m_pBalloon(0),
      m_unk84(1000.0f),
      m_unk88(1300.0f),
      m_unk8C(3200.0f),
      m_unk90(9000.0f),
      m_unk94(60.0f),
      m_unk98(60.0f),
      m_unk9C(60.0f),
      m_unkA0(60.0f),
      m_vUnkA4(Toshi::TMath::PI * 0.1f, Toshi::TMath::PI * 0.1f, Toshi::TMath::PI * 0.1f),
      m_unkB0(1.0f),
      m_unkB4(0.0f),
      m_unkB8(0.0f),
      m_unkBC(0.0f),
      m_unkC0(0.0f),
      m_oLastPos(Toshi::TVector3::VEC_ZERO),
      m_oLastFacing(Toshi::TQuaternion::IDENTITY),
      m_oDetachedBalloonPos(Toshi::TVector3::VEC_ZERO),
      m_oDetachedBalloonFacing(Toshi::TQuaternion::IDENTITY),
      m_fDetachedBalloonVelocity(0.0f),
      m_fWaitDestroy(0.0f),
      m_iState(0),
      m_unk174(0)
{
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

// The balloon can jump back to its ride only while it has one
bool AUnitBalloon::IsOrderAllowed_JumpToBalloonRideDepot()
{
    return GetDepot() != 0;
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

// inline: the original repeats it in GetOrders
inline __declspec(dllexport) AUnitOrders* __stdcall AUnitBalloon::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        const AUnitOrders* unitOrders = AUnit::StaticGetOrders();
        ms_poUnitOrders = new AUnitOrders(*unitOrders);
        InsertOrders();
    }
    return ms_poUnitOrders;
}

AUnitOrders* AUnitBalloon::GetOrders()
{
    return StaticGetOrders();
}

void __stdcall AUnitBalloon::DeinitialiseStatic()
{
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

AUnitBalloon::~AUnitBalloon()
{
    delete m_pBalloon;
}

// The balloon hangs on a locator of the basket
bool AUnitBalloon::OnCreate()
{
    AVisibleUnit::OnCreate();
    m_pBalloon = AAnimatableObject::LoadAnimatableObject(m_scoBalloonAnimName, static_cast<AFadeDist::Type>(3), true);
    ALocator* locator = m_pAnimatableObject->GetLocatorSet()->GetLocator(m_scoBalloonLocatorName);
    m_pBalloon->AttachToUnit(m_pAnimatableObject, locator, 0);
    m_pAnimatableObject->SetUpdateModel(false);
    return true;
}

bool AUnitBalloon::Serialise(ASaveData& data)
{
    AUnitStaff::Serialise(data);
    data.PutValue("LastPos", m_oLastPos);
    data.PutValue("LastFacing", m_oLastFacing);
    data.PutValue("DetachedBalloonPos", m_oDetachedBalloonPos);
    data.PutValue("DetachedBalloonFacing", m_oDetachedBalloonFacing);
    data.PutValue("DetachedBalloonVelocity", m_fDetachedBalloonVelocity);
    data.PutValue("WaitDestroy", m_fWaitDestroy);
    int state = m_iState;
    data.PutValue("State", state);
    data.PutValue("BalloonAttached", m_pBalloon->IsAttached());
    data.PutValue("BalloonVisible", m_pBalloon->IsVisible());
    m_oDynamics.Serialise(data);
    return true;
}

bool AUnitBalloon::Deserialise(ASaveData& data)
{
    int state;
    bool attached;
    bool visible;
    AUnitStaff::Deserialise(data);
    data.GetValue("LastPos", m_oLastPos);
    data.GetValue("LastFacing", m_oLastFacing);
    data.GetValue("DetachedBalloonPos", m_oDetachedBalloonPos);
    data.GetValue("DetachedBalloonFacing", m_oDetachedBalloonFacing);
    data.GetValue("DetachedBalloonVelocity", m_fDetachedBalloonVelocity);
    data.GetValue("WaitDestroy", m_fWaitDestroy);
    data.GetValue("State", state);
    m_iState = state;
    data.GetValue("BalloonAttached", attached);
    data.GetValue("BalloonVisible", visible);
    if (!attached)
    {
        m_pBalloon->DetachFromUnit(0);
    }
    m_pBalloon->SetVisible(visible);
    m_pBalloon->SetRender(visible, false);
    m_oDynamics.Deserialise(data);
    return true;
}

// Starts the crash; false when the balloon has already come down, which only hides it
bool AUnitBalloon::CmdCrashBalloon()
{
    if (m_unk14 & 0x200)
    {
        return false;
    }
    bool started = true;
    if (m_iState == 0)
    {
        m_iState = 1;
        return true;
    }
    if (m_iState == 3)
    {
        m_pBalloon->SetVisible(false);
        m_pBalloon->SetRender(false, false);
        m_iState = 4;
        m_fWaitDestroy = 10.0f;
        started = false;
    }
    return started;
}

bool AUnitWaypoint::OnCreate()
{
    AVisibleUnit::OnCreate();
    AAnimatableObject* object = m_pAnimatableObject;
    object->PlayAnim(static_cast<OBJECT_ANIM_STATES>(0x1F), "wpoint_lp", true, false);
    object->SetUpdateModel(false);
    return true;
}

// The flag of the waypoint turns with the wind
void AUnitWaypoint::Imp_UpdateAesthetics(float deltaTime)
{
    GetAnimatableObject()->SetQuatDirect(AParkManager::GetWeatherManager()->GetWindOrientation());
    GetAnimatableObject()->SetTranslateDirect(m_pSteer->GetPosition());
    AVisibleUnit::Imp_UpdateAesthetics(deltaTime);
}
