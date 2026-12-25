// TGUIDeserialisable: reads a property and reports the ones that are missing or of the wrong type.
#define TGUIINTERFACE_EXPORTS
#include "TGUIDeserialisable.h"
#include "PProperties.h"
#include "PPropertyName.h"
#include "PPropertyValue.h"
#include "TGUIInterface.h"

namespace Toshi {

const PPropertyValue* TGUIDeserialisable::GetRequiredProperty(const PProperties* properties, const PPropertyName& name, const TClass* type)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value != 0) {
        if (!value->CanBeType(type)) {
            GetInterface()->Error(TCString(GetClass().GetName()), TCString("Incorrect type of '") + name + "' property");
            return 0;
        }
        return value;
    }
    GetInterface()->Error(TCString(GetClass().GetName()), TCString("Required property '") + name + "' not specified");
    return 0;
}

const PPropertyValue* TGUIDeserialisable::GetOptionalProperty(const PProperties* properties, const PPropertyName& name, const TClass* type)
{
    const PPropertyValue* value = properties->GetProperty(name);
    if (value != 0) {
        if (!value->CanBeType(type)) {
            GetInterface()->Error(TCString(GetClass().GetName()), TCString("Incorrect type of '") + name + "' property");
            return 0;
        }
    }
    return value;
}

} // namespace Toshi
