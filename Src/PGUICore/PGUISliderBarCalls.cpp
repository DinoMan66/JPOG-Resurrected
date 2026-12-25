// PGUISliderBar: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PGUICORE_EXPORTS
#include "PGUISliderBar.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUIWidgetInfo.h"
#include "TGUIPropertySpec.h"

void PGUISliderBar::Set_orientation_property(const PPropertyValue& value)
{
    SetOrientation(value.GetInteger());
}
