// AUnitInfoState: closes its dialog when it is removed.
#include "AUnitInfoState.h"
#include "AGUISystem.h"
#include "AUnitDialog.h"

bool AUnitInfoState::OnUpdate(float deltaTime)
{
    return ASelectState::OnUpdate(deltaTime);
}

void AUnitInfoState::OnRemoval()
{
    if (m_pActiveDialog)
    {
        AGUISystem::GetGUISystem()->DeactivateDialog(m_pActiveDialog);
    }
    ASelectState::OnRemoval();
}
