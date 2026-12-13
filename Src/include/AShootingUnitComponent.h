// AShootingUnitComponent (SimJP.exe): the weapon behaviour of a unit that shoots.
#ifndef ASHOOTINGUNITCOMPONENT_H
#define ASHOOTINGUNITCOMPONENT_H
#include "ASoundManager.h"
#include "TManagedPtr.h"
#include "AUnitComponent.h"
#include "AActiveUnit.h"

namespace AConstantTypes
{
enum eIntConstants { };
enum eFloatConstants { };
}

extern const AConstantTypes::eFloatConstants g_d084c8[];
extern const AConstantTypes::eFloatConstants g_d084b0[];
extern const AConstantTypes::eFloatConstants g_d08528[];
extern const AConstantTypes::eFloatConstants g_d08510[];
extern const AConstantTypes::eFloatConstants g_d084f8[];
extern const AConstantTypes::eFloatConstants g_d08540[];
extern const AConstantTypes::eIntConstants g_d08558[];

class AShootingUnitComponent : public AUnitComponent
{
    TOSHI_DECLARE_CLASS(AShootingUnitComponent)

public:
    enum Weapon { };

    __declspec(dllexport) AUnit* GetTarget() const
    {
        if (m_pTargetProxy != 0)
        {
            return m_pTargetProxy->m_pUnit;
        }
        return 0;
    }

private:
    void SetTargetShot(bool shot);
public:
    static float GetMaxRange(Weapon weapon);
    static float GetMinRange(Weapon weapon);
    static float GetRecoilTime(Weapon weapon);
    static float GetRecoilMagnitude(Weapon weapon);
    static float GetTimeToLoadRound(Weapon weapon);
    static float GetReloadWait(Weapon weapon);
    static int GetShotsPerClip(Weapon weapon);
    void SetTurnToAim(bool enable);
    void SetPlayRecoilAnimation(bool enable);
    void SetPlayAnimations(bool enable);
    bool IsPlayingRecoilAnim() const;
    bool HasTarget() const;
    bool IsTargetShot() const;
    Weapon GetWeapon() const;
private:
    AVisibleUnit* GetShooterUnit();
public:
    void SetAttackType(AUnit::UnitHurtType type);
    void SetShootDistance(float a, float b);
    void SetShootRange(float a, float b, float c);

private:
    static float __stdcall GetWeaponConstant(Weapon weapon, const AConstantTypes::eFloatConstants* const table);
    static int __stdcall GetWeaponConstant(Weapon weapon, const AConstantTypes::eIntConstants* const table);
    float GetWeaponConstant(const AConstantTypes::eFloatConstants* const table);
    int GetWeaponConstant(const AConstantTypes::eIntConstants* const table);

    /* 0x10 */ Toshi::TManagedPtr<AUnitProxy> m_pTargetProxy;
    /* 0x14 */ AUnitProxy* m_pShooterProxy;
    /* 0x18 */ unsigned char m_unk18[4];
    /* 0x1C */ Weapon m_eWeapon;
    /* 0x20 */ AUnit::UnitHurtType m_eAttackType;
    /* 0x24 */ bool m_bPlayingRecoilAnim;
    /* 0x28 */ unsigned char m_unk28[8];
    /* 0x30 */ float m_fShootDistanceA;
    /* 0x34 */ float m_fShootDistanceB;
    /* 0x38 */ float m_fShootRangeA;
    /* 0x3C */ float m_fShootRangeB;
    /* 0x40 */ float m_fShootRangeC;
    /* 0x44 */ unsigned char m_unk44[0x18];
    /* 0x5C */ bool m_bTargetShot;
    /* 0x5D */ unsigned char m_unk5D;
    /* 0x5E */ bool m_bPlayAnimations;
    /* 0x5F */ bool m_bPlayRecoilAnimation;
    /* 0x60 */ bool m_bTurnToAim;

public:
    static ASound::SFXID GetEmptyChamberSound(AShootingUnitComponent::Weapon weapon);
    static ASound::SFXID __stdcall GetReloadClipSound(Weapon weapon);
    static ASound::SFXID __stdcall GetLoadRoundSound(Weapon weapon);
    void ResetTargetShot();
    static ASound::SFXID GetFireRoundSound(AShootingUnitComponent::Weapon weapon);
};

#endif
