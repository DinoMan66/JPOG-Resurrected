// The unit classes of Units.dll (only the parts that are written so far).
// Every class carries the usual Toshi class functions (see TOSHI_DECLARE_CLASS in TObject.h).
#ifndef UNITSCLASSES_H
#define UNITSCLASSES_H
#include "SimJPUnitBases.h"
#include "TNewDelete.h"
#include "AUnitOrders.h"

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
};

class AUnitCerato : public AUnitDinosaur
{
    TOSHI_DECLARE_CLASS(AUnitCerato)
public:
    AUnitCerato();
    virtual ~AUnitCerato();

protected:
    virtual bool OnCreate();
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

protected:
    static void __stdcall InsertOrders();
    bool ExecuteOrder_JumpToBalloonRideDepot();
    bool IsOrderAllowed_TakePhotos();
    ABalloonSteer& GetBalloonSteer()
    {
        return *static_cast<ABalloonSteer*>(m_pSteer);
    }
    virtual Toshi::TClass& GetSteerClass() const;

    /* 0x80 */ int m_unk80;
    /* 0x84 */ float m_unk84;
    /* 0x88 */ float m_unk88;
    /* 0x8C */ float m_unk8C;
    /* 0x90 */ float m_unk90;
    /* 0x94 */ int m_unk94;
    /* 0x98 */ int m_unk98;
    /* 0x9C */ int m_unk9C;
    /* 0xA0 */ int m_unkA0;
    /* 0xA4 */ float m_unkA4;
    /* 0xA8 */ float m_unkA8;
    /* 0xAC */ float m_unkAC;
    /* 0xB0 */ int m_unkB0;
    /* 0xB4 */ float m_unkB4;
    /* 0xB8 */ float m_unkB8;
    /* 0xBC */ float m_unkBC;
    /* 0xC0 */ float m_unkC0;
    /* 0xC4 */ int m_unkC4;
    /* 0xC8 */ int m_unkC8;
    /* 0xCC */ int m_unkCC;
    /* 0xD0 */ int m_unkD0;
    /* 0xD4 */ int m_unkD4;
    /* 0xD8 */ int m_unkD8;
    /* 0xDC */ int m_unkDC;
    /* 0xE0 */ int m_unkE0;
    /* 0xE4 */ float m_unkE4;
    /* 0xE8 */ int m_unkE8;
    /* 0xEC */ int m_unkEC;
    /* 0xF0 */ int m_unkF0;
    /* 0xF4 */ int m_unkF4;
    /* 0xF8 */ int m_unkF8;
    /* 0xFC */ float m_unkFC;
    /* 0x100 */ float m_unk100;
    /* 0x104 */ int m_unk104;
    /* 0x108 */ unsigned char m_unk108[0x24];
    /* 0x12C */ int m_unk12C;
    /* 0x130 */ int m_unk130;
    /* 0x134 */ int m_unk134;
    /* 0x138 */ int m_unk138;
    /* 0x13C */ int m_unk13C;
    /* 0x140 */ int m_unk140;
    /* 0x144 */ int m_unk144;
    /* 0x148 */ unsigned char m_unk148[0x28];
    /* 0x170 */ unsigned char m_unk170;
    /* 0x171 */ unsigned char m_unk171[0x3];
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

protected:
    void CreatePowerBoxUnit();

private:
    void InitUIFlags(bool value);

    /* 0x118 */ Toshi::TRef<AUnit> m_unk118;
};

class AUnitHatcheryPowerBox : public AUnitBuilding
{
    TOSHI_DECLARE_CLASS(AUnitHatcheryPowerBox)
public:
    AUnitHatcheryPowerBox();
    virtual ~AUnitHatcheryPowerBox();

protected:
    virtual bool IsSerialiseable();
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

protected:
    virtual void DeleteComponents();

private:
    /* 0x30 */ float m_fLifeTime;      // name: guess (counts down to 0, then the beacon is destroyed)
    /* 0x34 */ AUnit::AUnitHashException m_eHashException;
    /* 0x38 */ AUnitHashRef* m_pUnitHashRef;
    /* 0x3C */ unsigned int m_uiHashTimeStamp;
    /* 0x40 */ AUnitNNPerception* m_pNNPerception;
};

// Perception component of a unit, owned by the unit that holds it
class AUnitNNPerception : public Toshi::TObject
{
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

class AUnitTornado : public AVisibleUnit
{
    TOSHI_DECLARE_CLASS(AUnitTornado)
public:
    AUnitTornado();

protected:
    virtual bool Imp_UpdateMovement(float deltaTime);

    /* 0x030 */ unsigned char m_unk30[0x28C];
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
};

#endif
