// ADNAInventoryDialog: the destructor and showing the dialog.
// the TLString destructor is a call in this file
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ADNAManager.h"
#include "ALocale.h"
#include "AApplication.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "TGUIScreen.h"
#include "TGUIWidget.h"
#include "TGUIWidgetAction.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;
extern int g_84f540;        // which hint OnActivate shows next

ADNAInventoryDialog::~ADNAInventoryDialog()
{
    m_oItemChangeListener.Disconnect();
    m_pStoredItems->DeleteItemList();
    m_pStoredItems->RemoveAllItems();
    for (int i = 0; i < NUM_QUEUE_ITEMS; i++)
    {
        while (!m_ppQueueIcons[i]->GetActionList().IsEmpty())
        {
            Toshi::TGUIWidgetAction* action = m_ppQueueIcons[i]->GetActionList().Head();
            action->Remove();
            delete action;
        }
    }
    if (m_pStoredItems->GetBlankItem())
    {
        delete m_pStoredItems->GetBlankItem();
        m_pStoredItems->SetBlankItem(0);
    }
    m_pUnkBC->Remove();
    delete m_pUnkBC;
    m_pUnkC0->Remove();
    delete m_pUnkC0;
    m_pUnkC4->Remove();
    delete m_pUnkC4;
    delete[] m_ppQueueIcons;
    m_ppQueueIcons = 0;
    m_pUnk9C->SetParameter(0, Toshi::TLString());
    m_pUnkAC->SetParameter(0, Toshi::TLString());
    m_pUnkA8->SetParameter(0, Toshi::TLString());
    m_pCurrentItemName->SetParameter(0, Toshi::TLString());
    m_pUnk80->SetParameter(0, Toshi::TLString());
    m_pUnk88->SetParameter(0, Toshi::TLString());
    m_pUnk8C->SetParameter(0, Toshi::TLString());
    m_pUnk90->SetParameter(0, Toshi::TLString());
    m_pUnk94->SetParameter(0, Toshi::TLString());
    m_pItemType->SetParameter(0, Toshi::TLString());
    m_pUnk9C->SetParameter(0, Toshi::TLString());
}

bool ADNAInventoryDialog::OnActivate()
{
    bool activated = AFullScreenDialog::OnActivate();
    int hints[] = { 0x105A };
    Toshi::TLString message = ALocale::FormatTags(Toshi::TSystem::GetLocale()->Get(hints[g_84f540]));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(message, 0.0f);
    g_84f540 = 0;
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    m_pStoredItems->SizeToFit(3, 5);
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    ADNAManager* manager = AParkManager::GetDNAManager();
    m_oAcquisitionListener.Connect(manager->GetAcquisitionEmitter(), this, OnNewAcqusitions, 0);
    m_oSequencingListener.Connect(manager->GetSequencingCompletedEmitter(), this, OnSequencingCompleted, 0);
    m_oFocusChangeListener.Connect(m_pDialog->GetScreen()->GetFocusChangeEmitter(), this, OnFocusChange, 0);
    m_oRolloverListener.Connect(m_pDialog->GetScreen()->GetRolloverEmitter(), this, OnRollover, 0);
    m_oItemSelectListener.Connect(m_pStoredItems->GetSelectEmitter(), this, OnItemSelect, 0);
    m_oQueueListeners.Connect(&m_pCurrentItemIcon->m_oInputEmitter);
    for (int i = 0; i < NUM_QUEUE_ITEMS; i++)
    {
        m_oQueueListeners.Connect(&m_ppQueueIcons[i]->m_oInputEmitter);
    }
    UpdateAll();
    AParkEventSystem::GetParkEventSystem()->AddEvent(0x90, false, 0, 0.0f);
    return activated;
}
