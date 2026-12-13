// ATurretComponent (SimJP.exe): a gun turret.
#ifndef ATURRETCOMPONENT_H
#define ATURRETCOMPONENT_H
#include "AAccessorTable.h"
#include "ASecurityCameraComponent.h"
#include "TVector.h"

class AAccessorTable;
class AUnit;

extern unsigned char g_8b6b50[];
extern float g_8c50a4;

class PPropertyValue;

class ASaveData;
class ATurretComponent : public ASecurityCameraComponent
{
public:

    TOSHI_DECLARE_CLASS(ATurretComponent)

private:
    class AAnimatableObject* GetOwnerAnimation();
    class AAnimatableObject* GetGunAnimation();

protected:
    virtual void DebugRender();
    virtual void SetFollowTarget(AUnit* target);
    virtual void LookAtTarget(const Toshi::TVector3& target);
    bool CanFireGun();
public:
    static AAccessorTable* StaticGetAccessorTable();
public:
    const float& GetBulletsLeft();
    const Toshi::TVector2& GetFacing2D();
    Toshi::TVector3 GetFacing();
    void SetState_AutoControlled();
    void SetState_UserControlled();
    virtual void CanChangeTargetState(bool& visible, bool& enabled);
    const Toshi::TQuaternion& GetQuat();

private:
    /* 0x94 */ int m_eControlState;
    /* 0x98 */ int m_iTurretState;
    /* 0x9C */ unsigned char m_unk9C[4];
    /* 0xA0 */ bool m_bFollowTarget;
    /* 0xA1 */ unsigned char m_unkA1[3];
    /* 0xA4 */ float m_fMaxIdleTime;
    /* 0xA8 */ float m_fIdleTime;
    /* 0xAC */ Toshi::TVector2 m_vInitialFacing;
    /* 0xB4 */ float m_fAnimationWaitTime;
    /* 0xB8 */ float m_fAnimationPlayTime;
    /* 0xBC */ float m_fFireFrameDelta;
    /* 0xC0 */ float m_fDamageDeltaTime;
    /* 0xC4 */ float m_fFamesSinceLastFired;
    /* 0xC8 */ float m_fGunDamage;
    /* 0xCC */ bool m_bBarrelToggle;
    /* 0xCD */ unsigned char m_unkCD[0x2F];
    static float m_fDamageRate;
    /* 0xFC */ int m_eTargetState;
    /* 0x100 */ float m_fBulletsLeft;
    /* 0x104 */ bool m_unk104;
    /* 0x105 */ unsigned char m_unk105[0xF];
    /* 0x114 */ Toshi::TQuaternion m_oQuat;

public:
    virtual void GetTargetState(PPropertyValue& value);

public:
    bool CanControlGun();

public:
    virtual void CanSetControlTurretState(bool&, bool&);

public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    static AAccessorTable sm_oAccessorTable;

protected:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
};

#endif
