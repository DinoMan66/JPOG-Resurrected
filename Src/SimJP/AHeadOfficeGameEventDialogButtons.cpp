// AHeadOfficeGameEventDialog: the buttons of the dialog.
#include "ADialogClasses.h"
#include "PGUIDialog.h"
#include "PGUIPushButton.h"
#include "TGUIWidget.h"

// Which of the four buttons can be used depends on the event: after the end of a game the player can leave, go on or save
void AHeadOfficeGameEventDialog::SetupWinUIButtons()
{
    Toshi::TGUIWidget* okButton = GetGUIDialog()->FindNamedChild("OkButton");
    Toshi::TGUIWidget* leaveButton = GetGUIDialog()->FindNamedChild("LeaveButton");
    Toshi::TGUIWidget* continueButton = GetGUIDialog()->FindNamedChild("ContinueButton");
    Toshi::TGUIWidget* saveButton = GetGUIDialog()->FindNamedChild("SaveButton");
    okButton->SetState(4, false);
    okButton->SetState(1, false);
    leaveButton->SetState(4, false);
    leaveButton->SetState(1, false);
    continueButton->SetState(4, false);
    continueButton->SetState(1, false);
    saveButton->SetState(4, false);
    saveButton->SetState(1, false);
    switch (m_eEventType)
    {
    case 0:
    case 1:
    case 4:
        okButton->SetState(1, true);
        okButton->SetState(4, true);
        break;
    case 2:
        leaveButton->SetState(4, true);
        leaveButton->SetState(1, true);
        continueButton->SetState(4, true);
        continueButton->SetState(1, true);
        saveButton->SetState(4, true);
        saveButton->SetState(1, true);
        break;
    case 3:
        leaveButton->SetState(4, true);
        leaveButton->SetState(1, true);
        break;
    }
    m_oOKListener.Connect(GetActionEmitter(static_cast<PGUIPushButton*>(GetGUIDialog()->FindNamedChild("OkButton"))), this, OnOKAction, 0);
    m_oLeaveListener.Connect(GetActionEmitter(static_cast<PGUIPushButton*>(GetGUIDialog()->FindNamedChild("LeaveButton"))), this, OnLeaveAction, 0);
    m_oContinueListener.Connect(GetActionEmitter(static_cast<PGUIPushButton*>(GetGUIDialog()->FindNamedChild("ContinueButton"))), this, OnContinueAction, 0);
    m_oSaveListener.Connect(GetActionEmitter(static_cast<PGUIPushButton*>(GetGUIDialog()->FindNamedChild("SaveButton"))), this, OnSaveAction, 0);
    GetGUIDialog()->Pack();
    GetGUIDialog()->Layout(-1, -1);
}
