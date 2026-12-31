// AUnitOrdersPopup: construction. In a file of its own: the original calls the base constructor out of line.
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TSystem.h"

// Eight buttons below each other; moving up from the first one leads to the last
AUnitOrdersPopup::AUnitOrdersPopup()
    : AUnitDialog("AUnitOrdersPopup", static_cast<AGUISystem::DialogLocation>(3))
{
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TGUIWidget* bucket = m_pDialog->FindNamedChild(pool->Get("ButtonBucket"));
    Toshi::TGUIStyle* style = gui->FindStyleInstance(pool->Get("tActionButton"));
    bucket->DeleteAllWidgets();
    m_iNumOrders = 0;
    for (int i = 0; i < 8; i++)
    {
        m_apButtons[i] = static_cast<PGUIButton*>(style->GetWidgetInfo()->GetTClass()->CreateObject());
        m_apButtons[i]->SetStyle(style);
        m_apButtons[i]->SetSizeMode(static_cast<Toshi::TGUIWidget::SizeMode>(2), static_cast<Toshi::TGUIWidget::SizeMode>(2));
        bucket->AddWidget(m_apButtons[i], false);
        m_aoActionListeners[i].Connect(&m_apButtons[i]->m_oActionEmitter, this, OnActionEvent, 0);
    }
    for (int j = 0; j < 8; j++)
    {
        m_pDialog->SetFocusNeighbour(m_apButtons[j], static_cast<Toshi::TGUIWindow::NeighbourDirection>(0), m_apButtons[(j + 7) % 8]);
        m_pDialog->SetFocusNeighbour(m_apButtons[j], static_cast<Toshi::TGUIWindow::NeighbourDirection>(2), m_apButtons[(j + 1) % 8]);
    }
    m_pDialog->SetDefaultFocus(m_apButtons[0]);
}
