// AActiveUnit (SimJP.exe): base class of the units that move and act on their own (dinosaurs,
// staff, visitors). Member names follow the accessors that use them.
#ifndef AACTIVEUNIT_H
#define AACTIVEUNIT_H
#include "TVector.h"
#include "TObject.h"
#include "TNodeList.h"
#include "AAnimatableObject.h"
#include "AUnit.h"
#include "TCString.h"

class AUnitOrders;

struct ADirectiveNode : public Toshi::TNodeList<ADirectiveNode>::TNode
{
    ~ADirectiveNode()       // list node: the original deletes it through a deleting destructor
    {
    }

    /* 0x0C */ unsigned int m_uiType;        // name: caller (NewDirective)
};

using Toshi::TClass;
using Toshi::TObject;

class ALocator;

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
    /* 0x14 */ Toshi::TNodeList<ADirectiveNode> m_unk14;

    TOSHI_DECLARE_CLASS(ADirectivesList)

public:
    virtual ~ADirectivesList();

public:
    ADirectivesList();

public:
    bool NewDirective(unsigned int type);
    bool NewDirective(const ADirectiveNode& directive);
};

using Toshi::TClass;
using Toshi::TObject;

class ADriveSystem;

class ADriveManager : public Toshi::TObject
{
public:
    void ForceRefresh();
public:
    /* 0x04 */ unsigned char m_ucPrimaryDrive;
    /* 0x08 */ ADriveSystem* m_pDriveSystem;     // name: caller (Create)
    /* 0x0C */ float m_fRefreshTime;
    void SetPrimaryDrive(unsigned char drive);

    TOSHI_DECLARE_CLASS(ADriveManager)

public:
    ADriveManager();
    virtual ~ADriveManager();

public:
    unsigned char GetPrimaryDrive() const;

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    bool Create(AActiveUnit const &);

protected:
    void UpdateDrives(AActiveUnit const &);
};

#include "ARandomAnimations.h"

class AAnimatableObject;

class AUnitBehaviour;

#include "AUnitTerritory.h"

#include "AFlock.h"

class AParams;

#include "AParam.h"
#include "AUnitTimer.h"

class AAnimBreakpoint;
class AAccessorCollection;
class AResearchItem;
class AUnitComponent;
class AUnitHashRef;
class AUnitNNPerception;

class ASaveData;
namespace Toshi { template <class T> class TNodeWrapper; }

class AGeomTemplateInstance;

class AVisibleUnit : public AUnit
{
    friend class ARoadAddonInteraction;
    friend class ATurretControlState;
public:
    bool LoadAnimationModels(const Toshi::TCString* name);

public:
    enum ShadowType
    {
        SHADOW_DEFAULT = 0,             // names: guess (GetSceneGraphNode: 1 and 2 override what GetSceneGraphType says)
        SHADOW_OFF = 1,
        SHADOW_ON = 2
    };

    // A sound that plays until the unit stops it. name: guess (AddLoopSound)
    struct LoopSoundNode : public Toshi::TNodeList<LoopSoundNode>::TNode
    {
        ~LoopSoundNode() {}

        /* 0x0C */ int m_iChannel;
    };

    virtual Toshi::TClass& GetClass() const;
    static Toshi::TClass m_sClass;

    // virtual functions new in AVisibleUnit, in the order of the exported vtable (slots 108 to 128)
protected:
    virtual void DeleteComponents();
public:
    virtual void SetVisible(bool visible);
    virtual void SetRender(bool render);
    virtual void FootstepCallback(const AAnimBreakpoint* breakpoint);
    virtual void GenSoundCallback(const AAnimBreakpoint* breakpoint);
    virtual void BloodCallback(const AAnimBreakpoint* breakpoint);
    virtual void SparkCallback(const AAnimBreakpoint* breakpoint);
    virtual void SplashCallback(const AAnimBreakpoint* breakpoint);
protected:
    void AddAnimBreakPoint(int sound, float time, char* animationName);

public:
    virtual void RipUnitAttach(const AAnimBreakpoint* breakpoint);
    virtual void PlayAnimTargetCallback(const AAnimBreakpoint* breakpoint);
    virtual void FillAccessorCollection(AAccessorCollection& collection);
    virtual void SetResearchUpgradeEffect(AResearchItem* item, bool enable);
    virtual const Toshi::TSphere& GetBoundingSphere() const;
protected:
    void LoadParticlesFromINX();
    void LoadSoundBreakPointsFromINX();
    virtual void LoadINX();
    virtual void CreateCollisionGeom();
    virtual void SetAnimBreakpoints();
    virtual float GetAutoWalkSpeedModifier();
    virtual float GetAutoRunSpeedModifier();
    virtual void OnRenderChange(bool enabled);
    virtual bool InitialLoadSteeringObject(const Toshi::TClass& steerClass);
    virtual void GetSceneGraphType(bool& isAnimated, int& type);

private:
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void SerialiseComponents(ASaveData& data);
    void DeserialiseComponents(ASaveData& data);

private:
protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();
public:
    virtual void SetAnimatableTranslateDirect(const Toshi::TVector3& translation);

public:
    virtual unsigned char GetCurrentDrive() const;
    virtual bool IsHashException() const;
    virtual bool IsHashExclude() const;
    bool SetHashExclude(bool exclude);
    virtual AUnitNNPerception* GetNNPerception() const;
    bool HashTimeStampCheck(unsigned int timeStamp);
    virtual AUnitHashRef* GetUnitHashRef() const;
    virtual const unsigned int GetHashTimeStamp() const;
    virtual void SetHashTimeStamp(unsigned int timeStamp);
    virtual void SetUnitHashRef(AUnitHashRef* unitHashRef);
    virtual int GetNumTraits() const;
    __declspec(dllexport) AAnimatableObject* GetAnimatableObject() const
    {
        return m_pAnimatableObject;
    }
protected:
public:
    virtual bool DoesSatisfyAnyDrives(unsigned char drive) const;
    virtual bool DoesSatisfyDrive(unsigned char drive) const;
    virtual AUnitLOD GetSimLOD() const;
    virtual void SetSimLOD(AUnitLOD lod);
    void SetAutoSerialiseComponents(bool autoSerialise);
    virtual void RefreshCollisionGeom();
    virtual AUnitHashException SetHashException(AUnitHashException exception);
    const AUnitComponent* GetComponent(int index) const;
    int GetNumComponents() const;
    virtual void SetSize(float size);
    virtual void SetSizeDeltaIncr(float delta, float time);
    virtual void SetSizeDeltaDecr(float delta, float time);
    virtual void PostDeserialiseLink();
    void DestroyAnimationModels();

public:
    void PostDeserialiseLinkComponents();

protected:
    bool StopLoopSound(int sound);

    friend class AActiveUnit;
    friend class ABuildingAnimation;
    friend class ADinoAnalyserComponent;
    friend class ATurretComponent;
    friend class AAttachmentObject;

    /* 0x30 */ AAnimatableObject* m_pAnimatableObject;
    /* 0x34 */ Toshi::TNodeList<LoopSoundNode> m_oLoopSounds;
    /* 0x44 */ AUnitLOD m_eSimLOD;
    /* 0x48 */ AUnitComponent** m_ppComponents;
    /* 0x4C */ int m_iNumComponents;
    /* 0x50 */ AUnitHashException m_eHashException;
    /* 0x54 */ AUnitHashRef* m_pUnitHashRef;
    /* 0x58 */ unsigned int m_uiHashTimeStamp;
    /* 0x5C */ AUnitNNPerception* m_pNNPerception;
    /* 0x60 */ unsigned short m_usSatisfiedDrives;
    /* 0x62 */ bool m_bCollisionGeomDirty;
    /* 0x63 */ unsigned char m_unk63[0x1];
    /* 0x64 */ mutable Toshi::TSphere m_oBoundingSphere;
    /* 0x74 */ AGeomTemplateInstance* m_pCollisionGeom;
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

    // In-class inline, as the overload below: the callers call the const overload.
    __declspec(dllexport) AUnitComponent* GetComponent(int index)
    {
        return const_cast<AUnitComponent*>(static_cast<const AVisibleUnit*>(this)->GetComponent(index));
    }
    const AUnitComponent* GetComponent(const Toshi::TClass& c) const;
    // In-class inline: the original never calls it out of line (its callers call the const overload).
    __declspec(dllexport) AUnitComponent* GetComponent(const Toshi::TClass& c)
    {
        return const_cast<AUnitComponent*>(static_cast<const AVisibleUnit*>(this)->GetComponent(c));
    }
    const AUnitComponent* GetComponentExactly(const Toshi::TClass& c) const;
    AUnitComponent* GetComponentExactly(const Toshi::TClass& c);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetToRunMode(SetModeType type, float value)
    {
        SetSpeedMode(type, value, true);
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetToWalkMode(SetModeType type, float value)
    {
        SetSpeedMode(type, value, false);
    }

private:
    void SetSpeedMode(SetModeType type, float value, bool run);

public:
    virtual void OnPostCreate();
    virtual void OnDestroy();

private:

protected:
    void StopAllLoopSounds();

public:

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

public:
    virtual int GetTraitIndex(Toshi::TCString const &);

public:
    virtual AGeom const * GetCollisionGeom();

public:
    virtual void SetLightingNode(Toshi::TLightingNode *);

public:
    virtual bool OnCreate();

protected:
    void LoadBreakPointDataFromIni();
    virtual void Imp_UpdateControl(float);

protected:
    virtual bool Imp_UpdateMovement(float);

protected:
    virtual void Imp_UpdateAesthetics(float);

public:
    void AddComponent(AUnitComponent& component);
    float LoadBaseWalkSpeedScale();
    float LoadBaseRunSpeedScale();

public:
    void AddNewComponent(const Toshi::TClass& c);

public:
    void GetComponents(Toshi::TClass const &, Toshi::TNodeList<Toshi::TNodeWrapper<AUnitComponent> > &);
    void GetComponents(Toshi::TPCString const &, Toshi::TNodeList<Toshi::TNodeWrapper<AUnitComponent> > &);

public:
    // In-class inlines (ALODRoadSteer::Imp_Create has SetToAutoWalkMode inline).
    __declspec(dllexport) void SetToAutoRunMode(SetModeType type)
    {
        SetSpeedMode(type, GetAutoRunSpeedModifier(), true);
    }
    __declspec(dllexport) void SetToAutoWalkMode(SetModeType type)
    {
        SetSpeedMode(type, GetAutoWalkSpeedModifier(), false);
    }

public:
    void ForceAnimationPositionUpdate();
    int GetComponentIndex(Toshi::TClass const &) const;
    bool ReplaceComponent(Toshi::TClass const &, AUnitComponent &);
    void AddLoopSound(int);
    Toshi::TResource * GetSceneGraphNode(ShadowType);
    void MoveUnderSceneGraphNode(Toshi::TResource *);

protected:
    int GetLoopingSound(int);

public:
    void DeserialiseExistingComponents(ASaveData& data);
};

class AActiveUnit : public AVisibleUnit
{
    // virtual functions new in AActiveUnit, in the order of the exported vtable (slots 129 to 165);
    // overloads take their slots in reverse order of declaration
public:
    virtual bool WantKilledEvent() const;
    virtual bool CanMusterAngryAttack() const;
    virtual bool SetKillCause(unsigned int cause);
    virtual bool SetKillCause(const Toshi::TCString& cause);
    virtual bool LoadBaseDriveRates();
    virtual void ResetBehaviours();
    virtual void SetTargetPosition(const Toshi::TVector3& position);
    virtual void SetMass(float mass);
    virtual void SetRadius(float radius);
    virtual bool SquashUnit();
    virtual bool CanBeSquashed();
    virtual bool IsKnockRecoil(AUnit* unit);
    virtual bool IsEnraged() const;
    virtual bool SetFenceShot(const Toshi::TVector3& position);
    virtual bool CanRampage() const;
    virtual void InterpolatePos(Toshi::TVector3& result, const Toshi::TVector3& from, const Toshi::TVector3& to, const Toshi::TVector3& direction, float a, float b);
    virtual void InterpolateDir(Toshi::TVector3& result, const Toshi::TVector3& from, const Toshi::TVector3& to, float t);
    virtual bool SendParkEventInternal(const Toshi::TWString& event);
    virtual bool SendParkEventInternal(int event);
    virtual void SetStuckFlag(bool stuck);
    virtual AParam ScaleDeathRadius(const AParams& params);
    virtual AParam AddKillExperience(const AParams& params);
    virtual AParam PlayPreHuntAnim(const AParams& params);
    virtual AParam PlayHungryAnim(const AParams& params);
    virtual AParam PlayRandomIdleAnim(const AParams& params);
    virtual AParam CanSneeze(const AParams& params);
    virtual AParam SetFatalityAnims(const AParams& params);
    virtual AParam CanPerformFatality(const AParams& params);
    virtual AParam AcquireFlockTarget(const AParams& params);
    virtual AParam CanGetUp(const AParams& params);
    virtual AParam CanRamTarget(const AParams& params);
    virtual AParam SetMusterSteering(const AParams& params);
    virtual AParam CanAmbush(const AParams& params);
    virtual AParam HasTickInfestation(const AParams& params);
    virtual AParam HasBumbleFoot(const AParams& params);
protected:
    virtual bool SetCommandMode();
    virtual void OnLoadBehaviour();

private:
    friend class ACommandDrive;
    friend class AStressDrive;

    TOSHI_DECLARE_CLASS(AActiveUnit)

public:
    AActiveUnit();

protected:
    __declspec(dllexport) static AAccessorTable* __stdcall StaticGetAccessorTable()
    {
        return &ms_oAccessorTable;
    }
public:
    static bool __stdcall IsHumanUnitCompare(const AUnit& unit, const AUnit& other, const AUnit* ignore, bool& result);
    static bool __stdcall IsAttackableBuilding(const AUnit& unit, const AUnit& other, const AUnit* ignore, bool& result);

public:

    AParam IsCommandListEmpty(const AParams& params);
    __declspec(dllexport) AParam DeleteCurrentCommand(const AParams& params)
    {
        return DeleteCurrent(m_oDirectives, params);
    }
    __declspec(dllexport) const Toshi::TManagedPtr<AUnitProxy>& GetNearbyLure()
    {
        return m_oNearbyLure;
    }
    __declspec(dllexport) bool IsNearLure()
    {
        return (m_uiActiveFlags & 0x100000) != 0;
    }
    __declspec(dllexport) void SetNoLongerNearLure()
    {
        m_uiActiveFlags &= ~0x100000;
    }
    const bool IsCommandListEmpty() const;
    __declspec(dllexport) const float GetDriveRate(unsigned int drive) const
    {
        return m_afDriveRate[drive];
    }
    __declspec(dllexport) void AddCommandInstruction(ADirectivesList::eDirectiveTypesEnum type)
    {
        m_oDirectives.Add(type);
    }
    bool IsRampaging() const;
    virtual AFlock* GetFlock() const;
    __declspec(dllexport) AUnitTerritory* GetTerritory() const
    {
        return m_pTerritory;
    }
    __declspec(dllexport) AUnitBehaviour* GetBehaviour()
    {
        return m_pBehaviour;
    }
    virtual APerception* GetPerception() const;
    __declspec(dllexport) const Toshi::TVector3& GetTargetPosition()
    {
        return m_oTargetPosition;
    }
    virtual const char* GetVarName(unsigned int var) const;
    virtual void SetVar(unsigned int var, float value);
    virtual const float GetVar(unsigned int var) const;
    virtual int GetNumTraits() const;
    bool HasMusterTarget() const;
    AUnit* GetTargetedUnit();
    bool IsLatchedOn();
    bool IsEdible() const;
    AParam IsInFlock(const AParams& params);
    AParam ClearFlockTarget(const AParams& params);
    AParam SetIconType(const AParams& params);
    AParam GetRand(const AParams& params);
    AParam StopDecay(const AParams& params);
    AParam HasMusterTarget(const AParams& params);
    AParam IsDead(const AParams& params);
    AParam HasTarget(const AParams& params);
    AParam StopAllRandomAnimations(const AParams& params);
    AParam IsTerritorial(const AParams& params);
    AParam UpdateTerritoryAesthetics(const AParams& params);
    AParam IsDefendTerritory(const AParams& params);
public:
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
    bool JoinFlock(AUnit& unit);
    bool SetSpeedModifierInternal(float modifier);
    bool SetSpeedModifierWalkInternal(float modifier);
    bool IsUnitInsideTerritory(float distance);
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
    static bool DiffNoAttackTypeUnitCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& stop);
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
    bool AcquireTarget(const Toshi::TCString& name, bool (*compare)(const AUnit&, const AUnit&, const AUnit*, bool&), Toshi::TManagedPtr<AUnitProxy>& target);
    bool AcquireTarget(bool (*compare)(const AUnit&, const AUnit&, const AUnit*, bool&), Toshi::TManagedPtr<AUnitProxy>& target);
    static bool AnyAliveUnitCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& stop);
    static bool IsCannibalFoodTargetCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& stop);
    static bool LatchUnitCompare(const AUnit& unit, const AUnit& other, const AUnit* best, bool& stop);
    bool SetSick(bool value);
    bool SetDefenseRoar(bool value);
    bool IsAwayFromFlock(float value);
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
    bool IsTerritoryAllowed() const;
    int GetDriveRateIndex(const Toshi::TCString& name);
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
    __declspec(dllexport) bool IsHurt() const;   // inline in AActiveUnit.cpp: SetHurt has it inlined, AHurtDrive::Need calls this copy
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
    virtual bool EatUnit(float amount);
    bool IsFlockAlpha() const;
    virtual bool WantFlockImpulse() const;
    virtual void SetFlock(AFlock* flock);
    virtual float GetVisibility() const;
#ifdef AACTIVEUNIT_HASTARGET_NOT_INLINED        // the original calls it in ADinoBehaviourLOD.cpp
    bool HasTarget();
#else
    __declspec(dllexport) bool HasTarget()
    {
        if (GetTargetedUnit())
        {
            return true;
        }
        return false;
    }
#endif
    virtual bool WantThreatScale() const;
    virtual bool IsSerialiseable();

protected:
    virtual void GetSceneGraphType(bool& isAnimated, int& type);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual bool Imp_UpdateMovement(float deltaTime);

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
public:
    bool UpdateDecay(float deltaTime);
    void LeaveFlock();
protected:

    /* 0x7C */ ADirectivesList m_oDirectives;
    /* 0xA0 */ ADriveManager* m_pDriveManager;
    /* 0xA4 */ unsigned char m_ucDrive;                  // name: caller (compared with DRIVE_DEAD, DRIVE_SOCIAL and DRIVE_COMMAND)
    /* 0xA5 */ unsigned char m_unkA5;
    /* 0xA6 */ unsigned char m_unkA6;
    /* 0xA8 */ AUnitBehaviour* m_pBehaviour;
    /* 0xAC */ AUnitTerritory* m_pTerritory;
    /* 0xB0 */ AFlock* m_pFlock;
    /* 0xB4 */ float m_unkB4;
    /* 0xB8 */ float m_fUnkB8;                       // a random number from 0 to 1
    /* 0xBC */ Toshi::TVector3 m_oTargetPosition;
    /* 0xC8 */ Toshi::TManagedPtr<AUnitProxy> m_oTargetedUnit;
    /* 0xCC */ ALocator* m_pAttachLocator;     // name: caller (GrabTarget: the locator that holds this unit)
    /* 0xD0 */ Toshi::TManagedPtr<AUnitProxy> m_unkD0;
    /* 0xD4 */ Toshi::TManagedPtr<AUnitProxy> m_oMusterTarget;
    /* 0xD8 */ Toshi::TManagedPtr<AUnitProxy> m_unkD8; // released by SetDefenseRoar(false) and the dtor
    /* 0xDC */ AUnitTimer m_oLookTimer; // name: guess (caller)
    /* 0xE8 */ int m_iRand;
    /* 0xEC */ float m_unkEC;
    /* 0xF0 */ Toshi::TManagedPtr<AUnitProxy> m_oActionUnit; // name: caller (AttachActionUnit, DestroyActionUnit)
    /* 0xF4 */ APerception* m_pPerception;
    /* 0xF8 */ float m_afDriveRate[7];
    /* 0x114 */ float m_afVar[13];
    /* 0x148 */ Toshi::TVector3 m_unk148;
    /* 0x154 */ Toshi::TVector3 m_unk154;
    /* 0x160 */ int m_iSteerEffect;
    /* 0x164 */ unsigned int m_uiActiveFlags;
    /* 0x168 */ int m_unk168;
    /* 0x16C */ float m_fVisibility;
    /* 0x170 */ float m_unk170;
    /* 0x174 */ float m_unk174;
    /* 0x178 */ Toshi::TVector3 m_oMusterPoint;           // name: caller (AUnitDinosaur::MusterUnit)
    /* 0x184 */ float m_unk184;
    /* 0x188 */ Toshi::TManagedPtr<AUnitProxy> m_oNearbyLure;
    /* 0x18C */ unsigned int m_uiNoAttackFlags;
    /* 0x190 */ AUnitTimers m_oTimers;                 // name: function (IsTimerUp)
    /* 0x20C */ float m_unk20C;

private:
    static AAccessorTable ms_oAccessorTable;
    static const char* m_szVarNames[19];

public:
    __declspec(dllexport) static AUnitOrders* __stdcall StaticGetOrders()
    {
        return AUnit::StaticGetOrders();
    }
public:
    virtual bool GetIconType(unsigned int &, Toshi::TVector3 &, int &, int &, AUnitIconNode &);

public:
    virtual void InitialiseUnit(Toshi::TVector3 const &, Toshi::TVector3 const &);

public:
    virtual unsigned char GetCurrentDrive() const;

public:
    virtual bool IsPlaymate(unsigned short) const;

public:
    virtual bool IsPreferredPrey(unsigned short) const;

public:
    virtual bool LoadUnitVariables();

public:
    virtual int GetTraitIndex(Toshi::TCString const &);

public:
    virtual bool IsUnitDead() const;

public:
    virtual void UnitHasExitedBuilding(AUnit &, AUnit::LeaveBuildingReason);

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual bool SerialiseTest();

public:
    virtual void SetUnitStuck(bool);

protected:
    virtual bool OnCreate();

protected:
    virtual void OnDestroy();

protected:
    virtual void Imp_UpdateControl(float);

protected:
    virtual void Imp_GetSteeringEffect(float, Toshi::TVector3 &, Toshi::TVector3 &);

public:
    virtual void RipUnitAttach(AAnimBreakpoint const *);

public:
    virtual void PlayAnimTargetCallback(AAnimBreakpoint const *);

public:
    virtual ~AActiveUnit();
    void DrivesSwitched();
    bool LookAtPosition(const Toshi::TVector3&, bool, float);
    bool IsRoad(const Toshi::TVector3&, float);
    bool AttachActionUnit(const Toshi::TCString&, const Toshi::TCString&, float, bool);
    bool IsUnitScaredOfMe(AUnit &);
    void SetCreatureSteerTraits();
    void SetIsNearLure(const Toshi::TManagedPtr<AUnitProxy>&);
    AParam CanJoinTargetFlock(const AParams& params);
    AParam IsTargetFlockBetter(const AParams& params);
    AParam GetFlockTarget(const AParams& params);
    AParam SetFlockHungerNeed(const AParams& params);
    AParam UpdateFlockAway(const AParams& params);
    AParam Print(const AParams& params);
    AParam LockDeadPose(const AParams& params);
    AParam SetDeadTranslate(const AParams& params);
    AParam LockTargetMachine(const AParams& params);
    AParam IsNextDrive(const AParams& params);
    AParam SetTargetPoint(const AParams& params);
    AParam PushTarget(const AParams& params);
    AParam LatchOnTarget(const AParams& params);
    AParam UnLatchFromTarget(const AParams& params);
    AParam SeekTarget(const AParams& params);
    AParam SeekTargetOffset(const AParams& params);
    AParam SeekTargetOffsetParam(const AParams& params);
    AParam SeekBehindTarget(const AParams& params);
    AParam SeekPosOffset(const AParams& params);
    AParam AcquireWaterPoint(const AParams& params);
    AParam FaceWaterPoint(const AParams& params);
    AParam AvoidTarget(const AParams& params);
    AParam SetSpeedModifierRun(const AParams& params);
    AParam UpdateFleeSpeed(const AParams& params);
    AParam FaceTarget(const AParams& params);
    AParam FaceTargetInstant(const AParams& params);
    AParam FaceTargetLocator(const AParams& params);
    AParam FaceTargetsFacing(const AParams& params);
    AParam FaceLand(const AParams& params);
    AParam FaceSetPosition(const AParams& params);
    AParam FenceLeapSnap(const AParams& params);
    AParam FenceLeapInterp(const AParams& params);
    AParam FenceShockFall(const AParams& params);
    AParam FaceSideOnToTarget(const AParams& params);
    AParam StepBackFromTarget(const AParams& params);
    AParam StepBack(const AParams& params);
    AParam SetLockFacing(const AParams& params);
    AParam SetTransfromFromLocator(const AParams& params);
    AParam IsTargetStationary(const AParams& params);
    AParam IsSteerStuck(const AParams& params);
    AParam EnterBuilding(const AParams& params);
    AParam SeekBuildingEntranceOffset(const AParams& params);
    AParam PlaySound(const AParams& params);
    AParam PlayDistressedSound(const AParams& params);
    AParam IsTargetOnLeft(const AParams& params);
    AParam IsFacingTarget(const AParams& params);
    AParam IsFacingTargetUnit(const AParams& params);
    AParam IsFacingTargetsFacing(const AParams& params);
    AParam IsFacingOppositeTargetsFacing(const AParams& params);
    AParam SetRandomTimerBetween(const AParams& params);
    AParam IsTimerUp(const AParams& params);
    AParam AddTerritoryFactor(const AParams& params);
    AParam IsInGrazeArea(const AParams& params);
    AParam IsInWaterArea(const AParams& params);
    AParam IsAwayFromWater(const AParams& params);
    AParam AcquireTree(const AParams& params);
    AParam EatFromTree(const AParams& params);
    AParam SetTargetsTargetToMe(const AParams& params);
    AParam SetTargetToFaceMe(const AParams& params);
    AParam AcquireFence(const AParams& params);
    AParam AcquireBuilding(const AParams& params);
    AParam IsTargetPosWaterArea(const AParams& params);
    AParam IsTargetHuman(const AParams& params);
    AParam IsTargetVehicle(const AParams& params);
    AParam ControlHuman(const AParams& params);
    AParam KillHuman(const AParams& params);
    AParam AcquireHuman(const AParams& params);
    AParam IsTargetInBuilding(const AParams& params);
    AParam IsKillCause(const AParams& params);
    AParam PlayAnimState(const AParams& params);
    AParam PlayAnimStateLooping(const AParams& params);
    AParam PlayAnimLooping(const AParams& params);
    AParam PlayAnim(const AParams& params);
    AParam PlayAnimInstant(const AParams& params);
    AParam PlayAnimInstantRandom(const AParams& params);
    AParam PlayAnimSpeed(const AParams& params);
    AParam PlayAnimLinked(const AParams& params);
    AParam AddRandomAnimation(const AParams& params);
    AParam IsAnimPlayingTarget(const AParams& params);
    AParam SetRunMode(const AParams& params);
    AParam SetLockLastPoseTarget(const AParams& params);
    AParam SetLockLastPoseParam(const AParams& params);
    AParam IsAnimPlayingParam(const AParams& params);
    AParam IsAnimLoadedParam(const AParams& params);
    AParam StopAnimInstantParam(const AParams& params);
    AParam PlayAnimTarget(const AParams& params);
    AParam StopAnimLinkedTarget(const AParams& params);
    AParam SetAutoMovementBlendTarget(const AParams& params);
    AParam StopAllUserAnimationsTarget(const AParams& params);
    AParam CanWinFatality(const AParams& params);
    AParam StopVehicleTarget(const AParams& params);
    AParam InterpolateVehicleDir(const AParams& params);
    AParam StartLook(const AParams& params);
    AParam SetRandomLookTimer(const AParams& params);
    AParam DestroyActionUnit(const AParams& params);
    AParam LookAtTargetPosition(const AParams& params);
    AParam LookAtLookTargetPosition(const AParams& params);
    AParam LookAtRandomPosition(const AParams& params);
    AParam LookAtRandomPositionExtent(const AParams& params);
    AParam LookAt(const AParams& params);
    AParam UpdateVariable(const AParams& params);
    AParam UpdateDeltaVariable(const AParams& params);
    AParam UpdateDeltaTraitVariable(const AParams& params);
    AParam HurtTargetUnit(const AParams& params);
    AParam TargetHurtMe(const AParams& params);
    AParam AcquireCannibalFoodTarget(const AParams& params);
    AParam AcquirePrefPrey(const AParams& params);
    AParam AcquireDinoTargetInProximity(const AParams& params);
    AParam WithinTargetDistance(const AParams& params);
    AParam WithinTargetDistanceParam(const AParams& params);
    AParam InTargetProximity(const AParams& params);
    AParam InTargetProximityRadius(const AParams& params);
    AParam InSetPosProximity(const AParams& params);
    AParam InSetPosProximityRadius(const AParams& params);
    AParam InSetNuzzleProximity(const AParams& params);
    AParam CanKnockTarget(const AParams& params);
    AParam CanLatchTarget(const AParams& params);
    AParam CanNuzzleTarget(const AParams& params);
    AParam SetNuzzleTargetPos(const AParams& params);
    AParam CheckTailHittingTarget(const AParams& params);
    AParam IsKnockRecoil(const AParams& params);
    AParam UpdateDecay(const AParams& params);
    AParam SetStuckFlag(const AParams& params);
    AParam IsFenceElectrified(const AParams& params);
    AParam CreateKnockMusterZoneTarget(const AParams& params);
    AParam SetMusterAngry(const AParams& params);
    AParam SetMusterAngryAttack(const AParams& params);
    AParam CanGrabTarget(const AParams& params);
    AParam GrabTarget(const AParams& params);
    AParam PreGrabTarget(const AParams& params);
    AParam ReleaseTarget(const AParams& params);
    AParam AttachTarget(const AParams& params);
    AParam DetachTarget(const AParams& params);
    AParam SwallowScaleTarget(const AParams& params);
    AParam GetMusterTarget(const AParams& params);
    AParam FleeMusterTarget(const AParams& params);
    AParam InMusterTargetRange(const AParams& params);
    AParam DefecateStart(const AParams& params);
    AParam DefecateUpdate(const AParams& params);
    AParam RamFence(const AParams& params);
    AParam DetermineFenceSide(const AParams& params);
    AParam SetFenceExclusion(const AParams& params);
    AParam SeekFenceOffset(const AParams& params);
    AParam FaceFence(const AParams& params);
    AParam LeaveFence(const AParams& params);
    AParam IsTargetMedFence(const AParams& params);
    AParam CanBreakFence(const AParams& params);
    AParam DamageFence(const AParams& params);
    AParam AlertFenceJumpBreakout(const AParams& params);
    AParam ShockDamage(const AParams& params);
    AParam CanLandOnOtherFenceSide(const AParams& params);
    AParam StartDecay(const AParams& params);
    AParam CarnEatTarget(const AParams& params);
    AParam HerbEatTarget(const AParams& params);
    AParam UpdateSleep(const AParams& params);
    AParam SetTargetToSlave(const AParams& params);
    AParam SetTargetFSM(const AParams& params);
    AParam IsTargetFSMRunning(const AParams& params);
    AParam SetNumPassedParam(const AParams& params);
    AParam SetNumPassedParamTarget(const AParams& params);
    AParam GetNumPassedParamTarget(const AParams& params);
    AParam SetPassedParam(const AParams& params);
    AParam SetPassedParamTarget(const AParams& params);
    AParam SetPassedParamTargetKnockDir(const AParams& params);
    AParam SetRand(const AParams& params);
    AParam IsTargetSmall(const AParams& params);
    AParam SetCommandDrive(const AParams& params);
    AParam SetDeathDrive(const AParams& params);
    AParam SendParkEvent(const AParams& params);
    AParam SetRageIcon(const AParams& params);
    AParam SetRampageTime(const AParams& params);
    AParam SetRampageSleepTimer(const AParams& params);
    AParam UpdateRampageHealth(const AParams& params);
    AParam SendComataseEvent(const AParams& params);
    AParam SetDefenseRoarTarget(const AParams& params);
    AParam GetDefenseTarget(const AParams& params);
    static void __stdcall PreCacheGenericBehaviours();
    static void __stdcall PreCacheSpecificBehaviours();
protected:
    enum EGENERIC_BEHAVIOUR_TYPES { };
    static void __stdcall LoadGenericBehaviours(EGENERIC_BEHAVIOUR_TYPES, const Toshi::TCString&);
    static void __stdcall RegisterBehaviourFunctions();
public:
    static bool __stdcall IsPlaymateCompare(const AUnit&, const AUnit&, const AUnit*, bool &);
    static bool __stdcall IsFlockPlaymateCompare(const AUnit&, const AUnit&, const AUnit*, bool &);
    static bool __stdcall FoodPreferredCompare(const AUnit&, const AUnit&, const AUnit*, bool &);
    static bool __stdcall IsNonCannibalFoodTargetCompare(const AUnit&, const AUnit&, const AUnit*, bool &);
    static bool __stdcall KnockMusterCompare(const AUnit&, const AUnit&, const AUnit*, bool &);
    static bool __stdcall EdibleDinosCompare(const AUnit&, const AUnit&, const AUnit*, bool &);
};

#endif
