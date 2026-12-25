// AMessagePopupState: a message with up to four buttons.
#include "AStateClasses.h"
#include "AMessagePopup.h"
#include "AMissionController.h"
#include "AParkManager.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"

AMessagePopupState::AMessagePopupState(const Toshi::TLString& heading, const Toshi::TLString& message, bool pauseGame, AGUICommands::eSimJPCommandEnum command1,
                                       AGUICommands::eSimJPCommandEnum command2, AGUICommands::eSimJPCommandEnum command3,
                                       AGUICommands::eSimJPCommandEnum command4, bool flag, float timeOut)
    : AModalDialogState(&AMessagePopup::m_sClass), m_oResponseEmitter(this), m_bCloseOnSelection(pauseGame), m_fTimeOut(timeOut), m_unk74(flag)
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    AMessagePopup* popup = static_cast<AMessagePopup*>(m_pDialog);
    popup->SetHeading(heading);
    popup->SetMessage(message);
    popup->SetShowButtonIcons(false);
    popup->SetButtonCommands(command1, command2, command3, command4);
    if (command1 == 0x12 || command2 == 0x12 || command3 == 0x12 || command4 == 0x12)
    {
        popup->SetDefaultCommand(static_cast<AGUICommands::eSimJPCommandEnum>(0x12));
    }
    popup->GetGUIDialog()->SetFixedWidth(540);
    m_pBackgroundMask = guiSystem->GetSkuDialog("BackgroundMask");
    m_aeContextCommands[0] = command2;
    m_aeContextCommands[1] = command4;
    m_aeContextCommands[2] = command1;
    m_aeContextCommands[3] = command3;
}

AMessagePopupState::AMessagePopupState(const Toshi::TLString& heading, const Toshi::TLString& message, bool pauseGame, const Toshi::TClass* dialogClass,
                                       AGUICommands::eSimJPCommandEnum command1, AGUICommands::eSimJPCommandEnum command2,
                                       AGUICommands::eSimJPCommandEnum command3, AGUICommands::eSimJPCommandEnum command4, bool flag, float timeOut)
    : AModalDialogState(dialogClass), m_oResponseEmitter(this), m_bCloseOnSelection(pauseGame), m_fTimeOut(timeOut), m_unk74(flag)
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    AMessagePopup* popup = static_cast<AMessagePopup*>(m_pDialog);
    popup->SetHeading(heading);
    popup->SetMessage(message);
    popup->SetShowButtonIcons(false);
    popup->SetButtonCommands(command1, command2, command3, command4);
    if (command1 == 0x12 || command2 == 0x12 || command3 == 0x12 || command4 == 0x12)
    {
        popup->SetDefaultCommand(static_cast<AGUICommands::eSimJPCommandEnum>(0x12));
    }
    popup->GetGUIDialog()->SetFixedWidth(540);
    m_pBackgroundMask = guiSystem->GetSkuDialog("BackgroundMask");
    m_aeContextCommands[0] = command2;
    m_aeContextCommands[1] = command4;
    m_aeContextCommands[2] = command1;
    m_aeContextCommands[3] = command3;
}

AMessagePopupState::AMessagePopupState(const Toshi::TLString& heading, const Toshi::TLString& message, AGUICommands::eSimJPCommandEnum defaultCommand,
                                       bool pauseGame, AGUICommands::eSimJPCommandEnum command1, AGUICommands::eSimJPCommandEnum command2,
                                       AGUICommands::eSimJPCommandEnum command3, AGUICommands::eSimJPCommandEnum command4, bool flag, float timeOut)
    : AModalDialogState(&AMessagePopup::m_sClass), m_oResponseEmitter(this), m_bCloseOnSelection(pauseGame), m_fTimeOut(timeOut), m_unk74(flag)
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    AMessagePopup* popup = static_cast<AMessagePopup*>(m_pDialog);
    popup->SetHeading(heading);
    popup->SetMessage(message);
    popup->SetShowButtonIcons(false);
    popup->SetButtonCommands(command1, command2, command3, command4);
    if (defaultCommand != -1)
    {
        popup->SetDefaultCommand(defaultCommand);
    }
    popup->GetGUIDialog()->SetFixedWidth(540);
    m_pBackgroundMask = guiSystem->GetSkuDialog("BackgroundMask");
    m_aeContextCommands[0] = command2;
    m_aeContextCommands[1] = command4;
    m_aeContextCommands[2] = command1;
    m_aeContextCommands[3] = command3;
}

AMessagePopupState::~AMessagePopupState()
{
}

bool AMessagePopupState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (m_pDialog->ProcessCommand(command, widget) == true)
    {
        return true;
    }
    if (command == 4 || command == 5 || command == 6)
    {
        OnSelection(m_aeContextCommands[0]);
    }
    return AModalDialogState::ProcessCommand(command, widget);
}

void AMessagePopupState::OnInsertion()
{
    AModalDialogState::OnInsertion();
    AGUIGameHUD& hudState = m_oHUDState;
    hudState = m_pParent->GetHUDState();
    if (static_cast<AMessagePopup*>(m_pDialog)->IsShowButtonIcons())
    {
        m_oHUDState.SetContextCommands(m_aeContextCommands[0], m_aeContextCommands[1], m_aeContextCommands[2], m_aeContextCommands[3]);
    }
    else
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0xB), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    }
    if (AMissionController::GetInstance()->IsWorldBuilderGame() == true)
    {
        Toshi::TGUIScreen* screen = AGUISystem::GetGUISystem()->GetScreen();
        if (m_pBackgroundMask->GetParentWidget())
        {
            m_pBackgroundMask->GetParentWidget()->RemoveWidget(m_pBackgroundMask);
        }
        m_pDialog->GetGUIDialog()->OrderToFront();
        screen->AddWidgetBefore(m_pBackgroundMask, m_pDialog->GetGUIDialog());
        m_pBackgroundMask->SetPosition(0, 0);
        m_pBackgroundMask->SetFixedSize(screen->GetWidth(), screen->GetHeight());
        m_pBackgroundMask->Pack();
    }
    if (!m_pParent->IsA(AFrontEndDialogState::m_sClass) && AParkManager::GetParkManager())
    {
        AParkManager::GetParkManager()->Pause(true);
    }
}

void AMessagePopupState::OnRemoval()
{
    if (!m_pParent->IsA(AFrontEndDialogState::m_sClass) && AParkManager::GetParkManager())
    {
        if (AParkManager::GetParkManager())
        {
            AParkManager::GetParkManager()->Pause(false);
        }
    }
    if (AMissionController::GetInstance()->IsWorldBuilderGame() == true)
    {
        if (m_pBackgroundMask->GetParentWidget())
        {
            m_pBackgroundMask->GetParentWidget()->RemoveWidget(m_pBackgroundMask);
        }
    }
    AModalDialogState::OnRemoval();
}

void AMessagePopupState::OnSelection(AGUICommands::eSimJPCommandEnum command)
{
    bool close = m_bCloseOnSelection;
    ResponseEvent event;
    event.m_eCommand = command;
    m_oResponseEmitter.Throw(event);
    if (close)
    {
        RemoveSelf();
    }
}

void AMessagePopupState::OnActivate()
{
    AModalDialogState::OnActivate();
    AGUISystem::GetGUISystem()->GetScreen()->GrabFocus(m_pDialog->GetGUIDialog());
}
