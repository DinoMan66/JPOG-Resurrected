// ATurretComponent: a gun turret.
#include "ATurretComponent.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "AActiveUnit.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ATurretComponent)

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
    return reinterpret_cast<AAccessorTable*>(g_8b6b50);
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

void ATurretComponent::CanSetControlTurretState(bool& canSet, bool& isSet)
{
    canSet = isSet = CanControlGun();
}

Toshi::TVector3 ATurretComponent::GetFacing()
{
    return m_oFacing.GetVector3XZ();
}

bool ATurretComponent::CanFireGun()
{
    if (m_fDamageDeltaTime <= m_fDamageRate || m_unk104)
        return false;
    return true;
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
