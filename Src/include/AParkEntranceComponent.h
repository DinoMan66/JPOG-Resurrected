// AParkEntranceComponent (SimJP.exe): the part of the park entrance that receives visitors.
#ifndef APARKENTRANCECOMPONENT_H
#define APARKENTRANCECOMPONENT_H
#include "AParkManager.h"
#include "AUnitComponent.h"
#include "AVisComponent.h"
#include "TNodeList.h"
#include "AVisitorInterface.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class ASaveData;

class AParkEntranceComponent : public AVisComponent, public Toshi::TNodeList<AParkEntranceComponent>::TNode
{
    TOSHI_DECLARE_CLASS(AParkEntranceComponent)

public:
    virtual int GetBaseExpectedFee() const;
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);


public:
    void HaveDeparted();
    bool IsArrivalInProgress() const;

protected:
    /* 0x30 */ float m_fArrivalDelay;
    /* 0x34 */ float m_fRepeatedDelay;          // name: string "SpawnRepeatedDelay"
    /* 0x38 */ float m_fArrivalTime;
    /* 0x3C */ bool m_bUpgradeUmbrellas;
    /* 0x3D */ bool m_bUpgradeATM;
    /* 0x3E */ unsigned char m_unk3E[2];
    /* 0x40 */ int m_iArrival;
    /* 0x44 */ unsigned int m_uiEntryFee;       // name: string "CurrentEFEE"

public:
    AParkEntranceComponent();
    virtual ~AParkEntranceComponent();
    void InitiateArrival(unsigned int visitors, unsigned int entryFee);
    bool IsArrivalBlocked() const;

private:
    void ArrivalEvent();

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

public:
    void GetParkNextArrival(PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual void AffectTemptation(AVisitorTemptation &);

protected:
    virtual void Imp_UpdateControl(float);

    // virtual functions in the original vtable order
public:
    virtual void UpdateParkState(AParkManager::ParkState state);
protected:
    virtual void StartArrival() = 0;
    virtual void SetVisitorInPark(AVisitorInterface* visitor);
    virtual void StartDeparture() = 0;

public:
    bool FreeForArrival() const;

};

#endif
