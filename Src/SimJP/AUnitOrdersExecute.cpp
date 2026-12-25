// AUnit: the orders that open a dialog or a menu about the unit.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnit.h"
#include "ADialogClasses.h"
#include "AMissionController.h"
#include "ARootStateController.h"
#include "AUnitInfoState.h"
#include "AUnitOrders.h"
#include "AUnitOrdersState.h"

extern AApplication g_oTheApp;

bool AUnit::ExecuteOrder_Maintenance()
{
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AUnitInfoState::m_sClass))
    {
        AUnitDialog* dialog = static_cast<AUnitInfoState&>(state).m_pActiveDialog;
        if (dialog != 0 && dialog->IsA(AUnitBuildingDialog::m_sClass))
        {
            static_cast<AUnitBuildingDialog*>(dialog)->ShowMaintenancePopup(false);
        }
    }
    return true;
}

// Dinosaurs always have orders, except on Site B; other units need an order that is allowed now (type 0x10: the orders menu).
bool AUnit::IsOrderAllowed_Orders()
{
    if (IsDinosaur() == true)
    {
        return IsUnitDead() != true && AMissionController::GetInstance()->IsMissionSiteB(-1) != true;
    }
    const AUnitOrder* order = GetOrders()->FindOrder(static_cast<AUnitOrder::Type>(0x10), 0);
    while (order != 0)
    {
        if (order->is_allowed(this))
        {
            return true;
        }
        order = GetOrders()->FindOrder(static_cast<AUnitOrder::Type>(0x10), order);
    }
    return false;
}

bool AUnit::ExecuteOrder_Orders()
{
    Toshi::TManagedPtr<AUnitProxy> unit;
    AUnitManager::GetUnitManager()->UnitRetrieveByUID(m_uiUID, unit);
    ARootState* state = &ARootStateController::GetRootStateController()->GetCurrentGameState();
    if (state->IsA(AUnitInfoState::m_sClass))
    {
        state = state->GetParent();
    }
    if (IsDinosaur() != true)
    {
        const AUnitOrder* order = GetOrders()->FindOrder(static_cast<AUnitOrder::Type>(0x10), 0);
        while (order != 0 && !order->is_allowed(this))
        {
            order = GetOrders()->FindOrder(static_cast<AUnitOrder::Type>(0x10), order);
        }
        if (order == 0)
        {
            Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
            state->TransferControl(new AMessagePopupState(locale->Get(0x1009), locale->Get(0x2C46), true,
                                                          static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                          static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                          false, 60.0f));
            return true;
        }
    }
    state->TransferControl(new AUnitOrdersState(unit, static_cast<AUnitOrder::Type>(0x10)));
    return true;
}

bool AUnit::ExecuteOrder_Info()
{
    Toshi::TManagedPtr<AUnitProxy> unit;
    AUnitManager::GetUnitManager()->UnitRetrieveByUID(m_uiUID, unit);
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    state.TransferControl(new AUnitInfoState(unit));
    return true;
}
