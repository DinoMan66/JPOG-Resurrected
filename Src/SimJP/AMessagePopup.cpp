// AMessagePopup: a popup that asks the player to choose a command. Base classes are not declared yet, so the
// leading padding also covers their members.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AMessagePopup.h"
#include "TLString.h"
#include "TGUIWidget.h"
#include "PGUIDialog.h"
#include "AGUISystem.h"
#include "TNewDelete.h"
#include "ARootStateController.h"
#include "AMessagePopupState.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AMessagePopup)

AGUICommands::eSimJPCommandEnum AMessagePopup::GetCommand()
{
    return m_eCommand;
}

void AMessagePopup::ClearSelection()
{
    m_eCommand = static_cast<AGUICommands::eSimJPCommandEnum>(-1);
}

bool AMessagePopup::WasCommandSelected()
{
    return m_eCommand != -1;
}

void AMessagePopup::UpdateFields()
{
}

bool AMessagePopup::OnUpdate(float deltaTime)
{
    return AGameDialog::OnUpdate(deltaTime);
}

bool AMessagePopup::OnDeactivate()
{
    m_eCommand = (AGUICommands::eSimJPCommandEnum)-1;
    return AGameDialog::OnDeactivate();
}

bool AMessagePopup::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (command != 4 && command != 5 && command != 6)
    {
        return false;
    }
    if (m_iResponseCommand)
    {
        ARootState& state = ARootStateController::GetRootStateController()->GetCurrentGameState();
        if (state.IsA(AMessagePopupState::m_sClass))
        {
            static_cast<AMessagePopupState&>(state).OnSelection(static_cast<AGUICommands::eSimJPCommandEnum>(m_iResponseCommand));
        }
    }
    return true;
}

void AMessagePopup::SetButtonCommands(AGUICommands::eSimJPCommandEnum first, AGUICommands::eSimJPCommandEnum second,
                                      AGUICommands::eSimJPCommandEnum third, AGUICommands::eSimJPCommandEnum fourth)
{
    AGUISystem::GetGUISystem();
    Toshi::TGUIWidget* focus = 0;
    m_iResponseCommand = first;
    for (int i = 0; i < 4; i++)
    {
        AGUICommands::eSimJPCommandEnum command;
        if (i == 0)
        {
            command = first;
        }
        else if (i == 1)
        {
            command = second;
        }
        else if (i == 2)
        {
            command = third;
        }
        else
        {
            command = fourth;
        }
        m_aeCommands[i] = command;
        if (command)
        {
            m_apButtons[i]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_1);
            m_apButtons[i]->SetState(4u, 4u);
            if (!m_bShowButtonIcons)
            {
                m_apButtons[i]->SetParameter(1, static_cast<Toshi::TGUITextureSection*>(0));
            }
            else
            {
                m_apButtons[i]->SetParameter(1, m_apButtonIcons[i]);
            }
            m_apButtons[i]->SetParameter(0, AGUICommands::GetCommandString(command));
            if (focus == 0)
            {
                focus = m_apButtons[i];
            }
            if (command == 0x13 || command == 4)
            {
                m_iResponseCommand = command;
            }
        }
        else
        {
            m_apButtons[i]->SetPlaceMode(Toshi::TGUIWidget::PLACE_MODE_0);
            m_apButtons[i]->SetState(4u, 0u);
        }
    }
    m_pDialog->SetDefaultFocus(focus);
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
}
