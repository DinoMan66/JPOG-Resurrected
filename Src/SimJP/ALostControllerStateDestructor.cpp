// ALostControllerState: destruction.
#include "AStateClasses.h"
#include "PGUIDialog.h"

ALostControllerState::~ALostControllerState()
{
    m_pDialog->InvalidateComponentCache(true);
}
