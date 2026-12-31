// AUnitVehicle: a drivable jeep.
#include "ASafariSteer.h"
#include "AUnitVehicle.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AParticleSystem.h"
#include "ASoundManager.h"
#include "AVisSafariComponent.h"
#include "AActiveUnit.h"
#include "AParticles.h"

extern AApplication g_oTheApp;

Toshi::TClass& AUnitVehicle::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AUnitVehicle::CreateObject()
{
    return new AUnitVehicle;
}

Toshi::TObject* __stdcall AUnitVehicle::CreateObjectInPlace(void* p)
{
    return new (p) AUnitVehicle;
}

void __stdcall AUnitVehicle::InitialiseStatic()
{
    StaticGetOrders();
}

void __stdcall AUnitVehicle::DeinitialiseStatic()
{
}

void AUnitVehicle::ResetMinMailSpamTime()
{
    m_fMinMailSpamTime = 20.0f;
}

void AUnitVehicle::ResetBatteryLife()
{
    m_fBatteryLife = 300.0f;
}

void AUnitVehicle::RemoveFlag(unsigned char flag)
{
    m_ucVehicleFlags &= ~flag;
}

bool AUnitVehicle::IsFlag(unsigned char flag)
{
    return (m_ucVehicleFlags & flag) == flag;
}

void AUnitVehicle::SetFlag(unsigned char flag)
{
    m_ucVehicleFlags |= flag;
}

void AUnitVehicle::CleanupBreakDownAesthetics()
{
}

void AUnitVehicle::StartBreakDownAesthetics()
{
}

void AUnitVehicle::PlaySound_EngineStart()
{
    m_iEngineSound = 0;
    m_iEngineState = 1;
}

bool AUnitVehicle::IsSerialiseable()
{
    return true;
}

bool AUnitVehicle::SoundState_IsEngineRunning()
{
    return m_iEngineState != 0;
}

int AUnitVehicle::GetInactiveReason()
{
    return m_iInactiveReason;
}

bool AUnitVehicle::HasBeenRemoved()
{
    return (m_ucVehicleFlags & 0x10) == 0x10;
}

bool AUnitVehicle::IsAtDepot()
{
    return true;
}

void AUnitVehicle::RepairJeep()
{
    m_fUnk98 = 0.0f;
    m_fHealth = 100.0f;
}

void AUnitVehicle::SetFullHealth()
{
    m_fHealth = 100.0f;
}

float AUnitVehicle::GetNormalisedHealth()
{
    return m_fHealth * 0.01f;
}

const float& AUnitVehicle::GetUnitHealth()
{
    return m_fHealth;
}

bool AUnitVehicle::AreRearTyresOnGround()
{
    if (m_bRearLeftOnGround && m_bRearRightOnGround)
    {
        return true;
    }
    return false;
}

bool AUnitVehicle::AreFrontTyresOnGround()
{
    if (m_bFrontLeftOnGround && m_bFrontRightOnGround)
    {
        return true;
    }
    return false;
}

void AUnitVehicle::MakeJeepExplode()
{
    ExplodeJeep();
}

AUnitComponent* AUnitVehicle::GetOwnerComponent()
{
    return m_pOwnerComponent;
}

void AUnitVehicle::SetOwnerComponent(AUnitComponent* component)
{
    m_pOwnerComponent = component;
}

bool AUnitVehicle::IsUserControlAllowed() const
{
    return m_bUserControlAllowed;
}

void AUnitVehicle::AllowUserControl(bool allow)
{
    m_bUserControlAllowed = allow;
}

bool AUnitVehicle::ExecuteOrder_JumpToSafariDepot()
{
    JumpToDepot();
    return true;
}

void AUnitVehicle::SetState_TRexAttack()
{
    m_bTRexAttack = true;
}

void AUnitVehicle::ActivateJeepRemoveState()
{
    if (m_cJeepState == 0)
    {
        m_cJeepState = 9;
    }
    else
    {
        m_cJeepState = 7;
    }
}

bool AUnitVehicle::IsUnitBegingRescuedByVehicle(AUnit* unit)
{
    return static_cast<AVisRideComponent*>(m_pOwnerComponent)->IsUnitRescued(static_cast<AVisibleUnit*>(unit));
}

bool AUnitVehicle::FinishedBurning()
{
    return m_cJeepState == 0 || m_cJeepState == 6;
}

bool AUnitVehicle::Imp_ExecuteOrder_DriveControlOrder()
{
    return ExecuteOrder_Move();
}

Toshi::TClass& AUnitVehicle::GetSteerClass() const
{
    return ASafariSteer::m_sClass;
}

bool AUnitVehicle::IsUnitDead() const
{
    return m_fHealth <= 0.0f;
}

bool AUnitVehicle::Imp_IsOrderAllowed_DriveControlOrder()
{
    return IsOrderAllowed_Move();
}

bool AUnitVehicle::HasMinMailSpamTimeElapsed()
{
    return m_fMinMailSpamTime <= 0.0f;
}

extern float g_8c5460;

float AUnitVehicle::GetVisibility() const
{
    return g_8c5460;
}

// The steer of a vehicle is the safari steer (see GetSteerClass).
void AUnitVehicle::CmdRemoveUserControl()
{
    static_cast<ASafariSteer*>(m_pSteer)->Command_SetUserControl(false);
}

bool AUnitVehicle::CmdRequestUserControl()
{
    static_cast<ASafariSteer*>(m_pSteer)->Command_SetUserControl(true);
    return true;
}

bool AUnitVehicle::ExecuteOrder_DriveControlOrder()
{
    return Imp_ExecuteOrder_DriveControlOrder();
}

bool AUnitVehicle::IsOrderAllowed_DriveControlOrder()
{
    return Imp_IsOrderAllowed_DriveControlOrder();
}

bool AUnitVehicle::IsUnitInBuilding()
{
    return static_cast<ASafariSteer*>(m_pSteer)->IsRideComplete();
}

bool AUnitVehicle::UserHasControl() const
{
    return static_cast<ASafariSteer*>(m_pSteer)->IsSteerState(6);    // steer state 6: driven by the user (inferred)
}

bool AUnitVehicle::IsJeepInactive()
{
    if (!static_cast<ASafariSteer*>(m_pSteer)->HasFuelLeft() || m_cJeepState != 0)
    {
        return true;
    }
    return false;
}

void AUnitVehicle::OnDestroy()
{
    if (m_pParticles != 0)
    {
        g_oApplication.GetRootTask()->GetParticleSystem()->StopParticles(m_pParticles);
        m_pParticles = 0;
    }
    AUnitStaff::OnDestroy();
}

void AUnitVehicle::SignalGarageDoor(bool open)
{
    AVisibleUnit* depot = static_cast<AVisibleUnit*>(GetDepot());
    static_cast<AVisSafariComponent*>(depot->GetComponent(AVisSafariComponent::m_sClass))->SetGarageDoorState(open);
}

void AUnitVehicle::PlaySound_Horn()
{
    g_oApplication.GetRootTask()->GetSoundSystem()->PlaySound3D(0x2C3, GetSteerPointer()->GetPosition());
}

void AUnitVehicle::PlaySound_Explosion()
{
    g_oApplication.GetRootTask()->GetSoundSystem()->PlaySound3D(0x2D6, GetSteerPointer()->GetPosition());
}

float AUnitVehicle::GetNormalisedFuelLeft()
{
    return static_cast<ASafariSteer*>(GetSteerPointer())->GetNormalisedFuelLeft();
}
