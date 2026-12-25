// AShootingUnitComponent: the weapon behaviour of a unit that shoots.
#include "AShootingUnitComponent.h"
#include "TNewDelete.h"

extern int g_8c54c0[];

extern float g_8c49a0[];

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AShootingUnitComponent)
















AVisibleUnit* AShootingUnitComponent::GetShooterUnit()
{
    AVisibleUnit* shooter = 0;
    if (m_pShooterProxy != 0)
    {
        shooter = static_cast<AVisibleUnit*>(m_pShooterProxy.Get()->m_pUnit);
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
    m_fShootRangeC = c;
    m_fShootRangeB = b;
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
    switch (weapon)
    {
    case 5:
        sound = (ASound::SFXID)0x2E6;
        break;
    case 1:
    case 2:
        sound = (ASound::SFXID)0x2E3;
        break;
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

void AShootingUnitComponent::RemoveWeaponOwner()
{
    if (m_pWeaponObject && m_pWeaponObject->IsAttached())
    {
        m_pWeaponObject->DetachFromUnit(0);
    }
    m_pShooterProxy = 0;
}

float AShootingUnitComponent::GetWeaponDamage(float damage, AUnit& target, Weapon weapon)
{
    switch (weapon)
    {
    case 1:
        return target.GetTrait(0) * damage;
    case 2:
        return AUnit::DAMAGE_INFINITE;
    case 3:
        return AUnit::DAMAGE_INFINITE;
    case 5:
        return 0.0f;
    }
    return 0.0f;
}
