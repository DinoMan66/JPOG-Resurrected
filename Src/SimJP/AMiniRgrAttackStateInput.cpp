// AMiniRgrAttackState: the commands of the buttons while the ranger flies.
#include "AMiniRgrAttackState.h"
#include "AApplication.h"
#include "AGUISystem.h"
#include "ARootStateController.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;
extern float g_8c5278;          // how fast the shooting repeats while its button is held down

bool AMiniRgrAttackState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    bool shot = false;
    if (IsInput(event->GetDoodad(), static_cast<AGUICommands::eSimJPCommandEnum>(0x5D)) && ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(0x5D), 0))
    {
        shot = true;
    }
    bool handled;
    switch (event->GetEventType())
    {
    case 0:
    case 2:
        switch (event->GetDoodad())
        {
        case 0x1000D:
        case 0x1000F:
            handled = false;
            if (IsUtilMode(m_eMode) || IsShootMode(m_eMode))
            {
                AGUICommands::eSimJPCommandEnum command = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentHUDState().GetContextCommand(2);
                if (command != -1)
                {
                    shot = command == 0x5D;
                    handled = ProcessCommand(command, 0);
                }
            }
            break;
        case 0x1000E:
            handled = ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(0x3C), 0);
            break;
        case 0x10010:
            handled = ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(0x3B), 0);
            break;
        default:
            handled = false;
            break;
        }
        break;
    default:
        handled = false;
        break;
    }
    if (!handled)
    {
        handled = AMiniGameState::ProcessInput(event, inputMap);
    }
    if (handled && shot)
    {
        event->GetSource()->StartRepeat(event->GetDoodad(), g_8c5278, g_8c5278);
    }
    return handled;
}
