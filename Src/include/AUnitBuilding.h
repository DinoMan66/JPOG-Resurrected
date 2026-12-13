// AUnitBuilding (SimJP.exe): a building placed in the park.
#ifndef AUNITBUILDING_H
#define AUNITBUILDING_H
#define TNODELIST_NO_DTOR
#include "AInteriorNetworkNames.h"
#include "TObject.h"
#include "AActiveUnit.h"
#include "AVisitorInterface.h"
#include "TNodeList.h"

class ABuildingAnimation;
class ACommonBuildingComponent;
class ABuildingParticlesNode;
class AKinematicsObstructionArray;
class ARoadPoint;
class ASaveData;
class AUnitStaff;
class AVisComponent;

class AVisitorTemptation
{
public:
    enum TYPES { };

    static unsigned char __stdcall GetMaxValue();
    int GetValue(TYPES type) const;
    void DebugPrint() const;
    void Clear();
    void SetValue(TYPES type, int value);
    void SetValueIfHigher(TYPES type, int value);

    /* 0x00 */ unsigned char m_aucValues[0x0C];

private:
    static unsigned char ms_ucMaxValue;
    void Assign(const AVisitorTemptation& other);

public:
    AVisitorTemptation& operator=(const AVisitorTemptation& other);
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
    /* 0x10 */ unsigned char m_unk10[0x34];
public:
    AInteriorPath* GetPath(int index);

    TOSHI_DECLARE_CLASS(AInteriorNetwork)

public:
    AInteriorNetworkNames::NetworkTypes GetNetworkType() const;
    int FindPathIndex(class AInteriorPath* path);

public:
    AInteriorNetwork();

public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
};

class ABuildingExit
{
public:
    unsigned char m_unk00[0x40];
};

class AUnitBuilding : public AVisibleUnit
{
    friend class AStructureSummaryDialog;

    TOSHI_DECLARE_CLASS(AUnitBuilding)

public:
    enum BuildingType { };
    enum OverrideStatus { };

    const ACommonBuildingComponent* GetCommonBuildingComponent() const;

    AUnitBuilding();
protected:
    virtual void DenitialiseUnitSpecific();
    virtual void InitialiseUnitSpecific();
public:
    bool IsBuildingOnFence();
    static AAccessorTable* __stdcall StaticGetAccessorTable();
    virtual AAccessorTable* GetAccessorTable();
    Toshi::TNodeList<ABuildingParticlesNode>& GetBuildingParticles();
    Toshi::TVector2 GetRestPoint();
    BuildingType GetBuildingType();
    bool UnitEnterBuildingNetwork(AUnit& unit, AInteriorNetworkNames::NetworkTypes type, int index);
    int GetUIFootPrintY();
    int GetUIFootPrintX();
    const Toshi::TVector2& GetHalfFootPrint();
    virtual void UnAssignStaff(AUnitStaff* staff);
    virtual void AssignStaff(AUnitStaff* staff);
    virtual void SatisfiedDrive(unsigned char& drive);
    virtual float RespondToDrive(AUnit& unit, unsigned char& drive);
    int GetMaxBuildings();
    const AVisitorTemptation& GetTemptation() const;
    virtual bool IsSerialiseable();
    virtual void DeserialiseSteeringObject(ASaveData& saveData);
    virtual void SerialiseSteeringObject(ASaveData& saveData);
    AUnitBuilding* GetLinkedBuilding();
    AUnitBuilding* GetMasterBuilding();
    bool SetBuildingClosed(bool closed);
    virtual AKinematicsObstructionArray* GetKinematicsObstructionArray();
    virtual unsigned int GetUnitCountIdentifier();
    virtual void SetUnitCountIdentifier(unsigned int identifier);
    virtual bool DoesHaveUnitCountIdentifier();
protected:
    virtual void GetSceneGraphType(bool& isAnimated, int& type);
    virtual void OnDamagedStopWorkingStateChanged(bool damaged);
    virtual void PostBuildingClearRegion(unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2);
public:
    static bool __stdcall MatchIsNotBuilding(AUnit* unit);
    static bool __stdcall MatchIsBuilding(AUnit* unit);
    ABuildingAnimation& GetBuildingAnimation(int index);
    virtual bool IsUnitDead() const;
    virtual bool AreVisitorsAllowed();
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

    const ARoadPoint* GetFirstRoadPoint() const;

private:
    /* 0x7C */ AVisitorTemptation m_oTemptation;
    /* 0x88 */ ABuildingExit* m_pBuildingExits;
    /* 0x8C */ int m_iMaxBuildings;
    /* 0x90 */ AInteriorNetwork* m_pInteriorNetworks;
    /* 0x94 */ unsigned char m_unk94[0x4];
    /* 0x98 */ ABuildingAnimation** m_ppBuildingAnimations;
    /* 0x9C */ unsigned char m_unk9C[0x4];
    /* 0xA0 */ Toshi::TVector2 m_oHalfFootPrint;
    /* 0xA8 */ int m_iUIFootPrintX;
    /* 0xAC */ int m_iUIFootPrintY;
    /* 0xB0 */ BuildingType m_eBuildingType;
    /* 0xB4 */ Toshi::TManagedPtr<AUnitProxy> m_oLinkedBuilding;
    /* 0xB8 */ unsigned char m_unkB8[0xC];
    /* 0xC4 */ Toshi::TNodeList<ABuildingParticlesNode> m_oBuildingParticles;
    /* 0xD4 */ unsigned char m_unkD4[0x4];
    /* 0xD8 */ unsigned int m_uiUnitCountIdentifier;
    /* 0xDC */ unsigned char m_unkDC[0x8];
    /* 0xE4 */ Toshi::TVector2 m_oRestPoint;
    /* 0xEC */ bool m_bClosed;
    /* 0xED */ bool m_bOnFence;
    /* 0xEE */ unsigned char m_unkEE[0x12];
    /* 0x100 */ unsigned char m_ucOverrideFlags;
    /* 0x101 */ bool m_bVisitorsAllowed;

    static AAccessorTable ms_oAccessorTable;

public:
    ACommonBuildingComponent* GetCommonBuildingComponent();
};

#endif
