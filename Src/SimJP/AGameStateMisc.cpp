// AGameState: leaving the state switches the callouts and the info icons off.
#include "AGameState.h"
#include "AParkManager.h"
#include "AUnitIcons.h"
#include "AUnitSelection.h"

void AGameState::OnDeactivate()
{
    AUnitSelection* selection = AParkManager::GetUnitSelection();
    selection->m_bCalloutsEnabled = false;
    selection->m_iNumActiveCallouts = 0;
    AUnitIcons::SetShowInfoMode(false);
    ARootState::OnDeactivate();
}

bool AGameState::ProcessMoreInfo(Toshi::TInputInterface::EventType type)
{
    AUnitSelection* selection = AParkManager::GetUnitSelection();
    switch (type)
    {
    case 0:
        selection->m_bCalloutsEnabled = true;
        selection->m_iNumActiveCallouts = 0;
        AUnitIcons::SetShowInfoMode(true);
        break;
    case 1:
        selection->m_bCalloutsEnabled = false;
        selection->m_iNumActiveCallouts = 0;
        AUnitIcons::SetShowInfoMode(false);
        break;
    }
    return true;
}
