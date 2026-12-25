// AMiniSafariState (SimJP.exe): leaving its sub-states.
#include "AMiniSafariState.h"
#include "AGUISystem.h"

void AMiniSafariState::ClearState_TakePhoto()
{
    AMiniGameState::ClearState_TakePhoto();
    HideAllHUDElements();
}

void AMiniSafariState::ClearState_UserDriveVehicle()
{
    AMiniGameState::ClearState_UserDriveVehicle();
    HideAllHUDElements();
}

void AMiniSafariState::UpdateShootStateContextButtons()
{
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0x46),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(IsScopeZoomedIn() == true ? 0x26 : 0x25));
}
