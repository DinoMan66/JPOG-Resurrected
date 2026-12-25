// AResearchDialog: the category a button belongs to.
#include "ADialogClasses.h"

AResearchManager::Category AResearchDialog::FindResearchCategory(Toshi::TGUIWidget* widget)
{
    for (int i = 0; i < 7; i++)
    {
        if (widget == m_apCategoryWidgets[i])
            return static_cast<AResearchManager::Category>(i);
    }
    return static_cast<AResearchManager::Category>(0);
}
