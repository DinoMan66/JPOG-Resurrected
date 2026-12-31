// AVisSafariComponent (SimJP.exe): the safari ride attraction with its jeep.
#ifndef AVISSAFARICOMPONENT_H
#define AVISSAFARICOMPONENT_H
#include "AVisRideComponent.h"
#include "AUnit.h"
#include "AEnclosureAnalyser.h"
#include "TVector.h"

class AAccessorTable;
class AHQualities;
class AUnitVehicle;

extern AAccessorTable g_8b6d70;

class PPropertyValue;

class AVisSafariComponent : public AVisRideComponent
{
    TOSHI_DECLARE_CLASS(AVisSafariComponent)

public:
    void SetGarageDoorState(bool open);
    AVisSafariComponent();
    virtual ~AVisSafariComponent();

public:
    virtual Toshi::TManagedPtr<AUnitProxy>& GetRideUnit();
    virtual bool HasPostCreatedGameState();
    virtual AAccessorTable* GetAccessorTable();
    static AAccessorTable* StaticGetAccessorTable();
    virtual AEnclosureAnalyser* GetEnclosureAnalyser();
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;
    Toshi::TVector2 GetSafariEnd();
    Toshi::TVector2 GetSafariStart();
private:
    AUnitVehicle* GetJeep();
    virtual bool IsRideComplete();
    bool NetworkComplete();
    bool IsPreventedByWeather();
    void InitialiseRoadNetwork();
public:
    void GarageHelp_EnableEntryArrow(bool enable);
    void CanChangeUserControlledState(bool& visible, bool& enabled);
    void CanModifyPrice(bool& visible, bool& enabled);
    void SwitchOffUserControlledState();
    virtual const AHQualities* GetDinoHabitatQualities() const;
    const bool& IsGarageDoorOpen();
    void CanCreatePath(bool& visible, bool& enabled);
    void CanDeletePath(bool& visible, bool& enabled);

private:
    /* 0x98 */ class ASafariNetwork* m_pNetwork;
    /* 0x9C */ int m_iSafariState;
    /* 0xA0 */ Toshi::TManagedPtr<AUnitProxy> m_oRideUnit;
    /* 0xA4 */ bool m_bRideRunning;
    /* 0xA5 */ bool m_bRideComplete;             // name: string "Ride_Complete"
    /* 0xA6 */ bool m_bLoadingVisitors;          // name: string "Loading_Visitors"
    /* 0xA7 */ bool m_bUserControlled;
    /* 0xA8 */ bool m_bGarageDoorOpen;
    /* 0xA9 */ unsigned char m_unkA9[0x3];
    /* 0xAC */ float m_fVisitorUnloadTime;       // name: string "Visitor_UnloadTime"
    /* 0xB0 */ int m_iFrontDoorAnimation;      // name: string "FrontDoorAnim"
    /* 0xB4 */ AEnclosureAnalyser m_oEnclosureAnalyser;
    /* 0x144 */ float m_unk144;
    /* 0x148 */ int m_unk148;
    /* 0x14C */ bool m_unk14C;
    /* 0x150 */ Toshi::TObject* m_unk150;
    /* 0x154 */ Toshi::TVector3 m_vRestPoint;       // name: string "m_vRestPoint"
    /* 0x160 */ Toshi::TVector2 m_oSafariStart;
    /* 0x168 */ bool m_bUpgradeUmbrellas;

public:
    virtual void CanJumpToUnit(bool& visible, bool& enabled);

public:
    void GetUserControlledState(PPropertyValue& value);
    void ModifyUserControlledState(const PPropertyValue& value);
    void SetUpgradeUmbrellas(const PPropertyValue& value);
    void DeletePath(const PPropertyValue& value);

public:
    enum SafariState
    {
        SAFARISTATE_AT_DEPOT = 0,           // name: caller (AMission::IsJeepAtDepot)
        SAFARISTATE_DESTROYED = 6,          // name: caller (AMission::IsJeepDestroyed)
        SAFARISTATE_FORCE_DWORD = 0x7FFFFFFF
    };

    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) SafariState GetState() const
    {
        return static_cast<SafariState>(m_iSafariState);
    }

public:
    void CreatePath(const PPropertyValue&);
    void GetViolentExperience(PPropertyValue&);
    void GetNonviolentExperience(PPropertyValue&);
    void GetEnvironmentExperience(PPropertyValue&);
    void GetExperienceScore(PPropertyValue&);
    void CanPurchaseJeep(bool&, bool&);
    void PurchaseJeep(const PPropertyValue&);
public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual void OnPostCreate();

private:
    virtual bool Serialise(ASaveData &);

private:
    virtual bool Deserialise(ASaveData &);

private:
    virtual void PostDeserialiseLink();

public:
    virtual bool IsPathAllowed(AUnit const &, int);

public:
    virtual void UnitEnteredPath(AUnit &, int);

public:
    virtual void AffectTemptation(AVisitorTemptation &);

public:
    virtual void RunPostCreatedGameState();

public:
    virtual void Imp_UpdateControl(float);

public:
    virtual float GetServiceQuality() const;

public:
    virtual Toshi::TLString GetUnitName();

private:
    virtual bool CommenceRide();

private:
    virtual bool DetachVisitorsFromRide();

private:
    virtual bool UpdateVisitorsOnRide(float);

protected:
    virtual bool AttachVisitorsToRide();

protected:
    virtual void AttachRescuedVisitorToRide(AVisibleUnit *);

private:
    virtual void PurchaseNewUnit();

private:
    virtual bool CanRideBeOpen();

private:
    virtual void UpdateBuildingStatus();

public:
    virtual void JumpToUnit(PPropertyValue const &);

    // virtual functions in the original vtable order
public:
    virtual Toshi::TManagedPtr<AUnitProxy> GetSafariJeep();

private:
    void CheckJeepState(float);

private:
    void InitialiaseJeep();

public:
    void SetInitialJeepOrientation();

private:
    void SpawnJeep();

public:
    void SpawnDeadJeepInFrontOfDepot(float angle);

private:
    float GetDinoQuality(AQualities::QualityTypes type) const;
};

#endif
