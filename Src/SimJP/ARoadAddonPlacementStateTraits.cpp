// ARoadAddonPlacementState: the traits of the addon.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#include "ARoadAddonPlacementState.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TCString.h"
#include "TNewDelete.h"
#include "TSystem.h"

ARoadAddonPlacementState::~ARoadAddonPlacementState()
{
}

// An addon takes up one square of the road and can be reached from one side
bool ARoadAddonPlacementState::LoadTraits()
{
    if (m_iAddonType == -1 || m_pPlacement->m_oUnitName.IsEmpty())
    {
        return false;
    }
    AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitType(static_cast<const char*>(m_pPlacement->m_oUnitName));
    m_pPlacement->m_iSizeX = 1;
    m_pPlacement->m_iSizeZ = 1;
    m_pPlacement->m_unk48 = true;
    m_pPlacement->m_iNumExits = 1;
    m_pPlacement->m_pExits = new PlacementExit[1];
    m_pPlacement->m_pExits->m_iX = 0;
    m_pPlacement->m_pExits->m_iZ = 0;
    m_pPlacement->m_pExits->m_iDirection = 8;
    m_pPlacement->m_oScreenName = type->m_oScreenName;
    m_pPlacement->m_uiCost = 0;
    type->GetUnitAttribute(m_pPlacement->m_uiCost, "BuildCost", "Traits");
    if (type->GetUnitAttribute(m_oModelName, "Model", "Animations"))
    {
        LoadModel();
        return true;
    }
    return false;
}
