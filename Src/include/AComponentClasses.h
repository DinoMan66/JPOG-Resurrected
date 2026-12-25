// AComponentClasses (SimJP.exe): the unit and building components. Only the class registration functions are decompiled so far; members and each
// direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef ACOMPONENTCLASSES_H
#define ACOMPONENTCLASSES_H
#include "APhotoAnalyserComponent.h"
#include "AVisitorInterface.h"
#include "AVisComponent.h"
#include "TObject.h"
#include "AParkEntranceComponent.h"
#include "AUnit.h"
#include "TManagedPtr.h"

class AUnitHelicopter;

using Toshi::TClass;
using Toshi::TObject;

class AAuxAestheticComponent : public AUnitComponent
{
    TOSHI_DECLARE_CLASS(AAuxAestheticComponent)

public:
    virtual ~AAuxAestheticComponent();

public:
    AAuxAestheticComponent();
    void PlayItem(int index);

private:
    class APlayItem
    {
    public:
        /* 0x00 */ Toshi::TPCString m_oUnitType;     // name: string "UnitType"
        /* 0x04 */ int m_iPathNum;                   // name: string "PathNum"
    };

    void PlayItem(APlayItem* item);

    /* 0x10 */ Toshi::TArray<APlayItem> m_aItems;
    /* 0x20 */ float m_fPlayCheckPeriod;         // name: string "PlayCheckPeriod"
    /* 0x24 */ float m_fPlayCheckChance;         // name: string "PlayCheckChance"
    /* 0x28 */ float m_fLastPlayCheck;
public:
    virtual void Initialise(AUnit &, PProperties const *);

private:
    virtual void Imp_UpdateControl(float);

public:
    void PlayRandomItem();
};

class ASaveData;

class AHelipadEntranceComponent : public AParkEntranceComponent
{
public:
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AHelipadEntranceComponent)

public:
    virtual ~AHelipadEntranceComponent();

public:
    AHelipadEntranceComponent();
    virtual bool Serialise(ASaveData& data);

protected:
    virtual void StartDeparture();

private:
    AUnitHelicopter* GetLastHelicopter();

private:
    /* 0x48 */ int m_iMainDoorAnimation;       // name: caller (SetMainDoors)
    /* 0x4C */ Toshi::TManagedPtr<AUnitProxy> m_oHelicopter;
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual void UpdateParkState(AParkManager::ParkState);

protected:
    virtual void StartArrival();

private:
    void SetMainDoors(bool);

private:
    void SetMainDoorsRepeat(bool);
};

class ATerrainAnalyserComponent : public APhotoAnalyserComponent
{
    TOSHI_DECLARE_CLASS(ATerrainAnalyserComponent)

public:
    ATerrainAnalyserComponent();
    ATerrainAnalyserComponent(float range, class APhotoAnalyser* analyser);

public:
    virtual ~ATerrainAnalyserComponent();
public:
    virtual float DetermineScore(Toshi::TVector2 const &, Toshi::TVector2 const &, float const &);

public:
    virtual void LoadAnalyserSettings();
};

class ATreeAnalyserComponent : public APhotoAnalyserComponent
{
    TOSHI_DECLARE_CLASS(ATreeAnalyserComponent)

public:
    ATreeAnalyserComponent();
    ATreeAnalyserComponent(float range, class APhotoAnalyser* analyser);

public:
    virtual ~ATreeAnalyserComponent();
public:
    virtual float DetermineScore(Toshi::TVector2 const &, Toshi::TVector2 const &, float const &);

public:
    virtual void LoadAnalyserSettings();

private:
    static float sm_fFullScoreTreeCount;
};

class AVisRestComponent : public AVisComponent
{
    TOSHI_DECLARE_CLASS(AVisRestComponent)

public:
    AVisRestComponent();

public:
    virtual ~AVisRestComponent();

public:
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;
public:
    virtual bool IsPathExitUnlocked(AUnit const &, int);

public:
    virtual void AffectTemptation(AVisitorTemptation &);
};

class AUnit;
extern float g_d0c230;
extern float g_d0c234;

class AVisWasteComponent : public AVisComponent
{
    TOSHI_DECLARE_CLASS(AVisWasteComponent)

public:
    AVisWasteComponent();
    virtual float GetPathExitDelay(const AUnit& unit, int path);

public:
    virtual ~AVisWasteComponent();

public:
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;
public:
    virtual int GetPathCodeForName(Toshi::TPCString const &);

public:
    virtual bool IsPathAllowed(AUnit const &, int);

public:
    virtual void UnitExitedPath(AUnit &, int);

public:
    virtual void AffectTemptation(AVisitorTemptation &);
};

class AWildLifeAnalyserComponent : public APhotoAnalyserComponent
{
    TOSHI_DECLARE_CLASS(AWildLifeAnalyserComponent)

public:
    virtual void LoadAnalyserSettings();

public:
    AWildLifeAnalyserComponent();
    AWildLifeAnalyserComponent(float range, class APhotoAnalyser* analyser);

public:
    virtual ~AWildLifeAnalyserComponent();
public:
    virtual float DetermineScore(Toshi::TVector2 const &, Toshi::TVector2 const &, float const &);
};

#endif
