// AUnitVehicle: a drivable jeep.
#include "ASafariSteer.h"
#include "AUnitVehicle.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitVehicle)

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

ALocator* AUnitVehicle::GetVisitorAttachPoint()
{
    return m_pVisitorAttachPoint;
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
    f4d49b0();
    return true;
}

void AUnitVehicle::SetState_TRexAttack()
{
    m_bTRexAttack = true;
}

void AUnitVehicle::SoundState_StartEngine()
{
    if (m_iEngineState == 0)
    {
        f4d9350();
    }
}

void AUnitVehicle::ActivateJeepRemoveState()
{
    if (m_cJeepState == 0)
    {
        m_cJeepState = 7;
    }
    else
    {
        m_cJeepState = 9;
    }
}

bool AUnitVehicle::IsUnitBegingRescuedByVehicle(AUnit* unit)
{
    return m_pOwnerComponent->f4fafe0(unit);
}

bool AUnitVehicle::FinishedBurning()
{
    if (m_cJeepState != 0 && m_cJeepState != 6)
    {
        return false;
    }
    return true;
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
