// AParkManagerDialogState (SimJP.exe): the constructor.
#include "AStateClasses.h"
#include "AGameDialog.h"

// The class of the dialog, by its name
AParkManagerDialogState::AParkManagerDialogState(const char* dialogClass)
    : AModalDialogState(Toshi::TClass::Find(dialogClass, &AGameDialog::m_sClass))
{
}
