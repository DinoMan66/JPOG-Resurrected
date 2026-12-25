// AHeadOfficeGameEventDialog: the report of an event.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"
#include "ARootState.h"
#include "PGUIDialog.h"
#include "TSystem.h"
#include "TLString.h"
#include "ALoadSaveState.h"

void AHeadOfficeGameEventDialog::SetHeadingText(const int& textId)
{
    m_pDialog->FindNamedChild("Heading")->SetParameter(0, Toshi::TSystem::GetLocale()->Get(textId));
}

void AHeadOfficeGameEventDialog::SetDialogText(const int& textId)
{
    m_pDialog->FindNamedChild("ReportSummary")->SetParameter(0, Toshi::TSystem::GetLocale()->Get(textId));
}

void AHeadOfficeGameEventDialog::SetDialogText(const Toshi::TLString& text)
{
    m_pDialog->FindNamedChild("ReportSummary")->SetParameter(0, text);
}

bool AHeadOfficeGameEventDialog::OnOKAction(AHeadOfficeGameEventDialog*, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    return true;
}

bool AHeadOfficeGameEventDialog::OnContinueAction(AHeadOfficeGameEventDialog*, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    return true;
}

bool AHeadOfficeGameEventDialog::OnSaveAction(AHeadOfficeGameEventDialog*, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    ARootState* state = ALoadSaveState::CreateState(0xE);
    g_oApplication.GetRootTask()->GetRootStateController()->TransferControl(state);
    return true;
}
