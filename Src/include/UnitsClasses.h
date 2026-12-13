// The unit classes of Units.dll (only the parts that are written so far).
// Every class carries the usual Toshi class functions (see TOSHI_DECLARE_CLASS in TObject.h).
#ifndef UNITSCLASSES_H
#define UNITSCLASSES_H
#include "SimJPUnitBases.h"
#include "TNewDelete.h"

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
    virtual void HurtUnit(float amount, AUnit::UnitHurtType type, AUnit* attacker);
    virtual void PostDeserialiseLink();
    virtual bool IsSerialiseable();

protected:
    bool ExecuteOrder_JumpToBalloonRideDepot();
    bool IsOrderAllowed_TakePhotos();
    ABalloonSteer& GetBalloonSteer();
    virtual Toshi::TClass& GetSteerClass() const;

    /* 0x080 */ unsigned char m_unk80[0xF4];
    /* 0x174 */ int m_unk174;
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
    /* 0x30 */ float m_unk30;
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

    /* 0x6C */ unsigned char m_unk6C[0xC];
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
