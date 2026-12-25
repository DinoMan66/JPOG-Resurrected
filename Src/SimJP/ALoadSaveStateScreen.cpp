// ALoadSaveState: showing the screen, the progress bar and the list of save files.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ALoadSaveState.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "ARenderer.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "PGUISliderBar.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void ALoadSaveState::OnInsertion()
{
    ARootState::OnInsertion();
    if (AParkManager::GetParkManager())
    {
        AParkManager::SafePause(true);
        ASoundManager::Pause(true);
    }
    g_oTheApp.GetRootTask()->LoadMaterialLibrary(6);
    m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_option.tml");
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    guiSystem->AddDialog(m_pDialog);
    m_pDialog->SetPosition(0, 0);
    guiSystem->PushDialog(static_cast<AGUISystem::DialogLocation>(1));
}

void ALoadSaveState::OnRemoval()
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    if (m_pDialog)
    {
        guiSystem->RemoveDialog(m_pDialog);
    }
    for (Toshi::TArray<ASaveHeader*>::Iterator it = s_oSaveHeaders.Begin(); it != s_oSaveHeaders.End(); ++it)
    {
        delete *it;
    }
    s_oSaveHeaders.Clear();
    if (m_pGameList)
    {
        m_pGameList->RemoveAllItems();
    }
    if (AParkManager::GetParkManager())
    {
        AParkManager::SafePause(false);
        ASoundManager::UnPause(true);
    }
    g_oTheApp.GetRootTask()->UnloadMaterialLibrary(6);
    guiSystem->PopDialog();
    ARootState::OnRemoval();
}

void __stdcall ALoadSaveState::StartProgress(float size)
{
    if (s_pProgress)
    {
        s_fProgress = 0.0f;
        s_pProgress->SetCurrentValue(0.0f);
        s_pProgress->SetMaximumValue(size);
        g_oTheApp.GetRootTask()->GetARenderer()->OnUpdate(1.0f / 30.0f);
    }
}

// The screen is drawn again whenever the bar has moved by more than 15.
void __stdcall ALoadSaveState::UpdateProgress(float amount)
{
    if (s_pProgress && s_iSaveSize > 0)
    {
        s_fProgress = amount + s_fProgress;
        s_pProgress->SetCurrentValue(s_fProgress);
        if (s_fProgress - s_fLastUpdate > 15.0f)
        {
            s_fLastUpdate = s_fProgress;
            g_oTheApp.GetRootTask()->GetARenderer()->OnUpdate(1.0f / 30.0f);
        }
    }
}

void __stdcall ALoadSaveState::FinishProgress()
{
    if (s_pProgress)
    {
        s_pProgress->SetCurrentValue(s_pProgress->GetMaximumValue());
        g_oTheApp.GetRootTask()->GetARenderer()->OnUpdate(1.0f / 30.0f);
    }
}
