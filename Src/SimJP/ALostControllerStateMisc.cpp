// ALostControllerState: small functions.
#include "AStateClasses.h"
#include "TInputInterface.h"
#include "AInputHandler.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AParkManager.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "AGameController.h"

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
