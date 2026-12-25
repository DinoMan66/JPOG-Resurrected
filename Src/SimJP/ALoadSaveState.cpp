// ALoadSaveState: the load and save screen.
#include "ALoadSaveState.h"
#include "TNewDelete.h"
#include "AStateClasses.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AGUISystem.h"
#include "ARenderer.h"
#include "AGameDialog.h"
#include "PGUIDialog.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ALoadSaveState)

void ALoadSaveState::UpdateInfoPanel(const Toshi::TLString& text)
{
}

int ALoadSaveState::RefreshGameList()
{
    return 0;
}

ALoadSaveState* __stdcall ALoadSaveState::CreateState(unsigned int mode)
{
    return new ALoadSaveStateWin(mode);
}

void ALoadSaveState::OnActivate()
{
    if (g_oApplication.GetRootTask()->GetGameController() != 0)
    {
        g_oApplication.GetRootTask()->GetGameController()->SetParkVisible(false);
    }
    ARootState::OnActivate();
}

void ALoadSaveState::OnDeactivate()
{
    if (g_oApplication.GetRootTask()->GetGameController() != 0)
    {
        g_oApplication.GetRootTask()->GetGameController()->SetParkVisible(true);
    }
    ARootState::OnDeactivate();
}

void ALoadSaveState::RemovePopup(bool render)
{
    m_uiMode &= ~0x100;
    AGUISystem::GetGUISystem()->RemoveDialog(m_pProgressDialog->GetGUIDialog());
    if (render == true)
    {
        g_oTheApp.GetRootTask()->GetARenderer()->OnUpdate(1.0f / 30.0f);
    }
}
