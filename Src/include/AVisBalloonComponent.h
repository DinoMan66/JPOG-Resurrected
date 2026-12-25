// AVisBalloonComponent (SimJP.exe): the balloon ride attraction.
#ifndef AVISBALLOONCOMPONENT_H
#define AVISBALLOONCOMPONENT_H
#include "AVisRideComponent.h"
#include "AUnit.h"
#include "AUnitStaff.h"
#include "AWeatherManager.h"
#include "ABalloonSteer.h"
#include "AEnclosureAnalyser.h"
#include "TNodeWrapper.h"

class AAccessorTable;
class AEnclosureAnalyser;
class AVisibleUnit;

extern AWeatherManager* g_8500a0;
extern int g_8c5674;    // price of a new balloon (PurchaseNewUnit)
extern AAccessorTable g_8b6f70;

class AVisBalloonComponent : public AVisRideComponent
{
    TOSHI_DECLARE_CLASS(AVisBalloonComponent)

public:
    virtual ~AVisBalloonComponent();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

public:
    AVisBalloonComponent();

private:
    virtual AEnclosureAnalyser* GetEnclosureAnalyser();
protected:
    virtual void AttachRescuedVisitorToRide(AVisibleUnit* visitor);
public:
    virtual Toshi::TManagedPtr<AUnitProxy>& GetRideUnit();
    virtual bool HasPostCreatedGameState();
    virtual AAccessorTable* GetAccessorTable();
private:
    bool IsCloseRideWeather() const;
    void CanPurchaseBalloon(bool& visible, bool& enabled);
    virtual void CanJumpToUnit(bool& visible, bool& enabled);
    void CanCreatePath(bool& visible, bool& enabled);
    virtual bool IsRideComplete();
public:
    void SetTimeUntilCrash(float time);
    void SetPathComplete();

private:
    /* 0x98 */ bool m_bPathComplete;
    /* 0x99 */ bool m_bRideDoorsOpen;            // name: caller (SetRideDoorsOpen)
    /* 0x9C */ int m_iRideDoorAnimation;         // name: string "RideOpenDoor"
    /* 0xA0 */ bool m_bBalloonDoorOpen;
    /* 0xA4 */ int m_iBalloonState;
    /* 0xA8 */ Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> > m_oWaypoints;
    /* 0xB8 */ Toshi::TNodeWrapper<AUnit>* m_pCurrentWaypoint;
    /* 0xBC */ Toshi::TManagedPtr<AUnitProxy> m_oBalloon;
    /* 0xC0 */ bool m_unkC0;
    /* 0xC4 */ float m_fTimeUntilCrash;
    /* 0xC8 */ AEnclosureAnalyser m_oEnclosureAnalyser;

private:
    bool IsBalloonDoorAnimPlaying() const;
    void SetBalloonDoorOpen(bool open);

    static const Toshi::TCString m_scoWaypointUnitName;
    static const Toshi::TCString m_scoBalloonLocatorName;
    static const Toshi::TCString m_scoBalloonVisitorLocatorName;
    static const Toshi::TCString m_scoDoorUpAnimName;
    static const Toshi::TCString m_scoDoorDownAnimName;
    bool BalloonExists() const;

private:
    virtual bool PostRideComplete();

private:
    virtual bool PreRideComplete();

private:
    void CalcNextCrashTime();
    bool UpdateCrashProbability(float deltaTime);
    virtual void JumpToUnit(const PPropertyValue& value);

private:
    /* 0x158 */ int m_unk158; // not recovered yet

private:
    void CreatePath(const PPropertyValue&);
    void PurchaseBalloon(const PPropertyValue&);
    void GetViolentExperience(PPropertyValue&);
    void GetNonviolentExperience(PPropertyValue&);
    void GetEnvironmentExperience(PPropertyValue&);
    void GetExperienceScore(PPropertyValue&);

private:
    AUnitStaff* GetBalloonUnit() const;
    // name: guess (the same code stands at 14 sites of this class; only two of them call GetBalloonUnit)
    AUnitStaff* GetBalloon() const
    {
        AUnit* unit = AUnit::GetUnitFromProxy(m_oBalloon);
        AUnitStaff* balloon = 0;
        if (unit)
        {
            balloon = static_cast<AUnitStaff*>(unit);
        }
        return balloon;
    }
    __declspec(dllexport) ABalloonSteer& GetBalloonSteer()
    {
        return static_cast<ABalloonSteer&>(GetBalloonUnit()->GetSteer());
    }

    // virtual functions in the original vtable order
private:
    virtual bool AttachUnit(AUnit*);
    virtual bool DetachUnit(AUnit*);

public:
    virtual void OnPostCreate();

private:
    void SpawnBalloon();

public:
    bool StartCrash(bool);

protected:
    virtual bool CanRideBeOpen();
    virtual bool AttachVisitorsToRide();
    virtual void UpdateBuildingStatus();

private:
    void SetRideDoorsOpen(bool);
    void GetLandingData(Toshi::TVector3 &, Toshi::TVector3 &) const;
    void Imp_StartCrash();
    void ReturnToDepot();
    AUnitStaff * CreateWaypointUnit() const;
    void DeleteWaypoints();
    virtual bool CommenceRide();
    virtual bool DetachVisitorsFromRide();
    virtual bool UpdateVisitorsOnRide(float);
    virtual void PurchaseNewUnit();

public:
    virtual Toshi::TLString GetUnitName();
    virtual void Initialise(AUnit &, PProperties const *);

private:
    bool CanCrashBalloon();

public:
    virtual void PostDeserialiseLink();

public:
    virtual void RunPostCreatedGameState();
};

#endif
