// Z:\Toshi\Source\TGUI - TGUIStyleRootComponent. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIStyleRootComponent.h"

namespace Toshi {

void TGUIStyleRootComponent::AddState(TGUIStyleState* state)
{
    InsertTail(state);
}

TGUIStyleState* TGUIStyleRootComponent::CreateState(const TGUIStateRule& rule)
{
    TGUIStyleState* state = FindState(rule);
    if (state == 0) {
        state = new TGUIStyleState(rule);
        AddState(state);
    }
    return state;
}

TGUIStyleState* TGUIStyleRootComponent::FindState(const TGUIStateRule& rule)
{
    for (Iterator it(Begin()); it != End(); ++it) {
        if (it->HasStateRule(rule)) {
            return it.Get();
        }
    }
    return 0;
}

void TGUIStyleRootComponent::GetMargins(int& left, int& right, int& top, int& bottom)
{
    left = m_iMarginLeft;
    right = m_iMarginRight;
    top = m_iMarginTop;
    bottom = m_iMarginBottom;
}

void TGUIStyleRootComponent::SetMargins(int left, int right, int top, int bottom)
{
    m_iMarginLeft = left;
    m_iMarginRight = right;
    m_iMarginTop = top;
    m_iMarginBottom = bottom;
}

void TGUIStyleRootComponent::SetMarginLeft(int margin)
{
    m_iMarginLeft = margin;
}

void TGUIStyleRootComponent::SetMarginRight(int margin)
{
    m_iMarginRight = margin;
}

void TGUIStyleRootComponent::SetMarginTop(int margin)
{
    m_iMarginTop = margin;
}

void TGUIStyleRootComponent::SetMarginBottom(int margin)
{
    m_iMarginBottom = margin;
}

// Adds copies of the other one's states
TGUIStyleRootComponent& TGUIStyleRootComponent::operator=(const TGUIStyleRootComponent& other)
{
    m_iMarginLeft = other.m_iMarginLeft;
    m_iMarginRight = other.m_iMarginRight;
    m_iMarginTop = other.m_iMarginTop;
    m_iMarginBottom = other.m_iMarginBottom;
    for (Iterator it = other.Begin(); it != other.End(); ++it) {
        InsertTail(new TGUIStyleState(*it.Get()));
    }
    return *this;
}

} // namespace Toshi
