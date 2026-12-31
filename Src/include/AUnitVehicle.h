// AUnitVehicle (SimJP.exe): a drivable jeep.
#ifndef AUNITVEHICLE_H
#define AUNITVEHICLE_H
#include "AUnitStaff.h"
#include "AAnimParticleLibrary.h"

class ALocator;

class ALensFlareLocatorParticles;
class AFireParticles;
class ASmokeParticles;
class ASplashParticles;

class AUnitVehicle : public AUnitStaff
{
    friend class AVisSafariComponent;
    TOSHI_DECLARE_CLASS(AUnitVehicle)

public:
    static AUnitOrders* __stdcall StaticGetOrders();
    virtual AUnitOrders* GetOrders();

private:
    static float m_fMinHornBeepDelta;

protected:
    static void __stdcall InsertOrders();
    static AUnitOrders* ms_poUnitOrders;    // own copy of the unit orders, built on first use

public:
    AUnitVehicle();
    virtual ~AUnitVehicle();
private:
    void CheckForTrees();
    void ResetMinMailSpamTime();
    bool HasMinMailSpamTimeElapsed();
    void ResetBatteryLife();
    void RemoveFlag(unsigned char flag);
    bool IsFlag(unsigned char flag);
    void SetFlag(unsigned char flag);
    void CleanupBreakDownAesthetics();
    void StartBreakDownAesthetics();
    enum InactiveReason { INACTIVE_REASON_BROKEN_DOWN = 2 };
    void PlaySound_EngineStart();
    void PlaySound_Horn();
    void PlaySound_Explosion();
public:
    void SignalGarageDoor(bool open);
    float GetNormalisedFuelLeft();
    virtual bool IsSerialiseable();
    virtual bool Serialise(ASaveData& data);
    bool SoundState_IsEngineRunning();
    int GetInactiveReason();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) ALocator* GetVisitorAttachPoint()
    {
        return m_pVisitorAttachPoint;
    }
    bool HasBeenRemoved();
    bool IsAtDepot();
    void RepairJeep();
    void SetFullHealth();
    float GetNormalisedHealth();
    const float& GetUnitHealth();
    bool AreRearTyresOnGround();
    bool AreFrontTyresOnGround();
    void MakeJeepExplode();
    AUnitComponent* GetOwnerComponent();
    void SetOwnerComponent(AUnitComponent* component);
    virtual bool IsUserControlAllowed() const;
    virtual void AllowUserControl(bool allow);
    bool ExecuteOrder_JumpToSafariDepot();
    void SetState_TRexAttack();
    void SoundState_StartEngine();
    void ActivateJeepRemoveState();
    bool IsUnitBegingRescuedByVehicle(AUnit* unit);
    bool FinishedBurning();

public:
    bool ExecuteOrder_Move();
    bool ExecuteOrder_DriveControlOrder();
    bool IsOrderAllowed_DriveControlOrder();
    bool IsJeepInactive();
private:
    void ExplodeJeep();

private:

    /* 0x80 */ unsigned char m_ucVehicleFlags;
    /* 0x81 */ unsigned char m_unk81[0x3];
    /* 0x84 */ float m_fStateDuration;
    /* 0x88 */ signed char m_cJeepState;
    /* 0x89 */ unsigned char m_unk89[0x3];
    /* 0x8C */ float m_fSmokeIntensity;
    /* 0x90 */ float m_fFireIntensity;
    /* 0x94 */ float m_fSkinTransition;
    /* 0x98 */ float m_fUnk98;
    /* 0x9C */ float m_fHealth;
    /* 0xA0 */ bool m_bUserControlAllowed;
    /* 0xA1 */ unsigned char m_unkA1[0x3];
    /* 0xA4 */ ALocator* m_pVisitorAttachPoint;
    /* 0xA8 */ ALocator* m_unkA8;
    /* 0xAC */ ALocator* m_unkAC;
    /* 0xB0 */ ALocator* m_unkB0;
    /* 0xB4 */ AVisibleUnit* m_apWheels[4];              // name: guess (LoadWheel makes them)
    /* 0xC4 */ float m_fWheelTurn;
    /* 0xC8 */ ASplashParticles* m_apWheelParticles[4];         // name: caller (Imp_UpdateAesthetics stops them)
    /* 0xD8 */ int m_unkD8;
    /* 0xDC */ int m_unkDC;
    /* 0xE0 */ int m_unkE0;
    /* 0xE4 */ int m_unkE4;
    /* 0xE8 */ int m_iDoorSignal;
    /* 0xEC */ ASplashParticles* m_pSmokeSplash;    // name: caller (CreateSmokeParticles)
    /* 0xF0 */ ASmokeParticles* m_pSmokeParticles;
    /* 0xF4 */ AFireParticles* m_pFireParticles;
    /* 0xF8 */ float m_unkF8;
    /* 0xFC */ float m_unkFC;
    /* 0x100 */ ALensFlareLocatorParticles* m_pParticles;
    /* 0x104 */ float m_fBatteryLife;
    /* 0x108 */ AUnitComponent* m_pOwnerComponent;
    /* 0x10C */ float m_fTimeSinceHorn;            // names: caller (BeepHorn)
    /* 0x110 */ float m_fHornInterval;
    /* 0x114 */ int m_iNumFireParticles;                         // names: strings (OnCreate)
    /* 0x118 */ int m_iNumSmokeParticles;
    /* 0x11C */ int m_iNumSmoulderParticles;
    /* 0x120 */ int m_iInactiveReason;
    /* 0x124 */ int m_iEngineState;
    /* 0x128 */ int m_iEngineSound;
    /* 0x12C */ int m_iEngineRunningSound;
    /* 0x130 */ float m_unk130;
    /* 0x134 */ bool m_unk134;
    /* 0x135 */ bool m_bTRexAttack;
    /* 0x136 */ unsigned char m_unk136;
    /* 0x137 */ unsigned char m_unk137[0x1];
    /* 0x138 */ float m_fMinMailSpamTime;
    /* 0x13C */ int m_unk13C;
    /* 0x140 */ float m_unk140;
    /* 0x144 */ bool m_bFrontLeftOnGround;
    /* 0x145 */ unsigned char m_unk145[0x3];
    /* 0x148 */ int m_unk148;
    /* 0x14C */ float m_unk14C;
    /* 0x150 */ float m_unk150;
    /* 0x154 */ bool m_bFrontRightOnGround;
    /* 0x155 */ unsigned char m_unk155[0x3];
    /* 0x158 */ int m_unk158;
    /* 0x15C */ float m_unk15C;
    /* 0x160 */ float m_unk160;
    /* 0x164 */ bool m_bRearLeftOnGround;
    /* 0x165 */ unsigned char m_unk165[0x3];
    /* 0x168 */ int m_unk168;
    /* 0x16C */ float m_unk16C;
    /* 0x170 */ float m_unk170;
    /* 0x174 */ bool m_bRearRightOnGround;

public:
    virtual Toshi::TClass& GetSteerClass() const;

public:
    virtual bool IsUnitDead() const;

public:
    bool IsOrderAllowed_Move();


public:
    float GetVisibility() const;

public:
    void BreakDown();

private:
    /* 0x178 */ int m_unk178;
    /* 0x17C */ float m_unk17C;
    /* 0x180 */ float m_unk180;
    /* 0x184 */ float m_unk184;
    /* 0x188 */ float m_unk188;
    /* 0x18C */ float m_unk18C;
    /* 0x190 */ float m_unk190;
    /* 0x194 */ float m_unk194;
    /* 0x198 */ float m_unk198;
    /* 0x19C */ float m_unk19C;
    /* 0x1A0 */ AAnimParticleLibrary::AAnimParticleSetting* m_pDustSetting;         // names: caller (CreateDustParticles, CreateWaterParticles)
    /* 0x1A4 */ AAnimParticleLibrary::AAnimParticleSetting* m_pWaterSetting;
public:
    virtual void HurtUnit(float, AUnit::UnitHurtType, AUnit *);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual void PostDeserialiseLink();

public:
    virtual bool OnCreate();

public:
    virtual void OnDestroy();

protected:
    virtual void Imp_UpdateAesthetics(float);

public:
    virtual void SetRender(bool);

public:
    virtual bool UserHasControl() const;

public:
    virtual bool CmdRequestUserControl();

public:
    virtual void CmdRemoveUserControl();


public:
    void SetInactiveReason(InactiveReason reason);

    // virtual functions in the original vtable order
public:
    virtual bool IsUnitInBuilding();
protected:
    virtual bool Imp_IsOrderAllowed_DriveControlOrder();
    virtual bool Imp_ExecuteOrder_DriveControlOrder();

private:
    AVisibleUnit * LoadWheel(Toshi::TVector3 &);

private:
    void DoDustEffect(float);
    void DoWaterSplashEffect(float);
    void CreateSmokeParticles();
    void CreateFireParticles();
    void UpdateVisuals2(float);
    void UpdateExplodeState(float);
    void Sound_Update(float);
    void UpdateBreakDownProbability(float);
    void StopParticles(ASplashParticles *&);

private:
    float AngleBetweenVectors(Toshi::TVector3, Toshi::TVector3);
    void CreateSmoulderParticles();
    void PlaySound_WaterSplash();
    void SetSoundPitch_EngineRunning(float const &);
    void PlayExplodeAnimation();

public:
    void SoundState_StopEngine();
    bool IsOrderAllowed_JumpToSafariDepot();

private:
    void RecreateParticleState();
    void PlaySound_EngineRunning();

public:
    void ResetJeep();

public:
    void SetState_UserControlled();
    float GetAnalyserScore();

private:
    void AddParticle(const Toshi::TVector3&, AAnimParticleLibrary::AAnimParticleSetting*);

private:
    ASplashParticles* CreateDustParticles(ALocator*);

private:
    ASplashParticles* CreateWaterParticles(ALocator*);

public:
    bool BeepHorn();
};

#endif
