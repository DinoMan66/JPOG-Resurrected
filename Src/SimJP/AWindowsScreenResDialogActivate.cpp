// AWindowsScreenResDialog: the list of the screen modes.
// the TLString destructor and the constructor of the value factory are calls in this file
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define PGUIPROPERTYVALUEFACTORY_CTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ALocale.h"
#include "AOptionLogic.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TSystem.h"

// One line for every mode; the one that is used now is selected
bool AWindowsScreenResDialog::OnActivate()
{
    bool activated = AGameDialog::OnActivate();
    m_pModeList->RemoveAllItems();
    m_pModeList->RefreshItemList();
    AOptionLogic options;
    AOptionLogic::AScreenRes resolution;
    options.GetOption(static_cast<AOptionLogic::OPTION>(0), resolution);
    Toshi::TSystem::GetLocale();
    Toshi::TCString text;
    ModeListData* selected = 0;
    for (int i = 0; i < options.GetEnumeratedModeCount(); i++)
    {
        Toshi::TLString label = ALocale::FormatTags(0x4C8F, options.GetEnumeratedMode(i).m_unk00, options.GetEnumeratedMode(i).m_unk04,
                                                    options.GetEnumeratedMode(i).m_unk08);
        ModeListData* item = new ModeListData(label, i);
        item->GetParameterValues()[0] = label;
        if (options.GetEnumeratedMode(i).m_unk00 == resolution.m_unk00 && options.GetEnumeratedMode(i).m_unk04 == resolution.m_unk04 &&
            options.GetEnumeratedMode(i).m_unk08 == resolution.m_unk08)
        {
            selected = item;
        }
        m_pModeList->AddItem(item);
    }
    PGUIListBox* modeList = m_pModeList;
    modeList->SelectItem(selected);
    modeList->RefreshItemList();
    return activated;
}
