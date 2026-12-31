// ABuildingSteer: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "ABuildingSteer.h"
#include "AParkManager.h"
#include "AInteriorPath.h"
#include "AUnitManager.h"
#include "ARoadNetwork.h"
#include "ASaveData.h"
#include "ASteerInteractions.h"
#include "TNewDelete.h"

bool ABuildingSteer::Deserialise(ASaveData& data, AUnit& unit, int lod)
{
    AUnitManager* unitManager = AUnitManager::ms_pSingleton;
    ASteer::Deserialise(data, unit, lod);
    m_pKinematics = DeserialiseKinematics(data, GetKinematicsClassForLod(lod));
    AUnit* building = m_pBuilding;
    unitManager->DeserialiseUnitPtr(data, building);
    m_pBuilding = static_cast<AUnitBuilding*>(building);
    AParkManager::GetRoadNetwork()->DeserialiseRoadPointPtr(data, m_pExitRoadPoint);
    unsigned char state;
    data.GetValue("InteriorState", state);
    m_iState = state;
    data.StartSubSection("UserData");
    m_oUserData.Deserialise(data);
    data.EndSubSection("UserData");
    return true;
}

bool ABuildingSteer::CancelSteerInteraction()
{
    if (m_pSteerInteraction != 0)
    {
        m_pSteerInteraction = 0;
        SetDesiredSpeed(GetSpeedFromModifier(m_fSpeedModifier));
        return true;
    }
    return false;
}
