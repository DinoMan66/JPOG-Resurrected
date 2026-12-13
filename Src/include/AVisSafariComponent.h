// AVisSafariComponent (SimJP.exe): the safari ride attraction with its jeep.
#ifndef AVISSAFARICOMPONENT_H
#define AVISSAFARICOMPONENT_H
#include "AVisRideComponent.h"
#include "AUnit.h"
#include "TVector.h"

class AAccessorTable;
class AEnclosureAnalyser;
class AHQualities;
class AUnitVehicle;

extern unsigned char g_8b6d70[];

class PPropertyValue;

class AVisSafariComponent : public AVisRideComponent
{
    TOSHI_DECLARE_CLASS(AVisSafariComponent)

public:
    virtual Toshi::TManagedPtr<AUnitProxy>& GetRideUnit();
    virtual bool HasPostCreatedGameState();
    virtual Toshi::TManagedPtr<AUnitProxy> GetSafariJeep();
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
    /* 0x84 */ unsigned char m_unk84[0x14];
    /* 0x98 */ class ASafariNetwork* m_pNetwork;
    /* 0x9C */ int m_iSafariState;
    /* 0xA0 */ Toshi::TManagedPtr<AUnitProxy> m_oRideUnit;
    /* 0xA4 */ bool m_bRideRunning;
    /* 0xA5 */ unsigned char m_unkA5[2];
    /* 0xA7 */ bool m_bUserControlled;
    /* 0xA8 */ bool m_bGarageDoorOpen;
    /* 0xA9 */ unsigned char m_unkA9[0xB];
    /* 0xB4 */ unsigned char m_aEnclosureAnalyser[4];
    /* 0xB8 */ unsigned char m_aHabitatQualities[0xA8];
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
        SAFARISTATE_FORCE_DWORD = 0x7FFFFFFF
    };
    
    SafariState GetState() const;
};

#endif
