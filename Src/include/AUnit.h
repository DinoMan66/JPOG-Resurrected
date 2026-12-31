// AUnit (SimJP.exe): base class of everything placed in the park. Most members here are the
// defaults that derived units override; member names follow the accessors that use them.
#ifndef AUNIT_H
#define AUNIT_H
#include "TObject.h"
#include "TVector.h"
#include "TManagedPtr.h"
#include "TLString.h"
#include "TNodeList.h"

#include "TPString.h"
#include "TLString.h"
#include "TVector.h"
#include "TNodeList.h"
#include "TSystem.h"

class AGeomTemplate;
class ASteerTraits;
struct ATerrainFootprintObstructionData;
class AUnitFactoryUnitType;
class AUnitStaticData;
class PProperties;
class PPropertyName;
class PPropertyValue;
class AUnitOrders;
class AGameDialog;
class ARootState;
class AUnitHashRef;
class AUnitNNPerception;

namespace Toshi {
class TLightingNode;

} // namespace Toshi

using Toshi::TClass;
using Toshi::TObject;

#include "AAccessorTable.h"
class AFlock;
class AGeom;
class APerception;
class ARoadPoint;
class ASteer;
class ASteerTraits;
class AUnit;
class AUnitBuilding;
class AUnitManager;
struct AUnitIconNode;

class AUnitSelection;

class AUIDMap;

// The reference count is at 0x04, the node in a bucket of the AUIDMap at 0x08.
class __declspec(dllexport) AUnitProxy : public Toshi::TObject, public Toshi::TRefCountBase, public Toshi::TNodeList<AUnitProxy>::TNode
{
public:
    /* 0x14 */ AUnit* m_pUnit;

    /* 0x18 */ unsigned int m_uiUID;            // name: caller (AUIDMap::Retrieve compares it with the id)
    /* 0x1C */ AUIDMap* m_pUIDMap;
public:
    void SetUnit(AUnit* unit);
    AUnit* GetUnit()
    {
        return m_pUnit;
    }

private:
    void SetUIDMap(AUIDMap& map);

    TOSHI_DECLARE_CLASS(AUnitProxy)

public:
    virtual void Delete();
};

class ASaveData;
class AUnit : public Toshi::TObject, public Toshi::TNodeList<AUnit>::TNode
{
    friend class AActualStaffController;
    friend class AMusterTrigger;
    friend class AEnvironmentManager;
    friend class ACreatureSteer;
    friend class AHelipadEntranceComponent;
    friend class AUnitStaff;
    friend class AUnitVaccinationOrderPopup;
    friend class ASafariSteer;
    friend class AFollowState;
    friend class AMiniBalloonState;
    friend class AMiniRgrAttackState;
    friend class AWeatherManager;
    friend class AVisSafariComponent;
    friend class AVisBalloonComponent;
    friend class ARoadSegment;
    friend class ARoadPairInteraction;
    friend class AAttachmentObject;
    friend class AUnitFactory;
    friend class AMiniSafariState;
    friend class AMission;
    friend class ADinoSummaryDialog;
    friend class ADefaultState;
    friend class AUnitDinosaur;
    friend class AVisRideComponent;
    friend class AVisViewingComponent;
    friend class AActiveUnit;
    friend class ADinoPerception;
    friend class ASecurityCameraComponent;
    friend class AUnitComponent;
    friend class AUnitManager;
    friend class AMiniGameState;
    friend class ALODRoadSteer;
    friend class ADinoAnalyserComponent;
    friend class AStructureSummaryDialog;
    friend class AEnclosureAnalyser;
    friend class AInteriorPath;
    friend class ASteer;
    friend class AServiceTarget;
    friend class AUnitSelection;
    friend class AUnitFood;
    friend class AParkInfo;
    friend class ARoadIntersection;
    friend class ATurretComponent;
    friend class ASafariPoint;
    friend class AShootingUnitComponent;
    friend class AInteriorSpecialPath;
    friend class AScopeCamera;
    friend class AAvoidBeaconComponent;
    friend class ASelectState;
    friend class AHelicopterSteer;
    friend class AGameMenuState;

public:
    AUnit();
    virtual ~AUnit();

    enum UNITFLAG
    {
        UNITFLAG_DRINKABLEWATER = 0x00000002,
        UNITFLAG_WASTE = 0x00000004,
        UNITFLAG_SELECTABLE = 0x00000008,
        UNITFLAG_HASHING = 0x00000020,
        UNITFLAG_CONTROL = 0x00000040,
        UNITFLAG_MOVEMENT = 0x00000080,
        UNITFLAG_AESTHETICS = 0x00000100,
        UNITFLAG_DYING = 0x00000200,
        UNITFLAG_TREE = 0x00000400,
        UNITFLAG_DINOSAUR = 0x00000800,
        UNITFLAG_HUMAN = 0x00001000,
        UNITFLAG_BUILDING = 0x00002000,
        UNITFLAG_STAFF = 0x00004000,
        UNITFLAG_VISITOR = 0x00008000,
        UNITFLAG_WALL = 0x00010000,
        UNITFLAG_VEHICLE = 0x00020000,
        UNITFLAG_FLATTENATTERRAINHEIGHT = 0x00040000,
        UNITFLAG_LURE = 0x00080000,
        UNITFLAG_ACTIVEUNIT = 0x00200000,
        UNITFLAG_WETWEATHERBIASED = 0x00800000,
        UNITFLAG_DRYWEATHERBIASED = 0x01000000,
        UNITFLAG_HELICOPTER = 0x08000000
    };

    enum LureType { };
    enum UnitHealType { };
    enum UnitHurtType { };
    static const float DAMAGE_INFINITE;    // damage that kills any unit
    enum LeaveBuildingReason { };
    enum Statistic { };
    enum AUnitLOD { };
    enum AUnitHashException { };

    unsigned int GetUnitFlags() const
    {
        return m_uiUnitFlags;
    }
protected:
    void SetUnitManagerPtr(AUnitManager* unitManager);
public:
protected:
    void SetUID(unsigned int uid);
protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();
public:
    __declspec(dllexport) void SetSelectable(bool selectable)
    {
        m_bSelectable = selectable;
    }
    __declspec(dllexport) bool IsUnitInBuilding() { return GetCurrentlyInsideBuilding() != 0; }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsSameSpecies(const AUnit& other) const
    {
        return m_pTypeInfo == other.m_pTypeInfo;
    }
    __declspec(dllexport) ASteer* GetSteerPointer()
    {
        return m_pSteer;
    }
    // In-class inline: the original never calls these two out of line.
    __declspec(dllexport) ASteer& GetSteer()
    {
        return *m_pSteer;
    }
    __declspec(dllexport) static AUnit* __stdcall GetUnitFromProxy(const Toshi::TManagedPtr<AUnitProxy>& proxy)
    {
        return proxy.Get() == 0 ? 0 : proxy.Get()->GetUnit();
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AUnitManager* GetUnitManager() const
    {
        return m_pUnitManager;
    }
    __declspec(dllexport) unsigned int GetUID() const
    {
        return m_uiUID;
    }
    bool FlattenAtTerrainHeight() const;
    __declspec(dllexport) bool IsHelicopter() const
    {
        if (m_uiUnitFlags & UNITFLAG_HELICOPTER)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsWetWeatherBiased() const
    {
        if (m_uiUnitFlags & UNITFLAG_WETWEATHERBIASED)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsDryWeatherBiased() const
    {
        if (m_uiUnitFlags & UNITFLAG_DRYWEATHERBIASED)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsActiveUnit() const
    {
        if (m_uiUnitFlags & UNITFLAG_ACTIVEUNIT)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsLure() const
    {
        if (m_uiUnitFlags & UNITFLAG_LURE)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsVehicle() const
    {
        if (m_uiUnitFlags & UNITFLAG_VEHICLE)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsWall() const
    {
        if (m_uiUnitFlags & UNITFLAG_WALL)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsVisitor() const
    {
        if (m_uiUnitFlags & UNITFLAG_VISITOR)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsStaff() const
    {
        if (m_uiUnitFlags & UNITFLAG_STAFF)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsBuilding() const
    {
        if (m_uiUnitFlags & UNITFLAG_BUILDING)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsHuman() const
    {
        if (m_uiUnitFlags & UNITFLAG_HUMAN)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsDinosaur() const
    {
        if (m_uiUnitFlags & UNITFLAG_DINOSAUR)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsTree() const
    {
        if (m_uiUnitFlags & UNITFLAG_TREE)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsDying() const
    {
        if (m_uiUnitFlags & UNITFLAG_DYING)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsSelectable() const
    {
        if ((m_uiUnitFlags & UNITFLAG_SELECTABLE) && m_bSelectable)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsWaste() const
    {
        if (m_uiUnitFlags & UNITFLAG_WASTE)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsDrinkableWater() const
    {
        if (m_uiUnitFlags & UNITFLAG_DRINKABLEWATER)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsAesthetics() const
    {
        if (m_uiUnitFlags & UNITFLAG_AESTHETICS)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsMovement() const
    {
        if (m_uiUnitFlags & UNITFLAG_MOVEMENT)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsControl() const
    {
        if (m_uiUnitFlags & UNITFLAG_CONTROL)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) bool IsHashing() const
    {
        if (m_uiUnitFlags & UNITFLAG_HASHING)
        {
            return true;
        }
        return false;
    }
    __declspec(dllexport) AUnitFactoryUnitType* GetTypeInfo() const
    {
        return m_pTypeInfo;
    }
    __declspec(dllexport) void SetTypeInfo(AUnitFactoryUnitType* typeInfo)
    {
        m_pTypeInfo = typeInfo;
    }
    void SwitchToSteering(ASteer* steer);
    bool IsCurrentlySelected() const;
protected:
    void PostDeserialiseLinkSteeringObject();
public:
    AUnitBuilding* GetCurrentlyInsideBuilding();
    bool SwitchSteeringClass(const Toshi::TClass& steerClass);
    void SetPosition(const Toshi::TVector3& position);
    void SetFacing(const Toshi::TVector3& facing);
    bool SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing);
    bool IsOrderAllowed_Info();
    bool IsOrderAllowed_Maintenance();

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
public:
protected:
    virtual void OnPostCreate();

public:
protected:
    virtual void OnDestroy();
public:
protected:
    virtual void OnLODChange();
    virtual void Imp_UpdateControl(float deltaTime);
    virtual bool Imp_UpdateMovement(float deltaTime);
    virtual void Imp_UpdateAesthetics(float deltaTime);
public:
protected:
    virtual Toshi::TLString Imp_GetScreenName() const;

public:
protected:
    virtual void Imp_GetSteeringEffect(float deltaTime, Toshi::TVector3& force, Toshi::TVector3& torque);
    virtual AAccessorTable* GetAccessorTable();
public:
protected:
    virtual Toshi::TClass& GetSteerClass() const;

public:
protected:
    virtual void LoadTraits();
public:
protected:
    virtual void SerialiseSteeringObject(ASaveData& data);
    virtual void DeserialiseSteeringObject(ASaveData& data);

public:
protected:
    virtual ARootState* CreateJumpToUnitState();
    virtual void DeleteComponents() = 0;
public:
protected:
    static void __stdcall InsertOrders();
    static AUnitOrders* ms_poUnitOrders;    // the orders every unit has, built on first use

private:
public:
    virtual Toshi::TClass& GetClass() const;
    static Toshi::TClass m_sClass;

private:
    static void __stdcall InitialiseStatic();
    static void __stdcall DeinitialiseStatic();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static Toshi::TObject* __stdcall CreateObject();

protected:
    /* 0x10 */ ASteer* m_pSteer;
    /* 0x14 */ unsigned int m_uiUnitFlags;
    /* 0x18 */ unsigned short m_usUnitFlagID;
    /* 0x1C */ float* m_pfTraits;
    /* 0x20 */ bool m_bSelectable;
    /* 0x24 */ Toshi::TManagedPtr<AUnitProxy> m_oProxy;
    /* 0x28 */ unsigned int m_uiUID;
    /* 0x2C */ AUnitFactoryUnitType* m_pTypeInfo;

public:
    void GetUnitCountIdentifierString(PPropertyValue& value);

protected:
    static AAccessorTable ms_oAccessorTable;
    static AGeom* ms_pCollisionGeom;
    static AUnitManager* m_pUnitManager;

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) Toshi::TLString GetScreenName() const
    {
        return Imp_GetScreenName();
    }
    void UpdateControl(float deltaTime);
    bool UpdateMovement(float deltaTime);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void UpdateAesthetics(float deltaTime)
    {
        Imp_UpdateAesthetics(deltaTime);
    }
    void GetSteeringEffect(float deltaTime, Toshi::TVector3& force, Toshi::TVector3& torque);

public:
    static AUnitOrders* __stdcall StaticGetOrders();

public:
    void SwitchToDefaultSteering();
    bool ExecuteOrder_Maintenance();
    bool IsOrderAllowed_Orders();
    bool ExecuteOrder_Orders();
    bool ExecuteOrder_Info();
    static void __stdcall InitialiseAllToshiStatics();
    static bool __stdcall f4c2bc0(Toshi::TClass* cls, void* data);       // initialises one class

public:

public:
    bool IsLineToUnitObstructed(AUnit& unit);
    float GetLineToUnitVisiblityRating(AUnit& unit);
    static void __stdcall MakePanicRegion(AUnit* unit, float range);
};

extern AUnitSelection* g_pUnitSelection;

#endif
