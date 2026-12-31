// TGUIWidget: the state of a widget and its slaves, the search for a child, and the actions of its input.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIWidget.h"
#include "TGUIDisplayContext.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TGUIComponentCache.h"
#include "TGUIInputContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUIStyle.h"
#include "TGUIStyleParameterInfo.h"
#include "TGUITextureSection.h"
#include "TGUIWidgetAction.h"
#include "TGUIWidgetInfo.h"
#include "TGUIWidgetInputEvent.h"
#include "TGUILayoutManager.h"
#include "TGUIStyleRootComponent.h"
#include "TLString.h"
#include "TStack.h"

namespace Toshi {

// A widget that can take the focus is enabled and visible: the screen hears when that changes. The slaves follow
// the changed bits that they are bound to.
void TGUIWidget::SetState(unsigned int mask, unsigned int value)
{
    unsigned int oldState = m_uiState;
    m_uiState = (m_uiState & ~mask) | (value & mask);
    unsigned int changed = oldState ^ m_uiState;
    if ((oldState & 5) == 5 && (m_uiState & 5) != 5) {
        TGUIScreen* screen = GetScreen();
        if (screen != 0) {
            screen->NotifyDescendantCantFocus(this);
        }
    } else if ((oldState & 5) != 5 && (m_uiState & 5) == 5) {
        if (CanFocus()) {
            TGUIScreen* screen = GetScreen();
            if (screen != 0) {
                screen->NotifyDescendantCanFocus(this);
            }
        }
    }
    if (changed != 0) {
        InvalidateComponentCache(false);
        for (StateSlaveInfo* info = m_oStateSlaves.Head(); info != m_oStateSlaves.End(); info = info->Next()) {
            unsigned int slaveMask = info->m_uiMask & changed & (m_uiState ^ info->m_pSlave->m_uiState);
            if (slaveMask != 0) {
                info->m_pSlave->SetState(slaveMask, m_uiState & slaveMask);
                info->m_pSlave->NotifySlaveStateChanged(this, slaveMask);
            }
        }
    }
}

// An action for a button that has one already only gets the new label
TGUIWidgetAction* TGUIWidget::AddAction(int doodad, const TLString& label, int command)
{
    for (TGUIWidgetAction* action = m_oActions.Head(); action != m_oActions.End(); action = action->Next()) {
        if (doodad == action->GetDoodadID()) {
            action->SetLabel(label);
            return action;
        }
    }
    TGUIWidgetAction* newAction = new TGUIWidgetAction(doodad, label, command, true);
    m_oActions.InsertTail(newAction);
    return newAction;
}

// The listeners get the press first, then the widget's own action for the button
bool TGUIWidget::OnButtonPress(TInputInterface::InputEvent* event, int doodad)
{
    TGUIWidgetInputEvent inputEvent;
    inputEvent.m_pEvent = event;
    inputEvent.m_bHandled = false;
    m_oInputEmitter.Throw(&inputEvent);
    if (inputEvent.m_bHandled) {
        return true;
    }
    int pressed = event->GetDoodad();
    for (TGUIWidgetAction* action = m_oActions.Head(); action != m_oActions.End(); action = action->Next()) {
        if (pressed == action->GetDoodadID()) {
            if (action->IsEnabled() && !action->GetLabel()->IsEmpty()) {
                GetScreen()->GetInputContext()->FireWidgetAction(this, action);
                action->Throw(this);
            }
            return true;
        }
    }
    return false;
}

// The front widget under the point that has the state, and the point inside it
TGUIWidget* TGUIWidget::GetChildAtPoint(int x, int y, int& childX, int& childY, unsigned int flags, unsigned int mask)
{
    for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Tail(); it != m_oChildren.End(); --it) {
        if (it->IsState(flags, mask)) {
            int localX = x - it->m_sX;
            int localY = y - it->m_sY;
            if (localX >= 0 && localX < it->m_sWidth && localY >= 0 && localY < it->m_sHeight) {
                childX = localX;
                childY = localY;
                return it.Get();
            }
        }
    }
    return 0;
}

TGUIWidget* TGUIWidget::HitTestDeepest(int x, int y, int& childX, int& childY, unsigned int flags, unsigned int mask)
{
    for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Tail(); it != m_oChildren.End(); --it) {
        if (it->IsState(flags, mask) && it->HitTest(x, y, childX, childY)) {
            TGUIWidget* widget = it->HitTestDeepest(childX, childY, childX, childY, flags, mask);
            if (widget != 0) {
                return widget;
            }
        }
    }
    if (m_pWidgetInfo->GetComponentCount() == 0 || (m_pStyle != 0 && m_pStyle->HitTest(this, x, y, m_uiState, m_pParameters, m_pComponentCaches))) {
        childX = x;
        childY = y;
        return this;
    }
    return 0;
}

void TGUIWidget::InvalidateComponentCache(bool recursive)
{
    if (m_pStyle != 0) {
        for (int i = 0; i < m_pWidgetInfo->GetComponentCount(); i++) {
            m_pComponentCaches[i].Invalidate();
        }
    }
    if (recursive == true) {
        for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin(); it != m_oChildren.End(); ++it) {
            it->InvalidateComponentCache(recursive);
        }
    }
}

// Whether one of the style's parameters is the texture section
bool TGUIWidget::IsReferencingTextureSection(const TGUITextureSection* section) const
{
    if (m_pStyle != 0) {
        int count = m_pStyle->GetParameterCount();
        for (int i = 0; i < count; i++) {
            if (m_pParameters[i].GetType() == &TGUITextureSection::m_sClass && m_pParameters[i].GetTObject() == section) {
                return true;
            }
        }
    }
    return false;
}

void TGUIWidget::Set_style_parameter(const PPropertyValue& value, TGUIStyleParameterInfo* info)
{
    if (value.GetType() == PPropertyValue::TYPE_TLSTRING) {
        int index = info->m_iIndex;
        SetParameter(index, value.GetTLString());
    } else if (value.GetType() == &TGUITextureSection::m_sClass) {
        int index = info->m_iIndex;
        SetParameter(index, static_cast<TGUITextureSection*>(value.GetTObject()));
    } else if (value.GetType() == PPropertyValue::TYPE_UNDEF) {
        SetParameter(info->m_iIndex, value);
    }
}

// Each state variable of the widget class is a bool property
bool TGUIWidget::DeserialiseState(const PProperties* properties)
{
    m_uiState = STATE_ENABLED | STATE_VISIBLE;
    for (int i = 0; i < m_pWidgetInfo->GetStateVarCount(); i++) {
        const TGUIStateVarInfo* info = m_pWidgetInfo->GetStateVarInfo(i);
        const PPropertyValue* value = properties->GetProperty(info->m_oName);
        if (value != 0) {
            if (value->IsType(PPropertyValue::TYPE_BOOL)) {
                if (value->GetBoolean() == true) {
                    m_uiState |= info->m_uiStateBits;
                } else {
                    m_uiState &= ~info->m_uiStateBits;
                }
            } else {
                GetInterface()->Error(TCString().Format("TGUIWidget: Incorrect type of state variable '%s'", info->m_oName->GetString(0)));
                return false;
            }
        }
    }
    return true;
}

// 0 is the front of the list, -1 its end; the other negative positions count from the end
void TGUIWidget::OrderChildSetPosition(TGUIWidget* child, int position)
{
    m_oChildren.Remove(child);
    if (position == 0) {
        m_oChildren.InsertHead(child);
    } else if (position == -1 || position > m_oChildren.Count()) {
        m_oChildren.InsertTail(child);
    } else if (position > 0) {
        TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin();
        for (int i = 1; i < position; i++) {
            ++it;
        }
        m_oChildren.InsertAfter(it.Get(), child);
    } else if (position <= -2) {
        TNodeList<TGUIWidget>::Iterator it = m_oChildren.End();
        for (int i = -2; i > position; i--) {
            --it;
        }
        m_oChildren.InsertBefore(it.Get(), child);
    }
}

bool TGUIWidget::SerialiseState(PProperties* properties)
{
    for (int i = 0; i < m_pWidgetInfo->GetStateVarCount(); i++) {
        const TGUIStateVarInfo* info = m_pWidgetInfo->GetStateVarInfo(i);
        unsigned int bits = info->m_uiStateBits;
        properties->PutProperty(info->m_oName, PPropertyValue((bits & m_uiState) != 0));
    }
    return true;
}

// A texture section is saved by its name
bool TGUIWidget::SerialiseParameters(PProperties* properties)
{
    if (m_pStyle != 0) {
        for (int i = 0; i < m_pStyle->GetParameterCount(); i++) {
            PPropertyValue value(m_pParameters[i]);
            if (!value.IsEmpty()) {
                if (value.GetType() == &TGUITextureSection::m_sClass) {
                    value = PPropertyValue(static_cast<TGUITextureSection*>(value.GetTObject())->GetName());
                }
                properties->PutProperty(m_pStyle->GetParameterInfo(i)->m_oName, value);
            }
        }
    }
    return true;
}

void TGUIWidget::GetComponentInteriorBBox(int component, int& left, int& top, int& right, int& bottom)
{
    const TGUIRectangle& bbox = m_pComponentCaches[component].m_oBBox;
    left = bbox.m_iX;
    top = bbox.m_iY;
    right = bbox.m_iWidth;
    bottom = bbox.m_iHeight;
    TGUIStyleRootComponent& root = m_pStyle->GetRootComponent(component);
    left += root.GetMarginLeft();
    top += root.GetMarginTop();
    right -= root.GetMarginLeft() + root.GetMarginRight();
    bottom -= root.GetMarginTop() + root.GetMarginBottom();
}

// Calls enter before and leave after the children; filter, if given, stops the walk when it returns false
void TGUIWidget::RecurseTree2(bool (__stdcall* enter)(TGUIWidget*, void*), bool (__stdcall* leave)(TGUIWidget*, void*),
                              bool (__stdcall* filter)(TGUIWidget*, void*), void* data)
{
    if (filter != 0 && !filter(this, data)) {
        return;
    }
    for (TNodeList<TGUIWidget>::Iterator it = m_oChildren.Begin(); it != m_oChildren.End();) {
        TGUIWidget* child = it.Get();
        ++it;
        if (enter != 0) {
            enter(child, data);
        }
        child->RecurseTree2(enter, leave, filter, data);
        if (leave != 0) {
            leave(child, data);
        }
    }
}

// Gives the parameters from first up to last the empty value of their type
void TGUIWidget::InitParameters(int first, int last)
{
    for (int i = first; i < last; i++) {
        const TClass* type = m_pStyle->GetParameterInfo(i)->m_pType;
        if (type == &TGUITextureSection::m_sClass) {
            m_pParameters[i].SetTObject(0);
        } else if (type == PPropertyValue::TYPE_TLSTRING) {
            m_pParameters[i].SetTLString(TLString());
        }
    }
}

// Moves a child forwards (position > 0) or backwards in the painting order.
// The first loop raises the counter where it should lower it, so a child that moves forwards goes to the end
void TGUIWidget::OrderChildMovePosition(TGUIWidget* child, int position)
{
    if (position < 0) {
        if (child != m_oChildren.Head()) {
            TNodeList<TGUIWidget>::Iterator it(child->Prev());
            m_oChildren.Remove(child);
            for (position++; it.Get() != m_oChildren.Head() && position < 0; position++) {
                it = it->Prev();
            }
            m_oChildren.InsertBefore(it.Get(), child);
        }
    } else if (position > 0) {
        if (child != m_oChildren.Tail()) {
            TNodeList<TGUIWidget>::Iterator it(child->Next());
            m_oChildren.Remove(child);
            for (position--; it.Get() != m_oChildren.Tail() && position > 0; position++) {
                it = it->Next();
            }
            m_oChildren.InsertAfter(it.Get(), child);
        }
    }
}

// Paints the children and everything below them, each before what lies on top of it.  A widget whose OnPaint returns
// true interrupts the painting: the widget to go on with is returned, and the next call gets it as start
TGUIWidget* TGUIWidget::Paint(TGUIDisplayContext* context, TGUIWidget* start)
{
    if (!m_oChildren.IsEmpty()) {
        TGUIWidget* widget = m_oChildren.Head();
        if (start != 0) {
            widget = start;
        } else {
            context->PushClip(GetXPos(), GetYPos(), GetWidth(), GetHeight());
        }
        bool interrupted = false;
        for (;;) {
            if (widget->IsVisible()) {
                context->PushClip(widget->GetXPos(), widget->GetYPos(), widget->GetWidth(), widget->GetHeight());
                context->SetTimeOffset(widget->m_fAnimSync);
                interrupted = widget->OnPaint(context);
                if (!widget->m_oChildren.IsEmpty()) {
                    widget = widget->m_oChildren.Head();
                    continue;
                }
                context->PopClip();
            }
            while (!widget->Next()->IsLinked()) {
                widget = widget->m_pParent;
                context->PopClip();
                if (widget == this) {
                    return 0;
                }
            }
            widget = widget->Next();
            if (interrupted) {
                return widget;
            }
        }
    }
    return 0;
}

// The widgets from the two arguments of FindCommonAncestor up to the first ancestor they do not share
static TCountedStack<TGUIWidget*, 32> s_oUpPath;
static TCountedStack<TGUIWidget*, 32> s_oDownPath;

TGUIWidget* __stdcall TGUIWidget::FindCommonAncestor(TGUIWidget* a, TGUIWidget* b)
{
    s_oUpPath.Clear();
    s_oDownPath.Clear();
    if (a == b) {
        return a;
    }
    for (; a != 0; a = a->m_pParent) {
        s_oUpPath.Push(a);
    }
    for (; b != 0; b = b->m_pParent) {
        s_oDownPath.Push(b);
    }
    TGUIWidget* common = 0;
    while (!s_oUpPath.IsEmpty() && !s_oDownPath.IsEmpty()) {
        TGUIWidget* top = s_oUpPath.Top();
        if (top != s_oDownPath.Top()) {
            return common;
        }
        common = top;
        s_oUpPath.Pop();
        s_oDownPath.Pop();
    }
    return common;
}

// Calls up for the widgets from the first one to below the common ancestor, then down for those that lead to the second
void __stdcall TGUIWidget::WalkUpDownTree(TGUIWidget* from, TGUIWidget* to, void (__stdcall* up)(TGUIWidget*), void (__stdcall* down)(TGUIWidget*))
{
    if (from != to) {
        FindCommonAncestor(from, to);
        for (int i = s_oUpPath.Count(); i > 0; i--) {
            up(s_oUpPath.Peek(i));
        }
        while (s_oDownPath.Count() != 0) {
            down(s_oDownPath.Pop());
        }
        s_oUpPath.Clear();
    }
}

} // namespace Toshi
