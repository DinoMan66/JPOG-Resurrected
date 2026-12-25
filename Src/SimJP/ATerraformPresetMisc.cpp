// ATerraformPreset: the commands of the context buttons.
#include "ATerraformPreset.h"

void ATerraformPreset::OnActivate()
{
    AScrollingState::OnActivate();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0x7B));
}
