// AUnitHelicopterCommon: the task of the helicopter and what the player may order.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitOrders.h"
#include "TLString.h"
#include "TSystem.h"
#include "AUnitHelicopterCommon.h"
#include "AActualStaffController.h"
#include "AActualStaffControllerList.h"
#include "AAnimatableObject.h"
#include "AHelicopterSteer.h"
#include "ASteer.h"
#include "TMath.h"
#include "ALocatorSet.h"
#include "AParkManager.h"
#include "AShootingUnitComponent.h"
#include "AServiceTarget.h"
#include "AUnitBuilding.h"
#include "AUnitManager.h"

extern int g_8c5708;

extern int g_8c570c;

extern float g_8c51ec;

AUnitHelicopterCommon::AUnitHelicopterCommon()
    : m_oMiniGameEmitter(this), m_unk110(false), m_bShouldStayAtDepot(false), m_pServiceTarget(0), m_pShooterUnit(0), m_iControlState(0),
      m_fWaitCooldown(-1.0f), m_bIsMiniGameRunning(false), m_bBusy(false), m_bShouldReturnToDepot(false), m_unk162(false),
      m_bDepotNeedsMaintenance(false), m_fWaitPassengerDisembark(-1.0f), m_bMiniGameRefueling(false), m_bMiniGameRefuelingFinished(false)
{
    for (int i = 0; i < 7; i++)
    {
        m_aiItemCount[i] = -1;
        m_aiDefaultItemCount[i] = -1;
    }
    SetDefaultItemCount(static_cast<ItemType>(5), g_8c5708);
    SetDefaultItemCount(static_cast<ItemType>(6), g_8c570c);
    SetItemCount(static_cast<ItemType>(5), g_8c5708);
    SetItemCount(static_cast<ItemType>(6), g_8c570c);
}

bool AUnitHelicopterCommon::IsIdle() const
{
    return !IsBusy() && !m_unk110 && !IsFuelUsedUp() && !IsMaintenanceNeeded() && !m_bShouldStayAtDepot && !m_unk162
        && (m_iControlState == 0 || m_iControlState == 4 || m_iControlState == 5 || m_iControlState == 0x1C);
}

bool AUnitHelicopterCommon::CmdRequestUserControl()
{
    if (m_unk110)
    {
        return true;
    }
    if (!Imp_IsOrderAllowed_FlyControlOrder())
    {
        return false;
    }
    UnclaimTask();
    CmdUserControlled();
    m_iControlState = 2;
    m_unk110 = true;
    SetBusyFlag();
    return true;
}

void AUnitHelicopterCommon::CmdMiniGameLand(const AUnitBuilding& building)
{
    AUnitBuilding* depot = static_cast<AUnitBuilding*>(GetDepot());
    if (depot)
    {
        UnclaimTask();
        CmdLand(*depot);
        m_iControlState = 0x1A;
        m_bIsMiniGameRunning = true;
    }
}

void AUnitHelicopterCommon::SetInCopterView(bool inView)
{
    AUnitHelicopter::SetInCopterView(inView);
    if (inView)
    {
        if (m_pShooterUnit)
        {
            GetShooterComponent()->m_bDoUpdate = false;
            m_pShooterUnit->SetVisible(false);
        }
    }
    else if (m_pShooterUnit)
    {
        GetShooterComponent()->m_bDoUpdate = true;
        m_pShooterUnit->SetVisible(true);
    }
}

void AUnitHelicopterCommon::SetUpgradeEnable(int upgrade, bool enable)
{
    if (upgrade == ARangerControllerList::UPGRADE_HEAVY_DUTY_BATTERY)
    {
        m_fFuelTankSize = m_fDefaultFuelTankSize;
        if (enable)
        {
            m_fFuelTankSize = m_fDefaultFuelTankSize * g_8c51ec;
        }
    }
    else if (upgrade == ARangerControllerList::UPGRADE_GYRO_STABILISER)
    {
        UpdateWeatherFeatures();
    }
}

void AUnitHelicopterCommon::OnDestroy()
{
    if (m_pShooterUnit)
    {
        AUnitManager::GetUnitManager()->DestroyUnit(DetachShooterUnit());
    }
    ClearBusyFlag();
    UnclaimTask();
    AUnitHelicopter::OnDestroy();
}

void AUnitHelicopterCommon::Imp_UpdateControl(float deltaTime)
{
    AUnitHelicopter::Imp_UpdateControl(deltaTime);
    // The shooter rides at the side door, facing out.
    if (m_pShooterUnit)
    {
        Toshi::TVector3 position;
        m_pSteer->GetPosition(position);
        Toshi::TVector3 facing;
        m_pSteer->GetFacingDir(facing);
        facing.RotateY(Toshi::TMath::HALF_PI);
        m_pShooterUnit->GetSteerPointer()->SetPosition(position);
        m_pShooterUnit->GetSteerPointer()->SetFacingDir(facing);
        m_pShooterUnit->RefreshCollisionGeom();
    }
    m_bMiniGameRefueling = false;
    m_bMiniGameRefuelingFinished = false;
    if (!IsBusy())
    {
        if (IsFuelUsedUp())
        {
            CmdReturnToDepot(true);
            SetBusyFlag();
        }
        else if (m_unk162)
        {
            CmdReturnToDepot(true);
            SetBusyFlag();
            AWeatherManager::WEATHERTYPE weather = AParkManager::GetWeatherManager()->GetCurrentWeather();
            if (weather != sm_eLastWeatherSoundPlayed && static_cast<AHelicopterSteer*>(m_pSteer)->IsFlying())
            {
                PlayVoiceOver(0x263);
                sm_eLastWeatherSoundPlayed = weather;
            }
        }
    }
    switch (m_iControlState)
    {
    case 0:
        ClearBusyFlag();
        if (IsFuelUsedUp())
        {
            CmdReturnToDepot(true);
            SetBusyFlag();
        }
        else
        {
            GetNextOrders();
        }
        break;
    case 2:
        if (IsFuelUsedUp() || m_unk162)
        {
            ThrowMiniGameEvent(static_cast<MiniGameFuncState>(4));
            CmdRemoveUserControl();
        }
        break;
    case 4:
        if (m_pSteer->HasArrived())
        {
            m_iControlState = 5;
        }
        else if (!IsBusy())
        {
            GetNextOrders();
        }
        break;
    case 5:
        if (DoAtDepotStuff(deltaTime))
        {
            TaskCompleted();
            m_iControlState = 0x1C;
        }
        break;
    case 0x1A:
        if (m_pSteer->HasArrived())
        {
            m_iControlState = 0x1B;
        }
        break;
    case 0x1B:
    {
        bool done = DoAtDepotStuff(deltaTime);
        m_bMiniGameRefueling = !done;
        m_bMiniGameRefuelingFinished = !m_bMiniGameRefueling;
        break;
    }
    case 0x1C:
        ClearBusyFlag();
        GetNextOrders();
        break;
    // nothing to do in the other states
    case 1:
    case 3:
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        break;
    }
}

bool AUnitHelicopterCommon::Imp_IsOrderAllowed_FlyControlOrder() const
{
    if (!m_unk110 && IsBusy())
    {
        return false;
    }
    if (IsFuelUsedUp())
    {
        return false;
    }
    if ((m_iControlState == 5 || m_iControlState == 0x1C) && m_bDepotNeedsMaintenance)
    {
        return false;
    }
    return !m_bShouldStayAtDepot && !m_unk162;
}

bool AUnitHelicopterCommon::GetNextOrders()
{
    if (!m_bShouldReturnToDepot && !m_unk162 && !m_bDepotNeedsMaintenance)
    {
        if (m_bShouldStayAtDepot)
        {
            return false;
        }
        AActualStaffController* controller = static_cast<AActualStaffController*>(static_cast<AVisibleUnit*>(GetDepot())->GetComponent(AActualStaffController::m_sClass));
        return controller->StaffRequestTask(*this);
    }
    m_bShouldReturnToDepot = false;
    AssignTask(0);
    return false;
}

void AUnitHelicopterCommon::UnclaimTask()
{
    if (m_pServiceTarget)
    {
        m_pServiceTarget->Unclaim();
        m_pServiceTarget = 0;
    }
    ClearBusyFlag();
    m_iControlState = 0;
    if (m_bIsMiniGameRunning)
    {
        m_bIsMiniGameRunning = false;
        ThrowMiniGameEvent(static_cast<MiniGameFuncState>(2));
    }
}

void AUnitHelicopterCommon::TaskCompleted()
{
    if (m_pServiceTarget)
    {
        AParkManager::GetParkManager()->GetRangerControllerList()->RemoveServiceTarget(m_pServiceTarget);
        m_pServiceTarget = 0;
    }
    ClearBusyFlag();
    m_iControlState = 0;
    if (m_bIsMiniGameRunning)
    {
        m_bIsMiniGameRunning = false;
        ThrowMiniGameEvent(static_cast<MiniGameFuncState>(1));
    }
}

void AUnitHelicopterCommon::TaskInvalid()
{
    if (m_pServiceTarget)
    {
        AParkManager::GetParkManager()->GetRangerControllerList()->RemoveServiceTarget(m_pServiceTarget);
        m_pServiceTarget = 0;
    }
    ClearBusyFlag();
    m_iControlState = 0;
    if (m_bIsMiniGameRunning)
    {
        m_bIsMiniGameRunning = false;
        ThrowMiniGameEvent(static_cast<MiniGameFuncState>(2));
    }
}

bool AUnitHelicopterCommon::OnWeatherChanged(AWeatherManager* weather, AWeatherManager::AWeatherChangedEvent* event)
{
    AUnitHelicopter::OnWeatherChanged(weather, event);
    switch (event->m_eWeather)
    {
    case 3:
        m_unk162 = true;
        break;
    case 2:
        if (!AParkManager::GetParkManager()->GetRangerControllerList()->HaveUpgrade(ARangerControllerList::UPGRADE_GYRO_STABILISER))
        {
            m_unk162 = true;
        }
        else
        {
            m_unk162 = false;
            GetSteer().SetSpeedModifier(1.0f);
        }
        break;
    case 1:
        if (event->m_eWeather != sm_eLastWeatherSoundPlayed && static_cast<AHelicopterSteer&>(GetSteer()).IsFlying())
        {
            PlayVoiceOver(0x262);
            sm_eLastWeatherSoundPlayed = event->m_eWeather;
        }
        if (AParkManager::GetParkManager()->GetRangerControllerList()->HaveUpgrade(ARangerControllerList::UPGRADE_GYRO_STABILISER))
        {
            GetSteer().SetSpeedModifier(1.0f);
        }
        m_unk162 = false;
        break;
    default:
        sm_eLastWeatherSoundPlayed = event->m_eWeather;
        m_unk162 = false;
        break;
    }
    return true;
}

void AUnitHelicopterCommon::AttachShooterUnit(AVisibleUnit* shooter, const Toshi::TCString& locatorName)
{
    if (shooter)
    {
        if (m_pShooterUnit)
        {
            DetachShooterUnit()->UnitExitPark();
        }
        m_pShooterUnit = shooter;
        shooter->SetHashing(false);
        m_pShooterUnit->GetComponent(AShootingUnitComponent::m_sClass);
        AAnimatableObject* object = m_pShooterUnit->GetAnimatableObject();
        ALocator* seat = GetAnimatableObject()->GetLocatorSet()->GetLocator(locatorName);
        ALocator* pelvis = object->GetLocatorSet()->GetLocator(sm_coShooterPelvisLocatorName);
        object->AttachToUnit(GetAnimatableObject(), seat, pelvis);
    }
}

void __stdcall AUnitHelicopterCommon::InsertOrders()
{
    ADD_UNIT_ORDER(AUnitHelicopterCommon, FlyControlOrder, 0x22, 11289)
    ADD_UNIT_ORDER(AUnitHelicopterCommon, Info, 0x20, 11268)
    ADD_UNIT_ORDER(AUnitHelicopterCommon, JumpToRangerDepot, 0x23, 11293)
}
