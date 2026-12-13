// AActiveUnit (SimJP.exe): base class of the units that move and act on their own (dinosaurs,
// staff, visitors). Member names follow the accessors that use them.
#ifndef AACTIVEUNIT_H
#define AACTIVEUNIT_H
#include "TVector.h"
#include "TObject.h"
#include "TNodeList.h"
#include "AUnit.h"
#include "TCString.h"

class AUnitOrders;

struct ADirectiveNode : public Toshi::TNodeList<ADirectiveNode>::TNode
{
};

using Toshi::TClass;
using Toshi::TObject;

class ADirectivesList : public Toshi::TObject
{
public:
    enum eDirectiveTypesEnum { };

    const ADirectiveNode* GetDirective() const;
    bool IsEmpty() const;
    void Add(eDirectiveTypesEnum type);
    bool DeleteDirective();

private:
    /* 0x04 */ Toshi::TNodeList<ADirectiveNode> m_oList;
    /* 0x14 */ unsigned char m_unk14[0x10];

    TOSHI_DECLARE_CLASS(ADirectivesList)

public:
    ADirectivesList();
};

using Toshi::TClass;
using Toshi::TObject;

class ADriveManager : public Toshi::TObject
{
public:
    void ForceRefresh();
public:
    /* 0x04 */ unsigned char m_ucPrimaryDrive;
    /* 0x05 */ unsigned char m_unk05[7];
    /* 0x0C */ float m_fRefreshTime;
    void SetPrimaryDrive(unsigned char drive);

    TOSHI_DECLARE_CLASS(ADriveManager)

public:
    ADriveManager();

public:
    unsigned char GetPrimaryDrive() const;
};

class ARandomAnimations
{
public:
    void Clear();

private:
    static void __stdcall InitialiseStatic();

private:
    static void __stdcall DeinitialiseStatic();

private:
    static Toshi::TObject* __stdcall CreateObject();

private:
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
};

class AAnimatableObject;

class AUnitBehaviour;

class AUnitTerritory
{
public:
    void UpdateTerritory();

private:
    void UpdateDecal();

    /* 0x00 */ unsigned char m_unk00[0x20];
    /* 0x20 */ Toshi::TVector3 m_unk20;
    /* 0x2C */ unsigned char m_unk2C[0x10];
    /* 0x3C */ Toshi::TVector3 m_unk3C;
};

#include "AFlock.h"

class AParams;

#include "AParam.h"

class AAnimBreakpoint;
class AUnitComponent;
class AUnitHashRef;
class AUnitNNPerception;

class ASaveData;
class AVisibleUnit : public AUnit
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void SerialiseComponents(ASaveData& data);
    void DeserialiseComponents(ASaveData& data);

private:
protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();
    virtual float GetAutoRunSpeedModifier();
    virtual float GetAutoWalkSpeedModifier();
    virtual void SetAnimBreakpoints();
public:
    virtual void SetAnimatableTranslateDirect(const Toshi::TVector3& translation);

public:
    virtual unsigned char GetCurrentDrive() const;
    virtual bool IsHashException() const;
    virtual bool IsHashExclude() const;
    virtual AUnitNNPerception* GetNNPerception() const;
    bool HashTimeStampCheck(unsigned int timeStamp);
    virtual AUnitHashRef* GetUnitHashRef() const;
    virtual const unsigned int GetHashTimeStamp() const;
    virtual void SetHashTimeStamp(unsigned int timeStamp);
    virtual void SetUnitHashRef(AUnitHashRef* unitHashRef);
    virtual int GetNumTraits() const;
    AAnimatableObject* GetAnimatableObject() const;
protected:
    virtual void GetSceneGraphType(bool& isAnimated, int& type);
    virtual void OnRenderChange(bool enabled);
public:
    virtual bool DoesSatisfyAnyDrives(unsigned char drive) const;
    virtual bool DoesSatisfyDrive(unsigned char drive) const;
    virtual AUnitLOD GetSimLOD() const;
    void SetAutoSerialiseComponents(bool autoSerialise);
    virtual void RefreshCollisionGeom();
    virtual AUnitHashException SetHashException(AUnitHashException exception);
    const AUnitComponent* GetComponent(int index) const;
    int GetNumComponents() const;
    virtual void PlayAnimTargetCallback(const AAnimBreakpoint* breakpoint);
    virtual void RipUnitAttach(const AAnimBreakpoint* breakpoint);
    virtual void SetSize(float size);
    virtual void SetSizeDeltaIncr(float delta, float time);
    virtual void SetSizeDeltaDecr(float delta, float time);
    virtual void PostDeserialiseLink();
    void DestroyAnimationModels();

protected:
    void f4df930(float deltaTime);
    bool f4df8f0(float unk);
    void f4dfb50();
    void f4dc700();

    friend class ADinoAnalyserComponent;
    friend class ATurretComponent;
    friend class AAttachmentObject;

    /* 0x30 */ AAnimatableObject* m_pAnimatableObject;
    /* 0x34 */ unsigned char m_unk34[0x10];
    /* 0x44 */ AUnitLOD m_eSimLOD;
    /* 0x48 */ AUnitComponent** m_ppComponents;
    /* 0x4C */ int m_iNumComponents;
    /* 0x50 */ AUnitHashException m_eHashException;
    /* 0x54 */ AUnitHashRef* m_pUnitHashRef;
    /* 0x58 */ unsigned int m_uiHashTimeStamp;
    /* 0x5C */ AUnitNNPerception* m_pNNPerception;
    /* 0x60 */ unsigned short m_usSatisfiedDrives;
    /* 0x62 */ bool m_bCollisionGeomDirty;
    /* 0x63 */ unsigned char m_unk63[0x15];
    /* 0x78 */ bool m_bAutoSerialiseComponents;
    /* 0x79 */ unsigned char m_unk79[3];

private:
    static AAccessorTable ms_oVisibleAccessorTable;

private:
    static void __stdcall InitialiseStatic();

private:
    static void __stdcall DeinitialiseStatic();

private:
    static Toshi::TObject* __stdcall CreateObject();

private:
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);

public:

public:
    enum SetModeType { };

    AUnitComponent* GetComponent(int index);
    const AUnitComponent* GetComponent(const Toshi::TClass& c) const;
    AUnitComponent* GetComponent(const Toshi::TClass& c);
    const AUnitComponent* GetComponentExactly(const Toshi::TClass& c) const;
    AUnitComponent* GetComponentExactly(const Toshi::TClass& c);
    void SetToRunMode(SetModeType type, float value);
    void SetToWalkMode(SetModeType type, float value);

private:
    void SetSpeedMode(SetModeType type, float value, bool run);

public:
    bool SetHashing(bool enable);
    bool SetControl(bool enable);
    bool SetMovement(bool enable);
    bool SetAesthetics(bool enable);

public:
    static AUnitOrders* __stdcall StaticGetOrders();

public:
    AVisibleUnit();
    virtual ~AVisibleUnit();
};

class ALookTimer
{
public:
    bool f4a5d40();

    /* 0x00 */ unsigned char m_unk00[0xC];
};

class AActiveUnit : public AVisibleUnit
{
    friend class ACommandDrive;

    TOSHI_DECLARE_CLASS(AActiveUnit)

protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();
public:
    static bool __stdcall IsHumanUnitCompare(const AUnit& unit, const AUnit& other, const AUnit* ignore, bool& result);
    static bool __stdcall IsAttackableBuilding(const AUnit& unit, const AUnit& other, const AUnit* ignore, bool& result);

public:

    AParam IsCommandListEmpty(const AParams& params);
    AParam DeleteCurrentCommand(const AParams& params);
    const Toshi::TManagedPtr<AUnitProxy>& GetNearbyLure();
    bool IsNearLure();
    void SetNoLongerNearLure();
    virtual void SetStuckFlag(bool stuck);
    const bool IsCommandListEmpty() const;
    const float GetDriveRate(unsigned int drive) const;
    void AddCommandInstruction(ADirectivesList::eDirectiveTypesEnum type);
    virtual bool CanRampage() const;
    virtual bool IsEnraged() const;
    virtual bool CanBeSquashed();
    virtual void SetRadius(float radius);
    virtual void SetMass(float mass);
    bool IsRampaging() const;
    virtual AFlock* GetFlock() const;
    AUnitTerritory* GetTerritory() const;
    AUnitBehaviour* GetBehaviour();
    virtual APerception* GetPerception() const;
    const Toshi::TVector3& GetTargetPosition();
    virtual const char* GetVarName(unsigned int var) const;
    virtual void SetVar(unsigned int var, float value);
    virtual const float GetVar(unsigned int var) const;
    virtual bool SetKillCause(const Toshi::TCString& cause);
    virtual bool SetKillCause(unsigned int cause);
    virtual bool CanMusterAngryAttack() const;
    virtual bool WantKilledEvent() const;
    virtual int GetNumTraits() const;
    __declspec(dllexport) bool HasMusterTarget() const
    {
        if (m_oMusterTarget.Get() == 0)
        {
            return false;
        }
        if (m_oMusterTarget.Get()->m_pUnit == 0)
        {
            return false;
        }
        return true;
    }
    AUnit* GetTargetedUnit();
    bool IsLatchedOn();
    bool IsEdible() const;
    AParam IsInFlock(const AParams& params);
    AParam ClearFlockTarget(const AParams& params);
    AParam SetIconType(const AParams& params);
    virtual AParam HasBumbleFoot(const AParams& params);
    virtual AParam HasTickInfestation(const AParams& params);
    AParam GetRand(const AParams& params);
    AParam StopDecay(const AParams& params);
    virtual AParam CanAmbush(const AParams& params);
    AParam HasMusterTarget(const AParams& params);
    virtual AParam SetMusterSteering(const AParams& params);
    AParam IsDead(const AParams& params);
    virtual AParam CanRamTarget(const AParams& params);
    AParam HasTarget(const AParams& params);
    virtual AParam CanPerformFatality(const AParams& params);
    virtual AParam SetFatalityAnims(const AParams& params);
    virtual AParam CanSneeze(const AParams& params);
    AParam StopAllRandomAnimations(const AParams& params);
    virtual AParam PlayRandomIdleAnim(const AParams& params);
    virtual AParam PlayHungryAnim(const AParams& params);
    virtual AParam PlayPreHuntAnim(const AParams& params);
    virtual AParam AddKillExperience(const AParams& params);
    AParam IsTerritorial(const AParams& params);
    AParam UpdateTerritoryAesthetics(const AParams& params);
    AParam IsDefendTerritory(const AParams& params);
public:
    virtual AParam CanGetUp(const AParams& params);
public:
    AParam IsAttached(const AParams& params);
    AParam FlockHasTarget(const AParams& params);
    AParam GetFlockHungerNeed(const AParams& params);
    AParam IsIdleLocked(const AParams& params);
    AParam SetVisibility(const AParams& params);
    AParam SetMass(const AParams& params);
    AParam SetSpeedModifier(const AParams& params);
    AParam SetSpeedModifierWalk(const AParams& params);
    AParam IsAwayFromFlock(const AParams& params);
    AParam IsUnitInsideTerritory(const AParams& params);
    AParam SeekRandomPointInsideTerritory(const AParams& params);
    bool SeekRandomPointInsideTerritory(float speed);
    AParam LockMachine(const AParams& params);
    AParam LockTerritoryBhvr(const AParams& params);
    AParam SetTerritoryScriptRunning(const AParams& params);
    AParam SetDefendTerritory(const AParams& params);
    AParam SetFlockImpulse(const AParams& params);
    AParam SetUpdateTargetKillsFlag(const AParams& params);
    AParam SetTerritoryUpdateNeeded(const AParams& params);
    AParam IsTargetDinosaur(const AParams& params);
    AParam CanAttackTarget(const AParams& params);
    AParam JoinTargetFlock(const AParams& params);
    AParam GetPassedParamTarget(const AParams& params);
    AParam PlayAnimLinkedTarget(const AParams& params);
    AParam PlayAnimLoopingTarget(const AParams& params);
    AParam SendParkEventTarget(const AParams& params);
    AParam StopAnimStateTarget(const AParams& params);
    AParam StopAnimTarget(const AParams& params);
    AParam StopLookTarget(const AParams& params);
    AParam UpdateDeltaVariableTarget(const AParams& params);
    bool f4a7c00(AUnit* target);
    bool f4a9340(float modifier);
    bool f4a9410(float modifier);
    bool f4a80b0(float distance);
    bool f4a7f90(float distance);
    AParam f4b0300(const AParams& params);
    AParam f4afe10(const AParams& params);
    AParam f4b9200(const AParams& params);
    AParam f4b0750(const AParams& params);
    AParam f4b07b0(const AParams& params);
    AParam f4b1e10(const AParams& params);
    AParam f4b28c0(const AParams& params);
    AParam GetPassedParam(const AParams& params);
    AParam SetAvoidanceWorld(const AParams& params);
    AParam SetAvoidanceSteer(const AParams& params);
    AParam IsTargetEdible(const AParams& params);
    AParam DestroyTargetUnit(const AParams& params);
    AParam SetDispInjured(const AParams& params);
    AParam UpdateTargetKills(const AParams& params);
    AParam SetVehicleInterpolation(const AParams& params);
    AParam SetTargetHurt(const AParams& params);
    AParam SetInterpolationTarget(const AParams& params);
    AParam SetAutoLinkAnimOffTarget(const AParams& params);
    AParam SetWalkBackMode(const AParams& params);
    AParam StopAnimLinked(const AParams& params);
    AParam IsAnimPlaying(const AParams& params);
    AParam InitStressHealthDecr(const AParams& params);
    AParam SetInterpolation(const AParams& params);
    AParam PlayAnimParamTarget(const AParams& params);
    AParam IsRandomAnimLoaded(const AParams& params);
    AParam SetLockLastPose(const AParams& params);
    AParam SetAutoLinkAnimOff(const AParams& params);
    AParam StopAnimInstant(const AParams& params);
    AParam StopAnim(const AParams& params);
    AParam IsAnimLoaded(const AParams& params);
    AParam IsTargetDead(const AParams& params);
    AParam IsTargetSameSpecies(const AParams& params);
    AParam IsHumanAttached(const AParams& params);
    AParam IsHumanWaitingToDie(const AParams& params);
    AParam ClearTarget(const AParams& params);
    AParam SetSpeedDirect(const AParams& params);
    AParam SetStandStillTarget(const AParams& params);
    AParam SetFlockTarget(const AParams& params);
    AParam SendEnclosureEvent(const char* name);
    AParam PlayAnimParam(const AParams& params);
    AParam SetHurt(const AParams& params);
    AParam SendEnclosureEvent(const AParams& params);
    AParam SetKillCause(const AParams& params);
    AParam IsTargetHelicopter(const AParams& params);
    AParam RemoveTargetFromPerception(const AParams& params);
    AParam IsInBuilding(const AParams& params);
    AParam AcquireClosestAliveUnit(const AParams& params);
    AParam IsTargetTerritoryScriptRunning(const AParams& params);
    AParam LockTargetTerritoryBhvr(const AParams& params);
    AParam SetVariable(const AParams& params);
    AParam CanFlock(const AParams& params);
    AParam IAmLarge(const AParams& params);
    AParam IAmSmall(const AParams& params);
    AParam StopAllUserAnimations(const AParams& params);
    AParam SetAutoMovementBlend(const AParams& params);
    AParam IsAnimStatePlaying(const AParams& params);
    AParam AnimStateFinished(const AParams& params);
    AParam StopAnimState(const AParams& params);
    AParam SetSeekAnim(const AParams& params);
    AParam SetLookSpeed(const AParams& params);
    static bool f4be260(const AUnit& unit, const AUnit& other, const Toshi::TVector3* position, bool& found);
    static unsigned int __stdcall f4a6600(const Toshi::TCString& name);
    AParam IsFenceShot(const AParams& params);
    AParam IsMusterAngry(const AParams& params);
    AParam IsMusterAngryAttack(const AParams& params);
    AParam SetSick(const AParams& params);
    AParam SetDefenseRoar(const AParams& params);
    AParam IsTargetLatchedOn(const AParams& params);
    AParam IsAutoMovementBlendOn(const AParams& params);
    AParam LeaveFlock(const AParams& params);
    AParam LookEnd(const AParams& params);
    AParam StopLook(const AParams& params);
    AParam DestroyMyself(const AParams& params);
    AParam AcquireTarget(const AParams& params);
    AParam AcquireLatchTarget(const AParams& params);
    AParam AcquireClosestUnit(const AParams& params);
    AParam AcquireClosestLookTarget(const AParams& params);
    AParam CreateKnockMusterZone(const AParams& params);
    AParam GetVariable(const AParams& params);
    AParam InitFlockAway(const AParams& params);
    bool DestroyUnit(AUnit* unit);
    bool CreateKnockMusterZone(bool angry, AUnit* target);
    int GetVarIndex(const Toshi::TCString& name);
    bool AcquireTarget(const Toshi::TCString& name, bool (*compare)(const AUnit&, const AUnit&, const Toshi::TVector3*, bool&), Toshi::TManagedPtr<AUnitProxy>& target);
    bool AcquireTarget(bool (*compare)(const AUnit&, const AUnit&, const Toshi::TVector3*, bool&), Toshi::TManagedPtr<AUnitProxy>& target);
    static bool AnyAliveUnitCompare(const AUnit& unit, const AUnit& other, const Toshi::TVector3* position, bool& found);
    static bool AnyUnitCompare(const AUnit& unit, const AUnit& other, const Toshi::TVector3* position, bool& found);
    static bool f4be1b0(const AUnit& unit, const AUnit& other, const Toshi::TVector3* position, bool& found);
    bool f4a8b10(bool value);
    bool f4a8940(bool value);
    bool f4a7e20(float value);
    AParam IsRandomLookTimerUp(const AParams& params);
    AParam HasArrived(const AParams& params);
    AParam SetStandStill(const AParams& params);
    AParam SetWander(const AParams& params);
    AParam SeekSetDirection(const AParams& params);
    AParam SeekSetPosition(const AParams& params);
    AParam SeekWaterPoint(const AParams& params);
    AParam SeekTowardsFlock(const AParams& params);
    AParam DeleteAllCommands(const AParams& params);
    AParam GetRampageTime(const AParams& params);
    AParam StopLoopingSound(const AParams& params);
    AParam ClearMusterTarget(const AParams& params);
    AParam IsTargetTerritoryAllowed(const AParams& params);
private:
    AParam DeleteAll(ADirectivesList& list, const AParams& params);
public:
    bool f4a9140();
    bool f4dfbe0(int sound);
    AParam IsTerritoryUpdateNeeded(const AParams& params);
    AParam IsTargetTerritoryBhvrLocked(const AParams& params);
    AParam StopAllLoopingSounds(const AParams& params);
    AParam HasSteerEffect(const AParams& params);
    AParam DisallowRestState(const AParams& params);
    AParam WantDeadCollision(const AParams& params);
    AParam IsDeadPoseLocked(const AParams& params);
    AParam Assert(const AParams& params);
    void SetNoAttackFlags(unsigned int flags);
    void SetNoAttackEnable(bool enable);
    void SetDisplayPanic(bool panic);
    void SetDisallowRestState(bool disallow);
    bool PhotoFlashUnit();
    bool IsFenceElectrified(AUnit* unit);
    void ForceDriveRefresh();
    __declspec(dllexport) bool IsDefenseRoar() const
    {
        if ((m_uiActiveFlags & 0x4000000) != 0)
        {
            return true;
        }
        return false;
    }
    void SetDefendTerritory(bool defend);
    __declspec(dllexport) bool IsDefendTerritory() const
    {
        if ((m_uiActiveFlags & 0x400) != 0)
        {
            return true;
        }
        return false;
    }
    void SetTerritoryUpdateNeeded(bool needed);
    __declspec(dllexport) bool IsTerritoryUpdateNeeded() const
    {
        if ((m_uiActiveFlags & 0x200) != 0)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsHurt() const
    {
        if ((m_uiActiveFlags & 0x100) != 0)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsGroupHunt() const
    {
        if ((m_uiActiveFlags & 0x2000) != 0)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsTerritoryScriptRunning() const
    {
        if ((m_uiActiveFlags & 0x10) != 0)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsTerritorialLocked() const
    {
        if ((m_uiActiveFlags & 0x8) != 0)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsTerritorialDefense() const
    {
        if ((m_uiActiveFlags & 0x1000) != 0)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsTerritorial() const
    {
        if ((m_uiActiveFlags & 0x4) != 0)
        {
            return true;
        }
        return false;
    }
    void SetMachineLocked(bool locked);
    __declspec(dllexport) bool IsMachineLocked() const
    {
        if ((m_uiActiveFlags & 0x2) != 0)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool HasSteerEffectInternal() const
    {
        if (m_iSteerEffect == 0)
        {
            return false;
        }
        return true;
    }
    virtual bool SetFenceShot(const Toshi::TVector3& position);
    virtual bool EatUnit(float amount);
    bool IsFlockAlpha() const;
    virtual bool WantFlockImpulse() const;
    virtual void SetFlock(AFlock* flock);
    virtual float GetVisibility() const;
    __declspec(dllexport) bool HasTarget()
    {
        if (GetTargetedUnit())
        {
            return true;
        }
        return false;
    }
    virtual void SetTargetPosition(const Toshi::TVector3& position);
    virtual bool WantThreatScale() const;
    virtual bool IsSerialiseable();

protected:
    virtual void GetSceneGraphType(bool& isAnimated, int& type);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual bool Imp_UpdateMovement(float deltaTime);
    virtual void OnLoadBehaviour();

protected:
public:
    static bool __stdcall AnyUnitCompare(const AUnit& unit, const AUnit& other, const AUnit* best,
                                         bool& stop);
protected:
private:
    AParam IsListEmpty(ADirectivesList& list, const AParams& params);
protected:
private:
    AParam DeleteCurrent(ADirectivesList& list, const AParams& params);
protected:
    bool f4a8b60(float amount);
    void f4a7dc0();

    /* 0x7C */ ADirectivesList m_oDirectives;
    /* 0xA0 */ ADriveManager* m_pDriveManager;
    /* 0xA4 */ unsigned char m_unkA4[4];
    /* 0xA8 */ AUnitBehaviour* m_pBehaviour;
    /* 0xAC */ AUnitTerritory* m_pTerritory;
    /* 0xB0 */ AFlock* m_pFlock;
    /* 0xB4 */ float m_unkB4;
    /* 0xB8 */ unsigned char m_unkB8[4];
    /* 0xBC */ Toshi::TVector3 m_oTargetPosition;
    /* 0xC8 */ Toshi::TManagedPtr<AUnitProxy> m_oTargetedUnit;
    /* 0xCC */ unsigned char m_unkCC[4];
    /* 0xD0 */ Toshi::TManagedPtr<AUnitProxy> m_unkD0;
    /* 0xD4 */ Toshi::TManagedPtr<AUnitProxy> m_oMusterTarget;
    /* 0xD8 */ unsigned char m_unkD8[4];
    /* 0xDC */ ALookTimer m_oLookTimer; // name: guess (caller)
    /* 0xE8 */ int m_iRand;
    /* 0xEC */ unsigned char m_unkEC[8];
    /* 0xF4 */ APerception* m_pPerception;
    /* 0xF8 */ float m_afDriveRate[7];
    /* 0x114 */ float m_afVar[19];
    /* 0x160 */ int m_iSteerEffect;
    /* 0x164 */ unsigned int m_uiActiveFlags;
    /* 0x168 */ unsigned char m_unk168[4];
    /* 0x16C */ float m_fVisibility;
    /* 0x170 */ unsigned char m_unk170[4];
    /* 0x174 */ int m_unk174;
    /* 0x178 */ unsigned char m_unk178[0x10];
    /* 0x188 */ Toshi::TManagedPtr<AUnitProxy> m_oNearbyLure;
    /* 0x18C */ unsigned int m_uiNoAttackFlags;

private:
    static AAccessorTable ms_oAccessorTable;
    static const char* ms_apszVarNames[19];

public:
    static AUnitOrders* __stdcall StaticGetOrders();
};

#endif
