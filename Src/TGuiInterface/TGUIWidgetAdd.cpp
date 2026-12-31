// TGUIWidget::AddWidgetPrivate (its callers call it out of line, TU-split rule).
#define TGUIINTERFACE_EXPORTS
#include "TGUIWidget.h"

namespace Toshi {

void TGUIWidget::AddWidgetPrivate(TGUIWidget* widget)
{
    m_oChildren.InsertTail(widget);
    widget->m_pParent = this;
    widget->SetInterface(GetInterface());
    widget->NotifyParentChange(this);
}

} // namespace Toshi
