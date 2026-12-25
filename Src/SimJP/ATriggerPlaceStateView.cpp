// ATriggerPlaceState: looking at the triggers that exist.
#include "AStateClasses.h"
#include "AAreaTrigger.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AParkManager.h"
#include "ASimJPTerrain.h"
#include "ATriggerManager.h"

extern AApplication g_oTheApp;

bool ATriggerPlaceState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    bool handled = true;
    bool moved = false;
    if (m_eState == PLACESTATE_VIEW)
    {
        if (event->GetEventType() == 0 || event->GetEventType() == 2)
        {
            if (event->GetDoodad() == 0x1000F)
            {
                m_pViewedTrigger = GetNextTrigger();
                SetHUDMessage(m_eState, m_iViewedIndex);
                moved = true;
            }
            else if (event->GetDoodad() == 0x1000D)
            {
                m_pViewedTrigger = GetPrevTrigger();
                SetHUDMessage(m_eState, m_iViewedIndex);
                moved = true;
            }
            else
            {
                handled = false;
            }
        }
        else
        {
            handled = false;
        }
    }
    else
    {
        handled = false;
    }
    if (moved)
    {
        Toshi::TVector3 position = m_pViewedTrigger->GetTriggerPosition(0).GetVector3XZ();
        g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera()->SetFocalPoint(position, true);
    }
    if (!handled)
    {
        return AScrollingState::ProcessInput(event, inputMap);
    }
    return handled;
}

void ATriggerPlaceState::RenderViewedTrigger()
{
    if (m_iViewedIndex == -1)
    {
        return;
    }
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    Toshi::TVector3 position;
    for (int i = 0; i < 4; i++)
    {
        position = m_pViewedTrigger->GetTriggerPosition(i).GetVector3XZ();
        terrain->ClampPositionToTerrain(position);
        terrain->SafeGetHeight(position);
        DestroyDecal(i);
        PlaceDecal(position, i);
    }
    position = m_pViewedTrigger->GetTargetPos().GetVector3XZ();
    terrain->ClampPositionToTerrain(position);
    terrain->SafeGetHeight(position);
    DestroyDecal(4);
    PlaceDecal(position, 4);
}

void ATriggerPlaceState::SetState_View()
{
    m_eState = PLACESTATE_VIEW;
    if (m_iNumPoints < 3 && m_iTriggerIndex != -1)
    {
        m_pTriggerManager->DeleteTrigger(m_iTriggerIndex);
        m_iTriggerIndex = -1;
        m_pViewedTrigger = static_cast<AAreaTrigger*>(m_pTriggerManager->GetTriggerFromIndex(m_iViewedIndex));
        if (!m_pViewedTrigger)
        {
            m_iViewedIndex = -1;
        }
    }
    else if (m_iTriggerIndex != -1)
    {
        m_pViewedTrigger = m_pTrigger;
        m_iViewedIndex = m_iTriggerIndex;
    }
    else
    {
        m_pViewedTrigger = static_cast<AAreaTrigger*>(m_pTriggerManager->GetTriggerFromIndex(0));
        if (m_pViewedTrigger)
        {
            m_iViewedIndex = 0;
        }
        else
        {
            m_iViewedIndex = -1;
        }
    }
    m_pTrigger = 0;
    m_iTriggerIndex = -1;
    m_bRedraw = true;
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8C), static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(m_pViewedTrigger ? 0x7E : 0));
    SetHUDMessage(m_eState, m_iViewedIndex);
}
