// ATriggerPlaceState: placing and viewing triggers.
#include "AStateClasses.h"
#include "AAreaTrigger.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ATriggerManager.h"

ATriggerPlaceState::ATriggerPlaceState()
    : m_unk60(true), m_eState(PLACESTATE_VIEW), m_pTriggerManager(0), m_iNumPoints(0), m_pTrigger(0), m_iTriggerIndex(-1),
      m_oCursor(Toshi::TVector2::VEC_ZERO), m_pViewedTrigger(0), m_iViewedIndex(-1), m_bRedraw(true)
{
    for (int i = 0; i < NUM_POINTS; i++)
    {
        m_apDecals[i] = 0;
    }
}

bool ATriggerPlaceState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    bool handled;
    if (m_eState == PLACESTATE_VIEW)
    {
        handled = ProcessCommand_Viewing(command);
    }
    else
    {
        handled = ProcessCommand_Placing(command);
    }
    if (!handled)
    {
        return AGameState::ProcessCommand(command, widget);
    }
    return handled;
}

void ATriggerPlaceState::OnActivate()
{
    AParkManager::GetParkManager()->Pause(true);
    m_pTriggerManager = AParkManager::GetTriggerManager();
    AScrollingState::OnActivate();
    SetState_View();
    SetHUDMessage(m_eState, m_iViewedIndex);
}

void ATriggerPlaceState::OnDeactivate()
{
    AParkManager::GetParkManager()->Pause(false);
    if (m_iTriggerIndex != -1)
    {
        m_pTriggerManager->DeleteTrigger(m_iTriggerIndex);
    }
    for (int i = 0; i <= NUM_POINTS - 1; i++)
    {
        DestroyDecal(i);
    }
}

void ATriggerPlaceState::RenderPlacingTrigger()
{
    if (m_iTriggerIndex == -1 || m_iNumPoints == 0)
    {
        return;
    }
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    for (int i = 0; i < m_iNumPoints; i++)
    {
        Toshi::TVector3 position;
        position = m_aoPoints[i].GetVector3XZ();
        terrain->ClampPositionToTerrain(position);
        terrain->SafeGetHeight(position);
        DestroyDecal(i);
        PlaceDecal(position, i);
    }
}

AAreaTrigger* ATriggerPlaceState::GetNextTrigger()
{
    if (m_iViewedIndex == -1)
    {
        return 0;
    }
    int index = m_iViewedIndex + 1;
    if (m_pTriggerManager->GetTriggerCount() <= index)
    {
        index = 0;
    }
    ATrigger* trigger = m_pTriggerManager->GetTriggerFromIndex(index);
    if (!trigger)
    {
        return m_pViewedTrigger;
    }
    m_iViewedIndex = index;
    m_bRedraw = true;
    return static_cast<AAreaTrigger*>(trigger);
}

AAreaTrigger* ATriggerPlaceState::GetPrevTrigger()
{
    if (m_iViewedIndex == -1)
    {
        return 0;
    }
    int index = m_iViewedIndex - 1;
    if (index < 0)
    {
        index = m_pTriggerManager->GetTriggerCount() - 1;
    }
    ATrigger* trigger = m_pTriggerManager->GetTriggerFromIndex(index);
    if (!trigger)
    {
        return m_pViewedTrigger;
    }
    m_iViewedIndex = index;
    m_bRedraw = true;
    return static_cast<AAreaTrigger*>(trigger);
}

bool ATriggerPlaceState::ProcessCommand_Viewing(AGUICommands::eSimJPCommandEnum command)
{
    bool handled = true;
    switch (command)
    {
    case 0x71:
        SetState_Place();
        m_bRedraw = true;
        break;
    case 0x7E:
        if (m_pViewedTrigger)
        {
            m_pViewedTrigger->SetVisible(!m_pViewedTrigger->IsVisible());
        }
        break;
    case 0x8C:
        if (m_iViewedIndex != -1)
        {
            m_pTriggerManager->DeleteTrigger(m_iViewedIndex);
            m_iViewedIndex--;
            m_pViewedTrigger = static_cast<AAreaTrigger*>(m_pTriggerManager->GetTriggerFromIndex(m_iViewedIndex));
            if (!m_pViewedTrigger)
            {
                m_iViewedIndex = -1;
            }
            m_bRedraw = true;
        }
        break;
    default:
        handled = false;
        break;
    }
    return handled;
}

bool ATriggerPlaceState::ProcessCommand_Placing(AGUICommands::eSimJPCommandEnum command)
{
    bool handled = true;
    switch (command)
    {
    case 0x71:
        m_aoPoints[m_iNumPoints] = m_oCursor;
        m_iNumPoints++;
        m_bRedraw = true;
        break;
    case 0x8C:
        if (m_iNumPoints > 1)
        {
            m_iNumPoints--;
        }
        m_bRedraw = true;
        break;
    case 5:
        SetState_View();
        m_bRedraw = true;
        break;
    default:
        handled = false;
        break;
    }
    return handled;
}
