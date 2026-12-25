// ACheatActivator: turns input events into commands and asks before a cheat is switched on.
#include "ACheatActivator.h"
#include "AApplication.h"
#include "AInputMap.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Only the direction and page commands can be part of a cheat code.
bool ACheatActivator::ProcessCheatCodeInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    AGUICommands::eSimJPCommandEnum codeCommands[6];
    codeCommands[0] = static_cast<AGUICommands::eSimJPCommandEnum>(0x1B);
    codeCommands[1] = static_cast<AGUICommands::eSimJPCommandEnum>(0x1C);
    codeCommands[2] = static_cast<AGUICommands::eSimJPCommandEnum>(0x1F);
    codeCommands[3] = static_cast<AGUICommands::eSimJPCommandEnum>(0x20);
    codeCommands[4] = static_cast<AGUICommands::eSimJPCommandEnum>(0x21);
    codeCommands[5] = static_cast<AGUICommands::eSimJPCommandEnum>(0x22);
    if (event->GetEventType() == 0)
    {
        AInputMap::DoodadIterator it(0, 0);
        it = inputMap->FindInputMapping(event->GetDoodad());
        AGUICommands::eSimJPCommandEnum command = inputMap->GetNextInputMapping(event->GetDoodad(), it);
        while (command != -1)
        {
            bool isCodeCommand = false;
            for (int i = 0; i < 6; i++)
            {
                if (command == codeCommands[i])
                {
                    isCodeCommand = true;
                    break;
                }
            }
            if (isCodeCommand)
            {
                return ProcessCheatCodeInput(command);
            }
            command = inputMap->GetNextInputMapping(event->GetDoodad(), it);
        }
    }
    return false;
}

void ACheatActivator::TriggerCheatPopup(Cheats cheat)
{
    m_ePendingCheat = cheat;
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x147C), locale->Get(m_aAllCheats[m_ePendingCheat].m_iTextID), true,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(3), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    m_oPopupListener.Connect(&popup->m_oResponseEmitter, this, OnCheatPopupResponse, 0);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
}
