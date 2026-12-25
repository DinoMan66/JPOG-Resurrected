// AVisBalloonComponent: the ride and its visitors.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisBalloonComponent.h"
#include "AUnitBuilding.h"
#include "ADoorAnimation.h"
#include "AAnimatableObject.h"
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AParkManager.h"
#include "AUnitManager.h"
#include "APlayerInfo.h"
#include "AParkEventSystem.h"

bool AVisBalloonComponent::StartCrash(bool withLightning)
{
    if (CanCrashBalloon())
    {
        if (withLightning)
        {
            Toshi::TVector3 position(GetBalloonSteer().GetPosition());
            AParkManager::GetWeatherManager()->CreateLightningAtPos(position.x, position.z);
            AParkManager::GetWeatherManager()->CreateThunderFlash();
        }
        Imp_StartCrash();
        return true;
    }
    return false;
}

bool AVisBalloonComponent::CanRideBeOpen()
{
    return m_bPathComplete && m_iBalloonState != 5 && m_iBalloonState != 0 && m_oWaypoints.Count() > 0
        && !IsCloseRideWeather() && !AParkManager::GetParkManager()->IsEmergencyMode() && BalloonExists();
}

bool AVisBalloonComponent::AttachVisitorsToRide()
{
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoVisitorsInRide.Begin(); it != m_aoVisitorsInRide.End(); ++it)
    {
        AUnit* visitor = AUnit::GetUnitFromProxy(*it);
        if (visitor)
        {
            AttachUnit(visitor);
        }
    }
    SetBalloonDoorOpen(false);
    return true;
}

bool AVisBalloonComponent::DetachVisitorsFromRide()
{
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoVisitorsInRide.Begin(); it != m_aoVisitorsInRide.End(); ++it)
    {
        AUnit* visitor = AUnit::GetUnitFromProxy(*it);
        if (visitor)
        {
            DetachUnit(visitor);
        }
    }
    return true;
}

// Everybody on board moves with the balloon and sees what it sees
bool AVisBalloonComponent::UpdateVisitorsOnRide(float deltaTime)
{
    if (m_iBalloonState != 0)
    {
        m_oEnclosureAnalyser.OnUpdate(deltaTime);
    }
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoVisitorsInRide.Begin(); it != m_aoVisitorsInRide.End(); ++it)
    {
        AUnit* visitor = AUnit::GetUnitFromProxy(*it);
        if (visitor && m_iBalloonState != 0)
        {
            ASteer& steer = visitor->GetSteer();
            Toshi::TVector3 position = GetBalloon()->GetSteer().GetPosition();
            steer.SetPosition(position);
            m_oEnclosureAnalyser.UpdateVisitorExperience(static_cast<AVisitorInterface&>(*visitor), deltaTime);
        }
    }
    return true;
}

void AVisBalloonComponent::UpdateBuildingStatus()
{
    AVisRideComponent::UpdateBuildingStatus();
    int status = m_eBuildingStatus;
    if (!BalloonExists())
    {
        status = 6;
    }
    else if (status == 0 || status == 3)
    {
        if (!m_bPathComplete || m_oWaypoints.Count() <= 0)
        {
            status = 5;
        }
        else if (IsCloseRideWeather())
        {
            status = 4;
        }
        else if (AParkManager::GetParkManager()->IsEmergencyMode() == true)
        {
            status = 7;
        }
        else
        {
            switch (m_iBalloonState)
            {
            case 0:
            case 5:
                status = 6;
                break;
            case 2:
            case 3:
            case 4:
                status = 2;
                break;
            case 1:
                status = 1;
                break;
            }
        }
    }
    m_eBuildingStatus = status;
}

void AVisBalloonComponent::SetRideDoorsOpen(bool open)
{
    if (open != m_bRideDoorsOpen)
    {
        m_bRideDoorsOpen = open;
        ADoorAnimation& door = static_cast<ADoorAnimation&>(static_cast<AUnitBuilding*>(m_pOwner->m_pUnit)->GetBuildingAnimation(m_iRideDoorAnimation));
        if (m_bRideDoorsOpen)
        {
            door.RequestDoorOpen();
        }
        else
        {
            door.StopRequestingDoorOpen();
        }
    }
}

void AVisBalloonComponent::GetLandingData(Toshi::TVector3& position, Toshi::TVector3& facing) const
{
    ALocator* locator = static_cast<AVisibleUnit*>(m_pOwner->m_pUnit)->GetAnimatableObject()->GetLocatorSet()->GetLocator(m_scoBalloonLocatorName);
    locator->GetTranslateTest(position);
    locator->GetForwardX(facing);
}

void AVisBalloonComponent::Imp_StartCrash()
{
    CalcNextCrashTime();
    AParkManager::GetParkEventSystem()->AddUnitEvent(0x8A, m_oBalloon);
    m_iBalloonState = 5;
    GetBalloon()->SetSelectable(false);
    GetBalloon()->CmdCrashBalloon();
}

void AVisBalloonComponent::ReturnToDepot()
{
    m_iBalloonState = 2;
    Toshi::TVector3 position;
    Toshi::TVector3 facing;
    GetLandingData(position, facing);
    position.y = -static_cast<ABalloonSteer&>(GetBalloon()->GetSteer()).GetFlyingHeight(position);
    static_cast<ABalloonSteer&>(GetBalloon()->GetSteer()).Command_FlyTo(position, 0.0f);
}

AUnitStaff* AVisBalloonComponent::CreateWaypointUnit() const
{
    AUnitStaff* waypoint = static_cast<AUnitStaff*>(AUnitManager::GetUnitManager()->CreateUnit(m_scoWaypointUnitName, Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_POSX));
    waypoint->SetDepot(m_pOwner->m_pUnit);
    return waypoint;
}

void AVisBalloonComponent::DeleteWaypoints()
{
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = m_oWaypoints.Begin();
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator next = it;
    ++next;
    while (it != Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator(m_oWaypoints.End()))
    {
        AUnitManager::GetUnitManager()->DestroyUnit(it->GetObject());
        delete m_oWaypoints.Remove(it.Get());
        it = next;
        ++next;
    }
}

bool AVisBalloonComponent::CommenceRide()
{
    if (m_oWaypoints.Count() > 0 && (m_oBalloon == 0 ? 0 : m_oBalloon->m_pUnit) != 0)
    {
        GetBalloon()->SetVisible(true);
        m_pCurrentWaypoint = m_oWaypoints.Begin();
        Toshi::TVector3 position(GetBalloon()->GetSteer().GetPosition());
        position.y = -static_cast<ABalloonSteer&>(GetBalloon()->GetSteer()).GetFlyingHeight(position);
        static_cast<ABalloonSteer&>(GetBalloon()->GetSteer()).Command_Takeoff(position);
        m_unkC0 = false;
        m_iBalloonState = 4;
        m_oEnclosureAnalyser.FixQualities(false);
        return true;
    }
    return false;
}

void AVisBalloonComponent::PurchaseNewUnit()
{
    int cost = g_8c5674; // the price of a new balloon
    SpawnBalloon();
    ResetRide();
    AParkManager::GetPlayerInfo()->HaveCost(cost, static_cast<APlayerInfo::MoneyType>(5));
}

bool AVisBalloonComponent::AttachUnit(AUnit* unit)
{
    ALocator* locator = GetBalloon()->GetAnimatableObject()->GetLocatorSet()->GetLocator(m_scoBalloonVisitorLocatorName);
    AVisitorInterface* visitor = static_cast<AVisitorInterface*>(unit);
    visitor->GetAnimatableObject()->AttachToUnit(GetBalloon()->GetAnimatableObject(), locator, 0);
    visitor->GetSteer().SetSpeed(0.0f);
    visitor->SetMovement(false);
    visitor->SetSelectable(false);
    visitor->SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(1), true);
    return true;
}

bool AVisBalloonComponent::DetachUnit(AUnit* unit)
{
    AVisitorInterface* visitor = static_cast<AVisitorInterface*>(unit);
    visitor->GetAnimatableObject()->DetachFromUnit(0);
    visitor->SetMovement(true);
    visitor->SetSelectable(true);
    visitor->SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(1), false);
    return true;
}

void AVisBalloonComponent::SpawnBalloon()
{
    Toshi::TVector3 position;
    Toshi::TVector3 facing;
    GetLandingData(position, facing);
    AUnit* unit = AUnitManager::GetUnitManager()->CreateUnit("balloon", position, facing);
    m_oBalloon = unit->m_oProxy;
    GetBalloon()->SetDepot(m_pOwner->m_pUnit);
    SetBalloonDoorOpen(true);
    m_oEnclosureAnalyser.Create(*GetBalloon(), 120.0f, 0.3f);
    m_oEnclosureAnalyser.FixQualities(true);
    m_iBalloonState = 1;
    m_oEnclosureAnalyser.SetOwner(unit);
    m_oEnclosureAnalyser.FixQualities(true);
}
