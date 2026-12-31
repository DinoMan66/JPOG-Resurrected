// AUnitHelicopter: saving.
#include "AUnitHelicopter.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "ASteer.h"

extern AApplication g_oTheApp;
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

bool AUnitHelicopter::Deserialise(ASaveData& data)
{
    AUnitStaff::Deserialise(data);
    data.GetValue("FlyAway", m_bFlyingAway);
    int insideSoundChannel;
    data.GetValue("InsideSoundChannel", insideSoundChannel);
    int outsideSoundChannel;
    data.GetValue("OutsideSoundChannel", outsideSoundChannel);
    data.GetValue("InCopterView", m_bInCopterView);
    data.GetValue("InfiniteFuel", m_bInfiniteFuel);
    data.GetValue("FuelTankSize", m_fFuelTankSize);
    data.GetValue("FuelRemaining", m_fFuel);
    int version = data.GetClassVersionMajor(m_sClass);
    if (version >= 2)
    {
        data.GetValue("TimeUntilIslandArrival", m_fTimeUntilIslandArrival);
        data.GetValue("Arrived", m_bArrivedAtIsland, m_bArrivedAtIsland);
    }
    else
    {
        m_fTimeUntilIslandArrival = 0.0f;
    }
    data.GetValue("HotWeather", m_bHotWeather, false);
    if (version >= 3)
    {
        AUnitManager::GetUnitManager()->DeserialiseUnitProxyArray(data, m_aoPassengers);
    }
    // The sounds that were playing when the game was saved start again
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    if (m_iInsideSoundChannel >= 0)
    {
        soundManager->StopSound(m_iInsideSoundChannel);
        m_iInsideSoundChannel = -1;
    }
    if (m_iOutsideSoundChannel >= 0)
    {
        soundManager->StopSound(m_iOutsideSoundChannel);
        m_iOutsideSoundChannel = -1;
    }
    if (insideSoundChannel >= 0)
    {
        m_iInsideSoundChannel = soundManager->PlaySound(0x2DB, 0, 1.0f);
    }
    if (outsideSoundChannel >= 0)
    {
        m_iOutsideSoundChannel = soundManager->PlaySound3D(0x2DA, GetSteer().GetPosition(), 0, 1.0f);
    }
    return true;
}
