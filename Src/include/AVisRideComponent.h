// AVisRideComponent (SimJP.exe): an attraction that carries visitors on a ride.
#ifndef AVISRIDECOMPONENT_H
#define AVISRIDECOMPONENT_H
#include "AVisComponent.h"
#include "AMessagePopupState.h"
#include "AUnit.h"
#include "TArray.h"
#include "TListenerList.h"
#include "TManagedPtr.h"

class AUnit;
class AVisibleUnit;

class AAccessorTable;
extern AAccessorTable g_8b6db0;

class PPropertyValue;

class AVisRideComponent : public AVisComponent
{
    TOSHI_DECLARE_CLASS(AVisRideComponent)

public:
    virtual ~AVisRideComponent();

public:
    AVisRideComponent();
protected:
    __declspec(dllexport) int GetRideState()
    {
        return m_iRideState;
    }
    __declspec(dllexport) int GetVisitorsInQueCount() const
    {
        return m_iNumQueued;
    }
    __declspec(dllexport) bool IsRideExitLocked()
    {
        return m_bExitLocked;
    }
    __declspec(dllexport) bool IsRideEntryLocked()
    {
        return m_bEntryLocked;
    }
    __declspec(dllexport) void SetRideExitLocked(bool locked)
    {
        m_bExitLocked = locked;
    }
    __declspec(dllexport) void SetRideEntryLocked(bool locked)
    {
        m_bEntryLocked = locked;
    }
    __declspec(dllexport) static AAccessorTable* StaticGetAccessorTable()
    {
        return &g_8b6db0;
    }
    AUnit* GetStrandedVisitorsForIndex(const int& index);
    void RemoveContainedVisitors();
public:
    void CanViewPhotos(bool& visible, bool& enabled);
    void ViewPhotos(const PPropertyValue& value);
    __declspec(dllexport) int GetMaxVisitorsOnRideCount()
    {
        return m_iMaxOnRide;
    }
    __declspec(dllexport) int GetVisitorsStrandedCount()
    {
        return m_aoStrandedVisitors.Count();
    }
    __declspec(dllexport) int GetTotalVisitorsInRideCount()
    {
        return m_aoVisitorsInRide.Count() + m_aoRescuedUnits.Count();
    }
    __declspec(dllexport) int GetRescuedUnitCount()
    {
        return m_aoRescuedUnits.Count();
    }
    __declspec(dllexport) int GetVisitorsInRideCount()
    {
        return m_aoVisitorsInRide.Count();
    }
    __declspec(dllexport) bool StartRideWithoutVisitors()
    {
        return m_bStartWithoutVisitors;
    }
    __declspec(dllexport) void SetStartRideWithoutVisitors(bool start)
    {
        m_bStartWithoutVisitors = start;
    }
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;
    virtual void PostDeserialiseLink();

private:
    /* 0x24 */ int m_unk24;
    /* 0x28 */ float m_fRideActiveTime;          // name: string "RideActiveTime"
protected:
    /* 0x2C */ float m_fCommenceRideWait;        // name: string "CommenceRideWait"
    /* 0x30 */ float m_fLastArrival;             // name: string "LastArrival"
    /* 0x34 */ Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> > m_aoVisitorsInRide;
    /* 0x44 */ Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> > m_aoStrandedVisitors;
    /* 0x54 */ Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> > m_aoRescuedUnits;
    /* 0x64 */ int m_iMaxOnRide;
    /* 0x68 */ int m_iMaxQueued;
    /* 0x6C */ int m_eBuildingStatus;
    /* 0x70 */ int m_iNumQueued;
    /* 0x74 */ int m_iRideState;
    /* 0x78 */ bool m_bExitLocked;
    /* 0x79 */ bool m_bEntryLocked;
    /* 0x7C */ float m_unk7C;
    /* 0x80 */ bool m_bClosed;                   // name: string "Closed"
    /* 0x81 */ bool m_bExitFromQueue;           // name: string "ExitFromQueueAvailable"
    /* 0x82 */ bool m_bStartWithoutVisitors;
    /* 0x83 */ unsigned char m_unk83;
    /* 0x84 */ Toshi::TListener<AVisRideComponent, AMessagePopupState, AMessagePopupState::ResponseEvent> m_oPurchaseListener;

    // virtual functions in the original vtable order
public:
    virtual void Initialise(AUnit& unit, const PProperties* properties);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual int GetPathCodeForName(const Toshi::TPCString& name);
    virtual bool IsPathAllowed(const AUnit& unit, int path);
    virtual void UnitEnteredPath(AUnit& unit, int path);
    virtual void UnitExitedPath(AUnit& unit, int path);
protected:
    virtual void Imp_UpdateControl(float deltaTime);
public:
    virtual Toshi::TManagedPtr<AUnitProxy>& GetRideUnit() = 0;                  // 42
    virtual Toshi::TLString GetUnitName() = 0;
protected:
    virtual void GetGUIBuildingStatus(PPropertyValue& value);
    static const int sm_aStatusLabels[];
    virtual void CanModifyBuildingStatus(bool& visible, bool& enabled);
    virtual void ModifyBuildingStatus(const PPropertyValue& value);
    virtual void GetLastDinoEvent(PPropertyValue& value);
    virtual bool CommenceRide() = 0;                                            // 48
    virtual bool IsRideComplete() = 0;
    virtual bool DetachVisitorsFromRide() = 0;
    virtual bool UpdateVisitorsOnRide(float deltaTime) = 0;
    virtual bool AttachVisitorsToRide() = 0;
    virtual void AttachRescuedVisitorToRide(AVisibleUnit* visitor) = 0;
    virtual void PurchaseNewUnit() = 0;
    virtual bool CanRideBeOpen() = 0;
    virtual bool CanBuildingBeOpen();                                           // 56
    virtual bool IsRideFull();
    virtual bool IsQueueFull();
    virtual void UpdateBuildingStatus();
    virtual bool PreRideComplete();
    virtual bool PostRideComplete();
public:
    virtual void CanJumpToUnit(bool& visible, bool& enabled) = 0;
    virtual void JumpToUnit(const PPropertyValue& value) = 0;

    void ResetRide();
    void RescueUnit(AVisibleUnit* unit);

protected:
    void EjectVisitorsFromUnit(AUnit* unit, float distance, bool);
    void DeleteAllContainedVisitors();
    void RemoveVisitor(AUnit& unit);
    void AddStrandedVisitor(AUnit& unit);
    void RemoveStrandedVisitor(const int& index);
    void RemoveRescuedUnits();
    void CloseRideStrandVisitors();
    void AddVisitor(AUnit& unit);
    int FindUserInList(const AUnit& unit);
    void ConfirmUnitPurchase(const Toshi::TLString& message);

private:
    static bool __stdcall OnPurchaseMessage(AVisRideComponent* component, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event);

protected:
    void JumpTo(AUnit* unit);
public:
    bool IsUnitRescued(AVisibleUnit* unit);

};

#endif
