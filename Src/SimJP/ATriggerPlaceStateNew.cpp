// ATriggerPlaceState: starting a new trigger.
#include "AStateClasses.h"
#include "AMusterTrigger.h"
#include "AAreaTrigger.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ATriggerManager.h"
#include "TNewDelete.h"

void ATriggerPlaceState::SetState_Place()
{
    m_eState = PLACESTATE_PLACE;
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8C),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0x71));
    m_iNumPoints = 0;
    m_iTriggerIndex = m_pTriggerManager->AddTrigger(new AMusterTrigger);
    m_pTrigger = static_cast<AAreaTrigger*>(m_pTriggerManager->GetTriggerFromIndex(m_iTriggerIndex));
    m_bRedraw = true;
    SetHUDMessage(m_eState, m_iTriggerIndex);
}

void ATriggerPlaceState::DestroyDecal(const int& index)
{
    if (m_apDecals[index])
    {
        AParkManager::GetTerrain()->DestroyDecal(m_apDecals[index]);
    }
}
