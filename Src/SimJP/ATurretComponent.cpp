// ATurretComponent: a gun turret.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "ATurretComponent.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "AActiveUnit.h"
#include "ASteer.h"
#include "AUnitBuilding.h"
#include "AServoMotor.h"
#include "ASoundManager.h"
#include "ARootTask.h"
#include "AApplication.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(ATurretComponent)

void ATurretComponent::DebugRender()
{
}

void ATurretComponent::SetFollowTarget(AUnit* target)
{
    ASecurityCameraComponent::SetFollowTarget(target);
    m_bFollowTarget = true;
}

void ATurretComponent::LookAtTarget(const Toshi::TVector3& target)
{
    ASecurityCameraComponent::LookAtTarget(target);
    m_bFollowTarget = false;
}

AAccessorTable* ATurretComponent::StaticGetAccessorTable()
{
    return &g_8b6b50;
}

const float& ATurretComponent::GetBulletsLeft()
{
    return m_fBulletsLeft;
}

const Toshi::TVector2& ATurretComponent::GetFacing2D()
{
    return m_oFacing;
}

void ATurretComponent::SetState_AutoControlled()
{
    m_eControlState = 0;
    m_fPitch = 0.0f;
}

void ATurretComponent::SetState_UserControlled()
{
    m_eControlState = 1;
    m_fPitch = 0.0f;
    m_fBulletsLeft = g_8c50a4;
    m_unk104 = false;
}

void ATurretComponent::CanChangeTargetState(bool& visible, bool& enabled)
{
    visible = enabled = true;
}

const Toshi::TQuaternion& ATurretComponent::GetQuat()
{
    return m_oQuat;
}

void ATurretComponent::GetTargetState(PPropertyValue& value)
{
    value = m_eTargetState;
}

// The player can take over the gun when the turret is idle and its building still works
bool ATurretComponent::CanControlGun()
{
    if (m_iTurretState != 0)
        return false;
    return !GetOwnerBuilding()->IsDamagedStopWorking() ? true : false;
}

Toshi::TVector3 ATurretComponent::GetFacing()
{
    return m_oFacing.GetVector3XZ();
}

bool ATurretComponent::CanFireGun()
{
    return m_fDamageDeltaTime > m_fDamageRate && !m_unk104;
}

AAnimatableObject* ATurretComponent::GetOwnerAnimation()
{
    return static_cast<AActiveUnit*>(m_pOwner->m_pUnit)->m_pAnimatableObject;
}

AAnimatableObject* ATurretComponent::GetGunAnimation()
{
    return static_cast<AActiveUnit*>(m_pCameraProxy->m_pUnit)->m_pAnimatableObject;
}

AAccessorTable* ATurretComponent::GetAccessorTable()
{
    return &sm_oAccessorTable;
}

void ATurretComponent::PlayEmergeSound(bool)
{
    Toshi::TVector3 position = m_pOwner->m_pUnit->GetSteer().GetPosition();
}

// The named properties that the dialogs read and change.
void __stdcall ATurretComponent::InitialiseStatic()
{
    g_8b6b50.Initialise(0);
    g_8b6b50.AddAccessor("TurretDinoDetected",
        static_cast<AAccessor::GetFunction>(&ATurretComponent::GetDinoEnragedState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&ATurretComponent::CanChangeDinoEnragedState),
        static_cast<AAccessor::SetFunction>(&ATurretComponent::ModifyDinoEnragedState));
    g_8b6b50.AddAccessor("TurretBreakoutDetected",
        static_cast<AAccessor::GetFunction>(&ATurretComponent::GetBreakoutDetectedState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&ATurretComponent::CanChangeBreakoutDetectedState),
        static_cast<AAccessor::SetFunction>(&ATurretComponent::ModifyBreakoutDetectedState));
    g_8b6b50.AddAccessor("TurretTarget",
        static_cast<AAccessor::GetFunction>(&ATurretComponent::GetTargetState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&ATurretComponent::CanChangeTargetState),
        static_cast<AAccessor::SetFunction>(&ATurretComponent::ModifyTargetState));
    g_8b6b50.AddAccessor("ControlTurret",
        0,
        0,
        static_cast<AAccessor::CanModifyFunction>(&ATurretComponent::CanSetControlTurretState),
        static_cast<AAccessor::SetFunction>(&ATurretComponent::ControlTurret));
}

void ATurretComponent::PostDeserialiseLink()
{
    CreateCameraObject();
    CreateMuzzleFlashObject();
}

void ATurretComponent::OnPostCreate()
{
    CreateCameraObject();
    CreateMuzzleFlashObject();
}

void ATurretComponent::Imp_UpdateControl(float deltaTime)
{
    if (m_eControlState != 0)
    {
        if (m_eControlState == 1)
        {
            Update_UserControlled(deltaTime);
        }
        return;
    }
    Update_AIControlled(deltaTime);
}

void ATurretComponent::StopServoMotorSounds()
{
    if (m_unk10C != 0)
    {
        m_unk10C->DestroySound();
    }
    if (m_unk110 != 0)
    {
        m_unk110->DestroySound();
    }
}

void ATurretComponent::PlayFireSound()
{
    Toshi::TVector3 position = m_pOwner->m_pUnit->GetSteerPointer()->GetPosition();
    g_oApplication.GetRootTask()->GetSoundSystem()->PlaySound3D(0x2F0, position);
}

void ATurretComponent::PlayEchoSound()
{
    Toshi::TVector3 position = m_pOwner->m_pUnit->GetSteerPointer()->GetPosition();
    g_oApplication.GetRootTask()->GetSoundSystem()->PlaySound3D(0x2EF, position);
}
