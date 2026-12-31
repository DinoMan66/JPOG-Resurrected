// AUnitHelicopter: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "TMath.h"
#include "AHelicopterSteer.h"
#include "AUnitHelicopter.h"
#include "TNewDelete.h"
#include "AParkManager.h"
#include "APlayerInfo.h"

void AUnitHelicopter::GetFlyingCoordinate(Toshi::TVector3& position)
{
    position.y = -GetCopterSteer().GetFlyingHeight(position);
}

// The cost rises from below the helicopter
void AUnitHelicopter::ShowPlayerCost(int cost)
{
    Toshi::TVector3 position = m_pSteer->GetPosition();
    position.y -= 5.0f;
    AParkManager::GetPlayerInfo()->AddMoneyChange(position, -cost, false);
}

AUnitHelicopter::AUnitHelicopter()
    : m_bInfiniteFuel(true),
      m_fDefaultFuelTankSize(-1.0f),
      m_fFuelTankSize(-1.0f),
      m_aoPassengers(10),
      m_iMaxPassengers(0),
      m_bInCopterView(false),
      m_bFlyingAway(false),
      m_iOutsideSoundChannel(-1),
      m_iInsideSoundChannel(-1),
      m_unkAC(Toshi::TVector3::VEC_ZERO),
      m_unkB8(0.0f),
      m_unkBC(0.0f),
      m_unkC0(0.0f),
      m_unkC4(60.0f),
      m_unkC8(60.0f),
      m_unkCC(Toshi::TMath::PI / 10.0f),
      m_unkD0(1.0f),
      m_unkD4(0.0f),
      m_unkD8(0.0f),
      m_fFuel(-1.0f),
      m_pLightParticles(0),
      m_fTimeUntilIslandArrival(0.0f),
      m_bArrivedAtIsland(true),
      m_bHotWeather(false)
{
}
