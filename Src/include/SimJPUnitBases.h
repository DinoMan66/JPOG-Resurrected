// Base classes of the unit classes in Units.dll. They live in SimJP.exe (Units.dll imports their
// constructors, destructors and virtual functions from it), so only what Units.dll uses is declared.
// Object sizes come from the CreateObject allocations of the derived classes: a derived class that
// adds no members is allocated with its base's size.
#ifndef SIMJPUNITBASES_H
#define SIMJPUNITBASES_H
#include "TObject.h"
#include "TRef.h"
#include "TManagedPtr.h"
#include "TNodeList.h"
#include "TPString.h"
#include "TVector.h"
#include "TVector.h"

#define SIMJP_API __declspec(dllimport)

class ASaveData;
class AGameDialog;
struct AUnitIconNode;
class ASteerTraits;
class APerception;
class AFlock;
class AGeom;
class ARoadPoint;
class AAccessorTable;
class AAccessorCollection;
class ARootState;
class AAnimBreakpoint;
class AResearchItem;
class AServiceTarget;
class AUnitBuilding;
namespace Toshi {
class TLightingNode;
class TLString;
class TSphere;
class TCString;
}
class AAnimatableObject;
class AUnitProxy;
class AUnitNNPerception;
class AUnitHashRef;
class AUnitOrders;
class ASteerInteraction;
class ASteerKinematics;
class AKinematicsObstructionArray;
class AActionPoint;
class ARoadSegment;
class AUnit;
class AInteriorNetworkNames
{
public:
    enum NetworkTypes { };
};

// Steering behaviour of a unit
class SIMJP_API ASteer : public Toshi::TObject
{
public:
    enum ASteerType { };

    bool Command_DisconnectFromRoadNetwork() { return Imp_Command_DisconnectFromRoadNetwork(); }

    // the original vtable up to Imp_Create, copied from SimJP's ASteer.h; overloads take their slots in reverse declaration order
    virtual bool Serialise(ASaveData& data, AUnit& unit, int version);        // 3
    virtual bool Deserialise(ASaveData& data, AUnit& unit, int version);
    virtual void PostDeserialiseLink();
    virtual ASteerType GetVehicleType();
    virtual void SetVehicleType(ASteerType type);
    virtual void Command_Elevate(float amount);
    virtual void Command_Rotate(float amount);
    virtual void Command_Translate(const Toshi::TVector2& amount);
    virtual void SetPosition(Toshi::TVector3& position);
    virtual AUnit* GetTargetedUnit() const;                                     // 12
    virtual Toshi::TVector3 GetPosition();
    virtual void GetPosition(Toshi::TVector3& position);
    virtual Toshi::TVector3 GetFacingDir();
    virtual void GetFacingDir(Toshi::TVector3& direction);
    virtual Toshi::TVector3 GetVelocity();
    virtual void GetVelocity(Toshi::TVector3& velocity);
    virtual Toshi::TVector3 GetMovementDir();
    virtual void GetMovementDir(Toshi::TVector3& direction);
    virtual float GetSpeed();                                                   // 21
    virtual const ASteerTraits& GetTraits();
    virtual float GetSpeedRatio();
    virtual float GetAngularVelocity();
    virtual bool SetSeekOffset(float offset);
    virtual float GetSpeedFromModifier(float modifier);                         // 26
    virtual bool IsAvoidanceSteer();
    virtual bool HasQuaternionOrientation();
    virtual void GetOrientation(Toshi::TQuaternion& orientation);
    virtual void SetSpeed(float speed);                                         // 30
    virtual void SetDesiredSpeed(float speed);
    virtual void SetVelocity(const Toshi::TVector3& velocity);
    virtual void SetFacingDir(Toshi::TVector3& direction);
    virtual void SetPositionOffset(const Toshi::TVector3& offset);
    virtual bool DoesSupportSteerInteraction();                                 // 35
    virtual ASteerInteraction* GetCurrentSteerInteraction();
    virtual bool AssignSteerInteraction(ASteerInteraction* interaction);
    virtual bool CancelSteerInteraction();
    virtual unsigned char GetObstructFlags();
    virtual ASteerKinematics* GetSteerKinematics();                             // 40
    bool Create(const Toshi::TVector3& position, AUnit& unit, int lod);

protected:
    void ValidateLOD(int& lod);

    virtual bool Imp_Update(float deltaTime);                                   // 41
    virtual bool Imp_HasArrived() const;
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing);
    virtual bool Imp_Command_WanderPathfindingSpecific();
    virtual bool Imp_Command_WanderLines();
    virtual bool Imp_Command_SeekRandomly();
    virtual bool Imp_Command_StandStill();
    virtual bool Imp_Command_None();
    virtual bool Imp_Command_SetTargetUnit(AUnit& unit, bool flag1, bool flag2, bool flag3);
    virtual bool Imp_Command_SetAvoidUnit(AUnit& unit, float distance, bool flag);
    virtual bool Imp_Command_MaintainDistance(AUnit& unit, float distance);
    virtual bool Imp_Command_SeekActionPoint(const AUnit& unit, const AActionPoint& actionPoint, bool flag);
    virtual bool Imp_Command_SeekDrive(unsigned char drive);
    virtual bool Imp_Command_FaceDirection(const Toshi::TVector3& direction);
    virtual bool Imp_Command_SetPushed(const Toshi::TVector3& direction, float force);
    virtual bool Imp_Command_ConnectToRoadNetwork(ARoadPoint& roadPoint);
    virtual bool Imp_Command_DisconnectFromRoadNetwork();
    virtual bool Imp_Command_SetTargetRoadSegment(ARoadSegment& roadSegment);
    virtual bool Imp_Command_SetTargetBuilding(AUnitBuilding& building, AInteriorNetworkNames::NetworkTypes type);
    virtual void Imp_Draw();                                                    // 60
    virtual void Imp_ChangedLOD(int lod);
    virtual float Imp_GetCollisionRadius();
    virtual void Imp_ClearTarget();
    virtual bool Imp_SetPosition(const Toshi::TVector3& position);
    virtual bool Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod);
    virtual bool Imp_Create(ASteer& other, int lod);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ Toshi::TManagedPtr<AUnitProxy> m_pUnitProxy;
};

// The steering of a unit that stays where it is; only its class is read here
class SIMJP_API AStationarySteer : public ASteer
{
public:
    static Toshi::TClass m_sClass;
};

class SIMJP_API ABalloonSteer : public ASteer
{
public:
    static Toshi::TClass m_sClass;

    /* 0x014 */ unsigned char m_unk14[0x254];
    /* 0x268 */ int m_unk268;
};

class AUnit;

class AUnitBehaviourMgr;

class AUnitFactoryUnitType;

class SIMJP_API AUnitFactory : public Toshi::TObject
{
public:
    // In-class inline as in SimJP's AUnitManager.h
    AUnitFactoryUnitType* GetUnitType(const Toshi::TPCString& name)
    {
        AUnitFactoryUnitType* type = FindUnitType(name);
        if (!type)
        {
            type = LoadUnitType(name);
        }
        return type;
    }

private:
    AUnitFactoryUnitType* LoadUnitType(const Toshi::TPCString& name);
    AUnitFactoryUnitType* FindUnitType(const Toshi::TPCString& name);

    /* 0x04 */ unsigned char m_unk04[0x10];    // the list of unit types
};

class SIMJP_API AUnitManager
{
public:
    static AUnitManager* __stdcall GetSingleton() { return ms_pSingleton; }      // name: guess
    AUnitFactory* GetUnitFactory() { return &m_oUnitFactory; }
    void SerialiseUnitProxy(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>& unit);
    void DeserialiseUnitProxy(ASaveData& data, Toshi::TManagedPtr<AUnitProxy>& unit);
    void DestroyUnit(AUnit* unit);
    AUnit* CreateUnit(const char* typeName, const Toshi::TVector3& position, const Toshi::TVector3& direction);
    Toshi::TNodeList<AUnit>& GetUnitList() { return m_oUnitList; }
    AUnitBehaviourMgr* GetBehaviourManager() const { return m_pBehaviourManager; }

private:
    static AUnitManager* ms_pSingleton;

    /* 0x00000 */ unsigned char m_unk00000[0x28];
    /* 0x00028 */ AUnitFactory m_oUnitFactory;
    /* 0x0003C */ unsigned char m_unk0003C[0x1100C];
    /* 0x11048 */ AUnitBehaviourMgr* m_pBehaviourManager;
    /* 0x1104C */ unsigned char m_unk1104C[0x8028];
    /* 0x19074 */ Toshi::TNodeList<AUnit> m_oUnitList;
};

class SIMJP_API ADinoConstants
{
public:
    static const int DinoClassNames[];
};

class PProperties;

// A unit type, only as far as Units reads it
class AUnitFactoryUnitType
{
public:
    const char* GetName() const { return m_oTypeName.GetCString().GetString(0); }
    SIMJP_API const PProperties* GetSubSection(const char* name);
    SIMJP_API bool GetUnitAttribute(Toshi::TPCString& out, const Toshi::TPCString& section, const Toshi::TPCString& key);
    SIMJP_API bool GetUnitAttribute(float& out, const Toshi::TPCString& section, const Toshi::TPCString& key);

private:
    /* 0x00 */ unsigned char m_unk00[0xC];
    /* 0x0C */ Toshi::TPCString m_oTypeName;
};

class SIMJP_API AUnit : public Toshi::TObject, public Toshi::TNodeList<AUnit>::TNode
{
public:
    enum AUnitLOD
    {
        AUnitLOD_0
    };
    static const float DAMAGE_INFINITE;    // damage that kills any unit
    enum UnitHurtType
    {
        UnitHurtType_0
    };
    // the enumerator values are not known yet
    enum LureType { };
    enum UnitHealType { };
    enum LeaveBuildingReason { };
    enum Statistic { };
    enum AUnitHashException
    {
        AUnitHashException_0,
        AUnitHashException_1
    };
    // the flags that Units.dll tests (names: AUnit.h)
    enum UNITFLAG
    {
        UNITFLAG_DYING = 0x00000200,
        UNITFLAG_BUILDING = 0x00002000,
        UNITFLAG_VISITOR = 0x00008000,
        UNITFLAG_ACTIVEUNIT = 0x00200000
    };

    AUnit();
    virtual ~AUnit();
    static AUnitOrders* __stdcall StaticGetOrders();

    // The virtual functions of AUnit in the order of SimJP's vtable (??_7AUnit@@6B@, slots 3 to 108; slots 0 to 2
    // are TObject's). Units.dll calls some of them through the vtable and points callbacks at others, so the
    // slots must be right; the list is the one of SimJP's AUnit.h.
    virtual AUnitOrders* GetOrders();
    virtual void SetSimLOD(AUnit::AUnitLOD) = 0;
    virtual AUnit::AUnitLOD GetSimLOD() const = 0;
    virtual AGameDialog* GetDialog() const;
    virtual void GetStats(Statistic* statistics, float* values, unsigned int* extra, int count) const;
    virtual void GetStatsEx(Statistic* statistics, float* values, unsigned int* extra, int count) const;
    virtual bool GetIconType(unsigned int& icon, Toshi::TVector3& position, int& x, int& y, AUnitIconNode& node);
    virtual bool ShowDetailsIfInfoState();
    virtual void InitialiseUnit(const Toshi::TVector3&, const Toshi::TVector3&);
    virtual const ASteerTraits* GetUnitSteerTraits();
    virtual unsigned char GetCurrentDrive() const = 0;
    virtual bool DoesSatisfyDrive(unsigned char) const = 0;
    virtual bool DoesSatisfyAnyDrives(unsigned char) const = 0;
    virtual bool EatUnit(float amount);
    virtual void SetAnimatableTranslateDirect(const Toshi::TVector3& translation);
    virtual void SetSize(float size);
    virtual void SetSizeDeltaIncr(float delta, float time);
    virtual void SetSizeDeltaDecr(float delta, float time);
    virtual APerception* GetPerception() const;
    virtual float GetVisibility() const;
    virtual float GetKillExpScore() const;
    virtual AFlock* GetFlock() const;
    virtual void SetFlock(AFlock* flock);
    virtual bool WantFlockImpulse() const;
    virtual unsigned short GetUnitFlagID() const;
    virtual bool IsPlaymate(unsigned short unitFlagId) const;
    virtual bool IsPreferredPrey(unsigned short unitFlagId) const;
    virtual bool WantThreatScale() const;
    virtual void SetUnitHashRef(AUnitHashRef*) = 0;
    virtual void SetHashTimeStamp(unsigned int) = 0;
    virtual unsigned int const GetHashTimeStamp() const = 0;
    virtual AUnitHashRef* GetUnitHashRef() const = 0;
    virtual AUnitNNPerception* GetNNPerception() const = 0;
    virtual bool IsHashExclude() const = 0;
    virtual AUnit::AUnitHashException SetHashException(AUnit::AUnitHashException) = 0;
    virtual bool IsHashException() const = 0;
    virtual bool LoadUnitVariables();
    virtual const float GetVar(unsigned int index) const;
    virtual void SetVar(unsigned int var, float value);
    virtual const char* GetVarName(unsigned int var) const;
    virtual int GetTraitIndex(const Toshi::TCString&);
    virtual int GetNumTraits() const;
    virtual void SetTrait(unsigned int trait, float value);
    virtual float GetTrait(unsigned int trait) const;
    virtual bool DoesHaveUnitCountIdentifier();
    virtual void SetUnitCountIdentifier(unsigned int identifier);
    virtual unsigned int GetUnitCountIdentifier();
    virtual unsigned int GetUnitCountMaximum();
    virtual bool IsUnitDead() const;
    virtual const AGeom* GetCollisionGeom();
    virtual void RefreshCollisionGeom();
    virtual void UnitExitPark();
    virtual void UnitHasEnteredBuilding(AUnit& building);
    virtual void UnitHasExitedBuilding(AUnit& unit, AUnit::LeaveBuildingReason reason);
    virtual void HurtUnit(float amount, UnitHurtType type, AUnit* source);
    virtual void HealUnit(float amount, UnitHealType type, AUnit* source);
    virtual bool ChooseUnitToDie(AUnit* unit);
    virtual void UndoChooseUnitToDie();
    virtual bool IsUnitWaitingToDie() const;
    virtual bool IsUnitAttached() const;
    virtual void SetUnitIsAttached(bool attached);
    virtual float GetMusterRange();
    virtual void MakePanic(AUnit* source);
    virtual void StopPanic();
    virtual bool IsWaitingToBeRescued();
    virtual bool SetBeingRescued();
    virtual bool IsBeingRescued();
    virtual bool SetRescued();
    virtual bool HasBeenRescued();
    virtual bool IsSerialiseable();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual void PostDeserialiseLink();
    virtual bool SerialiseTest();
    virtual bool MakeSick(unsigned int type, float amount);
    virtual bool IsSick() const;
    virtual bool UpdateSickness(float deltaTime);
    virtual void BreakWall(const Toshi::TVector3& from, const Toshi::TVector3& to);
    virtual bool IsCarnivoreLure();
    virtual bool IsHerbivoreLure();
    virtual void SetLureType(LureType type);
public:
    virtual void AddToTerrainScore();
    virtual bool CanCheckForSteerInteraction();
    virtual void HaveAssignedSteerInteraction();
    virtual void SetUnitStuck(bool stuck);
    virtual bool TransferControlJumpToUnit();
    virtual void OnParkEmergencyModeChange(bool emergency);
    virtual void OnParkClosingChange(bool closing);
    virtual void SetLightingNode(Toshi::TLightingNode* node);
    virtual void RoadPointInvalidated(ARoadPoint* roadPoint);
protected:
    virtual bool OnCreate();
protected:
    virtual void OnPostCreate();
protected:
    virtual void OnDestroy();
protected:
    virtual void OnLODChange();
    virtual void Imp_UpdateControl(float deltaTime);
    virtual bool Imp_UpdateMovement(float deltaTime);
    virtual void Imp_UpdateAesthetics(float deltaTime);
protected:
    virtual Toshi::TLString Imp_GetScreenName() const;
protected:
    virtual void Imp_GetSteeringEffect(float deltaTime, Toshi::TVector3& force, Toshi::TVector3& torque);
    virtual AAccessorTable* GetAccessorTable();
protected:
    virtual Toshi::TClass& GetSteerClass() const;
protected:
    virtual void LoadTraits();
protected:
    virtual void SerialiseSteeringObject(ASaveData& data);
    virtual void DeserialiseSteeringObject(ASaveData& data);
protected:
    virtual ARootState* CreateJumpToUnitState();
    virtual void DeleteComponents() = 0;
public:

    AUnitManager* GetUnitManager() const { return m_pUnitManager; }
    AUnitFactoryUnitType* GetTypeInfo() const { return m_pTypeInfo; }
    bool SwitchSteeringClass(const Toshi::TClass& steerClass);

    // 0x004: the unit manager's list of units (TNode)
    /* 0x010 */ ASteer* m_pSteer;           // name: caller (AUnitBalloon::GetBalloonSteer)
    /* 0x014 */ unsigned int m_unk14;       // flag bits
    /* 0x018 */ unsigned short m_usUnitFlagID;     // names: SimJP's AUnit.h
    /* 0x01C */ float* m_pfTraits;
    /* 0x020 */ bool m_bSelectable;
    /* 0x024 */ Toshi::TManagedPtr<AUnitProxy> m_oProxy;
    /* 0x028 */ unsigned char m_unk28[4];
    /* 0x02C */ AUnitFactoryUnitType* m_pTypeInfo;

protected:
    static AUnitManager* m_pUnitManager;
};

class AUnitComponent;
class ACommonBuildingComponent;

class SIMJP_API AVisibleUnit : public AUnit
{
public:
    const AUnitComponent* GetComponentExactly(const Toshi::TClass& componentClass) const;
    const AUnitComponent* GetComponent(const Toshi::TClass& componentClass) const;
    bool SetControl(bool control);
    bool SetMovement(bool movement);
    bool SetHashing(bool hashing);
    bool SetHashExclude(bool exclude);

    // the pure virtual functions of AUnit that AVisibleUnit implements (??_7AVisibleUnit@@6B@)
    virtual void SetSimLOD(AUnit::AUnitLOD lod);
    virtual AUnit::AUnitLOD GetSimLOD() const;
    virtual unsigned char GetCurrentDrive() const;
    virtual bool DoesSatisfyDrive(unsigned char drive) const;
    virtual bool DoesSatisfyAnyDrives(unsigned char drives) const;
    virtual void SetUnitHashRef(AUnitHashRef* ref);
    virtual void SetHashTimeStamp(unsigned int stamp);
    virtual unsigned int const GetHashTimeStamp() const;
    virtual AUnitHashRef* GetUnitHashRef() const;
    virtual AUnitNNPerception* GetNNPerception() const;
    virtual bool IsHashExclude() const;
    virtual AUnit::AUnitHashException SetHashException(AUnit::AUnitHashException exception);
    virtual bool IsHashException() const;
    virtual bool OnCreate();
    virtual void OnPostCreate();

    // the virtual functions new in AVisibleUnit, slots 108 to 128 (the list of SimJP's AActiveUnit.h)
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
    virtual void RipUnitAttach(const AAnimBreakpoint* breakpoint);
    virtual void PlayAnimTargetCallback(const AAnimBreakpoint* breakpoint);
    virtual void FillAccessorCollection(AAccessorCollection& collection);
    virtual void SetResearchUpgradeEffect(AResearchItem* item, bool enable);
    virtual const Toshi::TSphere& GetBoundingSphere() const;
protected:
    virtual void LoadINX();
    virtual void CreateCollisionGeom();
    virtual void SetAnimBreakpoints();
    virtual float GetAutoWalkSpeedModifier();
    virtual float GetAutoRunSpeedModifier();
    virtual void OnRenderChange(bool enabled);
    virtual bool InitialLoadSteeringObject(const Toshi::TClass& steerClass);
    virtual void GetSceneGraphType(bool& isAnimated, int& type);

    virtual void Imp_UpdateControl(float deltaTime);
    virtual bool Imp_UpdateMovement(float deltaTime);
    virtual void Imp_UpdateAesthetics(float deltaTime);

public:
    AAnimatableObject* GetAnimatableObject() const { return m_pAnimatableObject; }

protected:

    /* 0x030 */ AAnimatableObject* m_pAnimatableObject;
};

// The visitor base class; only the dinosaurs a visitor has seen are reached from Units.dll.
class SIMJP_API AQualities
{
public:
    unsigned int GetDinoSeenMask() const;
};

class SIMJP_API AVisitorInterface : public AVisibleUnit
{
public:
    // In-class inline: AUnitVisitorDialog::RefreshDinoList reads the member in place. name: guess
    const AQualities& GetDinoExperience() const
    {
        return m_oDinoExperience;
    }

private:
    /* 0x034 */ unsigned char m_unk34[0x98];
    /* 0x0CC */ AQualities m_oDinoExperience;      // AEQualities in SimJP
};

class SIMJP_API AUnitStaff : public AVisibleUnit
{
public:
    AUnitStaff();
    virtual ~AUnitStaff();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void JumpToDepot();

    // the virtual functions new in AUnitStaff, slots 129 to 144 (??_7AUnitStaff@@6B@; the list of SimJP's AUnitStaff.h)
    virtual void CmdIncomingVisitors();
    virtual void CmdGoTo(const Toshi::TVector3& point);
    virtual void CmdLand(const AUnitBuilding& building);
    virtual bool CmdCrashBalloon();
    virtual void AllowUserControl(bool allow);
    virtual bool IsUserControlAllowed() const;
    virtual bool UserHasControl() const;
    virtual bool CmdRequestUserControl();
    virtual void CmdRemoveUserControl();
    virtual void SetDepot(AUnit* depot);
    virtual AUnit* GetDepot();
    virtual const AServiceTarget* GetCurrentServiceTarget();
    virtual void OrdersBroken();
    virtual void FireStaff();
    virtual void StaffFiredByDepot();
    virtual void HaveCleanedBuilding(AUnitBuilding* building, float amount);

    /* 0x034 */ unsigned char m_unk34[0x4C];
};

class SIMJP_API AUnitVehicle : public AVisibleUnit
{
public:
    AUnitVehicle();
    virtual ~AUnitVehicle();

    /* 0x034 */ unsigned char m_unk34[0x174];
};

class SIMJP_API AUnitBuilding : public AVisibleUnit
{
public:
    AUnitBuilding();
    virtual ~AUnitBuilding();
    virtual bool OnCreate();
    virtual void OnDestroy();
    virtual bool Serialise(ASaveData& saveData);
    virtual bool Deserialise(ASaveData& saveData);
    virtual void HurtUnit(float amount, AUnit::UnitHurtType type, AUnit* attacker);
    const ACommonBuildingComponent* GetCommonBuildingComponent() const;
    AUnitBuilding* GetMasterBuilding();
    static void __stdcall LinkBuildings(AUnitBuilding& a, AUnitBuilding& b);

    /* 0x034 */ unsigned char m_unk34[0xE4];
};

// The building components, only as far as Units reads them
class ACommonBuildingComponent
{
public:
    /* 0x00 */ unsigned char m_unk00[0x3C];
    /* 0x3C */ int m_iHealth;
};

class SIMJP_API AHatcheryComponent
{
public:
    static Toshi::TClass m_sClass;
    void SetDinoProductionEnabled(bool enabled);
    void RefreshDinoType();

    // names: SimJP's AHatcheryComponent.h
    /* 0x00 */ unsigned char m_unk00[0x18];
    /* 0x18 */ int m_iCurrentDinoType;
    /* 0x1C */ int m_iNumberDemanded;
};

#include "SimJPDialogBases.h"

class SIMJP_API AUnitBuildingDialog : public AUnitDialog
{
public:
    AUnitBuildingDialog(const char* name);
    virtual ~AUnitBuildingDialog();
    virtual bool OnActivate();
    virtual bool OnDeactivate();
};

class SIMJP_API AUnitStaffDialog : public AUnitDialog
{
public:
    AUnitStaffDialog(const char* name);
    virtual ~AUnitStaffDialog();
};

// In-line in SimJP's ASteer.h; defined here, where AUnit and AUnitProxy are complete. The units inline it.
inline bool ASteer::Create(const Toshi::TVector3& position, AUnit& unit, int lod)
{
    ValidateLOD(lod);
    m_pUnitProxy = unit.m_oProxy;
    return Imp_Create(*unit.GetUnitSteerTraits(), position, lod);
}

#endif
