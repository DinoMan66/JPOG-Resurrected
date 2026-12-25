// AParkManagerDialogState: the step to the dialog before or after this one in the menu.
#include "AStateClasses.h"
#include "AGameDialog.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "TSystem.h"

void AParkManagerDialogState::ChangeDialog(int direction)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AGUIMenu* menu = AGUISystem::GetGUISystem()->GetMenu();
    AGUIMenuItem* item = menu->FindItemByCommand(pool->Get(Toshi::TCString(m_pDialog->GetClass().GetName())), true);
    PGUIItemData* next;
    if (direction < 0)
    {
        next = item->Prev();
        if (next == 0 || next == item->GetList()->End())
        {
            next = item->GetList()->Tail();
        }
    }
    else
    {
        next = item->Next();
        if (next == 0 || next == item->GetList()->End())
        {
            next = item->GetList()->Head();
        }
    }
    const Toshi::TClass* dialogClass = Toshi::TClass::Find(static_cast<AGUIMenuItem*>(next)->GetCommand()->GetString(0), &AGameDialog::m_sClass);
    if (dialogClass != 0 && dialogClass != &m_pDialog->GetClass())
    {
        PlayTransitionSound(6);
        SetDialog(dialogClass);
    }
}
