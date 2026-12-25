// AGUISystem: holding the current state's hint on screen, and taking a dialog off the screen.
#include "AGUISystem.h"
#include "ARootStateController.h"
#include "ARootState.h"
#include "TGUIScreen.h"

// Shows the current game state's own hint and keeps it until the hint is unlocked.
void AGUISystem::LockHintMessage()
{
    ARootState& state = g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    UpdateHintMessageText(state.m_oHUDState.m_oHintMessage);
    m_bHintLocked = true;
}

void AGUISystem::RemoveDialog(Toshi::TGUIWidget* dialog)
{
    m_pScreen->ReleaseFocus(dialog);
    m_pScreen->RemoveWidget(dialog);
}
