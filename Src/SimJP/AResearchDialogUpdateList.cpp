// AResearchDialog: fills the item list; called out of line by the event handlers.
#include "ADialogClasses.h"
#include "AParkManager.h"
#include "AResearchItem.h"
#include "AResearchManager.h"
#include "PGUIItemData.h"
#include "PGUIListBox.h"
#include "TGUIWidget.h"

// Shows the available items of a category, apart from the one that is being researched.
void AResearchDialog::UpdateAvailableList(AResearchManager::Category category)
{
    AResearchManager* researchManager = AParkManager::GetResearchManager();
    for (int i = 1; i < 7; i++)
    {
        m_apCategoryWidgets[i]->SetSelected(i == category);
    }
    m_pItemList->RemoveAllItems();
    if (category != 0)
    {
        Toshi::TNodeList<AResearchItem>& items = researchManager->GetAvailableItems();
        for (Toshi::TNodeList<AResearchItem>::Iterator it = items.Begin(); it != items.End(); ++it)
        {
            if (it.Get() != researchManager->GetCurrentResearch() && category == it->m_eCategory)
            {
                m_pItemList->AddItem(MakeListItem(it.Get()));
            }
        }
    }
    m_pItemList->RefreshItemList();
    m_pItemList->SetEnabled(!m_pItemList->GetItemData()->IsEmpty());
    m_eCategory = category;
}
