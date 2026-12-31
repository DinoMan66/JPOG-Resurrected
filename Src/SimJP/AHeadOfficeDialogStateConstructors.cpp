// AHeadOfficeDialogState: the constructors. The list holds the dialogs that the player can turn over to (ChangeDialog).
#include "AHeadOfficeDialogState.h"
#include "AGameDialog.h"
#include "TNewDelete.h"
#include "TObject.h"

AHeadOfficeDialogState::AHeadOfficeDialogState(const char* dialogName)
    : AModalDialogState(Toshi::TClass::Find(dialogName, &AGameDialog::m_sClass)), m_apDialogs(3)
{
    m_apDialogs.Add(Toshi::TClass::Find("AHeadOfficeMainDialog", 0));
    m_apDialogs.Add(Toshi::TClass::Find("AHeadOfficePerformanceDialog", 0));
    m_apDialogs.Add(Toshi::TClass::Find("AHeadOfficeObjectivesDialog", 0));
    m_apDialogs.Add(Toshi::TClass::Find("AHeadOfficeGameEventDialog", 0));
}

AHeadOfficeDialogState::AHeadOfficeDialogState(const char* dialogName, AHeadOfficeGameEventDialog::EventType type)
    : AModalDialogState(Toshi::TClass::Find(dialogName, &AGameDialog::m_sClass)), m_apDialogs(3), m_eEventType(type)
{
    m_apDialogs.Add(Toshi::TClass::Find("AHeadOfficeMainDialog", 0));
    m_apDialogs.Add(Toshi::TClass::Find("AHeadOfficePerformanceDialog", 0));
    m_apDialogs.Add(Toshi::TClass::Find("AHeadOfficeObjectivesDialog", 0));
    m_apDialogs.Add(Toshi::TClass::Find("AHeadOfficeGameEventDialog", 0));
    SetupContextButtons(type);
    static_cast<AHeadOfficeGameEventDialog*>(m_pDialog)->SetEventType(type);
}
