// TGUIDeserialisable: reading and writing the properties that are installed by themselves.
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TCString.h"
#include "TGUIDeserialisable.h"
#include "TGUIInterface.h"
#include "TGUIPropertySpec.h"
#include "TGUIStyle.h"
#include "TGUITextureSection.h"
#include "TSortedArray.h"
#include "TSystem.h"

namespace Toshi {

// An enumerated property is given by the name of its value
bool TGUIDeserialisable::Deserialise(const PProperties* properties)
{
    TArray<TGUIPropertySpec*>::Iterator it = GetPropertyInfoSet()->Begin();
    TArray<TGUIPropertySpec*>::Iterator end = GetPropertyInfoSet()->End();
    for (; it != end; ++it) {
        const TGUIPropertySpec* spec = *it;
        if (spec->m_bAutoInstall == true) {
            const PPropertyValue* value = properties->GetProperty(spec->GetName());
            if (value != 0) {
                if (spec->IsEnumerated()) {
                    if (!value->IsType(PPropertyValue::TYPE_TPCSTRING)) {
                        GetInterface()->Error(TCString("InstallProperties: Property '") + spec->GetName() + "' of incorrect type " +
                                              TCString(PPropertyValue::ToString(spec->GetType())));
                        return false;
                    }
                    int enumValue = spec->GetEnumValue(value->GetTPCString());
                    if (enumValue < 0) {
                        GetInterface()->Error(TCString("InstallProperties: Property '") + spec->GetName() + "' has unknown enumeration value " +
                                              *value->GetTPCString());
                        return false;
                    }
                    SetProperty(spec->GetName(), PPropertyValue(enumValue));
                } else {
                    if (!value->CanBeType(spec->GetType())) {
                        GetInterface()->Error(TCString("InstallProperties: Property '") + spec->GetName() + "' of incorrect type; expected " +
                                              TCString(PPropertyValue::ToString(spec->GetType())));
                        return false;
                    }
                    SetProperty(spec->GetName(), *value);
                }
            }
        }
    }
    return true;
}

// An enumerated value is written as its name, a texture section or a style by its name; any other value only when it is set
bool TGUIDeserialisable::Serialise(PProperties* properties)
{
    TCStringPool* pool = TSystem::GetCStringPool();
    static TPCString s_oTypeName = pool->Get("type");
    properties->PutProperty(s_oTypeName, PPropertyValue(pool->Get(GetClass().GetName())));
    TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>::Iterator it = GetPropertyInfoOrderedSet()->Begin();
    TSortedArray<TGUIPropertySpec*, TGUIPropertySpec::Comparator>::Iterator end = GetPropertyInfoOrderedSet()->End();
    for (; it != end; ++it) {
        const TGUIPropertySpec* spec = *it;
        if (spec->m_bAutoInstall) {
            PPropertyValue value = spec->get(this);
            if (spec->IsEnumerated()) {
                properties->PutProperty(spec->GetName(), PPropertyValue(spec->m_aEnumNames[value.GetInteger()]));
            } else if (spec->GetType() == &TGUITextureSection::m_sClass) {
                properties->PutProperty(spec->GetName(), PPropertyValue(static_cast<TGUITextureSection*>(value.GetTObject())->GetName()));
            } else if (spec->GetType() == &TGUIStyle::m_sClass) {
                properties->PutProperty(spec->GetName(), PPropertyValue(static_cast<TGUIStyle*>(value.GetTObject())->GetName()));
            } else if (value.IsDefined() && !value.IsEmpty()) {
                properties->PutProperty(spec->GetName(), value);
            }
        }
    }
    return true;
}

} // namespace Toshi
