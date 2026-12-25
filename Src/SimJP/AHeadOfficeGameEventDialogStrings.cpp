// AHeadOfficeGameEventDialog: texts.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AMessagePopupState.h"
#include "TSystem.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "ADissolveState.h"
#include "AFeatureInfo.h"
#include "AGUISystem.h"
#include "AHeadOfficeDialogState.h"
#include "AMissionController.h"
#include "AParkManager.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TGUITextureSection.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

bool __stdcall AHeadOfficeGameEventDialog::OnLeaveAction(AHeadOfficeGameEventDialog* dialog, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x140E), static_cast<AGUICommands::eSimJPCommandEnum>(0x13), false, static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    dialog->m_oResponseListener.Connect(&popup->m_oResponseEmitter, dialog, OnLeaveActionResponse, 0);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    return true;
}

AHeadOfficeGameEventDialog::AHeadOfficeGameEventDialog()
    : AFullScreenDialog("AHeadOfficeGameEventDialog"), m_iSoundChannel(-1), m_eEventType(static_cast<EventType>(5)), m_bShouldFadeIn(false),
      m_fFadeAlpha(1.0f)
{
    SetBackgroundPicture("Data/Matlibs/bkg_boardrm.tml");
    m_eHUDComponents = static_cast<AGUIGameHUD::HUDComponents>(0x4008);
}

bool AHeadOfficeGameEventDialog::OnActivate()
{
    bool result = AFullScreenDialog::OnActivate();
    AParkManager::GetParkManager()->Pause(true);
    m_fFadeAlpha = 1.0f;
    g_oTheApp.GetRootTask()->GetFeatureInfo()->SetFeatureAvailable(Toshi::TSystem::GetCStringPool()->Get("AHeadOfficeObjectivesDialog"), false);
    m_oFeatureLock.f53aae0();
    return result;
}

bool AHeadOfficeGameEventDialog::OnDeactivate()
{
    if (m_iSoundChannel != -1)
    {
        ASoundManager::GetInstance()->StopSound(m_iSoundChannel);
        m_iSoundChannel = -1;
    }
    m_oOKListener.Disconnect();
    m_oContinueListener.Disconnect();
    m_oLeaveListener.Disconnect();
    m_oSaveListener.Disconnect();
    g_oTheApp.GetRootTask()->GetFeatureInfo()->SetFeatureAvailable(Toshi::TSystem::GetCStringPool()->Get("AHeadOfficeObjectivesDialog"), true);
    AParkManager::GetParkManager()->Pause(false);
    m_oFeatureLock.f53a960();
    return AFullScreenDialog::OnDeactivate();
}

void AHeadOfficeGameEventDialog::FadeInEvent(EventType type)
{
    AMissionController* missions = g_oTheApp.GetRootTask()->GetMissionController();
    if (missions && missions->IsMissionRunning() == true && missions->IsMissionAction(-1) == true)
    {
        return;
    }
    AHeadOfficeDialogState* state = new AHeadOfficeDialogState("AHeadOfficeGameEventDialog", type);
    AHeadOfficeGameEventDialog* dialog = static_cast<AHeadOfficeGameEventDialog*>(state->GetDialog());
    dialog->m_bShouldFadeIn = true;
    dialog->m_fFadeAlpha = 1.0f;
    ADissolveState* dissolve = new ADissolveState(state, 1.0f, 0.75f, 0.0f);
    ARootStateController::GetRootStateController()->GetCurrentGameState().TransferControl(dissolve);
}

bool AHeadOfficeGameEventDialog::OnLeaveActionResponse(AHeadOfficeGameEventDialog* dialog, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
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

void AHeadOfficeGameEventDialog::SetFace(const Toshi::TCString& name)
{
    Toshi::TGUIStyle* style = GetGUIDialog()->GetStyle();
    if (style && style->GetParameterCount() > 0)
    {
        int parameter = style->FindParameter(Toshi::TSystem::GetCStringPool()->Get("FACE"));
        if (parameter >= 0)
        {
            Toshi::TPCString face = Toshi::TSystem::GetCStringPool()->Get(name);
            Toshi::TGUITextureSection* section = AGUISystem::GetGUISystem()->GetGUIInterface()->FindTextureSection(face);
            PPropertyValue value;
            value.SetTObject(section);
            GetGUIDialog()->SetParameter(parameter, value);
        }
    }
}
