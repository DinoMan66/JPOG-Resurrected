// AUnitOrdersState: becoming active; apart from UpdateMenu, which the original calls out of line.
#include "AUnitOrdersState.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AUnit.h"

void AUnitOrdersState::OnActivate()
{
    if (!m_pUnit->GetUnit())
    {
        RemoveSelf();
        return;
    }
    UpdateMenu();
    AMenuState::OnActivate();
    ACameraManager::GetCameraManager()->GetActiveCamera()->SetProjectionCentre(0.25f, 0.5f, true);
}
