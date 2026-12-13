// AUnitHelicopter: saving.
#include "AUnitHelicopter.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool AUnitHelicopter::Serialise(ASaveData& data)
{
    AUnitStaff::Serialise(data);
    data.PutValue("FlyAway", m_bFlyingAway);
    data.PutValue("InsideSoundChannel", m_iInsideSoundChannel);
    data.PutValue("OutsideSoundChannel", m_iOutsideSoundChannel);
    data.PutValue("InCopterView", m_bInCopterView);
    data.PutValue("InfiniteFuel", m_bInfiniteFuel);
    data.PutValue("FuelTankSize", m_fFuelTankSize);
    data.PutValue("FuelRemaining", m_fFuel);
    data.PutValue("TimeUntilIslandArrival", m_fTimeUntilIslandArrival);
    data.PutValue("Arrived", m_bArrivedAtIsland);
    data.PutValue("HotWeather", m_bHotWeather);
    g_84c3e0->SerialiseUnitProxyArray(data, m_aoPassengers);
    return true;
}
