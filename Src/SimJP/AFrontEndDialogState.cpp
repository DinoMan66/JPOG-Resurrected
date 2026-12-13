// AFrontEndDialogState: the front end state that shows a dialog.
#include "AFrontEndDialogState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFrontEndDialogState)

bool AFrontEndDialogState::GetQuitFlag()
{
    return m_bQuit;
}

bool AFrontEndDialogState::OnUpdate(float deltaTime)
{
    return ARootState::OnUpdate(deltaTime);
}

void AFrontEndDialogState::SetQuitFlag(bool quit)
{
    m_bQuit = quit;
}
