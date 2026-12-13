// AUnitVehicle (SimJP.exe): a drivable jeep.
#ifndef AUNITVEHICLE_H
#define AUNITVEHICLE_H
#include "AUnitStaff.h"

class ALocator;

class AUnitComponent
{
public:
    bool f4fafe0(AUnit* unit);
};

class AUnitVehicle : public AUnitStaff
{
    TOSHI_DECLARE_CLASS(AUnitVehicle)

public:
    AUnitVehicle();
private:
    void ResetMinMailSpamTime();
    bool HasMinMailSpamTimeElapsed();
    void ResetBatteryLife();
    void RemoveFlag(unsigned char flag);
    bool IsFlag(unsigned char flag);
    void SetFlag(unsigned char flag);
    void CleanupBreakDownAesthetics();
    void StartBreakDownAesthetics();
    enum InactiveReason { INACTIVE_REASON_BROKEN_DOWN = 2 };
    void SetInactiveReason(InactiveReason reason);
    void PlaySound_EngineStart();
public:
    virtual bool IsSerialiseable();
    virtual bool Serialise(ASaveData& data);
    bool SoundState_IsEngineRunning();
    int GetInactiveReason();
    ALocator* GetVisitorAttachPoint();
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
protected:
    virtual bool Imp_ExecuteOrder_DriveControlOrder();

public:
    bool ExecuteOrder_Move();
protected:
private:
    void ExplodeJeep();
protected:

private:
    void f4d49b0();
    void f4d9350();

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
    /* 0xA8 */ unsigned char m_unkA8[0x1C];
    /* 0xC4 */ float m_fWheelTurn;
    /* 0xC8 */ unsigned char m_unkC8[0x20];
    /* 0xE8 */ int m_iDoorSignal;
    /* 0xEC */ unsigned char m_unkEC[0x18];
    /* 0x104 */ float m_fBatteryLife;
    /* 0x108 */ AUnitComponent* m_pOwnerComponent;
    /* 0x10C */ unsigned char m_unk10C[0x14];
    /* 0x120 */ int m_iInactiveReason;
    /* 0x124 */ int m_iEngineState;
    /* 0x128 */ int m_iEngineSound;
    /* 0x12C */ unsigned char m_unk12C[0x9];
    /* 0x135 */ bool m_bTRexAttack;
    /* 0x136 */ unsigned char m_unk136[0x2];
    /* 0x138 */ float m_fMinMailSpamTime;
    /* 0x13C */ unsigned char m_unk13C[0x8];
    /* 0x144 */ bool m_bFrontLeftOnGround;
    /* 0x145 */ unsigned char m_unk145[0xF];
    /* 0x154 */ bool m_bFrontRightOnGround;
    /* 0x155 */ unsigned char m_unk155[0xF];
    /* 0x164 */ bool m_bRearLeftOnGround;
    /* 0x165 */ unsigned char m_unk165[0xF];
    /* 0x174 */ bool m_bRearRightOnGround;

public:
    virtual Toshi::TClass& GetSteerClass() const;

public:
    virtual bool IsUnitDead() const;

public:
    bool IsOrderAllowed_Move();

protected:
    virtual bool Imp_IsOrderAllowed_DriveControlOrder();

public:
    float GetVisibility() const;

public:
    void BreakDown();
};

#endif
