// AVisBalloonComponent: saving the ride and the route of its balloon.
#include "AVisBalloonComponent.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AUnitStaff.h"
#include "TNewDelete.h"

bool AVisBalloonComponent::Serialise(ASaveData& data)
{
    AVisRideComponent::Serialise(data);
    data.StartSubSection("AVisBalloonComponent");
    data.PutValue("RideOpen", m_bRideDoorsOpen);
    data.PutValue("RideOpenDoorAnim", m_iRideDoorAnimation);
    data.PutValue("CapsuleDoorOpen", m_bBalloonDoorOpen);
    data.PutValue("State", static_cast<int>(m_iBalloonState));
    data.StartSubSection("WaypointList");
    int index = 0;
    int nextWaypoint = -1;
    data.PutValue("WaypointListCount", m_oWaypoints.Count());
    for (Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = m_oWaypoints.Begin();
         it != Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator(m_oWaypoints.End()); ++it)
    {
        data.StartSubSection("ListItem");
        it->GetObject()->Serialise(data);
        data.EndSubSection("ListItem");
        if (it == m_pCurrentWaypoint)
        {
            nextWaypoint = index;
        }
        index++;
    }
    data.EndSubSection("WaypointList");
    data.PutValue("NextWaypointNum", nextWaypoint);
    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_oBalloon);
    data.PutValue("RideComplete", m_unkC0);
    data.PutValue("WaitTillNextCrash", m_fTimeUntilCrash);
    data.f4f78b0(m_oEnclosureAnalyser);
    data.EndSubSection("AVisBalloonComponent");
    return true;
}

bool AVisBalloonComponent::Deserialise(ASaveData& data)
{
    AVisRideComponent::Deserialise(data);
    data.StartSubSection("AVisBalloonComponent");
    data.GetValue("RideOpen", m_bRideDoorsOpen);
    int doorAnimation;
    data.GetValue("RideOpenDoorAnim", doorAnimation);
    data.GetValue("CapsuleDoorOpen", m_bBalloonDoorOpen);
    int state;
    data.GetValue("State", state);
    m_iBalloonState = state;
    data.StartSubSection("WaypointList");
    int count;
    data.GetValue("WaypointListCount", count);
    for (int i = 0; i < count; i++)
    {
        data.StartSubSection("ListItem");
        AUnit* waypoint = CreateWaypointUnit();
        waypoint->Deserialise(data);
        m_oWaypoints.InsertTail(new Toshi::TNodeWrapper<AUnit>(waypoint));
        data.EndSubSection("ListItem");
    }
    data.EndSubSection("WaypointList");
    int nextWaypoint;
    data.GetValue("NextWaypointNum", nextWaypoint);
    m_pCurrentWaypoint = m_oWaypoints.Begin();
    for (int j = 0; j < nextWaypoint; j++)
    {
        if (m_pCurrentWaypoint)
        {
            m_pCurrentWaypoint = m_pCurrentWaypoint->Next();
        }
    }
    AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_oBalloon);
    data.GetValue("RideComplete", m_unkC0);
    data.GetValue("WaitTillNextCrash", m_fTimeUntilCrash);
    data.f4f7820(m_oEnclosureAnalyser);
    m_bPathComplete = m_oWaypoints.Count() > 0;
    data.EndSubSection("AVisBalloonComponent");
    return true;
}
