// Toshi::TGUIStateRule - condition a style state applies under (TGuiInterface.dll). The struct is passed by
// reference to TGUIStyleState::SetStateRule/GetStateRule, TGUIStyleRootComponent::FindState and
// TGUIWidgetInfo::GetStateExpression; its two words are not understood yet, so they keep offset names.
#ifndef TGUISTATERULE_H
#define TGUISTATERULE_H

namespace Toshi {

struct TGUIStateRule
{
    TGUIStateRule()
        : m_uiMask(0)
        , m_uiValue(0)
    {
    }

    bool operator==(const TGUIStateRule& other) const
    {
        return m_uiMask == other.m_uiMask && m_uiValue == other.m_uiValue;
    }

    /* 0x00 */ unsigned int m_uiMask;       // names: caller (TGUIStyle::DeserialiseStates): the state bits that count
    /* 0x04 */ unsigned int m_uiValue;      // and what they have to be
};

} // namespace Toshi
#endif
