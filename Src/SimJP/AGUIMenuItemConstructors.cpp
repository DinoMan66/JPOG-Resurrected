// AGUIMenuItem: constructors, copies and destructor.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AGUIMenuItem.h"
#include "PPropertyValue.h"
#include "TGUIStyle.h"
#include "TNewDelete.h"

AGUIMenuItem::AGUIMenuItem(PGUIMenuTreeItemStyle* style, Toshi::TPCString command, Toshi::TLString* const hints, const PPropertyValue& value,
                           ItemType type, unsigned int state)
    : PGUIMenuTreeItem(style, 0, state), m_oCommand(command), m_eHintType(static_cast<HintTypes>(0)), m_eType(type)
{
    m_pParameterValues = new PPropertyValue[1];
    m_pParameterValues[0] = value;
    for (int i = 0; i < NUM_HINT_TYPES; i++)
    {
        m_aoHints[i] = hints[i];
    }
}

AGUIMenuItem::AGUIMenuItem(PGUIMenuTreeItemStyle* style, Toshi::TPCString command, Toshi::TLString hint, const PPropertyValue& value,
                           ItemType type, unsigned int state)
    : PGUIMenuTreeItem(style, 0, state), m_oCommand(command), m_eHintType(static_cast<HintTypes>(0)), m_eType(type)
{
    m_pParameterValues = new PPropertyValue[1];
    m_pParameterValues[0] = value;
    for (int i = 0; i < NUM_HINT_TYPES; i++)
    {
        m_aoHints[i] = hint;
    }
}

AGUIMenuItem::AGUIMenuItem(PGUIMenuTreeItemStyle* style, Toshi::TPCString command, Toshi::TLString hint, const PPropertyValue& value1,
                           const PPropertyValue& value2,
                           ItemType type, unsigned int state)
    : PGUIMenuTreeItem(style, 0, state), m_oCommand(command), m_eHintType(static_cast<HintTypes>(0)), m_eType(type)
{
    m_pParameterValues = new PPropertyValue[2];
    m_pParameterValues[0] = value1;
    m_pParameterValues[1] = value2;
    for (int i = 0; i < NUM_HINT_TYPES; i++)
    {
        m_aoHints[i] = hint;
    }
}

AGUIMenuItem::~AGUIMenuItem()
{
}

AGUIMenuItem* AGUIMenuItem::Clone() const
{
    return new AGUIMenuItem(*this);
}
