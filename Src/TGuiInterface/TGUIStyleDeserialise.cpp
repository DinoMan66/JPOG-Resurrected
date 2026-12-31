// TGUIStyle::Deserialise: reads the definition of a style.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TGUIStyleParameterInfo.h"

namespace Toshi {

bool TGUIStyle::Deserialise(const PProperties* properties)
{
    TGUIInterface* gui = GetInterface();
    const PPropertyValue* widget = GetRequiredProperty(properties, str_widget, PPropertyValue::TYPE_TPCSTRING);
    if (widget == 0) {
        return false;
    }
    const TGUIWidgetInfo* info = gui->FindWidgetClass(widget->GetTPCString());
    if (info == 0) {
        GetInterface()->Error(TCString(GetClass().GetName()), TCString("Unknown widget class ") + widget->GetTPCString());
        return false;
    }
    const PPropertyValue* nameValue = GetRequiredProperty(properties, str_name, PPropertyValue::TYPE_TPCSTRING);
    if (nameValue == 0) {
        return false;
    }
    TPCString name(nameValue->GetTPCString());
    if (gui->FindStyleInstance(name) != 0) {
        GetInterface()->Error(TCString(GetClass().GetName()), TCString().Format("Duplicate style '%s' defined; ignoring", name.GetCString().GetString(0)));
        return false;
    }
    Create(gui, info, name);
    if (!TGUIDeserialisable::Deserialise(properties)) {
        return false;
    }

    // the parameters have a name only; the components give them their types
    const PPropertyValue* parameters = GetOptionalProperty(properties, str_param, PPropertyValue::TYPE_ARRAY);
    if (parameters != 0) {
        PPropertyValueArray* names = parameters->GetArray();
        for (int i = 0; i < names->Count(); i++) {
            PPropertyValue& value = (*names)[i];
            if (value.IsType(PPropertyValue::TYPE_TPCSTRING)) {
                DeclareParameter(value.GetTPCString(), PPropertyValue::TYPE_UNDEF);
            } else {
                GetInterface()->Error(TCString(GetClass().GetName()),
                                      TCString().Format("Style '%s' has item in param list of wrong type", name.GetCString().GetString(0)));
            }
        }
    }
    if (!DeserialiseRootComponents(properties)) {
        return false;
    }
    if (!DeserialiseWidgetProps(properties)) {
        return false;
    }
    return true;
}

} // namespace Toshi
