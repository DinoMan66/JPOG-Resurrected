// AUnitHelicopter: a helicopter of the park.
#include "TMath.h"
#include "AHelicopterSteer.h"
#include "AUnitHelicopter.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitHelicopter)

void AUnitHelicopter::GetFlyingCoordinate(Toshi::TVector3& position)
{
    position.y = -GetCopterSteer().GetFlyingHeight(position);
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
    GetCopterSteer().Command_Hover();
}

void AUnitHelicopter::CmdLand(const AUnitBuilding& building)
{
    GetCopterSteer().Command_Land(building);
}

bool AUnitHelicopter::IsUnitDead() const
{
    return false;
}

void AUnitHelicopter::CmdFlyAway(const Toshi::TVector3& point)
{
    GetCopterSteer().Command_Hover();
    m_bFlyingAway = true;
}

void AUnitHelicopter::CmdFlyToStrafe(AUnit& unit, float a, float b, float c, float d)
{
    GetCopterSteer().Command_FlyToStrafe(unit, a, b, c, d);
}

void AUnitHelicopter::CmdFlyTo(const Toshi::TVector3& point, float height)
{
    GetCopterSteer().Command_FlyTo(point, height);
}

void AUnitHelicopter::CmdFlyTo(const Toshi::TVector3& point, float height, float speed)
{
    GetCopterSteer().Command_FlyTo(point, height, speed);
}

void AUnitHelicopter::CmdFlyTo(AUnit& unit, float height)
{
    GetCopterSteer().Command_FlyTo(unit, height);
}

void AUnitHelicopter::CmdFlyTo(AUnit& unit, float height, float speed)
{
    GetCopterSteer().Command_FlyTo(unit, height, speed);
}

void AUnitHelicopter::CmdUserControlled()
{
    GetCopterSteer().Command_SetUserControl();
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
