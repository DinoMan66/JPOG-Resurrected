// ADNAInventoryDialog: construction (the stored items, the sequencing queue and the named fields of the page).
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "TGUIInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"

ADNAInventoryDialog::ADNAInventoryDialog()
    : AFullScreenDialog("ADNAInventoryDialog"),
      m_iSelectedUID(-1),
      m_unkC8(false),
      m_oQueueListeners(this, OnQueueItemInput)
{
    SetBackgroundPicture("Data/Matlibs/bkg_labback.tml");
    // The GUI interface and the locale are fetched here and not used.
    AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();

    m_pStoredItems = static_cast<PGUIListBox*>(m_pDialog->FindNamedChild(pool->Get("ItemList")));
    m_oItemChangeListener.Connect(m_pStoredItems->GetItemChangeEmitter(), this, OnItemChange, 0);
    m_pStoredItems->SetHoverSelectMode(true);
    m_pUnkC4 = AGUIInputContext::AddWidgetAction(m_pStoredItems, 0x1000A, static_cast<AGUICommands::eSimJPCommandEnum>(0x3D));
    m_pUnkBC = AGUIInputContext::AddWidgetAction(m_pStoredItems, 0x1000C, static_cast<AGUICommands::eSimJPCommandEnum>(0x64));
    m_pUnkC0 = AGUIInputContext::AddWidgetAction(m_pStoredItems, 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(0x66));

    m_unk6C = m_pDialog->FindNamedChild("ItemListEmpty");
    m_pCurrentItemIcon = m_pDialog->FindNamedChild("CurrentIcon");
    m_pCurrentItemName = m_pDialog->FindNamedChild("CurrentName");
    m_pCurrentItemProgress = m_pDialog->FindNamedChild("CurrentProgress");
    m_pUnkA8 = m_pDialog->FindNamedChild("CurrentDNA");
    m_pUnkAC = m_pDialog->FindNamedChild("CurrentLifespan");
    m_pUnkA4 = m_pDialog->FindNamedChild("CurrentHeading");

    // The queue shows the next four items, the last one first.
    m_ppQueueIcons = new Toshi::TGUIWidget*[4];
    m_ppQueueIcons[0] = m_pDialog->FindNamedChild("QueueIcon4");
    m_ppQueueIcons[1] = m_pDialog->FindNamedChild("QueueIcon3");
    m_ppQueueIcons[2] = m_pDialog->FindNamedChild("QueueIcon2");
    m_ppQueueIcons[3] = m_pDialog->FindNamedChild("QueueIcon1");

    m_pUnk80 = m_pDialog->FindNamedChild("ItemEra");
    m_pUnk88 = m_pDialog->FindNamedChild("ItemLocation");
    m_pUnk8C = m_pDialog->FindNamedChild("ItemQuality");
    m_pUnk90 = m_pDialog->FindNamedChild("ItemQualityLabel");
    m_pUnk94 = m_pDialog->FindNamedChild("ItemDiet");
    m_pItemType = m_pDialog->FindNamedChild("ItemName");
    m_pUnk9C = m_pDialog->FindNamedChild("ItemValue");
    m_pRating = m_pDialog->FindNamedChild("ItemRating");
    m_unkB0 = 0;

    m_pUnk9C->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    m_pUnkAC->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));
    m_pUnkA8->SetParameter(0, Toshi::TSystem::GetLocale()->GetVolatile(L""));

    for (int i = 0; i < 4; i++)
    {
        AGUIInputContext::AddWidgetAction(m_ppQueueIcons[i], 0x1000A, static_cast<AGUICommands::eSimJPCommandEnum>(0x67));
        if (i != 0)
        {
            AGUIInputContext::AddWidgetAction(m_ppQueueIcons[i], 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(0x65));
        }
        else
        {
            AGUIInputContext::AddWidgetAction(m_ppQueueIcons[i], 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(0));
        }
    }
    m_pCurrentItemIcon->AddAction(0x1000B, Toshi::TLString(), 0);

    // The empty entry that the list shows when nothing is stored.
    if (m_pStoredItems->GetBlankItem() == 0)
    {
        m_pStoredItems->SetBlankItem(MakeListItem(0));
    }
}
