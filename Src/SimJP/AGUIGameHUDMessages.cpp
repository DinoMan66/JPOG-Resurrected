// AGUIGameHUD: construction, the messages and the context buttons.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AGUISystem.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AGUICommands.h"
#include "ARootTask.h"
#include "TScheduler.h"

extern AApplication g_oTheApp;

AGUIGameHUD::AGUIGameHUD()
    : m_eComponents(static_cast<HUDComponents>(0)), m_aeContextCommands(), m_fHintEndTime(0.0f)
{
    for (int i = 0; i < NUM_CONTEXT_BUTTONS; i++)
    {
        m_aeContextCommands[i] = static_cast<AGUICommands::eSimJPCommandEnum>(0);
        m_aoContextTexts[i] = Toshi::TLString();
    }
}

AGUIGameHUD::~AGUIGameHUD()
{
}

AGUIGameHUD& AGUIGameHUD::operator=(const AGUIGameHUD& other)
{
    m_oStatusMessage = other.m_oStatusMessage;
    m_oHintMessage = other.m_oHintMessage;
    m_eComponents = other.m_eComponents;
    for (int i = 0; i < NUM_CONTEXT_BUTTONS; i++)
    {
        m_aeContextCommands[i] = other.m_aeContextCommands[i];
        m_aoContextTexts[i] = other.m_aoContextTexts[i];
    }
    m_sBackgroundMatLib = static_cast<const char*>(other.m_sBackgroundMatLib);
    m_fHintEndTime = other.m_fHintEndTime;
    return *this;
}

void AGUIGameHUD::OnActivate()
{
    AGUISystem* guiSystem = AGUISystem::GetGUISystem();
    if (m_fHintEndTime > 0.0f && g_oTheApp.GetRootTask()->GetScheduler()->GetCurrentTime() > m_fHintEndTime)
    {
        m_fHintEndTime = 0.0f;
        m_oHintMessage = Toshi::TLString();
    }
    if (AGameController::IsInitialisePark())
    {
        guiSystem->UpdateHintMessage();
        guiSystem->UpdateHUDComponents();
        guiSystem->UpdateContextButtonLabels();
    }
}

void AGUIGameHUD::SetStatusMessage(Toshi::TLString message)
{
    if (!(m_oStatusMessage == message))
    {
        m_oStatusMessage = message;
        AGUISystem::GetGUISystem()->UpdateHintMessage();
    }
}

void AGUIGameHUD::SetHintMessage(Toshi::TLString message, float time)
{
    if (!(m_oHintMessage == message))
    {
        m_oHintMessage = message;
        if (time == 0.0f)
        {
            m_fHintEndTime = 0.0f;
        }
        else
        {
            m_fHintEndTime = g_oTheApp.GetRootTask()->GetScheduler()->GetCurrentTime() + time;
        }
        AGUISystem::GetGUISystem()->UpdateHintMessage();
    }
}

void AGUIGameHUD::SetContextCommand(ContextButton button, Toshi::TLString text)
{
    m_aeContextCommands[button] = static_cast<AGUICommands::eSimJPCommandEnum>(0xA6);
    m_aoContextTexts[button] = text;
    AGUISystem::GetGUISystem()->UpdateContextButtonLabels();
}

void AGUIGameHUD::SetContextCommand(ContextButton button, AGUICommands::eSimJPCommandEnum command)
{
    m_aeContextCommands[button] = command;
    m_aoContextTexts[button] = AGUICommands::GetCommandString(command);
    AGUISystem::GetGUISystem()->UpdateContextButtonLabels();
}

void AGUIGameHUD::SetContextCommand(ContextButton button, AGUICommands::eSimJPCommandEnum command, Toshi::TLString text)
{
    m_aeContextCommands[button] = command;
    m_aoContextTexts[button] = text;
    AGUISystem::GetGUISystem()->UpdateContextButtonLabels();
}

void AGUIGameHUD::SetContextCommands(AGUICommands::eSimJPCommandEnum command1, AGUICommands::eSimJPCommandEnum command2,
                                     AGUICommands::eSimJPCommandEnum command3, AGUICommands::eSimJPCommandEnum command4)
{
    m_aeContextCommands[0] = command1;
    m_aeContextCommands[1] = command2;
    m_aeContextCommands[2] = command3;
    m_aeContextCommands[3] = command4;
    AGUISystem::GetGUISystem();
    m_aoContextTexts[0] = AGUICommands::GetCommandString(command1);
    m_aoContextTexts[1] = AGUICommands::GetCommandString(command2);
    m_aoContextTexts[2] = AGUICommands::GetCommandString(command3);
    m_aoContextTexts[3] = AGUICommands::GetCommandString(command4);
    AGUISystem::GetGUISystem()->UpdateContextButtonLabels();
}

void AGUIGameHUD::ClearBackgroundPicture()
{
    m_sBackgroundMatLib = "";
}

void AGUIGameHUD::SetBackgroundMatLib(const char* name)
{
    m_sBackgroundMatLib = name;
}
