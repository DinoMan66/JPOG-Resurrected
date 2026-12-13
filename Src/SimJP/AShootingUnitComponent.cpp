// AShootingUnitComponent: the weapon behaviour of a unit that shoots.
#include "AShootingUnitComponent.h"
#include "TNewDelete.h"

extern int g_8c54c0[];

extern float g_8c49a0[];

TOSHI_DEFINE_CLASS_FUNCTIONS(AShootingUnitComponent)

void AShootingUnitComponent::SetTargetShot(bool shot)
{
    m_bTargetShot = shot;
}

float AShootingUnitComponent::GetMaxRange(Weapon weapon)
{
    return GetWeaponConstant(weapon, g_d084c8);
}

float AShootingUnitComponent::GetMinRange(Weapon weapon)
{
    return GetWeaponConstant(weapon, g_d084b0);
}

float AShootingUnitComponent::GetRecoilTime(Weapon weapon)
{
    return GetWeaponConstant(weapon, g_d08528);
}

float AShootingUnitComponent::GetRecoilMagnitude(Weapon weapon)
{
    return GetWeaponConstant(weapon, g_d08510);
}

float AShootingUnitComponent::GetTimeToLoadRound(Weapon weapon)
{
    return GetWeaponConstant(weapon, g_d084f8);
}

float AShootingUnitComponent::GetReloadWait(Weapon weapon)
{
    return GetWeaponConstant(weapon, g_d08540);
}

int AShootingUnitComponent::GetShotsPerClip(Weapon weapon)
{
    return GetWeaponConstant(weapon, g_d08558);
}

void AShootingUnitComponent::SetTurnToAim(bool enable)
{
    m_bTurnToAim = enable;
}

void AShootingUnitComponent::SetPlayRecoilAnimation(bool enable)
{
    m_bPlayRecoilAnimation = enable;
}

void AShootingUnitComponent::SetPlayAnimations(bool enable)
{
    m_bPlayAnimations = enable;
}

bool AShootingUnitComponent::IsPlayingRecoilAnim() const
{
    return m_bPlayingRecoilAnim;
}

bool AShootingUnitComponent::HasTarget() const
{
    return GetTarget() != 0;
}

bool AShootingUnitComponent::IsTargetShot() const
{
    return m_bTargetShot;
}

AShootingUnitComponent::Weapon AShootingUnitComponent::GetWeapon() const
{
    return m_eWeapon;
}

AVisibleUnit* AShootingUnitComponent::GetShooterUnit()
{
    AVisibleUnit* shooter = 0;
    if (m_pShooterProxy != 0)
    {
        shooter = static_cast<AVisibleUnit*>(m_pShooterProxy->m_pUnit);
    }
    return shooter;
}

void AShootingUnitComponent::SetAttackType(AUnit::UnitHurtType type)
{
    m_eAttackType = type;
}

void AShootingUnitComponent::SetShootDistance(float a, float b)
{
    m_fShootDistanceA = a;
    m_fShootDistanceB = b;
}

void AShootingUnitComponent::SetShootRange(float a, float b, float c)
{
    m_fShootRangeA = a;
    m_fShootRangeB = b;
    m_fShootRangeC = c;
}

ASound::SFXID AShootingUnitComponent::GetEmptyChamberSound(AShootingUnitComponent::Weapon weapon)
{
    ASound::SFXID sound = (ASound::SFXID)-1;
    if (weapon == 1 || weapon == 2 || weapon == 5)
    {
        sound = (ASound::SFXID)0x2E5;
    }
    return sound;
}

ASound::SFXID AShootingUnitComponent::GetFireRoundSound(AShootingUnitComponent::Weapon weapon)
{
    ASound::SFXID sound = (ASound::SFXID)-1;
    if (weapon == 5)
    {
        sound = (ASound::SFXID)0x2E6;
    }
    else if (weapon == 1 || weapon == 2)
    {
        sound = (ASound::SFXID)0x2E3;
    }
    return sound;
}

float __stdcall AShootingUnitComponent::GetWeaponConstant(Weapon weapon, const AConstantTypes::eFloatConstants* const constants)
{
    return g_8c49a0[constants[weapon]];
}

int __stdcall AShootingUnitComponent::GetWeaponConstant(Weapon weapon, const AConstantTypes::eIntConstants* const constants)
{
    return g_8c54c0[constants[weapon]];
}

int AShootingUnitComponent::GetWeaponConstant(const AConstantTypes::eIntConstants* const table)
{
    return GetWeaponConstant(m_eWeapon, table);
}

float AShootingUnitComponent::GetWeaponConstant(const AConstantTypes::eFloatConstants* const table)
{
    return GetWeaponConstant(m_eWeapon, table);
}

ASound::SFXID __stdcall AShootingUnitComponent::GetReloadClipSound(AShootingUnitComponent::Weapon weapon)
{
    ASound::SFXID sound = (ASound::SFXID)-1;
    if (weapon == 1 || weapon == 2 || weapon == 5)
    {
        sound = (ASound::SFXID)0x2E4;
    }
    return sound;
}

ASound::SFXID __stdcall AShootingUnitComponent::GetLoadRoundSound(AShootingUnitComponent::Weapon weapon)
{
    ASound::SFXID sound = (ASound::SFXID)-1;
    if (weapon == 1 || weapon == 2 || weapon == 5)
    {
        sound = (ASound::SFXID)0x2E4;
    }
    return sound;
}

void AShootingUnitComponent::ResetTargetShot()
{
    m_pTargetProxy = NULL;
    m_bTargetShot = false;
}
