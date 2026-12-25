// APathLayingState: leaving the state removes the preview.
#include "APathLayingState.h"
#include "AParkManager.h"
#include "APlayerInfo.h"

void APathLayingState::OnDeactivate()
{
    DestroyAllPathDecals();
    AScrollingState::OnDeactivate();
    AParkManager::GetPlayerInfo()->ClearMoneyPreview();
}
