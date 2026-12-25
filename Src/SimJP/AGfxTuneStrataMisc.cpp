// AGfxTuneStrata: the commands of the context buttons.
#include "ARegisteredClasses.h"

void AGfxTuneStrata::OnActivate()
{
    AScrollingState::OnActivate();
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4), static_cast<AGUICommands::eSimJPCommandEnum>(0xA0), static_cast<AGUICommands::eSimJPCommandEnum>(0x9F), static_cast<AGUICommands::eSimJPCommandEnum>(0xA1));
    m_uiSelected = 0;
}
