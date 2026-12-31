// AUnitHelicopter (SimJP.exe): a helicopter of the park.
#ifndef AUNITHELICOPTER_H
#define AUNITHELICOPTER_H
#include "AUnitStaff.h"
#include "AWeatherManager.h"
#include "TArray.h"

class ALensFlareLocatorParticles;

class AServiceTarget;
class AWeatherManager;

class AParticles;

class AUnitHelicopter : public AUnitStaff
{
    TOSHI_DECLARE_CLASS(AUnitHelicopter)

public:
    virtual void SetRender(bool render);
    virtual ~AUnitHelicopter();

public:
    AUnitHelicopter();

public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    void GetFlyingCoordinate(Toshi::TVector3& position);
    float GetFuelRemaining() const;
    int GetPassengerCount() const;
    int GetMaxPassengerCount() const;
    const Toshi::TManagedPtr<AUnitProxy>& GetPassenger(int index) const;
    virtual float GetMusterRange();
    bool IsInfiniteFuel() const;
    bool HasArrivedAtIsland() const;
    virtual void GetStats(Statistic* statistics, float* values, unsigned int* extra, int count) const;
    virtual void CmdLand(const AUnitBuilding& building);
    virtual bool IsUnitDead() const;
    // Overloads take their slots in reverse declaration order.



protected:
    virtual bool OnCreate();
    virtual void OnDestroy();
    virtual void Imp_UpdateControl(float deltaTime);
    float RefillTank(float amount);
    AHelicopterSteer& GetCopterSteer();
    void UpdateWeatherFeatures();
    float GetTerrainHeight(const Toshi::TVector3& position) const;

public:
    bool IsFuelUsedUp() const;

private:
    static const Toshi::TCString m_scoRotorLocatorName;
    float GetFuelRatio() const;
    static bool __stdcall OnWeatherChangedHandler(AUnitHelicopter* helicopter, AWeatherManager* weather, AWeatherManager::AWeatherChangedEvent* event);

protected:
    /* 0x80 */ bool m_bInfiniteFuel;
    /* 0x81 */ unsigned char m_unk81[3];
    /* 0x84 */ float m_fDefaultFuelTankSize;
    /* 0x88 */ float m_fFuelTankSize;
private:
    /* 0x8C */ Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> > m_aoPassengers;
    /* 0x9C */ int m_iMaxPassengers;
    /* 0xA0 */ bool m_bInCopterView;
    /* 0xA1 */ bool m_bFlyingAway;
    /* 0xA2 */ unsigned char m_unkA2[2];
    /* 0xA4 */ int m_iOutsideSoundChannel;
    /* 0xA8 */ int m_iInsideSoundChannel;
    /* 0xAC */ Toshi::TVector3 m_unkAC;
    /* 0xB8 */ float m_unkB8;
    /* 0xBC */ float m_unkBC;
    /* 0xC0 */ float m_unkC0;
    /* 0xC4 */ float m_unkC4;
    /* 0xC8 */ float m_unkC8;
    /* 0xCC */ float m_unkCC;
    /* 0xD0 */ float m_unkD0;
    /* 0xD4 */ float m_unkD4;
    /* 0xD8 */ float m_unkD8;
    /* 0xDC */ float m_fFuel;
    /* 0xE0 */ unsigned char m_unkE0[4];
    /* 0xE4 */ ALensFlareLocatorParticles* m_pLightParticles;      // name: caller (SetRender)                 // name: caller (OnDestroy stops them)
    /* 0xE8 */ float m_fTimeUntilIslandArrival;
    /* 0xEC */ bool m_bArrivedAtIsland;
    /* 0xED */ bool m_bHotWeather;
    /* 0xEE */ unsigned char m_unkEE[2];
    /* 0xF0 */ Toshi::TListener<AUnitHelicopter, AWeatherManager, AWeatherManager::AWeatherChangedEvent> m_oWeatherListener;     // name: caller (OnCreate)

protected:
    virtual Toshi::TClass& GetSteerClass() const;

public:
    float GetFuelTankSize() const;

public:
    void SetDefaultFuelTankSize();

public:
    void SetFuelTankSize(float);

    // virtual functions in the original vtable order
public:
    virtual bool AssignTask(const AServiceTarget* task);
    virtual void CmdUserControlled();
    virtual void CmdIslandArrival(float time);
    virtual void CmdFlyTo(const Toshi::TVector3& point, float height, float speed);
    virtual void CmdFlyTo(const Toshi::TVector3& point, float height);
    virtual void CmdFlyTo(AUnit& unit, float height, float speed);
    virtual void CmdFlyTo(AUnit& unit, float height);
    virtual void CmdFlyToStrafe(AUnit& unit, float a, float b, float c, float d);
    virtual void CmdFlyAway(const Toshi::TVector3& point);
    virtual void CmdHover();
    virtual void SetInCopterView(bool);
    virtual void ShowPlayerCost(int);
    virtual bool AddPassenger(const Toshi::TManagedPtr<AUnitProxy>&);
    virtual void RemovePassenger(const Toshi::TManagedPtr<AUnitProxy>&);
    virtual void UpdatePassengers() const;
protected:
    virtual void ArrivalNotification();
    virtual bool OnWeatherChanged(AWeatherManager*, AWeatherManager::AWeatherChangedEvent*);

protected:
    void DestroyAllPassengers();

public:
    virtual void InitialiseUnit(const Toshi::TVector3& position, const Toshi::TVector3& direction);
};

#endif
