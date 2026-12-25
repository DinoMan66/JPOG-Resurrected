// Toshi::TGUIValueChangeEvent: a widget such as a slider has a new value.
#ifndef TGUIVALUECHANGEEVENT_H
#define TGUIVALUECHANGEEVENT_H
#include "PPropertyValue.h"

namespace Toshi
{
class TGUIValueChangeEvent
{
public:
    TGUIValueChangeEvent(const PPropertyValue& value) : m_oValue(value) {}

    PPropertyValue m_oValue;        // +0x00 name: caller (ADialogSliderField::OnSliderChange)
};
}

#endif
