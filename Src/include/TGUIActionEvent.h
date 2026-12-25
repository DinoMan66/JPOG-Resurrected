// Toshi::TGUIActionEvent (TGuiInterface.dll): the event a button's action emitter sends to its listeners
// (PGUIMenuBar::OnButtonAction and the dialogs' OnButtonAction handlers receive it). Only its size is
// known: 4 bytes, which PGUIPushButton::DoButtonAction sets to 0.
#ifndef TGUIACTIONEVENT_H
#define TGUIACTIONEVENT_H

namespace Toshi {

class TGUIActionEvent
{
public:
    int m_unk0;     // +0x00
};

}

#endif
