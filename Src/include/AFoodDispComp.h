// AFoodDispComp (SimJP.exe): a feeder that spawns food on a timer.
#ifndef AFOODDISPCOMP_H
#define AFOODDISPCOMP_H
#include "TObject.h"
#include "AUnitComponent.h"

class AAccessorTable;
#include "AVisFoodData.h"

namespace Toshi
{
class TPCString;
class TLString;
}

extern AAccessorTable g_8b6bd0;
extern unsigned char g_8b6e00[];


class PPropertyValue;

class ASaveData;
class AFoodDispComp : public AUnitComponent
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AFoodDispComp)

public:
    AFoodDispComp();

public:
    enum Flags { };

protected:
    bool GetFlag(Flags flag);
    // In-class inline: Initialise has it inlined; the exported copy stays.
    __declspec(dllexport) void SetFlag(Flags flag, bool value)
    {
        if (value)
        {
            m_ucFlags |= flag;
        }
        else
        {
            m_ucFlags &= ~flag;
        }
    }
    virtual const Toshi::TClass* GetStaticDataClass();
public:
    virtual AAccessorTable* GetAccessorTable();
    virtual void UnitExitedPath(AUnit& unit, int path);
    virtual bool IsPathAllowed(const AUnit& unit, int path);
    const AVisFoodData* GetFoodDispData() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AVisFoodData* GetFoodDispData()
    {
        return reinterpret_cast<AVisFoodData*>(GetUnitStaticData());
    }
    float GetCurrentFoodQuality() const;
    int GetCurrentFoodCost() const;
    float GetCurrentFoodDelay() const;
    const Toshi::TPCString& GetCurrentFoodCodeName() const;
    const Toshi::TLString& GetCurrentFoodName() const;
    int GetCurrentFoodType() const;
    float GetFrequency() const;
    void SpawnedUnitHasDied();
    void CanModifyDispenseMode(bool& canIncrease, bool& canDecrease);
    void ResetReleaseTime();
    void UpdateReleaseTime();

private:
    /* 0x10 */ int m_iFoodType;
    /* 0x14 */ float m_fFrequency;
    /* 0x18 */ int m_iNumSpawned;
    /* 0x1C */ float m_fNextReleaseTime;
    /* 0x20 */ unsigned char m_unk20[4];
    /* 0x24 */ int m_iDispenseMode;
    /* 0x28 */ int m_iDoorAnimation;           // name: caller (SetDoorsOpen)
    /* 0x2C */ float m_unk2C;
    /* 0x30 */ bool m_unk30;
    /* 0x31 */ bool m_unk31;
    /* 0x34 */ float m_fThrowInitialSpeed;     // names: strings (Initialise)
    /* 0x38 */ float m_fThrowVarInitialSpeed;
    /* 0x3C */ float m_fThrowInitialUp;
    /* 0x40 */ float m_fThrowVarInitialUp;
    /* 0x44 */ float m_fThrowInitialYPos;
    /* 0x48 */ unsigned char m_ucFlags;
    /* 0x4C */ float m_fDelayForNextRelease;
    /* 0x50 */ float m_fDelayForDoorClosed;
    /* 0x54 */ float m_fNextReleaseDelay;      // names: strings (Initialise)
    /* 0x58 */ float m_fDoorClosedDelay;

public:
    void GetDispenseCost(PPropertyValue& value);
    void GetFrequency(PPropertyValue& value);
    void GetCurrentFoodTypeScreenName(PPropertyValue& value);

public:
    void ModifyDispenseMode(const PPropertyValue& value);
    void SetUpgradeEnableFeedingSystem(const PPropertyValue& value);

public:
    virtual ~AFoodDispComp();

public:
    void CanModifyFoodType(bool&, bool&);
    void ModifyFoodType(const PPropertyValue&);
    void SetFrequency(const PPropertyValue&);
    void CanModifyFrequency(bool&, bool&);
    void GetDispenseMode(PPropertyValue&);
    void CanDispenseNow(bool&, bool&);
    void DispenseNow(const PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual int GetPathCodeForName(Toshi::TPCString const &);

public:
    virtual void DebugCreateAllSlaveUnits();

protected:
    virtual void Imp_UpdateControl(float);

private:
    void SetDoorsOpen(bool);

private:
    bool IsDoorFinishedOpening();

public:
    void ReleaseFood();

private:
    void StartReleaseFood();
    void WaitForDoor();
    bool IsChuteObstructed();
};

#endif
