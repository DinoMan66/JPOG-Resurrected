// AUnitHelicopter (SimJP.exe): a helicopter of the park.
#ifndef AUNITHELICOPTER_H
#define AUNITHELICOPTER_H
#include "AUnitStaff.h"
#include "TArray.h"
#include "AHelicopterSteer.h"

class AServiceTarget;
class AWeatherManager;

class AUnitHelicopter : public AUnitStaff
{
    TOSHI_DECLARE_CLASS(AUnitHelicopter)

public:
    virtual bool Serialise(ASaveData& data);
    void GetFlyingCoordinate(Toshi::TVector3& position);
    float GetFuelRemaining() const;
    int GetPassengerCount() const;
    int GetMaxPassengerCount() const;
    const Toshi::TManagedPtr<AUnitProxy>& GetPassenger(int index) const;
    virtual float GetMusterRange();
    bool IsInfiniteFuel() const;
    bool HasArrivedAtIsland() const;
    virtual void GetStats(Statistic* statistics, float* values, unsigned int* extra, int count) const;
    virtual void CmdHover();
    virtual void CmdLand(const AUnitBuilding& building);
    virtual bool IsUnitDead() const;
    virtual void CmdFlyAway(const Toshi::TVector3& point);
    virtual void CmdFlyToStrafe(AUnit& unit, float a, float b, float c, float d);
    // Overloads take their slots in reverse declaration order.
    virtual void CmdFlyTo(const Toshi::TVector3& point, float height);
    virtual void CmdFlyTo(const Toshi::TVector3& point, float height, float speed);
    virtual void CmdFlyTo(AUnit& unit, float height);
    virtual void CmdFlyTo(AUnit& unit, float height, float speed);
    virtual void CmdUserControlled();
    virtual bool AssignTask(const AServiceTarget* task);

protected:
    virtual void ArrivalNotification();

public:
    virtual void CmdIslandArrival(float time);

protected:
    AHelicopterSteer& GetCopterSteer()
    {
        return *static_cast<AHelicopterSteer*>(m_pSteer);
    }

private:
    float GetFuelRatio() const;

    /* 0x80 */ bool m_bInfiniteFuel;
    /* 0x81 */ unsigned char m_unk81[3];
    /* 0x84 */ float m_fDefaultFuelTankSize;
    /* 0x88 */ float m_fFuelTankSize;
    /* 0x8C */ Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> > m_aoPassengers;
    /* 0x9C */ int m_iMaxPassengers;
    /* 0xA0 */ bool m_bInCopterView;
    /* 0xA1 */ bool m_bFlyingAway;
    /* 0xA2 */ unsigned char m_unkA2[2];
    /* 0xA4 */ int m_iOutsideSoundChannel;
    /* 0xA8 */ int m_iInsideSoundChannel;
    /* 0xAC */ unsigned char m_unkAC[0x30];
    /* 0xDC */ float m_fFuel;
    /* 0xE0 */ unsigned char m_unkE0[8];
    /* 0xE8 */ float m_fTimeUntilIslandArrival;
    /* 0xEC */ bool m_bArrivedAtIsland;
    /* 0xED */ bool m_bHotWeather;

protected:
    virtual Toshi::TClass& GetSteerClass() const;

public:
    float GetFuelTankSize() const;

public:
    void SetDefaultFuelTankSize();

public:
    void SetFuelTankSize(float);
};

#endif
