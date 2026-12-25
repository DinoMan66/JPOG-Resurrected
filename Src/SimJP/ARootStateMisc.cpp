// ARootState: the HUD belongs to the active state.
#include "ARootState.h"

void ARootState::SetAllowExit(bool allow)
{
    m_bAllowExit = allow;
    if (allow == true)
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(0), static_cast<AGUICommands::eSimJPCommandEnum>(6));
    }
    else
    {
        m_oHUDState.SetContextCommand(static_cast<AGUIGameHUD::ContextButton>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    }
}

// The child leaves; a temporary child only gave up the HUD
bool ARootState::RemoveChild()
{
    ARootState* child = m_pChild;
    if (child)
    {
        bool temporary = child->m_bTemporary;
        m_pChild = 0;
        child->ExplicitDelete();
        if (!temporary)
        {
            OnActivate();
        }
        else
        {
            m_oHUDState.OnActivate();
        }
        return true;
    }
    return false;
}
