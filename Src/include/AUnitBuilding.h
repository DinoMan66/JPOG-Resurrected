// AUnitBuilding (SimJP.exe): a building placed in the park.
#ifndef AUNITBUILDING_H
#define AUNITBUILDING_H
#define TNODELIST_NO_DTOR
#include "ABuildingParticles.h"
#include "AInteriorNetworkNames.h"
#include "TObject.h"
#include "ABuildingExit.h"
#include "AActiveUnit.h"
#include "AVisitorInterface.h"
#include "TNodeList.h"
#include "ATreeManager.h"

class ABuildingAnimation;
class ACommonBuildingComponent;
class AUnitAestheticBoostEffect;
class AParticles;
class AKinematicsObstructionArray;
class ARoadPoint;
class ASaveData;
class AUnitStaff;
class AVisComponent;

class AVisitorTemptation
{
public:
    enum TYPES { };

    AVisitorTemptation();
    AVisitorTemptation(const AVisitorTemptation& other);
    static unsigned char __stdcall GetMaxValue();
    int GetValue(TYPES type) const;
    void DebugPrint() const;
    void Clear();
    void SetValue(TYPES type, int value);
    void SetValueIfHigher(TYPES type, int value);
    bool AddEffect(const AVisitorTemptation& other, int distance, bool onlyBasicNeeds);

    enum
    {
        NUM_TYPES = 9
    };


    /* 0x00 */ unsigned char m_aucValues[0x0C];

private:
    static unsigned char ms_ucMaxValue;
    void Assign(const AVisitorTemptation& other);

public:
    __declspec(dllexport) AVisitorTemptation& operator=(const AVisitorTemptation& other)
    {
        Assign(other);
        return *this;
    }

public:
    bool Set(AVisitorTemptation const &, bool &);
};

class AInteriorPath;

using Toshi::TClass;
using Toshi::TObject;

class AInteriorNetwork : public Toshi::TObject
{
public:
    /* 0x04 */ class AInteriorPath** m_ppPaths;
    /* 0x08 */ int m_iNumPaths;
    /* 0x0C */ AInteriorNetworkNames::NetworkTypes m_eNetworkType;
    /* 0x10 */ class AInteriorNetworkData* m_pData;
public:
    AInteriorPath* GetPath(int index);
    void Create(class AUnitBuilding& building, int network, const class PProperties* properties);

    TOSHI_DECLARE_CLASS(AInteriorNetwork)

public:
    virtual ~AInteriorNetwork();

public:
    __declspec(dllexport) AInteriorNetworkNames::NetworkTypes GetNetworkType() const
    {
        return m_eNetworkType;
    }
    int FindPathIndex(class AInteriorPath* path);

public:
    AInteriorNetwork();

public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

private:
    void SetNetworkName(char const *);

public:
    static AInteriorNetworkNames::NetworkTypes __stdcall f622c20(const char* name);     // not exported; finds the type with this name

private:
    void CreatePathArray(int count);
};

void f4e3530(); // the last step of AUnitBuilding::InitialiseStatic

struct ATerrainFootprintObstructionData;

class AUnitBuilding : public AVisibleUnit
{
    friend class ABuildingAnimationSystem;
    friend class AStructureSummaryDialog;

    TOSHI_DECLARE_CLASS(AUnitBuilding)

public:
    virtual bool OnCreate();
    virtual bool LoadUnitVariables();
    ABuildingExit* GetBuildingExitForRoad(const ARoadPoint& road);
    static void __stdcall LinkBuildings(AUnitBuilding& a, AUnitBuilding& b);

public:
    enum FacingDirection { };

    // name: from GetHelipadPosition
    struct HelipadPosition
    {
        /* 0x00 */ Toshi::TVector3 m_oPosition;
        /* 0x0C */ Toshi::TVector3 m_oFacing;
    };
    static FacingDirection __stdcall ConvertVectorToFacing(const Toshi::TVector3& direction);
private:
    ATerrainFootprintObstructionData* LoadObstructionMask(FacingDirection facing);
public:
    int GetBuildingAnimIndexForAnimName(const Toshi::TCString& name);
    bool ExecuteOrder_StructureSummary();
    static const Toshi::TVector3& __stdcall ConvertFacingToVector(FacingDirection facing);

    static AUnitOrders* __stdcall StaticGetOrders();
    virtual AUnitOrders* GetOrders();

protected:
    static void __stdcall InsertOrders();
    static AUnitOrders* ms_poUnitOrders;    // own copy of the unit orders, built on first use

public:

    // virtual functions new in this class, in the order of the exported vtable (slots 129 to 150)



public:
    enum BuildingType { };
    enum OverrideStatus { };

    const ACommonBuildingComponent* GetCommonBuildingComponent() const;

    AUnitBuilding();
    virtual ~AUnitBuilding();
public:
    __declspec(dllexport) bool IsBuildingOnFence()
    {
        return m_bOnFence;
    }
    __declspec(dllexport) static AAccessorTable* __stdcall StaticGetAccessorTable()
    {
        return &ms_oAccessorTable;
    }
    virtual AAccessorTable* GetAccessorTable();
    __declspec(dllexport) Toshi::TNodeList<ABuildingParticlesNode>& GetBuildingParticles()
    {
        return m_oBuildingParticles;
    }
    __declspec(dllexport) Toshi::TVector2 GetRestPoint()
    {
        return m_oRestPoint;
    }
    __declspec(dllexport) BuildingType GetBuildingType()
    {
        return m_eBuildingType;
    }
    bool UnitEnterBuildingNetwork(AUnit& unit, AInteriorNetworkNames::NetworkTypes type, int index);
    __declspec(dllexport) int GetUIFootPrintY()
    {
        return m_iUIFootPrintY;
    }
    __declspec(dllexport) int GetUIFootPrintX()
    {
        return m_iUIFootPrintX;
    }
    __declspec(dllexport) const Toshi::TVector2& GetHalfFootPrint()
    {
        return m_oHalfFootPrint;
    }
    __declspec(dllexport) int GetMaxBuildings()
    {
        return m_iNumBuildingExits;
    }
    __declspec(dllexport) const AVisitorTemptation& GetTemptation() const
    {
        return m_oTemptation;
    }
    virtual bool IsSerialiseable();
    virtual void DeserialiseSteeringObject(ASaveData& saveData);
    virtual void SerialiseSteeringObject(ASaveData& saveData);
    AUnitBuilding* GetLinkedBuilding();
    AUnitBuilding* GetMasterBuilding();
    bool SetBuildingClosed(bool closed);
    bool IsDamagedStopWorking();
    static void __stdcall TriggerDamagedStopWorkingPopup();
    virtual unsigned int GetUnitCountIdentifier();
    virtual void SetUnitCountIdentifier(unsigned int identifier);
    virtual bool DoesHaveUnitCountIdentifier();
protected:
    virtual void GetSceneGraphType(bool& isAnimated, int& type);
public:
    static bool __stdcall MatchIsNotBuilding(AUnit* unit);
    static bool __stdcall MatchIsBuilding(AUnit* unit);
    ABuildingAnimation& GetBuildingAnimation(int index);
    virtual bool IsUnitDead() const;
    bool IsForcedClosed();
    bool IsOverrideFlagSet(OverrideStatus status);
    void ClearOverrideFlag(OverrideStatus status);
    void SetOverrideFlag(OverrideStatus status);
    unsigned char GetOverrideFlags();
    bool IsBuildingClosed();
    void VisitorRejectsBuilding(AVisitorInterface& visitor, AVisComponent* component);
    AInteriorNetwork& GetInteriorNetworkForIndex(int index);
    bool IsConnectedToRoad() const;
    ABuildingExit* GetBuildingExitForIndex(int index);
    bool IsOrderAllowed_StructureSummary();
    void SetFacing(const Toshi::TVector3& facing);
    void SetPosition(const Toshi::TVector3& position);

    ARoadPoint* GetFirstRoadPoint() const;
    ARoadPoint* GetRandomRoadPoint() const;

private:
    /* 0x7C */ AVisitorTemptation m_oTemptation;

protected:
    /* 0x88 */ ABuildingExit* m_pBuildingExits;
    /* 0x8C */ int m_iNumBuildingExits;

private:
    /* 0x90 */ AInteriorNetwork* m_pInteriorNetworks;
    /* 0x94 */ int m_iNumInteriorNetworks;
    /* 0x98 */ ABuildingAnimation** m_ppBuildingAnimations;
    /* 0x9C */ int m_iNumBuildingAnimations;
    /* 0xA0 */ Toshi::TVector2 m_oHalfFootPrint;
    /* 0xA8 */ int m_iUIFootPrintX;
    /* 0xAC */ int m_iUIFootPrintY;
    /* 0xB0 */ BuildingType m_eBuildingType;
    /* 0xB4 */ Toshi::TManagedPtr<AUnitProxy> m_oLinkedBuilding;
    /* 0xB8 */ Toshi::TQList<ATreeManager::ATreeNode> m_oTrees;
    /* 0xC0 */ bool m_bHasTrees;
    /* 0xC1 */ unsigned char m_unkC1[0x3];
    /* 0xC4 */ Toshi::TNodeList<ABuildingParticlesNode> m_oBuildingParticles;
    void UpdateHelipadList(const Toshi::TVector3& unk1, const Toshi::TVector3& unk2);
    /* 0xD4 */ AParticles* m_pParticles;
    /* 0xD8 */ unsigned int m_uiUnitCountIdentifier;
    /* 0xDC */ int m_aiHelipadLocators[2];       // name: string "HelipadLocator%i"
    /* 0xE4 */ Toshi::TVector2 m_oRestPoint;
    /* 0xEC */ bool m_bClosed;
    /* 0xED */ bool m_bOnFence;
    /* 0xEE */ bool m_bDeserialising;               // name: guess (Deserialise sets it while it loads the building)
    /* 0xEF */ unsigned char m_unkEF[0x1];
    /* 0xF0 */ float m_fUpdateTempTime;          // name: string "UpdateTempTime"
    /* 0xF4 */ AUnitAestheticBoostEffect* m_pAestheticBoostEffect;
    /* 0xF8 */ Toshi::TVector2 m_unkF8;
    /* 0x100 */ unsigned char m_ucOverrideFlags;
    /* 0x101 */ bool m_bVisitorsAllowed;

    static AAccessorTable ms_oAccessorTable;

public:
    // In-class inline: the callers call the const overload.
    __declspec(dllexport) ACommonBuildingComponent* GetCommonBuildingComponent()
    {
        return const_cast<ACommonBuildingComponent*>(static_cast<const AUnitBuilding*>(this)->GetCommonBuildingComponent());
    }
    bool IsPerfectHealth();
    float GetHealthRatio();

private:
    /* 0x104 */ Toshi::TArray<HelipadPosition> m_aHelipads;
    /* 0x114 */ int m_unk114;
    void ChangeHealth(int change);

public:
    void GetAestheticEffectActive(PPropertyValue&);
    void SetAestheticEffectActive(const PPropertyValue&);
    void GetAestheticEffectMonthlyCost(PPropertyValue&);
    void JumpToLinkedBuilding(const PPropertyValue&);
    void GetBuildingHeading(PPropertyValue&);
public:
    virtual AGameDialog * GetDialog() const;

public:
    virtual void GetStats(AUnit::Statistic *, float *, unsigned int *, int) const;

public:
    virtual void InitialiseUnit(Toshi::TVector3 const &, Toshi::TVector3 const &);

public:
    virtual void HurtUnit(float, AUnit::UnitHurtType, AUnit *);

public:
    virtual void HealUnit(float, AUnit::UnitHealType, AUnit *);

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual void PostDeserialiseLink();

public:
    virtual void AddToTerrainScore();

public:
    virtual void SetLightingNode(Toshi::TLightingNode *);

private:
    void SetLightingNodeAux(Toshi::TLightingNode* node);

public:
    virtual void OnDestroy();

protected:
    virtual void Imp_UpdateControl(float);

protected:
    virtual void Imp_UpdateAesthetics(float);

protected:
    virtual Toshi::TLString Imp_GetScreenName() const;

protected:
    virtual ARootState * CreateJumpToUnitState();

public:
    virtual void SetVisible(bool);

public:
    virtual void SetRender(bool);

public:
    virtual void FillAccessorCollection(AAccessorCollection &);

protected:
    virtual void OnRenderChange(bool);

private:
    void LinkBuilding(AUnitBuilding& building);

    // virtual functions in the original vtable order
public:
    virtual bool IsBuildingFull() const;
    virtual bool IsBuildingComponentFull(AUnitComponent&) const;
    virtual float GetBuildingComponentPopulationRatio(AUnitComponent&) const;
    virtual float RespondToDrive(AUnit& unit, unsigned char& drive);
    virtual void SatisfiedDrive(unsigned char& drive);
    virtual void AssignStaff(AUnitStaff* staff);
    virtual void UnAssignStaff(AUnitStaff* staff);
    virtual bool AreVisitorsAllowed();
    virtual AKinematicsObstructionArray* GetKinematicsObstructionArray();
    virtual void ApplyVisitorAtBuildingEffect(AVisitorInterface*);
    virtual bool HasPostCreatedGameState();
    virtual void SwitchToPostCreatedGameState();
protected:
    virtual void InitialiseBuilding(const Toshi::TVector3&, FacingDirection);
    virtual void InitialiseUnitSpecific();
    virtual void DenitialiseUnitSpecific();
    virtual void AttachPaths(FacingDirection);
    virtual void AttachSafariPaths(FacingDirection);
    virtual void DetermineRelativeRoadPosition(int, Toshi::TVector2&, FacingDirection);
    virtual void PostBuildingClearRegion(unsigned int, unsigned int, unsigned int, unsigned int);
    virtual void OnDamagedStopWorkingStateChanged(bool);
    virtual void PlaceFootPrintUIFlags(bool, FacingDirection);
private:
    virtual void DeInitialise();

public:
    void UnitExitBuilding(AUnit &, AUnit::LeaveBuildingReason);
    void RemoveAllUnitsFromBuilding(AUnit::LeaveBuildingReason);

private:
    void SetBuildingData(PProperties const *);

public:
    bool ShouldAddTemptationForRoadPoint(ARoadPoint *);

private:
    bool UnitEnterBuilding(AUnit &, ABuildingExit &, AInteriorLink &);

public:
    Toshi::TQList<ATreeManager::ATreeNode> & GetTreeList();
    ARoadPoint const * GetRoadPointForNetwork(AInteriorNetworkNames::NetworkTypes);
    int GetBuildingExitIndexForRoad(ARoadPoint const *) const;
    bool UnitEnterBuildingFromRoad(AUnit &, AInteriorNetworkNames::NetworkTypes);
    bool UnitEnterBuildingNetworkPath(AUnit &, AInteriorNetworkNames::NetworkTypes, int);
    AInteriorNetwork * GetInteriorNetworkForType(AInteriorNetworkNames::NetworkTypes);
    Toshi::TVector2 GetFootPrintCentre();
    void UpdateBuildingTemptations();
    void RemoveAllUnitsFromBuildingNetwork(AUnit::LeaveBuildingReason, AInteriorNetworkNames::NetworkTypes);
    void RemoveAllUnitsFromBuildingExempt(AUnit::LeaveBuildingReason, AInteriorNetworkNames::NetworkTypes);

public:
    bool GetPathStartOrientation(AInteriorNetworkNames::NetworkTypes, int, Toshi::TVector3 &, Toshi::TVector3 &);
    void GetHelipadPosition(Toshi::TVector3 &, Toshi::TVector3 &, int) const;
    void SendBuildingEvent(int);

private:
    void CreateBuildingAnimations(PProperties const *);
    void DestroyBuildingTrees();

private:
    void CreateBuildingExits(const PProperties*);

private:
    void CreateComponents(const PProperties*);

private:
    void CreateInteriorNetworks(const PProperties*);
};

#endif
