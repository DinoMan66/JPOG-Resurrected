// AGUIMenuItem (SimJP.exe): an item of a menu.
#ifndef AGUIMENUITEM_H
#define AGUIMENUITEM_H
#include "TLString.h"
#include "TPString.h"

class AGUIMenuItem
{
public:
    enum HintTypes { };

    enum ItemType { };

    void SetHintType(AGUIMenuItem::HintTypes type);
    ItemType GetType() const;
    Toshi::TLString GetHint() const;
    Toshi::TPCString GetCommand() const;

private:
    /* 0x00 */ unsigned char m_unk00[0x30];
    /* 0x30 */ Toshi::TPCString m_oCommand;
    /* 0x34 */ Toshi::TLString m_aoHints[2];
    /* 0x3C */ HintTypes m_eHintType;
    /* 0x40 */ ItemType m_eType;

public:
    AGUIMenuItem* FindChildItem(const Toshi::TPCString& command, bool recursive);
};

#endif
