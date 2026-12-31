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

extern float g_8c50a0;      // the vision range of a turret

ATurretComponent::ATurretComponent()
    : m_eControlState(0),
      m_iTurretState(0),
      m_unk9C(2),
      m_bFollowTarget(true),
      m_fMaxIdleTime(0.0f),
      m_fIdleTime(0.0f),
      m_fAnimationWaitTime(4.0f),
      m_fAnimationPlayTime(0.0f),
      m_fFireFrameDelta(5.0f),
      m_fDamageDeltaTime(m_fDamageRate),
      m_fFamesSinceLastFired(0.0f),
      m_fGunDamage(0.0f),
      m_bBarrelToggle(false),
      m_unkD8(0),
      m_unkDC(0),
      m_unkE0(0),
      m_unkE4(0),
      m_unkE8(0.0f),
      m_unkEC(0.0f),
      m_unkF0(0.0f),
      m_unkF4(0.0f),
      m_unkF8(0.0f),
      m_eTargetState(1),
      m_fBulletsLeft(0.0f),
      m_unk104(true),
      m_unk105(0),
      m_unk106(0),
      m_unk107(0),
      m_unk108(0.0f),
      m_unk10C(0),
      m_unk110(0),
      m_unk124(false),
      m_unk128(0.0f),
      m_unk12C(0.0f),
      m_unk130(0.0f)
{
    m_fVisionRange = g_8c50a0;
    m_fVisionRangeSquared = g_8c50a0 * g_8c50a0;
}
