// AScriptMoveState: the commands and the message that the HUD shows in every state of the script.
#include "AScriptMoveState.h"
#include "ACameraManager.h"
#include "TCString.h"

void AScriptMoveState::SetState(const ScriptState& state)
{
    m_eMoveMode = state;
    switch (state)
    {
    case SCRIPT_STATE_IDLE:
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x66),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(7));
        SetHUDMessage(Toshi::TWString(""));
        ACameraManager::GetCameraManager()->SetCameraType(Toshi::TCString("AWorldCamera"));
        break;
    case SCRIPT_STATE_RECORDING:
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(0x11), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        SetHUDMessage(Toshi::TWString("Record mode. 0 keys."));
        break;
    case SCRIPT_STATE_FINISHED_RECORDING:
    {
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4), static_cast<AGUICommands::eSimJPCommandEnum>(0x93),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        Toshi::TCString message;
        message.Format("Done recording. %d keys.", m_iNumKeys);
        SetHUDMessage(Toshi::TWString(message));
        break;
    }
    case SCRIPT_STATE_START_PLAYING:
    case SCRIPT_STATE_PLAYING:
    case SCRIPT_STATE_5:
    case SCRIPT_STATE_FINISHED:
        m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
        SetHUDMessage(Toshi::TWString(""));
        break;
    }
}
