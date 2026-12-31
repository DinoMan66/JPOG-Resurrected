// AUnitHelicopterCommon: saving and loading.
#include "AUnitHelicopterCommon.h"
#include "ASaveData.h"
#include "AParkManager.h"
#include "AUnitManager.h"

bool AUnitHelicopterCommon::Serialise(ASaveData& data)
{
    AUnitHelicopter::Serialise(data);
    data.PutValue("ShouldReturnToDepot", m_bShouldReturnToDepot);
    data.PutValue("ShouldStayAtDepot", m_bShouldStayAtDepot);
    AUnitManager::GetUnitManager()->SerialiseUnitPtr(data, m_pShooterUnit);
    data.PutValue("ServiceTargetId", AParkManager::GetParkManager()->GetRangerControllerList()->GetSerialisationReference(const_cast<AServiceTarget*>(m_pServiceTarget)));
    data.PutValue("State", static_cast<int>(m_iControlState));
    data.PutValue("WaitCooldown", m_fWaitCooldown);
    data.PutValue("MaintenanceNeeded", m_bDepotNeedsMaintenance);
    data.PutValue("IsBusy", m_bBusy);
    data.PutValue("IsMiniGameRunning", m_bIsMiniGameRunning);
    data.PutValue("WaitPassengerDisembark", m_fWaitPassengerDisembark);
    data.PutValue("ItemCountSize", 7);
    data.PutValue("ItemCount", m_aiItemCount, 7);
    data.PutValue("DefaultItemCount", m_aiDefaultItemCount, 7);
    return true;
}

bool AUnitHelicopterCommon::Deserialise(ASaveData& data)
{
    AUnitHelicopter::Deserialise(data);
    data.GetValue("ShouldReturnToDepot", m_bShouldReturnToDepot);
    data.GetValue("ShouldStayAtDepot", m_bShouldStayAtDepot);
    m_bShouldStayAtDepot = false;
    if (m_pShooterUnit)
    {
        AUnitManager::GetUnitManager()->DestroyUnit(DetachShooterUnit());
    }
    AUnit* shooterUnit = m_pShooterUnit;
    AUnitManager::GetUnitManager()->DeserialiseUnitPtr(data, shooterUnit);
    m_pShooterUnit = static_cast<AVisibleUnit*>(shooterUnit);
    int serviceTarget;
    data.GetValue("ServiceTargetId", serviceTarget);
    m_pServiceTarget = AParkManager::GetParkManager()->GetRangerControllerList()->DeserialiseLinkReference(serviceTarget);
    int state;
    data.GetValue("State", state);
    m_iControlState = state;
    data.GetValue("WaitCooldown", m_fWaitCooldown);
    int version = data.GetClassVersionMajor(m_sClass);
    if (version < 3)
    {
        data.GetValue("MiniGameFuncState", state, state);
    }
    data.GetValue("MaintenanceNeeded", m_bDepotNeedsMaintenance, false);
    if (version < 3)
    {
        m_bBusy = m_iControlState == 10 || m_iControlState == 11 || m_iControlState == 12 || m_iControlState == 24 || m_iControlState == 15 ||
                  m_iControlState == 1 || m_iControlState == 2;
        if (m_iControlState == 13)
        {
            ClearBusyFlag();
            CmdReturnToDepot(true);
            SetBusyFlag();
        }
        m_bIsMiniGameRunning = false;
        m_fWaitPassengerDisembark = -1.0f;
    }
    else
    {
        data.GetValue("IsBusy", m_bBusy);
        data.GetValue("IsMiniGameRunning", m_bIsMiniGameRunning);
        data.GetValue("WaitPassengerDisembark", m_fWaitPassengerDisembark);
    }
    if (version >= 4)
    {
        int itemCountSize = 7;
        data.GetValue("ItemCountSize", itemCountSize);
        data.GetValue("ItemCount", m_aiItemCount, 7);
        data.GetValue("DefaultItemCount", m_aiDefaultItemCount, 7);
    }
    else
    {
        for (int i = 0; i < 7; i++)
        {
            m_aiItemCount[i] = -1;
            m_aiDefaultItemCount[i] = -1;
        }
    }
    return true;
}
