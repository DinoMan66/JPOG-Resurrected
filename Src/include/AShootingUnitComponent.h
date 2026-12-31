// AShootingUnitComponent (SimJP.exe): the weapon behaviour of a unit that shoots.
#ifndef ASHOOTINGUNITCOMPONENT_H
#define ASHOOTINGUNITCOMPONENT_H
#include "ASoundManager.h"
#include "TManagedPtr.h"
#include "AUnitComponent.h"
#include "AActiveUnit.h"

#include "AConstants.h"


class AShootingUnitComponent : public AUnitComponent
{
    friend class AMiniGameState;

    TOSHI_DECLARE_CLASS(AShootingUnitComponent)

public:
    AShootingUnitComponent();
    virtual ~AShootingUnitComponent();

protected:
    // one entry per weapon: the constants AConstantTypes looks up
    static const Toshi::TCString m_scoSniperRifleModelName;
    static const Toshi::TCString m_scoTazerModelName;
    static const AConstantTypes::eFloatConstants s_caMinRange[6];
    static const AConstantTypes::eFloatConstants s_caMaxRange[6];
    static const AConstantTypes::eFloatConstants s_caTimeToLoadRound[6];
    static const AConstantTypes::eFloatConstants s_caRecoilMagnitude[6];
    static const AConstantTypes::eFloatConstants s_caRecoilTime[6];
    static const AConstantTypes::eFloatConstants s_caReloadWait[6];
    static const AConstantTypes::eIntConstants s_caShotsPerClip[6];

public:
    enum Weapon { };
    enum ShootType { };

    void SetWeaponOwner(AUnit& unit);
    void SetWeaponOwner(AUnit& unit, Toshi::TPCString& locatorName);

    __declspec(dllexport) AUnit* GetTarget() const
    {
        return m_pTargetProxy == 0 ? 0 : m_pTargetProxy->GetUnit();
    }

private:
    __declspec(dllexport) void SetTargetShot(bool shot)
    {
        m_bTargetShot = shot;
    }
public:
    __declspec(dllexport) static float GetMaxRange(Weapon weapon)
    {
        return GetWeaponConstant(weapon, s_caMaxRange);
    }
    __declspec(dllexport) static float GetMinRange(Weapon weapon)
    {
        return GetWeaponConstant(weapon, s_caMinRange);
    }
    __declspec(dllexport) static float GetRecoilTime(Weapon weapon)
    {
        return GetWeaponConstant(weapon, s_caRecoilTime);
    }
    __declspec(dllexport) static float GetRecoilMagnitude(Weapon weapon)
    {
        return GetWeaponConstant(weapon, s_caRecoilMagnitude);
    }
    __declspec(dllexport) static float GetTimeToLoadRound(Weapon weapon)
    {
        return GetWeaponConstant(weapon, s_caTimeToLoadRound);
    }
    __declspec(dllexport) static float GetReloadWait(Weapon weapon)
    {
        return GetWeaponConstant(weapon, s_caReloadWait);
    }
    __declspec(dllexport) static int GetShotsPerClip(Weapon weapon)
    {
        return GetWeaponConstant(weapon, s_caShotsPerClip);
    }
    __declspec(dllexport) void SetTurnToAim(bool enable)
    {
        m_bTurnToAim = enable;
    }
    __declspec(dllexport) void SetPlayRecoilAnimation(bool enable)
    {
        m_bPlayRecoilAnimation = enable;
    }
    __declspec(dllexport) void SetPlayAnimations(bool enable)
    {
        m_bPlayAnimations = enable;
    }
    __declspec(dllexport) bool IsPlayingRecoilAnim() const
    {
        return m_bPlayingRecoilAnim;
    }
    __declspec(dllexport) bool HasTarget() const
    {
        return GetTarget() != 0;
    }
    __declspec(dllexport) bool IsTargetShot() const
    {
        return m_bTargetShot;
    }
    __declspec(dllexport) Weapon GetWeapon() const
    {
        return m_eWeapon;
    }
private:
    AVisibleUnit* GetShooterUnit();
public:
    void SetAttackType(AUnit::UnitHurtType type);
    void RemoveWeaponOwner();
    void SetShootDistance(float a, float b);
    void SetShootRange(float a, float b, float c);

private:
    static float __stdcall GetWeaponConstant(Weapon weapon, const AConstantTypes::eFloatConstants* const table);
    static int __stdcall GetWeaponConstant(Weapon weapon, const AConstantTypes::eIntConstants* const table);
    float GetWeaponConstant(const AConstantTypes::eFloatConstants* const table);
    int GetWeaponConstant(const AConstantTypes::eIntConstants* const table);

    /* 0x10 */ Toshi::TManagedPtr<AUnitProxy> m_pTargetProxy;
    /* 0x14 */ Toshi::TManagedPtr<AUnitProxy> m_pShooterProxy;
    /* 0x18 */ AAnimatableObject* m_pWeaponObject; // name: guess (attached to the shooter, detached by RemoveWeaponOwner)
    /* 0x1C */ Weapon m_eWeapon;
    /* 0x20 */ AUnit::UnitHurtType m_eAttackType;
    /* 0x24 */ bool m_bPlayingRecoilAnim;
    /* 0x28 */ float m_fRecoilAnimAngle;         // name: string "RecoilAnimAngle"
    /* 0x2C */ float m_fRecoilAnimTime;          // name: string "RecoilAnimTime"
    /* 0x30 */ float m_fShootDistanceA;
    /* 0x34 */ float m_fShootDistanceB;
    /* 0x38 */ float m_fShootRangeA;
    /* 0x3C */ float m_fShootRangeC;
    /* 0x40 */ float m_fShootRangeB;
    /* 0x44 */ int m_iBulletsLeftInMag;          // name: string "BulletsLeftInMag"
    /* 0x48 */ float m_fReloadWait;              // name: string "ReloadWait"
    /* 0x4C */ bool m_bAiming;                   // name: string "Aiming"
    /* 0x4D */ unsigned char m_unk4D[3];
    /* 0x50 */ float m_fAimWait;                 // name: string "AimWait"
    /* 0x54 */ bool m_bHitTarget;                // name: string "HitTarget"
    /* 0x58 */ int m_eShootType;                 // name: string "ShootType"
    /* 0x5C */ bool m_bTargetShot;
    /* 0x5D */ bool m_bTargetInvalid;            // name: string "TargetInvalid"
    /* 0x5E */ bool m_bPlayAnimations;
    /* 0x5F */ bool m_bPlayRecoilAnimation;
    /* 0x60 */ bool m_bTurnToAim;

public:
    static ASound::SFXID GetEmptyChamberSound(AShootingUnitComponent::Weapon weapon);
    static ASound::SFXID __stdcall GetReloadClipSound(Weapon weapon);
    static ASound::SFXID __stdcall GetLoadRoundSound(Weapon weapon);
    void ResetTargetShot();
    static ASound::SFXID GetFireRoundSound(AShootingUnitComponent::Weapon weapon);

private:
    static const Toshi::TCString m_scoShooterBaseAnim;
    static const Toshi::TCString m_scoShooterLeftAnim;
    static const Toshi::TCString m_scoShooterRightAnim;
    static const Toshi::TCString m_scoShooterRelaxAnim;
    static const Toshi::TCString m_scoShooterRecoilAnim;
    static const Toshi::TCString m_scoShooterHandLocatorName;

protected:
    void SetAnimName(const Toshi::TCString& name);

private:
    /* 0x64 */ Toshi::TCString m_oShootAnimName;    // name: string "ShootAnimName"
    /* 0x6C */ float m_unk6C;
    /* 0x70 */ Toshi::TCString m_oBaseAnimName;     // names: caller (SetAnimName adds m_scoShooterBaseAnim ... m_scoShooterRecoilAnim)
    /* 0x78 */ Toshi::TCString m_oLeftAnimName;
    /* 0x80 */ Toshi::TCString m_oRightAnimName;
    /* 0x88 */ Toshi::TCString m_oRelaxAnimName;
    /* 0x90 */ Toshi::TCString m_oRecoilAnimName;
    /* 0x98 */ Toshi::TPCString m_oShooterHandLocatorName; // name: string "ShooterHandLocatorName"
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual void PostDeserialiseLink();

protected:
    virtual void Imp_UpdateControl(float);

public:
    void SetWeapon(Weapon);

private:
    void Update(float);

public:
    void CmdShootUnit(AUnit *, Weapon, ShootType);

private:
    void PlaySound(ASound::SFXID);
    void ReloadWeapon();
    void AttachWeaponToUnit();

private:
    float GetWeaponDamage(float, AUnit&, Weapon);
};

#endif
