// AFrontEndDialogState: destruction.
#include "AFrontEndDialogState.h"
#include "PGUIDialog.h"

AFrontEndDialogState::~AFrontEndDialogState()
{
    m_pDialog->InvalidateComponentCache(true);
}
