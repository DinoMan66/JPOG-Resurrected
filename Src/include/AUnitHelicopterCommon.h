// AUnitHelicopterCommon (SimJP.exe): the helicopter behaviour shared by the player helicopters.
#ifndef AUNITHELICOPTERCOMMON_H
#define AUNITHELICOPTERCOMMON_H
#include "AUnitHelicopter.h"

class AAccessorTable;
class AServiceTarget;

extern AAccessorTable g_8b7810;

class AShootingUnitComponent;
class AVisibleUnit;
class AUnitHelicopterCommon : public AUnitHelicopter
{
    TOSHI_DECLARE_CLASS(AUnitHelicopterCommon)

public:
    virtual ~AUnitHelicopterCommon();

public:
    AUnitHelicopterCommon();

public:
    enum ItemType { };
    enum Thought { };
    enum MiniGameFuncState { };

    // Thrown to the mini game states (AMiniRgrAttackState listens for it).
    class MiniGameEvent
    {
    public:
        /* 0x0 */ MiniGameFuncState m_eState;
    };

protected:
    AVisibleUnit* DetachShooterUnit();
    AShootingUnitComponent* GetShooterComponent();
    static void __stdcall InsertOrders();
public:
    static AUnitOrders* __stdcall StaticGetOrders();
    virtual AUnitOrders* GetOrders();
    static AAccessorTable* StaticGetAccessorTable();
    virtual AAccessorTable* GetAccessorTable();
protected:
    bool IsBusy() const;
    void ClearBusyFlag();
    void SetBusyFlag();
    void PlayVoiceOver(unsigned int sound);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void ThrowMiniGameEvent(MiniGameFuncState state)
    {
        MiniGameEvent event;
        event.m_eState = state;
        m_oMiniGameEmitter.Throw(event);
    }
public:
    int GetDefaultItemCount(ItemType type) const;
    void SetDefaultItemCount(ItemType type, int count);
    int GetItemCount(ItemType type) const;
    void SetItemCount(ItemType type, int count);
    bool IsMaintenanceNeeded() const;
    virtual const AServiceTarget* GetCurrentServiceTarget();
    virtual void OrdersBroken();
    virtual void PostDeserialiseLink();
    virtual bool UserHasControl() const;
    void SetDepotNeedsMaintenance(bool needed);
    bool IsMiniGameRefuelingFinished() const;
    bool IsMiniGameRefueling() const;
    virtual void CmdRemoveUserControl();
protected:
    virtual void Imp_UpdateControl(float deltaTime);
public:
    virtual void ArrivalNotification();
    virtual void CmdIslandArrival(float time);
    bool IsOrderAllowed_Info();
    bool ExecuteOrder_Info();
    bool ExecuteOrder_JumpToDinoVetDepot();
    bool ExecuteOrder_JumpToRangerDepot();
    bool IsOrderAllowed_JumpToDinoVetDepot();
    bool IsOrderAllowed_JumpToRangerDepot();
    bool ExecuteOrder_FlyControlOrder();
    bool IsOrderAllowed_FlyControlOrder();
    void NotifyMiniGameFinished();
    virtual bool AssignTask(const AServiceTarget* task);

private:
    bool DoAtDepotStuff(float deltaTime);

    /* 0x104 */ Toshi::TEmitter<AUnitHelicopterCommon, MiniGameEvent> m_oMiniGameEmitter; // name: guess

public:
    Toshi::TEmitter<AUnitHelicopterCommon, MiniGameEvent>* GetMiniGameEmitter() { return &m_oMiniGameEmitter; }     // name: guess

private:
    /* 0x110 */ bool m_unk110;
    /* 0x111 */ bool m_bShouldStayAtDepot;       // name: string "ShouldStayAtDepot"
    /* 0x114 */ AServiceTarget* m_pServiceTarget;
    /* 0x118 */ AVisibleUnit* m_pShooterUnit;
    /* 0x11C */ int m_iControlState;
    /* 0x120 */ float m_fWaitCooldown;           // name: string "WaitCooldown"
    /* 0x124 */ bool m_bIsMiniGameRunning;       // name: string "IsMiniGameRunning"
    /* 0x128 */ int m_aiItemCount[7];
    /* 0x144 */ int m_aiDefaultItemCount[7];
    /* 0x160 */ bool m_bBusy;
    /* 0x161 */ bool m_bShouldReturnToDepot;     // name: string "ShouldReturnToDepot"
    /* 0x162 */ bool m_unk162;
    /* 0x163 */ bool m_bDepotNeedsMaintenance;
    /* 0x164 */ float m_fWaitPassengerDisembark; // name: string "WaitPassengerDisembark"
    /* 0x168 */ bool m_bMiniGameRefueling;
    /* 0x169 */ bool m_bMiniGameRefuelingFinished;


protected:
    void UnclaimTask();

public:
    void GetHelicopterTask(PPropertyValue&);
    void GetHelicopterComment(PPropertyValue&);

private:
    static AUnitOrders* ms_poUnitOrders;    // the helicopters' own copy of the unit orders, built on first use

    // virtual functions in the original vtable order
public:
    virtual bool IsIdle() const;
    virtual void ClearTask();
    virtual void CmdReturnToDepot(bool);
    virtual void CmdMiniGameGotoUnit(AUnit* unit);
    virtual void CmdMiniGameGotoPosition(const Toshi::TVector3& point);
    virtual void CmdMiniGameRescueUnit(AUnit* unit);
    virtual void CmdMiniGameDropArtifact(const Toshi::TVector3& point, int artifact);
    virtual void CmdMiniGameLand(const AUnitBuilding&);
    virtual bool IsRescuingVisitor();
protected:
    virtual bool Imp_IsOrderAllowed_FlyControlOrder() const;
    virtual bool Imp_ExecuteOrder_FlyControlOrder();
    virtual bool Imp_IsOrderAllowed_JumpToRangerDepot();
    virtual bool Imp_IsOrderAllowed_JumpToDinoVetDepot();
private:
    static AWeatherManager::WEATHERTYPE sm_eLastWeatherSoundPlayed;
    static const Toshi::TCString sm_coShooterPelvisLocatorName;
    static const int scm_aLocaleTasks[];
    static const int scm_aLocaleComments[];

protected:
    Thought GetCurrentThought() const;

public:
    virtual bool Serialise(ASaveData &);
    virtual bool Deserialise(ASaveData &);

public:
    virtual bool CmdRequestUserControl();
    virtual void SetInCopterView(bool);
    void SetUpgradeEnable(int, bool);

protected:
    virtual void OnDestroy();
    bool GetNextOrders();
    void TaskCompleted();
    void TaskInvalid();
    void AttachShooterUnit(AVisibleUnit *, Toshi::TCString const &);

protected:
    virtual bool OnWeatherChanged(AWeatherManager *, AWeatherManager::AWeatherChangedEvent *);
};

#endif
