// ALostControllerState: small functions.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStateClasses.h"
#include "TInputInterface.h"
#include "AInputHandler.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AParkManager.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "AGameController.h"
#include "TSystem.h"
#include "TLString.h"
#include "TGUIWidget.h"

extern AApplication g_oTheApp;

bool ALostControllerState::ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    if (event->GetDoodad() == 0x10006 && event->GetSource()->IsA(Toshi::TInputDeviceController::m_sClass))
    {
        g_oTheApp.GetRootTask()->GetInputSystem()->f667e70(event->GetSource());
        RemoveSelf();
    }
    return true;
}

void ALostControllerState::OnInsertion()
{
    ARootState::OnInsertion();
    GetHUDState() = m_pParent->GetHUDState();
    GetHUDState().SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0));
    if (g_oTheApp.GetRootTask()->GetGameController())
    {
        AParkManager::GetParkManager()->Pause(true);
    }
    AGUISystem::GetGUISystem()->AddDialog(m_pDialog);
    m_pDialog->SetPositionCenter();
    m_pDialog->OrderToFront();
}

void ALostControllerState::OnRemoval()
{
    if (g_oTheApp.GetRootTask()->GetGameController())
    {
        AParkManager::GetParkManager()->Pause(false);
    }
    AGUISystem::GetGUISystem()->RemoveDialog(m_pDialog);
    ARootState::OnRemoval();
}

ALostControllerState::ALostControllerState()
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pDialog = guiSystem->GetSkuDialog("ALostControllerPopup");
    m_pHeading = m_pDialog->FindNamedChild(pool->Get("Heading"));
    m_pMessage = m_pDialog->FindNamedChild(pool->Get("Message"));
    m_pHeading->SetParameter(0, Toshi::TLString());
    m_pMessage->SetParameter(0, locale->Get(0x104F));
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
}
