// ACreditsState: the slides of the credits.
#include "AStateClasses.h"
#include "ADialogClasses.h"
#include "ARootState.h"
#include "TSystem.h"
#include "AGUISystem.h"
#include "AMusicManager.h"
#include "PGUIDialog.h"
#include "PPropertyReader.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"

ACreditsState::ACreditsState(const char* name)
    : m_pDialog(0), m_unk70(10), m_unk80(5.0f), m_unk84(0.0f), m_unk8C(1)
{
    Toshi::TSystem::GetCStringPool();
    m_pDialog = AGUISystem::GetGUISystem()->GetSkuDialog(name);
}

void ACreditsState::OnInsertion()
{
    ARootState::OnInsertion();
    SetDialog();
    m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_JPLogo.tml");
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x4008));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    AGUISystem::GetGUISystem()->GetCachedGameDialog(&AWindowsOptionsDialog::m_sClass)->GetGUIDialog()->SetVisible(false);
    Load("Data/Credits.ini");
}

void ACreditsState::OnActivate()
{
    AMusicManager* musicManager = AMusicManager::GetInstance();
    ARootState::OnActivate();
    AGUISystem::GetGUISystem()->PushDialog(static_cast<AGUISystem::DialogLocation>(1));
    m_pDialog->SetVisible(true);
    m_pDialog->RequestFocus();
    if (musicManager->GetCurrentTrack() != 0x1D)
    {
        musicManager->PlayTrack(static_cast<AMusic::MUSICID>(0x1D), 0);
    }
}

void ACreditsState::OnDeactivate()
{
    m_pDialog->SetVisible(false);
    AGUISystem::GetGUISystem()->PopDialog();
    if (AMusicManager::GetInstance())
    {
        AMusicManager::GetInstance()->StopAllMusic();
    }
    m_unk8C = 1;
    firstUpdate = true;
}

bool ACreditsState::ShowSlide()
{
    AGUIGameHUD& hudState = m_oHUDState;
    hudState.SetBackgroundMatLib(m_sBackground);
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    m_pDialog->SetVisible(true);
    return true;
}

ACreditsState::~ACreditsState()
{
}

void ACreditsState::OnRemoval()
{
    if (m_pDialog)
    {
        AGUISystem::GetGUISystem()->RemoveDialog(m_pDialog);
    }
    m_unk70.Clear();
    AGUISystem::GetGUISystem()->GetCachedGameDialog(&AWindowsOptionsDialog::m_sClass)->GetGUIDialog()->SetVisible(true);
    ARootState::OnRemoval();
}

bool ACreditsState::Load(const char* fileName)
{
    PPropertyReader reader;
    if (reader.Load(fileName, m_oProperties) == false)
    {
        return false;
    }
    m_unk88 = m_oProperties.GetPropertyCount();
    return true;
}

// Centres the dialog, a tenth of the screen from the top, but above the bottom margin.
void ACreditsState::SetDialog()
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    Toshi::TGUIScreen* screen = guiSystem->GetScreen();
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    guiSystem->AddDialog(m_pDialog);
    int width = m_pDialog->GetWidth();
    int height = m_pDialog->GetHeight();
    int y = screen->GetHeight() / 10;
    if (height + y > screen->GetHeight() - AGUISystem::SCREEN_MARGIN_BOTTOM)
    {
        y = screen->GetHeight() - height - AGUISystem::SCREEN_MARGIN_BOTTOM;
    }
    m_pDialog->SetPosition((screen->GetWidth() - width) / 2, y);
}
