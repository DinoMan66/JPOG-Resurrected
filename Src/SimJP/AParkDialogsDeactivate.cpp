// The park dialogs: taking away the hint of the page.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"
#include "ALocale.h"
#include "ARootStateController.h"
#include "AStateClasses.h"
#include "AGUISystem.h"
#include "AApplication.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;
extern int g_84f5e0;        // which hint of the finance dialog comes next
extern int g_84f600;        // which hint of the guestbook dialog comes next
extern int g_84f620;        // which hint of the safety dialog comes next

bool AParkFinanceDialog::OnDeactivate()
{
    Toshi::TLString hint;
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    return AGameDialog::OnDeactivate();
}

bool AParkGuestbookDialog::OnDeactivate()
{
    Toshi::TLString hint;
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    return AGameDialog::OnDeactivate();
}

bool AParkSafetyDialog::OnDeactivate()
{
    Toshi::TLString hint;
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    return AGameDialog::OnDeactivate();
}

bool AParkFinanceDialog::OnActivate()
{
    bool result = AGameDialog::OnActivate();
    int hintIDs[1];
    hintIDs[0] = 0x1053;
    Toshi::TLString hint = ALocale::FormatTags(Toshi::TSystem::GetLocale()->Get(hintIDs[g_84f5e0]));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    g_84f5e0 = (g_84f5e0 + 1) % 1;
    return result;
}

bool AParkGuestbookDialog::OnActivate()
{
    bool result = AGameDialog::OnActivate();
    int hintIDs[1];
    hintIDs[0] = 0x1058;
    Toshi::TLString hint = ALocale::FormatTags(Toshi::TSystem::GetLocale()->Get(hintIDs[g_84f600]));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    g_84f600 = (g_84f600 + 1) % 1;
    return result;
}

bool AParkSafetyDialog::OnActivate()
{
    bool result = AGameDialog::OnActivate();
    int hintIDs[1];
    hintIDs[0] = 0x1059;
    Toshi::TLString hint = ALocale::FormatTags(Toshi::TSystem::GetLocale()->Get(hintIDs[g_84f620]));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    g_84f620 = (g_84f620 + 1) % 1;
    return result;
}
