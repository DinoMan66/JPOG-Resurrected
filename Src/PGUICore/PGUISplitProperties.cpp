// PGUIHorizontalSplit and PGUIVerticalSplit: what the stretch properties accept.
#define PGUICORE_EXPORTS
#include "PGUIHorizontalSplit.h"
#include "PGUIVerticalSplit.h"
#include "PPropertyValue.h"

bool PGUIHorizontalSplit::Val_stretchbottom_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT) && value.GetFloat() >= 0.0f;
}

bool PGUIVerticalSplit::Val_stretchright_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_FLOAT) && value.GetFloat() >= 0.0f;
}
