// TGUIScreen: the pointer, the focus and the input events of the screen, and its painting.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "PPropertyName.h"
#include "TSystem.h"
#include "TGUIActionMap.h"
#include "TGUIColour.h"
#include "TGUIDisplayContext.h"
#include "TGUIInterface.h"
#include "TGUIRolloverEvent.h"
#include "TGUIScreenPaintEvent.h"
#include "TGUITextureSection.h"
#include <stdlib.h>

namespace Toshi {

static inline const int& Min(const int& a, const int& b)
{
    return (b < a) ? b : a;
}

static inline const int& Max(const int& a, const int& b)
{
    return (a < b) ? b : a;
}

// Keeps the pointer on the screen; false when it does not move
bool TGUIScreen::SetPointerPosition(int x, int y)
{
    x = Max(0, Min(GetWidth() - 1, x));
    y = Max(0, Min(GetHeight() - 1, y));
    if (x == m_iPointerX && y == m_iPointerY) {
        return false;
    }
    m_iPointerX = x;
    m_iPointerY = y;
    return true;
}

// Fast moves of the pointer are doubled once or twice, by the acceleration mode
void TGUIScreen::ApplyPointerAccel(int& x, int& y)
{
    if (abs(x) > m_unk138 && m_unk140 != 0) {
        x *= 2;
    }
    if (abs(x) > m_unk138 && m_unk140 == 2) {
        x *= 2;
    }
    if (abs(y) > m_unk138 && m_unk140 != 0) {
        y *= 2;
    }
    if (abs(y) > m_unk138 && m_unk140 == 2) {
        y *= 2;
    }
}

// The current input manager gets the event with the actions that belong to its doodad
bool TGUIScreen::NotifyInputEvent(TInputInterface::InputEvent* event)
{
    int actions = GetInterface()->GetActionMap()->TranslateDoodadToAction(event->GetDoodad());
    if (actions & 0x2000) {
        bool handled = GetInputManager()->DoPointerMove(event, actions);
        if (m_unk111) {
            GetInputManager()->DoRolloverUpdate();
        }
        return handled;
    }
    switch (event->GetEventType()) {
    case 0:
        return GetInputManager()->DoButtonPress(event, actions);
    case 2:
        return GetInputManager()->DoButtonRepeat(event, actions);
    case 1:
        return GetInputManager()->DoButtonRelease(event, actions);
    case 3:
    case 4:
        return GetInputManager()->DoAxisMove(event, actions);
    }
    return false;
}

// The direction buttons move the focus
bool TGUIScreen::OnButtonPress(TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonPress(event, doodad) == true) {
        return true;
    }
    if ((doodad & 0x1E00) && m_pFocusedWidget != this && m_pFocusedWidget != 0) {
        event->GetSource()->StartRepeat(event->GetDoodad(), 0.5f, 0.25f);
        if (doodad & 0x200) {
            return MoveFocus(static_cast<NeighbourDirection>(0));
        }
        if (doodad & 0x400) {
            return MoveFocus(static_cast<NeighbourDirection>(1));
        }
        if (doodad & 0x800) {
            return MoveFocus(static_cast<NeighbourDirection>(2));
        }
        if (doodad & 0x1000) {
            return MoveFocus(static_cast<NeighbourDirection>(3));
        }
    }
    return false;
}

bool TGUIScreen::OnButtonRepeat(TInputInterface::InputEvent* event, int doodad)
{
    if (TGUIWidget::OnButtonRepeat(event, doodad) == true) {
        return true;
    }
    if ((doodad & 0x1E00) && m_pFocusedWidget != this && m_pFocusedWidget != 0) {
        if (doodad & 0x200) {
            return MoveFocus(static_cast<NeighbourDirection>(0));
        }
        if (doodad & 0x400) {
            return MoveFocus(static_cast<NeighbourDirection>(1));
        }
        if (doodad & 0x800) {
            return MoveFocus(static_cast<NeighbourDirection>(2));
        }
        if (doodad & 0x1000) {
            return MoveFocus(static_cast<NeighbourDirection>(3));
        }
    }
    return false;
}

// Tells the widgets that the pointer left or entered them, and moves it over the widget
bool TGUIScreen::RefreshPointerPosition(TGUIWidget* widget, int localX, int localY)
{
    if (m_pPointerGrabWidget != 0) {
        if (widget != m_pWidgetUnderPointer) {
            if (widget == m_pPointerGrabWidget) {
                m_pPointerGrabWidget->OnPointerEnter();
            } else if (m_pWidgetUnderPointer == m_pPointerGrabWidget) {
                m_pPointerGrabWidget->OnPointerExit();
            }
            TGUIRolloverEvent event;
            event.m_unk00 = m_pWidgetUnderPointer;
            event.m_pWidget = widget;
            m_pWidgetUnderPointer = widget;
            m_oRolloverEmitter.Throw(&event);
        }
        m_pPointerGrabWidget->TransformDeviceToWidget(m_iPointerX, m_iPointerY, localX, localY);
        m_pPointerGrabWidget->OnPointerMove(localX, localY);
        return true;
    }
    if (m_oFocusGrabWidgets.Last() != 0 && !m_oFocusGrabWidgets.Last()->IsAncestorOf(widget)) {
        widget = this;
    }
    if (widget != m_pWidgetUnderPointer) {
        WalkUpDownTree(m_pWidgetUnderPointer, widget, pointer_out_callback, pointer_in_callback);
        TGUIRolloverEvent event;
        event.m_unk00 = m_pWidgetUnderPointer;
        event.m_pWidget = widget;
        m_pWidgetUnderPointer = widget;
        m_oRolloverEmitter.Throw(&event);
    }
    for (TGUIWidget* target = m_pWidgetUnderPointer; target != 0; target = target->GetParentWidget()) {
        if (target->OnPointerMove(localX, localY) == true) {
            return true;
        }
        localX += target->GetXPos();
        localY += target->GetYPos();
    }
    return false;
}

void TGUIScreen::NotifyDescendantCantFocus(TGUIWidget* widget)
{
    for (int i = m_oFocusGrabWidgets.Count() - 1; i >= 0; i--) {
        TGUIWidget* grabber = m_oFocusGrabWidgets[i];
        if (grabber != 0 && (grabber == widget || grabber->IsDescendantOf(widget))) {
            m_oFocusGrabWidgets.Remove(i);
        }
    }
    if (m_pFocusedWidget != 0 && (m_pFocusedWidget == widget || m_pFocusedWidget->IsDescendantOf(widget))) {
        ChangeWidgetFocus(widget->GetParentWidget(), false);
    }
    if (m_pWidgetUnderPointer != 0 && (m_pWidgetUnderPointer == widget || m_pWidgetUnderPointer->IsDescendantOf(widget))) {
        WalkUpDownTree(m_pWidgetUnderPointer, widget->GetParentWidget(), pointer_out_callback, pointer_in_callback);
        TGUIRolloverEvent event;
        event.m_unk00 = m_pWidgetUnderPointer;
        event.m_pWidget = widget;
        m_pWidgetUnderPointer = widget->GetParentWidget();
        m_oRolloverEmitter.Throw(&event);
    }
}

void TGUIScreen::NotifyDescendantRemoval(TGUIWidget* widget)
{
    for (int i = m_oFocusGrabWidgets.Count() - 1; i >= 0; i--) {
        TGUIWidget* grabber = m_oFocusGrabWidgets[i];
        if (grabber != 0 && (grabber == widget || grabber->IsDescendantOf(widget))) {
            m_oFocusGrabWidgets.Remove(i);
        }
    }
    if (m_pFocusedWidget != 0 && (m_pFocusedWidget == widget || m_pFocusedWidget->IsDescendantOf(widget))) {
        ChangeWidgetFocus(widget->GetParentWidget(), false);
    }
    if (m_pPointerGrabWidget != 0 && (m_pPointerGrabWidget == widget || m_pPointerGrabWidget->IsDescendantOf(widget))) {
        ReleasePointer(m_pPointerGrabWidget);
    }
    if (m_pWidgetUnderPointer != 0 && (m_pWidgetUnderPointer == widget || m_pWidgetUnderPointer->IsDescendantOf(widget))) {
        WalkUpDownTree(m_pWidgetUnderPointer, widget->GetParentWidget(), pointer_out_callback, pointer_in_callback);
        TGUIRolloverEvent event;
        event.m_unk00 = m_pWidgetUnderPointer;
        event.m_pWidget = widget;
        m_pWidgetUnderPointer = widget->GetParentWidget();
        m_oRolloverEmitter.Throw(&event);
    }
    TGUIWidget::NotifyDescendantRemoval(widget);
}

void TGUIScreen::NotifyDescendantRemoved(TGUIWidget* ancestor, TGUIWidget* descendant)
{
    if (m_pWidgetUnderPointer != 0 && (m_pWidgetUnderPointer == ancestor || m_pWidgetUnderPointer->IsDescendantOf(ancestor))) {
        int localX;
        int localY;
        TGUIWidget* widget = HitTestDeepest(m_iPointerX, m_iPointerY, localX, localY, 5, 5);
        if (widget == 0) {
            widget = this;
        }
        TGUIRolloverEvent event;
        event.m_unk00 = m_pWidgetUnderPointer;
        event.m_pWidget = widget;
        m_pWidgetUnderPointer = widget;
        m_oRolloverEmitter.Throw(&event);
        WalkUpDownTree(descendant, m_pWidgetUnderPointer, pointer_out_callback, pointer_in_callback);
    }
    TGUIWidget::NotifyDescendantRemoved(ancestor, descendant);
}

// A click moves the focus to the widget under the pointer; the press goes up from the focused widget until one takes it
bool TGUIScreen::DoButtonPress(TInputInterface::InputEvent* event, int doodad)
{
    if (doodad & 0x4000) {
        ChangeWidgetFocus(GetWidgetUnderPointer(), true);
    }
    for (TGUIWidget* widget = m_pFocusedWidget; widget != 0; widget = widget->GetParentWidget()) {
        if (widget->OnButtonPress(event, doodad) == true) {
            return true;
        }
    }
    return false;
}

// Phase 0 comes before the widgets, phase 1 after them; the pointer is drawn last
void TGUIScreen::Paint(TGUIWidget* from)
{
    if (IsVisible()) {
        if (from == 0) {
            m_pDisplayContext->PushClip(0, 0, GetWidth(), GetHeight());
            TGUIScreenPaintEvent event;
            event.m_iPhase = 0;
            m_oPaintEmitter.Throw(&event);
        }
        m_unk134 = TGUIWidget::Paint(m_pDisplayContext, from);
        if (m_unk134 == 0) {
            TGUIScreenPaintEvent event;
            event.m_iPhase = 1;
            m_oPaintEmitter.Throw(&event);
            if (m_pPointerImage != 0 && m_bPointerVisible) {
                m_pDisplayContext->Imp_DrawTextureSection(m_pPointerImage, TGUIColour(static_cast<unsigned char>(0xFF), static_cast<unsigned char>(0xFF), static_cast<unsigned char>(0xFF), static_cast<unsigned char>(0xFF)),
                                                          m_iPointerX - m_unk128, m_iPointerY - m_unk12C, m_pPointerImage->GetWidth(), m_pPointerImage->GetHeight(),
                                                          static_cast<TGUIAlignment>(1), static_cast<TGUIAlignment>(1));
            }
            m_pDisplayContext->PopClip();
        }
    }
}

// The widget keeps the focus until ReleaseFocus
void TGUIScreen::GrabFocus(TGUIWidget* widget)
{
    if (widget->AcceptsFocus() && widget->CanFocus()) {
        m_oFocusGrabWidgets.Add(widget);
        ChangeWidgetFocus(widget, false);
    }
}

void TGUIScreen::SetInterface(TGUIInterface* gui)
{
    TGUIWidget::SetInterface(gui);
    if (m_pInterface != 0) {
        TCStringPool* pool = TSystem::GetCStringPool();
        m_sNavigateSound = m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("TGUIScreen"), pool->Get("navigate")));
        m_sNavigateFailSound = m_pInterface->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("TGUIScreen"), pool->Get("navigate_fail")));
    }
}

// An absolute position is scaled with the pointer's speed; a movement is accelerated first. Relative axes with an absolute
// position (a float event) are added to the position
bool TGUIScreen::UpdatePointerPosition(TInputInterface::InputEvent* event, int doodad)
{
    switch (event->GetEventType()) {
    case TInputInterface::EVENT_4:
        {
            int x = 0;
            int y = 0;
            if (!event->IsMagnitudeFloat()) {
                x = event->GetMagnitudeInt(0);
                y = event->GetMagnitudeInt(1);
            } else {
                x = (int)event->GetMagnitudeFloat(0);
                y = (int)event->GetMagnitudeFloat(1);
            }
            ApplyPointerAccel(x, y);
            x = (int)(x * m_fPointerSpeed);
            y = (int)(y * m_fPointerSpeed);
            return SetPointerPosition(m_iPointerX + x, m_iPointerY + y);
        }
    case TInputInterface::EVENT_3:
        if (!event->IsMagnitudeFloat()) {
            int x = event->GetMagnitudeInt(0);
            int y = event->GetMagnitudeInt(1);
            return SetPointerPosition((int)(x * m_fPointerSpeed), (int)(y * m_fPointerSpeed));
        } else {
            float x = event->GetMagnitudeFloat(0);
            int y = event->GetMagnitudeInt(1);
            return SetPointerPosition(m_iPointerX + (int)(x * m_fPointerSpeed), m_iPointerY + (int)(y * m_fPointerSpeed));
        }
    default:
        return false;
    }
}

} // namespace Toshi
