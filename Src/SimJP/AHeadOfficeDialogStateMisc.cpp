// AHeadOfficeDialogState: small functions.
// The original calls the string destructors of this file out of line
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStateClasses.h"
#include "AHeadOfficePerformanceDialog.h"
#include "ALoadSaveState.h"
#include "AFeatureInfo.h"
#include "AParkManager.h"
#include "ADialogClasses.h"
#include "AHeadOfficeDialogState.h"
#include "AMissionController.h"
#include "AMessagePopupState.h"
#include "ARootStateController.h"
#include "AGUISystem.h"
#include "TSystem.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

void AHeadOfficeDialogState::OnInsertion()
{
    AModalDialogState::OnInsertion();
    AParkManager::SafePause(true);
    SetDialog(&m_pDialog->GetClass());
    if (&m_pDialog->GetClass() == &AHeadOfficeGameEventDialog::m_sClass)
    {
        SetupContextButtons(m_eEventType);
    }
    if (&m_pDialog->GetClass() == &AHeadOfficeGameEventDialog::m_sClass)
    {
        static_cast<AHeadOfficeGameEventDialog*>(m_pDialog)->SetupWinUIButtons();
    }
}

bool __stdcall AHeadOfficeDialogState::OnLeaveActionResponse(AHeadOfficeDialogState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        AMissionController* missions = g_oTheApp.GetRootTask()->GetMissionController();
        if (missions && missions->IsMissionRunning() == true)
        {
            missions->EndCurrentMission();
        }
        ARootState* rootState = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().ReturnToExactState(ARootState::m_sClass);
        rootState->TransferControl(new AFrontEndMainMenuState);
    }
    else
    {
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    }
    return false;
}

void AHeadOfficeDialogState::SetupContextButtons(AHeadOfficeGameEventDialog::EventType type)
{
    AGUISystem::GetGUISystem();
    switch (type)
    {
    case 0:
    case 1:
    case 4:
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        break;
    case 2:
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(0x15), static_cast<AGUICommands::eSimJPCommandEnum>(0x16),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x62), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        break;
    case 3:
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(0x15), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        break;
    }
}

void AHeadOfficeDialogState::LeavePark()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x140E), static_cast<AGUICommands::eSimJPCommandEnum>(0x13), false, static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    m_oLeaveListener.Connect(&popup->m_oResponseEmitter, this, OnLeaveActionResponse, 0);
    TransferControl(popup);
}

bool AHeadOfficeDialogState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    bool handled = true;
    switch (command)
    {
    case 4:
    case 5:
    case 6:
        if (&m_pDialog->GetClass() == &AHeadOfficeGameEventDialog::m_sClass && m_eEventType == 3)
        {
            LeavePark();
        }
        else
        {
            handled = false;
        }
        break;
    case 3:
    case 0x62:
        RemoveSelf();
        break;
    case 0x16:
        g_oTheApp.GetRootTask()->GetRootStateController()->TransferControl(ALoadSaveState::CreateState(0xE));
        break;
    case 0x70:
        SetDialog(&AHeadOfficePerformanceDialog::m_sClass);
        break;
    case 0x6F:
        if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAllowed(Toshi::TSystem::GetCStringPool()->Get("AHeadOfficeObjectivesDialog")) == true)
        {
            SetDialog(&AHeadOfficeObjectivesDialog::m_sClass);
        }
        break;
    case 0x15:
        LeavePark();
        break;
    default:
        handled = false;
        break;
    }
    if (!handled)
    {
        return AModalDialogState::ProcessCommand(command, widget);
    }
    return handled;
}

void AHeadOfficeDialogState::ChangeDialog(int step)
{
    Toshi::TArray<const Toshi::TClass*>::Iterator it = m_apDialogs.FindUnsorted(&m_pDialog->GetClass());
    int count = m_apDialogs.Count();
    SetDialog(m_apDialogs[(it.m_index + step + count) % count]);
}

void AHeadOfficeDialogState::SetDialog(const Toshi::TClass* dialogClass)
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    guiSystem->DeactivateDialog(m_pDialog);
    m_pDialog = guiSystem->GetCachedGameDialog(dialogClass);
    if (&m_pDialog->GetClass() == &AHeadOfficeMainDialog::m_sClass)
    {
        bool hasObjectives = AMissionController::GetInstance()->IsMissionRunning() &&
                             g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAllowed(Toshi::TSystem::GetCStringPool()->Get("AHeadOfficeObjectivesDialog")) == true;
        AGUICommands::eSimJPCommandEnum objectives = static_cast<AGUICommands::eSimJPCommandEnum>(hasObjectives ? 0x6F : 0);
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(6), objectives,
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x70), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_boardrm.tml");
    }
    else if (&m_pDialog->GetClass() == &AHeadOfficePerformanceDialog::m_sClass)
    {
        bool hasObjectives = AMissionController::GetInstance()->IsMissionRunning() &&
                             g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAllowed(Toshi::TSystem::GetCStringPool()->Get("AHeadOfficeObjectivesDialog")) == true;
        AGUICommands::eSimJPCommandEnum objectives = static_cast<AGUICommands::eSimJPCommandEnum>(hasObjectives ? 0x6F : 0);
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), objectives,
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_boardrm.tml");
    }
    else if (&m_pDialog->GetClass() == &AHeadOfficeObjectivesDialog::m_sClass)
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x70), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_boardrm.tml");
    }
    guiSystem->ActivateDialog(m_pDialog, m_pDialog->GetLocation());
}
