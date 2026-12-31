// The unit classes of Units.dll (only the parts that are written so far).
// Every class carries the usual Toshi class functions (see TOSHI_DECLARE_CLASS in TObject.h).
#ifndef UNITSCLASSES_H
#define UNITSCLASSES_H
#include "SimJPUnitBases.h"
#include "TNewDelete.h"
#include "AUnitOrders.h"
#include "SimJPGameBases.h"

class PGUIRowData;
class PGUITableBox;

using Toshi::TClass;
using Toshi::TObject;

class AUnitAlberto : public AUnitDinosaur
{
    TOSHI_DECLARE_CLASS(AUnitAlberto)
public:
    AUnitAlberto();
    virtual ~AUnitAlberto();

protected:
    virtual bool OnCreate();
    virtual void OnLoadBehaviour();
    virtual void SetAnimBreakpoints();
};

class AUnitCerato : public AUnitDinosaur
{
    TOSHI_DECLARE_CLASS(AUnitCerato)
public:
    AUnitCerato();
    virtual ~AUnitCerato();

protected:
    virtual bool OnCreate();
    virtual void OnLoadBehaviour();
    virtual void SetAnimBreakpoints();
};

class AUnitBalloon : public AUnitStaff
{
    TOSHI_DECLARE_CLASS(AUnitBalloon)
public:
    AUnitBalloon();
    static AUnitOrders* __stdcall StaticGetOrders();
    virtual void HurtUnit(float amount, AUnit::UnitHurtType type, AUnit* attacker);
    virtual void PostDeserialiseLink();
    virtual bool IsSerialiseable();
    virtual ~AUnitBalloon();
    virtual AUnitOrders* GetOrders();
    virtual bool OnCreate();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual bool CmdCrashBalloon();

private:
    static const Toshi::TCString m_scoBalloonAnimName;
    static const Toshi::TCString m_scoBalloonLocatorName;
    static const float m_scfDetachedBalloonAccel;
    static const float m_scfDetachedBalloonMaxHeight;

protected:
    static void __stdcall InsertOrders();
    bool ExecuteOrder_JumpToBalloonRideDepot();
    bool IsOrderAllowed_JumpToBalloonRideDepot();
    bool ExecuteOrder_TakePhotos();
    bool IsOrderAllowed_TakePhotos();
    __declspec(dllexport) ABalloonSteer& GetBalloonSteer()
    {
        return *static_cast<ABalloonSteer*>(m_pSteer);
    }
    virtual Toshi::TClass& GetSteerClass() const;
    virtual void Imp_UpdateControl(float deltaTime);

    /* 0x80 */ AAnimatableObject* m_pBalloon;       // name: string (m_scoBalloonAnimName); the unit itself is the basket
    /* 0x84 */ float m_unk84;
    /* 0x88 */ float m_unk88;
    /* 0x8C */ float m_unk8C;
    /* 0x90 */ float m_unk90;
    /* 0x94 */ float m_unk94;
    /* 0x98 */ float m_unk98;
    /* 0x9C */ float m_unk9C;
    /* 0xA0 */ float m_unkA0;
    /* 0xA4 */ Toshi::TVector3 m_vUnkA4;               // one vector: the constructor computes PI * 0.1 once for its three parts
    /* 0xB0 */ float m_unkB0;
    /* 0xB4 */ float m_unkB4;
    /* 0xB8 */ float m_unkB8;
    /* 0xBC */ float m_unkBC;
    /* 0xC0 */ float m_unkC0;
    // names: string (the labels in Serialise)
    /* 0xC4 */ Toshi::TVector3 m_oLastPos;
    /* 0xD0 */ Toshi::TQuaternion m_oLastFacing;
    /* 0xE0 */ Toshi::TVector3 m_oDetachedBalloonPos;
    /* 0xEC */ Toshi::TQuaternion m_oDetachedBalloonFacing;
    /* 0xFC */ float m_fDetachedBalloonVelocity;
    /* 0x100 */ float m_fWaitDestroy;
    /* 0x104 */ int m_iState;                       // 0 until the balloon crashes (CmdCrashBalloon)
    /* 0x108 */ ADynamics m_oDynamics;
    /* 0x174 */ int m_unk174;

    static AUnitOrders* ms_poUnitOrders;    // the balloon's own copy of the unit orders, built on first use
};

class AUnitBalloonRide : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitBalloonRide)
public:
    AUnitBalloonRide();
    virtual ~AUnitBalloonRide();
};

class AUnitCleanerDialog : public AUnitStaffDialog
{
    TOSHI_DECLARE_CLASS(AUnitCleanerDialog)
public:
    AUnitCleanerDialog();
    virtual ~AUnitCleanerDialog();
};

class AUnitHatchery : public AUnitBuilding
{
    TOSHI_DECLARE_CLASS(AUnitHatchery)
public:
    AUnitHatchery();
    virtual ~AUnitHatchery();
    virtual bool OnCreate();
    virtual void OnDestroy();
    virtual void OnPostCreate();
    virtual bool IsSerialiseable();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

protected:
    void CreatePowerBoxUnit();

private:
    void InitUIFlags(bool value);

    static const Toshi::TCString ms_coPowerBoxLocatorName;
    static const Toshi::TCString ms_coPowerBoxUnitName;

    /* 0x118 */ Toshi::TManagedPtr<AUnitProxy> m_oPowerBox;      // name: caller (Deserialise reads it or makes a new power box)
};

class AUnitHatcheryPowerBox : public AUnitBuilding
{
    TOSHI_DECLARE_CLASS(AUnitHatcheryPowerBox)
public:
    AUnitHatcheryPowerBox();
    virtual ~AUnitHatcheryPowerBox();

protected:
    virtual bool IsSerialiseable();
    virtual void HurtUnit(float amount, AUnit::UnitHurtType type, AUnit* attacker);
};

// The dialog of the hatchery, with a dinosaur model of its own
class AUnitHatcheryDialog : public AUnitBuildingDialog
{
    TOSHI_DECLARE_CLASS(AUnitHatcheryDialog)
public:
    AUnitHatcheryDialog();
    virtual ~AUnitHatcheryDialog();

protected:
    virtual bool OnActivate();
    virtual bool OnDeactivate();
    virtual void UpdateFields();

    static Toshi::TLString sm_aoNumberNames[];

private:
    static void __stdcall TranslateNumber(const PPropertyValue& number, PPropertyValue& name);
    static bool __stdcall OnFlushDinosaurModelsResponse(AUnitHatcheryDialog* dialog, AGameController* controller, AGameController::FlushDinosaurModelsEvent* event);

    /* 0x6C */ unsigned char m_unk6C[0x1C];
    // names: string (the widgets the constructor finds)
    /* 0x88 */ Toshi::TGUIWidget* m_pDinoInfoPanel;
    /* 0x8C */ Toshi::TGUIWidget* m_pDinoCost;
    /* 0x90 */ Toshi::TGUIWidget* m_pDinoDNA;
    /* 0x94 */ Toshi::TGUIWidget* m_pDinoLifespan;
    /* 0x98 */ Toshi::TGUIWidget* m_pDinoPopulation;
    /* 0x9C */ Toshi::TGUIWidget* m_pPreview;
    /* 0xA0 */ Toshi::TGUIWidget* m_pDinoRating;
    /* 0xA4 */ Toshi::TGUIWidget* m_pProgress;
    /* 0xA8 */ Toshi::TGUIWidget* m_pSpeciesLabel;
    /* 0xAC */ AGUIRenderObject* m_pRenderObject;
    /* 0xB0 */ const ADinoInfo* m_pShownDino;           // name: guess (UpdateFields loads the preview when it changes)
    /* 0xB4 */ Toshi::TListener<AUnitHatcheryDialog, AGameController, AGameController::FlushDinosaurModelsEvent> m_oFlushListener;   // name: caller (OnFlushDinosaurModelsResponse)
};

class AUnitInvisBeacon : public AUnit
{
    TOSHI_DECLARE_CLASS(AUnitInvisBeacon)
public:
    AUnitInvisBeacon();
    virtual ~AUnitInvisBeacon();
    virtual AUnit::AUnitHashException SetHashException(AUnit::AUnitHashException exception);
    virtual bool DoesSatisfyAnyDrives(unsigned char drives) const;
    virtual bool DoesSatisfyDrive(unsigned char drive) const;
    virtual unsigned char GetCurrentDrive() const;
    virtual AUnit::AUnitLOD GetSimLOD() const;
    virtual void SetSimLOD(AUnit::AUnitLOD lod);
    virtual bool IsSerialiseable();
    virtual bool Imp_UpdateMovement(float deltaTime);
    virtual void Imp_UpdateControl(float deltaTime);
    virtual bool IsHashException() const;
    virtual bool IsHashExclude() const;
    virtual AUnitNNPerception* GetNNPerception() const;
    virtual AUnitHashRef* GetUnitHashRef() const;
    virtual const unsigned int GetHashTimeStamp() const;
    virtual void SetHashTimeStamp(unsigned int timeStamp);
    virtual void SetUnitHashRef(AUnitHashRef* hashRef);
    virtual bool IsUnitDead() const;
    virtual void OnDestroy();

    virtual bool OnCreate();

protected:
    virtual void DeleteComponents();
    bool InitialLoadSteeringObject(const Toshi::TClass& steerClass);

private:
    /* 0x30 */ float m_fLifeTime;      // name: guess (counts down to 0, then the beacon is destroyed)
    /* 0x34 */ AUnit::AUnitHashException m_eHashException;
    /* 0x38 */ AUnitHashRef* m_pUnitHashRef;
    /* 0x3C */ unsigned int m_uiHashTimeStamp;
    /* 0x40 */ AUnitNNPerception* m_pNNPerception;
};

// Perception component of a unit, owned by the unit that holds it (SimJP's AUnitNNPerception.h)
class SIMJP_API AUnitNNPerception : public Toshi::TObject
{
public:
    AUnitNNPerception();
    bool Create(const Toshi::TCString& name, bool shared);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
};

class AUnitJeep : public AUnitVehicle
{
    TOSHI_DECLARE_CLASS(AUnitJeep)
public:
    AUnitJeep();
    virtual ~AUnitJeep();

protected:
    virtual void GetSceneGraphType(bool& flag, int& type);
};

class AUnitRanger : public AUnitStaff
{
    TOSHI_DECLARE_CLASS(AUnitRanger)
public:
    AUnitRanger();
    virtual ~AUnitRanger();
};

class AUnitTornado : public AActiveUnit
{
    TOSHI_DECLARE_CLASS(AUnitTornado)
public:
    AUnitTornado();
    virtual ~AUnitTornado();
    virtual void HurtUnit(float amount, AUnit::UnitHurtType type, AUnit* attacker);

protected:
    virtual bool OnCreate();
    virtual void Imp_UpdateControl(float deltaTime);
    virtual bool Imp_UpdateMovement(float deltaTime);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void OnDestroy();

private:
    // A unit that the tornado has picked up
    class AUnitNode : public Toshi::TNodeList<AUnitNode>::TNode
    {
    public:
        void f100287b0();       // gives the members their first values
        void f10027f20(const Toshi::TVector3& position, float deltaTime);   // moves the unit around the tornado
        bool f100281c0(const Toshi::TVector3& position, float deltaTime);   // moves a unit that was thrown out: true while it is in the air

        /* 0x0C */ float m_unk0C;
        /* 0x10 */ float m_unk10;
        /* 0x14 */ float m_unk14;
        /* 0x18 */ float m_unk18;                             // the height of the unit when it was picked up
        /* 0x1C */ Toshi::TVector3 m_oDirection;              // name: caller (PickUpUnit), from the tornado to the unit
        /* 0x28 */ Toshi::TVector3 m_unk28;
        /* 0x34 */ Toshi::TVector3 m_unk34;
        /* 0x40 */ Toshi::TVector3 m_unk40;
        /* 0x4C */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;    // name: caller (PickUpUnit stores the unit's proxy)
        /* 0x50 */ float m_unk50;                             // both start as the distance to the tornado
        /* 0x54 */ float m_unk54;
        /* 0x58 */ bool m_unk58;
        /* 0x59 */ bool m_unk59;
        /* 0x5C */ float m_unk5C;
        /* 0x60 */ float m_unk60;
        /* 0x64 */ float m_unk64;
        /* 0x68 */ float m_unk68;
        /* 0x6C */ float m_unk6C;
    };

    enum { NUM_LAYERS = 4, NUM_NODES = 40 };
    static const float s_fSplashMinimum;        // names: guess (passed to the splash particles)
    static const float s_fSplashMaximum;

    void PickUpUnit(AVisibleUnit* unit);
    void MoveUnitsInLayerUp(unsigned int layer);
    void InitUnitForFling(AUnitNode& node, bool b);
    void CheckForUnitsInRange();
    static void __stdcall f10028880(Toshi::TVector3& position);      // keeps the position 5 units or more inside the terrain

    /* 0x034 */ unsigned char m_unk34[0x1DC];
    /* 0x210 */ Toshi::TNodeList<AUnitNode> m_aLayers[NUM_LAYERS];   // name: caller (MoveUnitsInLayerUp)
    /* 0x250 */ Toshi::TNodeList<AUnitNode> m_oFreeNodes;           // name: caller (the constructor fills it)
    /* 0x260 */ Toshi::TNodeList<AUnitNode> m_oFlungUnits;          // name: caller (InitUnitForFling)
    /* 0x270 */ Toshi::TVector3 m_unk270;
    /* 0x27C */ Toshi::TVector3 m_unk27C;
    /* 0x288 */ Toshi::TVector3 m_unk288;
    /* 0x294 */ float m_unk294;
    /* 0x298 */ float m_unk298;
    /* 0x29C */ float m_unk29C;
    /* 0x2A0 */ Toshi::TManagedPtr<AUnitProxy> m_oTarget;        // name: caller (OnCreate picks a building)
    /* 0x2A4 */ bool m_unk2A4;
    /* 0x2A8 */ ATornadoParticles* m_pParticles;    // name: caller (OnDestroy stops them)
    /* 0x2AC */ ASplashParticles* m_pSplashParticles;     // name: caller (Imp_UpdateControl creates them)
    /* 0x2B0 */ AAnimParticleLibrary::AAnimParticleSetting* m_pSplashSetting;    // name: string ("Large_Splash")
    /* 0x2B4 */ float m_unk2B4;
    /* 0x2B8 */ bool m_unk2B8;
};

class AUnitVisitorDialog : public AUnitDialog
{
    TOSHI_DECLARE_CLASS(AUnitVisitorDialog)
public:
    AUnitVisitorDialog();
    virtual ~AUnitVisitorDialog();

protected:
    virtual bool OnActivate();
    virtual bool OnDeactivate();
    virtual bool OnUpdate(float deltaTime);
    virtual void AttachUnit(Toshi::TManagedPtr<AUnitProxy> unit);
    ADialogField* FindField(const char* name);
    void RefreshDinoList();
    PGUIRowData* CreateDinoListRow(const ADinoInfo* dinoInfo);
    PGUIRowData* CreateDinoListStarRatingBreak(int stars);

    /* 0x6C */ PGUITableBox* m_pDinoList;           // name: string ("VisitorDinoSeenList")
    /* 0x70 */ float m_fRefreshTime;                // name: caller (OnUpdate counts up to the refresh)
    /* 0x74 */ unsigned int m_uiShownDinos;         // name: caller (the mask of the dinosaurs in the list)
};

class AUnitWaypoint : public AUnitStaff
{
    TOSHI_DECLARE_CLASS(AUnitWaypoint)
public:
    AUnitWaypoint();
    virtual ~AUnitWaypoint();
    virtual void Imp_UpdateControl(float deltaTime);
    virtual bool IsSerialiseable();
    virtual bool OnCreate();
    virtual void Imp_UpdateAesthetics(float deltaTime);
};

#endif
