// AVisSafariComponent: saving and loading.
#include "AVisSafariComponent.h"
#include "ASaveData.h"
#include "AParkManager.h"
#include "ASafariNetwork.h"
#include "ASafariNetworkManager.h"
#include "AUnitManager.h"
#include "TMath.h"
#include "ASimJPTerrain.h"
#include "ASteer.h"
#include "AUnitVehicle.h"

bool AVisSafariComponent::Serialise(ASaveData& data)
{
    AVisRideComponent::Serialise(data);
    data.PutValue("State", m_iSafariState);
    data.PutValue("Owns_Jeep", m_bRideRunning);
    data.PutValue("Ride_Complete", m_bRideComplete);
    data.PutValue("Loading_Visitors", m_bLoadingVisitors);
    data.PutValue("Front_Door", m_bGarageDoorOpen);
    data.PutValue("Visitor_UnloadTime", m_fVisitorUnloadTime);
    data.PutValue("Front_Door_Anim", m_iFrontDoorAnimation);
    data.PutValue("m_vPathConnectionPoint", m_oSafariStart);
    data.PutValue("m_vRestPoint", m_vRestPoint);
    if (m_bRideRunning == true)
    {
        AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, m_oRideUnit);
    }
    data.StartSubSection("m_oAnalyser");
    m_oEnclosureAnalyser.Serialise(data);
    data.EndSubSection("m_oAnalyser");
    data.StartSubSection("m_poRoadNetwork");
    m_pNetwork->Serialise(data);
    data.EndSubSection("m_poRoadNetwork");
    return true;
}

bool AVisSafariComponent::Deserialise(ASaveData& data)
{
    AVisRideComponent::Deserialise(data);
    data.GetValue("State", m_iSafariState);
    data.GetValue("Owns_Jeep", m_bRideRunning);
    data.GetValue("Ride_Complete", m_bRideComplete);
    data.GetValue("Loading_Visitors", m_bLoadingVisitors);
    data.GetValue("Front_Door", m_bGarageDoorOpen);
    data.GetValue("Visitor_UnloadTime", m_fVisitorUnloadTime);
    data.GetValue("Front_Door_Anim", m_iFrontDoorAnimation);
    data.GetValue("m_vPathConnectionPoint", m_oSafariStart);
    data.GetValue("m_vRestPoint", m_vRestPoint);
    if (m_bRideRunning == true)
    {
        AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, m_oRideUnit);
    }
    data.StartSubSection("m_oAnalyser");
    m_oEnclosureAnalyser.Deserialise(data);
    data.EndSubSection("m_oAnalyser");
    if (m_pNetwork == 0)
    {
        m_pNetwork = AParkManager::GetSafariNetworkManager()->CreateNetwork();
    }
    data.StartSubSection("m_poRoadNetwork");
    m_pNetwork->Deserialise(data);
    data.EndSubSection("m_poRoadNetwork");
    SetGarageDoorState(m_bGarageDoorOpen);
    return true;
}

void AVisSafariComponent::SpawnDeadJeepInFrontOfDepot(float angle)
{
    if (GetJeep() && GetJeep()->IsUnitDead() && (GetJeep()->m_ucVehicleFlags & 0x10) == 0x10)
    {
        GetJeep()->ResetJeep();
        GetJeep()->SetFullHealth();
        ASimJPTerrain* terrain = AParkManager::GetTerrain();
        Toshi::TVector3 position = m_oSafariStart.GetVector3XZ();
        terrain->GetHeight(position);
        GetJeep()->GetSteer().SetPosition(position);
        Toshi::TVector3 facing = GetOwnerBuilding()->GetSteer().GetFacingDir();
        facing.RotateY(Toshi::TMath::HALF_PI + angle);
        GetJeep()->SetPosition(position);
        GetJeep()->SetFacing(facing);
        GetJeep()->m_bSelectable = true;
        m_iSafariState = 3;
    }
}
