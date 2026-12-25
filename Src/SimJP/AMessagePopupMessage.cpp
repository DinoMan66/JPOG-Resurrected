// AMessagePopup: a message with up to four buttons.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AMessagePopup.h"
#include "PGUIButton.h"
#include "ARootStateController.h"
#include "ARootState.h"
#include "AMessagePopupState.h"
#include "PGUIDialog.h"
#include "TLString.h"

AMessagePopup::AMessagePopup()
    : AGameDialog("AMessagePopup", static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x4604B)),
      m_iResponseCommand(0),
      m_eCommand(static_cast<AGUICommands::eSimJPCommandEnum>(-1))
{
    Initialise();
}

AMessagePopup::AMessagePopup(const char* name)
    : AGameDialog(name, static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x4604B)),
      m_iResponseCommand(0),
      m_bShowButtonIcons(false),
      m_eCommand(static_cast<AGUICommands::eSimJPCommandEnum>(-1))
{
    Initialise();
}

AMessagePopup::~AMessagePopup()
{
    m_pHeading->SetParameter(0, Toshi::TLString());
    m_pMessage->SetParameter(0, Toshi::TLString());
}

void AMessagePopup::SetMessage(const Toshi::TLString& message)
{
    m_pMessage->SetParameter(0, message);
}

void AMessagePopup::SetHeading(const Toshi::TLString& heading)
{
    m_pHeading->SetParameter(0, heading);
}

bool AMessagePopup::OnActivate()
{
    bool result = AGameDialog::OnActivate();
    m_pDialog->SetPositionCenter();
    m_pDialog->RequestFocus();
    return result;
}

void AMessagePopup::SetDefaultCommand(AGUICommands::eSimJPCommandEnum command)
{
    for (int i = 0; i < 4; i++)
    {
        if (command == m_aeCommands[i])
        {
            m_pDialog->SetDefaultFocus(m_apButtons[i]);
            return;
        }
    }
}

bool AMessagePopup::OnButtonEvent(AMessagePopup* popup, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    for (int i = 0; i < 4; i++)
    {
        if (static_cast<Toshi::TGUIWidget*>(button) == popup->m_apButtons[i])
        {
            popup->m_eCommand = popup->m_aeCommands[i];
            ARootState& state = ARootStateController::GetRootStateController()->GetCurrentGameState();
            if (state.IsA(AMessagePopupState::m_sClass))
            {
                static_cast<AMessagePopupState&>(state).OnSelection(popup->m_eCommand);
            }
            return true;
        }
    }
    return true;
}
