// ABuildingCamState: small functions.
#include "AStateClasses.h"

bool ABuildingCamState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (command == 0x28)
    {
        if (m_iNumCameras > 1)
        {
            m_iCamera = (m_iCamera + 1) % m_iNumCameras;
            SetScopeCameraAttachPoint(GetOwner(), GenerateLocatorName(), false);
            SetScopeZoomLevel(0.0f, false, false);
        }
        return true;
    }
    return AMiniGameState::ProcessCommand(command, widget);
}

void ABuildingCamState::UpdateContextButtons()
{
    if (m_iNumCameras > 1)
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(6), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0x28), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    }
    else
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(6), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    }
}
