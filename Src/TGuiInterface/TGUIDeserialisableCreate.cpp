// TGUIDeserialisable::Create: makes the object a property list describes. The property "type" names its class.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TGUIDeserialisable.h"
#include "TGUIInterface.h"
#include "TSystem.h"

namespace Toshi {

TGUIDeserialisable* __stdcall TGUIDeserialisable::Create(TGUIInterface* gui, const PProperties* properties)
{
    static const TClass* s_pBaseClass = TClass::Find("TGUIDeserialisable", 0);
    static TPCString s_oTypeName = TSystem::GetCStringPool()->Get("type");

    const PPropertyValue* value = properties->GetProperty(s_oTypeName);
    if (value == 0) {
        gui->Error(TCString("Deserialise: Object has no 'type' property specified"));
        return 0;
    }
    if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
        gui->Error(TCString("Deserialise: Incorrect type for 'type' property"));
        return 0;
    }
    TPCString typeName = value->GetTPCString();
    const TClass* type = TClass::Find(typeName->GetString(0), 0);
    if (type == 0) {
        gui->Error(TCString("Deserialise: Object has unknown type ") + *typeName);
        return 0;
    }
    if (!type->IsA(*s_pBaseClass)) {
        gui->Error(TCString("Deserialise: Type specified for object is not allowed"));
        return 0;
    }
    TGUIDeserialisable* object = static_cast<TGUIDeserialisable*>(type->CreateObject());
    if (object == 0) {
        gui->Error(TCString("Deserialise: Could not create object"));
        return 0;
    }
    object->SetInterface(gui);
    return object;
}

} // namespace Toshi
