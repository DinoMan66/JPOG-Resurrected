// AShootingUnitComponent: saving and loading.
#include "AShootingUnitComponent.h"
#include "ASaveData.h"
#include "AUnitManager.h"

bool AShootingUnitComponent::Serialise(ASaveData& data)
{
    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_pTargetProxy);
    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_pShooterProxy);
    data.PutValue("Weapon", static_cast<int>(m_eWeapon));
    data.PutValue("AttackType", static_cast<int>(m_eAttackType));
    data.PutValue("PlayingRecoilAnim", m_bPlayingRecoilAnim);
    data.PutValue("RecoilAnimAngle", m_fRecoilAnimAngle);
    data.PutValue("RecoilAnimTime", m_fRecoilAnimTime);
    data.PutValue("ShootDistMin", m_fShootDistanceA);
    data.PutValue("ShootDistMax", m_fShootDistanceB);
    data.PutValue("ShootAngleLeft", m_fShootRangeA);
    data.PutValue("ShootAngleRight", m_fShootRangeC);
    data.PutValue("ShootAngleBase", m_fShootRangeB);
    data.PutValue("BulletsLeftInMag", m_iBulletsLeftInMag);
    data.PutValue("ReloadWait", m_fReloadWait);
    data.PutValue("Aiming", m_bAiming);
    data.PutValue("AimWait", m_fAimWait);
    data.PutValue("HitTarget", m_bHitTarget);
    data.PutValue("ShootType", static_cast<int>(m_eShootType));
    data.PutValue("TargetShot", m_bTargetShot);
    data.PutValue("TargetInvalid", m_bTargetInvalid);
    data.PutValue("PlayAnimations", m_bPlayAnimations);
    data.PutValue("PlayRecoilAnimation", m_bPlayRecoilAnimation);
    data.PutValue("TurnToFaceAim", m_bTurnToAim);
    data.PutValue("ShootAnimName", m_oShootAnimName);
    data.PutValue("ShootAngleLeft", m_fShootRangeA);
    data.PutValue("ShooterHandLocatorName", m_oShooterHandLocatorName);
    return true;
}

bool AShootingUnitComponent::Deserialise(ASaveData& data)
{
    int value;
    AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_pTargetProxy);
    AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_pShooterProxy);
    data.GetValue("Weapon", value);
    m_eWeapon = static_cast<Weapon>(value);
    data.GetValue("AttackType", value);
    m_eAttackType = static_cast<AUnit::UnitHurtType>(value);
    data.GetValue("PlayingRecoilAnim", m_bPlayingRecoilAnim);
    data.GetValue("RecoilAnimAngle", m_fRecoilAnimAngle);
    data.GetValue("RecoilAnimTime", m_fRecoilAnimTime);
    data.GetValue("ShootDistMin", m_fShootDistanceA);
    data.GetValue("ShootDistMax", m_fShootDistanceB);
    data.GetValue("ShootAngleLeft", m_fShootRangeA);
    data.GetValue("ShootAngleRight", m_fShootRangeC);
    data.GetValue("ShootAngleBase", m_fShootRangeB);
    data.GetValue("BulletsLeftInMag", m_iBulletsLeftInMag);
    data.GetValue("ReloadWait", m_fReloadWait);
    data.GetValue("Aiming", m_bAiming);
    data.GetValue("AimWait", m_fAimWait);
    data.GetValue("HitTarget", m_bHitTarget);
    data.GetValue("ShootType", value);
    m_eShootType = value;
    data.GetValue("TargetShot", m_bTargetShot);
    data.GetValue("TargetInvalid", m_bTargetInvalid);
    data.GetValue("PlayAnimations", m_bPlayAnimations);
    data.GetValue("PlayRecoilAnimation", m_bPlayRecoilAnimation);
    data.GetValue("TurnToFaceAim", m_bTurnToAim);
    data.GetValue("ShootAnimName", m_oShootAnimName);
    data.GetValue("ShootAngleLeft", m_fShootRangeA);
    SetAnimName(m_oShootAnimName);
    data.GetValue("ShooterHandLocatorName", m_oShooterHandLocatorName);
    return true;
}
