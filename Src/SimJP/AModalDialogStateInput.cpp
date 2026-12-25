// AModalDialogState: the dialog gets the input and the commands first.
#include "AModalDialogState.h"
#include "AGameDialog.h"

bool AModalDialogState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    if (m_pDialog->ProcessInput(event, map))
    {
        return true;
    }
    return ARootState::ProcessInput(event, map);
}

bool AModalDialogState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (m_pDialog->ProcessCommand(command, widget))
    {
        return true;
    }
    return ARootState::ProcessCommand(command, widget);
}
