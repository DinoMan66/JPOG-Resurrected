// AParkEntranceComponent (SimJP.exe): the part of the park entrance that receives visitors.
#ifndef APARKENTRANCECOMPONENT_H
#define APARKENTRANCECOMPONENT_H
#include "AParkManager.h"
#include "AUnitComponent.h"
#include "AVisitorInterface.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class ASaveData;

class AParkEntranceComponent : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AParkEntranceComponent)

public:
    virtual int GetBaseExpectedFee() const;
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;
    virtual void UpdateParkState(AParkManager::ParkState state);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

protected:
    virtual void SetVisitorInPark(AVisitorInterface* visitor);

public:
    void HaveDeparted();
    bool IsArrivalInProgress() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x4];
    /* 0x08 */ AUnitComponentOwner* m_pOwner;
    /* 0x0C */ unsigned char m_unk0C[0x24];
    /* 0x30 */ float m_fArrivalDelay;
    /* 0x34 */ unsigned char m_unk34[0x4];
    /* 0x38 */ float m_fArrivalTime;
    /* 0x3C */ bool m_bUpgradeUmbrellas;
    /* 0x3D */ bool m_bUpgradeATM;
    /* 0x3E */ unsigned char m_unk3E[2];
    /* 0x40 */ int m_iArrival;

public:
    void SetUpgradeATM(const PPropertyValue& value);
    void SetUpgradeUmbrellas(const PPropertyValue& value);

protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();

public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    static AAccessorTable sm_oAccessorTable;

private:
    void SetTimerToArrival(float);

protected:
    void CancelArrival();

public:
    void HaveArrival();
};

#endif
