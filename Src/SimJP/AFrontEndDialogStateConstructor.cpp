// AFrontEndDialogState (SimJP.exe): the constructor.
#include "AFrontEndDialogState.h"
#include "AGUISystem.h"

AFrontEndDialogState::AFrontEndDialogState(const char* name)
    : m_pDialog(0), m_bQuit(false)
{
    m_pDialog = AGUISystem::GetGUISystem()->GetSkuDialog(name);
}
