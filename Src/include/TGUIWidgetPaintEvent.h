// Toshi::TGUIWidgetPaintEvent (TGuiInterface.dll): what a widget's paint emitter sends after the widget painted itself
// (TGUIWidget::OnPaint fills in the display context).
#ifndef TGUIWIDGETPAINTEVENT_H
#define TGUIWIDGETPAINTEVENT_H

namespace Toshi {

class TGUIDisplayContext;

class TGUIWidgetPaintEvent
{
public:
    TGUIDisplayContext* m_pContext;     // +0x00
};

} // namespace Toshi
#endif
