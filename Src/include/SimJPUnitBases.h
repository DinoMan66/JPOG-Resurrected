// Base classes of the unit classes in Units.dll. They live in SimJP.exe (Units.dll imports their
// constructors, destructors and virtual functions from it), so only what Units.dll uses is declared.
// Object sizes come from the CreateObject allocations of the derived classes: a derived class that
// adds no members is allocated with its base's size.
#ifndef SIMJPUNITBASES_H
#define SIMJPUNITBASES_H
#include "TObject.h"
#include "TRef.h"

#define SIMJP_API __declspec(dllimport)

class ASaveData;
class AUnitNNPerception;
class AUnitHashRef;

// Steering behaviour of a unit
class ASteer : public Toshi::TObject
{
};

class SIMJP_API ABalloonSteer : public ASteer
{
public:
    static Toshi::TClass m_sClass;

    /* 0x004 */ unsigned char m_unk04[0x264];
    /* 0x268 */ int m_unk268;
};

class SIMJP_API AUnit : public Toshi::TObject
{
public:
    enum AUnitLOD
    {
        AUnitLOD_0
    };
    enum UnitHurtType
    {
        UnitHurtType_0
    };
    enum AUnitHashException
    {
        AUnitHashException_0,
        AUnitHashException_1
    };

    AUnit();
    virtual ~AUnit();

    /* 0x004 */ int m_refCount;
    /* 0x008 */ unsigned char m_unk08[8];
    /* 0x010 */ ASteer* m_pSteer;           // name: caller (AUnitBalloon::GetBalloonSteer)
    /* 0x014 */ unsigned int m_unk14;       // flag bits
    /* 0x018 */ unsigned char m_unk18[0x18];

protected:
    virtual void OnDestroy();
};

class SIMJP_API AVisibleUnit : public AUnit
{
public:
    virtual void OnPostCreate();

protected:
    virtual void Imp_UpdateControl(float deltaTime);
    virtual bool Imp_UpdateMovement(float deltaTime);
};

class SIMJP_API AUnitStaff : public AVisibleUnit
{
public:
    AUnitStaff();
    virtual ~AUnitStaff();
    void JumpToDepot();

    /* 0x030 */ unsigned char m_unk30[0x50];
};

class SIMJP_API AUnitVehicle : public AVisibleUnit
{
public:
    AUnitVehicle();
    virtual ~AUnitVehicle();

    /* 0x030 */ unsigned char m_unk30[0x178];
};

class SIMJP_API AUnitDinosaur : public AVisibleUnit
{
public:
    AUnitDinosaur();
    virtual ~AUnitDinosaur();
    virtual bool OnCreate();

    /* 0x030 */ unsigned char m_unk30[0x134];
    /* 0x164 */ unsigned int m_unk164;      // flag bits
    /* 0x168 */ unsigned char m_unk168[0x19C];
};

class SIMJP_API AUnitBuilding : public AVisibleUnit
{
public:
    AUnitBuilding();
    virtual ~AUnitBuilding();
    virtual bool OnCreate();
    virtual void OnDestroy();
    virtual bool Serialise(ASaveData& saveData);

    /* 0x030 */ unsigned char m_unk30[0xE8];
};

class SIMJP_API AUnitDialog : public Toshi::TObject
{
public:
    virtual ~AUnitDialog();

    /* 0x004 */ unsigned char m_unk04[0x68];
};

class SIMJP_API AUnitStaffDialog : public AUnitDialog
{
public:
    AUnitStaffDialog(const char* name);
    virtual ~AUnitStaffDialog();
};

#endif
