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

class AAuxAestheticComponent : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAuxAestheticComponent)

public:
    AAuxAestheticComponent();
    void PlayItem(int index);

private:
    class APlayItem
    {
    public:
        /* 0x00 */ unsigned char m_unk00[0x8];
    };

    void PlayItem(APlayItem* item);

    /* 0x04 */ unsigned char m_unk04[0x18];
    /* 0x1C */ APlayItem* m_aItems;
    /* 0x20 */ unsigned char m_unk20[0xC];
};

class ASaveData;

class AHelipadEntranceComponent : public AParkEntranceComponent
{
public:
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AHelipadEntranceComponent)

public:
    AHelipadEntranceComponent();
    virtual bool Serialise(ASaveData& data);

protected:
    virtual void StartDeparture();

private:
    AUnitHelicopter* GetLastHelicopter();

private:
    /* 0x44 */ unsigned char m_unk44[0x8];
    /* 0x4C */ Toshi::TManagedPtr<AUnitProxy> m_oHelicopter;
};

class ATerrainAnalyserComponent : public APhotoAnalyserComponent
{
    TOSHI_DECLARE_CLASS(ATerrainAnalyserComponent)

public:
    ATerrainAnalyserComponent();

public:
    virtual ~ATerrainAnalyserComponent();
};

class ATreeAnalyserComponent : public APhotoAnalyserComponent
{
    TOSHI_DECLARE_CLASS(ATreeAnalyserComponent)

public:
    ATreeAnalyserComponent();

public:
    virtual ~ATreeAnalyserComponent();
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
};

class AWildLifeAnalyserComponent : public APhotoAnalyserComponent
{
    TOSHI_DECLARE_CLASS(AWildLifeAnalyserComponent)

public:
    virtual void LoadAnalyserSettings();

public:
    AWildLifeAnalyserComponent();

public:
    virtual ~AWildLifeAnalyserComponent();
};

#endif
