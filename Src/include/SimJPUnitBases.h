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
class AUnitOrders;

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

class AUnit;

class SIMJP_API AUnitManager
{
public:
    void DestroyUnit(AUnit* unit);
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
    static AUnitOrders* __stdcall StaticGetOrders();

    /* 0x004 */ int m_iRefCount;
    /* 0x008 */ unsigned char m_unk08[8];
    /* 0x010 */ ASteer* m_pSteer;           // name: caller (AUnitBalloon::GetBalloonSteer)
    /* 0x014 */ unsigned int m_unk14;       // flag bits
    /* 0x018 */ unsigned char m_unk18[0x18];

protected:
    virtual void OnDestroy();
    virtual void Imp_UpdateControl(float deltaTime);

    static AUnitManager* m_pUnitManager;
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
    /* 0x168 */ unsigned char m_unk168[0xA8];
    /* 0x210 */ int m_unk210;
    /* 0x214 */ unsigned char m_unk214[0x4];
    /* 0x218 */ int m_unk218;
    /* 0x21C */ unsigned int m_unk21C;
    /* 0x220 */ int m_unk220;
    /* 0x224 */ float m_unk224;
    /* 0x228 */ float m_unk228;
    /* 0x22C */ unsigned char m_unk22C;
    /* 0x22D */ unsigned char m_unk22D[0x3];
    /* 0x230 */ int m_unk230;
    /* 0x234 */ float m_unk234;
    /* 0x238 */ int m_unk238;
    /* 0x23C */ int m_unk23C;
    /* 0x240 */ int m_unk240;
    /* 0x244 */ int m_unk244;
    /* 0x248 */ int m_unk248;
    /* 0x24C */ int m_unk24C;
    /* 0x250 */ int m_unk250;
    /* 0x254 */ float m_unk254;
    /* 0x258 */ int m_unk258;
    /* 0x25C */ int m_unk25C;
    /* 0x260 */ unsigned char m_unk260[0x4];
    /* 0x264 */ float m_unk264;
    /* 0x268 */ float m_unk268;
    /* 0x26C */ unsigned int m_unk26C;
    /* 0x270 */ int m_unk270;
    /* 0x274 */ float m_unk274;
    /* 0x278 */ float m_unk278;
    /* 0x27C */ unsigned char m_unk27C;
    /* 0x27D */ unsigned char m_unk27D[0x1];
    /* 0x27E */ unsigned char m_unk27E;
    /* 0x27F */ unsigned char m_unk27F;
    /* 0x280 */ unsigned char m_unk280;
    /* 0x281 */ unsigned char m_unk281;
    /* 0x282 */ unsigned char m_unk282[0x6];
    /* 0x288 */ float m_unk288;
    /* 0x28C */ unsigned char m_unk28C[0x4];
    /* 0x290 */ float m_unk290;
    /* 0x294 */ int m_unk294;
    /* 0x298 */ unsigned char m_unk298[0xC];
    /* 0x2A4 */ float m_unk2A4;
    /* 0x2A8 */ int m_unk2A8;
    /* 0x2AC */ int m_unk2AC;
    /* 0x2B0 */ unsigned char m_unk2B0;
    /* 0x2B1 */ unsigned char m_unk2B1[0x53];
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

#include "SimJPDialogBases.h"

class SIMJP_API AUnitStaffDialog : public AUnitDialog
{
public:
    AUnitStaffDialog(const char* name);
    virtual ~AUnitStaffDialog();
};

#endif
