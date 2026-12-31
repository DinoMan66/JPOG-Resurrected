// AFossilMarketDialog: the destructor.
// the TLString destructor is a call in this file
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "PGUIListBox.h"
#include "TGUIWidget.h"
#include "TGUIWidgetAction.h"
#include "TNewDelete.h"

AFossilMarketDialog::~AFossilMarketDialog()
{
    m_oItemChangeListener.Disconnect();
    m_pMarketItems->DeleteItemList();
    m_pMarketItems->RemoveAllItems();
    m_pUnkB0->Remove();
    delete m_pUnkB0;
    m_pBuyAction->Remove();
    delete m_pBuyAction;
    PGUIItemData* blankItem = m_pMarketItems->GetBlankItem();
    if (blankItem)
    {
        delete blankItem;
        m_pMarketItems->SetBlankItem(0);
    }
    if (m_pUnk94)
    {
        m_pUnk94->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnk9C)
    {
        m_pUnk9C->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnk98)
    {
        m_pUnk98->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnk70)
    {
        m_pUnk70->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnk78)
    {
        m_pUnk78->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnk7C)
    {
        m_pUnk7C->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnk80)
    {
        m_pUnk80->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnk84)
    {
        m_pUnk84->SetParameter(0, Toshi::TLString());
    }
    if (m_pItemType)
    {
        m_pItemType->SetParameter(0, Toshi::TLString());
    }
    if (m_pUnk8C)
    {
        m_pUnk8C->SetParameter(0, Toshi::TLString());
    }
}
