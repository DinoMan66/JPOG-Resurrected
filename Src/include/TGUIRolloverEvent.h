// Toshi::TGUIRolloverEvent, Toshi::TGUIFocusChangeEvent: what a screen reports when the pointer or the focus moves to
// another widget (layout from the game's handlers, e.g. ADNAInventoryDialog::OnRollover).
#ifndef TGUIROLLOVEREVENT_H
#define TGUIROLLOVEREVENT_H

namespace Toshi
{
class TGUIWidget;

class TGUIRolloverEvent
{
public:
    /* 0x00 */ TGUIWidget* m_unk00;
    /* 0x04 */ TGUIWidget* m_pWidget;       // name: caller (the handlers look for the item of this widget)
};

class TGUIFocusChangeEvent
{
public:
    /* 0x00 */ TGUIWidget* m_unk00;
    /* 0x04 */ TGUIWidget* m_pWidget;       // name: caller (the handlers look for the item of this widget)
};
}

#endif
