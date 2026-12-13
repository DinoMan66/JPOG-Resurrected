// ATurretComponent: saving and loading.
#include "ATurretComponent.h"
#include "ASaveData.h"

bool ATurretComponent::Serialise(ASaveData& data)
{
    ASecurityCameraComponent::Serialise(data);
    data.PutValue("m_iTurretState", m_iTurretState);
    data.PutValue("m_bHasUnitTarget", m_bFollowTarget);
    data.PutValue("m_fMaxIdleTime", m_fMaxIdleTime);
    data.PutValue("m_fIdleTime", m_fIdleTime);
    data.PutValue("m_vInitialFacing", m_vInitialFacing);
    data.PutValue("m_fAnimationWaitTime", m_fAnimationWaitTime);
    data.PutValue("m_fAnimationPlayTime", m_fAnimationPlayTime);
    data.PutValue("m_fFireFrameDelta", m_fFireFrameDelta);
    data.PutValue("m_fDamageDeltaTime", m_fDamageDeltaTime);
    data.PutValue("m_fFamesSinceLastFired", m_fFamesSinceLastFired);
    data.PutValue("m_fGunDamage", m_fGunDamage);
    data.PutValue("m_bBarrelToggle", m_bBarrelToggle);
    data.PutValue("m_iTargetState", m_eTargetState);
    return true;
}

bool ATurretComponent::Deserialise(ASaveData& data)
{
    ASecurityCameraComponent::Deserialise(data);
    data.GetValue("m_iTurretState", m_iTurretState);
    data.GetValue("m_bHasUnitTarget", m_bFollowTarget);
    data.GetValue("m_fMaxIdleTime", m_fMaxIdleTime);
    data.GetValue("m_fIdleTime", m_fIdleTime);
    data.GetValue("m_vInitialFacing", m_vInitialFacing);
    data.GetValue("m_fAnimationWaitTime", m_fAnimationWaitTime);
    data.GetValue("m_fAnimationPlayTime", m_fAnimationPlayTime);
    data.GetValue("m_fFireFrameDelta", m_fFireFrameDelta);
    data.GetValue("m_fDamageDeltaTime", m_fDamageDeltaTime);
    data.GetValue("m_fFamesSinceLastFired", m_fFamesSinceLastFired);
    data.GetValue("m_fGunDamage", m_fGunDamage);
    data.GetValue("m_bBarrelToggle", m_bBarrelToggle);
    data.GetValue("m_iTargetState", m_eTargetState);
    return true;
}
