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

extern unsigned char g_8b6bd0[];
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
    enum Flags { };

protected:
    bool GetFlag(Flags flag);
    void SetFlag(Flags flag, bool value);
    virtual const Toshi::TClass* GetStaticDataClass();
public:
    virtual AAccessorTable* GetAccessorTable();
    virtual void UnitExitedPath(AUnit& unit, int path);
    virtual bool IsPathAllowed(const AUnit& unit, int path);
    const AVisFoodData* GetFoodDispData() const;
    AVisFoodData* GetFoodDispData();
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

private:
    /* 0x10 */ int m_iFoodType;
    /* 0x14 */ float m_fFrequency;
    /* 0x18 */ int m_iNumSpawned;
    /* 0x1C */ float m_fNextReleaseTime;
    /* 0x20 */ unsigned char m_unk20[4];
    /* 0x24 */ int m_iDispenseMode;
    /* 0x28 */ unsigned char m_unk28[0x20];
    /* 0x48 */ unsigned char m_ucFlags;
    /* 0x4C */ float m_fDelayForNextRelease;
    /* 0x50 */ float m_fDelayForDoorClosed;
    /* 0x54 */ float m_unk54;
    /* 0x58 */ float m_unk58;

public:
    void GetDispenseCost(PPropertyValue& value);
    void GetFrequency(PPropertyValue& value);
    void GetCurrentFoodTypeScreenName(PPropertyValue& value);

public:
    void ModifyDispenseMode(const PPropertyValue& value);
    void SetUpgradeEnableFeedingSystem(const PPropertyValue& value);

public:
    virtual ~AFoodDispComp();
};

#endif
