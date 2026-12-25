// ASelectState: the state in which the player selects units.
#include "ASelectState.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AParkManager.h"
#include "AUnitOrders.h"
#include "AUnitSelection.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASelectState)

void ASelectState::ClearContextButtonOrder(AGUIGameHUD::ContextButton button)
{
    m_apContextButtonOrders[button] = 0;
}

void ASelectState::TargetNextNearestUnit()
{
}

const AUnitOrder* ASelectState::GetContextButtonOrder(AGUIGameHUD::ContextButton button) const
{
    return m_apContextButtonOrders[button];
}

void ASelectState::OnRemoval()
{
    AFollowState::OnRemoval();
}

ASelectState::~ASelectState()
{
}

void ASelectState::ClearContextButtonOrders()
{
    for (int i = 0; i < 4; i++)
    {
        m_apContextButtonOrders[i] = 0;
    }
}

void ASelectState::OnInsertion()
{
    AFollowState::OnInsertion();
    AGUISystem::GetGUISystem();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x59F4B));
    UpdateSelection();
    ACameraManager::GetCameraManager()->GetActiveCamera()->SetProjectionCentre(0.5f, 0.5f, true);
}

void ASelectState::OnActivate()
{
    AFollowState::OnActivate();
    AParkManager::GetUnitSelection()->SetSelectionColour(static_cast<AUnitSelection::UnitSelectionColour>(2));
    UpdateSelection();
}

void ASelectState::OnDeactivate()
{
    AGUISystem::GetGUISystem()->SetHUDVisible(m_bUnk80);
    AFollowState::OnDeactivate();
}

void ASelectState::SetContextButtonOrder(AGUIGameHUD::ContextButton button, AUnit* unit, AUnitOrder::Type type)
{
    if (unit)
    {
        AUnitOrders* orders = unit->GetOrders();
        const AUnitOrder* order = 0;
        do
        {
            order = orders->FindOrder(type, order);
        } while (order != 0 && !order->is_allowed(unit));
        if (order != 0)
        {
            m_oHUDState.SetContextCommand(button, order->GetLabel());
            m_apContextButtonOrders[button] = order;
            return;
        }
    }
    m_apContextButtonOrders[button] = 0;
}
