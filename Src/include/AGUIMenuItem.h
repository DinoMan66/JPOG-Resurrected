// AGUIMenuItem (SimJP.exe): an item of a menu.
#ifndef AGUIMENUITEM_H
#define AGUIMENUITEM_H
#include "TLString.h"
#include "TPString.h"
#include "PGUIItemData.h"
#include "PPropertyValue.h"
#include "TGUIStyle.h"
#include "TNewDelete.h"

class AGUIMenuItem : public PGUIMenuTreeItem
{
public:
    enum HintTypes { };

    enum ItemType { };

    enum
    {
        STATE_ENABLED = 0x01,       // name: caller (AToolbarHudElement::update_menu_item)
        STATE_FLASHING = 0x10       // name: caller (AMission::StartMenuFlash)
    };

    __declspec(dllexport) void SetHintType(AGUIMenuItem::HintTypes type)
    {
        m_eHintType = type;
    }
    __declspec(dllexport) ItemType GetType() const
    {
        return m_eType;
    }
    // In-class inline: AMenuState::OnItemChangeEvent has it inline.
    __declspec(dllexport) Toshi::TLString GetHint() const
    {
        return m_aoHints[m_eHintType];
    }
    __declspec(dllexport) Toshi::TPCString GetCommand() const
    {
        return m_oCommand;
    }

    __declspec(dllexport) AGUIMenuItem(PGUIMenuTreeItemStyle* style, unsigned int state)
        : PGUIMenuTreeItem(style, 0, state), m_eHintType(static_cast<HintTypes>(0)), m_eType(static_cast<ItemType>(0))
    {
        m_pParameterValues = new PPropertyValue[style->GetCurrentItemStyle()->GetParameterCount()];
    }
    __declspec(dllexport) AGUIMenuItem(PGUIMenuTreeItemStyle* style, Toshi::TPCString command, Toshi::TLString* const hints,
                 const PPropertyValue& value1, const PPropertyValue& value2, ItemType type, unsigned int state)
        : PGUIMenuTreeItem(style, 0, state), m_oCommand(command), m_eHintType(static_cast<HintTypes>(0)), m_eType(type)
    {
        m_pParameterValues = new PPropertyValue[2];
        m_pParameterValues[0] = value1;
        m_pParameterValues[1] = value2;
        for (int i = 0; i < NUM_HINT_TYPES; i++)
        {
            m_aoHints[i] = hints[i];
        }
    }
    __declspec(dllexport) AGUIMenuItem(PGUIMenuTreeItemStyle* style, Toshi::TPCString command, Toshi::TLString* const hints,
                 const PPropertyValue& value, ItemType type, unsigned int state)
        : PGUIMenuTreeItem(style, 0, state), m_oCommand(command), m_eHintType(static_cast<HintTypes>(0)), m_eType(type)
    {
        m_pParameterValues = new PPropertyValue[1];
        m_pParameterValues[0] = value;
        for (int i = 0; i < NUM_HINT_TYPES; i++)
        {
            m_aoHints[i] = hints[i];
        }
    }
    AGUIMenuItem(PGUIMenuTreeItemStyle* style, Toshi::TPCString command, Toshi::TLString hint, const PPropertyValue& value,
                 ItemType type, unsigned int state);
    AGUIMenuItem(PGUIMenuTreeItemStyle* style, Toshi::TPCString command, Toshi::TLString hint, const PPropertyValue& value1,
                 const PPropertyValue& value2, ItemType type, unsigned int state);
    virtual ~AGUIMenuItem();
    virtual AGUIMenuItem* Clone() const;

protected:
    __declspec(dllexport) AGUIMenuItem(const AGUIMenuItem& other)
        : PGUIMenuTreeItem(other), m_oCommand(other.m_oCommand), m_eHintType(other.m_eHintType), m_eType(other.m_eType)
    {
        for (int i = 0; i < NUM_HINT_TYPES; i++)
        {
            m_aoHints[i] = other.m_aoHints[i];
        }
    }

private:
    enum
    {
        NUM_HINT_TYPES = 2
    };

    /* 0x30 */ Toshi::TPCString m_oCommand;
    /* 0x34 */ Toshi::TLString m_aoHints[NUM_HINT_TYPES];
    /* 0x3C */ HintTypes m_eHintType;
    /* 0x40 */ ItemType m_eType;

public:
    AGUIMenuItem* FindChildItem(const Toshi::TPCString& command, bool recursive);

public:
    void AddItem(AGUIMenuItem *);
    AGUIMenuItem * AddItem(Toshi::TLString const &, ItemType, unsigned int);
};

#endif
