// AVisRideComponent: the visitors that wait, ride, are stranded and are rescued.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisRideComponent.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "AVisitorInterface.h"
#include "PPropertyValue.h"

void AVisRideComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    AVisComponent::Initialise(unit, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMaxOnRide, "MaxVisitorsOnRide", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iMaxQueued, "MaxVisitorsInQue", properties);
    int exitFromQueue;
    if (AUnitFactoryUnitType::GetUnitAttribute(exitFromQueue, "ExitFromQueueAvailable", properties))
    {
        m_bExitFromQueue = exitFromQueue != 0;
    }
    else
    {
        m_bExitFromQueue = false;
    }
}

bool AVisRideComponent::IsPathAllowed(const AUnit& unit, int path)
{
    bool allowed = false;
    if (unit.GetUnitFlags() & AUnit::UNITFLAG_VISITOR)
    {
        if (path == 3)
        {
            if (!m_bExitFromQueue)
            {
                return false;
            }
            allowed = GetOwnerBuilding()->IsForcedClosed() || !CanRideBeOpen();
        }
        else if (path == 1)
        {
            if (m_bExitFromQueue && (GetOwnerBuilding()->IsForcedClosed() || !CanRideBeOpen()))
            {
                return false;
            }
            allowed = CanRideBeOpen() && !m_bEntryLocked;
        }
        else if (path == 2)
        {
            allowed = !m_bExitLocked;
        }
        else if (path == 0)
        {
            allowed = true;
        }
    }
    return allowed;
}

int AVisRideComponent::GetPathCodeForName(const Toshi::TPCString& name)
{
    int path = -1;
    if (name->CompareNoCase("LeaveRide", -1) == 0)
    {
        path = 2;
    }
    else if (name->CompareNoCase("EnterRide", -1) == 0)
    {
        path = 1;
    }
    else if (name->CompareNoCase("Que", -1) == 0)
    {
        path = 0;
    }
    else if (name->CompareNoCase("LeaveRideFromQueue", -1) == 0)
    {
        path = 3;
    }
    return path;
}

void AVisRideComponent::UnitEnteredPath(AUnit& unit, int path)
{
    if (unit.GetUnitFlags() & AUnit::UNITFLAG_VISITOR)
    {
        if (path == 0)
        {
            m_iNumQueued++;
        }
        else if (path != 1)
        {
            AUnitComponent::UnitEnteredPath(unit, path);
        }
        else
        {
            static_cast<AVisitorInterface&>(unit).SetVisitorFlag(static_cast<AVisitorInterface::VisitorFlags>(0x10), true);
            m_fLastArrival = 0.0f;
            AddVisitor(unit);
        }
    }
}

void AVisRideComponent::ResetRide()
{
    m_fCommenceRideWait = 0.0f;
    m_iNumQueued = 0;
    m_iRideState = 0;
    m_bExitLocked = false;
    m_bEntryLocked = true;
    m_unk7C = 0.0f;
    m_fLastArrival = 0.0f;
    GetOwnerBuilding()->RemoveAllUnitsFromBuilding(static_cast<AUnit::LeaveBuildingReason>(2));
    m_aoStrandedVisitors.RemoveAll();
    m_aoVisitorsInRide.RemoveAll();
    m_aoRescuedUnits.RemoveAll();
}

void AVisRideComponent::RescueUnit(AVisibleUnit* unit)
{
    Toshi::TManagedPtr<AUnitProxy> proxy(unit->m_oProxy);
    m_aoRescuedUnits.Push(proxy);
    AttachRescuedVisitorToRide(unit);
}

bool AVisRideComponent::IsUnitRescued(AVisibleUnit* unit)
{
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoRescuedUnits.Begin(); it != m_aoRescuedUnits.End(); ++it)
    {
        AUnit* rescued = AUnit::GetUnitFromProxy(*it);
        if (rescued && unit == rescued)
        {
            return true;
        }
    }
    return false;
}

void AVisRideComponent::DeleteAllContainedVisitors()
{
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoVisitorsInRide.Begin(); it != m_aoVisitorsInRide.End(); ++it)
    {
        AUnit* visitor = AUnit::GetUnitFromProxy(*it);
        if (visitor)
        {
            visitor->UnitExitPark();
        }
    }
    m_aoVisitorsInRide.RemoveAll();
}

void AVisRideComponent::RemoveVisitor(AUnit& unit)
{
    int index = FindUserInList(unit);
    if (index != -1)
    {
        m_aoVisitorsInRide.RemoveAt(index);
        ChargeFee(static_cast<AVisitorInterface&>(unit));
    }
}

void AVisRideComponent::AddStrandedVisitor(AUnit& unit)
{
    Toshi::TManagedPtr<AUnitProxy> proxy(unit.m_oProxy);
    m_aoStrandedVisitors.Push(proxy);
}

void AVisRideComponent::RemoveStrandedVisitor(const int& index)
{
    m_aoStrandedVisitors.RemoveAt(index);
}

void AVisRideComponent::RemoveRescuedUnits()
{
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoRescuedUnits.Begin(); it != m_aoRescuedUnits.End(); ++it)
    {
        AUnit* unit = AUnit::GetUnitFromProxy(*it);
        if (unit)
        {
            unit->UnitExitPark();
        }
    }
    m_aoRescuedUnits.RemoveAll();
}

// Everybody on the ride leaves the building and becomes stranded
void AVisRideComponent::CloseRideStrandVisitors()
{
    while (m_aoVisitorsInRide.Count() != 0)
    {
        AUnit* visitor = AUnit::GetUnitFromProxy(m_aoVisitorsInRide[m_aoVisitorsInRide.Count() - 1]);
        GetOwnerBuilding()->UnitExitBuilding(*visitor, static_cast<AUnit::LeaveBuildingReason>(4));
        AddStrandedVisitor(*visitor);
        m_aoVisitorsInRide.Pop();
    }
    m_iRideState = 0;
}

void AVisRideComponent::AddVisitor(AUnit& unit)
{
    Toshi::TManagedPtr<AUnitProxy> proxy(unit.m_oProxy);
    m_aoVisitorsInRide.Push(proxy);
}

int AVisRideComponent::FindUserInList(const AUnit& unit)
{
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it = m_aoVisitorsInRide.Begin(); it != m_aoVisitorsInRide.End(); ++it)
    {
        AUnit* visitor = AUnit::GetUnitFromProxy(*it);
        if (visitor && &unit == visitor)
        {
            return it.m_index;
        }
    }
    return -1;
}

bool AVisRideComponent::CanBuildingBeOpen()
{
    bool canBeOpen;
    if (IsQueueFull() || !CanRideBeOpen())
    {
        canBeOpen = false;
    }
    else
    {
        canBeOpen = !GetOwnerBuilding()->IsForcedClosed();
    }
    return canBeOpen;
}

void AVisRideComponent::UpdateBuildingStatus()
{
    int status = 0;
    AUnitBuilding* building = GetOwnerBuilding();
    if (building->IsOverrideFlagSet(static_cast<AUnitBuilding::OverrideStatus>(2)))
    {
        status = 8;
    }
    else if (building->IsOverrideFlagSet(static_cast<AUnitBuilding::OverrideStatus>(1)))
    {
        status = 7;
    }
    else if (IsQueueFull())
    {
        status = 3;
    }
    m_eBuildingStatus = status;
}
