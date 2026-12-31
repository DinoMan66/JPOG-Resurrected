// AFossilMarketDialog: opening, closing and the item that has the focus.
// the TLString destructor is a call in this file
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ALocale.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "TGUIScreen.h"
#include "TGUIWidgetAction.h"
#include "TSystem.h"

extern AApplication g_oTheApp;
extern int g_84f580;        // which hint OnActivate shows next

bool AFossilMarketDialog::OnActivate()
{
    bool activated = AFullScreenDialog::OnActivate();
    int hints[] = { 0x105B };
    Toshi::TLString message = ALocale::FormatTags(Toshi::TSystem::GetLocale()->Get(hints[g_84f580]));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(message, 0.0f);
    g_84f580 = 0;
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    m_pMarketItems->SizeToFit(4, 5);
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    ADNAManager* manager = AParkManager::GetDNAManager();
    m_oMarketUpdateListener.Connect(manager->GetMarketUpdateEmitter(), this, OnMarketUpdate, 0);
    m_oSequencingListener.Connect(manager->GetSequencingCompletedEmitter(), this, OnSequencingCompleted, 0);
    m_oFocusChangeListener.Connect(m_pDialog->GetScreen()->GetFocusChangeEmitter(), this, OnFocusChange, 0);
    m_oItemSelectListener.Connect(m_pMarketItems->GetSelectEmitter(), this, OnItemSelect, 0);
    m_pDialog->SetDefaultFocus(m_pMarketItems);
    RegenerateInventory();
    UpdateInfo(FindDNAItem(m_pDialog->GetScreen()->GetFocusedWidget()));
    AParkEventSystem::GetParkEventSystem()->AddEvent(0x92, false, 0, 0.0f);
    return activated;
}

bool AFossilMarketDialog::OnDeactivate()
{
    m_oFocusChangeListener.Disconnect();
    m_oMarketUpdateListener.Disconnect();
    m_oSequencingListener.Disconnect();
    m_oItemSelectListener.Disconnect();
    m_pMarketItems->RemoveAllItems();
    Toshi::TLString message;
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(message, 0.0f);
    return AFullScreenDialog::OnDeactivate();
}

bool AFossilMarketDialog::OnFocusChange(AFossilMarketDialog* dialog, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    dialog->UpdateInfo(dialog->FindDNAItem(event->m_pWidget));
    if (dialog->m_pItemType->GetParameter(0).GetTLString().Compare(Toshi::TSystem::GetLocale()->Get(0x1000)) == 0)
    {
        dialog->m_pBuyAction->SetEnabled(false);
    }
    else
    {
        dialog->m_pBuyAction->SetEnabled(true);
    }
    AGUISystem::GetGUISystem()->GetInputContext()->UpdateStatusDisplay();
    return true;
}