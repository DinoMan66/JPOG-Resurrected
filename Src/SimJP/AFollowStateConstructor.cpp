// AFollowState: the constructor.
#include "AFollowState.h"
#include "AParkManager.h"
#include "AUnitManager.h"
#include "AUnitSelection.h"

AFollowState::AFollowState(Toshi::TManagedPtr<AUnitProxy> unit)
    : m_pSelectedUnit(unit)
{
    AParkManager::GetUnitSelection()->SetSelectedUnit(unit->GetUnit());
}
