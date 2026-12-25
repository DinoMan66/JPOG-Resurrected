// AUnitDinosaur: the orders that ask or open a dialog first, and mustering.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitDinosaur.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ADinoMoveState.h"
#include "ADiseaseManager.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AStateClasses.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Sends the dinosaur to a point. A running muster is only replaced by one of the same or a higher priority.
void AUnitDinosaur::MusterUnit(const Toshi::TVector3& position, const AUnit& unit, EMUSTERPRIORITY priority)
{
    if (AActiveUnit::HasMusterTarget())
    {
        if (priority >= m_eMusterPriority)
        {
            m_oMusterPoint = position;
            m_eMusterPriority = priority;
            if (unit.GetUID() != m_oMusterTarget->GetUnit()->GetUID())
            {
                m_oMusterTarget = unit.m_oProxy;
            }
        }
    }
    else
    {
        m_oMusterPoint = position;
        m_eMusterPriority = priority;
        m_oMusterTarget = unit.m_oProxy;
    }
}

// A dinosaur can be moved when it is dead, asleep or unconscious.
bool AUnitDinosaur::ExecuteOrder_Move()
{
    bool canBeMoved = false;
    ANamedAnimation sleepAnimation("sleep_lp");
    if (IsUnitDead() == true)
    {
        canBeMoved = true;
    }
    else if (GetCurrentDrive() == 8 && m_pAnimatableObject->IsAnimPlaying(sleepAnimation))
    {
        canBeMoved = true;
    }
    else if (GetCurrentDrive() == 4 && m_pAnimatableObject->IsAnimPlaying(sleepAnimation))
    {
        canBeMoved = true;
    }
    else if (IsComatose())
    {
        canBeMoved = true;
    }
    else if (IsEnraged())
    {
        canBeMoved = false;
    }

    if (!canBeMoved)
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x1009), locale->Get(0x2C47), true,
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           false, 60.0f);
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
        return true;
    }
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new ADinoMoveState(this));
    return true;
}

bool AUnitDinosaur::ExecuteOrder_Retire()
{
    if (AParkManager::GetParkManager()->GetRangerControllerList()->IsBadWeather())
    {
        Toshi::TEmitter<AMessagePopupState, AMessagePopupState::ResponseEvent>* emitter;
        AParkManager::GetParkManager()->GetRangerControllerList()->ShowBadWeatherDialog(&emitter);
        m_oBadWeatherRetireListener.Connect(emitter, this, OnBadWeatherMsgBoxHandler_Retire, 0);
    }
    else
    {
        ShowRetireDialog();
    }
    return true;
}

bool AUnitDinosaur::ExecuteOrder_Vaccinate()
{
    if (AUnitManager::GetUnitManager()->GetDiseaseManager()->NumVaccinesFound() == 0)
    {
        // no vaccine yet: offers the research dialog
        AMessagePopupState* popup = new AMessagePopupState(Toshi::TSystem::GetLocale()->Get(0x1015), Toshi::TSystem::GetLocale()->Get(0x1016),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0x61), false,
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0x61), static_cast<AGUICommands::eSimJPCommandEnum>(4),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                           false, 60.0f);
        m_unk2B4.Connect(&popup->m_oResponseEmitter, this, OnVaccinationMsgBoxHandler, 0);
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
    else if (AParkManager::GetParkManager()->GetRangerControllerList()->IsBadWeather())
    {
        Toshi::TEmitter<AMessagePopupState, AMessagePopupState::ResponseEvent>* emitter;
        AParkManager::GetParkManager()->GetRangerControllerList()->ShowBadWeatherDialog(&emitter);
        m_unk2DC.Connect(emitter, this, OnBadWeatherMsgBoxHandler_Vaccinate, 0);
    }
    else
    {
        ShowVaccinationDialog();
    }
    return true;
}
