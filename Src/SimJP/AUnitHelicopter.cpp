// AUnitHelicopter: a helicopter of the park.
#include "TMath.h"
#include "AHelicopterSteer.h"
#include "AUnitHelicopter.h"
#include "TNewDelete.h"
#include "ASoundManager.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASteer.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "AWeatherManager.h"

extern float g_8c51f0;
extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitHelicopter)

AHelicopterSteer& AUnitHelicopter::GetCopterSteer()
{
    return *static_cast<AHelicopterSteer*>(m_pSteer);
}

float AUnitHelicopter::GetFuelRemaining() const
{
    return m_fFuel;
}

int AUnitHelicopter::GetPassengerCount() const
{
    return m_aoPassengers.Count();
}

int AUnitHelicopter::GetMaxPassengerCount() const
{
    return m_iMaxPassengers;
}

const Toshi::TManagedPtr<AUnitProxy>& AUnitHelicopter::GetPassenger(int index) const
{
    return m_aoPassengers[index];
}

float AUnitHelicopter::GetMusterRange()
{
    return 70.0f;
}

bool AUnitHelicopter::IsInfiniteFuel() const
{
    return m_bInfiniteFuel;
}

bool AUnitHelicopter::HasArrivedAtIsland() const
{
    return m_bArrivedAtIsland;
}

void AUnitHelicopter::GetStats(Statistic* statistics, float* values, unsigned int* extra, int count) const
{
    statistics[0] = static_cast<Statistic>(9);
    values[0] = GetFuelRatio();
}

void AUnitHelicopter::CmdHover()
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_Hover();
}

void AUnitHelicopter::CmdLand(const AUnitBuilding& building)
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_Land(building);
}

bool AUnitHelicopter::IsUnitDead() const
{
    return false;
}

void AUnitHelicopter::CmdFlyAway(const Toshi::TVector3& point)
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_Hover();
    m_bFlyingAway = true;
}

void AUnitHelicopter::CmdFlyToStrafe(AUnit& unit, float a, float b, float c, float d)
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_FlyToStrafe(unit, a, b, c, d);
}

void AUnitHelicopter::CmdFlyTo(const Toshi::TVector3& point, float height)
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_FlyTo(point, height);
}

void AUnitHelicopter::CmdFlyTo(const Toshi::TVector3& point, float height, float speed)
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_FlyTo(point, height, speed);
}

void AUnitHelicopter::CmdFlyTo(AUnit& unit, float height)
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_FlyTo(unit, height);
}

void AUnitHelicopter::CmdFlyTo(AUnit& unit, float height, float speed)
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_FlyTo(unit, height, speed);
}

void AUnitHelicopter::CmdUserControlled()
{
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_SetUserControl();
}

bool AUnitHelicopter::AssignTask(const AServiceTarget* task)
{
    return false;
}

Toshi::TClass& AUnitHelicopter::GetSteerClass() const
{
    return AHelicopterSteer::m_sClass;
}

float AUnitHelicopter::GetFuelTankSize() const
{
    if (m_bInfiniteFuel)
        return Toshi::TMath::MAXFLOAT;
    return m_fFuelTankSize;
}

void AUnitHelicopter::SetDefaultFuelTankSize()
{
    m_fFuelTankSize = m_fDefaultFuelTankSize;
    if (m_fDefaultFuelTankSize >= 0.0f)
        m_bInfiniteFuel = false;
    else
        m_bInfiniteFuel = true;
}

void AUnitHelicopter::SetFuelTankSize(float size)
{
    m_fFuelTankSize = size;
    if (size >= 0.0f)
        m_bInfiniteFuel = false;
    else
        m_bInfiniteFuel = true;
}

void AUnitHelicopter::CmdIslandArrival(float time)
{
    m_fTimeUntilIslandArrival = time;
    m_bArrivedAtIsland = false;
    static_cast<AHelicopterSteer*>(m_pSteer)->Command_Hover();
    SetVisible(false);
    m_bSelectable = false;
    m_uiUnitFlags &= ~0x100;
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    if (m_iOutsideSoundChannel >= 0)
    {
        soundManager->StopSound(m_iOutsideSoundChannel);
        m_iOutsideSoundChannel = -1;
    }
}

void AUnitHelicopter::ArrivalNotification()
{
    m_bArrivedAtIsland = true;
    SetVisible(true);
    m_bSelectable = true;
    m_uiUnitFlags |= 0x100;
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    m_iOutsideSoundChannel = soundManager->PlaySound3D(0x2DA, GetSteer().GetPosition(), 0, 1.0f);
}

void AUnitHelicopter::SetInCopterView(bool inside)
{
    ASoundManager* soundManager = g_oTheApp.GetRootTask()->GetSoundSystem();
    if (inside)
    {
        if (m_iOutsideSoundChannel >= 0)
        {
            soundManager->StopSound(m_iOutsideSoundChannel);
            m_iOutsideSoundChannel = -1;
        }
        m_iInsideSoundChannel = soundManager->PlaySound(0x2DB, 0, 1.0f);
    }
    else
    {
        if (m_iInsideSoundChannel >= 0)
        {
            soundManager->StopSound(m_iInsideSoundChannel);
            m_iInsideSoundChannel = -1;
        }
        m_iOutsideSoundChannel = soundManager->PlaySound3D(0x2DA, GetSteer().GetPosition(), 0, 1.0f);
    }
    m_bInCopterView = inside;
}

bool AUnitHelicopter::IsFuelUsedUp() const
{
    bool hasFuel = m_fFuel > Toshi::TMath::FLOATEPSILON || m_bInfiniteFuel;
    return !hasFuel;
}

// Tells the helicopter about the weather it starts in.
void AUnitHelicopter::UpdateWeatherFeatures()
{
    AWeatherManager* weather = AParkManager::GetWeatherManager();
    AWeatherManager::AWeatherChangedEvent event;
    event.m_eWeather = weather->GetCurrentWeather();
    event.m_fTemperature = weather->GetCurrentTemperature();
    OnWeatherChanged(weather, &event);
}

bool __stdcall AUnitHelicopter::OnWeatherChangedHandler(AUnitHelicopter* helicopter, AWeatherManager* weather, AWeatherManager::AWeatherChangedEvent* event)
{
    return helicopter->OnWeatherChanged(weather, event);
}

float AUnitHelicopter::GetTerrainHeight(const Toshi::TVector3& position) const
{
    Toshi::TVector3 ground = position;
    AParkManager::GetTerrain()->GetHeight(ground);
    return -ground.y;
}
