// ATurretComponent (SimJP.exe): a gun turret.
#ifndef ATURRETCOMPONENT_H
#define ATURRETCOMPONENT_H
#include "AAccessorTable.h"
#include "ASecurityCameraComponent.h"
#include "TVector.h"
#include "TInputInterface.h"

class ALocator;
class AServoMotor;

class AAccessorTable;
class AUnit;

extern AAccessorTable g_8b6b50;
extern float g_8c50a4;

class PPropertyValue;

class ASaveData;
class ATurretComponent : public ASecurityCameraComponent
{
public:
    void TurnTurret(const float& amount);
    void PitchTurret(const float& amount);
    bool FireTurret(Toshi::TInputInterface::EventType type);

    TOSHI_DECLARE_CLASS(ATurretComponent)

public:
    virtual ~ATurretComponent();

public:
    // Values of m_iTurretState. names: caller (Update_AIControlled runs the function for each)
    enum TurretState
    {
        TURRET_SUBMERGED = 0,
        TURRET_EMERGING = 1,
        TURRET_IDLE = 2,
        TURRET_TARGETTING = 3,
        TURRET_FIRING = 4,
        TURRET_SUBMERGING = 5,
        TURRET_PREPARE_TO_SUBMERGE = 6
    };

    ATurretComponent();

private:
    void PlayFireSound();
    void PlayEchoSound();
    class AAnimatableObject* GetOwnerAnimation();
    class AAnimatableObject* GetGunAnimation();

protected:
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
    bool RaiseTurret();
    bool LowerTurret();
    const Toshi::TQuaternion& GetQuat();

private:
    /* 0x94 */ int m_eControlState;
    /* 0x98 */ int m_iTurretState;
    /* 0x9C */ int m_unk9C;                             // 2 at first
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
    /* 0xCD */ unsigned char m_unkCD[0x3];
    /* 0xD0 */ Toshi::TManagedPtr<AUnitProxy> m_pMuzzleFlashA;      // names: caller (HideMuzzleFlashs hides both units)
    /* 0xD4 */ Toshi::TManagedPtr<AUnitProxy> m_pMuzzleFlashB;
    /* 0xD8 */ ALocator* m_unkD8;
    /* 0xDC */ ALocator* m_unkDC;
    /* 0xE0 */ ALocator* m_unkE0;
    /* 0xE4 */ ALocator* m_unkE4;
    /* 0xE8 */ float m_unkE8;
    /* 0xEC */ float m_unkEC;
    /* 0xF0 */ float m_unkF0;
    /* 0xF4 */ float m_unkF4;
    /* 0xF8 */ float m_unkF8;
    static float m_fDamageRate;
    static const Toshi::TCString m_sTurretUnitName;
    static const Toshi::TCString m_sMuzzleFlashUnitName;
    static const Toshi::TCString m_sTurrentEmergAnimation;
    static const Toshi::TCString m_sTurrentSubmergAnimation;
    static const Toshi::TCString m_sDoorOpenAnimation;
    static const Toshi::TCString m_sDoorCloseAnimation;
    static const Toshi::TCString m_sForcedOpenAnimation;
    /* 0xFC */ int m_eTargetState;
    /* 0x100 */ float m_fBulletsLeft;
    /* 0x104 */ bool m_unk104;
    /* 0x105 */ unsigned char m_unk105;
    /* 0x106 */ unsigned char m_unk106;
    /* 0x107 */ unsigned char m_unk107;
    /* 0x108 */ float m_unk108;
    /* 0x10C */ AServoMotor* m_unk10C;
    /* 0x110 */ AServoMotor* m_unk110;
    /* 0x114 */ Toshi::TQuaternion m_oQuat;


public:
    bool CanControlGun();
    void StopServoMotorSounds();


public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    static AAccessorTable sm_oAccessorTable;

protected:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

private:
    /* 0x124 */ bool m_unk124;
    /* 0x128 */ float m_unk128;
    /* 0x12C */ float m_unk12C;
    /* 0x130 */ float m_unk130;

public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual void OnPostCreate();

protected:
    virtual void PostDeserialiseLink();

protected:
    virtual void Imp_UpdateControl(float);

protected:
    virtual void CreateCameraObject();

    // virtual functions in the original vtable order
public:
    virtual void GetTargetState(PPropertyValue& value);
    virtual void CanChangeTargetState(bool& visible, bool& enabled);
    virtual void ModifyTargetState(const PPropertyValue&);
    virtual void CanSetControlTurretState(bool&, bool&);
    virtual void ControlTurret(const PPropertyValue&);
protected:
    virtual void CreateMuzzleFlashObject();
    virtual void AttachTurretToParent();
    virtual void PlayEmergAnimations(float);
    virtual void PlaySubmergAnimations(float);
    virtual void ForceEmergedAnimations();
    virtual void Update_AIControlled(float);
    virtual void Update_UserControlled(float);
    virtual void DoIdleState(float);
    virtual void DoTargettingState(float);
    virtual void DoFiringState(float);
    virtual void DoUserControlledFiringState(float);
    virtual void DoSubmergedState(float);
    virtual void DoGunEmergingState(float, float const &);
    virtual void DoPrepareToSubmergeState(float);
    virtual bool FollowTarget(float);
    virtual bool TryToFindValidTarget();
    virtual void DebugRender();
    virtual void AlignTurret();
    virtual void FireGun();
    virtual void EjectShell();
    virtual void HideMuzzleFlashs(bool);

private:
    void PlayEmergeSound(bool);

private:
    float GetRandomSilenceTime();
    float GetRandomBurstTime();
};

#endif
