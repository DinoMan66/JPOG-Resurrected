// TGUIWidget: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "TGUIWidget.h"
#include "TGUIWidgetInfo.h"
#include "TGUILayoutManager.h"
#include "TGUIRectangle.h"
#include "TGUIStyle.h"
#include "TGUITextureSection.h"
#include "TGUIScreen.h"
#include "TGUIWindow.h"
#include "PPropertyValue.h"
#include "TSystem.h"

namespace Toshi {

bool TGUIWidget::IsAncestorOf(const TGUIWidget* descendant) const
{
    return descendant != 0 && descendant->IsDescendantOf(this);
}

void TGUIWidget::AddWidget(TGUIWidget* widget, bool front)
{
    if (front == true) {
        m_oChildren.InsertHead(widget);
    } else {
        m_oChildren.InsertTail(widget);
    }
    widget->m_pParent = this;
    widget->SetInterface(GetInterface());
    widget->NotifyParentChange(this);
    widget->RemoveFocus();
}

void TGUIWidget::AddWidgetBefore(TGUIWidget* widget, TGUIWidget* before)
{
    m_oChildren.InsertBefore(before, widget);
    widget->m_pParent = this;
    widget->SetInterface(GetInterface());
    widget->NotifyParentChange(this);
    widget->RemoveFocus();
}

void TGUIWidget::RemoveAllWidgets()
{
    while (!m_oChildren.IsEmpty()) {
        RemoveWidget(m_oChildren.Head());
    }
}

void TGUIWidget::DeleteAllWidgets()
{
    while (!m_oChildren.IsEmpty()) {
        TGUIWidget* widget = m_oChildren.Head();
        RemoveWidget(widget);
        delete widget;
    }
}

TGUIWidget* TGUIWidget::FindNamedChild(const char* name) const
{
    return FindNamedChild(TSystem::GetCStringPool()->Get(name));
}

// Goes down from child to child until none is at the point; childX and childY are the point inside the last one
TGUIWidget* TGUIWidget::GetDeepestChildAtPoint(int x, int y, int& childX, int& childY, unsigned int flags, unsigned int mask)
{
    TGUIWidget* widget = this;
    for (;;) {
        TGUIWidget* child = widget->GetChildAtPoint(x, y, childX, childY, flags, mask);
        if (child == 0) {
            return widget;
        }
        x = childX;
        y = childY;
        widget = child;
    }
}

} // namespace Toshi
