// AShootingUnitComponent: the shooter, its weapon and its animations.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AShootingUnitComponent.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ALocatorSet.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "TSystem.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AShootingUnitComponent::AShootingUnitComponent()
    : AUnitComponent(true), m_pWeaponObject(0), m_eWeapon(static_cast<Weapon>(0)), m_eAttackType(static_cast<AUnit::UnitHurtType>(3)),
      m_bPlayingRecoilAnim(false), m_fRecoilAnimAngle(0.0f), m_fRecoilAnimTime(0.0f), m_fShootDistanceA(5.0f), m_fShootDistanceB(20.0f),
      m_fShootRangeA(0.0f), m_fShootRangeC(0.0f), m_fShootRangeB(0.0f), m_iBulletsLeftInMag(0), m_fReloadWait(0.0f), m_bAiming(false),
      m_fAimWait(0.0f), m_bHitTarget(false), m_eShootType(0), m_bTargetShot(false), m_bPlayAnimations(true), m_bPlayRecoilAnimation(false),
      m_bTurnToAim(false), m_oShootAnimName(""), m_unk6C(0.0f)
{
}

AShootingUnitComponent::~AShootingUnitComponent()
{
    delete m_pWeaponObject;
}

void AShootingUnitComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AUnitComponent::Initialise(unit, properties);
    SetAnimName("Hel");
    m_oShooterHandLocatorName = Toshi::TSystem::GetCStringPool()->Get(m_scoShooterHandLocatorName);
    SetWeaponOwner(unit);
}

void AShootingUnitComponent::SetWeaponOwner(AUnit& unit, Toshi::TPCString& locatorName)
{
    if (!locatorName->IsEmpty())
    {
        m_oShooterHandLocatorName = locatorName;
    }
    SetWeaponOwner(unit);
}

void AShootingUnitComponent::SetWeaponOwner(AUnit& unit)
{
    RemoveWeaponOwner();
    m_pShooterProxy = unit.m_oProxy;
    if (m_bPlayAnimations)
    {
        GetShooterUnit()->GetAnimatableObject()->PlayAnim(static_cast<OBJECT_ANIM_STATES>(4), m_oRelaxAnimName, true, false);
    }
    AttachWeaponToUnit();
}

void AShootingUnitComponent::CmdShootUnit(AUnit* target, Weapon weapon, ShootType type)
{
    if (weapon == 0)
    {
        weapon = static_cast<Weapon>(1);
    }
    m_pTargetProxy = target->m_oProxy;
    m_bTargetShot = false;
    ReloadWeapon();
    m_eShootType = type;
    SetWeapon(weapon);
}

void AShootingUnitComponent::SetAnimName(const Toshi::TCString& name)
{
    m_oShootAnimName = static_cast<const char*>(name);
    m_oBaseAnimName = m_oShootAnimName;
    m_oBaseAnimName.Concat(m_scoShooterBaseAnim, -1);
    m_oLeftAnimName = m_oShootAnimName;
    m_oLeftAnimName.Concat(m_scoShooterLeftAnim, -1);
    m_oRightAnimName = m_oShootAnimName;
    m_oRightAnimName.Concat(m_scoShooterRightAnim, -1);
    m_oRelaxAnimName = m_oShootAnimName;
    m_oRelaxAnimName.Concat(m_scoShooterRelaxAnim, -1);
    m_oRecoilAnimName = m_oShootAnimName;
    m_oRecoilAnimName.Concat(m_scoShooterRecoilAnim, -1);
}

void AShootingUnitComponent::PlaySound(ASound::SFXID sound)
{
    if (sound == 0x302)
    {
        sound = static_cast<ASound::SFXID>(0x2D6);
    }
    g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound3D(sound, GetShooterUnit()->GetSteer().GetPosition());
}

void AShootingUnitComponent::ReloadWeapon()
{
    ASound::SFXID sound;
    switch (m_iBulletsLeftInMag)
    {
    case 0:
        m_fReloadWait = 999.0f;
        sound = GetEmptyChamberSound(m_eWeapon);
        break;
    case 1:
        m_iBulletsLeftInMag = GetShotsPerClip(m_eWeapon);
        m_fReloadWait = GetReloadWait(m_eWeapon);
        sound = GetReloadClipSound(m_eWeapon);
        break;
    default:
        m_iBulletsLeftInMag = GetShotsPerClip(m_eWeapon);
        m_fReloadWait = GetTimeToLoadRound(m_eWeapon);
        sound = GetLoadRoundSound(m_eWeapon);
        break;
    }
    PlaySound(sound);
}

void AShootingUnitComponent::AttachWeaponToUnit()
{
    AVisibleUnit* shooter = GetShooterUnit();
    if (m_pWeaponObject && shooter && !m_pWeaponObject->IsAttached())
    {
        AAnimatableObject* object = shooter->GetAnimatableObject();
        ALocator* hand = object->GetLocatorSet()->GetLocator(*m_oShooterHandLocatorName);
        if (hand)
        {
            m_pWeaponObject->AttachToUnit(object, hand, 0);
        }
    }
}

void AShootingUnitComponent::Imp_UpdateControl(float deltaTime)
{
    if (GetShooterUnit())
    {
        Update(deltaTime);
    }
}

void AShootingUnitComponent::PostDeserialiseLink()
{
    Weapon weapon = m_eWeapon;
    SetWeapon(static_cast<Weapon>(0));
    SetWeapon(weapon);
}

// The rifle models are only for the hands of a shooter: 1, 2 and 5 are rifles, 3 is the tazer
void AShootingUnitComponent::SetWeapon(Weapon weapon)
{
    if (weapon != m_eWeapon)
    {
        delete m_pWeaponObject;
        m_pWeaponObject = 0;
        switch (weapon)
        {
        case 0:
            break;
        case 1:
        case 2:
        case 5:
            m_pWeaponObject = AAnimatableObject::LoadAnimatableObject(m_scoSniperRifleModelName, static_cast<AFadeDist::Type>(3), true);
            break;
        case 3:
            m_pWeaponObject = AAnimatableObject::LoadAnimatableObject(m_scoTazerModelName, static_cast<AFadeDist::Type>(3), true);
            break;
        }
        m_eWeapon = weapon;
        if (weapon == 0)
        {
            m_iBulletsLeftInMag = 0;
        }
        else
        {
            m_iBulletsLeftInMag = GetWeaponConstant(weapon, s_caShotsPerClip);
            SetShootDistance(GetWeaponConstant(m_eWeapon, s_caMinRange), GetWeaponConstant(m_eWeapon, s_caMaxRange));
        }
    }
    AttachWeaponToUnit();
}
