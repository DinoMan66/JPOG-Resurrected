// TGUIScreen: the copy constructor and the change of the focus.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIRolloverEvent.h"
#include "TGUIInputContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUIWindow.h"
#include "TStack.h"

namespace Toshi {

// The copy starts without a focus and is its own first input manager
TGUIScreen::TGUIScreen(const TGUIScreen& other)
    : TGUIWidget(other), m_oFocusChangeEmitter(this), m_oRolloverEmitter(this), m_oPaintEmitter(this), m_pDisplayContext(other.m_pDisplayContext),
      m_pAudioContext(other.m_pAudioContext), m_pInputContext(other.m_pInputContext), m_iInputManagerIndex(0), m_pFocusedWindow(0),
      m_pFocusedWidget(0), m_pPointerGrabWidget(0), m_oFocusGrabWidgets(4, 4), m_pWidgetUnderPointer(this), m_unk110(false), m_unk111(true),
      m_iPointerX(0), m_iPointerY(0), m_fPointerSpeed(other.m_fPointerSpeed), m_pPointerImage(other.m_pPointerImage),
      m_bPointerVisible(other.m_bPointerVisible), m_unk134(0)
{
    m_oFocusGrabWidgets.Add(0);
    m_apInputManagers[m_iInputManagerIndex] = this;
}

// Gives the focus to the widget, or to the child of the screen that takes it when there is none. While a widget has
// grabbed the focus, it stays inside of that widget. A window passes the focus on to one of its children unless exact is set
void TGUIScreen::ChangeWidgetFocus(TGUIWidget* widget, bool exact)
{
    TGUIWidget* grabber = m_oFocusGrabWidgets[m_oFocusGrabWidgets.Count() - 1];
    if (grabber != 0) {
        if (widget == 0 || (!widget->IsDescendantOf(m_oFocusGrabWidgets[m_oFocusGrabWidgets.Count() - 1])
                            && widget != m_oFocusGrabWidgets[m_oFocusGrabWidgets.Count() - 1])) {
            widget = m_oFocusGrabWidgets[m_oFocusGrabWidgets.Count() - 1];
        }
    }
    if (widget != 0 && widget != this) {
        widget = widget->GetParentWidget()->AllowsFocus(widget);
        if (!widget->AcceptsFocus()) {
            widget = widget->GetWindow();
        }
    }
    if (widget == 0) {
        widget = this;
        for (TNodeList<TGUIWidget>::Iterator child = GetChildren().Tail(); child != GetChildren().End(); --child) {
            if (child != m_pFocusedWindow && child->AcceptsFocus() && child->CanFocus()) {
                widget = child.Get();
                break;
            }
        }
    }
    if (!widget->CanFocus()) {
        widget = this;
    }
    if (!exact && widget->IsA(TGUIWindow::m_sClass)) {
        widget = static_cast<TGUIWindow*>(widget)->GetAutoFocus();
    }

    TGUIWidget* previous = m_pFocusedWidget;
    if (widget != previous) {
        static TCountedStack<TGUIWidget*, 32> s_oPath;
        TGUIWidget* ancestor;
        if (previous != 0) {
            ancestor = FindCommonAncestor(previous, widget);
            for (TGUIWidget* loser = m_pFocusedWidget; loser != ancestor; loser = loser->GetParentWidget()) {
                loser->SetFocused(false);
                loser->NotifyFocusLost(widget, previous);
            }
        } else {
            ancestor = this;
        }
        m_pFocusedWidget = widget;
        m_pFocusedWindow = widget->GetWindow();

        // from the common ancestor down to the widget
        if (widget == ancestor) {
            s_oPath.Push(widget);
        } else {
            for (TGUIWidget* winner = widget; winner != ancestor; winner = winner->GetParentWidget()) {
                s_oPath.Push(winner);
            }
        }
        while (!s_oPath.IsEmpty()) {
            TGUIWidget* winner = s_oPath.Pop();
            winner->SetFocused(true);
            winner->NotifyFocusGained(widget, previous);
        }
        if (m_pInputContext != 0) {
            m_pInputContext->UpdateStatusDisplay();
        }
        TGUIFocusChangeEvent event;
        event.m_unk00 = previous;
        event.m_pWidget = m_pFocusedWidget;
        m_oFocusChangeEmitter.Throw(&event);
    }
}

} // namespace Toshi
