// AVisBalloonComponent (SimJP.exe): the balloon ride attraction.
#ifndef AVISBALLOONCOMPONENT_H
#define AVISBALLOONCOMPONENT_H
#include "AVisRideComponent.h"
#include "AUnit.h"
#include "AWeatherManager.h"

class AAccessorTable;
class AEnclosureAnalyser;
class AVisibleUnit;

extern AWeatherManager* g_8500a0;
extern unsigned char g_8b6f70[];

class AVisBalloonComponent : public AVisRideComponent
{
    TOSHI_DECLARE_CLASS(AVisBalloonComponent)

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
    /* 0x83 */ unsigned char m_unk83[0x15];
    /* 0x98 */ bool m_bPathComplete;
    /* 0x99 */ unsigned char m_unk99[0xB];
    /* 0xA4 */ int m_iBalloonState;
    /* 0xA8 */ unsigned char m_unkA8[0x14];
    /* 0xBC */ Toshi::TManagedPtr<AUnitProxy> m_oBalloon;
    /* 0xC0 */ bool m_unkC0;
    /* 0xC4 */ float m_fTimeUntilCrash;
    /* 0xC8 */ unsigned char m_aEnclosureAnalyser[4];

private:
    bool IsBalloonDoorAnimPlaying() const;
    bool BalloonExists() const;

private:
    virtual bool PostRideComplete();

private:
    virtual bool PreRideComplete();

private:
    void CalcNextCrashTime();
};

#endif
