// AUnit (SimJP.exe): base class of everything placed in the park. Most members here are the
// defaults that derived units override; member names follow the accessors that use them.
#ifndef AUNIT_H
#define AUNIT_H
#include "TObject.h"
#include "TVector.h"
#include "TManagedPtr.h"
#include "TLString.h"
#include "AUnitFactoryUnitType.h"

class AUnitOrders;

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

class AUnitProxy : public Toshi::TObject
{
public:
    /* 0x04 */ int m_iRefCount;
    /* 0x08 */ unsigned char m_unk08[0xC];
    /* 0x14 */ AUnit* m_pUnit;
    /* 0x18 */ unsigned char m_unk18[4];
    /* 0x1C */ AUIDMap* m_pUIDMap;
public:
    void SetUnit(AUnit* unit);
    AUnit* GetUnit();

private:
    void SetUIDMap(AUIDMap& map);

    TOSHI_DECLARE_CLASS(AUnitProxy)

public:
    virtual void Delete();
};

class ASaveData;
class AUnit : public Toshi::TObject
{
    friend class AUnitComponent;
    friend class AUnitManager;
    friend class AMiniGameState;
    friend class ALODRoadSteer;
    friend class ADinoAnalyserComponent;
    friend class AStructureSummaryDialog;

public:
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
    enum LeaveBuildingReason { };
    enum Statistic { };
    enum AUnitLOD { };
    enum AUnitHashException { };

    unsigned int GetUnitFlags() const
    {
        return m_uiUnitFlags;
    }
    void f4c2870();
protected:
    void SetUnitManagerPtr(AUnitManager* unitManager);
public:
protected:
    void SetUID(unsigned int uid);
protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();
public:
    void SetSelectable(bool selectable);
    bool IsUnitInBuilding();
    bool IsSameSpecies(const AUnit& other) const;
    __declspec(dllexport) ASteer* GetSteerPointer()
    {
        return m_pSteer;
    }
    ASteer& GetSteer();
    static AUnit* __stdcall GetUnitFromProxy(const Toshi::TManagedPtr<AUnitProxy>& proxy);
    AUnitManager* GetUnitManager() const;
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
    bool IsWetWeatherBiased() const;
    bool IsDryWeatherBiased() const;
    __declspec(dllexport) bool IsActiveUnit() const
    {
        if (m_uiUnitFlags & UNITFLAG_ACTIVEUNIT)
        {
            return true;
        }
        return false;
    }
    bool IsLure() const;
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
    bool IsVisitor() const;
    bool IsStaff() const;
    __declspec(dllexport) bool IsBuilding() const
    {
        if (m_uiUnitFlags & UNITFLAG_BUILDING)
        {
            return true;
        }
        return false;
    }
    bool IsHuman() const;
    __declspec(dllexport) bool IsDinosaur() const
    {
        if (m_uiUnitFlags & UNITFLAG_DINOSAUR)
        {
            return true;
        }
        return false;
    }
    bool IsTree() const;
    bool IsDying() const;
    bool IsSelectable() const;
    bool IsWaste() const;
    bool IsDrinkableWater() const;
    bool IsAesthetics() const;
    bool IsMovement() const;
    bool IsControl() const;
    bool IsHashing() const;
    __declspec(dllexport) AUnitFactoryUnitType* GetTypeInfo() const
    {
        return m_pTypeInfo;
    }
    void SetTypeInfo(AUnitFactoryUnitType* typeInfo);
    void SwitchToSteering(ASteer* steer);
    bool IsCurrentlySelected() const;
protected:
    void PostDeserialiseLinkSteeringObject();
public:
    AUnitBuilding* GetCurrentlyInsideBuilding();
    bool IsOrderAllowed_Info();
    bool IsOrderAllowed_Maintenance();

    virtual void vf3();  // GetOrders
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();  // GetDialog
    virtual void GetStats(Statistic* statistics, float* values, unsigned int* extra, int count) const;
    virtual void GetStatsEx(Statistic* statistics, float* values, unsigned int* extra, int count) const;
    virtual bool GetIconType(unsigned int& icon, Toshi::TVector3& position, int& x, int& y, AUnitIconNode& node);
    virtual bool ShowDetailsIfInfoState();
    virtual void vf11();  // InitialiseUnit
    virtual const ASteerTraits* GetUnitSteerTraits();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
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
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();  // LoadUnitVariables
    virtual const float GetVar(unsigned int index) const;
    virtual void SetVar(unsigned int var, float value);
    virtual const char* GetVarName(unsigned int var) const;
    virtual void vf43();  // GetTraitIndex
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
    virtual void vf56();  // UnitHasExitedBuilding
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
    virtual void vf88();  // TransferControlJumpToUnit
    virtual void OnParkEmergencyModeChange(bool emergency);
    virtual void OnParkClosingChange(bool closing);
    virtual void SetLightingNode(Toshi::TLightingNode* node);
    virtual void vf92();  // RoadPointInvalidated
    virtual void vf93();  // OnCreate
protected:
    virtual void OnPostCreate();

public:
    virtual void vf95();  // OnDestroy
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
    virtual void vf104();  // LoadTraits
protected:
    virtual void SerialiseSteeringObject(ASaveData& data);
    virtual void DeserialiseSteeringObject(ASaveData& data);

public:
    virtual void vf107();  // CreateJumpToUnitState
protected:
    static void __stdcall InsertOrders();

private:
    static void __stdcall DeinitialiseStatic();
    static Toshi::TObject* __stdcall CreateObjectInPlace(void* memory);
    static Toshi::TObject* __stdcall CreateObject();

protected:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ ASteer* m_pSteer;
    /* 0x14 */ unsigned int m_uiUnitFlags;
    /* 0x18 */ unsigned short m_usUnitFlagID;
    /* 0x1C */ float* m_pfTraits;
    /* 0x20 */ bool m_bSelectable;
    /* 0x24 */ Toshi::TManagedPtr<AUnitProxy> m_oProxy;
    /* 0x28 */ unsigned int m_uiUID;
    /* 0x2C */ AUnitFactoryUnitType* m_pTypeInfo;

private:
    static AAccessorTable ms_oAccessorTable;
    static AGeom* ms_pCollisionGeom;
    static AUnitManager* ms_pUnitManager;

public:
    Toshi::TLString GetScreenName() const;
    void UpdateControl(float deltaTime);

public:
    static AUnitOrders* __stdcall StaticGetOrders();

public:
    void SwitchToDefaultSteering();

public:
    virtual void UnitHasExitedBuilding(AUnit&, AUnit::LeaveBuildingReason);
};

extern AUnitSelection* g_pUnitSelection;

#endif
