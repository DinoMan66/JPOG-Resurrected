// AFossilMarketDialog: construction (the item list, its keys and the named fields of the page).
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "TGUIInterface.h"
#include "TSystem.h"

AFossilMarketDialog::AFossilMarketDialog()
    : AFullScreenDialog("AFossilMarketDialog"),
      m_iSelectedUID(-1)
{
    SetBackgroundPicture("Data/Matlibs/bkg_fossil.tml");
    Toshi::TGUIInterface* gui = AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();

    m_pMarketItems = static_cast<PGUIListBox*>(m_pDialog->FindNamedChild(pool->Get("ItemList")));
    m_oItemChangeListener.Connect(m_pMarketItems->GetItemChangeEmitter(), this, OnItemChange, 0);
    m_pMarketItems->SetHoverSelectMode(true);
    m_pBuyAction = AGUIInputContext::AddWidgetAction(m_pMarketItems, 0x1000A, static_cast<AGUICommands::eSimJPCommandEnum>(0x3D));
    m_pUnkB0 = AGUIInputContext::AddWidgetAction(m_pMarketItems, 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(0x8D));

    m_unk6C = m_pDialog->FindNamedChild("ItemListEmpty");
    m_pUnk70 = m_pDialog->FindNamedChild("ItemEra");
    m_pUnk78 = m_pDialog->FindNamedChild("ItemLocation");
    m_pUnk7C = m_pDialog->FindNamedChild("ItemQuality");
    m_pUnk80 = m_pDialog->FindNamedChild("ItemQualityLabel");
    m_pUnk84 = m_pDialog->FindNamedChild("ItemDiet");
    m_pItemType = m_pDialog->FindNamedChild("ItemName");
    m_pUnk8C = m_pDialog->FindNamedChild("ItemValue");
    m_pRating = m_pDialog->FindNamedChild("ItemRating");
    m_pUnk98 = m_pDialog->FindNamedChild("CurrentDNA");
    m_pUnk9C = m_pDialog->FindNamedChild("CurrentLifespan");
    m_pUnk94 = m_pDialog->FindNamedChild("CurrentHeading");
    m_pAmberPicture = gui->FindTextureSection(pool->Get("Fossil_Amber_1"));
    m_pUnkA4 = gui->FindTextureSection(pool->Get("Fossil_Amber_1"));

    m_pUnk80->SetParameter(0, locale->Get(0x1089));
    m_pUnk8C->SetParameter(0, locale->GetVolatile(L""));
    m_pUnk9C->SetParameter(0, locale->GetVolatile(L""));
    m_pUnk98->SetParameter(0, locale->GetVolatile(L""));

    // The empty entry that the list shows when nothing is for sale.
    if (m_pMarketItems->GetBlankItem() == 0)
    {
        m_pMarketItems->SetBlankItem(MakeListItem(0));
    }
}
