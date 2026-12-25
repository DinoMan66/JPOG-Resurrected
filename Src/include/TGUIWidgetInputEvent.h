// Toshi::TGUIWidgetInputEvent: a widget got an input event.
#ifndef TGUIWIDGETINPUTEVENT_H
#define TGUIWIDGETINPUTEVENT_H
#include "TInputInterface.h"

namespace Toshi
{
class TGUIWidgetInputEvent
{
public:
    TInputInterface::InputEvent* m_pEvent;      // +0x00 names: caller (ADialogCycleField::OnInputEvent)
    bool m_bHandled;                            // +0x04
};
}

#endif
