// AFloraPlacementState: the state in which the player plants trees.
#include "AFloraPlacementState.h"
#include "TNewDelete.h"

extern bool g_84e550;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFloraPlacementState)

void AFloraPlacementState::ResetPlacedFlag()
{
    g_84e550 = false;
}

bool __stdcall AFloraPlacementState::TreesPlaced()
{
    return g_84e550;
}

void AFloraPlacementState::OnRemoval()
{
    AGameState::OnRemoval();
}

void AFloraPlacementState::UpdateContextButtons()
{
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4), static_cast<AGUICommands::eSimJPCommandEnum>(0x91), static_cast<AGUICommands::eSimJPCommandEnum>(sm_bPaleo ? 0x8E : 0x8F), static_cast<AGUICommands::eSimJPCommandEnum>(0x7B));
    if (sm_bPaleo)
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(2), static_cast<AGUICommands::eSimJPCommandEnum>(0x8E), m_strUnkDC);
    }
    else
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(2), static_cast<AGUICommands::eSimJPCommandEnum>(0x8F), m_strUnkD8);
    }
}

bool AFloraPlacementState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x2B: // closes the planting state
        RemoveSelf();
        return true;
    }
    return AGameState::ProcessCommand(command, widget);
}
