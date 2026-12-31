// AResearchDialog: destruction.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "PGUIListBox.h"
#include "TGUIWidget.h"
#include "TLString.h"
#include "TNewDelete.h"

AResearchDialog::~AResearchDialog()
{
    m_unk138->SetParameter(0, Toshi::TLString());
    m_unk13C->SetParameter(0, Toshi::TLString());
    PGUIItemData* blankItem = m_pItemList->GetBlankItem();
    if (blankItem)
    {
        delete blankItem;
        m_pItemList->SetBlankItem(0);
    }
    m_pItemList->DeleteItemList();
    m_pItemList->RemoveAllItems();
}
