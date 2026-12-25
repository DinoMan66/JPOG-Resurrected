// APathLayingState: the state of laying a path.
#include "APathLayingState.h"
#include "TNewDelete.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARoadNetwork.h"
#include "TSystem.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(APathLayingState)

void APathLayingState::ResetAddPos()
{
    m_pAddPos = m_oDecals.Head();
}

void APathLayingState::Render()
{
    ARootState::Render();
}

bool APathLayingState::ProcessInput(Toshi::TInputInterface::InputEvent const* event, AInputMap* map)
{
    return AScrollingState::ProcessInput(event, map);
}

// Path laying looks down on the park from the highest camera position.
void APathLayingState::OnInsertion()
{
    AGameState::OnInsertion();
    ACameraManager::GetCameraManager()->GetActiveCamera()->GotoMaxHeight();
}
