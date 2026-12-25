// ADNAModificationDialog: the text about the slider in focus.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"
#include "PGUISliderBar.h"

bool __stdcall ADNAModificationDialog::OnFocusChange(ADNAModificationDialog* dialog, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* event)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    for (int i = 0; i < 6; i++)
    {
        if (event->m_pWidget == m_pSliders[i])
        {
            dialog->m_pDescription->SetParameter(0, locale->Get(0x102B + i));
            return true;
        }
    }
    dialog->m_pDescription->SetParameter(0, Toshi::TLString());
    return true;
}
