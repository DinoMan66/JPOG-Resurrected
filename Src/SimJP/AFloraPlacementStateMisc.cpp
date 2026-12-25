// AFloraPlacementState: the parts of the HUD that this state shows.
#include "AFloraPlacementState.h"
#include "ACamera.h"
#include "ACameraManager.h"

void AFloraPlacementState::OnInsertion()
{
    AGameState::OnInsertion();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5704B));
    ACameraManager::GetCameraManager()->GetActiveCamera()->GotoMaxHeight();
}
