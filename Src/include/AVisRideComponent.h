// AVisRideComponent (SimJP.exe): an attraction that carries visitors on a ride.
#ifndef AVISRIDECOMPONENT_H
#define AVISRIDECOMPONENT_H
#include "AVisComponent.h"

class AUnit;

extern unsigned char g_8b6db0[];

class PPropertyValue;

class AVisRideComponent : public AVisComponent
{
    TOSHI_DECLARE_CLASS(AVisRideComponent)

protected:
    virtual bool PostRideComplete();
    virtual bool PreRideComplete();
    int GetRideState();
    int GetVisitorsInQueCount() const;
    bool IsRideExitLocked();
    bool IsRideEntryLocked();
    void SetRideExitLocked(bool locked);
    void SetRideEntryLocked(bool locked);
    static AAccessorTable* StaticGetAccessorTable();
    virtual bool IsQueueFull();
    virtual bool IsRideFull();
    AUnit* GetStrandedVisitorsForIndex(const int& index);
    void RemoveContainedVisitors();
public:
    void CanViewPhotos(bool& visible, bool& enabled);
    int GetMaxVisitorsOnRideCount();
    int GetVisitorsStrandedCount();
    int GetTotalVisitorsInRideCount();
    int GetRescuedUnitCount();
    int GetVisitorsInRideCount();
    bool StartRideWithoutVisitors();
    void SetStartRideWithoutVisitors(bool start);
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;
    virtual void PostDeserialiseLink();

private:
    /* 0x24 */ unsigned char m_unk24[0x14];
    /* 0x38 */ int m_iNumInRide;
    /* 0x3C */ unsigned char m_unk3C[0xC];
    /* 0x48 */ int m_iNumStranded;
    /* 0x4C */ unsigned char m_unk4C[0xC];
    /* 0x58 */ int m_iNumRescued;
    /* 0x5C */ unsigned char m_unk5C[8];
    /* 0x64 */ int m_iMaxOnRide;
    /* 0x68 */ int m_iMaxQueued;
    /* 0x6C */ unsigned char m_unk6C[4];
    /* 0x70 */ int m_iNumQueued;
    /* 0x74 */ int m_iRideState;
    /* 0x78 */ bool m_bExitLocked;
    /* 0x79 */ bool m_bEntryLocked;
    /* 0x7A */ unsigned char m_unk7A[8];
    /* 0x82 */ bool m_bStartWithoutVisitors;

protected:
    virtual void ModifyBuildingStatus(const PPropertyValue& value);
};

#endif
