// AUnitHelicopterCommon: the helicopter behaviour shared by the player helicopters.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "AUnitHelicopterCommon.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AUnitInfoState.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ASoundManager.h"
#include "AUnitOrders.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AShootingUnitComponent.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(AUnitHelicopterCommon)

bool AUnitHelicopterCommon::Imp_IsOrderAllowed_JumpToDinoVetDepot()
{
    return false;
}

bool AUnitHelicopterCommon::Imp_IsOrderAllowed_JumpToRangerDepot()
{
    return false;
}

bool AUnitHelicopterCommon::Imp_ExecuteOrder_FlyControlOrder()
{
    return false;
}

// inline: the original repeats it in GetOrders
inline __declspec(dllexport) AUnitOrders* __stdcall AUnitHelicopterCommon::StaticGetOrders()
{
    if (!ms_poUnitOrders) {
        const AUnitOrders* unitOrders = AUnit::StaticGetOrders();
        ms_poUnitOrders = new AUnitOrders(*unitOrders);
        InsertOrders();
    }
    return ms_poUnitOrders;
}

AUnitOrders* AUnitHelicopterCommon::GetOrders()
{
    return StaticGetOrders();
}

AAccessorTable* AUnitHelicopterCommon::StaticGetAccessorTable()
{
    return &g_8b7810;
}

AAccessorTable* AUnitHelicopterCommon::GetAccessorTable()
{
    return &g_8b7810;
}

bool AUnitHelicopterCommon::IsBusy() const
{
    return m_bBusy;
}

void AUnitHelicopterCommon::ClearBusyFlag()
{
    m_bBusy = false;
}

void AUnitHelicopterCommon::SetBusyFlag()
{
    m_bBusy = true;
}

void AUnitHelicopterCommon::PlayVoiceOver(unsigned int sound)
{
    g_oApplication.GetRootTask()->GetSoundSystem()->PlaySound(sound);
}

int AUnitHelicopterCommon::GetDefaultItemCount(ItemType type) const
{
    return m_aiDefaultItemCount[type];
}

void AUnitHelicopterCommon::SetDefaultItemCount(ItemType type, int count)
{
    if (count != m_aiDefaultItemCount[type])
    {
        m_aiItemCount[type] = count;
    }
    m_aiDefaultItemCount[type] = count;
}

int AUnitHelicopterCommon::GetItemCount(ItemType type) const
{
    return m_aiItemCount[type];
}

void AUnitHelicopterCommon::SetItemCount(ItemType type, int count)
{
    m_aiItemCount[type] = count;
}

bool AUnitHelicopterCommon::IsMaintenanceNeeded() const
{
    return m_bDepotNeedsMaintenance;
}

const AServiceTarget* AUnitHelicopterCommon::GetCurrentServiceTarget()
{
    return m_pServiceTarget;
}

void AUnitHelicopterCommon::OrdersBroken()
{
    m_bIsMiniGameRunning = false;
    m_pServiceTarget = 0;
    m_unk110 = false;
    m_iControlState = 0;
}

bool AUnitHelicopterCommon::UserHasControl() const
{
    return m_iControlState == 2;
}

void AUnitHelicopterCommon::SetDepotNeedsMaintenance(bool needed)
{
    m_bDepotNeedsMaintenance = needed;
}

bool AUnitHelicopterCommon::IsMiniGameRefuelingFinished() const
{
    return m_bMiniGameRefuelingFinished;
}

bool AUnitHelicopterCommon::IsMiniGameRefueling() const
{
    return m_bMiniGameRefueling;
}

bool AUnitHelicopterCommon::IsRescuingVisitor()
{
    return false;
}

void AUnitHelicopterCommon::CmdMiniGameDropArtifact(const Toshi::TVector3& point, int artifact)
{
}

void AUnitHelicopterCommon::CmdMiniGameRescueUnit(AUnit* unit)
{
}

void AUnitHelicopterCommon::CmdMiniGameGotoPosition(const Toshi::TVector3& point)
{
}

void AUnitHelicopterCommon::CmdMiniGameGotoUnit(AUnit* unit)
{
}

void AUnitHelicopterCommon::ArrivalNotification()
{
    AUnitHelicopter::ArrivalNotification();
    m_iControlState = 0;
}

void AUnitHelicopterCommon::CmdIslandArrival(float time)
{
    UnclaimTask();
    m_iControlState = 1;
    AUnitHelicopter::CmdIslandArrival(time);
}

bool AUnitHelicopterCommon::IsOrderAllowed_Info()
{
    return true;
}

bool AUnitHelicopterCommon::ExecuteOrder_JumpToDinoVetDepot()
{
    JumpToDepot();
    return true;
}

bool AUnitHelicopterCommon::ExecuteOrder_JumpToRangerDepot()
{
    JumpToDepot();
    return true;
}

bool AUnitHelicopterCommon::IsOrderAllowed_JumpToDinoVetDepot()
{
    return Imp_IsOrderAllowed_JumpToDinoVetDepot();
}

bool AUnitHelicopterCommon::IsOrderAllowed_JumpToRangerDepot()
{
    return Imp_IsOrderAllowed_JumpToRangerDepot();
}

bool AUnitHelicopterCommon::ExecuteOrder_FlyControlOrder()
{
    return Imp_ExecuteOrder_FlyControlOrder();
}

bool AUnitHelicopterCommon::IsOrderAllowed_FlyControlOrder()
{
    return Imp_IsOrderAllowed_FlyControlOrder();
}

void AUnitHelicopterCommon::NotifyMiniGameFinished()
{
    ClearTask();
    m_bIsMiniGameRunning = false;
}

// Only an empty task is handled here: the helicopter goes home.
bool AUnitHelicopterCommon::AssignTask(const AServiceTarget* task)
{
    if (task == 0)
    {
        CmdReturnToDepot(true);
    }
    return false;
}

AVisibleUnit* AUnitHelicopterCommon::DetachShooterUnit()
{
    AVisibleUnit* shooter = m_pShooterUnit;
    if (shooter != 0)
    {
        shooter->SetHashing(true);
        shooter->GetAnimatableObject()->DetachFromUnit(0);
    }
    m_pShooterUnit = 0;
    return shooter;
}

AShootingUnitComponent* AUnitHelicopterCommon::GetShooterComponent()
{
    AShootingUnitComponent* component = 0;
    if (m_pShooterUnit != 0)
    {
        component = static_cast<AShootingUnitComponent*>(m_pShooterUnit->GetComponent(AShootingUnitComponent::m_sClass));
    }
    return component;
}

void AUnitHelicopterCommon::PostDeserialiseLink()
{
    AVisibleUnit::PostDeserialiseLink();
    AUnitManager* manager = AUnitManager::GetUnitManager();
    AUnit* shooter = m_pShooterUnit;
    manager->PostDeserialiseLinkUnitPtr(shooter);
    if (shooter)
    {
        m_pShooterUnit = static_cast<AVisibleUnit*>(shooter);
    }
    else
    {
        m_pShooterUnit = 0;
    }
}

// Shows this unit's information over the current game state
bool AUnitHelicopterCommon::ExecuteOrder_Info()
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new AUnitInfoState(m_oProxy));
    return true;
}
