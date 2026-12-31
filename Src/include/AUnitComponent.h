// AUnitComponent (SimJP.exe): base of the components that make up a unit.
#ifndef AUNITCOMPONENT_H
#define AUNITCOMPONENT_H
#include "AUnitStaticData.h"
#include "TObject.h"
#include "AUnit.h"

using Toshi::TClass;
using Toshi::TObject;

class AAccessorTable;
class AUnit;
class PProperties;
class ASaveData;
class AVisitorInterface;
class AVisitorTemptation;

namespace Toshi
{
class TPCString;
}



class __declspec(dllexport) AUnitComponent : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitComponent)
    friend class AUnitBuildingDialog;
    friend class ADemolishState;

public:
    static void __stdcall InitialiseAllToshiStatics();
    static bool __stdcall f4f3f80(Toshi::TClass* cls, void* data);       // initialises one class
    enum AUserAestheticState { };

    // Declared in vtable slot order.

public:
    // In-class inline: the original never calls it out of line.
    AUnit* GetOwner()
    {
        return m_pOwner->m_pUnit;
    }
    const AUnit* GetOwner() const;
    void SetDoUpdate(bool doUpdate);

protected:
    const AUnitStaticData* GetUnitStaticData() const;
    AUnitStaticData* GetUnitStaticData();

public:
    /* 0x04 */ bool m_bDoUpdate;
    /* 0x05 */ unsigned char m_unk05[3];
    /* 0x08 */ Toshi::TManagedPtr<AUnitProxy> m_pOwner;
    /* 0x0C */ int m_iStaticDataIndex;

public:
    // In-class inline: the original never calls it out of line.
    void UpdateControl(float deltaTime)
    {
        if (!m_bDoUpdate)
        {
            return;
        }
        Imp_UpdateControl(deltaTime);
    }

public:
    AUnitComponent(bool doUpdate = true);
    virtual ~AUnitComponent();

    // virtual functions in the original vtable order
public:
    virtual void Initialise(AUnit& unit, const PProperties* properties);        // 3
    virtual void OnPostCreate();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual void PostDeserialiseLink();
    virtual int GetPathCodeForName(const Toshi::TPCString& name);
    virtual bool IsPathAllowed(const AUnit& unit, int path);
    virtual bool IsPathEntryUnlocked(const AUnit& unit, int path);              // 10
    virtual bool IsPathExitUnlocked(const AUnit& unit, int path);
    virtual float GetPathExitDelay(const AUnit& unit, int path);
    virtual void UnitEnteredPath(AUnit& unit, int path);
    virtual void UnitExitedPath(AUnit& unit, int path);
    virtual void UnitEnqueuedPath(AUnit& unit, int path);
    virtual void UnitDequeuedPath(AUnit& unit, int path);
    virtual void UnitPathAnimationStart(AUnit& unit, int path);
    virtual void UnitPathAnimationEnd(AUnit& unit, int path);
    virtual AUserAestheticState GetUserAestheticState(AUnit& unit, int path);
    virtual int GetPopulation() const;                                          // 20
    virtual int GetCapacity() const;
    virtual float GetPopulationRatio() const;
    virtual bool IsFull() const;
    virtual void AffectTemptation(AVisitorTemptation& temptation);
    virtual void VisitorAtBuildingEffect(AVisitorInterface* visitor);
    virtual AAccessorTable* GetAccessorTable();                                 // 26
    virtual bool HasPostCreatedGameState();
    virtual void RunPostCreatedGameState();
    virtual void DebugCreateAllSlaveUnits();
protected:
    virtual const Toshi::TClass* GetStaticDataClass();                          // 30
    virtual void Imp_UpdateControl(float deltaTime);

private:
    void SetOwner(AUnit& unit);
};

#endif
