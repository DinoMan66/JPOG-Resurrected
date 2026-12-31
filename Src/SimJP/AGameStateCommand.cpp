// AGameState: the commands that every state of the game knows.
#include "AGameState.h"
#include "AApplication.h"
#include "ADialogClasses.h"
#include "AMissionController.h"
#include "AModalDialogState.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "AStartMenuState.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

// The objectives of the mission; the park stands still while they are shown
class AObjectivesDialogState : public AModalDialogState                 // name: guess
{
public:
    AObjectivesDialogState() : AModalDialogState(&AHeadOfficeObjectivesDialog::m_sClass) {}

    virtual void OnActivate()
    {
        AParkManager::GetParkManager()->Pause(true);
        AModalDialogState::OnActivate();
    }
    virtual void OnDeactivate()
    {
        AParkManager::GetParkManager()->Pause(false);
        AModalDialogState::OnDeactivate();
    }
};

bool AGameState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 7:
        TransferControl(new AStartMenuState);
        return true;
    case 0x6F:
        if (g_oTheApp.GetRootTask()->GetMissionController()->IsMissionRunning() && m_oHUDState.GetContextCommand(0) != 6 &&
            m_oHUDState.GetContextCommand(0) != 0x11)
        {
            TransferControl(new AObjectivesDialogState);
            return true;
        }
        break;
    }
    return ARootState::ProcessCommand(command, widget);
}
