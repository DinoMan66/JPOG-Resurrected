// AGUISystem: who gets the input first, the dialogs or the state of the game.
#include "AGUISystem.h"
#include "AApplication.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AToolbarHudElement.h"
#include "TGUIScreen.h"
#include "TInputInterface.h"

extern AApplication g_oTheApp;

bool AGUISystem::NotifyInputEvent(Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    if (m_pScreen->GetInputManager() != m_pScreen)
    {
        // a menu is open
        if (m_pScreen->NotifyInputEvent(event))
        {
            return true;
        }
        return ARootStateController::GetRootStateController()->ProcessInput(event, map);
    }
    Toshi::TGUIWidget* window = m_pScreen->GetWidgetUnderPointer()->GetWindow();
    if (window == g_oTheApp.GetRootTask()->GetRootStateController()->GetToolbarHudElement()->f5ae7f0())
    {
        if (m_pScreen->NotifyInputEvent(event) == true)
        {
            return true;
        }
    }
    if (ARootStateController::GetRootStateController()->ProcessInput(event, map))
    {
        return true;
    }
    return m_pScreen->NotifyInputEvent(event);
}
