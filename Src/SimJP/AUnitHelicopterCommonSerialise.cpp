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
