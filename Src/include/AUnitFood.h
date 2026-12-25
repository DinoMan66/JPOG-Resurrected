// AUnitFood (SimJP.exe): food placed in the park.
#ifndef AUNITFOOD_H
#define AUNITFOOD_H
#include "AActiveUnit.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitFood : public AActiveUnit
{
    TOSHI_DECLARE_CLASS(AUnitFood)

public:
    static AUnitOrders* __stdcall StaticGetOrders();
    AUnitFood();
    virtual ~AUnitFood();

    virtual int GetNumTraits() const;
    virtual AUnitOrders* GetOrders();

protected:
    static void __stdcall InsertOrders();
    static AUnitOrders* ms_poUnitOrders;    // own copy of the unit orders, built on first use

protected:
    virtual Toshi::TClass& GetSteerClass() const;

private:
    /* 0x190 */ unsigned char m_unk190[0x80];
    /* 0x210 */ Toshi::TManagedPtr<AUnitProxy> m_pDispenserOwner;     // name: caller (SetDispenserOwner)
public:
    virtual int GetTraitIndex(Toshi::TCString const &);

public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    virtual bool OnCreate();

public:
    virtual void OnDestroy();

protected:
    virtual void Imp_UpdateControl(float);

public:
    void SetDispenserOwner(AUnit *);

public:
    void RefreshObject();

protected:
    static void __stdcall DestroyOldestUnits(const Toshi::TClass&, int, bool);
};

#endif
