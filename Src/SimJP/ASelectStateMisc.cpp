// ASelectState: small functions.
#include "ASelectState.h"
#include "AUnitOrder.h"

void ASelectState::UpdateSelection()
{
    if (m_pSelectedUnit.IsValid() && m_pSelectedUnit->GetUnit())
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        ClearContextButtonOrders();
        AUnit* unit = m_pSelectedUnit->GetUnit();
        if (unit)
        {
            SetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(2), unit, static_cast<AUnitOrder::Type>(0x20));
            SetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(3), unit, static_cast<AUnitOrder::Type>(0x22));
            SetContextButtonOrder(static_cast<AGUIGameHUD::ContextButton>(1), unit, static_cast<AUnitOrder::Type>(0x23));
        }
    }
}
