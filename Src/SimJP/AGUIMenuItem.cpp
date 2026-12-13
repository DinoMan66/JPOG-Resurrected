// AGUIMenuItem: an item of a menu.
#include "AGUIMenuItem.h"

void AGUIMenuItem::SetHintType(AGUIMenuItem::HintTypes type)
{
    m_eHintType = type;
}

AGUIMenuItem::ItemType AGUIMenuItem::GetType() const
{
    return m_eType;
}

Toshi::TLString AGUIMenuItem::GetHint() const
{
    return m_aoHints[m_eHintType];
}

Toshi::TPCString AGUIMenuItem::GetCommand() const
{
    return m_oCommand;
}
