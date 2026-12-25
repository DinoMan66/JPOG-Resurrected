// AUnitOrdersState: the parts of the HUD that this state shows.
#include "AUnitOrdersState.h"
#include "AGUISystem.h"

void AUnitOrdersState::OnInsertion()
{
    AMenuState::OnInsertion();
    AGUISystem::GetGUISystem();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x414A));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0xB), static_cast<AGUICommands::eSimJPCommandEnum>(0));
}
