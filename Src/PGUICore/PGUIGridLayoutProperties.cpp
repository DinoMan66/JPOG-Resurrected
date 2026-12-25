// PGUIGridLayout: what the rows property accepts.
#define PGUICORE_EXPORTS
#include "PGUIGridLayout.h"
#include "PPropertyValue.h"

bool PGUIGridLayout::Val_rows_property(const PPropertyValue& value)
{
    return value.CanBeType(PPropertyValue::TYPE_INT) && value.GetInteger() > 0;
}
