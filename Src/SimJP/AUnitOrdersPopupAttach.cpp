// AUnitOrdersPopup: the buttons for the orders that a unit has.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AUnit.h"
#include "AUnitOrder.h"
#include "AUnitOrders.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "PPropertyValue.h"

// Orders that are not allowed now keep a disabled button; buttons that are left over disappear
void AUnitOrdersPopup::AttachUnit(Toshi::TManagedPtr<AUnitProxy> unit)
{
    AUnitDialog::AttachUnit(unit);
    Toshi::TGUIWidget* focus = 0;
    Toshi::TNodeList<AUnitOrder>& orders = unit->GetUnit()->GetOrders()->GetOrderList();
    m_iNumOrders = 0;
    for (Toshi::TNodeList<AUnitOrder>::Iterator it = orders.Begin(); it != orders.End(); ++it)
    {
        if (it->GetType() == 0x10)
        {
            m_apButtons[m_iNumOrders]->SetParameter(0, it->GetLabel());
            m_apButtons[m_iNumOrders]->SetVisible(true);
            if (it->is_allowed(unit->GetUnit()))
            {
                m_apButtons[m_iNumOrders]->SetEnabled(true);
                if (!focus)
                {
                    focus = m_apButtons[m_iNumOrders];
                }
            }
            else
            {
                m_apButtons[m_iNumOrders]->SetEnabled(false);
            }
            m_apOrders[m_iNumOrders] = it.Get();
            m_iNumOrders++;
            if (m_iNumOrders >= 8)
            {
                break;
            }
        }
    }
    for (int i = m_iNumOrders; i < 8; i++)
    {
        m_apButtons[i]->SetVisible(false);
    }
    GetGUIDialog()->SetDefaultFocus(focus);
    GetGUIDialog()->Layout(-1, -1);
    GetGUIDialog()->Pack();
}

// The button of an order gives it to the unit
bool AUnitOrdersPopup::OnActionEvent(PGUIButton* sender, Toshi::TGUIActionEvent* event)
{
    for (int i = 0; i < m_iNumOrders; i++)
    {
        if (m_apButtons[i] == sender)
        {
            Toshi::TWString().Format(L"AUnitOrdersPopup::OnActionEvent() - executing <%s>\n", m_apOrders[i]->GetName()->GetString(0)).Print();
            m_apOrders[i]->execute(m_pAttachedUnit->GetUnit());
            break;
        }
    }
    return true;
}
