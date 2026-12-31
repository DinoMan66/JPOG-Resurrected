// AVisRideComponent: the visitors that wait, ride, are stranded and are rescued.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AVisRideComponent.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "AVisitorInterface.h"
#include "PPropertyValue.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AEnclosureAnalyser.h"
#include "ALocale.h"
#include "AUnit.h"
#include "TLString.h"
#include "TSystem.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TRandom.h"
#include "TMath.h"
#include "ASteer.h"

extern AApplication g_oTheApp;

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
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it(m_aoRescuedUnits); it != m_aoRescuedUnits.End(); ++it)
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
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it(m_aoVisitorsInRide); it.IsValid(); ++it)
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

// The visitors on the ride and the rescued ones leave it and are put on the terrain around the unit, as stranded visitors
void AVisRideComponent::EjectVisitorsFromUnit(AUnit* unit, float distance, bool)
{
    Toshi::TRandom& random = g_oTheApp.GetRootTask()->GetRandom();
    DetachVisitorsFromRide();
    while (m_aoVisitorsInRide.Count() != 0)
    {
        AUnit* visitor = AUnit::GetUnitFromProxy(m_aoVisitorsInRide[m_aoVisitorsInRide.Count() - 1]);
        if (visitor != 0)
        {
            GetOwnerBuilding()->UnitExitBuilding(*visitor, static_cast<AUnit::LeaveBuildingReason>(4));
            Toshi::TVector2 position(unit->GetSteer().GetPosition().x, unit->GetSteer().GetPosition().z);
            Toshi::TVector2 offset = Toshi::TVector2::VEC_POSX;
            offset.Rotate(random.GetFloat() * (Toshi::TMath::PI * 2.0f));
            offset.Multiply(random.GetFloat2() * 0.5f + distance);
            position.Add(offset);
            static_cast<AVisitorInterface*>(visitor)->MoveVisitorToTerrain(position, false);
            m_aoVisitorsInRide.Pop();
            AddStrandedVisitor(*visitor);
        }
        else
        {
            m_aoVisitorsInRide.Pop();
        }
    }
    while (m_aoRescuedUnits.Count() != 0)
    {
        AUnit* visitor = AUnit::GetUnitFromProxy(m_aoRescuedUnits[m_aoRescuedUnits.Count() - 1]);
        if (visitor != 0)
        {
            GetOwnerBuilding()->UnitExitBuilding(*visitor, static_cast<AUnit::LeaveBuildingReason>(4));
            Toshi::TVector2 position(unit->GetSteer().GetPosition().x, unit->GetSteer().GetPosition().z);
            Toshi::TVector2 offset = Toshi::TVector2::VEC_POSX;
            offset.Rotate(random.GetFloat() * (Toshi::TMath::PI * 2.0f));
            offset.Multiply(random.GetFloat2() * 0.5f + distance);
            position.Add(offset);
            static_cast<AVisitorInterface*>(visitor)->MoveVisitorToTerrain(position, false);
            m_aoRescuedUnits.Pop();
            AddStrandedVisitor(*visitor);
        }
        else
        {
            m_aoRescuedUnits.Pop();
        }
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
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it(m_aoRescuedUnits); it != m_aoRescuedUnits.End(); ++it)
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
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it(m_aoVisitorsInRide); it != m_aoVisitorsInRide.End(); ++it)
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

bool AVisRideComponent::Serialise(ASaveData& data)
{
    AVisComponent::Serialise(data);
    data.PutValue("RideActiveTime", m_fRideActiveTime);
    data.PutValue("VisitorsInQue", m_iNumQueued);
    data.PutValue("RideState", m_iRideState);
    data.PutValue("ExitUnlocked", !m_bExitLocked);
    data.PutValue("EntryUnlocked", !m_bEntryLocked);
    data.PutValue("LastArrival", m_fLastArrival);
    data.PutValue("Closed", m_bClosed);
    data.PutValue("CommenceRideWait", m_fCommenceRideWait);
    data.PutValue("ExitFromQueueAvail", m_bExitFromQueue);
    data.PutValue("VisitorsContained", m_aoVisitorsInRide.Count());
    data.PutValue("StrandedVisitors", m_aoStrandedVisitors.Count());
    Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator it;
    for (it = m_aoVisitorsInRide.Begin(); it != m_aoVisitorsInRide.End(); ++it)
    {
        AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, *it);
    }
    for (it = m_aoStrandedVisitors.Begin(); it != m_aoStrandedVisitors.End(); ++it)
    {
        AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, *it);
    }
    data.PutValue("Status", static_cast<signed char>(m_eBuildingStatus));
    data.PutValue("UnitsRescued", m_aoRescuedUnits.Count());
    for (Toshi::TArray<Toshi::TManagedPtr<AUnitProxy> >::Iterator rescued = m_aoRescuedUnits.Begin(); rescued.IsValid(); ++rescued)
    {
        AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, *rescued);
    }
    return true;
}

bool AVisRideComponent::Deserialise(ASaveData& data)
{
    Toshi::TManagedPtr<AUnitProxy> proxy;
    AVisComponent::Deserialise(data);
    m_iAttractionName = -1;
    AEnclosureAnalyser* analyser = GetEnclosureAnalyser();
    if (analyser)
    {
        const_cast<AHQualities&>(analyser->GetCurrentQualities()).SetSpecialisedQuality(m_iAttractionName);
    }
    if (data.GetClassVersionMinor(GetClass()) < 1)
    {
        int visitorsInRide;
        data.GetValue("VisitorsInRide", visitorsInRide);
    }
    data.GetValue("RideActiveTime", m_fRideActiveTime);
    data.GetValue("VisitorsInQue", m_iNumQueued);
    data.GetValue("RideState", m_iRideState);
    bool unlocked;
    data.GetValue("ExitUnlocked", unlocked);
    m_bExitLocked = !unlocked;
    data.GetValue("EntryUnlocked", unlocked);
    m_bEntryLocked = !unlocked;
    data.GetValue("LastArrival", m_fLastArrival);
    data.GetValue("Closed", m_bClosed);
    data.GetValue("CommenceRideWait", m_fCommenceRideWait);
    data.GetValue("ExitFromQueueAvail", m_bExitFromQueue);
    int visitorsContained;
    data.GetValue("VisitorsContained", visitorsContained);
    int strandedVisitors;
    data.GetValue("StrandedVisitors", strandedVisitors);
    proxy = 0;
    m_aoVisitorsInRide.RemoveAll();
    for (int i = 0; i < visitorsContained; i++)
    {
        AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, proxy);
        m_aoVisitorsInRide.Add(proxy);
    }
    m_aoStrandedVisitors.RemoveAll();
    for (int j = 0; j < strandedVisitors; j++)
    {
        AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, proxy);
        m_aoStrandedVisitors.Add(proxy);
    }
    if (data.GetClassVersionMajor(m_sClass) >= 2)
    {
        signed char status;
        data.GetValue("Status", status);
        m_eBuildingStatus = status;
    }
    m_aoRescuedUnits.RemoveAll();
    if (data.GetClassVersionMajor(m_sClass) >= 3)
    {
        int unitsRescued;
        data.GetValue("UnitsRescued", unitsRescued);
        for (int k = 0; k < unitsRescued; k++)
        {
            AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, proxy);
            m_aoRescuedUnits.Add(proxy);
        }
    }
    return true;
}

void AVisRideComponent::GetGUIBuildingStatus(PPropertyValue& value)
{
    GetOwnerBuilding();
    if (m_eBuildingStatus == 6)
    {
        // The status names the unit of the ride
        Toshi::TLString text;
        AUnit* rideUnit = AUnit::GetUnitFromProxy(GetRideUnit());
        PPropertyValue unitName;
        if (rideUnit)
        {
            unitName = rideUnit->m_pTypeInfo->GetScreenName();
        }
        else
        {
            unitName = GetUnitName();
        }
        value = ALocale::FormatTags(Toshi::TSystem::GetLocale()->Get(sm_aStatusLabels[m_eBuildingStatus]), unitName);
        return;
    }
    if (m_eBuildingStatus == 7)
    {
        value = Toshi::TSystem::GetLocale()->Get(0x1040);
        return;
    }
    if (m_eBuildingStatus == 8)
    {
        value = Toshi::TSystem::GetLocale()->Get(0x1041);
        return;
    }
    if (m_eBuildingStatus > 0 && m_eBuildingStatus < 9)
    {
        value = Toshi::TSystem::GetLocale()->Get(sm_aStatusLabels[m_eBuildingStatus]);
    }
}
