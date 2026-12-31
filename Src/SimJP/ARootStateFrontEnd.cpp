// ARootState: going back to the front end, which calls GetCurrent of ARootState.cpp out of line.
#include "ARootStateController.h"
#include "ARootState.h"
#include "TNewDelete.h"
#include "AInputMap.h"
#include "AStateClasses.h"
#include "AGUISystem.h"
#include "TGUIScreen.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AInputHandler.h"
#include "TInputInterface.h"

extern AApplication g_oTheApp;

bool ARootState::ReturnToFrontEnd()
{
    ARootState* root = GetCurrent().ReturnToExactState(m_sClass);
    root->TransferControl(new AFrontEndMainMenuState());
    return true;
}

void ARootState::OnActivate()
{
    AGUISystem::GetGUISystem()->GetScreen()->SetPointerVisible(true);
    m_oHUDState.OnActivate();
}

void ARootState::OnDeactivate()
{
    m_oHUDState.OnDeactivate();
    g_oTheApp.GetRootTask()->GetInputSystem()->f667e60()->StopAllRepeats();
}

AGUICommands::eSimJPCommandEnum ARootState::InputToCommand(int input)
{
    AInputMap* inputMap = AInputMap::GetInputMap();
    if (inputMap->IsInput(input, static_cast<AGUICommands::eSimJPCommandEnum>(0x2C)))
    {
        return m_oHUDState.GetContextCommand(0);
    }
    if (inputMap->IsInput(input, static_cast<AGUICommands::eSimJPCommandEnum>(0x2D)))
    {
        return m_oHUDState.GetContextCommand(1);
    }
    if (inputMap->IsInput(input, static_cast<AGUICommands::eSimJPCommandEnum>(0x2E)))
    {
        return m_oHUDState.GetContextCommand(2);
    }
    if (inputMap->IsInput(input, static_cast<AGUICommands::eSimJPCommandEnum>(0x2F)))
    {
        return m_oHUDState.GetContextCommand(3);
    }
    return static_cast<AGUICommands::eSimJPCommandEnum>(-1);
}
