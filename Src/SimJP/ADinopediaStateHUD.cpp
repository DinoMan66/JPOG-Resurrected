// ADinopediaState: shows one page of the dinopedia.
#include "ADinopediaState.h"
#include "ADinopediaMainDialog.h"
#include "ADinopediaDialog.h"
#include "AParkManager.h"
#include "ASoundManager.h"
#include "AApplication.h"
#include "ARootTask.h"

void ADinopediaState::OnActivate()
{
    SetHUDCommands(-1);
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() & ~1));
    ADinopediaDialog* dialog = static_cast<ADinopediaDialog*>(m_pDialog);
    for (int i = 0; i < m_iPage; i++)
    {
        dialog->HandleDown();
    }
    AModalDialogState::OnActivate();
}

void ADinopediaState::OnDeactivate()
{
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() | 1));
    m_iPage = 0;
    AModalDialogState::OnDeactivate();
}

void ADinopediaState::OnRemoval()
{
    AParkManager::SafePause(false);
    ASoundManager::UnPause(true);
    g_oApplication.GetRootTask()->UnloadMaterialLibrary(4);
    if (m_unk50 == true)
    {
        g_oApplication.GetRootTask()->LoadMaterialLibrary(2);
    }
    AModalDialogState::OnRemoval();
}
